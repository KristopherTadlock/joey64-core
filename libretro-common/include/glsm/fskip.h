#ifndef FSKIP_H
#define FSKIP_H

/* Frame skip (N64_FRAMESKIP) for the GL plugins, by the rule of parallel-RDP's own (FSkip in
 * mupen64plus-video-paraLLEl/rdp.cpp): 1 leaves every other frame into a buffer the VI shows undrawn, 2 only a frame that
 * starts while the frontend's audio runs low, never two in a row. The picture before it stays on the screen. Drawing into
 * other images, loads and modes go on as usual. */

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern bool fskip_on, fskip_skips;

void fskip_init(void);                                                  /* as a game loads */
void fskip_audio(bool active, unsigned occupancy, bool underrun_likely); /* any thread */
/* On the thread that runs the display lists, with physical addresses: */
void fskip_color_image(uint32_t address, uint32_t width, uint32_t size);
void fskip_texture_image(uint32_t address);
bool fskip_scanout(uint32_t origin);                                    /* every VI; true: keep the last picture */

/* Is what is drawn now left out? */
static inline bool fskip_drop(void)
{
   return fskip_on && fskip_skips;
}

#ifdef __cplusplus
}
#endif

#endif
