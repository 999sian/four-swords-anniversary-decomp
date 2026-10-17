// Slice 15, ARM9 block 0x0209dd44..0x020ac594.  This file covers the Cls_021249a4 window/list
// item widget and its secondary-base vtable Cls_02124a04 (base subobject at +0x04, hence the
// -4 thunks at 0x020a6158..0x020a6278).  Claims in docs/decomp/s15.tsv.
#pragma once

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

// The font record getFont() hands back.  0x020a5f14 does: getFont() -> [0] -> +0x08 -> [1],
// reading a byte.  The pad is 8 bytes, not 4: a 4-byte pad silently places the load at +0x4.
struct Font {
    u32  pad00;
    u32  pad04;
    u8*  row;   // +0x08
};

struct Cls_021249a4 {
    void* vptr;                    // +0x000

    // --- +0x04..+0x10 ARE NOT REACHED BY ANY Cls_021249a4 FUNCTION IN THIS BLOCK. ------------
    // They were written from 0x020a6278, which dsd names DatalinkReader::checkHeader -- a
    // different record.  Their offsets are therefore unconfirmed for this class and their types
    // are guesses.  A width audit of every ldr/ldrh/ldrb/str/strh/strb in 0x020a5d44..0x020a62a0
    // shows the only offsets this class actually touches are +0x60, +0x94, +0x95, +0x98, +0x9c,
    // +0xa0, +0xa4, +0xa8, +0xb0, +0xb4 and +0xb8.  Nothing below +0x14 appears at all.
    //
    // They are kept because the +0x10 row base and the +0x06 index are the natural reading of
    // DatalinkReader's `add r0,r4,#16 ; add r0,r0,r2,lsl #3` (an array of 8-byte records indexed
    // by a halfword).  Treat them as unproven.  A field that is the right bytes at the right
    // offset but the wrong TYPE is the same class of defect as Slice05's `u8 pad4c[4]`, and it
    // never presents as a layout bug: it shows up as a wrong load width, which reads downstream
    // as a register-allocation tie.
    u8    m04;                     // +0x004  UNVERIFIED for this class
    u8    m05;                     // +0x005  UNVERIFIED
    u16   m06;                     // +0x006  UNVERIFIED; DatalinkReader indexes rows by it
    s32   m08;                     // +0x008  UNVERIFIED
    u16   m0c;                     // +0x00c  UNVERIFIED
    void* m10;                     // +0x010  UNVERIFIED; base of 8-byte records, not a u8*

    u8    pad14[0x60 - 0x14];      // +0x014
    void* m60;                     // +0x060  a table; +0x38 is `ldr`, +0x5c is `ldrsh` (s16)
    u8    pad64[0x94 - 0x64];      // +0x064
    u8    m94;                     // +0x094  "row live" gate: every virtual short-circuits on it
    u8    m95;                     // +0x095
    u8    pad96[0x98 - 0x96];      // +0x096
    s32   m98;                     // +0x098  a byte extent; always added as `+ 16`
    s32   m9c;                     // +0x09c
    s32   ma0;                     // +0x0a0  frame counter; vf05 increments it
    s32   ma4;                     // +0x0a4  cursor
    s32   ma8;                     // +0x0a8  pointer into m98
    u8    padac[0xb0 - 0xac];      // +0x0ac  REAL HOLE, not slack.  Without it every access
    s32   mb0;                     // +0x0b0  pointer into m98       past +0xa8 is 4 bytes off,
    s32   mb4;                     // +0x0b4                          AND sizeof comes out 0xb4
    s32   mb8;                     // +0x0b8                          instead of 0xbc.  Verified
                                                               // both directions: widening
                                                               // this hole by 4 and growing
                                                               // pad96 by 4 each break the
                                                               // build; each restores it.
};

// sizeof(Cls_021249a4) == 0xbc, sizeof(Font) == 0x0c.  Both are recorded here as claims rather
// than assertions on purpose.  A compile-time offset guard was written for this header and
// removed: on dsi/1.2p1 it was accepted in a standalone probe and rejected inside the header, and
// every macro spelling was measured and refused -- token pasting in the array-bound position, two
// declarations joined by a backslash continuation, a helper macro used inside a bound, and the
// `cond ? 1 : -1` equality form, which compiled at seventeen assertions and then began rejecting
// correct ones after an unrelated edit.  That instability is consistent with what several other
// clusters have measured independently, and a guard that intermittently refuses to compile is
// worse than a comment that says what to check.  If you add one back, control it in BOTH
// directions: a single difference bound only catches a field that is too small, never one that is
// too large, and a guard that has never been seen to fail is not a guard.

// Cls_02124a04: the derived view whose Cls_021249a4 base sits at +0x04, so every inherited
// virtual gets a -4 thunk.  It adds no state of its own.
struct Cls_02124a04 : Cls_021249a4 {
};
