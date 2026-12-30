#ifndef GLBG_H
#define GLBG_H

/* Programs made on threads of their own, in GL contexts that share their objects with the frontend's: a link takes tens of
 * milliseconds on a small CPU, and nobody waits for it here. With EGL only; without it glbg_available() is false. */

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct glbg_job;

/* Someone waits for it; someone will be glad of it; it is only there to be there. */
enum glbg_rank { GLBG_NOW, GLBG_SOON, GLBG_LATER };

/* On the thread the frontend's context is current on: when there is a new one, and before it goes. */
void glbg_start(void);
void glbg_stop(void);
bool glbg_available(void);

/* Writes a fragment shader's source on one of the threads: malloc's, and the recipe is gone after it. With wanted false it
 * only lets go of the recipe. Called once. */
typedef char *(*glbg_writer)(void *recipe, bool wanted);

/* A program of a vertex shader that is compiled already and the fragment shader write makes. attributes: binds of them, the
 * name at i to indices[i]. uniforms: count names whose places are wanted. The names are copied. */
struct glbg_job *glbg_program(unsigned vertex_shader, glbg_writer write, void *recipe, const char *const *attributes,
      const unsigned *indices, unsigned binds, const char *const *uniforms, unsigned count, enum glbg_rank rank);
bool glbg_done(const struct glbg_job *job);
void glbg_wait(struct glbg_job *job);   /* it comes first then */
/* Once done: the program, which is the caller's now, 0 if it failed; and the uniforms' places, valid until glbg_free. */
unsigned glbg_result(struct glbg_job *job, const int **places);
/* Done or not. A program nobody took goes with it. */
void glbg_free(struct glbg_job *job);

#ifdef __cplusplus
}
#endif

#endif
