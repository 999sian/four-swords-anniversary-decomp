// Slice r1, unit G: private types + externs.
//
// This chunk is the SDK / runtime side of the image almost end to end: string and
// memory primitives, the CP15 cache ops, a couple of switches, and the interrupt
// card/status accessors.  Only the last few touch a status block, so the local
// records below are named R1g* to stay clear of the shared r1.h types.
#ifndef R1G_H
#define R1G_H

#include "r1.h"

typedef unsigned char R1gU8;
typedef unsigned short R1gU16;
typedef unsigned int R1gU32;
typedef signed char R1gS8;
typedef signed short R1gS16;
typedef signed int R1gS32;

// 0x02011d6c: a card record.  +0x0c is a flag word, +0x20/+0x24 are written as a pair.
struct R1gCard {
    u32   f00;
    u32   f04;
    u8    pad08[4];
    R1W   f0c;
    u8    pad10[0x10];
    u32   f20;
    u32   f24;
    u8    pad28[8];
    u32   f30;
    u32   f34;
};

// 0x0201dbbc: ring buffer {u32 len; u8* buf;}
struct R1gRing { R1gU32 len; R1gU8* buf; };

// ---------------------------------------------------------------- external callees
// Arity is whatever the ROM actually sets up before the `bl`.  A varargs no-arg
// form is used wherever the ROM does no `mov r0,#N` - a typed parameter makes mwcc
// materialise the argument and costs 4 bytes on the whole function.
EXTERN_C_DECL s32 R1g_020119c4(R1gCard* self, u32 kind, u32 flag);
EXTERN_C_DECL s32 R1g_02010cc(R1gU32* dst, R1gU8* src, u32 n, u32 m);
EXTERN_C_DECL void R1g_020102d4(R1gU8* p);
EXTERN_C_DECL s32 R1g_0201cc4c(s32 kind, u32 a, u32 b, void* p);
EXTERN_C_DECL s32 R1g_0200fec4(R1gU8* p, R1gU8* q, u32 a);
EXTERN_C_DECL s32 R1g_0201c490(R1Obj* out, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
EXTERN_C_DECL s32 R1g_0201cccc(s32 a, void* tbl, s32* out);
EXTERN_C_DECL void R1g_0201c7c4(void);
EXTERN_C_DECL s32 R1g_020196b4(u32 n);
EXTERN_C_DECL s32 R1g_0201cc94(u32 a, u32 b, R1gU16* out);
EXTERN_C_DECL u32 R1g_02019704(void);
EXTERN_C_DECL void R1g_02019718(u32 h);
EXTERN_C_DECL s32 R1g_02019dd4(void);
EXTERN_C_DECL u32 R1g_02016f48(u32 n);
EXTERN_C_DECL s32 R1g_0201ec48(u32 n, R1Obj* self);
EXTERN_C_DECL s32 R1g_0201ed6c(R1gU8* p, u32 n);
EXTERN_C_DECL s32 R1g_0201eddc(void);
EXTERN_C_DECL s32 R1g_0201ee4c(u32 a, u32 b, u32 c);
EXTERN_C_DECL s32 R1g_0201f39c(void);
EXTERN_C_DECL s32 R1g_02018480(R1Obj* p, u32 n);
EXTERN_C_DECL s32 R1g_0201768c(u32 a);
EXTERN_C_DECL void R1g_020188e0(u32 a, u32 b);
EXTERN_C_DECL s32 R1g_02018840(u32 a);
EXTERN_C_DECL void R1g_020188f4(u32 a, u32 b);
EXTERN_C_DECL s32 R1g_02019848(R1gU8* out);
EXTERN_C_DECL s32 R1g_02018e00(void);
EXTERN_C_DECL s32 R1g_02018e80(void);
EXTERN_C_DECL s32 R1g_02017a5c(u32 v);
EXTERN_C_DECL s32 R1g_020174f4(R1Obj* self);
EXTERN_C_DECL void R1g_02017650(void);
EXTERN_C_DECL s32 R1g_02016f78(void);
EXTERN_C_DECL s32 R1g_02019334(R1Obj* self);
EXTERN_C_DECL s32 R1g_0201c9c(R1Obj* self, R1gU8* s, R1gU16* t, R1gU32* u);
EXTERN_C_DECL s32 R1g_0201b1c(R1Obj* self, R1gU8* s, R1gU32 n, R1gU32* u);
EXTERN_C_DECL s32 R1g_0201560c(R1gU8* d, R1gU8* s, u32 n, u32 f);
EXTERN_C_DECL s32 R1g_02015d0c(R1gU8* d, R1gU8* s, u32 n, R1gU16* o);
EXTERN_C_DECL void R1g_0201712(u32* d, u32* s, u32 n);
EXTERN_C_DECL s32 R1g_0201893c(u32* d, u32* s, u32 n);

// ---------------------------------------------------------------- globals
// Declared as ARRAYS, not pointer variables: `extern u8** g;` compiles to a silent
// extra indirection (R11's lever 1).
extern R1gU32 g_R1gBits[];      // 0x0201a1b8: flat word table, read at +0x388
extern R1gU16 g_R1gTbl_0201cd[];
extern R1gU16 g_R1gTbl_0201e4[];
extern R1gU16 g_R1gTbl_0201c1[];
// 0x02012250: the pool slot holds the small constant 0x102, not an address.
extern s32 g_R1gPickVal;

#endif
