// Shared declarations for src/regions/r3_c1.cpp -- band 0x02080000-0x02090000, chunk c1.
//
// Two records dominate this band:
//
//   Ent*  (r1) - a 4-byte-stride palette/attribute entry:  byte, byte, halfword.
//   Rec*  (r0) - the accumulator the entry list is folded into, sparse u32/u8 fields.
//
// Thumb entries above 0x02089xxx are the OAM/sprite cluster and are owned by
// src/regions/regiona19.*; this unit covers the ARM fold helpers and the handful
// of standalone Thumb accessors that no other tsv claims.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Ent;
struct Rec;
struct Sprite;
struct Ctx;
struct Pal;

// 4-byte-stride entry walked by r3c1_f8121c.
struct Ent {
    u8  f0;    // +0x00
    u8  f1;    // +0x01
    u16 f2;    // +0x02
};

// The accumulator record.  Fields are sparse: the unit only ever names the ones
// the ROM touches, the pads exist to pin the offsets.
struct Rec {
    u8  pad00[0x0a];
    u8  f0a;    // +0x0a
    u8  pad0b[0x11];
    u32 f1c;    // +0x1c
    u8  f20;    // +0x20
    u8  pad21[0x32];
    u8  f53;    // +0x53
    Pal* f54;    // +0x54
    u8  pad58[0x1c];
    u8  f74;    // +0x74
};

// Rec::f54 points at one of these: a 4-channel palette block.
struct Pal {
    u8  pad00[0x0b];
    u8  f0b;    // +0x0b
    u8  pad0c[0x31];
    u8  f3d;    // +0x3d
    u8  pad3e[0x03];
    u8  f41;    // +0x41
    u8  pad42[0x03];
    u8  f45;    // +0x45
};

// --- callees in this band (not part of this translation unit) ---------------------------
EXTERN_C_DECL void func_02045f8c(Rec* r, u32 a, u32 b, u32 c);         // 0x02045F8C
#if defined(REGION_USA)
EXTERN_C_DECL s32  func_02085f78(Rec* r, s32 n);                       // 0x02085F78 (USA address of PAL 0x02085F98)
#else
EXTERN_C_DECL s32  func_02085f98(Rec* r, s32 n);                       // 0x02085F98
#endif

// --- callees elsewhere in the ARM9 ----------------------------------------------------
EXTERN_C_DECL void func_0208e3b4(void* p);                              // 0x0208E3B4
EXTERN_C_DECL void func_0209a63c(void);                                 // 0x0209A63C
EXTERN_C_DECL void func_0209df50(void* p);                              // 0x0209DF50
EXTERN_C_DECL void func_0200c574(void* a, void* b, void* c);            // 0x0200C574

// The global-context pointer cell consulted by r3c1_f8da4c.  Declared as an array
// (docs/CODegen.md 13u): the ROM loads the cell address then dereferences it.
EXTERN_C_DECL extern Ctx* r3c1_g_ctxptr[];
