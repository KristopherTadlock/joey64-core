#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glsym/glsym.h>
#include <glsm/glq.h>
#include <glsm/fbcopy.h>

#ifndef HAVE_GLQ
bool fbcopy_start(const struct fbcopy *job) { (void)job; return false; }
bool fbcopy_small(const struct fbcopy *job) { (void)job; return false; }
void fbcopy_small_end(void) { }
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
#define PART         16384         /* the largest page there is */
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
   uint8_t was[2][PART];           /* the parts outside the locked pages, as they were (keep_parts) */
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
   uint8_t was[2][PART];
};

/* The small pictures, one below the other in one picture */
#define SMALLS     64
#define SMALL_W    64
#define SMALL_ROWS 512
static struct
{
   struct fbcopy job[SMALLS];
   uint32_t at[SMALLS];                    /* the first row */
   uint32_t first[SMALLS], last[SMALLS];   /* its pages */
   unsigned count, rows;
   struct glq_picture picture;
   struct glq_rows sent;
   bool made, ended;
   uint8_t *pixels;
} small;

static struct slot slots[SLOTS];
static struct buffer buffers[BUFFERS];
static struct edge edges[EDGES];       /* of the copy of this number, modulo EDGES */
static unsigned now;
static size_t page;
static int on = -1;
static struct sigaction before;
static pthread_t owner, drawer;    /* the emulator's thread, the frontend's */
static unsigned copies, landings, lost, refused, alone, smalls, small_landings;
static int talk;                   /* N64_FB_ONDEMAND_LOG=1: who reads, and counts */

static void report(void)
{
   if (talk)
      fprintf(stderr, "pictures for RDRAM: %u on demand, of which read %u, lost %u; the old way: %u read every time, %u can't\n",
            copies, landings, lost, alone, refused);
   if (talk && smalls)
      fprintf(stderr, "small pictures for RDRAM: %u, read together %u times\n", smalls, small_landings);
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

/* The two parts of a picture outside its locked pages. A game that has done with a picture loads something else there, and
 * nothing says so: GoldenEye's levels go where its menu was, and the menu, put there late, went over the level's objects.
 * So a part is kept as it was when the picture was taken, and one that has changed since is the game's. */
static void part_of(const struct fbcopy *job, uint32_t first, uint32_t last, unsigned i, uint32_t *from, uint32_t *to)
{
   *from = i == 0 ? job->address : last;
   *to   = i == 0 ? first : job->address + job->row_bytes * job->rows;
}

static void keep_parts(const struct fbcopy *job, uint32_t first, uint32_t last, uint8_t was[2][PART])
{
   unsigned i;
   for (i = 0; i < 2; i++)
   {
      uint32_t from, to;
      part_of(job, first, last, i, &from, &to);
      memcpy(was[i], job->rdram + from, to - from);
   }
}

static bool part_kept(const struct fbcopy *job, uint32_t first, uint32_t last, uint8_t was[2][PART], unsigned i)
{
   uint32_t from, to;
   part_of(job, first, last, i, &from, &to);
   return memcmp(was[i], job->rdram + from, to - from) == 0;
}

/* Around a write of our own to the parts of the pictures at an address: which were as kept, and those kept again. */
static uint32_t parts_before(uint32_t address)
{
   uint32_t kept = 0;
   unsigned i;
   for (i = 0; i < 2 * SLOTS; i++)
   {
      struct slot *s = &slots[i / 2];
      if (s->locked && s->job.address == address && part_kept(&s->job, s->first, s->last, s->was, i % 2))
         kept |= 1u << i;
   }
   for (i = 0; i < 2 * EDGES; i++)
   {
      struct edge *e = &edges[i / 2];
      if (e->used && e->job.address == address && part_kept(&e->job, e->first, e->last, e->was, i % 2))
         kept |= 1u << (2 * SLOTS + i);
   }
   return kept;
}

static void parts_after(uint32_t kept)
{
   unsigned i;
   for (i = 0; i < 2 * (SLOTS + EDGES); i++)
   {
      const bool slot = i < 2 * SLOTS;
      struct slot *s  = &slots[slot ? i / 2 : 0];
      struct edge *e  = &edges[slot ? 0 : i / 2 - SLOTS];
      const struct fbcopy *job = slot ? &s->job : &e->job;
      uint32_t from, to;
      if (!(kept & (1u << i)))
         continue;
      part_of(job, slot ? s->first : e->first, slot ? s->last : e->last, i % 2, &from, &to);
      memcpy(slot ? s->was[i % 2] : e->was[i % 2], job->rdram + from, to - from);
   }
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
   const uint32_t first = s->first, last = s->last;
   bool theirs[2];
   unsigned i;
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
   for (i = 0; i < 2; i++)
      theirs[i] = !part_kept(&job, first, last, s->was, i);
   keep_parts(&job, first, last, s->was);
   job.put(&job, s->pixels, 0, job.rows, job.rdram + job.address);
   if (job.done)
      job.done(&job);
   do_fills(s, job.address, job.address + job.row_bytes * job.rows);
   for (i = 0; i < 2; i++)
   {
      uint32_t from, to;
      part_of(&job, first, last, i, &from, &to);
      if (theirs[i])
         memcpy(job.rdram + from, s->was[i], to - from);
   }
}

static bool in_small(uint32_t first, uint32_t last)
{
   unsigned i;
   for (i = 0; i < small.count; i++)
   {
      if (small.first[i] < last && first < small.last[i])
         return true;
   }
   return false;
}

/* Their pages are the game's again; none is left. */
static void unlock_small(void)
{
   unsigned i;
   for (i = 0; i < small.count; i++)
      mprotect(small.job[i].rdram + small.first[i], small.last[i] - small.first[i], PROT_READ | PROT_WRITE);
   small.count = small.rows = 0;
   small.ended = false;
}

static void land_small(void)
{
   const unsigned count = small.count, rows = small.rows;
   unsigned i;
   if (count == 0)
      return;
   unlock_small();
   if (!glq_ready())
   {
      lost++;
      return;
   }
   small_landings++;
   glq_wait(glq_collect_rows(&small.sent, &small.picture, SMALL_W, rows, small.pixels));
   for (i = 0; i < count; i++)
   {
      const struct fbcopy *job = &small.job[i];
      uint32_t own[SMALL_W * SMALL_W];     /* put takes rows as wide as the picture */
      int y;
      for (y = 0; y < job->h; y++)
         memcpy(own + y * job->w, small.pixels + (small.at[i] + y) * SMALL_W * 4, job->w * 4);
      job->put(job, (const uint8_t*)own, 0, job->rows, job->rdram + job->address);
   }
}

static void handler(int sig, siginfo_t *info, void *context)
{
   const uint8_t *at = (const uint8_t*)info->si_addr;
   unsigned i;
   for (i = 0; i < small.count; i++)
   {
      const struct fbcopy *job = &small.job[i];
      if (at < job->rdram + small.first[i] || at >= job->rdram + small.last[i])
         continue;
      if (glq_working() && pthread_equal(pthread_self(), drawer))
      {
         glq_settle();             /* as below */
         if (small.count == 0)
            return;
      }
      if (glq_working() && !pthread_equal(pthread_self(), owner))
      {
         unlock_small();
         lost++;
         return;
      }
      if (talk && small_landings < 40)
         fprintf(stderr, "small picture %x: touched at %x\n", job->address, (unsigned)(at - job->rdram));
      land_small();
      return;
   }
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
static void write_edges(struct edge *s)
{
   const struct fbcopy *job = &s->job;
   const struct slot *newest = at_address(job->address);
   const uint32_t end = job->address + job->row_bytes * job->rows;
   const uint32_t part[2][2] = { { job->address, s->first }, { s->last, end } };
   const uint32_t kept = parts_before(job->address);
   unsigned i;
   for (i = 0; i < 2; i++)
   {
      const uint32_t from = part[i][0], to = part[i][1];
      const uint32_t y0 = (from - job->address) / job->row_bytes;
      const uint32_t y1 = (to - job->address + job->row_bytes - 1) / job->row_bytes;
      uint32_t rows[(65536 + 2 * 8192) / 4];
      uint8_t *row0;
      if (to <= from || (y1 - y0) * job->row_bytes + 8 > sizeof(rows) ||
            !part_kept(job, s->first, s->last, s->was, i))
         continue;
      /* With RDRAM's place in a word: pixels are swapped in there. */
      row0 = (uint8_t*)rows + ((job->address + y0 * job->row_bytes) & 7);
      memcpy(row0 + (from - job->address - y0 * job->row_bytes), job->rdram + from, to - from);
      job->put(job, s->pixels, y0, y1, row0 - (size_t)y0 * job->row_bytes);
      memcpy(job->rdram + from, row0 + (from - job->address - y0 * job->row_bytes), to - from);
      if (newest && newest->locked)
         do_fills(newest, from, to);
   }
   parts_after(kept);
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
   if (page > PART || job->rows == 0 || last <= first || job->rows > (uint32_t)job->h || (job->row_bytes & 3))
   {
      refused++;
      return false;
   }

   if (in_small(first, last))
      land_small();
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
   glq_take_picture(&buffer->picture, job->x, job->y, job->src_w, job->src_h, job->w, job->h, 0, job->smooth);

   owner    = pthread_self();
   s->job   = *job;
   s->used  = true;
   s->time  = now;
   s->first = first;
   s->last  = last;
   s->fill_count = 0;
   s->locked = true;
   s->buffer = buffer;
   keep_parts(job, first, last, s->was);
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
      keep_parts(job, first, last, e->was);
      buffer->users++;
   }
   if (++copies % 25 == 0)
      report();
   return true;
}

bool fbcopy_small(const struct fbcopy *job)
{
   const uint32_t end = job->address + job->row_bytes * job->rows;
   uint32_t first, last;
   unsigned i;
   if (!fbcopy_available() || job->w <= 0 || job->w > SMALL_W || job->h <= 0 || job->h > SMALL_W || job->rows != (uint32_t)job->h)
      return false;
   first = (uint32_t)(job->address & ~(page - 1));
   last  = (uint32_t)((end + page - 1) & ~(page - 1));
   for (i = 0; i < SLOTS; i++)
   {
      if (overlap(&slots[i], first, last))
         return false;
   }
   if (small.ended || small.count == SMALLS || small.rows + job->h > SMALL_ROWS)
      land_small();                /* those before it */
   for (i = 0; i < small.count; i++)
   {
      const struct fbcopy *other = &small.job[i];
      if (job->address < other->address + other->row_bytes * other->rows && other->address < end)
      {
         land_small();             /* the same place again: one after the other */
         break;
      }
   }
   if (!small.made)
   {
      small.pixels = (uint8_t*)malloc(SMALL_W * SMALL_ROWS * 4);
      if (!small.pixels)
         return false;
      glq_make_picture(&small.picture, SMALL_W, SMALL_ROWS);
      small.made = true;
   }
   bindFBO(GL_READ_FRAMEBUFFER);
   glq_take_picture(&small.picture, job->x, job->y, job->src_w, job->src_h, job->w, job->h, small.rows, job->smooth);
   owner = pthread_self();
   i = small.count;
   small.job[i]   = *job;
   small.at[i]    = small.rows;
   small.first[i] = first;
   small.last[i]  = last;
   small.rows    += job->h;
   small.count++;
   mprotect(job->rdram + first, last - first, PROT_NONE);
   if (++smalls % 100 == 0)
      report();
   return true;
}

void fbcopy_small_end(void)
{
   if (small.count == 0 || small.ended)
      return;
   small.ended = true;
   glq_send_rows(&small.sent, &small.picture, SMALL_W, small.rows);
}

bool fbcopy_fill(uint32_t address, uint32_t row_bytes, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t value)
{
   unsigned i;
   for (i = 0; i < SLOTS; i++)
   {
      struct slot *s = &slots[i];
      struct fill *f;
      uint32_t kept;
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
      kept = parts_before(address);
      do_fill(&s->job, f, address, s->first);
      do_fill(&s->job, f, s->last, address + row_bytes * s->job.rows);
      parts_after(kept);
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
   land_small();
   for (i = 0; i < SLOTS; i++)
   {
      if (slots[i].locked)
         land(&slots[i]);
   }
}

void fbcopy_reset(bool gl)
{
   unsigned i;
   if (copies || smalls)
      report();
   unlock_small();
   if (small.made && gl)
   {
      glq_drop_rows(&small.sent);
      glq_make_picture(&small.picture, 0, 0);
   }
   free(small.pixels);
   memset(&small, 0, sizeof(small));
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
   copies = landings = lost = refused = alone = smalls = small_landings = 0;
}
#endif
