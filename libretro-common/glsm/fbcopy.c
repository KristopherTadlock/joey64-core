#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glsym/glsym.h>
#include <glsm/glq.h>
#include <glsm/fbcopy.h>

#ifndef HAVE_GLQ
bool fbcopy_start(const struct fbcopy *job) { (void)job; return false; }
bool fbcopy_pending(uint32_t address) { (void)address; return false; }
void fbcopy_reset(bool gl) { (void)gl; }
void fbcopy_finish(void) { }
void fbcopy_drawer(void) { }
bool fbcopy_fill(uint32_t address, uint32_t row_bytes, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t value)
{
   (void)address; (void)row_bytes; (void)x0; (void)y0; (void)x1; (void)y1; (void)value;
   return false;
}
#else
#include <dlfcn.h>
#include <pthread.h>
#include <signal.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>

#define SLOTS        8
#define FILLS        1024          /* F-Zero X fills more than 64 boxes on its machine selection */
#define EDGES        3             /* copies until the GPU has surely finished one */
#define BUFFERS      (SLOTS + EDGES + 1)
#define ALWAYS_READ  8             /* read this many times in a row: */
#define LEFT_ALONE   300           /* so many copies are the caller's */

void bindFBO(GLenum target);        /* glsm's */

/* The GPU's copy of a picture: a slot's while it is locked, and an edge's until that is fetched */
struct buffer
{
   struct glq_picture picture;
   int w, h;
   unsigned users;
};

/* The rows on the first and the last page: fetched EDGES - 1 copies late, written one after that, so that nobody waits */
struct edge
{
   bool used, fetching;
   struct fbcopy job;
   uint32_t first, last;
   struct buffer *buffer;
   uint8_t *pixels;
   size_t pixels_bytes;
   uint64_t ticket;
};

struct fill { uint32_t x0, y0, x1, y1, value; };

struct slot
{
   struct fbcopy job;
   bool used, locked;
   uint32_t first, last;           /* the locked bytes */
   struct buffer *buffer;
   uint8_t *pixels;
   size_t pixels_bytes;
   struct fill fills[FILLS];       /* since the picture was finished */
   unsigned fill_count;
   unsigned reads, left_alone;
   unsigned time;
};

static struct slot slots[SLOTS];
static struct buffer buffers[BUFFERS];
static struct edge edges[EDGES];       /* of the copy of this number, modulo EDGES */
static unsigned now;
static size_t page;
static int on = -1;
static struct sigaction before;
static pthread_t owner, drawer;    /* the emulator's thread, the frontend's */
static unsigned copies, landings, lost, refused, alone;
static int talk;                   /* N64_FB_ONDEMAND_LOG=1: who reads, and counts */

static void report(void)
{
   if (talk)
      fprintf(stderr, "pictures for RDRAM: %u on demand, of which read %u, lost %u; the old way: %u read every time, %u can't\n",
            copies, landings, lost, alone, refused);
}

static size_t row_bytes(const struct fbcopy *job) { return (size_t)job->w * 4; }

static void protect(const struct slot *s, int how)
{
   mprotect(s->job.rdram + s->first, s->last - s->first, how);
}

static void unlock(struct slot *s)
{
   protect(s, PROT_READ | PROT_WRITE);
   s->locked = false;
   s->buffer->users--;
}

static bool room(uint8_t **pixels, size_t *have, size_t bytes)
{
   if (bytes <= *have)
      return true;
   free(*pixels);
   *pixels = (uint8_t*)malloc(bytes);
   *have   = *pixels ? bytes : 0;
   return *pixels != NULL;
}

static struct buffer *free_buffer(int w)
{
   struct buffer *any = NULL;
   unsigned i;
   for (i = 0; i < BUFFERS; i++)
   {
      if (buffers[i].users > 0)
         continue;
      if (buffers[i].w == w)
         return &buffers[i];
      if (!any || buffers[i].w == 0)
         any = &buffers[i];
   }
   return any;
}

static struct slot *at_address(uint32_t address)
{
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      if (slots[i].used && slots[i].job.address == address)
         return &slots[i];
   }
   return NULL;
}

static void drop_edge(struct edge *e)
{
   if (!e->used)
      return;
   if (e->fetching)
      glq_wait(e->ticket);
   else
      e->buffer->users--;
   e->used = e->fetching = false;
}

/* RDRAM has something newer there */
static void drop_edges(uint32_t address)
{
   unsigned i;
   for (i = 0; i < EDGES; i++)
   {
      if (edges[i].used && edges[i].job.address == address)
         drop_edge(&edges[i]);
   }
}

/* The rows of the read-back that rows y0 to y1 - 1 of the picture are in. */
static uint64_t fetch(const struct fbcopy *job, struct buffer *buffer, uint8_t *pixels, uint32_t y0, uint32_t y1)
{
   const size_t row  = row_bytes(job);
   const uint32_t at = job->bottom_first ? job->h - y1 : y0;
   return glq_fetch_picture(&buffer->picture, job->w, at, y1 - y0, pixels + at * row);
}

/* What of a fill is in the bytes from to to - 1 of RDRAM. */
static void do_fill(const struct fbcopy *job, const struct fill *f, uint32_t from, uint32_t to)
{
   uint32_t y;
   for (y = f->y0; y < f->y1; y++)
   {
      const uint32_t row = job->address + y * job->row_bytes;
      uint32_t at  = row + f->x0 * 4;
      uint32_t end = row + f->x1 * 4;
      if (at < from)
         at = from;
      if (end > to)
         end = to;
      for (; at < end; at += 4)
         *(uint32_t*)(job->rdram + at) = f->value;
   }
}

static void do_fills(const struct slot *s, uint32_t from, uint32_t to)
{
   unsigned i;
   for (i = 0; i < s->fill_count; i++)
      do_fill(&s->job, &s->fills[i], from, to);
}

static void land(struct slot *s)
{
   const struct fbcopy job = s->job;
   struct buffer *buffer = s->buffer;
   unlock(s);
   if (!glq_ready() || !room(&s->pixels, &s->pixels_bytes, row_bytes(&job) * job.h))
   {
      lost++;
      do_fills(s, s->first, s->last);
      return;
   }
   landings++;
   s->reads++;
   drop_edges(job.address);
   glq_wait(fetch(&job, buffer, s->pixels, 0, job.rows));
   job.put(&job, s->pixels, 0, job.rows, job.rdram + job.address);
   if (job.done)
      job.done(&job);
   do_fills(s, job.address, job.address + job.row_bytes * job.rows);
}

static void handler(int sig, siginfo_t *info, void *context)
{
   const uint8_t *at = (const uint8_t*)info->si_addr;
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      struct slot *s = &slots[i];
      if (!s->locked || at < s->job.rdram + s->first || at >= s->job.rdram + s->last)
         continue;
      if (glq_working() && pthread_equal(pthread_self(), drawer))
      {
         glq_settle();             /* the emulator was ahead; now it stands still, and may have been here itself */
         if (!s->locked)
            return;
      }
      if (glq_working() && !pthread_equal(pthread_self(), owner))
      {
         /* A thread that can't wait for the GPU here. None is known to look. */
         unlock(s);
         lost++;
      }
      else
      {
#if defined(__aarch64__)
         if (talk && landings < 40)
         {
            Dl_info lib;
            const mcontext_t *m = &((ucontext_t*)context)->uc_mcontext;
            const uintptr_t base = dladdr((void*)handler, &lib) ? (uintptr_t)lib.dli_fbase : 0;
            fprintf(stderr, "picture %x read at +%x by %lx from %lx\n", s->job.address,
                  (unsigned)(at - s->job.rdram - s->job.address), (long)(m->pc - base), (long)(m->regs[30] - base));
         }
#elif defined(__x86_64__) && defined(REG_RIP)
         if (talk && landings < 40)
         {
            Dl_info lib;
            const uintptr_t base = dladdr((void*)handler, &lib) ? (uintptr_t)lib.dli_fbase : 0;
            fprintf(stderr, "picture %x read at +%x by %lx\n", s->job.address, (unsigned)(at - s->job.rdram - s->job.address),
                  (long)(((ucontext_t*)context)->uc_mcontext.gregs[REG_RIP] - base));
         }
#endif
         land(s);
      }
      return;
   }
   if (before.sa_flags & SA_SIGINFO)
      before.sa_sigaction(sig, info, context);
   else if (before.sa_handler == SIG_DFL || before.sa_handler == SIG_IGN)
      sigaction(sig, &before, NULL);   /* the access is made again, and ends it */
   else
      before.sa_handler(sig);
}

static bool begin(void)
{
   struct sigaction action;
   const char *env = getenv("N64_FB_ONDEMAND");
   on   = 0;
   talk = getenv("N64_FB_ONDEMAND_LOG") != NULL;
   page = (size_t)sysconf(_SC_PAGESIZE);
#ifdef __ANDROID__
   if (!env)                       /* not tried there yet */
      return false;
#endif
   if (env && *env == '0')
      return false;
   memset(&action, 0, sizeof(action));
   action.sa_sigaction = handler;
   /* Not on the signal stack, which is small. NODEFER: putting one picture there may touch another. */
   action.sa_flags = SA_SIGINFO | SA_NODEFER;
   sigemptyset(&action.sa_mask);
   if (sigaction(SIGSEGV, &action, &before) != 0)
      return false;
   on = 1;
   return true;
}

/* The part of the picture outside the locked pages, from its last read-back. */
static void write_edges(const struct edge *s)
{
   const struct fbcopy *job = &s->job;
   const struct slot *newest = at_address(job->address);
   const uint32_t end = job->address + job->row_bytes * job->rows;
   const uint32_t part[2][2] = { { job->address, s->first }, { s->last, end } };
   unsigned i;
   for (i = 0; i < 2; i++)
   {
      const uint32_t from = part[i][0], to = part[i][1];
      const uint32_t y0 = (from - job->address) / job->row_bytes;
      const uint32_t y1 = (to - job->address + job->row_bytes - 1) / job->row_bytes;
      uint32_t rows[(65536 + 2 * 8192) / 4];
      uint8_t *row0;
      if (to <= from || (y1 - y0) * job->row_bytes + 8 > sizeof(rows))
         continue;
      /* With RDRAM's place in a word: pixels are swapped in there. */
      row0 = (uint8_t*)rows + ((job->address + y0 * job->row_bytes) & 7);
      memcpy(row0 + (from - job->address - y0 * job->row_bytes), job->rdram + from, to - from);
      job->put(job, s->pixels, y0, y1, row0 - (size_t)y0 * job->row_bytes);
      memcpy(job->rdram + from, row0 + (from - job->address - y0 * job->row_bytes), to - from);
      if (newest && newest->locked)
         do_fills(newest, from, to);
   }
}

static void fetch_edges(struct edge *e)
{
   const struct fbcopy *job = &e->job;
   const uint32_t top    = (e->first - job->address + job->row_bytes - 1) / job->row_bytes;
   const uint32_t bottom = (e->last - job->address) / job->row_bytes;
   if (!room(&e->pixels, &e->pixels_bytes, row_bytes(job) * job->h))
   {
      drop_edge(e);
      return;
   }
   if (top > 0)
      e->ticket = fetch(job, e->buffer, e->pixels, 0, top);
   if (bottom < job->rows)
      e->ticket = fetch(job, e->buffer, e->pixels, bottom, job->rows);
   e->buffer->users--;             /* what comes next in the queue may have it */
   e->fetching = true;
}

static bool overlap(const struct slot *s, uint32_t first, uint32_t last)
{
   return s->locked && s->first < last && first < s->last;
}

bool fbcopy_available(void)
{
   return on > 0 || (on < 0 && begin());
}

bool fbcopy_start(const struct fbcopy *job)
{
   const uint32_t end = job->address + job->row_bytes * job->rows;
   uint32_t first, last;
   struct slot *s;
   struct edge *e;
   struct buffer *buffer;
   unsigned i;

   if (!fbcopy_available())
      return false;
   first = (uint32_t)((job->address + page - 1) & ~(page - 1));
   last  = (uint32_t)(end & ~(page - 1));
   if (job->rows == 0 || last <= first || job->rows > (uint32_t)job->h || (job->row_bytes & 3))
   {
      refused++;
      return false;
   }

   s = at_address(job->address);
   if (s && s->left_alone > 0)
   {
      s->left_alone--;
      alone++;
      drop_edges(job->address);
      return false;
   }
   if (s && s->locked)
      s->reads = 0;
   if (s && s->reads >= ALWAYS_READ)
   {
      s->left_alone = LEFT_ALONE;
      report();
      s->reads      = ALWAYS_READ - 1;
      return false;
   }

   now++;
   e = &edges[now % EDGES];        /* the oldest */
   if (e->used)
   {
      if (e->fetching)
      {
         glq_wait(e->ticket);
         write_edges(e);
      }
      drop_edge(e);
   }
   e = &edges[(now + 1) % EDGES];
   if (e->used && !e->fetching)
      fetch_edges(e);

   if (!s)
   {
      s = &slots[0];
      for (i = 1; i < SLOTS; i++)
      {
         if (!slots[i].used ? s->used : s->used && slots[i].time < s->time)
            s = &slots[i];
      }
      if (s->locked)
         land(s);
      s->reads = s->left_alone = 0;
   }
   for (i = 0; i < SLOTS; i++)
   {
      if (!overlap(&slots[i], first, last) || (slots[i].first == first && slots[i].last == last && &slots[i] == s))
         continue;
      if (slots[i].first >= first && slots[i].last <= last)
         unlock(&slots[i]);        /* this picture is there now */
      else
         land(&slots[i]);
   }
   if (s->locked)
      unlock(s);                   /* nobody looked: the pages are locked again below */
   buffer = free_buffer(job->w);
   if (job->w != buffer->w || job->h > buffer->h)
   {
      glq_make_picture(&buffer->picture, job->w, job->h);
      buffer->w = job->w;
      buffer->h = job->h;
   }
   bindFBO(GL_READ_FRAMEBUFFER);  /* glsm binds only when it must */
   glq_take_picture(&buffer->picture, job->x, job->y, job->src_w, job->src_h, job->w, job->h, job->smooth);

   owner    = pthread_self();
   s->job   = *job;
   s->used  = true;
   s->time  = now;
   s->first = first;
   s->last  = last;
   s->fill_count = 0;
   s->locked = true;
   s->buffer = buffer;
   buffer->users++;
   protect(s, PROT_NONE);
   if (first > job->address || last < end)
   {
      e           = &edges[now % EDGES];
      e->used     = true;
      e->fetching = false;
      e->job      = *job;
      e->first    = first;
      e->last     = last;
      e->buffer   = buffer;
      buffer->users++;
   }
   if (++copies % 25 == 0)
      report();
   return true;
}

bool fbcopy_fill(uint32_t address, uint32_t row_bytes, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t value)
{
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      struct slot *s = &slots[i];
      struct fill *f;
      if (!s->locked || s->job.address != address)
         continue;
      if (s->job.row_bytes != row_bytes || y1 > s->job.rows || x1 * 4 > row_bytes || (address & 3) || s->fill_count == FILLS)
         return false;
      f = &s->fills[s->fill_count++];
      f->x0 = x0;
      f->y0 = y0;
      f->x1 = x1;
      f->y1 = y1;
      f->value = value;
      do_fill(&s->job, f, address, s->first);
      do_fill(&s->job, f, s->last, address + row_bytes * s->job.rows);
      return true;
   }
   return false;
}

bool fbcopy_pending(uint32_t address)
{
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      if (slots[i].locked && slots[i].job.address == address)
         return true;
   }
   return false;
}

void fbcopy_drawer(void)
{
   drawer = pthread_self();
}

void fbcopy_finish(void)
{
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      if (slots[i].locked)
         land(&slots[i]);
   }
}

void fbcopy_reset(bool gl)
{
   unsigned i;
   if (copies)
      report();
   for (i = 0; i < EDGES; i++)
   {
      if (edges[i].fetching && gl)
         glq_wait(edges[i].ticket);
      free(edges[i].pixels);
   }
   memset(edges, 0, sizeof(edges));
   for (i = 0; i < SLOTS; i++)
   {
      struct slot *s = &slots[i];
      if (s->locked)
         unlock(s);
      free(s->pixels);
      memset(s, 0, sizeof(*s));
   }
   for (i = 0; i < BUFFERS; i++)
   {
      if (gl && buffers[i].w)
         glq_make_picture(&buffers[i].picture, 0, 0);
   }
   memset(buffers, 0, sizeof(buffers));
   glq_forget_reader(gl);
   copies = landings = lost = refused = alone = 0;
}
#endif
