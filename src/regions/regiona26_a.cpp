// Two functions of the 0x0202A128-0x0202A78C screen-mode driver cluster: the carved unit
// 0x0202A190-0x0202A39C (its out-of-range neighbours live in w7_regiona26_a_x.cpp).
//
// src/regions/regiona26.h is deliberately primitives-only and every band carries its own data map,
// so the addresses this band touches are declared here.  All names are band-prefixed.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"

// --- data -------------------------------------------------------------------------------------
extern u16  g_w_c510;   // 0x0212C510
extern u16  g_w_c514;   // 0x0212C514
extern u16  g_w_c518;   // 0x0212C518
extern u16  g_w_c51c;   // 0x0212C51C

struct Cnt26A548 { u8 b[4]; };                       // 0x0212C548
extern Cnt26A548 g_cnt_c548;

struct Cfg26AC5D4 {                                   // 0x0212C5D4
    u16 w0;
    u16 w2;
    u16 w4;
    u8  pad6[0x0A];
    u32 magic;
};
extern Cfg26AC5D4 g_cfg_c5d4;

// 0x02FFFFA8, read twice with no CSE between the two reads and never as a declared global: the
// ROM materialises its address once (in r2), loads through it twice, and shifts that same register
// for the 0x2FFF mask.  A declared extern costs a second pool word, and a plain `u16*` local folds
// the two ldrh into one, so the address has to be spelled as the literal cast.
#define FA8 ((volatile u16*)0x02FFFFA8)

// rom: 0x0202a190 Mode_InputPoll
// Folds the raw key state at 0x04000130 with the modifier halfword at 0x02FFFFA8 into a 13-bit
// request, then drives the 0x0212C51C retry timer and clears the 0x0212C5D4 block.
// volatile on both reads so 0x02FFFFA8 stays two loads, as in the ROM.
void Mode_InputPoll(void)
{
    u32 z = ((u32)*(volatile u16*)0x04000130 | FA8[0]) ^ (((u32)FA8) >> 12);
    z = z & (((u32)FA8) >> 12);
    u16 t = (u16)((u16)z & ~(((u16)z & 0x40) << 1) & ~(((u16)z & 0x20) >> 1));
    if ((FA8[0] & 0x8000) >> 15) {
        t = 0;
    }
    t &= 0x2fff;
    g_w_c510 = (u16)(t & ~g_w_c514);
    if (t == g_w_c514) {
        g_w_c51c = g_w_c51c - 1;
        if (g_w_c51c == 0) {
            g_w_c518 = t;
            g_w_c51c = 4;
        } else {
            g_w_c518 = 0;
        }
    } else {
        g_w_c51c = 20;
        g_w_c518 = g_w_c510;
    }
    g_w_c514 = t;
    g_cfg_c5d4.w4 = 0;
    g_cfg_c5d4.magic = 0;
    g_cfg_c5d4.w0 = 0;
    g_cfg_c5d4.w2 = 0;
}

// rom: 0x0202a2a0 Blink_Counters
// Four press-hold counters at 0x0212C548, one per bit of the 0x0212C514 halfword.  A clear bit
// zeroes its counter; a set bit bumps it.  Thirty or more frames of holding sets the bit back
// into the 0x0212C510 request halfword and restarts the count at 22.
void Blink_Counters(void)
{
    u16 st = g_w_c514;
    g_cnt_c548.b[0] = (st & 0x40u) ? g_cnt_c548.b[0] + 1u : 0u;
    g_cnt_c548.b[1] = (st & 0x10u) ? g_cnt_c548.b[1] + 1u : 0u;
    g_cnt_c548.b[2] = (st & 0x80u) ? g_cnt_c548.b[2] + 1u : 0u;
    g_cnt_c548.b[3] = (st & 0x20u) ? g_cnt_c548.b[3] + 1u : 0u;

    if (g_cnt_c548.b[0] >= 30) {
        g_w_c510 = g_w_c510 | 0x40u;
        g_cnt_c548.b[0] = 22;
    }
    if (g_cnt_c548.b[1] >= 30) {
        g_w_c510 = g_w_c510 | 0x10u;
        g_cnt_c548.b[1] = 22;
    }
    if (g_cnt_c548.b[2] >= 30) {
        g_w_c510 = g_w_c510 | 0x80u;
        g_cnt_c548.b[2] = 22;
    }
    if (g_cnt_c548.b[3] >= 30) {
        g_w_c510 = g_w_c510 | 0x20u;
        g_cnt_c548.b[3] = 22;
    }
}
