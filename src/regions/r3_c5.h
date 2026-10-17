// Region r3_c5 - chunk 0x0208994c..0x02088138 (ARM9, thumb), the object/animation
// state cluster that a4.cpp and a6_actor.cpp reach into.
//
// The record is NOT the 0x94-byte Actor of a13_actor.h.  It is a second, larger
// object: the widest field any function in this chunk touches is the byte at
// +0x8B (0x02087B20 `ldrb r3,[r1,#0x8b]`), and 0x02087978 walks a 15-entry u32
// array at +0x40 of the *second* argument.  Offsets are read off the ROM's own
// displacement immediates, not off a table:
//
//   +0x0C  a word     (0x02087B68 `str r2,[r0,#0xc]`)
//   +0x14  a byte     state number, set to 1 / 0x13 by the two flag resets
//   +0x15  a byte     cleared by the same two
//   +0x16  a byte     cleared by the same two
//   +0x17  a byte     frame counter, +/- 1
//   +0x18  a byte     decremented every tick by 0x020839A0
//   +0x1B  a byte     read by 0x020877E4 / 0x020871B6
//   +0x1C  a byte     `&3` and `&0xFC` masks, 0x020839A0 and 0x020899EC
//   +0x22  a halfword the ring-key seed at 0x0208797C, `>> 1`
//   +0x24  a halfword compared against a table constant at 0x02087B7E
//   +0x26  a byte     tested for zero by 0x02087920
//   +0x29  a byte     shifted right 2 and tested at 0x020877E4
//   +0x2E  a byte     cleared at 0x02087842
//   +0x36  a halfword read-modify-written, 0x02087158 / 0x020871CE
//   +0x3C  a byte     `&0x7F` and `|0x80`, 0x0208714C / 0x020871DC
//   +0x3D  a byte     set to 0xE8 at 0x020871E2, cleared at 0x02087934
//   +0x40  u32[15]    the priority ring walked by 0x02087978
//   +0x50  a halfword `>> 14` feeds the ring key - this is ring slot 4
//   +0x8B  a byte     `&0x80` / `&0xC0` flag word read by 0x02087B3E
//
// Widths are declared as the ROM's instruction implies (mwcc loads are
// word-width here, so a byte field must be a `u8` and a halfword field a `u16`
// or the generated load width will not match).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

// The 0x3C bytes at +0x40 are read three different ways by three functions:
// as a 15-entry u32 ring (0x02087978), as the halfword at +0x50 (same
// function), and as the bytes at +0x40/+0x42/+0x46 (0x02087650, 0x020877E4).
// +0x50 IS ring slot 4, so these are overlays, not three fields.  Modelled as a
// union - a data-layout fact, not a codegen trick: the ROM indexes the ring
// with `adds r1,#0x40`, reads +0x50 with `movs r5,#0x50 ; ldrh r5,[r0,r5]`,
// and reaches +0x42/+0x46 with `movs r3,#0x42 ; strb r2,[r0,r3]` (a byte
// store past the last encodable 5-bit displacement, which is why the ROM
// needs a register for the offset at all).
struct C5RingB {
    u8  lo[0x10];    // +0x00  absolute +0x40 .. +0x4F
    u16 h50;         // +0x10  absolute +0x50
    u8  hi[0x2a];    // +0x12  absolute +0x52 .. +0x7B
};
union C5Ring {
    u32      w[15];  // the ring
    C5RingB  b;
};

// The word at +0x0C and the byte at +0x0D are the same four bytes: 0x02087B68
// stores a word there and 0x020877E4 loads +0x0D.  An overlay, so a union.
struct C5WB { u8 c, d, e, f; };
union C5W {
    u32   w;
    C5WB  b;
};
#define C5W_OFF(g) ((int)(long)&((C5WB*)0)->g)
typedef char c5_chk_w_d[(C5W_OFF(d) == 1) ? 1 : -1];

struct C5Obj {
    u8     f00[2];     // +0x00  the two low bytes; no function in this chunk
                         //     reads them, they only fix the alignment of the rest
    s8     f02;        // +0x02  read signed by 0x020877E4 (`ldrsb r2,[r1,#2]`)
    u8     f03;
    u8     f04;        // +0x04  tested for zero by 0x020877E4
    u8     f05;
    u8     f06;        // +0x06  cleared by 0x020877E4
    u8     f07;
    u8     f08;
    u8     f09;
    u8     f0a;        // +0x0A  set to 0x80 by 0x020877E4
    u8     f0b;        // +0x0B  tested by 0x020877E4
    C5W    f0c;        // +0x0C  a word (0x02087B68), or its byte +0x0D
                         //     (0x020877E4 copies +0x0D to +0x2B)
    u8     f10;
    u8     f11;
    u8     f12;
    u8     f13;
    u8     f14;        // +0x14  state number
    u8     f15;        // +0x15
    u8     f16;        // +0x16
    u8     f17;        // +0x17  frame counter
    u8     f18;        // +0x18  decremented by 0x020839A0
    u8     f19;
    u8     f1a;
    u8     f1b;        // +0x1B
    u8     f1c;        // +0x1C  packed flag byte
    u8     f1d;
    u8     f1e;
    u8     f1f;
    u8     f20;
    u8     f21;
    u16    f22;        // +0x22  the ring-key seed
    u16    f24;        // +0x24
    u8     f26;        // +0x26  tested for zero by 0x02087920
    u8     f27;
    u8     f28;
    u8     f29;        // +0x29  `>> 2` tested at 0x020877E4
    u8     f2a;
    u8     f2b;
    u8     f2c;
    u8     f2d;
    u8     f2e;        // +0x2E  cleared at 0x02087842
    u8     f2f;
    u32    f30;        // +0x30
    u16    f34;        // +0x34
    u16    f36;        // +0x36  read-modify-written
    u8     f38;
    u8     f39;
    u8     f3a;
    u8     f3b;
    u8     f3c;        // +0x3C  `&0x7F` / `|0x80`
    u8     f3d;        // +0x3D
    u8     f3e;        // +0x3E  `&0xC0`
    u8     f3f;
    C5Ring f40;        // +0x40  the 0x3C-byte ring; see the union above
    u16    f7c;        // +0x7C
    u8     pad7e[0x0d];
    u8     f8b;        // +0x8B  packed flag byte
};

// The record is 0x8C long because of the byte at +0x8B.  Each bound below
// carries the offset itself, so a wrong expectation is a compile error rather
// than a silent pass, and each was negative-controlled (see docs/decomp/r3_c5.tsv).
#define C5_OFF(f) ((int)(long)&((C5Obj*)0)->f)
typedef char c5_chk_f8b[(C5_OFF(f8b) == 0x8b) ? 1 : -1];
typedef char c5_chk_ring[(C5_OFF(f40) == 0x40) ? 1 : -1];
typedef char c5_chk_f36[(C5_OFF(f36) == 0x36) ? 1 : -1];
typedef char c5_chk_f3d[(C5_OFF(f3d) == 0x3d) ? 1 : -1];
typedef char c5_chk_f22[(C5_OFF(f22) == 0x22) ? 1 : -1];
typedef char c5_chk_f02[(C5_OFF(f02) == 0x02) ? 1 : -1];
typedef char c5_chk_f0a[(C5_OFF(f0a) == 0x0a) ? 1 : -1];
typedef char c5_chk_f0c[(C5_OFF(f0c) == 0x0c) ? 1 : -1];
typedef char c5_chk_f1b[(C5_OFF(f1b) == 0x1b) ? 1 : -1];
typedef char c5_chk_f29[(C5_OFF(f29) == 0x29) ? 1 : -1];
// The ring is a union, and a union member address IS a valid constant
// expression for this compiler - checked, not assumed: the same form with a
// deliberately wrong expectation (h50 == 0x11) fails the build, so these three
// bounds discriminate.  An earlier revision of this comment claimed the form
// was illegal and worked around it via the byte-view struct; that claim was
// wrong and had been repeated to peers, so the direct form is restored here.
#define C5R_OFF(g) ((int)(long)&((C5Ring*)0)->b.g)
typedef char c5_chk_r_lo[(C5R_OFF(lo) == 0x00) ? 1 : -1];
typedef char c5_chk_r_h50[(C5R_OFF(h50) == 0x10) ? 1 : -1];
typedef char c5_chk_r_hi[(C5R_OFF(hi) == 0x12) ? 1 : -1];

// ---------------------------------------------------------------------------
// External callees.  The linker resolves these, so only the shape matters.
// Return widths are chosen from the caller's use of the flags / r0.
// Only the callees the five functions in r3_c5.cpp actually call are declared.
// ---------------------------------------------------------------------------
extern "C" {
u8    C5_02085a9c(C5Obj* a);
u8    C5_020857a0(C5Obj* a);
}

// ---------------------------------------------------------------------------
// The ARM tile/entry record at 0x02082D68.  Only three fields are read:
// a halfword at +0, a halfword counter at +6 and a word at +8 that becomes the
// first argument of the bl.  Declared to exactly that, because mwcc emits a
// word-wide load for anything wider and a halfword store only for a `u16`.
// ---------------------------------------------------------------------------
struct C5Tile {
    u16  f00;        // +0x00  the packed word, `>> 8` and `>> 14` (signed)
    u8   pad02[4];
    u16  f06;        // +0x06  a countdown compared against 0xFFFF
    u32  f08;        // +0x08  first argument of the bl
};

#define C5T_OFF(f) ((int)(long)&((C5Tile*)0)->f)
typedef char c5t_chk_f06[(C5T_OFF(f06) == 6) ? 1 : -1];
typedef char c5t_chk_f08[(C5T_OFF(f08) == 8) ? 1 : -1];

extern "C" {
void  C5_02015b5c(u32 a, u32 b, u32 c);
u16   g_02117e64[];      // 0x02117E64  the halfword table indexed by the packed top bits
}
