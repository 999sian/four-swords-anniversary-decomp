#pragma once
#include "state.h"
extern "C" void NNS_G2dEntryOamManagerOam(...);

static inline void C0_EmitOam(u8** work, const int& count)
{
    NNS_G2dEntryOamManagerOam(g_sub, *work + 0x3e0, (u16)count);
    *(s32*)(*work + 0x460) += count;
}
