// regiona25c.h -- copy-and-widen of the shared regiona25.h for Slice09 group C
// (0x02060404-0x02060dbc).  regiona25.h is READ-ONLY for this group; the deltas are:
//
//   Actor   +0x3a read as s16 here (regiona25.h has it as the u16 half of +0x38)
//   Actor   +0x45 u8 "ready" flag, also written through the sibling Actor* at +0x58
//   Actor   +0x64/+0x66/+0x68/+0x6a s16 step vector, +0x6c u16 move code
//   Cam     +0x00 holds the Actor* the land/crash sequence parks on
//   Layout  the 0x94-stride record at 0x0212ceb0 (the shared Party layout is wider
//           than this cluster reads; only the fields below are touched here).  The
//           four sub-object pointers Scene_SetPartyBoxes writes are the SAME +0x28
//           field of four consecutive records, which is why the stride must be 0x94.
//   Slot    the per-player sub-object the Layout's +0x28 pointer refers to
//
// dsd names no symbol at 0x0212c7c8 (Ctx), 0x0212c648 (Cam) or 0x02134954 (the per-slot
// mask), so the C bodies spell them as raw addresses and the transcriptions as
// `ldr rX, =0x...`.  Every callee and table is declared in regiona25c.cpp under its exact
// dsd symbol name, which is what makes the source swap link.
#pragma once

typedef signed char   s8;
typedef unsigned char u8;
typedef short         s16;
typedef unsigned short u16;
typedef int           s32;
typedef unsigned int  u32;

// NOTE for whoever consolidates headers: this file re-declares `Ctx`, `Cam` and
// `Actor`, all of which regiona25.h also declares.  The two are NOT mutually
// includable -- a TU that pulls in both gets a redefinition error.  That is fine
// today because only regiona25c.cpp includes this, and it is the same hazard
// Slice05 hit with `link` in a shared header: a name that compiles in one
// consuming TU can fail in another.
struct Actor;

// 0x0212c7c8.  Only +0x00 (live-player count) is read by this group.
struct Ctx {
    u8 live;                // +0x00
};

// 0x0212c648.  +0x00 is the Actor* parked by Actor_LandShatter; +0x18/+0x1a are the
// camera origin the tile index is measured against.
struct Cam {
    Actor* camActor;        // +0x00
    u8     pad04[20];
    u16    ox;              // +0x18
    u16    oy;              // +0x1a
};

// The per-player sub-object.  The land sequence writes +0x10/+0x2a/+0x2b, the
// player-count table writes +0x30/+0x34/+0x38/+0x2a.
struct Slot {
    u8   pad00[16];
    u32  f10;               // +0x10
    u8   pad14[22];
    u8   f2a;               // +0x2a
    u8   f2b;               // +0x2b
    u8   pad2c[4];
    u32  f30;               // +0x30
    u32  f34;               // +0x34
    u32  f38;               // +0x38
};

// 0x0212ceb0, stride 0x94.
struct Layout {
    u8    pad00[2];
    u8    team;             // +0x02
    u8    pad03[5];
    u16   kind;             // +0x08
    u8    pad0a[2];
    u8    f0c;              // +0x0c
    u8    pad0d[27];
    Slot* sub0;             // +0x28
    u8    pad2c[12];
    u8    f38;              // +0x38
    u8    pad39[88];        // sizeof == 0x94
};

struct Actor {
    u8   pad00[8];
    u8   a08;               // +0x08
    u8   a09;               // +0x09
    u8   a0a;               // +0x0a
    u8   a0b;               // +0x0b
    u32  anim;              // +0x0c
    u8   pad10[2];
    u8   a12;               // +0x12
    u8   pad13[1];
    u8   state;             // +0x14
    u8   a15;               // +0x15
    u8   a16;               // +0x16
    u8   timer;             // +0x17
    u8   a18;               // +0x18
    u8   pad19[2];
    u8   a1b;               // +0x1b
    u32  flags;             // +0x1c
    u8   pad20[1];
    u8   a21;               // +0x21
    u8   a22;               // +0x22
    u8   f23;               // +0x23
    s16  a24;               // +0x24
    u16  a26;               // +0x26
    u8   w28;               // +0x28
    u8   f29;               // +0x29
    u8   f2a;               // +0x2a
    u8   f2b;               // +0x2b
    u16  touched;           // +0x2c
    u8   a2e;               // +0x2e
    u8   pad2f[3];
    s16  x;                 // +0x32
    s16  x34;               // +0x34
    s16  y;                 // +0x36
    union {                 // +0x38: the 8.8 vertical word, and its signed high half
        u32 w;              //       read as a whole by the gravity add
        struct { u8 lo[2]; s16 hi; } s;   // ... at +0x3a by the speed test
    } v38;
    u8   a3c;               // +0x3c
    u8   pad3d[8];
    u8   a45;               // +0x45  "ready" flag, also written through a sibling
    u8   pad46[2];
    u32  anim3;             // +0x48
    u32  a4c;               // +0x4c
    u16  id;                // +0x50
    u8   slot;              // +0x52
    u8   pad53[1];
    Actor* f54;             // +0x54  owner
    Actor* f58;             // +0x58  attached sibling actor
    u16  f5c;               // +0x5c
    u8   f5e;               // +0x5e
    u8   pad5f[1];
    u32  mask;              // +0x60
    s16  w64;               // +0x64
    s16  w66;               // +0x66
    s16  w68;               // +0x68
    s16  w6a;               // +0x6a
    u16  w6c;               // +0x6c  move code (0x159 / 0x110 / 0x111)
    u8   w6e;               // +0x6e
    u8   pad6f[1];
    u16  w70;               // +0x70
    u16  w72;               // +0x72
    u8   a74;               // +0x74
    u8   a75;               // +0x75
    u16  f76;               // +0x76
    u8   w78;               // +0x78
    u8   pad79[1];
    u16  a7a;               // +0x7a
    u16  w7c;               // +0x7c  sound / effect id
    s16  a7e;               // +0x7e
    u8   a7f;               // +0x7f
    u8   pad80[128];
};

// --- layout probes ------------------------------------------------------------
// The emitted displacement immediates are the only thing that catches a wrong
// offset: a struct can have the right sizeof and the wrong fields (regiona25.h's
// `u16 w3a` after `u32 w38` lands at +0x3c, not +0x3a), and nothing else complains.
//
// Every expected value below is read off the ROM's own displacement immediates, not
// off this header -- a probe whose expectation comes from the struct it probes just
// reads the header back to itself.
//
// The failure has to be a NEGATIVE ARRAY BOUND.  `typedef char c[n + 1]` is inert:
// the bound is always positive, so a wrong offset compiles silently.  The
// `1 / (...) == n` form inside an `enum` is inert too, because mwcc folds the
// division away instead of evaluating it (measured both ways on dsi/1.2p1 by
// Slice05.B2; A25GroupG and Slice02.A26BandE independently).  Only the ternary bound
// below actually breaks the build.  Negative control run: one expected value
// deliberately corrupted to 0x99 and the compile failed as required.
#define A25C_OFF(T, f, n) \
    typedef char a25c_off_##T##_##f[(OFF(T, f) == (n)) ? 1 : -1]
#define OFF(T, f) ((int)(long)&((T*)0)->f)
A25C_OFF(Actor, v38, 0x38);
A25C_OFF(Actor, a45, 0x45);
A25C_OFF(Actor, f58, 0x58);
A25C_OFF(Actor, f5e, 0x5e);
A25C_OFF(Actor, mask, 0x60);
A25C_OFF(Actor, w64, 0x64);
A25C_OFF(Actor, w6c, 0x6c);
A25C_OFF(Actor, w7c, 0x7c);
A25C_OFF(Layout, sub0, 0x28);
A25C_OFF(Layout, f38, 0x38);
A25C_OFF(Slot, f10, 0x10);
A25C_OFF(Slot, f2a, 0x2a);
A25C_OFF(Slot, f30, 0x30);
A25C_OFF(Cam, ox, 0x18);
A25C_OFF(Cam, oy, 0x1a);
// +0x38 read as a whole and +0x3a read signed are the two halves of one word, so the
// high half cannot be reached as a struct member -- it is the one offset here that
// only the ROM can state.
typedef char a25c_off_v38hi[(OFF(Actor, v38.s.hi) == 0x3a) ? 1 : -1];
// Scene_SetPartyBoxes indexes En_table[0..3] by this type, so the STRIDE is load-bearing
// independently of the fields above.
typedef char a25c_size_Layout[(int)sizeof(Layout) == 0x94 ? 1 : -1];
#undef A25C_OFF
#undef OFF
