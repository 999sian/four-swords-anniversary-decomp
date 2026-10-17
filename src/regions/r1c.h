// Slice r1, unit C: private types + externs for chunk_c.txt (48 functions, 6744 bytes).
//
// Slice-unique record types only.  The shared `R1Obj` in r1.h is not what these functions
// touch: chunk C is the card / heap / event-queue side of the image, so the records here
// are 12-byte pool entries, halfword flag words and vtable blocks rather than the
// word-flagged status block of the seed unit.  Nothing in this file may be moved to r1.h.
//
// Convention: every data global and every callee is named with its 8 hex digits
// (g_02011e18 / F_0200f69c).  tools/pool_check.py resolves that shape straight back to the
// ROM address, so the literal-pool leg of the check needs no --bases table.
#ifndef R1C_H
#define R1C_H

#include "r1.h"

// --- extern callees (address-named; the digits are the ROM address) --------------------
EXTERN_C_DECL s32   F_0200db54(void*, s32);
EXTERN_C_DECL s32   F_0200dedc(void);
EXTERN_C_DECL s32   F_0200f69c(...);
EXTERN_C_DECL s32   F_0200f9fc(...);
EXTERN_C_DECL void  F_020102d4(void*);
EXTERN_C_DECL s32   F_02010adc(...);
EXTERN_C_DECL s32   F_02010ba0(void*);
EXTERN_C_DECL s32   F_02010c84(void*, s32, s32);
EXTERN_C_DECL s32   F_020110cc(void*, void*, s32);
EXTERN_C_DECL s32   F_020119c4(...);
EXTERN_C_DECL s32   F_02011f58(void*, void*, void*, s32);
EXTERN_C_DECL s32   F_02012488(...);
EXTERN_C_DECL s32   F_020124c8(...);
EXTERN_C_DECL s32   F_020126cc(...);
EXTERN_C_DECL s32   F_0201276c(...);
EXTERN_C_DECL s32   F_020132b0(void);
EXTERN_C_DECL void  F_020152c8(void);
EXTERN_C_DECL void  F_0201560c(...);
EXTERN_C_DECL void  F_020156b0(...);
EXTERN_C_DECL void  F_02015758(...);
EXTERN_C_DECL void  F_02015ac8(...);
EXTERN_C_DECL void  F_02015af8(...);
EXTERN_C_DECL void  F_02016de0(...);
EXTERN_C_DECL void  F_02016f48(...);
EXTERN_C_DECL void  F_02016fa8(...);
EXTERN_C_DECL void  F_020175ac(...);
EXTERN_C_DECL void  F_02017650(...);
EXTERN_C_DECL void  F_020179c8(...);
EXTERN_C_DECL void  F_02017e4c(...);
EXTERN_C_DECL void  F_02017f04(...);
EXTERN_C_DECL void  F_0218a5fc(void);
EXTERN_C_DECL void  F_02018c54(...);
EXTERN_C_DECL void  F_02018dec(void);
EXTERN_C_DECL void  F_02018f0c(void);
EXTERN_C_DECL void  F_02019064(...);
EXTERN_C_DECL void* F_02019704(...);
EXTERN_C_DECL void  F_02019718(void*);
EXTERN_C_DECL void  F_02019780(u32);
EXTERN_C_DECL void  F_02019dd4(...);
EXTERN_C_DECL s32   F_02019848(...);
EXTERN_C_DECL s32   F_0201a8b8(s32);
EXTERN_C_DECL s32   F_0201a958(void);
EXTERN_C_DECL s32   F_0201a994(void*);
EXTERN_C_DECL void  F_0201af7c(...);
EXTERN_C_DECL void  F_0201c854(...);
EXTERN_C_DECL void  F_0201cf70(...);
EXTERN_C_DECL s32   F_0201ec48(...);
EXTERN_C_DECL s32   F_0201ecc0(...);
EXTERN_C_DECL s32   F_0201eddc(void);
EXTERN_C_DECL s32   F_0201edec(void);
EXTERN_C_DECL s32   F_0201ee4c(...);
EXTERN_C_DECL s32   F_0201f2e8(void);
EXTERN_C_DECL s32   F_0201f318(void);
EXTERN_C_DECL s32   F_0201f39c(void);
EXTERN_C_DECL s32   F_0201faac(...);
EXTERN_C_DECL void  F_0201849c(...);
EXTERN_C_DECL void  F_021893a0(...);
EXTERN_C_DECL void  F_021893f8(...);
EXTERN_C_DECL s32   F_0218a76c(...);

// --- intra-unit callees (defined below in r1c.cpp) -----------------------------------
EXTERN_C_DECL void* R1c_MemSet(void* dst, s32 c, s32 n);      // 0x02015b94
EXTERN_C_DECL void  R1c_SetPool9(u32 flags);                 // 0x02014858
struct R1cGate;
// 0x0201ca78: callback and completion pointer are the fourth and fifth arguments.
EXTERN_C_DECL s32 R1c_QueueAlloc(const u32* a, s32 n, s32 b, void (*d)(u32, u32*),
                                 u32* e);

// --- record types (unit-private) -----------------------------------------------------
// 12-byte heap-pool entry; the stride in 0x0201b700 is `mov r0,#0xc; mul r2,ip,r0`.
struct R1cPool {
    u32 key;
    u32 next;
    u8  state;
    u8  pad[3];
};

// Two-word record cleared by 0x0201bc28.
struct R1cPair {
    u32 a;
    u32 b;
};

// Halfword flag word at g_02011e18 / g_02016e40+4 / g_021c7ac+0x38 / g_021c7ac+0x3a.
struct R1cHalf {
    u16 h;
};

// 0x02017434 sets a bit in one of two 32-bit words at g_02016460.
extern u32 g_02016460[2];

// 0x0201c7b0 / 0x0201c798: the same halfword pair, one bit-test and one spin.
extern volatile u16 g_0212b8e4[32];

// 0x02012de8: the u16 at g_02011e18 and a 16-bit mask constant at g_02011e1c.
extern u16 g_02011e18;
extern u32 g_02011e1c;

// 0x0201b700: the 8-entry pool table.
extern struct R1cPool g_0212b880[8];

// 0x02017e10: a counter at +4 of the block at g_02016e40.
extern u32 g_02016e40[2];

// 0x02018754: a word table reached at a computed offset (0x2FFFDA0 + 4*n).
extern u32 g_02fffda0[1];

// 0x02017c38 / 0x02017e10 / 0x0201918c: the global list head at g_0211?

// 0x02017970: g_020169c0+0x14 is a state word, g_020169c4 is a second global.
extern u32 g_020169c0[6];
extern void* g_020169c4[1];

// 0x02017c38: the sentinel pointer constant at g_02016cdc and the root block g_02016cd8.
extern void* g_02016cdc;
extern u32 g_02016cd8[0x1c];

// 0x02019974: a function pointer variable.

// 0x0201f9c0: the box whose halfword extents are range-checked before the transfer.
struct R1cBox {
    u32 f00;
    u16 f04;
    u8  pad04[0x10];
    u16 f14;
    u8  pad16[0x1e];
    u16 f34;
    u16 f36;
};

// 0x020118b0: the slot whose +0x34 index is resolved against a table held at +0x08.
struct R1cNode {
    u32 f00;
    u32 f04;
    u32 f08;
};
struct R1cHdr {
    u32 f00[8];
    struct R1cNode* f20;
};
struct R1cSlot {
    u32 f00;
    void* f04;
    void* f08;
    u32 f0c[9];
    u32 f30;
    u32 f34;
    u32 f38;
};

// --- records used by the later functions of this unit ------------------------------------

// 0x0201198c / 0x02012508: header pointer at +0x08, a word at +0x14, and a vtable at
// +0x20 of the header. The +0x24 header field identifies the dispatch data table;
// the result is written at +0x1c of the header.
struct R1cEnt {
    u32 f00;
    void* f04;
    void* f08;
    u32 f0c;
    void* f10;
    u32 f14;
    u8  f18[0x14];
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
};

// 0x0201ca78 / 0x0201cafc: the queue gate.
struct R1cGate {
    u32 f00[12];
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
};

// 0x02012508 compares the header's table identity, not a callee or a pool-slot address.
#if defined(REGION_USA)
extern const u32 g_020c90dc[];
#else
extern const u32 g_020c90fc[];
#endif

// 0x02014858: nine independent one-byte flags.  The addresses are the ROM pool VALUES, not
// the pool slots - tools/pool_check.py caught that the first naming (which used the slot
// addresses 0x020138cc..) resolved to the wrong places, and the run is consecutive except
// for a gap at 0x04000247.
extern u8 g_04000240[1];
extern u8 g_04000241[1];
extern u8 g_04000242[1];
extern u8 g_04000243[1];
extern u8 g_04000244[1];
extern u8 g_04000245[1];
extern u8 g_04000246[1];
extern u8 g_04000248[1];
extern u8 g_04000249[1];

// 0x0201ca78: the queue gate, resolved from the pool word at 0x0201caf8.
extern struct R1cGate g_0212b920;
// 0x0201cafc: callback whose body stores its first argument through the second.
EXTERN_C_DECL void F_0201c848(u32, u32*);

#endif
