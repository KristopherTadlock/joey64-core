#ifndef FBCOPY_H
#define FBCOPY_H

/* The finished picture in the N64's memory, on demand.
 *
 * A game may read its picture back at any moment, and most almost never do. So the GPU only keeps a copy of it for
 * itself, which nobody waits for, and the picture's pages of RDRAM are locked. The first access to one of them, by
 * anything, unlocks them and puts the picture there before the access goes on. A picture nobody touched until the next
 * one at the same place is never put anywhere.
 *
 * The rows on the first and the last page, which the picture shares with something else, can't be locked: they are
 * written every time, three copies late, or with the rest when that is touched. A picture read every time is not worth the lock: fbcopy_start then says false. */

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct fbcopy
{
   int x, y, src_w, src_h;       /* the picture in the framebuffer bound for reading */
   int w, h;                     /* and what it is scaled to before it is read, as RGBA8 */
   bool smooth;                  /* scaled with a linear filter */
   bool bottom_first;            /* its last row is the picture's first */
   uint8_t *rdram;
   uint32_t address;             /* the picture's in RDRAM */
   uint32_t row_bytes, rows;     /* there */
   /* Rows y0 to y1 - 1 of the picture into dst, where row 0 would be at dst. pixels: all that was read. */
   void (*put)(const struct fbcopy *job, const uint8_t *pixels, uint32_t y0, uint32_t y1, uint8_t *dst);
   void (*done)(const struct fbcopy *job);   /* or NULL; the whole picture is in RDRAM now */
   uint32_t args[8];             /* put's */
};

/* Is it on at all? */
bool fbcopy_available(void);
/* False: not this time, copy it yourself. */
bool fbcopy_start(const struct fbcopy *job);
/* The same for a small picture (at most 64 by 64) that the game draws beside its big one, to look at soon: Pokemon Snap
 * draws one of 8 by 8 for each Pokemon in view, to see whether it is hidden. They are kept together, and wait for one
 * read of all of them. Nothing of it is late: the pages it shares with something else are locked too. */
bool fbcopy_small(const struct fbcopy *job);
/* The last of them for now: the GPU may start. */
void fbcopy_small_end(void);
/* The game fills words x0 to x1 - 1 of the rows y0 to y1 - 1 of the picture at this address, as it does before it draws
 * the next one there. True: done, or kept to be done after the picture is put there. False: do it yourself. */
bool fbcopy_fill(uint32_t address, uint32_t row_bytes, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t value);
/* Is the picture at this address still to be put there? */
bool fbcopy_pending(uint32_t address);
/* Puts every picture there now: the GL context is about to go. */
void fbcopy_finish(void);
/* On the thread that has the GL context, once the emulator has one of its own. */
void fbcopy_drawer(void);
/* Unlocks everything and forgets it. gl: the GL context is still there. */
void fbcopy_reset(bool gl);

#ifdef __cplusplus
}
#endif

#endif
