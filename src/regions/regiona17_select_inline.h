#pragma once
#include "regiona17.h"

static inline Ent8* PickStickyDst(u8* dst, u8* src)
{
    return PickSticky(src, dst);
}
