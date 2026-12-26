#pragma once
#include "s10.h"

// Fields used by the cog's paired child actors.
struct S10G5Actor {
    u8 pad00[8];
    u8 f08, f09, f0a, f0b;
    u32 f0c;
    u8 pad10[4];
    u8 f14, f15, f16, f17;
    u8 f18, f19, f1a, f1b;
    u32 f1c;
    u8 pad20[0x10];
    union { s32 fixedX; struct { u16 fractionX; s16 x; }; };
    union { s32 fixedY; struct { u16 fractionY; s16 y; }; };
    u8 pad38[0x10];
    void* f48;
    u8 pad4c[4];
    u16 f50;
    u8 pad52[2];
    S10G5Actor* parent;
    u8 pad58[0x1c];
    u8 f74, f75;
    u16 f76;
    s16 f78, f7a;
    u16 f7c, f7e;
};
