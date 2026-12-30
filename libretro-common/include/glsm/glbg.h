#ifndef GLBG_H
#define GLBG_H

/* Programs made on a thread of their own, in a GL context that shares its objects with the frontend's: a link takes tens of
 * milliseconds on a small CPU, and nobody waits for it here. With EGL only; without it glbg_available() is false. */

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct glbg_job;

/* On the thread the frontend's context is current on: when there is a new one, and before it goes. */
void glbg_start(void);
void glbg_stop(void);
bool glbg_available(void);

/* A program of a vertex shader that is compiled already and this fragment shader's source. attributes: binds of them, the
 * name at i to indices[i]. uniforms: count names whose places are wanted. Everything given is copied. */
struct glbg_job *glbg_program(unsigned vertex_shader, const char *fragment, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count);
bool glbg_done(const struct glbg_job *job);
/* Once done: the program, which is the caller's now, 0 if it failed; and the uniforms' places, valid until glbg_free. */
unsigned glbg_result(struct glbg_job *job, const int **places);
/* Done or not. A program nobody took goes with it. */
void glbg_free(struct glbg_job *job);

#ifdef __cplusplus
}
#endif

#endif
