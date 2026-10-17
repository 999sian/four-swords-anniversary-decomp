// Group h of cluster 0x02064e74-0x02067040 -- the tile-stamp states of the actor machine.
//
// Same `Actor` record as regiona18 (0x94 bytes, state byte at +0x14).  The five functions here
// are the "stamp" family: an enter that seeds a 100-tick countdown, a tick that ages five
// per-kind counters, a glyph spawn, the countdown step that drives both, and the 4-way
// tile-stamp dispatch that pushes u16 tile codes at the camera-relative cell.
#define EXTERN_C_DECL extern "C"

#include "regiona25h.h"
 #include "../region.h"

extern "C" void F_02076858(...);

extern "C" void func_0200db54(...);

extern "C" void data_020da41c(...);

extern "C" void func_02050390(...);

extern "C" const u32 data_020da460[];

// rom: 0x020665dc Actor_EnterTileStamp
void Actor_EnterTileStamp(Actor* a)
{
    a->state++;
    a->a45 = 100;
    a->a3c = 0x89;
    a->a40 = 0x38;
    a->a3f = 0x3e;
    a->anim3 = data_020da460[a->a0a];
    a->f5c = 0x21aa;
}

// Neighbours, reached only from the functions below.
void Actor_StampCountdown(Actor* a, u8* counter);   // 0x02066818
void Actor_StampTiles(Actor* a);                     // 0x02066910
void Actor_SpawnGlyph(Actor* a);                     // 0x0206677c

// rom: 0x02066630 Actor_StampTick
void Actor_StampTick(Actor* a)
{
    if (a->b7c != 0)
        a->b7c = a->b7c - 1;
    if (a->b7d != 0)
        a->b7d = a->b7d - 1;
    if (a->b7e != 0)
        a->b7e = a->b7e - 1;
    if (a->b7f != 0)
        a->b7f = a->b7f - 1;
    if (a->a18 != 0)
        a->a18 = a->a18 - 1;

    if ((a->a41 & 0x80) == 0)
        return;

    switch (((u8*)a->a4c)[0x0a]) {
    case 0:
        if (a->b7c != 0)
            return;
        Actor_StampCountdown(a, &a->b7c);
        return;
    case 1:
        if (a->b7d != 0)
            return;
        Actor_StampCountdown(a, &a->b7d);
        return;
    case 2:
        if (a->b7e != 0)
            return;
        Actor_StampCountdown(a, &a->b7e);
        return;
    case 3:
        if (a->b7f != 0)
            return;
        Actor_StampCountdown(a, &a->b7f);
        return;
    default:
        if (a->a18 != 0)
            return;
        Actor_StampCountdown(a, &a->a18);
        return;
    }
}

extern "C" void func_02067770(...);
extern "C" void func_02067040(...);
extern "C" void func_0205747c(...);
extern "C" void Ent_Free(...);

// rom: 0x0206672c func_0206672c
// Steps the +0x17 counter against the +0x18 limit: on odd ticks below the limit it calls
// func_02067770; at the limit it calls func_02067040, func_0205747c(8, 0) and frees the actor.
extern "C" void func_0206672c(Actor* a)
{
    a->timer = a->timer + 1;
    if (a->timer < a->a18) {
        if (a->timer & 1)
            func_02067770(a);
        return;
    }
    func_02067040(a);
    func_0205747c(8, 0);
    Ent_Free(a);
}

// rom: 0x0206677c Actor_SpawnGlyph
extern "C" u32 Rand32(void);
void Actor_SpawnGlyph(Actor* a)
{
    Actor* g = ((Actor* (*)(int, int, int))F_02076858)(15, 15, 0);
    if (g == 0) return;
    u8 kind = a->a0a;
    u32 r1 = Rand32();
    u32 r2 = Rand32();
    s32 x0 = ((const s8*)data_020da41c)[kind] + (r1 % (kind + 2)) * 16;
    u16 x = x0 + (r2 & 7) - 4;
    ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(a, g, (s16)x << 16, (s16)((Rand32() & 0x1f) - 0x10) << 16);
}

// rom: 0x02066818 Actor_StampCountdown
void Actor_StampCountdown(Actor* a, u8* counter)
{
    u8 cost;
    u8 left;
    Party* p;
    u8* sub28;
    u8* subbc;

    p = (Party*)a->a4c;
    if (p->f40 >= 36)
        return;

    cost = g_tab4ec[p->f40];
    if (cost == 0)
        return;

    *counter = 8;

    if (Game_IsBusy(GetGlobalContext()) == 0 && ((u8*)Func_02093b5c())[1] != 0) {
        sub28 = (u8*)g_party[0].w28;
        subbc = (u8*)g_party[0].wbc;
        if (sub28[0x21] == subbc[0x21])
            cost = (u8)(cost * 2);
    }

    a->a45 = (u8)(cost > a->a45 ? 0 : a->a45 - cost);
    left = a->a45;

    if (left != 0) {
        if (a->mask == 0 && left < 50) {
            Actor_StampTiles(a);
            a->mask = 1;
        }
        Actor_SpawnGlyph(a);
        return;
    }

    a->state = a->state + 1;
    a->timer = 0;
    a->a18 = (u8)((a->a0a + 1) * 2);
    a->a3c = (u8)(a->a3c & 0x7f);
}

// rom: 0x02066910 Actor_StampTiles
void Actor_StampTiles(Actor* a)
{
    const u16* codes = (const u16*)g_tab470[a->a0a];
    s32 yc;
    s32 xc;
    u16 cell;

    switch (a->a0a) {
    case 0:
        yc = ((s32)a->y - g_org[13]) >> 4;
        xc = ((s32)a->x - 8 - g_org[12]) >> 4;
        cell = (u16)(yc * 64 | xc);
        Func_02021c28(codes[0], cell - 65, a->id);
        Func_02021c28(codes[1], cell - 64, a->id);
        Func_02021c28(codes[2], cell - 63, a->id);
        Func_02021c28(codes[3], cell - 62, a->id);
        Func_02021c28(codes[4], cell - 1, a->id);
        Func_02021c28(codes[5], cell + 0, a->id);
        Func_02021c28(codes[6], cell + 1, a->id);
        Func_02021c28(codes[7], cell + 2, a->id);
        Func_02021c28(codes[8], cell + 63, a->id);
        Func_02021c28(codes[9], cell + 64, a->id);
        Func_02021c28(codes[10], cell + 65, a->id);
        Func_02021c28(codes[11], cell + 66, a->id);
        break;
    case 1:
        yc = ((s32)a->y - g_org[13]) >> 4;
        xc = ((s32)a->x - g_org[12]) >> 4;
        cell = (u16)(yc * 64 | xc);
        Func_02021c28(codes[0], cell - 66, a->id);
        Func_02021c28(codes[1], cell - 65, a->id);
        Func_02021c28(codes[2], cell - 64, a->id);
        Func_02021c28(codes[3], cell - 63, a->id);
        Func_02021c28(codes[4], cell - 62, a->id);
        Func_02021c28(codes[5], cell - 2, a->id);
        Func_02021c28(codes[6], cell - 1, a->id);
        Func_02021c28(codes[7], cell + 0, a->id);
        Func_02021c28(codes[8], cell + 1, a->id);
        Func_02021c28(codes[9], cell + 2, a->id);
        Func_02021c28(codes[10], cell + 62, a->id);
        Func_02021c28(codes[11], cell + 63, a->id);
        Func_02021c28(codes[12], cell + 64, a->id);
        Func_02021c28(codes[13], cell + 65, a->id);
        Func_02021c28(codes[14], cell + 66, a->id);
        break;
    case 2:
        yc = ((s32)a->y - g_org[13]) >> 4;
        xc = ((s32)a->x - 8 - g_org[12]) >> 4;
        cell = (u16)(yc * 64 | xc);
        Func_02021c28(codes[0], cell - 66, a->id);
        Func_02021c28(codes[1], cell - 65, a->id);
        Func_02021c28(codes[2], cell - 64, a->id);
        Func_02021c28(codes[3], cell - 63, a->id);
        Func_02021c28(codes[4], cell - 62, a->id);
        Func_02021c28(codes[5], cell - 61, a->id);
        Func_02021c28(codes[6], cell - 2, a->id);
        Func_02021c28(codes[7], cell - 1, a->id);
        Func_02021c28(codes[8], cell + 0, a->id);
        Func_02021c28(codes[9], cell + 1, a->id);
        Func_02021c28(codes[10], cell + 2, a->id);
        Func_02021c28(codes[11], cell + 3, a->id);
        Func_02021c28(codes[12], cell + 62, a->id);
        Func_02021c28(codes[13], cell + 63, a->id);
        Func_02021c28(codes[14], cell + 64, a->id);
        Func_02021c28(codes[15], cell + 65, a->id);
        Func_02021c28(codes[16], cell + 66, a->id);
        Func_02021c28(codes[17], cell + 67, a->id);
        break;
    case 3:
        yc = ((s32)a->y - g_org[13]) >> 4;
        xc = ((s32)a->x - g_org[12]) >> 4;
        cell = (u16)(yc * 64 | xc);
        Func_02021c28(codes[0], cell - 67, a->id);
        Func_02021c28(codes[1], cell - 66, a->id);
        Func_02021c28(codes[2], cell - 65, a->id);
        Func_02021c28(codes[3], cell - 64, a->id);
        Func_02021c28(codes[4], cell - 63, a->id);
        Func_02021c28(codes[5], cell - 62, a->id);
        Func_02021c28(codes[6], cell - 61, a->id);
        Func_02021c28(codes[7], cell - 3, a->id);
        Func_02021c28(codes[8], cell - 2, a->id);
        Func_02021c28(codes[9], cell - 1, a->id);
        Func_02021c28(codes[10], cell + 0, a->id);
        Func_02021c28(codes[11], cell + 1, a->id);
        Func_02021c28(codes[12], cell + 2, a->id);
        Func_02021c28(codes[13], cell + 3, a->id);
        Func_02021c28(codes[14], cell + 61, a->id);
        Func_02021c28(codes[15], cell + 62, a->id);
        Func_02021c28(codes[16], cell + 63, a->id);
        Func_02021c28(codes[17], cell + 64, a->id);
        Func_02021c28(codes[18], cell + 65, a->id);
        Func_02021c28(codes[19], cell + 66, a->id);
        Func_02021c28(codes[20], cell + 67, a->id);
        break;
    }
}
