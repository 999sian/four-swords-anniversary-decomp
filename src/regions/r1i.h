// Slice r1 - private types + externs. See docs/archive/r1_brief.md.
//
// Every type here is named R1i* so nothing in it can collide with another unit's
// header.  Global data symbols are spelled `g_<8 hex digits of the ROM address>`
// because that is the convention tools/pool_check.py resolves without --bases.
#ifndef R1I_H
#define R1I_H

#include "r1.h"

typedef long long s64;
typedef unsigned long long u64;

// 0x0201256c - two word fields that are mutually zeroed.
struct R1iPair { u8 r1i_pad00[0x54]; s32 r1i_f54; s32 r1i_f58; };

// 0x02017e4c - descriptor whose whole first 0x40 is cleared, with three live words.
struct R1iQt {
    s32 r1i_f00; s32 r1i_f04; s32 r1i_f08; s32 r1i_f0c; s32 r1i_f10;
    s32 r1i_f14; s32 r1i_f18; s32 r1i_f1c; s32 r1i_f20; s32 r1i_f24;
    s32 r1i_f28; s32 r1i_f2c; s32 r1i_f30; s32 r1i_f34; s32 r1i_f38;
    s32 r1i_f3c; s32 r1i_f40; s32 r1i_f44;
};

// 0x0201b98c - 0x24-stride row (16 halfwords then one word), 16 of them, then a
// separate 16-halfword tail.  The stride only works out if the row is exactly
// 0x20 + 0x4, so the trailing pad is load-bearing.
struct R1iRow { s16 r1i_h20[16]; s32 r1i_f40; };
struct R1iTbl {
    s32    r1i_f00;
    s32    r1i_f04;
    u16    r1i_h08;
    u16    r1i_h0a;
    u8     r1i_pad0c[0x14];
    R1iRow r1i_row[16];
    s16    r1i_h260[16];
};

// 0x0201d650 - callback list node.  +0x00 callee, +0x04 argument, +0x0c next.
struct R1iNode {
    void (*r1i_fn)(void*);
    void* r1i_arg;
    s32   r1i_f08;
    struct R1iNode* r1i_next;
};

// 0x0201bbe0 / 0x0201afc0 - the +0x18 chain and the two guard words.
struct R1iLink { s32 r1i_f00; struct R1iLink* r1i_next; };
struct R1iCtx  { u8 r1i_pad[0x18]; struct R1iLink* r1i_f18; };

// 0x02019b00 - the 0x300-byte card work area seen through the global.
struct R1iWork { u16 r1i_h00[6]; s16 r1i_h0c; s16 r1i_h0e; u8 r1i_b10[4]; u8 r1i_b14[2]; };
struct R1iWk { struct R1iWork* r1i_p; s32 r1i_f04; s32 r1i_f08; u8 r1i_pad0c[4]; };

// 0x02010a28 - the 64-bit allocator record: +0x08/+0x0c are one s64, +0x14 and
// +0x20/+0x24 are words, +0x2c is the byte budget.
struct R1iAlloc {
    u32   r1i_f00; u32 r1i_f04;
    u32   r1i_f08; u32 r1i_f0c;
    void* r1i_f10;
    u32   r1i_f14;
    u32   r1i_f18;
    u32   r1i_f1c;
    s32   r1i_f20;
    s32   r1i_f24;
    u32   r1i_f28;
    s32   r1i_f2c;
};

// 0x02011ea0 - 0x48-byte scratch record; the handle lives at +0x08 inside it.
struct R1iScratch { u8 r1i_hdr[8]; void* r1i_self; u8 r1i_tail[0x3c]; };

// 0x0201c7c4 - the polled device record.  +0x00 is a word of test bits.
struct R1iDev { u32 r1i_f00; u8 r1i_pad[0x34]; };

// 0x02016f48 - the 0x208-byte lock block.
struct R1iLock { u16 r1i_h00; u16 r1i_h02; u8 r1i_pad[4]; s32 r1i_f08; };

// 0x02012adc - four signed words in (`ldmib r0,{r4,lr}` is a 32-bit load pair,
// not halfwords), four 32-bit words out.
struct R1iH4 { s32 r1i_v[4]; };

// 0x02018510 - the hardware block.  Both live fields are at fixed offsets from
// the SAME base (the ROM does `mov ip,#0x4000000` once and every access is
// [ip,#imm]); two separate base pointers cost the `mov r1,r0` the ROM lacks.
struct R1iHw {
    u8          r1i_p0[6];
    volatile u16 r1i_f06;
    u8          r1i_p8[0x200];
    volatile u32 r1i_f208;
};

static inline u32 R1i_SwapF208(R1iHw* hw, u32 v)
{
    u32 old = hw->r1i_f208;
    hw->r1i_f208 = v;
    return old;
}

static inline void R1i_WaitF06(R1iHw* hw)
{
    while (hw->r1i_f06 != 0) {
    }
}

#endif // R1I_H
