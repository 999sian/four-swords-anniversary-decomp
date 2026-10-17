#pragma once
#include "w3_b20c0_font.h"

struct W4TextSize { s32 width, height; };

// The direction is a two-byte by-value stack argument; both components are signed.
void func_020c6828(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 color,
                   const void* text, const void** next, NNSG2dTextDir dir);
void func_020c68dc(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 width, s32 color,
                   u32 flags, const void* text, NNSG2dTextDir dir);

struct W4FontFile;
s32 func_020c6c30(W4FontFile* file, NNSG2dFont* font);
void func_020c6df4(void* file);
u32 func_020c6ecc(BitReader* reader, s32 count);
