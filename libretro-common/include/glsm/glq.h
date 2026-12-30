#ifndef GLQ_H
#define GLQ_H

/* A second CPU core for the GL plugins.
 *
 * The emulator runs on a thread of its own. The GL functions glsm calls are queued there, and the frontend's thread, whose
 * GL context it is, carries them out inside retro_run while the emulator goes on. retro_run returns when the emulator has
 * reached the end of its frame and the queue is empty, so nothing changes for the frontend, and the two never run at once
 * outside retro_run. Functions with an answer wait for it. */

#include <stdbool.h>
#include <stddef.h>
#if defined(HAVE_OPENGLES3) || defined(HAVE_OPENGLES_3_1)
#if defined(__linux__) && !defined(HAVE_LIBNX)
#define HAVE_GLQ
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef HAVE_GLQ
/* The frontend's thread: runs the emulator (main_loop on a new thread the first time) until it leaves. */
void glq_enter(void *(*main_loop)(void*));
/* The emulator's thread: back to the frontend, until it enters again; with last, for good. */
void glq_leave(bool last);
/* Is this play's emulator on its own thread? */
bool glq_running(void);
/* After the last glq_leave. */
void glq_join(void);
/* The queued version of an extension's function, or the function itself. */
void *glq_proc(const char *name, void *proc);
#include <glsm/glq_names.h>
#endif

#ifdef __cplusplus
}
#endif

#endif
