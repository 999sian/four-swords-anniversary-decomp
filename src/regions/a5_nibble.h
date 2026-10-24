#pragma once
#include "a5_class_0211c6e0.h"

static inline void A5_CopyNibble(u8* dst, const u8* src, u32 from, u32 to)
{
    s32 c = src[from >> 1];
    u8 old = dst[to >> 1];
    if (from & 1) c >>= 4;
    u32 nibble = c & 15;
    if (nibble) {
        if (to & 1) old = (old & 15) | (nibble << 4);
        else old = (old & 0xf0) | nibble;
        dst[to >> 1] = old;
    }
}
