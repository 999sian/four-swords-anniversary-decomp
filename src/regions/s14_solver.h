// Shared declarations for the Four Swords "solver" records, cluster 0x02099fd8..0x0209a2e0.
//
// The owning object is a 0xC10-byte struct: four u8 control bytes, an array of
// 24-byte records at +0x04, and three s32 accumulators at +0xC04/+0xC08/+0xC0C.
// Every access is the *stride* 24 from a base that is either `self` or `self+4`;
// the game mixes the two freely, which is why RecV/RecW exist next to SolverRec.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// The 12-byte point handed to func_02012bc0; the third word is always stored as 0.
struct Pt {
    s32 x;
    s32 y;
    s32 z;
};

// A two-s16 point.  Functions returning one store the halves and reload the word.
struct Vec2 {
    s16 x;
    s16 y;
};

// The 24-byte record, addressed as self + 4 + 24*i.  Written by Rec_Set, zeroed by
// func_02099fb8, compared field-wise by Rec_Same.
struct SolverRec {
    u16 f00;      // +0x00
    u16 f02;      // +0x02
    u32 f04;      // +0x04  first endpoint
    u32 f08;      // +0x08  second endpoint
    u32 f0c;      // +0x0C
    u32 f10;      // +0x10
    u32 f14;      // +0x14
};

// The same storage addressed as self + 24*i: the mla that computes the address
// drops the +4, so every field is four bytes below where SolverRec puts it.
struct RecV {             // sizeof 0x1C, always indexed with a hand-written stride
    u8  pad0[8];
    s32 x;                // +0x08
    s32 y;                // +0x0C
    u8  pad1[4];          // +0x10
    s32 ax;               // +0x14
    s32 ay;               // +0x18
};

// The same storage again, this time with s16 coordinates at +0x0A / +0x0E.
struct RecW {             // sizeof 0x1C
    u8  pad0[0x0A];
    s16 x;                // +0x0A
    s16 pad1;             // +0x0C
    s16 y;                // +0x0E
    u8  pad2[4];          // +0x10
    s32 ax;               // +0x14
    s32 ay;               // +0x18
};

struct Solver {
    u8   f00;             // +0x00
    u8   f01;             // +0x01
    u8   f02;             // +0x02
    u8   f03;             // +0x03
    SolverRec  recs[128];       // +0x04 .. +0xC04
    s32  f04;             // +0xC04
    s32  f08;             // +0xC08
    s32  f0c;             // +0xC0C
};

// ---- helpers outside this translation unit -----------------------------------------------
extern "C" s32  func_02012bc0(Pt* a, Pt* b);         // 0x02012BC0  squared distance
extern "C" void func_02099fb8(SolverRec* p);              // 0x02099FB8  record clear
extern "C" void func_02099fa4(SolverRec* p);              // 0x02099FA4  clear + tail call
extern "C" void func_0209a060(Solver* s);           // 0x0209A060  control-block clear

// ---- this translation unit ----------------------------------------------------------------
void Rec_Set(SolverRec* p, const u32* a, const u32* b, s32 v, s32 w, s32 x, s32 y);
s32   Rec_Same(SolverRec* p, u32* a, u32* b);
Solver* Solver_ClearAll(Solver* s);
Vec2  Solver_Query0(Solver* s);
Vec2  Solver_Query1(Solver* s);
Vec2  Solver_Query3(Solver* s);
Vec2  Solver_Dist(Solver* s, s32 i);
void  Solver_Walk(Solver* s, s32 limit);
void  Solver_Adj(Solver* s);
s32   Solver_Step(Solver* s, u32* a, u32* b, u32 c, s32 d, s32 e, s16 f, s16 g);
s32   Solver_Step1(Solver* s, void* p, void* b, s32 pad, s16 w2, s16 w3, s16 w4);
