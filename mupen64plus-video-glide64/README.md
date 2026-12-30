# Glide64 for OpenGL ES 3

A video plugin for this core. It is Glide64 by Dave2001, Sergey "Gonetz" Lipski and others, in the version of
libretro's parallel-n64 (https://github.com/libretro/parallel-n64, commit a0af02e4d4284ae0eba428c735812a8b1935d3dc):

- `src/Glide64`, `src/Glitch64`: from its `mupen64plus-video-glide64/src`
- `Graphics`: from its `Graphics`, the RDP and RSP state shared by its plugins

Changed for Joey64 since December 2026 to build in this core, run on OpenGL ES 3 and be fast on small ARM handhelds;
`g64_port.h`, `g64_port.c` and `g64_names.h` are new. The changes are in this repository's history.

Licence: GNU General Public License, version 2 or (at your option) any later version, as the files' own notices say. The
text is in `LICENSE` at the top of this repository. Files without a notice
of their own have none in parallel-n64 either; it is distributed as a whole under the GPL.
