// Cluster 0x0205f868-0x0205fdf0 -- the fire/charge half of the actor state machine.  This carved
// unit is 0x0205f868..0x0205f9b8; the rest of the cluster lives in w7_regiona25a_x.cpp.
//
// Two sub-machines live here, both driven off the same 0x94-byte Actor:
//
//   * the +0x14 machine (0x0205f868, 0x0205f8e4, 0x0205f928, 0x0205f9b8, 0x0205f9d4,
//     0x0205fa8c, 0x0205fadc).  It snapshots the camera viewport, runs the "+0x60" team-mask
//     bookkeeping and the one-shot fire at Actor_EnterFire.
//
//   * the +0x15 machine (0x0205fb68, 0x0205fb9c, 0x0205fbd4, 0x0205fc3c, 0x0205fcf8,
//     0x0205fd50).  It drives the per-actor sprite record that the +0x60 word points at.
//
// The +0x60 word is both a u32 bit mask and a pointer; regiona25a.h reaches it through
// ACTOR_SPR so both spellings keep their own width.
#define EXTERN_C_DECL extern "C"

#include "regiona25a.h"
#include "../region.h"

// The two pool-loaded per-slot u16 tables are the halves of one u32-per-slot record: each is
// read as a halfword at a four-byte stride, then narrowed to its low byte for the effect call.
#define SLOT_BYTE(t, i) ((u8)PAIR_HALF(t, i))

// Charge-begin: seed the render state, hand the camera to the viewport pusher, and leave the
// +0x70/+0x72 pair as the zoom window the 0x0205f8e4 step walks down.
// rom: 0x0205f868 Actor_EnterFire
void Actor_EnterFire(Actor* a)
{
    a->state++;
    a->flags = (a->flags & ~3u) | 1u;
    a->flags &= ~0xc0000000u;
    a->flags &= ~0xc000u;
    a->x = 0x80;
    a->y = 0xd0;
    Func_02085cf8(a);
    a->w70 = 0x100;
    a->w72 = 0x800;
    g_view3[0] = a->w70;
    g_view3[1] = a->w72;
    g_view3[2] = 0;
    Func_0205063c(g_view3, a);
}

// Zoom-out step: while the +0x72 counter is above 0x100, walk it down by 0x20 and re-push the
// viewport.  The +0x70 half is re-read rather than kept live across the call.
// rom: 0x0205f8e4 Actor_ChargeZoomStep
void Actor_ChargeZoomStep(Actor* a)
{
    if (a->w72 <= 0x100)
        return;
    a->w72 -= 0x20;
    g_view3[0] = a->w70;
    g_view3[1] = a->w72;
    g_view3[2] = 0;
    Func_0205063c(g_view3, a);
}

// The +0x14 machine's arming step.  On the first pass it caches the a0a team mask; afterwards
// it waits until the per-slot mask at 0x02134954 fully contains that mask, then plays the
// a0b effect and releases the actor.
// rom: 0x0205f928 Actor_SelectMask
void Actor_SelectMask(Actor* a)
{
    if (a->state == 0) {
        a->state = 1;
        a->mask = Func_020460e8(a->a0a);
        return;
    }
    if ((a->mask & g_slots_at[a->slot]) != a->mask)
        return;
    Func_0204602c(Func_0204d634_2r(a->slot, a->a0b),
                  (u8)SLOT_BYTE(g_pair1_at, a->slot), (u8)SLOT_BYTE(g_pair2_at, a->slot), (u32)a->slot);
    Func_0204be88(a);
}
