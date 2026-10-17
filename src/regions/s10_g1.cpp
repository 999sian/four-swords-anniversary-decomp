// Group 1 of slice 0x02067040-0x0206DC1C: the per-screen state bodies of the
// 0x0206DC1C+ Chime/cog block, 0x02067040-0x02068290.
//
// Three idioms recur and are worth naming once:
//
//  * the "+0x1C control word" prologue every *enter* body opens with --
//        ctrl = (ctrl & ~3) | 2;  ctrl &= ~0xC000;  ctrl = (ctrl & ~0xC0000000) | 0x40000000;
//    written as separate statements, never hoisted into a local (docs/CODegen.md 2);
//  * the camera-relative cell index, which every *tick* body recomputes
//        cell = (u16)((((y - cam.f1a) >> 4) * 64) | ((x - cam.f18) >> 4));
//    the `* 64` spelling is the one that produces asr/lsl/orr (docs/CODegen.md 13r-bis);
//  * the "still counting?" gate, `if (--p->f17) return;`, which mwcc if-converts.
//
// Carved unit 0x02067040-0x02067890 (dsd/arm9/delinks.txt): func_02067040 and func_02067770.
// The group's other bodies live in w7_s10_g1_x.cpp.  Callees and tables are referenced by their
// dsd/arm9/symbols.txt names (s10.h's func_0201c28, Alloc_Class and g_0212c648 are the
// image's func_02021c28, F_02076858 and data_0212c648).
#define EXTERN_C_DECL extern "C"

#include "s10.h"

extern "C" {
void  func_02021c28(u16 a, u16 b, int c);          // 0x02021C28 (s10.h: func_0201c28)
void* F_02076858(int cls, int count, int index);   // 0x02076858 (s10.h: Alloc_Class)
extern u8   data_0212c648[];      // 0x0212C648  camera box (s10.h: g_0212c648)
extern u8   data_020da420[];      // 0x020DA420  u8[] lut
extern u16* data_020da450[];      // 0x020DA450  u16*[] per-mode tile blocks

// rom: 0x02067040 func_02067040
//
// The one 0x730-byte function in this group: a four-way switch on the screen byte +0x0A that
// repaints a 3x3-ish patch of the tile map.  Each arm walks a per-mode block of u16 tile ids
// (data_020da450[mode]) and hands every one of them to func_02021c28 with the cell index it
// belongs at, so the arms differ only in which offsets they walk and in whether the cell
// formula subtracts 8 from x first.
//
// Two things are load-bearing and are not free choices:
//
//  * the cell is computed once and held in a callee-saved register across all the calls, and
//    so is the tile block pointer -- so both are *named* locals (docs/CODegen.md 13z: the ROM
//    is the code that declined to optimise);
//  * the layer argument `p->f50` is re-read at every call site, so it is written inline every
//    time rather than hoisted into a local.
void func_02067040(void* p)
{
    u16* tab = data_020da450[F(u8, p, 0x0a)];
    u32 cell;

    switch (F(u8, p, 0x0a)) {
    case 0:
        cell = (u16)((((F(s16, p, 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) * 64)
                    | ((F(s16, p, 0x32) - 8 - *(u16*)(data_0212c648 + 0x18)) >> 4));
        func_02021c28(tab[0], (u16)(cell - 65), F(u16, p, 0x50));
        func_02021c28(tab[1], (u16)(cell - 64), F(u16, p, 0x50));
        func_02021c28(tab[2], (u16)(cell - 63), F(u16, p, 0x50));
        func_02021c28(tab[3], (u16)(cell - 62), F(u16, p, 0x50));
        func_02021c28(tab[4], (u16)(cell - 1), F(u16, p, 0x50));
        func_02021c28(tab[5], (u16)(cell + 0), F(u16, p, 0x50));
        func_02021c28(tab[6], (u16)(cell + 1), F(u16, p, 0x50));
        func_02021c28(tab[7], (u16)(cell + 2), F(u16, p, 0x50));
        func_02021c28(tab[8], (u16)(cell + 63), F(u16, p, 0x50));
        func_02021c28(tab[9], (u16)(cell + 64), F(u16, p, 0x50));
        func_02021c28(tab[10], (u16)(cell + 65), F(u16, p, 0x50));
        func_02021c28(tab[11], (u16)(cell + 66), F(u16, p, 0x50));
        break;
    case 1:
        cell = (u16)((((F(s16, p, 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) * 64)
                    | ((F(s16, p, 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4));
        func_02021c28(tab[0], (u16)(cell - 66), F(u16, p, 0x50));
        func_02021c28(tab[1], (u16)(cell - 65), F(u16, p, 0x50));
        func_02021c28(tab[2], (u16)(cell - 64), F(u16, p, 0x50));
        func_02021c28(tab[3], (u16)(cell - 63), F(u16, p, 0x50));
        func_02021c28(tab[4], (u16)(cell - 62), F(u16, p, 0x50));
        func_02021c28(tab[5], (u16)(cell - 2), F(u16, p, 0x50));
        func_02021c28(tab[6], (u16)(cell - 1), F(u16, p, 0x50));
        func_02021c28(tab[7], (u16)(cell + 0), F(u16, p, 0x50));
        func_02021c28(tab[8], (u16)(cell + 1), F(u16, p, 0x50));
        func_02021c28(tab[9], (u16)(cell + 2), F(u16, p, 0x50));
        func_02021c28(tab[10], (u16)(cell + 62), F(u16, p, 0x50));
        func_02021c28(tab[11], (u16)(cell + 63), F(u16, p, 0x50));
        func_02021c28(tab[12], (u16)(cell + 64), F(u16, p, 0x50));
        func_02021c28(tab[13], (u16)(cell + 65), F(u16, p, 0x50));
        func_02021c28(tab[14], (u16)(cell + 66), F(u16, p, 0x50));
        break;
    case 2:
        cell = (u16)((((F(s16, p, 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) * 64)
                    | ((F(s16, p, 0x32) - 8 - *(u16*)(data_0212c648 + 0x18)) >> 4));
        func_02021c28(tab[0], (u16)(cell - 66), F(u16, p, 0x50));
        func_02021c28(tab[1], (u16)(cell - 65), F(u16, p, 0x50));
        func_02021c28(tab[2], (u16)(cell - 64), F(u16, p, 0x50));
        func_02021c28(tab[3], (u16)(cell - 63), F(u16, p, 0x50));
        func_02021c28(tab[4], (u16)(cell - 62), F(u16, p, 0x50));
        func_02021c28(tab[5], (u16)(cell - 61), F(u16, p, 0x50));
        func_02021c28(tab[6], (u16)(cell - 2), F(u16, p, 0x50));
        func_02021c28(tab[7], (u16)(cell - 1), F(u16, p, 0x50));
        func_02021c28(tab[8], (u16)(cell + 0), F(u16, p, 0x50));
        func_02021c28(tab[9], (u16)(cell + 1), F(u16, p, 0x50));
        func_02021c28(tab[10], (u16)(cell + 2), F(u16, p, 0x50));
        func_02021c28(tab[11], (u16)(cell + 3), F(u16, p, 0x50));
        func_02021c28(tab[12], (u16)(cell + 62), F(u16, p, 0x50));
        func_02021c28(tab[13], (u16)(cell + 63), F(u16, p, 0x50));
        func_02021c28(tab[14], (u16)(cell + 64), F(u16, p, 0x50));
        func_02021c28(tab[15], (u16)(cell + 65), F(u16, p, 0x50));
        func_02021c28(tab[16], (u16)(cell + 66), F(u16, p, 0x50));
        func_02021c28(tab[17], (u16)(cell + 67), F(u16, p, 0x50));
        break;
    case 3:
        cell = (u16)((((F(s16, p, 0x36) - *(u16*)(data_0212c648 + 0x1a)) >> 4) * 64)
                    | ((F(s16, p, 0x32) - *(u16*)(data_0212c648 + 0x18)) >> 4));
        func_02021c28(tab[0], (u16)(cell - 67), F(u16, p, 0x50));
        func_02021c28(tab[1], (u16)(cell - 66), F(u16, p, 0x50));
        func_02021c28(tab[2], (u16)(cell - 65), F(u16, p, 0x50));
        func_02021c28(tab[3], (u16)(cell - 64), F(u16, p, 0x50));
        func_02021c28(tab[4], (u16)(cell - 63), F(u16, p, 0x50));
        func_02021c28(tab[5], (u16)(cell - 62), F(u16, p, 0x50));
        func_02021c28(tab[6], (u16)(cell - 61), F(u16, p, 0x50));
        func_02021c28(tab[7], (u16)(cell - 3), F(u16, p, 0x50));
        func_02021c28(tab[8], (u16)(cell - 2), F(u16, p, 0x50));
        func_02021c28(tab[9], (u16)(cell - 1), F(u16, p, 0x50));
        func_02021c28(tab[10], (u16)(cell + 0), F(u16, p, 0x50));
        func_02021c28(tab[11], (u16)(cell + 1), F(u16, p, 0x50));
        func_02021c28(tab[12], (u16)(cell + 2), F(u16, p, 0x50));
        func_02021c28(tab[13], (u16)(cell + 3), F(u16, p, 0x50));
        func_02021c28(tab[14], (u16)(cell + 61), F(u16, p, 0x50));
        func_02021c28(tab[15], (u16)(cell + 62), F(u16, p, 0x50));
        func_02021c28(tab[16], (u16)(cell + 63), F(u16, p, 0x50));
        func_02021c28(tab[17], (u16)(cell + 64), F(u16, p, 0x50));
        func_02021c28(tab[18], (u16)(cell + 65), F(u16, p, 0x50));
        func_02021c28(tab[19], (u16)(cell + 66), F(u16, p, 0x50));
        func_02021c28(tab[20], (u16)(cell + 67), F(u16, p, 0x50));
        break;
    default:
        break;
    }
}

// rom: 0x02067770 func_02067770
void func_02067770(void* p)
{
    void* q;

    q = F_02076858(0xf, 2, 0);
    if (q) {
        F(s16, q, 0x32) = F(s16, p, 0x32) - data_020da420[F(u8, p, 0x17) >> 1];
        F(s16, q, 0x36) = F(s16, p, 0x36) - 20;
        F(u16, q, 0x50) = F(u16, p, 0x50);
    }
    q = F_02076858(0xf, 2, 0);
    if (q) {
        F(s16, q, 0x32) = F(s16, p, 0x32) + data_020da420[F(u8, p, 0x17) >> 1];
        F(s16, q, 0x36) = F(s16, p, 0x36) - 20;
        F(u16, q, 0x50) = F(u16, p, 0x50);
    }
    q = F_02076858(0xf, 2, 0);
    if (q) {
        F(s16, q, 0x32) = F(s16, p, 0x32) - data_020da420[F(u8, p, 0x17) >> 1];
        F(s16, q, 0x36) = F(s16, p, 0x36) + 20;
        F(u16, q, 0x50) = F(u16, p, 0x50);
    }
    q = F_02076858(0xf, 2, 0);
    if (q) {
        F(s16, q, 0x32) = F(s16, p, 0x32) + data_020da420[F(u8, p, 0x17) >> 1];
        F(s16, q, 0x36) = F(s16, p, 0x36) + 20;
        F(u16, q, 0x50) = F(u16, p, 0x50);
    }
}
}
