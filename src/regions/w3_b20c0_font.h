// w3_b20c0 slice: BG text/affine screen writers and OBJ arrangement count.
// Implemented range 0x020c6008-0x020c6250; later font layouts remain declarations only.
//
//   NNSG2dFont            +0 info, +4 nextChar (splitter; takes &cursor, 0 at end, '\n' ends a line)
//   NNSG2dFontInformation +1 linefeed (s8), +8 glyph (glyph+7 is a flag byte)
//   NNSG2dTextCanvas      +0 canvas, +4 font, +8 hSpace, +0xC vSpace
//   NNSG2dTextDir         two s8 step multipliers packed in one halfword {x, y}
//   GXOamAttr             attr01 word at +0 (attr0 low, attr1 high), attr2 halfword at +4, 8 bytes
#pragma once
#include "nns_text.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct GXOamAttr {
    u32 attr01;
    u16 attr2;
    u16 pad;
};
struct BitReader {
    const u8* src;
    s8 bits;
    u8 cur;
};

// 0x020df144: [heightLog2][widthLog2] -> {shiftW, shiftH}
extern const u8 g_ObjShiftTable[4][4][2];
extern u32 func_020c5268(const u8* pair);   // OBJ shape/size mask for a pair
extern s32 func_020c4f74(NNSG2dFont* font, s32 hSpace, const void* str, const void** next);
extern s32 func_020c5020(NNSG2dFont* font, s32 vSpace, const void* str);
extern void func_020c50ec(s32* out, NNSG2dFont* font, s32 hSpace, s32 vSpace, const void* str);
extern s32 a5_20c5e00(const void* canvas, NNSG2dFont* font, s32 x, s32 y, s32 cl, u32 ch);
extern void* func_020c3058(void* file, u32 kind);
extern void OSi_Panic_020c(void);   // 0x02019dd4

