// Shared declarations for the slice-4 entity cluster (ARM9 0x02037cb4-0x0203e950).
//
// The struct is deliberately byte-granular, one named u8 per offset: the block pokes the same
// base pointer at the same offsets with byte, halfword AND word widths in different functions
// (e.g. +0x28 is loaded as a word in one routine while +0x29 is a flag byte in the next), so
// giving the fields natural types inserts padding and shifts every later offset.  Wide
// accesses go through B()/H()/W() at a fixed offset.  See docs/decomp/s4_ent.md.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile u8 vu8;
typedef volatile s16 vs16;
typedef volatile u16 vu16;
typedef volatile s32 vs32;

// All three are VOLATILE-qualified, so every access through them is already pinned against
// mwcc's store scheduling.  The named u8 fields of S4Ent are not: routing a byte store through
// B() rather than `e->fXX` is a real codegen difference, and is what several functions in this
// slice depend on (see docs/decomp/s4_ent.md 3.9).
#define B(e, off) (*(vu8 *) ((u8 *) (e) + (off)))
#define H(e, off) (*(vs16 *) ((u8 *) (e) + (off)))
#define W(e, off) (*(vs32 *) ((u8 *) (e) + (off)))

struct S4Ent {
    u8 f00;         // +0x00
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;         // +0x0b  owner / character id, compared as a byte
    u8 f0c;         // +0x0c  word in some routines
    u8 f0d;
    u8 f0e;
    u8 f0f;
    u8 f10;         // +0x10  word
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;         // +0x14  action / next state (the most written byte in the block)
    u8 f15;         // +0x15
    u8 f16;
    u8 f17;         // +0x17  phase timer, decremented all over the cluster
    u8 f18;         // +0x18  also read as a halfword elsewhere
    u8 f19;
    u8 f1a;         // +0x1a  halfword
    u8 f1b;
    u8 f1c;         // +0x1c  ctrl word: |0x40004000 / &~3
    u8 f1d;
    u8 f1e;
    u8 f1f;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
    u8 f28;         // +0x28  word in some routines
    u8 f29;         // +0x29  flag byte: bit 7 and bit 0 are tested
    u8 f2a;         // +0x2a
    u8 f2b;         // +0x2b
    u8 f2c;         // +0x2c  halfword
    u8 f2d;
    u8 f2e;         // +0x2e
    u8 f2f;
    u8 f30;
    u8 f31;
    u8 f32;         // +0x32  x, read back signed
    u8 f33;
    u8 f34;         // +0x34
    u8 f35;
    u8 f36;         // +0x36  y, read back signed
    u8 f37;
    u8 f38;
    u8 f39;
    u8 f3a;         // +0x3a  halfword store of a byte value (three identical functions)
    u8 f3b;
    u8 f3c;         // +0x3c
    u8 f3d;         // +0x3d
    u8 f3e;         // +0x3e
    u8 f3f;         // +0x3f
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;         // +0x43  the "already handled this frame" guard byte
    u8 f44;
    u8 f45;         // +0x45  parent selector, 0 = no parent
    u8 f46;         // +0x46
    u8 f47;
    u8 f48;         // +0x48  word
    u8 f49;
    u8 f4a;
    u8 f4b;
    u8 f4c;         // +0x4c  word
    u8 f4d;
    u8 f4e;
    u8 f4f;
    u8 f50;         // +0x50  halfword
    u8 f51;
    u8 f52;         // +0x52  index into a word table
    u8 f53;
    u8 f54;         // +0x54  low byte of the S4Ent* parent pointer
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;         // +0x58  word
    u8 f59;
    u8 f5a;
    u8 f5b;
    u8 f5c;         // +0x5c  halfword
    u8 f5d;
    u8 f5e;         // +0x5e
    u8 f5f;
    u8 f60;         // +0x60  word
    u8 f61;
    u8 f62;
    u8 f63;
    u8 f64;         // +0x64  word
    u8 f65;
    u8 f66;
    u8 f67;
    u8 f68;         // +0x68
    u8 f69;         // +0x69
    u8 f6a;         // +0x6a
    u8 f6b;         // +0x6b
    u8 f6c;         // +0x6c  halfword
    u8 f6d;
    u8 f6e;         // +0x6e  halfword
    u8 f6f;
    u8 f70;         // +0x70  word, and the low byte of the 16-bit value 0x3c
    u8 f71;         // +0x71
    u8 f72;         // +0x72
    u8 f73;         // +0x73
    u8 f74;         // +0x74  halfword
    u8 f75;
    u8 f76;         // +0x76  halfword
    u8 f77;
    u8 f78;         // +0x78  halfword
    u8 f79;
    u8 f7a;         // +0x7a  halfword
    u8 f7b;
    u8 f7c;         // +0x7c  halfword / byte
    u8 f7d;         // +0x7d
    u8 f7e;         // +0x7e  halfword
    u8 f7f;
};

#define PARENT(e) ((S4Ent *) W(e, 0x54))

// 0x020cf9b8 - word table indexed by (f71 + 2) in the early functions of the block.
extern u32 g_s4_020cf9b8[];

extern "C" {
// Shared out-of-line helpers; all reached with blx (they are Thumb callees).
void s4_common_2085980(S4Ent* e);   // 0x02085980: reads [r0,#0x28]; callers pass their entity
void s4_common_2084f54();
void s4_common_2089524();
void s4_common_20849f4(S4Ent* e, void* tbl);
void s4_common_20859e0(S4Ent* e, s32 a);   // 0x020859e0: overwrites r2 before use; two arguments
void s4_common_208455c();
void s4_common_2084a7c(void* a);
void s4_common_2084ac8(s32 a);
void s4_common_205031c(S4Ent* e);
}
