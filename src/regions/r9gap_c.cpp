// Band 0x020279D0, 0x02028240, 0x020284D4, 0x0202A754 and the two 4-byte stubs 0x0202CC40 /
// 0x0202CDD4 of the 0x02020000-0x02030000 gap.  Set_Mode (0x02029A68) is claimed from the carved
// unit src/regions/s1_drv.cpp, as func_02029a68.
#include "r9gap.h"

// 0x0212C530, read as a word by Sel_NibbleSync.
extern u32 g_r9c_12c530;

// 0x0212C7F0: 8-byte records.  0x0212C858: one byte per record.
struct Tab8_9D { u32 a; u32 b; };
extern Tab8_9D g_r9d_tab[16];             // 0x0212C7F0
struct Tab4_9D { u8 b0; u8 p1[3]; };
extern Tab4_9D g_r9d_tab4[16];            // 0x0212C858

// 0x020279d0 - halfword pair written three ways, selected by r1.
struct Pair9D { u16 a; u16 b; };

// rom: 0x020279d0 Pair_Select
void Pair_Select(Pair9D* p, s32 sel, u16 v)
{
    switch (sel) {
    case 0: p->a = 0xc; p->b = 0xc; break;
    case 1: p->a = v;   p->b = 0xc; break;
    default: p->a = v;  p->b = v;   break;
    }
}

// rom: 0x02028240 Sel_NibbleSync
// Both levers are load-bearing: name the record directly (a local Rec9C* reloads the byte) and
// re-derive the nibble with `b3 &= 0xf` (storing a cached one changes the load/store schedule).
void Sel_NibbleSync(void)
{
    if (((g_r9c_12c530 >> 8) & 0xf) != (g_r9c_rec.b3 & 0xf)) {
        g_r9c_rec.b1 = 4;
        g_r9c_rec.b2 = 0;
        g_r9c_rec.b3 &= 0xf;
    }
}

// rom: 0x020284d4 Tab8_Put
void Tab8_Put(u32 i, u32 a, u32 b, u8 c)
{
    u8* base = (u8*)g_r9d_tab;
    *(u32*)(base + i * 8) = a;
    *(u32*)(base + i * 8 + 4) = b;
    g_r9d_tab4[i].b0 = c;
}

// rom: 0x0202a754 Key_Filter
u32 Key_Filter(u32 a, u32 b)
{
    u32 m1 = 0x0000FFE7;
    u32 m2 = 0xFF7F0068;
    a &= m1;
    if (a & 0x20) { a &= ~0x20u; a |= 0x800000u; }
    if (a & 0x40) { a &= ~0x40u; a |= 0x10u; }
    b &= m2;
    return a | b;
}
