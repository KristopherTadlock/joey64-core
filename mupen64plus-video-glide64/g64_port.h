/* Joey64: what Glide64 (from parallel-n64) needs of this core. Included
 * first by every source file of the plugin.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version. */
#ifndef G64_PORT_H
#define G64_PORT_H

#ifndef HAVE_GLIDE64
#define HAVE_GLIDE64
#endif

#include "g64_names.h"

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <libretro.h>

#ifdef __cplusplus
extern "C" {
#endif

extern retro_log_printf_t log_cb;
extern retro_environment_t environ_cb;

/* the size the core draws at (its 4:3 / 16:9 resolution options) */
uint32_t get_retro_screen_width(void);
uint32_t get_retro_screen_height(void);
const char *retro_get_system_directory(void);

/* 0 as the N64 shows it (4:3), 1 for a 16:9 picture, else stretched */
extern uint32_t screen_aspectmodehint;

/* Glide64's own framebuffer. The N64 may show the same image again, or go
 * on drawing where it left off, so what is drawn has to stay between
 * frames: the frontend's framebuffer need not keep it. A finished frame is
 * copied to the frontend's. */
extern uint32_t g64_fbo;
int  g64_target_open(int w, int h);
void g64_target_close(void);
/* the frame drawn is finished: to the frontend's framebuffer, shown when this retro_run returns */
void g64_present(void);

#ifdef __cplusplus
}
#endif

#endif
