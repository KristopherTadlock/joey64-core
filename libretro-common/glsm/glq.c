#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glsym/glsym.h>
#define GLQ_REAL
#include <glsm/glq.h>

#ifdef HAVE_GLQ
#include <dlfcn.h>
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <time.h>
#include <unistd.h>
#include <linux/futex.h>
#include <sys/syscall.h>

#ifndef GL_UNPACK_ROW_LENGTH
#define GL_UNPACK_ROW_LENGTH 0x0CF2
#endif

/* ---- the queue: one writer (the emulator), one reader (the frontend's thread) ---- */

#define RING_BYTES (8u << 20)      /* a power of two */
#define BIGGEST    (RING_BYTES / 4)  /* more than this in one call: wait and hand over the caller's memory */
#define SPINS      600

struct command
{
   void (*run)(const void *args);
   uint64_t bytes;                 /* to the next command */
};

static uint8_t *ring;
static bool glq_on;                /* the emulator's thread is running: queue. Only changes while it's parked */
static uint64_t head;              /* the writer's own */
static struct command *adding;
static volatile bool in_add;       /* between glq_add and glq_commit */
static unsigned unpublished;

static uint64_t published __attribute__((aligned(64)));
static uint32_t reader_sleeps;
static uint32_t reader_bell;
static uint64_t carried_out __attribute__((aligned(64)));
static uint32_t writer_sleeps;
static uint32_t writer_bell;
static uint32_t enter_bell __attribute__((aligned(64)));

static bool leaving, carrying;     /* the reader's own */
static bool started, ended;
static bool ahead;                 /* the emulator is in a frame of glq_go's. The frontend's, as are the next two */
static bool finished;              /* such a frame is there, and not handed over */
static bool was_ahead;
static pthread_t thread;

static void futex_wait(uint32_t *word, uint32_t value)
{
   syscall(SYS_futex, word, FUTEX_WAIT_PRIVATE, value, NULL, NULL, 0);
}

static void futex_wake(uint32_t *word)
{
   syscall(SYS_futex, word, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
}

static inline void relax(void)
{
#if defined(__aarch64__) || defined(__arm__)
   __asm__ __volatile__("yield");
#endif
}

static void ring_bell(uint32_t *sleeps, uint32_t *bell)
{
   __atomic_thread_fence(__ATOMIC_SEQ_CST);
   if (__atomic_load_n(sleeps, __ATOMIC_RELAXED))
   {
      __atomic_add_fetch(bell, 1, __ATOMIC_SEQ_CST);
      futex_wake(bell);
   }
}

static void publish(void)
{
   unpublished = 0;
   __atomic_store_n(&published, head, __ATOMIC_RELEASE);
   ring_bell(&reader_sleeps, &reader_bell);
}

/* Until the reader has carried out everything before `until`. */
static void wait_for(uint64_t until)
{
   unsigned i;
   for (i = 0; i < SPINS; i++)
   {
      if (__atomic_load_n(&carried_out, __ATOMIC_ACQUIRE) >= until)
         return;
      relax();
   }
   for (;;)
   {
      const uint32_t bell = __atomic_load_n(&writer_bell, __ATOMIC_SEQ_CST);
      __atomic_store_n(&writer_sleeps, 1, __ATOMIC_SEQ_CST);
      if (__atomic_load_n(&carried_out, __ATOMIC_SEQ_CST) >= until)
         break;
      futex_wait(&writer_bell, bell);
   }
   __atomic_store_n(&writer_sleeps, 0, __ATOMIC_SEQ_CST);
}

static void run_nothing(const void *args) { (void)args; }

static void *glq_add(void (*run)(const void*), size_t bytes)
{
   const uint64_t need = (sizeof(struct command) + bytes + 15) & ~(uint64_t)15;
   uint64_t at = head & (RING_BYTES - 1);
   const uint64_t skip = at + need > RING_BYTES ? RING_BYTES - at : 0;
   if (head + skip + need > __atomic_load_n(&carried_out, __ATOMIC_ACQUIRE) + RING_BYTES)
   {
      publish();
      wait_for(head + skip + need - RING_BYTES);
   }
   if (skip)
   {
      struct command *c = (struct command*)(ring + at);
      c->run   = run_nothing;
      c->bytes = skip;
      head    += skip;
      at       = 0;
   }
   in_add        = true;
   adding        = (struct command*)(ring + at);
   adding->run   = run;
   adding->bytes = need;
   return adding + 1;
}

static void glq_commit(void)
{
   head  += adding->bytes;
   in_add = false;
   if (++unpublished >= 12)
      publish();
}

/* ---- calls with an answer ---- */

struct call
{
   void (*run)(void *args);
   void *args;
};

static struct { const char *name; unsigned calls; } waits[64];
static int count_waits = -1;

static void x_call(const void *p)
{
   const struct call *c = (const struct call*)p;
   c->run(c->args);
}

static void glq_call(void (*run)(void*), void *args, const char *name)
{
   struct call *c = (struct call*)glq_add(x_call, sizeof(*c));
   c->run  = run;
   c->args = args;
   glq_commit();
   publish();
   wait_for(head);
   if (count_waits)
   {
      unsigned i;
      if (count_waits < 0)
         count_waits = getenv("N64_GL_THREAD_WAITS") != NULL;
      for (i = 0; count_waits && i < 64; i++)
      {
         if (!waits[i].name)
            waits[i].name = name;
         if (waits[i].name == name)
         {
            waits[i].calls++;
            break;
         }
      }
   }
}

bool glq_working(void)
{
   return glq_on;
}

bool glq_ready(void)
{
   return !in_add;
}

void glq_wait(uint64_t until)
{
   if (!glq_on || __atomic_load_n(&carried_out, __ATOMIC_ACQUIRE) >= until)
      return;
   publish();
   wait_for(until);
}

/* ---- the switch between the threads ---- */

static void x_leave(const void *args)
{
   (void)args;
   leaving = true;
}

static void carry_out(void)
{
   uint64_t tail = carried_out;
   leaving  = false;
   carrying = true;
   while (!leaving)
   {
      uint64_t to = __atomic_load_n(&published, __ATOMIC_ACQUIRE);
      unsigned i;
      for (i = 0; to == tail && i < SPINS; i++)
      {
         relax();
         to = __atomic_load_n(&published, __ATOMIC_ACQUIRE);
      }
      while (to == tail)
      {
         const uint32_t bell = __atomic_load_n(&reader_bell, __ATOMIC_SEQ_CST);
         __atomic_store_n(&reader_sleeps, 1, __ATOMIC_SEQ_CST);
         to = __atomic_load_n(&published, __ATOMIC_SEQ_CST);
         if (to == tail)
            futex_wait(&reader_bell, bell);
         __atomic_store_n(&reader_sleeps, 0, __ATOMIC_SEQ_CST);
         to = __atomic_load_n(&published, __ATOMIC_ACQUIRE);
      }
      while (tail != to)
      {
         const struct command *c = (const struct command*)(ring + (tail & (RING_BYTES - 1)));
         const uint64_t bytes = c->bytes;
         c->run(c + 1);
         tail += bytes;
         __atomic_store_n(&carried_out, tail, __ATOMIC_RELEASE);
      }
      ring_bell(&writer_sleeps, &writer_bell);
   }
   carrying = false;
}

static void *thread_main(void *p)
{
   void *(*main_loop)(void*) = (void *(*)(void*))p;
   cpu_set_t all;
   int i;
   /* The frontend may have tied its thread to a core. The two must not share it. */
   CPU_ZERO(&all);
   for (i = 0; i < CPU_SETSIZE && i < sysconf(_SC_NPROCESSORS_CONF); i++)
      CPU_SET(i, &all);
   sched_setaffinity(0, sizeof(all), &all);
   return main_loop(NULL);
}

bool glq_running(void)
{
   return started;
}

static void wake(void)
{
   __atomic_add_fetch(&enter_bell, 1, __ATOMIC_SEQ_CST);
   futex_wake(&enter_bell);
}

void glq_go(void)
{
   if (!started || ended || ahead || finished)
      return;
   glq_on = ahead = was_ahead = true;
   wake();
}

void glq_settle(void)
{
   if (!ahead || carrying)
      return;
   carry_out();
   glq_on   = ahead = false;
   finished = true;
}

void glq_drop(void)
{
   finished = false;
}

bool glq_ahead(void)
{
   return was_ahead;
}

bool glq_idle(void)
{
   return !ahead && !finished;
}

void glq_enter(void *(*main_loop)(void*))
{
   glq_settle();
   if (finished)
   {
      finished = false;
      return;
   }
   if (ended)
      return;
   was_ahead = false;
   glq_on    = true;
   if (!started)
   {
      pthread_attr_t attr;
      if (!ring && posix_memalign((void**)&ring, 64, RING_BYTES) != 0)
         abort();
      pthread_attr_init(&attr);
      pthread_attr_setstacksize(&attr, 8u << 20);
      started = true;
      if (pthread_create(&thread, &attr, thread_main, (void*)main_loop) != 0)
         abort();
      pthread_attr_destroy(&attr);
#if defined(__GLIBC__) || defined(__ANDROID__)
      pthread_setname_np(thread, "n64-emulator");
#endif
   }
   else
      wake();
   carry_out();
   glq_on = false;
}

void glq_leave(bool last)
{
   const uint32_t bell = __atomic_load_n(&enter_bell, __ATOMIC_SEQ_CST);
   ended = last;
   glq_add(x_leave, 0);
   glq_commit();
   publish();
   if (last)
      pthread_exit(NULL);
   while (__atomic_load_n(&enter_bell, __ATOMIC_SEQ_CST) == bell)
      futex_wait(&enter_bell, bell);
}

void glq_join(void)
{
   unsigned i;
   for (i = 0; i < 64 && waits[i].name && count_waits > 0; i++)
      fprintf(stderr, "GL thread: waited %u times for %s\n", waits[i].calls, waits[i].name);
   if (!started || !ended)
      return;
   pthread_join(thread, NULL);
   started = ended = finished = was_ahead = false;
}

/* ---- what the writer knows of the GL state ---- */

#define ATTRIBS 16

static struct
{
   GLuint array_buffer, index_buffer, unpack_buffer, pack_buffer, vertex_array;
   GLint unpack_alignment, unpack_row_length;
   unsigned enabled;               /* vertex array 0's */
   struct
   {
      GLint size;
      GLenum type;
      GLboolean normalized;
      GLsizei stride;
      const uint8_t *memory;       /* the caller's, or NULL for a buffer's */
   } attrib[ATTRIBS];
} now = { .unpack_alignment = 4 };

/* GLES 3.1's, which the headers in use may not have. */
static void (GL_APIENTRYP real_memory_barrier)(GLbitfield);
static void (GL_APIENTRYP real_bind_image)(GLuint, GLuint, GLint, GLboolean, GLint, GLenum, GLenum);
#undef glMemoryBarrier
#undef glBindImageTexture
#define glMemoryBarrier    real_memory_barrier
#define glBindImageTexture real_bind_image

#include "glq_calls.h"

struct a_two { GLuint a, b; };

static void x_bind_buffer(const void *p)
{
   const struct a_two *a = (const struct a_two*)p;
   glBindBuffer(a->a, a->b);
}

void glq_glBindBuffer(GLenum target, GLuint buffer)
{
   struct a_two *a;
   switch (target)
   {
      case GL_ARRAY_BUFFER:         now.array_buffer  = buffer; break;
      case GL_ELEMENT_ARRAY_BUFFER: now.index_buffer  = buffer; break;
      case GL_PIXEL_UNPACK_BUFFER:  now.unpack_buffer = buffer; break;
      case GL_PIXEL_PACK_BUFFER:    now.pack_buffer   = buffer; break;
   }
   if (!glq_on)
   {
      glBindBuffer(target, buffer);
      return;
   }
   a = (struct a_two*)glq_add(x_bind_buffer, sizeof(*a));
   a->a = target;
   a->b = buffer;
   glq_commit();
}

static void x_bind_vertex_array(const void *p) { glBindVertexArray(((const struct a_two*)p)->a); }

void glq_glBindVertexArray(GLuint array)
{
   struct a_two *a;
   now.vertex_array = array;
   if (!glq_on)
   {
      glBindVertexArray(array);
      return;
   }
   a = (struct a_two*)glq_add(x_bind_vertex_array, sizeof(*a));
   a->a = array;
   glq_commit();
}

static void x_enable_attrib(const void *p)
{
   const struct a_two *a = (const struct a_two*)p;
   if (a->b)
      glEnableVertexAttribArray(a->a);
   else
      glDisableVertexAttribArray(a->a);
}

static void enable_attrib(GLuint index, bool enable)
{
   struct a_two args = { index, enable };
   if (now.vertex_array == 0 && index < ATTRIBS)
      now.enabled = enable ? now.enabled | (1u << index) : now.enabled & ~(1u << index);
   if (!glq_on)
      x_enable_attrib(&args);
   else
   {
      *(struct a_two*)glq_add(x_enable_attrib, sizeof(args)) = args;
      glq_commit();
   }
}

void glq_glEnableVertexAttribArray(GLuint index)  { enable_attrib(index, true); }
void glq_glDisableVertexAttribArray(GLuint index) { enable_attrib(index, false); }

struct a_attrib { GLuint index; GLint size; GLenum type; GLboolean normalized; GLsizei stride; const void *pointer; };

static void x_attrib(const void *p)
{
   const struct a_attrib *a = (const struct a_attrib*)p;
   glVertexAttribPointer(a->index, a->size, a->type, a->normalized, a->stride, a->pointer);
}

static GLsizei bytes_of(GLenum type)
{
   switch (type)
   {
      case GL_BYTE: case GL_UNSIGNED_BYTE:
         return 1;
      case GL_SHORT: case GL_UNSIGNED_SHORT: case GL_HALF_FLOAT:
         return 2;
      default:
         return 4;
   }
}

void glq_glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer)
{
   const struct a_attrib args = { index, size, type, normalized, stride, pointer };
   if (now.vertex_array == 0 && index < ATTRIBS)
   {
      now.attrib[index].size       = size;
      now.attrib[index].type       = type;
      now.attrib[index].normalized = normalized;
      now.attrib[index].stride     = stride ? stride : size * bytes_of(type);
      now.attrib[index].memory     = now.array_buffer == 0 ? (const uint8_t*)pointer : NULL;
      if (glq_on && now.attrib[index].memory)
         return;                   /* goes with each draw */
   }
   if (!glq_on)
   {
      x_attrib(&args);
      return;
   }
   *(struct a_attrib*)glq_add(x_attrib, sizeof(args)) = args;
   glq_commit();
}

/* A draw with vertices, and maybe indices, in the caller's memory: they go into the queue with it. */
struct a_draw
{
   GLenum mode, index_type;
   GLint first;
   GLsizei count;
   GLuint array_buffer;
   unsigned attribs, index_at;     /* index_at: 0, or the indices' place in the data */
   const void *indices;
   struct { GLuint index; GLint size; GLenum type; GLboolean normalized; GLsizei stride; unsigned at; } attrib[ATTRIBS];
};

static void x_draw(const void *p)
{
   const struct a_draw *a = (const struct a_draw*)p;
   const uint8_t *data = (const uint8_t*)p;
   unsigned i;
   if (a->attribs)
   {
      if (a->array_buffer)
         glBindBuffer(GL_ARRAY_BUFFER, 0);
      for (i = 0; i < a->attribs; i++)
         glVertexAttribPointer(a->attrib[i].index, a->attrib[i].size, a->attrib[i].type, a->attrib[i].normalized,
               a->attrib[i].stride, data + a->attrib[i].at);
      if (a->array_buffer)
         glBindBuffer(GL_ARRAY_BUFFER, a->array_buffer);
   }
   if (a->index_type)
      glDrawElements(a->mode, a->count, a->index_type, a->index_at ? data + a->index_at : a->indices);
   else
      glDrawArrays(a->mode, a->first, a->count);
}

static void draw(GLenum mode, GLint first, GLsizei count, GLenum index_type, const void *indices)
{
   struct a_draw args;
   const uint8_t *from[ATTRIBS];
   size_t length[ATTRIBS], bytes = sizeof(args), index_bytes = 0;
   unsigned i, n = 0;
   uint32_t lowest = first, highest = first + count - 1;
   uint8_t *data;

   if (count <= 0)
      return;
   args.mode         = mode;
   args.index_type   = index_type;
   args.count        = count;
   args.array_buffer = now.array_buffer;
   args.index_at     = 0;
   args.indices      = indices;

   if (index_type && now.index_buffer == 0 && now.vertex_array == 0)
   {
      index_bytes   = (size_t)count * bytes_of(index_type);
      args.index_at = (unsigned)bytes;
      bytes         = (bytes + index_bytes + 15) & ~(size_t)15;
      lowest  = UINT32_MAX;
      highest = 0;
      for (i = 0; i < (unsigned)count; i++)
      {
         const uint32_t v = index_type == GL_UNSIGNED_BYTE ? ((const uint8_t*)indices)[i] :
            index_type == GL_UNSIGNED_SHORT ? ((const uint16_t*)indices)[i] : ((const uint32_t*)indices)[i];
         lowest  = v < lowest ? v : lowest;
         highest = v > highest ? v : highest;
      }
   }
   /* Indices of the caller's need every vertex from 0 on; without, the first vertex becomes number 0. */
   args.first = 0;
   if (index_type)
      lowest = 0;

   if (now.vertex_array == 0)
   {
      for (i = 0; i < ATTRIBS; i++)
      {
         const uint8_t *memory;
         size_t size;
         unsigned k;
         if (!(now.enabled & (1u << i)) || !now.attrib[i].memory)
            continue;
         memory = now.attrib[i].memory + (size_t)lowest * now.attrib[i].stride;
         size   = (size_t)(highest - lowest) * now.attrib[i].stride + now.attrib[i].size * bytes_of(now.attrib[i].type);
         args.attrib[n].index      = i;
         args.attrib[n].size       = now.attrib[i].size;
         args.attrib[n].type       = now.attrib[i].type;
         args.attrib[n].normalized = now.attrib[i].normalized;
         args.attrib[n].stride     = now.attrib[i].stride;
         from[n]   = memory;
         length[n] = size;
         /* Interleaved with one already there? */
         for (k = 0; k < n; k++)
         {
            if (length[k] && args.attrib[k].stride == args.attrib[n].stride &&
                memory >= from[k] - args.attrib[k].stride && memory < from[k] + args.attrib[k].stride)
               break;
         }
         if (k < n)
         {
            const uint8_t *begin = memory < from[k] ? memory : from[k];
            const uint8_t *end   = memory + size > from[k] + length[k] ? memory + size : from[k] + length[k];
            from[k]   = begin;
            length[k] = end - begin;
            length[n] = 0;
         }
         n++;
      }
   }
   args.attribs = n;
   if (n == 0)
      args.first = first;
   {
      size_t at[ATTRIBS];
      for (i = 0; i < n; i++)
      {
         if (!length[i])
            continue;
         at[i]  = bytes;
         bytes += (length[i] + 15) & ~(size_t)15;
      }
      for (i = 0; i < n; i++)
      {
         const uint8_t *memory = now.attrib[args.attrib[i].index].memory + (size_t)lowest * args.attrib[i].stride;
         unsigned k;
         for (k = 0; k < n; k++)
         {
            if (length[k] && args.attrib[k].stride == args.attrib[i].stride && memory >= from[k] && memory < from[k] + length[k])
            {
               args.attrib[i].at = (unsigned)(at[k] + (memory - from[k]));
               break;
            }
         }
      }
      data = (uint8_t*)glq_add(x_draw, bytes);
      memcpy(data, &args, sizeof(args));
      if (index_bytes)
         memcpy(data + args.index_at, indices, index_bytes);
      for (i = 0; i < n; i++)
      {
         if (length[i])
            memcpy(data + at[i], from[i], length[i]);
      }
   }
   glq_commit();
   publish();
}

void glq_glDrawArrays(GLenum mode, GLint first, GLsizei count)
{
   if (glq_on)
      draw(mode, first, count, 0, NULL);
   else
      glDrawArrays(mode, first, count);
}

void glq_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices)
{
   if (glq_on)
      draw(mode, 0, count, type, indices);
   else
      glDrawElements(mode, count, type, indices);
}

/* ---- buffers and pictures ---- */

struct a_data { GLenum target, usage; GLintptr offset; GLsizeiptr size; const void *data; bool here; };

static void x_buffer_data(const void *p)
{
   const struct a_data *a = (const struct a_data*)p;
   glBufferData(a->target, a->size, a->here ? (const void*)(a + 1) : a->data, a->usage);
}

static void x_buffer_sub_data(const void *p)
{
   const struct a_data *a = (const struct a_data*)p;
   glBufferSubData(a->target, a->offset, a->size, a->here ? (const void*)(a + 1) : a->data);
}

static void with_data(void (*run)(const void*), struct a_data args)
{
   struct a_data *a;
   args.here = args.data != NULL && args.size <= (GLsizeiptr)BIGGEST;
   a = (struct a_data*)glq_add(run, sizeof(*a) + (args.here ? args.size : 0));
   *a = args;
   if (args.here)
      memcpy(a + 1, args.data, args.size);
   glq_commit();
   if (args.data != NULL && !args.here)
   {
      publish();
      wait_for(head);
   }
}

void glq_glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage)
{
   const struct a_data args = { target, usage, 0, size, data, false };
   if (glq_on)
      with_data(x_buffer_data, args);
   else
      glBufferData(target, size, data, usage);
}

void glq_glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data)
{
   const struct a_data args = { target, 0, offset, size, data, false };
   if (glq_on)
      with_data(x_buffer_sub_data, args);
   else
      glBufferSubData(target, offset, size, data);
}

static void x_pixel_store(const void *p) { glPixelStorei(((const struct a_two*)p)->a, (GLint)((const struct a_two*)p)->b); }

void glq_glPixelStorei(GLenum pname, GLint param)
{
   struct a_two *a;
   if (pname == GL_UNPACK_ALIGNMENT)
      now.unpack_alignment = param;
   else if (pname == GL_UNPACK_ROW_LENGTH)
      now.unpack_row_length = param;
   if (!glq_on)
   {
      glPixelStorei(pname, param);
      return;
   }
   a = (struct a_two*)glq_add(x_pixel_store, sizeof(*a));
   a->a = pname;
   a->b = (GLuint)param;
   glq_commit();
}

/* The bytes of a picture in the caller's memory; 0 when this format isn't known here. */
static size_t picture_bytes(GLsizei width, GLsizei height, GLenum format, GLenum type)
{
   size_t pixel, row;
   if (width <= 0 || height <= 0)
      return 0;
   switch (type)
   {
      case GL_UNSIGNED_SHORT_5_6_5: case GL_UNSIGNED_SHORT_4_4_4_4: case GL_UNSIGNED_SHORT_5_5_5_1:
         pixel = 2;
         break;
      case GL_UNSIGNED_INT_2_10_10_10_REV: case GL_UNSIGNED_INT_24_8: case GL_UNSIGNED_INT_10F_11F_11F_REV:
      case GL_UNSIGNED_INT_5_9_9_9_REV:
         pixel = 4;
         break;
      default:
         switch (format)
         {
            case GL_RED: case GL_RED_INTEGER: case GL_ALPHA: case GL_LUMINANCE: case GL_DEPTH_COMPONENT:
               pixel = 1;
               break;
            case GL_RG: case GL_RG_INTEGER: case GL_LUMINANCE_ALPHA:
               pixel = 2;
               break;
            case GL_RGB: case GL_RGB_INTEGER:
               pixel = 3;
               break;
            case GL_RGBA: case GL_RGBA_INTEGER: case 0x80E1: /* BGRA */
               pixel = 4;
               break;
            default:
               return 0;
         }
         pixel *= bytes_of(type);
   }
   row = (size_t)(now.unpack_row_length > 0 ? now.unpack_row_length : width) * pixel;
   row = (row + now.unpack_alignment - 1) / now.unpack_alignment * now.unpack_alignment;
   return row * (height - 1) + width * pixel;
}

struct a_picture
{
   GLenum target, format, type;
   GLint level, internalformat, x, y, border;
   GLsizei width, height;
   const void *pixels;
   bool here, whole;
};

static void x_picture(const void *p)
{
   const struct a_picture *a = (const struct a_picture*)p;
   const void *pixels = a->here ? (const void*)(a + 1) : a->pixels;
   if (a->whole)
      glTexImage2D(a->target, a->level, a->internalformat, a->width, a->height, a->border, a->format, a->type, pixels);
   else
      glTexSubImage2D(a->target, a->level, a->x, a->y, a->width, a->height, a->format, a->type, pixels);
}

static void picture(struct a_picture args)
{
   const bool memory  = now.unpack_buffer == 0 && args.pixels != NULL;
   const size_t bytes = memory ? picture_bytes(args.width, args.height, args.format, args.type) : 0;
   struct a_picture *a;
   if (!glq_on)
   {
      x_picture(&args);
      return;
   }
   args.here = bytes > 0 && bytes <= BIGGEST;
   a = (struct a_picture*)glq_add(x_picture, sizeof(*a) + (args.here ? bytes : 0));
   *a = args;
   if (args.here)
      memcpy(a + 1, args.pixels, bytes);
   glq_commit();
   if (memory && !args.here)
   {
      publish();
      wait_for(head);
   }
}

void glq_glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border,
      GLenum format, GLenum type, const void *pixels)
{
   const struct a_picture args = { target, format, type, level, internalformat, 0, 0, border, width, height, pixels, false, true };
   picture(args);
}

void glq_glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height,
      GLenum format, GLenum type, const void *pixels)
{
   const struct a_picture args = { target, format, type, level, 0, xoffset, yoffset, 0, width, height, pixels, false, false };
   picture(args);
}

struct a_read { GLint x, y; GLsizei width, height; GLenum format, type; void *pixels; };

static void x_read(const void *p)
{
   const struct a_read *a = (const struct a_read*)p;
   glReadPixels(a->x, a->y, a->width, a->height, a->format, a->type, a->pixels);
}

void glq_glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels)
{
   const struct a_read args = { x, y, width, height, format, type, pixels };
   if (!glq_on)
   {
      x_read(&args);
      return;
   }
   *(struct a_read*)glq_add(x_read, sizeof(args)) = args;
   glq_commit();
   publish();
   if (now.pack_buffer == 0)
      wait_for(head);
}

/* ---- pictures kept on the GPU ---- */

struct s_picture { struct glq_picture *p; int w, h; };

static void y_picture(void *args)
{
   const struct s_picture *a = (const struct s_picture*)args;
   struct glq_picture *p     = a->p;
   GLint texture, draw;
   if (p->framebuffer)
      glDeleteFramebuffers(1, &p->framebuffer);
   if (p->texture)
      glDeleteTextures(1, &p->texture);
   p->framebuffer = p->texture = 0;
   if (a->w == 0)
      return;
   glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
   glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
   glGenTextures(1, &p->texture);
   glBindTexture(GL_TEXTURE_2D, p->texture);
   glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, a->w, a->h);
   glBindTexture(GL_TEXTURE_2D, texture);
   glGenFramebuffers(1, &p->framebuffer);
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, p->framebuffer);
   glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, p->texture, 0);
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, draw);
}

void glq_make_picture(struct glq_picture *p, int w, int h)
{
   struct s_picture a = { p, w, h };
   if (glq_on)
      glq_call(y_picture, &a, "a picture's texture");
   else
      y_picture(&a);
}

struct a_take { struct glq_picture *p; GLint x, y, src_w, src_h, w, h, to_y; bool smooth; };

static void x_take(const void *args)
{
   const struct a_take *a  = (const struct a_take*)args;
   const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
   GLint draw;
   glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
   if (scissor)
      glDisable(GL_SCISSOR_TEST);
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, a->p->framebuffer);
   glBlitFramebuffer(a->x, a->y, a->x + a->src_w, a->y + a->src_h, 0, a->to_y, a->w, a->to_y + a->h,
         GL_COLOR_BUFFER_BIT, a->smooth ? GL_LINEAR : GL_NEAREST);
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, draw);
   if (scissor)
      glEnable(GL_SCISSOR_TEST);
}

void glq_take_picture(struct glq_picture *p, int x, int y, int src_w, int src_h, int w, int h, int to_y, bool smooth)
{
   const struct a_take args = { p, x, y, src_w, src_h, w, h, to_y, smooth };
   if (!glq_on)
   {
      x_take(&args);
      return;
   }
   *(struct a_take*)glq_add(x_take, sizeof(args)) = args;
   glq_commit();
   publish();
}

/* glReadPixels has Panfrost sort the tiles of a picture into rows on the CPU, pixel by pixel: 13 ms for 320x240 on a
 * Cortex-A55. A compute shader leaves the rows in a buffer instead, and they only have to be copied. */

#define READER_ROWS 32             /* fewer aren't worth it */

#define X_COMPUTE_SHADER         0x91B9
#define X_SHADER_STORAGE_BUFFER  0x90D2
#define X_STORAGE_BUFFER_BINDING 0x90D3
#define X_BUFFER_UPDATE_BARRIER  0x00000200

static struct
{
   int state;                      /* 0: not tried, 1: works, -1: doesn't */
   GLuint program, buffer, sampler;
   GLint place;
   long bytes;
   void (GL_APIENTRYP dispatch)(GLuint, GLuint, GLuint);
   void (GL_APIENTRYP barrier)(GLbitfield);
} reader;

static bool have_reader(void)
{
   static const GLchar *source =
      "#version 310 es\n"
      "layout(local_size_x = 16, local_size_y = 4) in;\n"
      "precision highp float;\n"
      "uniform highp sampler2D picture;\n"
      "uniform highp ivec3 rows;\n"       /* width, first, number */
      "layout(std430, binding = 0) writeonly buffer Out { highp uint pixels[]; };\n"
      "void main() {\n"
      "  ivec2 p = ivec2(gl_GlobalInvocationID.xy);\n"
      "  if (p.x < rows.x && p.y < rows.z)\n"
      "    pixels[p.y * rows.x + p.x] = packUnorm4x8(texelFetch(picture, ivec2(p.x, p.y + rows.y), 0));\n"
      "}\n";
   typedef void *(*get_proc)(const char *name);
   const char *env = getenv("N64_GL_READER");
   GLint major = 0, minor = 0, ok = GL_FALSE;
   get_proc get;
   void *egl;
   GLuint shader;
   if (reader.state)
      return reader.state > 0;
   reader.state = -1;
   if (env && *env == '0')
      return false;
   glGetIntegerv(GL_MAJOR_VERSION, &major);
   glGetIntegerv(GL_MINOR_VERSION, &minor);
#ifdef __ANDROID__
   egl = dlopen("libEGL.so", RTLD_NOW | RTLD_NOLOAD);
#else
   egl = dlopen("libEGL.so.1", RTLD_NOW | RTLD_NOLOAD);
#endif
   get = egl ? (get_proc)dlsym(egl, "eglGetProcAddress") : NULL;
   if (!get || major < 3 || (major == 3 && minor < 1) || !strstr((const char*)glGetString(GL_VERSION), "OpenGL ES"))
      return false;
   reader.dispatch = (void (GL_APIENTRYP)(GLuint, GLuint, GLuint))get("glDispatchCompute");
   reader.barrier  = (void (GL_APIENTRYP)(GLbitfield))get("glMemoryBarrier");
   if (!reader.dispatch || !reader.barrier)
      return false;
   shader = glCreateShader(X_COMPUTE_SHADER);
   glShaderSource(shader, 1, &source, NULL);
   glCompileShader(shader);
   reader.program = glCreateProgram();
   glAttachShader(reader.program, shader);
   glLinkProgram(reader.program);
   glDeleteShader(shader);
   glGetProgramiv(reader.program, GL_LINK_STATUS, &ok);
   if (!ok)
   {
      glDeleteProgram(reader.program);
      return false;
   }
   reader.place = glGetUniformLocation(reader.program, "rows");   /* the sampler stays at unit 0 */
   glGenBuffers(1, &reader.buffer);
   glGenSamplers(1, &reader.sampler);
   glSamplerParameteri(reader.sampler, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
   glSamplerParameteri(reader.sampler, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
   reader.state = 1;
   return true;
}

static void y_forget(void *args)
{
   (void)args;
   if (reader.state > 0)
   {
      glDeleteProgram(reader.program);
      glDeleteBuffers(1, &reader.buffer);
      glDeleteSamplers(1, &reader.sampler);
   }
}

void glq_forget_reader(bool gl)
{
   if (gl && glq_on)
      glq_call(y_forget, NULL, "the reader");
   else if (gl)
      y_forget(NULL);
   memset(&reader, 0, sizeof(reader));
}

/* has the GPU leave the rows in the buffer; nobody waits */
static bool send_rows(GLuint picture, GLint w, GLint row, GLint rows, GLuint buffer, long *have)
{
   const long bytes = (long)w * rows * 4;
   GLint program, unit, texture, sampler, storage, storage_0;
   if (!have_reader())
      return false;
   glGetIntegerv(GL_CURRENT_PROGRAM, &program);
   glGetIntegerv(GL_ACTIVE_TEXTURE, &unit);
   glActiveTexture(GL_TEXTURE0);
   glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
   glGetIntegerv(GL_SAMPLER_BINDING, &sampler);
   glGetIntegerv(X_STORAGE_BUFFER_BINDING, &storage);
   glGetIntegeri_v(X_STORAGE_BUFFER_BINDING, 0, &storage_0);

   glBindBuffer(X_SHADER_STORAGE_BUFFER, buffer);
   if (bytes > *have)
   {
      glBufferData(X_SHADER_STORAGE_BUFFER, bytes, NULL, GL_STREAM_READ);
      *have = bytes;
   }
   glBindBufferBase(X_SHADER_STORAGE_BUFFER, 0, buffer);
   glBindTexture(GL_TEXTURE_2D, picture);
   glBindSampler(0, reader.sampler);
   glUseProgram(reader.program);
   glUniform3i(reader.place, w, row, rows);
   reader.dispatch((w + 15) / 16, (rows + 3) / 4, 1);
   reader.barrier(X_BUFFER_UPDATE_BARRIER);

   glUseProgram(program);
   glBindSampler(0, sampler);
   glBindTexture(GL_TEXTURE_2D, texture);
   glActiveTexture(unit);
   glBindBufferBase(X_SHADER_STORAGE_BUFFER, 0, storage_0);
   glBindBuffer(X_SHADER_STORAGE_BUFFER, storage);
   return true;
}

static bool copy_rows(GLuint buffer, GLsizeiptr bytes, void *to)
{
   const void *from;
   GLint storage;
   glGetIntegerv(X_STORAGE_BUFFER_BINDING, &storage);
   glBindBuffer(X_SHADER_STORAGE_BUFFER, buffer);
   from = glMapBufferRange(X_SHADER_STORAGE_BUFFER, 0, bytes, GL_MAP_READ_BIT);
   if (from)
   {
      memcpy(to, from, bytes);
      glUnmapBuffer(X_SHADER_STORAGE_BUFFER);
   }
   glBindBuffer(X_SHADER_STORAGE_BUFFER, storage);
   return from != NULL;
}

static bool read_rows(GLuint picture, GLint w, GLint row, GLint rows, void *to)
{
   return rows >= READER_ROWS && have_reader() && send_rows(picture, w, row, rows, reader.buffer, &reader.bytes)
         && copy_rows(reader.buffer, (GLsizeiptr)w * rows * 4, to);
}

struct a_fetch { struct glq_picture *p; GLint w, row, rows; void *to; };

static void x_fetch(const void *args)
{
   const struct a_fetch *a = (const struct a_fetch*)args;
   GLint read, pack;
   if (read_rows(a->p->texture, a->w, a->row, a->rows, a->to))
      return;
   glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read);
   glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pack);
   glBindFramebuffer(GL_READ_FRAMEBUFFER, a->p->framebuffer);
   if (pack)
      glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
   glReadPixels(0, a->row, a->w, a->rows, GL_RGBA, GL_UNSIGNED_BYTE, a->to);
   if (pack)
      glBindBuffer(GL_PIXEL_PACK_BUFFER, pack);
   glBindFramebuffer(GL_READ_FRAMEBUFFER, read);
}

uint64_t glq_fetch_picture(struct glq_picture *p, int w, int row, int rows, void *to)
{
   const struct a_fetch args = { p, w, row, rows, to };
   if (!glq_on)
   {
      x_fetch(&args);
      return 0;
   }
   *(struct a_fetch*)glq_add(x_fetch, sizeof(args)) = args;
   glq_commit();
   return head;
}

/* The same in two steps, for what is looked at later. */
struct a_send { struct glq_picture *p; struct glq_rows *r; GLint w, rows; void *to; };

static void x_send_rows(const void *args)
{
   const struct a_send *a = (const struct a_send*)args;
   if (have_reader())
   {
      if (!a->r->buffer)
         glGenBuffers(1, &a->r->buffer);
      a->r->sent = send_rows(a->p->texture, a->w, 0, a->rows, a->r->buffer, &a->r->bytes);
   }
   glFlush();                      /* now, not with whatever comes next */
}

static void x_collect_rows(const void *args)
{
   const struct a_send *a = (const struct a_send*)args;
   const struct a_fetch rows = { a->p, a->w, 0, a->rows, a->to };
   if (!a->r->sent || !copy_rows(a->r->buffer, (GLsizeiptr)a->w * a->rows * 4, a->to))
      x_fetch(&rows);
   a->r->sent = false;
}

void glq_send_rows(struct glq_rows *r, struct glq_picture *p, int w, int rows)
{
   const struct a_send args = { p, r, w, rows, NULL };
   if (!glq_on)
   {
      x_send_rows(&args);
      return;
   }
   *(struct a_send*)glq_add(x_send_rows, sizeof(args)) = args;
   glq_commit();
   publish();
}

uint64_t glq_collect_rows(struct glq_rows *r, struct glq_picture *p, int w, int rows, void *to)
{
   const struct a_send args = { p, r, w, rows, to };
   if (!glq_on)
   {
      x_collect_rows(&args);
      return 0;
   }
   *(struct a_send*)glq_add(x_collect_rows, sizeof(args)) = args;
   glq_commit();
   return head;
}

static void y_drop_rows(void *args)
{
   struct glq_rows *r = (struct glq_rows*)args;
   if (r->buffer)
      glDeleteBuffers(1, &r->buffer);
   memset(r, 0, sizeof(*r));
}

void glq_drop_rows(struct glq_rows *r)
{
   if (glq_on)
      glq_call(y_drop_rows, r, "rows of a picture");
   else
      y_drop_rows(r);
}

/* ---- names: some are kept ready, so making an object waits only now and then ---- */

#define READY 64

struct names
{
   void (GL_APIENTRYP gen)(GLsizei n, GLuint *names);
   const char *what;
   GLuint ready[READY];
   unsigned left;
};

static void y_gen(void *p)
{
   struct names *names = (struct names*)p;
   names->gen(READY, names->ready);
}

static void take(struct names *names, GLsizei n, GLuint *out)
{
   GLsizei i;
   for (i = 0; i < n; i++)
   {
      if (names->left == 0)
      {
         glq_call(y_gen, names, names->what);
         names->left = READY;
      }
      out[i] = names->ready[READY - names->left--];
   }
}

#define NAMES(function) \
void glq_##function(GLsizei n, GLuint *names) \
{ \
   static struct names ready; \
   if (!glq_on) \
   { \
      function(n, names); \
      return; \
   } \
   ready.gen  = function; \
   ready.what = #function; \
   take(&ready, n, names); \
}

NAMES(glGenTextures)
NAMES(glGenBuffers)
NAMES(glGenFramebuffers)
NAMES(glGenRenderbuffers)
NAMES(glGenVertexArrays)

/* Asking would wait for the whole queue. */
GLenum glq_glGetError(void)
{
   return glq_on ? GL_NO_ERROR : glGetError();
}

/* ---- extensions ---- */

struct s_storage { GLenum target; GLsizeiptr size; const void *data; GLbitfield flags; };
struct s_base_vertex { GLenum mode; GLuint start, end; GLsizei count; GLenum type; const void *indices; GLint basevertex; };
struct s_copy_image { GLuint a; GLenum b; GLint c, d, e, f; GLuint g; GLenum h; GLint i, j, k, l; GLsizei m, n, o; };

static void (GL_APIENTRYP real_storage)(GLenum, GLsizeiptr, const void*, GLbitfield);
static void (GL_APIENTRYP real_base_vertex)(GLenum, GLuint, GLuint, GLsizei, GLenum, const void*, GLint);
static void (GL_APIENTRYP real_copy_image)(GLuint, GLenum, GLint, GLint, GLint, GLint, GLuint, GLenum, GLint, GLint, GLint, GLint,
      GLsizei, GLsizei, GLsizei);
static void (GL_APIENTRYP real_enablei)(GLenum, GLuint);
static void (GL_APIENTRYP real_disablei)(GLenum, GLuint);
static GLboolean (GL_APIENTRYP real_unmap)(GLenum);
static void *(GL_APIENTRYP real_map)(GLenum, GLenum);

static void y_storage(void *p)
{
   const struct s_storage *a = (const struct s_storage*)p;
   real_storage(a->target, a->size, a->data, a->flags);
}

static void GL_APIENTRY q_storage(GLenum target, GLsizeiptr size, const void *data, GLbitfield flags)
{
   struct s_storage a = { target, size, data, flags };
   if (glq_on)
      glq_call(y_storage, &a, "glBufferStorage");
   else
      y_storage(&a);
}

static void x_base_vertex(const void *p)
{
   const struct s_base_vertex *a = (const struct s_base_vertex*)p;
   real_base_vertex(a->mode, a->start, a->end, a->count, a->type, a->indices, a->basevertex);
}

static void GL_APIENTRY q_base_vertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices,
      GLint basevertex)
{
   const struct s_base_vertex a = { mode, start, end, count, type, indices, basevertex };
   if (!glq_on)
   {
      x_base_vertex(&a);
      return;
   }
   *(struct s_base_vertex*)glq_add(x_base_vertex, sizeof(a)) = a;
   glq_commit();
   publish();
}

static void x_copy_image(const void *p)
{
   const struct s_copy_image *q = (const struct s_copy_image*)p;
   real_copy_image(q->a, q->b, q->c, q->d, q->e, q->f, q->g, q->h, q->i, q->j, q->k, q->l, q->m, q->n, q->o);
}

static void GL_APIENTRY q_copy_image(GLuint a, GLenum b, GLint c, GLint d, GLint e, GLint f, GLuint g, GLenum h, GLint i, GLint j,
      GLint k, GLint l, GLsizei m, GLsizei n, GLsizei o)
{
   const struct s_copy_image q = { a, b, c, d, e, f, g, h, i, j, k, l, m, n, o };
   if (!glq_on)
   {
      x_copy_image(&q);
      return;
   }
   *(struct s_copy_image*)glq_add(x_copy_image, sizeof(q)) = q;
   glq_commit();
}

static void x_enablei(const void *p)  { real_enablei(((const struct a_two*)p)->a, ((const struct a_two*)p)->b); }
static void x_disablei(const void *p) { real_disablei(((const struct a_two*)p)->a, ((const struct a_two*)p)->b); }

static void two(void (*run)(const void*), GLuint a, GLuint b)
{
   const struct a_two args = { a, b };
   if (!glq_on)
   {
      run(&args);
      return;
   }
   *(struct a_two*)glq_add(run, sizeof(args)) = args;
   glq_commit();
}

static void GL_APIENTRY q_enablei(GLenum cap, GLuint index)  { two(x_enablei, cap, index); }
static void GL_APIENTRY q_disablei(GLenum cap, GLuint index) { two(x_disablei, cap, index); }

static void x_unmap(const void *p) { real_unmap(((const struct a_two*)p)->a); }

static GLboolean GL_APIENTRY q_unmap(GLenum target)
{
   two(x_unmap, target, 0);
   return GL_TRUE;
}

struct s_map { GLenum target, access; void *result; };
static void y_map(void *p) { struct s_map *a = (struct s_map*)p; a->result = real_map(a->target, a->access); }

static void *GL_APIENTRY q_map(GLenum target, GLenum access)
{
   struct s_map a = { target, access, NULL };
   if (glq_on)
      glq_call(y_map, &a, "glMapBuffer");
   else
      y_map(&a);
   return a.result;
}

static void (GL_APIENTRYP real_texture_barrier)(void);
static void (GL_APIENTRYP real_storage_multisample)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLboolean);

static void x_texture_barrier(const void *p) { (void)p; real_texture_barrier(); }
static void GL_APIENTRY q_texture_barrier(void) { two(x_texture_barrier, 0, 0); }

struct s_multisample { GLenum target, format; GLsizei samples, width, height; GLboolean fixed; };
static void y_storage_multisample(void *p)
{
   const struct s_multisample *a = (const struct s_multisample*)p;
   real_storage_multisample(a->target, a->samples, a->format, a->width, a->height, a->fixed);
}

static void GL_APIENTRY q_storage_multisample(GLenum target, GLsizei samples, GLenum format, GLsizei width, GLsizei height, GLboolean fixed)
{
   struct s_multisample a = { target, format, samples, width, height, fixed };
   if (glq_on)
      glq_call(y_storage_multisample, &a, "glTexStorage2DMultisample");
   else
      y_storage_multisample(&a);
}

static void (GL_APIENTRYP real_attrib_1f)(GLuint, GLfloat);
static void GL_APIENTRY q_attrib_1f(GLuint index, GLfloat x) { glq_glVertexAttrib4f(index, x, 0.0f, 0.0f, 1.0f); }

void *glq_proc(const char *name, void *proc)
{
   if (!proc)
      return NULL;
#define PROC(n, real, queued) \
   if (!strcmp(name, n)) \
   { \
      *(void**)&real = proc; \
      return (void*)queued; \
   }
   PROC("glBufferStorageEXT", real_storage, q_storage)
   PROC("glBufferStorage", real_storage, q_storage)
   PROC("glDrawRangeElementsBaseVertex", real_base_vertex, q_base_vertex)
   PROC("glDrawRangeElementsBaseVertexEXT", real_base_vertex, q_base_vertex)
   PROC("glCopyImageSubData", real_copy_image, q_copy_image)
   PROC("glCopyImageSubDataEXT", real_copy_image, q_copy_image)
   PROC("glVertexAttrib1f", real_attrib_1f, q_attrib_1f)
   PROC("glTextureBarrier", real_texture_barrier, q_texture_barrier)
   PROC("glTextureBarrierNV", real_texture_barrier, q_texture_barrier)
   PROC("glTexStorage2DMultisample", real_storage_multisample, q_storage_multisample)
   PROC("glEnablei", real_enablei, q_enablei)
   PROC("glDisablei", real_disablei, q_disablei)
   PROC("glEnableiEXT", real_enablei, q_enablei)
   PROC("glDisableiEXT", real_disablei, q_disablei)
   PROC("glUnmapBufferOES", real_unmap, q_unmap)
   PROC("glUnmapBuffer", real_unmap, q_unmap)
   PROC("glMapBufferOES", real_map, q_map)
   PROC("glMemoryBarrier", real_memory_barrier, glq_glMemoryBarrier)
   PROC("glBindImageTexture", real_bind_image, glq_glBindImageTexture)
#undef PROC
   {
      void *queued = known_proc(name);
      if (!queued && getenv("N64_GL_THREAD_WAITS") != NULL)
         fprintf(stderr, "GL thread: %s is not queued\n", name);
      return queued ? queued : proc;
   }
}
#endif
