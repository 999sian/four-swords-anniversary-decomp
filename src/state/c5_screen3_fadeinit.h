#ifndef C5_SCREEN3_FADEINIT_H
#define C5_SCREEN3_FADEINIT_H
// Screen 3's entry fade setup: the 0x0217D188 accumulator and the g_subTail f0/f4 pair.
#include "state.h"

extern "C" u32 g_s3Fade;  // 0x0217D188

struct S3FadeTail { u8 pad0[0xf0]; u32 f0; u32 f4; };

static inline void S3_InitFade(vu32* fade, u32 level) {
    *fade = level;
    ((volatile S3FadeTail*)g_subTail)->f0 = 0;
    ((volatile S3FadeTail*)g_subTail)->f4 = level;
}
// Same, level first (argument order fixes which value is set up first).
static inline void S3_SetFade(u32 level, vu32* fade) {
    *fade = level;
    ((volatile S3FadeTail*)g_subTail)->f0 = 0;
    ((volatile S3FadeTail*)g_subTail)->f4 = level;
}
#endif
