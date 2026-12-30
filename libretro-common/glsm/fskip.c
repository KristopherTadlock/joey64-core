/* See glsm/fskip.h. The rule is armN64's src/rdp.c frameSkipImage/skipCommand (GPL-2.0-or-later, by the armGBA author), as
 * parallel-RDP's FSkip in this core has it; the reasons for each part are told there. */
#include <libretro.h>
#include <stdlib.h>
#include <string.h>
#include <glsm/fskip.h>

extern retro_log_printf_t log_cb;

enum { SHOWN = 8, BUFFERS = 8, HOLD = 120, NEAR = 0x10000 };

bool fskip_on, fskip_skips;

static bool automatic, skipping, into_shown, drawing_shown, shows_copy;
static bool behind;                    /* atomic */
static uint32_t shown[SHOWN], drawing;
static unsigned shown_next, hold, skipped_scanouts, scanouts, skipped_frames;
static uint64_t frames;
static struct { uint32_t address, bytes; bool skipped; uint64_t used; } buffers[BUFFERS];

void fskip_init(void)
{
   const char *e = getenv("N64_FRAMESKIP");
   fskip_on  = e && (*e == '1' || *e == '2');
   automatic = e && *e == '2';
   fskip_skips = skipping = into_shown = drawing_shown = shows_copy = false;
   __atomic_store_n(&behind, false, __ATOMIC_RELAXED);
   memset(shown, 0, sizeof(shown));
   memset(buffers, 0, sizeof(buffers));
   drawing = shown_next = hold = skipped_scanouts = scanouts = skipped_frames = 0;
   frames  = 0;
   if (fskip_on && log_cb)
      log_cb(RETRO_LOG_INFO, "frame skip (GL): %s\n", automatic ? "when behind" : "every other frame");
}

void fskip_audio(bool active, unsigned occupancy, bool underrun_likely)
{
   if (active && (occupancy <= 33 || underrun_likely))
      __atomic_store_n(&behind, true, __ATOMIC_RELAXED);
}

static bool is_shown(uint32_t address)
{
   int i;
   for (i = 0; i < SHOWN; i++)
      if (shown[i] && shown[i] >= address && shown[i] - address < NEAR)
         return true;
   return false;
}

static int slot_of(uint32_t address)
{
   int i, oldest = 0;
   for (i = 0; i < BUFFERS; i++)
      if (buffers[i].address == address)
         return i;
   for (i = 0; i < BUFFERS; i++)
   {
      if (!buffers[i].address)
         return i;
      if (buffers[i].used < buffers[oldest].used)
         oldest = i;
   }
   return oldest;
}

void fskip_color_image(uint32_t address, uint32_t width, uint32_t size)
{
   bool was_behind, holding;
   int slot;
   if (!fskip_on)
      return;
   into_shown = is_shown(address);
   if (into_shown && (address != drawing || drawing_shown))
   {
      /* a frame starts */
      drawing       = address;
      drawing_shown = false;
      frames++;
      was_behind = __atomic_exchange_n(&behind, false, __ATOMIC_RELAXED);
      holding    = hold > 0;
      if (holding)
         hold--;
      skipping = !shows_copy && !holding && (automatic ? was_behind && !skipping : (frames & 1) != 0);
      skipped_frames += skipping;
      slot = slot_of(address);
      buffers[slot].address = address;
      buffers[slot].skipped = skipping;
      buffers[slot].used    = frames;
      buffers[slot].bytes   = width * (width * 3 / 4) * (size == 3 ? 4 : size == 2 ? 2 : 1);
   }
   fskip_skips = into_shown && skipping;
}

/* An earlier frame's picture as a texture: the game goes on from it, so it has to be there. */
void fskip_texture_image(uint32_t address)
{
   int i;
   if (!fskip_on)
      return;
   for (i = 0; i < BUFFERS; i++)
      if (buffers[i].address && buffers[i].address != drawing && address >= buffers[i].address
            && address < buffers[i].address + buffers[i].bytes)
         hold = HOLD;
}

bool fskip_scanout(uint32_t origin)
{
   int i, near = -1;
   bool skip;
   if (!fskip_on)
      return false;
   if (!is_shown(origin))
   {
      shown[shown_next] = origin;
      shown_next = (shown_next + 1) % SHOWN;
   }
   for (i = 0; i < BUFFERS; i++)
      if (buffers[i].address && origin >= buffers[i].address && origin - buffers[i].address < NEAR
            && (near < 0 || buffers[i].address > buffers[near].address))
         near = i;
   if (drawing && (near >= 0 ? buffers[near].address == drawing : origin >= drawing && origin - drawing < NEAR))
      drawing_shown = true;
   skip       = near >= 0 && buffers[near].skipped;
   shows_copy = near < 0 && buffers[0].address;
   if (shows_copy)
      hold = HOLD;
   scanouts++;
   skipped_scanouts += skip;
   if (scanouts >= 600)
   {
      if (log_cb)
         log_cb(RETRO_LOG_INFO, "frame skip (GL): %u of the last %u pictures kept the one before, %u frames not drawn\n",
               skipped_scanouts, scanouts, skipped_frames);
      scanouts = skipped_scanouts = skipped_frames = 0;
   }
   return skip;
}
