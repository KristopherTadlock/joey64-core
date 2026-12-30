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
   char **names;                   /* the attributes', then the uniforms' */
   unsigned *indices;
   unsigned binds, count;
   int *places;
   bool done, dropped, taken;
};

/* EGL's, without its headers: the frontend has it loaded, or there is nothing to share with */
typedef void *handle;
static handle (*get_display)(void), (*get_context)(void);
static handle (*create_context)(handle, handle, handle, const int32_t*);
static unsigned (*make_current)(handle, handle, handle, handle), (*destroy_context)(handle, handle), (*bind_api)(unsigned);
static unsigned (*query_context)(handle, handle, int32_t, int32_t*), (*choose_config)(handle, const int32_t*, handle*, int32_t, int32_t*);
static unsigned (*query_api)(void);

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  bell  = PTHREAD_COND_INITIALIZER;
static pthread_t thread;
static bool running, stopping, works;
static handle display, context;
static unsigned api;
static struct glbg_job *first, **last = &first;

static void destroy(struct glbg_job *job)
{
   unsigned i;
   for (i = 0; i < job->binds + job->count; i++)
      free(job->names[i]);
   free(job->names);
   free(job->indices);
   free(job->places);
   free(job->fragment);
   free(job);
}

static void make(struct glbg_job *job)
{
   const GLchar *source = job->fragment;
   GLint linked = GL_FALSE;
   const GLuint shader = glCreateShader(GL_FRAGMENT_SHADER);
   unsigned i;
   glShaderSource(shader, 1, &source, NULL);
   glCompileShader(shader);
   job->program = glCreateProgram();
   for (i = 0; i < job->binds; i++)
      glBindAttribLocation(job->program, job->indices[i], job->names[i]);
   glAttachShader(job->program, job->vertex_shader);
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

static void *work(void *unused)
{
   (void)unused;
#if defined(__GLIBC__) || defined(__ANDROID__)
   pthread_setname_np(pthread_self(), "gl-programs");
#endif
   setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 5);
   bind_api(api);
   works = make_current(display, NULL, NULL, context) != 0;
   pthread_mutex_lock(&mutex);
   while (!stopping)
   {
      struct glbg_job *job = first;
      if (!job)
      {
         pthread_cond_wait(&bell, &mutex);
         continue;
      }
      first = job->next;
      if (!first)
         last = &first;
      if (!job->dropped)
      {
         pthread_mutex_unlock(&mutex);
         if (works)
            make(job);
         pthread_mutex_lock(&mutex);
      }
      if (job->dropped)
      {
         if (job->program)
            glDeleteProgram(job->program);
         destroy(job);
      }
      else
         __atomic_store_n(&job->done, true, __ATOMIC_RELEASE);
   }
   pthread_mutex_unlock(&mutex);
   make_current(display, NULL, NULL, NULL);
   return NULL;
}

void glbg_start(void)
{
   enum { CONFIG_ID = 0x3028, MAJOR = 0x3098, MINOR = 0x30FB, NONE = 0x3038, OPENGL_ES_API = 0x30A0 };
   const char *off = getenv("N64_GL_PROGRAMS");
   int32_t id = 0, found = 0, version[3] = { 0, 0, 0 }, wanted[3] = { CONFIG_ID, 0, NONE };
   int32_t attributes[5] = { MAJOR, 3, MINOR, 0, NONE };
   handle config = NULL, share;
   void *egl;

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
   context = create_context(display, config, share, attributes);
   if (!context)
      return;
   stopping = false;
   works    = true;
   running  = pthread_create(&thread, NULL, work, NULL) == 0;
   if (!running)
      destroy_context(display, context);
}

void glbg_stop(void)
{
   struct glbg_job *job;
   if (!running)
      return;
   pthread_mutex_lock(&mutex);
   stopping = true;
   pthread_cond_signal(&bell);
   pthread_mutex_unlock(&mutex);
   pthread_join(thread, NULL);
   destroy_context(display, context);
   running = false;
   /* what is left is done, and failed */
   while ((job = first))
   {
      first = job->next;
      if (job->dropped)
         destroy(job);
      else
         job->done = true;
   }
   last = &first;
}

bool glbg_available(void)
{
   return running && works;
}

struct glbg_job *glbg_program(unsigned vertex_shader, const char *fragment, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count)
{
   struct glbg_job *job = (struct glbg_job*)calloc(1, sizeof(*job));
   unsigned i;
   job->vertex_shader = vertex_shader;
   job->fragment      = strdup(fragment);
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
   *last = job;
   last  = &job->next;
   pthread_cond_signal(&bell);
   pthread_mutex_unlock(&mutex);
   return job;
}

bool glbg_done(const struct glbg_job *job)
{
   return __atomic_load_n(&job->done, __ATOMIC_ACQUIRE);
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
struct glbg_job *glbg_program(unsigned vertex_shader, const char *fragment, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count) { return NULL; }
bool glbg_done(const struct glbg_job *job) { return true; }
unsigned glbg_result(struct glbg_job *job, const int **places) { return 0; }
void glbg_free(struct glbg_job *job) { }
#endif
