/* Joey64: encoding_crc32 for the textures, with the CPU's own CRC-32
 * instructions where it has them (the same value).
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version. */
#ifndef G64_CRC_H
#define G64_CRC_H

#include <stdint.h>
#include <string.h>
#include <encodings/crc32.h>

#if defined(__aarch64__) && defined(__linux__)
#include <sys/auxv.h>
#ifndef HWCAP_CRC32
#define HWCAP_CRC32 (1 << 7)
#endif

static inline uint32_t g64_crc32(uint32_t crc, const uint8_t *p, size_t len)
{
   static int has = -1;
   if (has < 0)
      has = (getauxval(AT_HWCAP) & HWCAP_CRC32) != 0;
   if (!has)
      return encoding_crc32(crc, p, len);
   crc = ~crc;
   for (; len >= 8; len -= 8, p += 8)
   {
      uint64_t v;
      memcpy(&v, p, 8);
      __asm__(".arch_extension crc\n\tcrc32x %w0, %w0, %x1" : "+r"(crc) : "r"(v));
   }
   for (; len; len--, p++)
      __asm__(".arch_extension crc\n\tcrc32b %w0, %w0, %w1" : "+r"(crc) : "r"((uint32_t)*p));
   return ~crc;
}
#else
#define g64_crc32 encoding_crc32
#endif

#endif
