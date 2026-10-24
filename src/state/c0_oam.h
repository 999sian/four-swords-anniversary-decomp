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
extern "C" int Dl_MakeCmd(u32 value, u32 flags, u32 attr, u32 size, u32 extra, u8* out);
static inline int C0_MakePanelCmd(const s32& slide, long index, u32 size, u8** work)
{
    return Dl_MakeCmd(slide + 17, index * 32 + 33, index * 2 + 260, size, 0x4000, *work + 0x3e0);
}
