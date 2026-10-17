// Carved unit 0x02061d0c-0x020623c8 of the tile-bomb (bomb/mine) actor.
//
// `Actor` (0x94 bytes) carries a packed 16-bit tile coordinate at +0x78, the tile the probe
// settled on at +0x7c and an accumulated flag word at +0x7e.  0x02061d0c walks up to eight
// tiles along the a0b direction, starting three ahead, for one of the four target tiles
// 0x020d9324 lists for that direction; 0x02061dc4 / 0x02061e04 fold "the tile one step
// ahead is not 24" and "0x02083cdc returns 0x5c" into the +0x7e flags; 0x02061e44 pushes the
// direction's sprite records with func_02021c28 (the same switch is written again, all eight
// directions, at 0x020623c8 in regiona25j).
//
// The Thumb calls (the probe 0x02083ca8, the flag fold 0x02083cdc) link through odd lcf
// aliases, which the interworking pass turns into the ROM's BLX words.  0x02061dc4 reads the
// tile table at 0x02165fa8.  The functions this file held outside the unit's extent live in
// w7_regiona25e_x.cpp.
#define EXTERN_C_DECL extern "C"

#include "regiona25e.h"
#include "../region.h"

extern "C" const u32 data_020d9344[]; // row tables when ctx[1] == 6, indexed by the record's byte +1
extern "C" const u32 data_020d92ec[]; // row tables otherwise, indexed by ctx[1]
extern "C" u8 data_0212c7c8[];

extern "C" const u16 data_020d9324[][4];
extern "C" const s16 g_rowscale_020cf91c[];
extern "C" const u8 data_02165fa8[];
extern "C" int L_02083cdc(Actor* a);
extern "C" u16 f2083ca8(u16 pos, u16 id);
// rom: 0x02061d0c Actor_SearchTarget
extern "C" void func_02061d0c(Actor* a)
{
    u32 dir;
    s16 step;
    u16 pos;
    const u16* t;
    u16 i;
    a->w7c = 0xffff;
    dir = a->a0b & 7;
    if (dir >= 4)
        return;
    pos = a->w78;
    step = g_rowscale_020cf91c[dir];
    t = data_020d9324[dir];
    pos += (u16)(step * 3);
    for (i = 0; i < 8; i++) {
        u16 tile = f2083ca8(pos, a->id);
        if (t[0] == tile || t[1] == tile || t[2] == tile || t[3] == tile) {
            a->w7c = pos;
            return;
        }
        pos += (u16)step;
    }
}

// rom: 0x02061dc4 Actor_TileBlocked
extern "C" u32 func_02061dc4(Actor* a)
{
    return data_02165fa8[(u16)(a->w78 + g_rowscale_020cf91c[a->a0b & 3])] != 24;
}

// rom: 0x02061e04 Actor_UpdateFlags
extern "C" void func_02061e04(Actor* a)
{
    u16 f = a->a7e | func_02061dc4(a);
    a->a7e = f;

    if ((a->a0b & 4) == 0 && L_02083cdc(a) == 0x5c)
        a->a7e |= 2;
}

// The cases end in break, not return: with return, the last case's final two calls schedule
// differently from the ROM.
// rom: 0x02061e44 Actor_DrawTiles
extern "C" void func_02061e44(Actor* a)
{
    const u16* t;
    s32 home;
    s32 tgt;

    if (data_0212c7c8[1] == 6) {
        const u8* m = (const u8*)(*(u32*)((const u8*)g_tbl19[data_0212c7c8[1]] + data_0212c7c8[0x48] * 8));
        t = (const u16*)data_020d9344[m[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
    } else {
        t = (const u16*)data_020d92ec[data_0212c7c8[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
    }
    home = a->w78;
    switch (a->a0b & 3) {
    case 0:
        func_02021c28(t[0], home - 0x41, 0x8000);
        func_02021c28(t[1], home - 0x40, 0x8000);
        func_02021c28(t[2], home - 0x3f, 0x8000);
        func_02021c28(t[3], home - 1, 0x4000);
        func_02021c28(t[4], home, 0x4000);
        func_02021c28(t[5], home + 1, 0x4000);
        tgt = a->w7c;
        if (tgt == 0xffff)
            return;
        func_02021c28(t[12], tgt - 1, 0x4000);
        func_02021c28(t[13], tgt, 0x4000);
        func_02021c28(t[14], tgt + 1, 0x4000);
        func_02021c28(t[15], tgt + 0x3f, 0x8000);
        func_02021c28(t[16], tgt + 0x40, 0x8000);
        func_02021c28(t[17], tgt + 0x41, 0x8000);
        break;

    case 1:
        func_02021c28(t[0], home - 0x40, 0x4000);
        func_02021c28(t[1], home - 0x3f, 0x8000);
        func_02021c28(t[2], home, 0x4000);
        func_02021c28(t[3], home + 1, 0x8000);
        func_02021c28(t[4], home + 0x40, 0x4000);
        func_02021c28(t[5], home + 0x41, 0x8000);
        tgt = a->w7c;
        if (tgt == 0xffff)
            return;
        func_02021c28(t[12], tgt - 0x41, 0x8000);
        func_02021c28(t[13], tgt - 0x40, 0x4000);
        func_02021c28(t[14], tgt - 1, 0x8000);
        func_02021c28(t[15], tgt, 0x4000);
        func_02021c28(t[16], tgt + 0x3f, 0x8000);
        func_02021c28(t[17], tgt + 0x40, 0x4000);
        break;

    case 2:
        func_02021c28(t[0], home - 1, 0x4000);
        func_02021c28(t[1], home, 0x4000);
        func_02021c28(t[2], home + 1, 0x4000);
        func_02021c28(t[3], home + 0x3f, 0x8000);
        func_02021c28(t[4], home + 0x40, 0x8000);
        func_02021c28(t[5], home + 0x41, 0x8000);
        tgt = a->w7c;
        if (tgt == 0xffff)
            return;
        func_02021c28(t[-12], tgt - 0x41, 0x8000);
        func_02021c28(t[-11], tgt - 0x40, 0x8000);
        func_02021c28(t[-10], tgt - 0x3f, 0x8000);
        func_02021c28(t[-9], tgt - 1, 0x4000);
        func_02021c28(t[-8], tgt, 0x4000);
        func_02021c28(t[-7], tgt + 1, 0x4000);
        break;

    case 3:
        func_02021c28(t[0], home - 0x41, 0x8000);
        func_02021c28(t[1], home - 0x40, 0x4000);
        func_02021c28(t[2], home - 1, 0x8000);
        func_02021c28(t[3], home, 0x4000);
        func_02021c28(t[4], home + 0x3f, 0x8000);
        func_02021c28(t[5], home + 0x40, 0x4000);
        tgt = a->w7c;
        if (tgt == 0xffff)
            return;
        func_02021c28(t[-12], tgt - 0x40, 0x4000);
        func_02021c28(t[-11], tgt - 0x3f, 0x8000);
        func_02021c28(t[-10], tgt, 0x4000);
        func_02021c28(t[-9], tgt + 1, 0x8000);
        func_02021c28(t[-8], tgt + 0x40, 0x4000);
        func_02021c28(t[-7], tgt + 0x41, 0x8000);
        break;
    }
}
