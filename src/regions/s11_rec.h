// Shared record layout for slice 11 (0x0206FFBC-0x020779B8).
//
// The slice is dominated by one 0x94-byte record type -- the per-player actor record that
// fn_02076858(kind, ...) hands out, base 0x0212CEB0 for the four players (stride 0x94) and
// the same size for the effect records.  src/regions/a8_actor.cpp carries a longer prose
// version of the same annotations; this header is the layout every s11_*.cpp includes.
//
// Two conventions the ROM forces and mwcc reproduces only when the source matches them:
//
//  * Several offsets carry two views.  +0x7C is a u16 to the cell scan and two bytes
//    (+0x7C cell, +0x7D animation row) to the enter/tick paths.  +0x1C and +0x28 are
//    4-byte words that some paths read as bit-field groups and others as plain values.
//    Each is a union here, never a wider field -- a wrong width shifts everything after it.
//  * The flag words at +0x1C/+0x28 are 2-bit groups.  mwcc's read/modify/write of a
//    `x.bNN:2` field is exactly the `bic`/`orr` pair the ROM emits, so declare them as
//    bit-fields and the shifts fall out of the compiler for free.

#ifndef S11_REC_H
#define S11_REC_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
typedef int            s32;

// +0x7C: cell (low byte) + animation row (high byte).
union F7C {
    struct { u8 cell; u8 row; } b;
    u16 w;
};

// +0x1C / +0x28: the same 4-byte word seen as a 2-bit group set, or as a link pointer.
union FL {
    u32 raw;
    struct {
        u32 b00:2;  u32 b02:1;  u32 b03:11;
        u32 b14:2;  u32 b16:2;  u32 b18:2;  u32 b20:2;  u32 b22:2;
        u32 b24:2;  u32 b26:2;  u32 b28:2;  u32 b30:2;
    } b;
    struct { u8 x0; u8 f29; u8 f2A; u8 f2B; } v;
};

struct Rec {
    u8     pad00[2]; // +0x00
    u8  f02;         // +0x02  scan state, 0x80 = skip this record
    u8  f03;         // +0x03  scan gate, non-zero = skip
    u8     pad04[4]; // +0x04
    u16 anim;        // +0x08  animation id
    u8  id;          // +0x0A  player slot 0..3
    u8  f0B;         // +0x0B  non-zero = the second half of a pair
    u32 f0C;         // +0x0C  timer
    u32 f10;         // +0x10
    u8  f14;         // +0x14  step counter
    u8  f15;         // +0x15  animation sub-step
    u8     pad16[1]; // +0x16
    u8  f17;         // +0x17  countdown
    u8  f18;         // +0x18
    u8     pad19[1]; // +0x19
    u8  f1A;         // +0x1A  0x80 = paired
    u8  f1B;         // +0x1B
    FL  f1C;         // +0x1C  flag word
    u8  f20;         // +0x20
    u8  f21;         // +0x21
    u8     pad22[1]; // +0x22
    u8  f23;         // +0x23  last facing handled
    u8  f24;         // +0x24  frame counter
    u8     pad25[2]; // +0x25
    u8  f27;         // +0x27
    FL  f28;         // +0x28  link pointer (player view) / flag word (effect view)
    u8     pad2C[2]; // +0x2C
    u8  f2E;         // +0x2E
    u8  f2F;         // +0x2F
    // +0x30..+0x3B has TWO legitimate views of the SAME twelve bytes, and the ROM uses both:
    //   * these three u16 at 4-byte stride -- what the tile paths read and write;
    //   * three dwords at +0x30/+0x34/+0x38 -- what 0x02074460 copies the block as (Chunk4).
    // Only the first is a member.  The second is reached by cast (e.g. R32(p,0x30)), because
    // adding a member for it would not add a view, it would move every field after it.  This
    // is a MISSING VIEW, not a wrong type; f64 below is the opposite case and wants the member
    // CHANGED.  A union is the right spelling only if a consumer needs both views by name.
    u8     pad30[2]; // +0x30
    u16 f32;         // +0x32  tile x
    u8     pad34[2]; // +0x34
    u16 f36;         // +0x36  tile y
    u8     pad38[2]; // +0x38
    u16 f3A;         // +0x3A  tile z
    u8  f3C;         // +0x3C
    u8  f3D;         // +0x3D
    u8     pad3E[1]; // +0x3E
    u8  f3F;         // +0x3F
    u8  f40;         // +0x40
    u8  f41;         // +0x41  0x80 = busy, else an animation class 0..19
    u8     pad42[5]; // +0x42
    u8  f47;         // +0x47
    s8* spd;          // +0x48  row of a 3-byte speed table
    Rec* mate;        // +0x4C  second actor of a pair
    u16 f50;          // +0x50  gfx page id
    u8     pad52[2]; // +0x52
    Rec* owner;       // +0x54  the record this one was spawned from
    Rec* aux;         // +0x58  the kind-0x53 helper
    u16 f5C;          // +0x5C
    u8  f5E;          // +0x5E  a 2-bit group
    u8     pad5F[1]; // +0x5F
    u8  f60;          // +0x60
    u8  f61;          // +0x61
    u8     pad62[1]; // +0x62
    u8  f63;          // +0x63
    u8* cur64;        // +0x64  cursor into a byte table -- NOT a u16 counter.  Every access in
                      //       0x02074218-0x0207528C is a word ldr/str (0x02074DC4, 0x02074D14,
                      //       0x02074EE0) and it is dereferenced with ldrb, advanced by 2.
                      //       Nothing reads +0x64 as a u16; nothing reads +0x66 at all.
    u8     pad68[2]; // +0x68
    u16 f6A;          // +0x6A  pair counters
    u32 f6C;          // +0x6C  frame counter
    u16 sx;           // +0x70  saved position
    u16 sy;           // +0x72  saved position
    u16 f74;          // +0x74
    u8     pad76[2]; // +0x76
    u8  f78;          // +0x78  saved facing
    u8     pad79[3]; // +0x79
    u32 f7C;          // +0x7C  (u16 cell) / (u8 cell + u8 row) / u32, three views
    u16 f80;          // +0x80
    u8     pad82[14];// +0x82
    Rec* f90;         // +0x90  the record a pair points back at
};

#endif
