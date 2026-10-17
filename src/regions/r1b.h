// Slice r1, unit B - private types and externs.  Slice-unique names only
// (R1b*), so nothing here collides with r1.h or another unit.
#ifndef R1B_H
#define R1B_H

#include "r1.h"

// ---------------------------------------------------------------- records
// +0x08 is a pointer-to-vtable-pointer table here (0x0201195c loads it, then
// indexes [8] and the result's [8]); +0x2c/+0x30/+0x38 are the words the
// virtual-dispatch thunk touches.
struct R1bObj {
    void* f00;
    void* f04;
    void* f08;
    R1W  f0c;
    void* f10;
    R1W  f14;
    u8   f18[0x14];     // +0x18 .. +0x2b
    u32  f2c;           // +0x2c
    u32  f30;           // +0x30
    u32  f34;           // +0x34
    u32  f38;           // +0x38
    u32  f3c;           // +0x3c
};

// The 0x48-byte scratch record 0x02011ed4 builds on the stack (self at +0x08).
struct R1bCtx48 {
    u32    h00;
    u32    h04;
    R1Obj* self;         // +0x08
    u8     rest[0x3c];
};

// 0x0201f7c8 reads a 3-word tick record through a pointer argument.
struct R1bTicks { u32 a; u32 b; u32 c; };

// REG_IME (0x04000208) and REG_IE (0x04000210) as one record: the ROM reaches
// IE as `[base,#8]` off the SAME register that holds IME.
struct R1bIme { u16 ime; u16 pad0; u32 pad1; u32 ie; };

// 0x02129c7c: the ROM reaches +4 and +8 off two independently loaded bases.
struct R1bSeq { u32 a; u32 b; u32 c; };

// 0x020121d4's second argument, +0x00 .. +0x2c.
struct R1bRec {
    u32 f00; u32 f04; u32 f08; u32 f0c; u32 f10;
    u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24;
    u32 f28; u32 f2c;
};

// 0x02018090's record: +0x10 is an index table, +0x14/+0x18/+0x1c are words.
struct R1bNode {
    u8   pad[0x10];     // the ROM also passes `self+8` to 0x02017a5c
    void* f10;          // +0x10, a u32 table indexed by f18
    R1W  f14;
    u32  f18;
    u32  f1c;
};

// 0x02018e00's saved-context block at 0x02129bf0.
struct R1bCtx {
    u32 a00; u32 a04; u32 a08; u32 a0c; u32 a10;
    u32 a14;            // +0x14, first slot of the 8-word spill block
    u32 b18, b1c, b20, b24, b28, b2c, b30;   // +0x18 .. +0x30
    u32 a34;
    u32 sp;             // +0x38
    u32 lr;             // +0x3c
    u32 a40;
    u32 p44[8];
    u32 a64;
    u32 p68;
    u32 a6c;
};

// ---------------------------------------------------------------- externs
// Calls the ROM makes.  Callee addresses are irrelevant to the diff (cmp.py
// masks branch relocations) but the ARGUMENT SHAPE is not.
EXTERN_C_DECL void  F_0200f618(R1Obj* self);
EXTERN_C_DECL s32   F_0200f69c(R1Obj* self, u32 a, u32 b, u32 c);
EXTERN_C_DECL u32   F_02017a5c(u8* p);
EXTERN_C_DECL s32   F_02019c4(u8* p, u32 n, u32 m);
EXTERN_C_DECL s32   F_020102d4(u8* p);
EXTERN_C_DECL s32   F_020124c8(R1Obj* self, u32* out);
EXTERN_C_DECL s32   F_02012488(R1Obj* self, u32* out);
EXTERN_C_DECL u32   F_02015b94(u8* p, u32 off, u32 n, u32 extra);
EXTERN_C_DECL void  F_02015ae4(u8* p, u8* q, u32 n);
EXTERN_C_DECL void  F_02015af8(u8* p, u8* q, u32 n);
EXTERN_C_DECL s32   F_020110cc(u8* a, u8* b, u32 n, u8* c);
EXTERN_C_DECL s32   F_02012788(void* p, u8* q);
EXTERN_C_DECL s32   F_02010208(u8* s, u32 n);
EXTERN_C_DECL void  F_02014858(u32 v);
EXTERN_C_DECL s32   F_020199bc(u16 v, u16 a);
EXTERN_C_DECL s32   F_02019980(u32 m);
EXTERN_C_DECL void  F_02017464(void);
EXTERN_C_DECL u32   F_020175ac(void* p);
EXTERN_C_DECL void  F_02017e4c(void* p);
EXTERN_C_DECL void  F_02017e44(void* p, u32 a);
EXTERN_C_DECL u32   F_02018754(u32 a, u32 b, u32 c);
EXTERN_C_DECL u32   F_02018740(u32 a, u32 b, u32 c);
EXTERN_C_DECL void  F_02017aac(void* p);
EXTERN_C_DECL void  F_020188f4(void* p, u32 n);
EXTERN_C_DECL void* F_02018990(u32 n);
EXTERN_C_DECL u32   F_02018974(u32 a, u32 b);
EXTERN_C_DECL s32   F_0201aff8(u8* a, u32 b);
EXTERN_C_DECL void  F_0201b00c(u8* a);
EXTERN_C_DECL void  F_0201b5ec(void);
EXTERN_C_DECL void  F_0201b98c(void);
EXTERN_C_DECL void* F_0201b1f0(u32 n);
EXTERN_C_DECL void  F_0201b278(void* p);
EXTERN_C_DECL void  F_0201b2b0(u32 n);
extern u32 g_020f24c0;
EXTERN_C_DECL void  F_0201ca78(u8* a, u32 n, u32 b, u32 c);
EXTERN_C_DECL void  F_0201db90(void* p, s32 c);
EXTERN_C_DECL void  F_0201dbbc(void* p, s32 c, s32 n);
EXTERN_C_DECL void  F_0201dc10(void* p, void* s, s32 n);
EXTERN_C_DECL void  F_0201a354(void);
EXTERN_C_DECL s32   F_0201a430(void* p);
EXTERN_C_DECL u32   F_0200d948(u32 a, u32 b);
EXTERN_C_DECL u32   F_0200d900(u32 a, u32 b);
// 0x02013430 takes NO argument: the ROM calls it with r0-r2 still holding the
// caller's own incoming arguments, so a typed signature costs a register setup.
EXTERN_C_DECL u32   F_02013430(void);
EXTERN_C_DECL void  F_0201560c(u32 a, u8* p, u8* q, u32 m, u32 f);
EXTERN_C_DECL void  F_02015758(u32 a, u8* p, u8* q, u32 f, u32 g, u32 h);
EXTERN_C_DECL void  F_021893a0(u32 a, u8* p, u8* q, u32 m);
EXTERN_C_DECL void  F_021893f8(u32 a, u8* p, u8* q, u32 f, u32 g);
EXTERN_C_DECL s32   F_02010208(u8* s, u32 n);
EXTERN_C_DECL s32   F_0201d908(s8* a, s8* b);
EXTERN_C_DECL s32   F_020110cc(u8* a, u8* b, u32 n, u8* c);
EXTERN_C_DECL s32   F_02012788(void* p, u8* q);
EXTERN_C_DECL void  F_02015d0c(u8* p, u8* q, u32 n);
EXTERN_C_DECL void  F_02015af8(u8* p, u8* q, u32 n);
EXTERN_C_DECL u32   F_020119c4(u8* p, u32 a, u32 b);
EXTERN_C_DECL void  F_0201980(void);
EXTERN_C_DECL void  F_0209718(void* p);
EXTERN_C_DECL void  F_0201ff20(u32 a, u32 b, u32 c, u32 d);
EXTERN_C_DECL void  F_0201b5ec(void);
EXTERN_C_DECL void  F_0201b98c(void);
EXTERN_C_DECL void* F_0201b1f0(u32 n);
EXTERN_C_DECL void  F_0201b278(void* p);
EXTERN_C_DECL void  F_0201b2b0(u32 n);
EXTERN_C_DECL void* F_02018990(u32 n);
EXTERN_C_DECL u32   F_02018974(u32 a, u32 b);
EXTERN_C_DECL void  F_0201b00c(u8* a);
EXTERN_C_DECL s8*   R1b_StrDiff(s8* a, s8* b);
EXTERN_C_DECL void  F_0200f802(void* p, u32 a, u32 b, u32 c);
EXTERN_C_DECL void  F_020af7c(u32 kind, u8* a, u8* b, u8* c, u32 d);
EXTERN_C_DECL void* F_0218a5d4(void);
EXTERN_C_DECL void* F_020a3938(u32 a);

// ---------------------------------------------------------------- globals
// Names end in the 8 hex digits of the address, which is the form
// tools/pool_check.py's resolver recognises without a namemap entry.
extern u16 g_02129826;
extern u16 g_02129864;
extern u8  g_02129b9c[];
extern u8  g_02129bf0[];
extern u8  g_02129c7c[];
extern u8  g_02129c94[];
extern u8  g_02129c98[];
extern u8  g_02129cac[];
extern u8  g_02129cb8[];
extern u8  g_02129cd0[];
extern u8  g_02129d54[];
extern u8  g_02129dac[];
extern u8  g_02129e00[];
extern u8  g_0212a080[];
extern u8  g_0212b080[];
extern u8  g_0212b868[];
extern u8  g_0212b8e0[];
extern u8  g_02fe0000[];
extern u8  g_02ffe010[];
extern u8  g_02fffc00[];
extern u8  g_04000004;
extern u8  g_04000184;
extern u8  g_04000208;
extern u8  g_04000248;
extern u8  g_04000249;
extern u8  g_04000204;
extern u32  g_02fffdc4[];
extern u8  g_02121280[];
extern u8  g_021212a0[];
extern u8  g_02129c9c[];
extern u8  g_02129e00[];
extern u8  g_020dfb50[];
extern s32 g_020dfb80;

// A pool constant that is not an address (0x02010a24, 0x0201e494, 0x0201cc90).
extern const u32 g_4ec4ec4f;
extern const u32 g_cccccccd;
extern const u32 g_01010000;

#endif // R1B_H

// ---------------------------------------------------------------- layout probes
// ATTEMPTED AND REMOVED.  The brief asks for a two-sided offsetof probe on any
