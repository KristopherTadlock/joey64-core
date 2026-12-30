#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <glsym/glsym.h>
#define GLQ_REAL
#include <glsm/glq.h>
#include <glsm/glbg.h>

#if defined(HAVE_GLQ)
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>

struct glbg_job
{
   struct glbg_job *next;
   GLuint vertex_shader, program;
   char *fragment;
   glbg_writer write;              /* makes it, from the recipe */
   void *recipe;
   char **names;                   /* the attributes', then the uniforms' */
   unsigned *indices;
   unsigned binds, count;
   int *places;
   bool done, dropped, taken, queued;
   enum glbg_rank rank;
};

/* EGL's, without its headers: the frontend has it loaded, or there is nothing to share with */
typedef void *handle;
static handle (*get_display)(void), (*get_context)(void);
static handle (*create_context)(handle, handle, handle, const int32_t*);
static unsigned (*make_current)(handle, handle, handle, handle), (*destroy_context)(handle, handle), (*bind_api)(unsigned);
static unsigned (*query_context)(handle, handle, int32_t, int32_t*), (*choose_config)(handle, const int32_t*, handle*, int32_t, int32_t*);
static unsigned (*query_api)(void);

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  bell  = PTHREAD_COND_INITIALIZER, ready = PTHREAD_COND_INITIALIZER;
enum { THREADS = 2 };
static bool running, stopping, works;
static handle display, context[THREADS];
static pthread_t threads[THREADS];
static unsigned api;
static struct glbg_job *first;    /* by rank */

static void destroy(struct glbg_job *job)
{
   unsigned i;
   if (job->write)
      job->write(job->recipe, false);
   for (i = 0; i < job->binds + job->count; i++)
      free(job->names[i]);
   free(job->names);
   free(job->indices);
   free(job->places);
   free(job->fragment);
   free(job);
}

/* G64N_DUMP=<directory>: each program's sources, to time their compiling apart (.g all modes, .f fixed ones) */
static void dump(const struct glbg_job *job)
{
   static unsigned number;
   const char *directory = getenv("G64N_DUMP");
   char name[512];
   GLint length = 0;
   char *vertex;
   FILE *file;
   if (!directory)
      return;
   glGetShaderiv(job->vertex_shader, GL_SHADER_SOURCE_LENGTH, &length);
   vertex = (char*)calloc(1, length + 1);
   glGetShaderSource(job->vertex_shader, length, NULL, vertex);
   snprintf(name, sizeof(name), "%s/%04u.%c", directory, __atomic_fetch_add(&number, 1, __ATOMIC_RELAXED), job->rank == GLBG_LATER ? 'g' : 'f');
   if ((file = fopen(name, "wb")))
   {
      fprintf(file, "%s\n#####\n%s", vertex, job->fragment);
      fclose(file);
   }
   free(vertex);
}

/* A thread's own vertex shaders. Mesa leaves a shader that its cache knows uncompiled until a link needs it, and two
 * threads that link with the same one then compile it at once: that hangs, or ends in a crash. */
struct vertex_shader
{
   struct vertex_shader *next;
   GLuint shader;
   char source[];
};

static GLuint own_vertex_shader(struct vertex_shader **mine, GLuint shader)
{
   struct vertex_shader *v, *at;
   const GLchar *source;
   GLint length = 0;
   glGetShaderiv(shader, GL_SHADER_SOURCE_LENGTH, &length);
   v = (struct vertex_shader*)calloc(1, sizeof(*v) + (length > 0 ? length : 0) + 1);
   if (!v || length <= 0)
   {
      free(v);
      return shader;
   }
   glGetShaderSource(shader, length, NULL, v->source);
   for (at = *mine; at; at = at->next)
   {
      if (strcmp(at->source, v->source) == 0)
      {
         free(v);
         return at->shader;
      }
   }
   source    = v->source;
   v->shader = glCreateShader(GL_VERTEX_SHADER);
   glShaderSource(v->shader, 1, &source, NULL);
   glCompileShader(v->shader);
   v->next   = *mine;
   *mine     = v;
   return v->shader;
}

static void make(struct glbg_job *job, struct vertex_shader **mine)
{
   const GLchar *source;
   GLint linked = GL_FALSE;
   const GLuint shader = glCreateShader(GL_FRAGMENT_SHADER);
   unsigned i;
   job->fragment = job->write(job->recipe, true);
   job->write    = NULL;
   source        = job->fragment;
   dump(job);
   glShaderSource(shader, 1, &source, NULL);
   glCompileShader(shader);
   job->program = glCreateProgram();
   for (i = 0; i < job->binds; i++)
      glBindAttribLocation(job->program, job->indices[i], job->names[i]);
   glAttachShader(job->program, own_vertex_shader(mine, job->vertex_shader));
   glAttachShader(job->program, shader);
   glLinkProgram(job->program);
   glDeleteShader(shader);
   glGetProgramiv(job->program, GL_LINK_STATUS, &linked);
   if (linked != GL_TRUE)
   {
      glDeleteProgram(job->program);
      job->program = 0;
   }
   else for (i = 0; i < job->count; i++)
      job->places[i] = glGetUniformLocation(job->program, job->names[job->binds + i]);
   glFinish();                     /* the other context may use it from here on */
}

/* The first thread leaves what can wait to the second, so that a long one never holds up a program someone waits for. */
static struct glbg_job **next_for(size_t number)
{
   struct glbg_job **at = &first;
   return *at && (number > 0 || (*at)->rank != GLBG_LATER) ? at : NULL;
}

static void *work(void *argument)
{
   const size_t number = (size_t)argument;
   struct vertex_shader *mine = NULL, *v;
#if defined(__GLIBC__) || defined(__ANDROID__)
   pthread_setname_np(pthread_self(), "gl-programs");
#endif
   setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 5);
   bind_api(api);
   if (!make_current(display, NULL, NULL, context[number]))
      __atomic_store_n(&works, false, __ATOMIC_RELEASE);
   pthread_mutex_lock(&mutex);
   while (!stopping)
   {
      struct glbg_job **at = next_for(number), *job;
      if (!at)
      {
         pthread_cond_wait(&bell, &mutex);
         continue;
      }
      job         = *at;
      *at         = job->next;
      job->queued = false;
      if (!job->dropped)
      {
         pthread_mutex_unlock(&mutex);
         if (works)
            make(job, &mine);
         pthread_mutex_lock(&mutex);
      }
      if (job->dropped)
      {
         if (job->program)
            glDeleteProgram(job->program);
         destroy(job);
      }
      else
      {
         __atomic_store_n(&job->done, true, __ATOMIC_RELEASE);
         pthread_cond_broadcast(&ready);
      }
   }
   pthread_mutex_unlock(&mutex);
   while ((v = mine))
   {
      mine = v->next;
      glDeleteShader(v->shader);
      free(v);
   }
   make_current(display, NULL, NULL, NULL);
   return NULL;
}

/* Ends the first count of the threads. */
static void stop(size_t count)
{
   struct glbg_job *job;
   size_t i;
   pthread_mutex_lock(&mutex);
   stopping = true;
   pthread_cond_broadcast(&bell);
   pthread_mutex_unlock(&mutex);
   for (i = 0; i < count; i++)
   {
      pthread_join(threads[i], NULL);
      destroy_context(display, context[i]);
   }
   running = false;
   /* what is left is done, and failed */
   while ((job = first))
   {
      first       = job->next;
      job->queued = false;
      if (job->dropped)
         destroy(job);
      else
         job->done = true;
   }
}

void glbg_start(void)
{
   enum { CONFIG_ID = 0x3028, MAJOR = 0x3098, MINOR = 0x30FB, NONE = 0x3038, OPENGL_ES_API = 0x30A0 };
   const char *off = getenv("N64_GL_PROGRAMS");
   int32_t id = 0, found = 0, version[3] = { 0, 0, 0 }, wanted[3] = { CONFIG_ID, 0, NONE };
   int32_t attributes[5] = { MAJOR, 3, MINOR, 0, NONE };
   handle config = NULL, share;
   void *egl;
   size_t i;

   glbg_stop();
   if (off && *off == '0')
      return;
#ifdef __ANDROID__
   if (!off)                       /* not tried there yet */
      return;
   egl = dlopen("libEGL.so", RTLD_NOW | RTLD_NOLOAD);
#else
   egl = dlopen("libEGL.so.1", RTLD_NOW | RTLD_NOLOAD);
#endif
   if (!egl)
      return;
#define GET(name, symbol) *(void**)&name = dlsym(egl, symbol)
   GET(get_display, "eglGetCurrentDisplay");
   GET(get_context, "eglGetCurrentContext");
   GET(create_context, "eglCreateContext");
   GET(make_current, "eglMakeCurrent");
   GET(destroy_context, "eglDestroyContext");
   GET(query_context, "eglQueryContext");
   GET(choose_config, "eglChooseConfig");
   GET(bind_api, "eglBindAPI");
   GET(query_api, "eglQueryAPI");
#undef GET
   if (!get_display || !get_context || !create_context || !make_current || !destroy_context || !query_context
         || !choose_config || !bind_api || !query_api)
      return;
   display = get_display();
   share   = get_context();
   api     = query_api();
   if (!display || !share || api != OPENGL_ES_API)
      return;
   /* the same version and config as the frontend's */
   glGetIntegerv(GL_MAJOR_VERSION, &version[0]);
   glGetIntegerv(GL_MINOR_VERSION, &version[1]);
   attributes[1] = version[0] >= 3 ? version[0] : 3;
   attributes[3] = version[1];
   query_context(display, share, CONFIG_ID, &id);
   wanted[1] = id;
   if (id && (!choose_config(display, wanted, &config, 1, &found) || found < 1))
      config = NULL;
   for (i = 0; i < THREADS; i++)
      if (!(context[i] = create_context(display, config, share, attributes)))
      {
         while (i--)
            destroy_context(display, context[i]);
         return;
      }
   stopping = false;
   works    = true;
   running  = true;
   for (i = 0; i < THREADS; i++)
      if (pthread_create(&threads[i], NULL, work, (void*)i) != 0)
         break;
   if (i < THREADS)
   {
      stop(i);
      for (; i < THREADS; i++)
         destroy_context(display, context[i]);
   }
}

void glbg_stop(void)
{
   if (running)
      stop(THREADS);
}

bool glbg_available(void)
{
   return running && __atomic_load_n(&works, __ATOMIC_ACQUIRE);
}

/* Behind those of its rank */
static void queue(struct glbg_job *job)
{
   struct glbg_job **at = &first;
   while (*at && (*at)->rank <= job->rank)
      at = &(*at)->next;
   job->next   = *at;
   job->queued = true;
   *at         = job;
}

struct glbg_job *glbg_program(unsigned vertex_shader, glbg_writer write, void *recipe, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count, enum glbg_rank rank)
{
   struct glbg_job *job = (struct glbg_job*)calloc(1, sizeof(*job));
   unsigned i;
   job->vertex_shader = vertex_shader;
   job->write         = write;
   job->recipe        = recipe;
   job->binds         = binds;
   job->count         = count;
   job->names         = (char**)calloc(binds + count + 1, sizeof(char*));
   job->indices       = (unsigned*)calloc(binds + 1, sizeof(unsigned));
   job->places        = (int*)calloc(count + 1, sizeof(int));
   for (i = 0; i < binds; i++)
   {
      job->names[i]   = strdup(attributes[i]);
      job->indices[i] = indices[i];
   }
   for (i = 0; i < count; i++)
      job->names[binds + i] = strdup(uniforms[i]);
   pthread_mutex_lock(&mutex);
   job->rank = rank;
   queue(job);
   pthread_cond_broadcast(&bell);
   pthread_mutex_unlock(&mutex);
   return job;
}

bool glbg_done(const struct glbg_job *job)
{
   return __atomic_load_n(&job->done, __ATOMIC_ACQUIRE);
}

void glbg_wait(struct glbg_job *job)
{
   pthread_mutex_lock(&mutex);
   if (job->queued && job->rank != GLBG_NOW)
   {
      struct glbg_job **at = &first;
      while (*at != job)
         at = &(*at)->next;
      *at       = job->next;
      job->rank = GLBG_NOW;
      queue(job);
      pthread_cond_broadcast(&bell);
   }
   while (!job->done)
      pthread_cond_wait(&ready, &mutex);
   pthread_mutex_unlock(&mutex);
}

unsigned glbg_result(struct glbg_job *job, const int **places)
{
   job->taken = true;
   if (places)
      *places = job->places;
   return job->program;
}

void glbg_free(struct glbg_job *job)
{
   GLuint unused = 0;
   pthread_mutex_lock(&mutex);
   if (!job->done)
      job->dropped = true;         /* the thread's now */
   else
   {
      if (!job->taken)
         unused = job->program;
      destroy(job);
   }
   pthread_mutex_unlock(&mutex);
   if (unused)
      glq_glDeleteProgram(unused);
}

#else
void glbg_start(void) { }
void glbg_stop(void) { }
bool glbg_available(void) { return false; }
struct glbg_job *glbg_program(unsigned vertex_shader, glbg_writer write, void *recipe, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count, enum glbg_rank rank) { return NULL; }
bool glbg_done(const struct glbg_job *job) { return true; }
void glbg_wait(struct glbg_job *job) { }
unsigned glbg_result(struct glbg_job *job, const int **places) { return 0; }
void glbg_free(struct glbg_job *job) { }
#endif
