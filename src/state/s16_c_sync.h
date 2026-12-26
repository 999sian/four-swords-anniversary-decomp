#pragma once
#include "state.h"
// Read-only views for Field_SyncInputBits: its two shift tables (ROM rodata) and the scene
// manager.  s16_c.cpp declares the same symbols with other types, hence the namespace.
struct SyncShiftTab { u32 v[4]; };
namespace syncbits {
extern "C" const SyncShiftTab data_020dedb4;    // team shifts { 0, 0, 2, 4 }
extern "C" const SyncShiftTab data_020dedc4;    // flag shifts { 6, 7, 8, 9 }
extern "C" u8 g_sceneMgr[];                     // a SceneManager
}

// Field_SyncInputBits (0x020B23FC) body, written against an explicit scene-manager slot pointer
// (`ps[1]` is the live scene).  Inlined into its one caller, which passes &g_sceneMgr.
// S / W are the Scene and WorkEnts views of src/state/s16_c.cpp (this header comes first).
template <class S, class W>
static inline void SyncInputBits(S** ps, const u32* tc)
{
    u32 i;
    S* scene = ps[1];
    const u32 td[4] = {6, 7, 8, 9};
    W** work;
    u16 h;

    i = 1;
    if (i < (u32)scene->f3b) {
        work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
    work = (W**)&g_work;
    for (i = 1; i < 4; i++)
        ((S*)g_sceneMgr.scene)->slotTeam[i] = ((u16)((*work)->e[0].w >> 16) >> tc[i]) & 3;
    for (i = 0; i < 4; i++) {
        s8 v = ((u16)((*work)->e[0].w >> 16) >> td[i]) & 1;
        if (v) ((S*)g_sceneMgr.scene)->teamFlag[i] = v;
    }
    h = (*work)->e[0].w >> 16;
    ((S*)g_sceneMgr.scene)->f_a5 = (h >> 10) & 1;
    ((S*)g_sceneMgr.scene)->f_a6 = (h >> 13) & 1;
}
// Loop one alone (the f3b-bounded state decode), against the slot pointer `ps`.
template <class S, class W>
static inline void SyncStateLoop(S** ps)
{
    S* scene = ps[1];
    u32 i = 1;
    if (i < (u32)scene->f3b) {
        W** work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
}

// The same loop, with the first scene read done by the caller.
template <class S, class W>
static inline void SyncStateLoopFrom(S** ps, S* scene)
{
    u32 i = 1;
    if (i < (u32)scene->f3b) {
        W** work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
}
// The scene manager's slot table (slot 1 is the live scene).
template <class S>
static inline S** SceneSlots(void) { return (S**)&g_sceneMgr; }

// The live scene, through a slot pointer local to the accessor.
template <class S>
static inline S* LiveScene(void)
{
    S** slots = (S**)&g_sceneMgr;
    return slots[1];
}

// The whole body against the slot pointer only; the D table is declared first (inlined locals
// get their frame slots in reverse order) and filled after the scene read.
extern "C" u32 g_shiftD[];
template <class S, class W, class T>
static inline void SyncInputBitsP(S** ps)
{
    T td;
    u32 tc[4] = {0, 0, 2, 4};
    S* scene = ps[1];
    u32 i;
    W** work;
    u16 h;

    td = *(const T*)g_shiftD;
    i = 1;
    if (i < (u32)scene->f3b) {
        work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
    work = (W**)&g_work;
    for (i = 1; i < 4; i++)
        ((S*)g_sceneMgr.scene)->slotTeam[i] = ((u16)((*work)->e[0].w >> 16) >> tc[i]) & 3;
    for (i = 0; i < 4; i++) {
        s8 v = ((u16)((*work)->e[0].w >> 16) >> td.v[i]) & 1;
        if (v) ((S*)g_sceneMgr.scene)->teamFlag[i] = v;
    }
    h = (*work)->e[0].w >> 16;
    ((S*)g_sceneMgr.scene)->f_a5 = (h >> 10) & 1;
    ((S*)g_sceneMgr.scene)->f_a6 = (h >> 13) & 1;
}
// As SyncInputBitsP, with the two fixed-count loops tested at the bottom.
template <class S, class W, class T>
static inline void SyncInputBitsR(u32 i)
{
    T td;
    S** slots = (S**)&g_sceneMgr;
    u32 tc[4] = {0, 0, 2, 4};
    S* scene;
    S** ps;
    W** work;
    u16 h;

    td = *(const T*)g_shiftD;
    ps = slots;
    scene = ps[1];
    i = 1;
    if (i < (u32)scene->f3b) {
        work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
    work = (W**)&g_work;
    i = 1;
    do {
        ((S*)g_sceneMgr.scene)->slotTeam[i] = ((u16)((*work)->e[0].w >> 16) >> tc[i]) & 3;
        i++;
    } while (i < 4);
    i = 0;
    do {
        s8 v = ((u16)((*work)->e[0].w >> 16) >> td.v[i]) & 1;
        if (v) ((S*)g_sceneMgr.scene)->teamFlag[i] = v;
        i++;
    } while (i < 4);
    h = (*work)->e[0].w >> 16;
    ((S*)g_sceneMgr.scene)->f_a5 = (h >> 10) & 1;
    ((S*)g_sceneMgr.scene)->f_a6 = (h >> 13) & 1;
}
// As SyncInputBitsP, with both tables declared first and the scene read between the copies.
template <class S, class W>
static inline void SyncInputBitsQ(S** ps)
{
    u32 tc[4] = {0, 0, 2, 4};
    S* scene = ps[1];
    u32 td[4] = {6, 7, 8, 9};
    u32 i = 1;
    W** work;
    u16 h;

    if (i < (u32)scene->f3b) {
        work = (W**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = ps[1];
        } while (i < (u32)scene->f3b);
    }
    work = (W**)&g_work;
    for (i = 1; i < 4; i++)
        ((S*)g_sceneMgr.scene)->slotTeam[i] = ((u16)((*work)->e[0].w >> 16) >> tc[i]) & 3;
    for (i = 0; i < 4; i++) {
        s8 v = ((u16)((*work)->e[0].w >> 16) >> td[i]) & 1;
        if (v) ((S*)g_sceneMgr.scene)->teamFlag[i] = v;
    }
    h = (*work)->e[0].w >> 16;
    ((S*)g_sceneMgr.scene)->f_a5 = (h >> 10) & 1;
    ((S*)g_sceneMgr.scene)->f_a6 = (h >> 13) & 1;
}
