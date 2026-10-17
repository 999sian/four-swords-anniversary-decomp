// Cluster slice 0x020623c8 — the second copy of the tile-bomb actor's direction switch.
//
// Actor_DrawTiles (0x02061e44) handles four of the eight directions; this one handles all
// eight.  Cases 0-3 are the same as DrawTiles' cases, including the second sprite block that
// only fires when the probe at +0x7c found a target.  Cases 4-7 repeat the first block of
// 0-3 unchanged (same priorities) and have no target block — the un-targeted half of the
// table.
//
// The tile row is reached from the context byte at +0x01: when it is 6, through two levels of
// indirection (g_pal19[6] + ctx[0x48] * 8 gives a record, whose byte +1 indexes the table);
// otherwise the byte itself indexes the table.  The a0b bit 2 picks the A or B table.
//
// The row-index expression is spelled out in every arm and ctx[1] is read in place: naming
// the index (u32 idx) or caching ctx[1] in a local/pointer makes mwcc hoist differently and
// the object misses the ROM's 2032 bytes (2016 B / 2048 B measured).
#include "regiona25j.h"

// rom: 0x020623c8 func_020623c8 (Actor_DrawShadow; dsd/the gaps link it as func_020623c8)
extern "C" void func_020623c8(Actor* a)
{
    const u16* t;
    s32 home;
    s32 tgt;

    if (g_ctxRaw[1] == 6) {
        const u8* m = (const u8*)(*(u32*)((const u8*)g_tbl19[g_ctxRaw[1]] + g_ctxRaw[0x48] * 8));

        if (a->a0b & 4)
            t = (const u16*)data_020d93bc[m[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
        else
            t = (const u16*)data_020d9380[m[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
    } else {
        if (a->a0b & 4)
            t = (const u16*)data_020d92d0[g_ctxRaw[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
        else
            t = (const u16*)data_020d9308[g_ctxRaw[1]] + (a->a7e * 0x18 + (a->a0b & 3) * 6);
    }

    home = a->w78;

    switch (a->a0b & 7) {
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
        return;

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
        return;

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
        return;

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
        return;

    case 4:
        func_02021c28(t[0], home - 0x41, 0x8000);
        func_02021c28(t[1], home - 0x40, 0x8000);
        func_02021c28(t[2], home - 0x3f, 0x8000);
        func_02021c28(t[3], home - 1, 0x4000);
        func_02021c28(t[4], home, 0x4000);
        func_02021c28(t[5], home + 1, 0x4000);
        return;

    case 5:
        func_02021c28(t[0], home - 0x40, 0x4000);
        func_02021c28(t[1], home - 0x3f, 0x8000);
        func_02021c28(t[2], home, 0x4000);
        func_02021c28(t[3], home + 1, 0x8000);
        func_02021c28(t[4], home + 0x40, 0x4000);
        func_02021c28(t[5], home + 0x41, 0x8000);
        return;

    case 6:
        func_02021c28(t[0], home - 1, 0x4000);
        func_02021c28(t[1], home, 0x4000);
        func_02021c28(t[2], home + 1, 0x4000);
        func_02021c28(t[3], home + 0x3f, 0x8000);
        func_02021c28(t[4], home + 0x40, 0x8000);
        func_02021c28(t[5], home + 0x41, 0x8000);
        return;

    case 7:
        func_02021c28(t[0], home - 0x41, 0x8000);
        func_02021c28(t[1], home - 0x40, 0x4000);
        func_02021c28(t[2], home - 1, 0x8000);
        func_02021c28(t[3], home, 0x4000);
        func_02021c28(t[4], home + 0x3f, 0x8000);
        func_02021c28(t[5], home + 0x40, 0x4000);
        return;
    }
}
