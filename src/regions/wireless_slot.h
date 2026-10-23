#pragma once
#include "regiona7.h"

static inline unsigned int WirelessSlotHasFlag(const Sel* selected, unsigned int mask)
{
    return (((const SrcB*)g_021350b0)[selected->idx].flags & mask) != 0;
}
