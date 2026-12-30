/* Joey64: Glide64's side of the core (see g64_port.h).
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version. */
#include "g64_port.h"
#include "src/Glitch64/glide.h"
#include "src/Glitch64/glitchmain.h"
#include "src/Glitch64/glitch64_vk.h"

#include "api/m64p_types.h"
#include "api/m64p_common.h"
#include "api/m64p_plugin.h"
#include "libretro_private.h"

uint32_t screen_aspectmodehint = 0;

/* decals are pulled towards the eye by this, as parallel-n64 does */
float polygonOffsetFactor = -3.0f;
float polygonOffsetUnits  = -3.0f;

uint32_t g64_fbo = 0;
static GLuint target_color, target_depth;
static int target_w, target_h;

int g64_target_open(int w, int h)
{
   GLuint fbo = 0;
   g64_target_close();
   target_w = w;
   target_h = h;

   glGenTextures(1, &target_color);
   glActiveTexture(GL_TEXTURE0);
   glBindTexture(GL_TEXTURE_2D, target_color);
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

   glGenRenderbuffers(1, &target_depth);
   glBindRenderbuffer(GL_RENDERBUFFER, target_depth);
   glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);

   glGenFramebuffers(1, &fbo);
   glBindFramebuffer(GL_FRAMEBUFFER, fbo);
   glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target_color, 0);
   glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, target_depth);
   g64_fbo = fbo;
   if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
   {
      log_cb(RETRO_LOG_ERROR, "Glide64: no %dx%d framebuffer to draw into\n", w, h);
      g64_target_close();
      return 0;
   }
   glDepthMask(GL_TRUE);
   glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   log_cb(RETRO_LOG_INFO, "Glide64: drawing at %dx%d\n", w, h);
   return 1;
}

void g64_target_close(void)
{
   GLuint fbo = g64_fbo;
   glBindFramebuffer(GL_FRAMEBUFFER, 0);
   if (fbo)
      glDeleteFramebuffers(1, &fbo);
   if (target_color)
      glDeleteTextures(1, &target_color);
   if (target_depth)
      glDeleteRenderbuffers(1, &target_depth);
   g64_fbo = 0;
   target_color = target_depth = 0;
}

void g64_present(void)
{
   const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);

   vbo_disable();
   /* the frontend draws between this frame and the next, with textures of its own */
   g64_textures_lost();
   if (!g64_fbo)
      return;
   /* a blit is cut by the scissor, not by the masks' depth */
   if (scissor)
      glDisable(GL_SCISSOR_TEST);
   glBindFramebuffer(GL_READ_FRAMEBUFFER, g64_fbo);
   glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
   glBlitFramebuffer(0, 0, target_w, target_h, 0, 0, target_w, target_h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
   glBindFramebuffer(GL_FRAMEBUFFER, g64_fbo);
   if (scissor)
      glEnable(GL_SCISSOR_TEST);
   libretro_swap_buffer = true;
}

/* The plugin's entry points Glide64 has nothing to do in */

m64p_error glide64PluginGetVersion(m64p_plugin_type *type, int *version, int *api, const char **name, int *caps)
{
   if (type)    *type    = M64PLUGIN_GFX;
   if (version) *version = 0x016304;
   if (api)     *api     = 0x020200;
   if (name)    *name    = "Glide64mk2";
   if (caps)    *caps    = 0;
   return M64ERR_SUCCESS;
}

void glide64ChangeWindow(void) { }
void glide64MoveScreen(int x, int y) { (void)x; (void)y; }
void glide64ResizeVideoOutput(int w, int h) { (void)w; (void)h; }

void glide64ReadScreen2(void *dest, int *w, int *h, int front)
{
   (void)dest; (void)front;
   if (w) *w = target_w;
   if (h) *h = target_h;
}

/* The app looks for this name in the core to know it can offer Glide64 (CoreFeatures.kt) */
__attribute__((visibility("default"))) int joey64_glide64(void)
{
   return 1;
}
