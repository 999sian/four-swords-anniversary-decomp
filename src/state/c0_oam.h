#pragma once
#include "state.h"
extern "C" void NNS_G2dEntryOamManagerOam(...);

struct C0RenderSub {
    u8 pad00[0xb0];
    u8* map;
    u8 padb4[0x1c];
    u8* map2;
    u8 padd4[0x2f28 - 0xd4];
    s32 active[5];
    s32 slide[4];
};

struct C0RenderWork {
    u8 pad00[0x3e0];
    u8 oam[0x80];
    s32 oamCount;
    u8 paneStates[0x50];
    u8 pad4b4[0x934 - 0x4b4];
    void* map;
};

static inline void C0_EmitOam(u8** work, const int& count)
{
    NNS_G2dEntryOamManagerOam(g_sub, *work + 0x3e0, (u16)count);
    *(s32*)(*work + 0x460) += count;
}
static inline void C0_EmitPaneOam(const int& count)
{
    NNS_G2dEntryOamManagerOam(g_sub, (u8*)g_work + 0x3e0, (u16)count);
    ((C0RenderWork*)g_work)->oamCount += count;
}
