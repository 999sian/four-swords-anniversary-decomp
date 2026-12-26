// Cluster 0x02060dbc-0x020617e4 — the fire/spread actor states.
//
// Same actor subsystem as regiona25.h, but three of the tail fields of `Actor` are read at
// widths the shared header cannot express: +0x74 is a *pointer* into a u16 script stream,
// +0x78 is a u16 countdown (not a byte) and +0x7c is a saved 32-bit camera pointer.  This file
// therefore uses its own copy of the header, src/regions/regiona25d.h.
//
// The cluster is the flame-spread state machine.  State 1 (0x02060e18) plants a fire seed,
// state 1's tick (0x02060e8c) grows it while the slot mask still allows it, state 2
// (0x02060fe8) walks a u16 script stream, and 0x020614b0 stamps the tile pattern that the
// spread produced.  `a09 == 'r'` (0x72) selects the player-driven branch over the scripted one.
#define EXTERN_C_DECL extern "C"

#include "regiona25d.h"
#include "../region.h"

extern "C" u16* data_02103814[];

extern "C" void func_02061194(...);
extern "C" void func_020266f8(...);

extern "C" u8 data_020d91d4[];
extern "C" void data_02115a4c(...);
extern "C" void Ent_Free(...);
extern "C" void data_020d92a0(...);

extern "C" void fn_02085934(...);

extern "C" u16* data_02103834[];
extern "C" void L_020859a0(...);
extern "C" void Obj_Commit(...);
extern "C" const u32 data_020d92a8[];
extern "C" Cam data_0212c648;

extern "C" u32 Rand32(...);
extern "C" Actor* func_0204bd80(...);
extern "C" void a5_sound(...);
extern "C" s16 g_win[3];
extern "C" void func_02061b88(...);

extern "C" const u16 data_020d91f4[];
extern "C" u8 func_02061260(void);
extern "C" void Obj_SetTile(...);
extern "C" void Win_Apply(...);
extern "C" void Ent_PlaySfx(...);

// Neighbours of the same state machine, defined further down this file.
void   Actor_SpawnFlame(Actor* caller);
void   Actor_PickScript(Actor* a);
void   Actor_RunScript(Actor* a);

// rom: 0x02060dbc Actor_OffsetBy
void Actor_OffsetBy(Actor* a, s16* d)
{
    a->x = a->x + d[0];
    a->y = a->y + d[1];
}

// rom: 0x02060de0 Actor_RunState
void Actor_RunState(Actor* a)
{
    if (g_gate[1] == 0 || a->a09 == 0x72)
        g_disp1[a->state](a);
}

// rom: 0x02060e18 func_02060e18
extern "C" void func_02060e18(Actor* a)
{
    if (a->a09 == 0x72) {
        a->state = 1;
        a->x = 0x1f8;
        a->y = 0x1f8;
        a->w72 = 0xf0;
        a->mask = Func_020460e8(a->a0a);
        a->w78 = (s16)a->timer * 60;
    } else {
        a->state = 3;
        a->x = 0x1f8;
        a->y = 0x1f8;
        a->w72 = 0xf0;
        g_cam = (Cam*)a;
    }
}

// rom: 0x02060e8c Actor_GrowFire
void Actor_GrowFire(Actor* a)
{
    if (a->a09 == 0x72) {
        if ((a->mask & g_slots[a->slot]) != a->mask)
            return;

        if (a->w78 == 0) {
            Func_02076fe0(16);
            g_cam = (Cam*)a->w7c;
            g_slots[a->slot] = g_slots[a->slot] | g_teams[a->a0b];
            Func_0204be88(a);
            return;
        }

        if (a->w78 == (u16)((s16)a->timer * 60)) {
            a->w7c = (u32)g_cam;
            g_cam = (Cam*)a;
            Func_02076fe0(0x800d01a7);
        }

        a->w78 = a->w78 - 1;
        if ((g_timers & 15) == 0)
            Actor_SpawnFlame(a);

        a->w72 = a->w72 - 1;
        if (a->w72 == 0) {
            a->w72 = 0x2d0;
            a->state = 2;
            Actor_PickScript(a);
        }
    } else {
        if ((g_timers & 15) == 0)
            Actor_SpawnFlame(a);
        a->w72 = a->w72 - 1;
        if (a->w72 == 0) {
            a->w72 = 0x2d0;
            a->state = 2;
            Actor_PickScript(a);
        }
    }
}

// rom: 0x02060fe8 Actor_UpdateSpread
void Actor_UpdateSpread(Actor* a)
{
    if (a->a09 == 0x72) {
        if (a->w78 != 0)
            a->w78 = a->w78 - 1;

        Actor_RunScript(a);

        if (a->w72 != 0)
            a->w72 = a->w72 - 1;

        if (*a->p74 == 0xffff) {
            if (a->w72 != 0)
                Actor_PickScript(a);
            else {
                a->state = 1;
                a->w72 = 0xf0;
            }
        }
    } else {
        Actor_RunScript(a);

        if (a->w72 != 0)
            a->w72 = a->w72 - 1;

        if (*a->p74 == 0xffff) {
            if (a->w72 != 0)
                Actor_PickScript(a);
            else {
                a->state = 1;
                a->w72 = 0xf0;
            }
        }
    }
}

// rom: 0x020610b4 func_020610b4
extern "C" void func_020610b4(void)
{ }

// rom: 0x020610b8 Actor_SpawnFlame
void Actor_SpawnFlame(Actor* caller)
{
    Actor* e;
    u16 i;
    e = func_0204bd80(0x31);
    if (e == 0)
        return;
    e->a0a = func_02061260();
    i = Rand32() & 0x3e;
    e->x = data_020d91f4[i];
    e->y = data_020d91f4[i + 1];
    e->f2b = 0xff;
    e->id = 0x4000;
}

// rom: 0x02061114 Actor_PickScript
void Actor_PickScript(Actor* a)
{
    u32 idx;
    if (a->a09 == 0x72) {
        idx = Rand32() % 7;
    } else {
        a->a7a = a->a7a + 1;
        if (a->a7a >= 4) {
            a->a7a = 0;
            idx = 7;
        } else {
            idx = Rand32() % 7;
        }
    }
    a->p74 = data_02103814[idx];
    Actor_RunScript(a);
}

// rom: 0x02061194 Actor_RunScript
void Actor_RunScript(Actor* a)
{
    u16* p;
    u16* q;
    Actor* e;
    if (a->w70 != 0) {
        a->w70 = a->w70 - 1;
        return;
    }
    p = a->p74;
    if (*p == 0xffff)
        return;
    if (*p & 0x8000) {
        a->w70 = *p & 0x7fff;
    } else {
        q = data_02103834[*p];
        while (*q != 0xffff) {
            e = func_0204bd80(0x31);
            if (e != 0) {
                e->a0a = q[0] >> 8;
                e->f2b = q[0];
                e->a0b = q[1];
                e->x = q[2];
                e->y = q[3];
                if (e->a0a >= 4)
                    e->a0a = func_02061260();
            }
            q += 4;
        }
    }
    a->p74 = p + 1;
}

// rom: 0x02061260 func_02061260
extern "C" u8 func_02061260(void)
{
    return data_020d91d4[Rand32() & 0xf];
}

// rom: 0x0206127c func_0206127c
extern "C" void func_0206127c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115a4c)[((unsigned char*)self)[20]](self); }

// +0x1C seen as 2-bit groups (0, 14, 30); the ROM writes them with bic/orr pairs.
struct StampFlags { u32 b00:2; u32 b02:12; u32 b14:2; u32 b16:14; u32 b30:2; };

// rom: 0x02061298 Actor_EnterStamp
void Actor_EnterStamp(Actor* a)
{
    a->state = a->state + 1;
    ((StampFlags*)&a->flags)->b00 = 1;
    ((StampFlags*)&a->flags)->b14 = 0;
    ((StampFlags*)&a->flags)->b30 = 0;
    a->timer = 0xfc;
    Func_02085cf8(a);
    g_win[1] = 0x200;
    g_win[0] = g_win[1];
    g_win[2] = 0;
    Win_Apply(g_win, a);
    a->w3a = 0x10;
    if (a->a0a == 0) {
        L_020859a0(a, 0, 3);
        a5_sound(0x19);
    } else {
        Obj_SetTile(a, 0);
    }
}

// rom: 0x02061330 Actor_StampStep
void Actor_StampStep(Actor* a)
{
    if (a->a0a == 0)
        fn_02085934(a, 3);
    else
        Obj_Commit(a);
    if (a->timer != 0) {
        g_win[1] = a->timer + 0x100;
        g_win[0] = g_win[1];
        g_win[2] = 0;
        Win_Apply(g_win, a);
        a->w3a = a->timer >> 4;
        a->timer = a->timer - 4;
    } else {
        a->state = a->state + 1;
        a->timer = 0xb4;
    }
}

// rom: 0x020613b4 Actor_StampHold
void Actor_StampHold(Actor* a)
{
    if (a->timer != 0) {
        a->timer = a->timer - 1;
    } else {
        a->state = a->state + 1;
        func_020266f8();
        a5_sound(0xad);
    }
    if (a->a0a == 0)
        fn_02085934(a, 3);
    else
        Obj_Commit(a);
}

// rom: 0x0206140c func_0206140c
extern "C" void func_0206140c(Actor* a)
{
    if (a->a0a == 0)
        fn_02085934(a, 3);
    else
        Obj_Commit(a);
    if (a->timer < 0xfc) {
        a->timer = a->timer + 4;
        g_win[1] = a->timer + 0x100;
        g_win[0] = g_win[1];
        g_win[2] = 0;
        Win_Apply(g_win, a);
        a->w3a = a->timer >> 4;
    } else {
        SDK_02085d34(a);
        Ent_Free(a);
    }
}

// rom: 0x02061494 func_02061494
extern "C" void func_02061494(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d92a0)[((unsigned char*)self)[20]](self); }

// rom: 0x020614b0 Actor_StampPattern
struct StampLo { u8 lo:2; u8 hi:6; };
// rom: 0x020614b0 Actor_StampPattern
// First state of the stamp actor: changes the square of map cells under it (1x1 to 4x4, by its
// size in a0a), then moves the actor from the square's top-left cell to its centre, gives it the
// hitbox for that size and plays the sound.
extern "C" void func_020614b0(Actor* a)
{
    int cell;
    u16 toCentre;
    ((StampFlags*)&a->flags)->b00 = 1;
    ((StampLo*)&a->f5e)->lo = 0;
    a->state = 1;
    a->timer = 0x20;
    a->anim = 0x80;
    toCentre = (u16)(a->a0a << 3);
    cell = (u16)(((a->x - gStageOrigin.ox) >> CELL_SHIFT) | (((a->y - gStageOrigin.oy) >> CELL_SHIFT) << MAP_ROW_SHIFT));
    a->x += (s16)toCentre;
    a->y += (s16)toCentre;
    a->anim3 = gStampHitboxes[a->a0a];
    if (a->a0a != STAMP_2X2)
        Obj_SetTile(a, 0);
    else
        Obj_SetTile(a, 1);
    switch (a->a0a) {
    case STAMP_2X2:
        Stamp_SetCell((u16)cell, a);
        Stamp_SetCell((u16)(cell + 1), a);
        Stamp_SetCell((u16)(cell + 0x40), a);
        Stamp_SetCell((u16)(cell + 0x41), a);
        break;
    case STAMP_3X3:
        Stamp_SetCell((u16)cell, a);
        Stamp_SetCell((u16)(cell + 1), a);
        Stamp_SetCell((u16)(cell + 2), a);
        Stamp_SetCell((u16)(cell + 0x40), a);
        Stamp_SetCell((u16)(cell + 0x41), a);
        Stamp_SetCell((u16)(cell + 0x42), a);
        Stamp_SetCell((u16)(cell + 0x80), a);
        Stamp_SetCell((u16)(cell + 0x81), a);
        Stamp_SetCell((u16)(cell + 0x82), a);
        break;
    case STAMP_4X4:
        Stamp_SetCell((u16)cell, a);
        Stamp_SetCell((u16)(cell + 1), a);
        Stamp_SetCell((u16)(cell + 2), a);
        Stamp_SetCell((u16)(cell + 3), a);
        Stamp_SetCell((u16)(cell + 0x40), a);
        Stamp_SetCell((u16)(cell + 0x41), a);
        Stamp_SetCell((u16)(cell + 0x42), a);
        Stamp_SetCell((u16)(cell + 0x43), a);
        Stamp_SetCell((u16)(cell + 0x80), a);
        Stamp_SetCell((u16)(cell + 0x81), a);
        Stamp_SetCell((u16)(cell + 0x82), a);
        Stamp_SetCell((u16)(cell + 0x83), a);
        Stamp_SetCell((u16)(cell + 0xc0), a);
        Stamp_SetCell((u16)(cell + 0xc1), a);
        Stamp_SetCell((u16)(cell + 0xc2), a);
        Stamp_SetCell((u16)(cell + 0xc3), a);
        break;
    default:
        Stamp_SetCell((u16)cell, a);
        break;
    }
    if (a->a0a != STAMP_1X1)
        Ent_PlaySfx(SFX_STAMP_LARGE);
    else
        Ent_PlaySfx(SFX_STAMP_SMALL);
}
