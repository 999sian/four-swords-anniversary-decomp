// OBJ attribute writer used by Cls_0211c6e0::updateItems (a5_class_0211c6e0.cpp).
#pragma once
#include "w3_b20c0_font.h"

// Write one OBJ entry: attribute 0/1 word from flags, y and x, then attribute 2.
static inline void setObj(GXOamAttr* o, u32 flags, s32 y, s32 x, u16 a2)
{
    o->attr01 = ((((u32)x << 23) >> 7) | (y & 0xff)) | flags;
    o->attr2 = a2;
}
