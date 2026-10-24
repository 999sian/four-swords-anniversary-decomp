#pragma once
#include "regiona7.h"

extern "C" void wifi_SetEntry(...);
extern "C" void Rand_Spread(...);
extern "C" void Pad_SetBlend(u32 kind, u32 arg);
extern "C" void a5_sound(s32 id);

// Commit the chosen entry once the wireless lobby accepts it.
static inline void WirelessCommitSelection(Cam* video, void* session, int state)
{
    Cam* phase = (Cam*)g_0212c4dc;
    u8 oldPhase = phase->state;
    video->state = 0;
    phase->state = oldPhase + 1;
    if (state == 8) wifi_SetEntry(session);
    g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
    func_0202809c();
    ((Cam*)g_0212c5ac)->objptr = -1;
    func_02050910();
    Pad_SetBlend(3, 8);
    a5_sound(0x80040000);
}

// Same commit, with the cleared phase value passed in (path 1 passes its zero local).
static inline void WirelessCommitPhase(Cam* video, void* session, int state, int zero)
{
    video->state = zero;
    ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state + 1;
    if (state == 8) wifi_SetEntry(session);
    g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
    func_0202809c();
    ((Cam*)g_0212c5ac)->objptr = zero - 1;
    func_02050910();
    Pad_SetBlend(3, 8);
    a5_sound(0x80040000);
}
