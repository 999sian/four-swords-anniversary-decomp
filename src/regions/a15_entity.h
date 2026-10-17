// Shared layout for the entity/behaviour cluster 0x02069740..0x0206BA64.
//
// One 0x94-byte object ("Ent") is driven by a state byte at +0x14 through a table of
// per-state handlers.  Almost every function in the block is a state handler whose first act
// is to advance that state and rewrite a packed 32-bit control word at +0x1C.
//
// The control word is a bitfield container; the field boundaries below are read straight out of
// the read-modify-write masks the ROM emits (bic/orr pairs):
//
//   [1:0]   2 bits   f0     palette / mode select   (0..3)
//   [3:2]   2 bits   -
//   [5:4]   2 bits   f1     (0..3)
//   [7:6]   2 bits   f2     (0..3)
//   [15:14] 2 bits   f3     (0..3)
//   [19:16] 4 bits   f4     (0..15)
//   [31:30] 2 bits   f5     (0..3)
//
// Only the fields the code actually touches are named.
#pragma once


#ifdef __cplusplus
#define EXTERN_C_DECL extern "C"
#else
#define EXTERN_C_DECL extern
#endif
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct EntFlags {
    u32 f0 : 2;
    u32    : 2;
    u32 f1 : 2;
    u32 f2 : 2;
    u32    : 2;
    u32 f3b : 2;
    u32    : 2;
    u32 f3 : 2;
    u32 f4 : 4;
    u32    : 10;
    u32 f5 : 2;
};

union EntAny { u8 b; s16 h; u16 hu; s32 w; u32 u; void* p; };

// +0x68 is a 4-byte slot that some states fill as one s32 and others as a pair of s16.
union EntXy { struct { s16 a; s16 b; } s; struct { u16 a; u16 b; } u; s32 w; };
// +0x38 likewise: one s32 accumulator, but +0x3A is addressed as its own s16.
union Ent38 { struct { s16 lo; s16 hi; } h; s32 w; };
// +0x78 is a u16 in the class-B states and a u8 in the class-C ones.
union EntU8U16 { u8 b; u16 h; };

struct Ent {
    u8   f00, f01, f02, f03, f04, f05, f06, f07, f08, f09;
    u8   f0A;        // kind: 0..3, selects which behaviour table applies
    u8   f0B;        // variant / sub-index into the per-kind tables
    u32  f0C;
    u32  f10;
    u8   f14;        // state
    u8   f15, f16;
    u8   f17;        // countdown
    u8   f18;
    u8   f19;
    u8   f1A;
    u8   f1B;
    EntFlags f1C;    // packed control word
    u8   f20;
    u8   f21;
    u8   f22, f23;
    u8   f24;
    u8   f25, f26, f27;
    u8   f28;
    u8   f29;
    u8   f2A;
    u8   f2B;
    u8   f2C, f2D;
    u8   f2E;
    u8   f2F, f30, f31;
    s16  f32;        // x
    u8   f34, f35;   // untouched in this block
    s16  f36;        // y
    Ent38 f38;       // .w = the 32-bit accumulator, .h.hi = the s16 at +0x3A
    u8   f3C;
    u8   f3D;
    u8   f3E;
    u8   f3F;
    u8   f40;
    u8   f41;
    u8   f42, f43, f44, f45;
    u8   f46;
    u8   f47;
    void* f48;
    void* f4C;
    u16  f50;
    u8   f52;
    u8   f53;
    void* f54;
    void* f58;
    s16  f5C;
    u8   f5E;
    u8   f5F;
    EntAny f60;
    s32  f64;
    EntXy f68;   // .s.a = +0x68, .s.b = +0x6A, .w = the pair as one s32
    EntAny f6C;
    // KNOWN-SUSPECT TYPE: the ROM reaches +0x70 with a word `ldr` in this block, never a
    // byte or halfword load, so f70 is probably the low half of a word slot and is
    // declared too narrow.  Nothing in a15_entity.cpp, w7_a15_entity_x.cpp or a15b_page.cpp
    // touches it, so it cannot affect any byte those files emit -- it is inherited risk for the next
    // consumer.  Left as u8 deliberately: the OFFSET guard proves where it is, nothing
    // proves what it is, and guessing a type is how a wrong load width gets shipped.
    u8   f70, f71, f72, f73, f74, f75, f76, f77;
    EntU8U16 f78;
    u8   f7A;
    u8   f7B;
    u16  f7C;
    u16  f7E;
};

// --- layout guard ---------------------------------------------------------------------------
// Recovered by measuring the displacement immediates the compiler emits, so nothing in the
// source would otherwise stop a later edit moving a field.  The array form is the only one with
// controls on both sides on this compiler: an `enum { chk = 1/(OFF(f)==n); }` is inert (the
// initialiser is not constant-evaluated for diagnostics) and silently compiles for a wrong
// offset.  A wrong bound here is `illegal constant expression`, in either direction.
// Control-verified: with one assertion deliberately set to 0x99 the file fails to compile; with
// all 49 as below it compiles clean.
#define ENT_OFF(f) ((int)(long)&((Ent *)0)->f)
#define ENT_ASSERT_OFF(f, off) typedef char ent_off_##f[(ENT_OFF(f) == (off)) ? 1 : -1]

ENT_ASSERT_OFF(f0A, 0x0a);
ENT_ASSERT_OFF(f0B, 0x0b);
ENT_ASSERT_OFF(f0C, 0x0c);
ENT_ASSERT_OFF(f10, 0x10);
ENT_ASSERT_OFF(f14, 0x14);
ENT_ASSERT_OFF(f17, 0x17);
ENT_ASSERT_OFF(f18, 0x18);
ENT_ASSERT_OFF(f1A, 0x1a);
ENT_ASSERT_OFF(f1B, 0x1b);
ENT_ASSERT_OFF(f1C, 0x1c);
ENT_ASSERT_OFF(f20, 0x20);
ENT_ASSERT_OFF(f21, 0x21);
ENT_ASSERT_OFF(f24, 0x24);
ENT_ASSERT_OFF(f28, 0x28);
ENT_ASSERT_OFF(f29, 0x29);
ENT_ASSERT_OFF(f2B, 0x2b);
ENT_ASSERT_OFF(f2E, 0x2e);
ENT_ASSERT_OFF(f32, 0x32);
ENT_ASSERT_OFF(f34, 0x34);
ENT_ASSERT_OFF(f36, 0x36);
ENT_ASSERT_OFF(f38, 0x38);
ENT_ASSERT_OFF(f3C, 0x3c);
ENT_ASSERT_OFF(f3D, 0x3d);
ENT_ASSERT_OFF(f3E, 0x3e);
ENT_ASSERT_OFF(f3F, 0x3f);
ENT_ASSERT_OFF(f40, 0x40);
ENT_ASSERT_OFF(f41, 0x41);
ENT_ASSERT_OFF(f46, 0x46);
ENT_ASSERT_OFF(f47, 0x47);
ENT_ASSERT_OFF(f48, 0x48);
ENT_ASSERT_OFF(f4C, 0x4c);
ENT_ASSERT_OFF(f50, 0x50);
ENT_ASSERT_OFF(f52, 0x52);
ENT_ASSERT_OFF(f54, 0x54);
ENT_ASSERT_OFF(f58, 0x58);
ENT_ASSERT_OFF(f5C, 0x5c);
ENT_ASSERT_OFF(f5E, 0x5e);
ENT_ASSERT_OFF(f60, 0x60);
ENT_ASSERT_OFF(f64, 0x64);
ENT_ASSERT_OFF(f6C, 0x6c);
ENT_ASSERT_OFF(f78, 0x78);
ENT_ASSERT_OFF(f7A, 0x7a);
ENT_ASSERT_OFF(f7B, 0x7b);
ENT_ASSERT_OFF(f7C, 0x7c);
ENT_ASSERT_OFF(f7E, 0x7e);
typedef char ent_off_sizeof[(sizeof(Ent) == 0x80) ? 1 : -1];
// +0x3a and +0x6a are the halves of the 4-byte slots at +0x38 and +0x68, so they cannot be
// named through Ent's member list; assert them by hand.
typedef char ent_off_f3A[(ENT_OFF(f38.h.hi) == 0x3a) ? 1 : -1];
typedef char ent_off_f68b[(ENT_OFF(f68.s.b) == 0x6a) ? 1 : -1];
typedef char ent_off_f68a[(ENT_OFF(f68.s.a) == 0x68) ? 1 : -1];
