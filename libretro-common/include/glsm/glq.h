#ifndef GLQ_H
#define GLQ_H

/* A second CPU core for the GL plugins.
 *
 * The emulator runs on a thread of its own. The GL functions glsm calls are queued there, and the frontend's thread, whose
 * GL context it is, carries them out inside retro_run while the emulator goes on. retro_run returns when the emulator has
 * reached the end of its frame and the queue is empty. Functions with an answer wait for it.
 *
 * Then the emulator stands still, unless it is told to go on with the next frame (glq_go) while the frontend shows this one.
 * A heavy frame that is followed by a light one can so take longer than a picture is on the screen. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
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
/* The frontend's thread, the emulator standing still: on with the next frame, which the next glq_enter waits for. */
void glq_go(void);
/* The frontend's thread: until the emulator stands still, at the end of a frame. If it was one of glq_go's the next
 * glq_enter only hands it over, unless it is dropped. */
void glq_settle(void);
void glq_drop(void);
/* Did glq_go start the frame the emulator is in, or was in last? */
bool glq_ahead(void);
/* Does the next glq_enter start a frame? */
bool glq_idle(void);
/* Is the emulator running at this moment, on its own thread? */
bool glq_working(void);
/* May this thread queue calls here? Not in the middle of queueing one. */
bool glq_ready(void);
/* A copy of a picture that stays on the GPU until somebody wants it. What is in here is the GL thread's. */
struct glq_picture
{
   unsigned texture, framebuffer;
};
/* Makes it (again), or with a width of 0 deletes it. Waits. */
void glq_make_picture(struct glq_picture *p, int w, int h);
/* A rectangle of the framebuffer bound for reading, scaled to w x h, from row to_y on. Changes no GL state. */
void glq_take_picture(struct glq_picture *p, int x, int y, int src_w, int src_h, int w, int h, int to_y, bool smooth);
/* Rows of it into memory, as RGBA8; they are there after glq_wait with the answer. */
uint64_t glq_fetch_picture(struct glq_picture *p, int w, int row, int rows, void *to);
/* The first rows of it in two steps: the GPU starts on them now, and they are collected later (after glq_wait with the
 * answer), when it is likely done. */
struct glq_rows
{
   unsigned buffer;
   long bytes;
   bool sent;
};
void glq_send_rows(struct glq_rows *r, struct glq_picture *p, int w, int rows);
uint64_t glq_collect_rows(struct glq_rows *r, struct glq_picture *p, int w, int rows, void *to);
/* Waits. */
void glq_drop_rows(struct glq_rows *r);
/* What fetching made on the GPU; gl: the context is still there. */
void glq_forget_reader(bool gl);
void glq_wait(uint64_t until);
/* The queued version of an extension's function, or the function itself. */
void *glq_proc(const char *name, void *proc);
#include <glsm/glq_names.h>
#endif

#ifdef __cplusplus
}
#endif

#endif
