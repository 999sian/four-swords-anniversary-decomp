#pragma once
#include "m2d.h"
static inline unsigned long ObjTextCanvas_Vram(int sub, const ntmv::m2d::Point* pos)
{
    unsigned long base = 0x6600000;
    if (!sub) base = 0x6400000;
    unsigned long off = base + pos->y * 0x400;
    return off + pos->x * 0x20;
}
