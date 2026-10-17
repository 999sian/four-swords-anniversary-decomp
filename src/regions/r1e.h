// Slice r1, unit E - private types and externs.  Includes the shared r1.h.
#ifndef R1E_H
#define R1E_H

#include "r1.h"

typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int size_t;

// CP15 accesses.  Macros, not functions: mwccarm's inline assembler has no register
// constraints, so the operand must be a named C variable and the block must be emitted
// in place (same reasoning as crt0.c).
#define E_MRC_c1c0_0(v) __asm { mrc p15, 0, v, c1, c0, 0 }
#define E_MCR_c1c0_0(v) __asm { mcr p15, 0, v, c1, c0, 0 }
#define E_MRC_c6c1_0(v) __asm { mrc p15, 0, v, c6, c1, 0 }
#define E_MCR_c6c1_0(v) __asm { mcr p15, 0, v, c6, c1, 0 }
#define E_MCR_c7c10_4(v) __asm { mcr p15, 0, v, c7, c10, 4 }
#define E_MCR_c7c14_1(v) __asm { mcr p15, 0, v, c7, c14, 1 }

// clz: no intrinsic in dsi/1.2p1, but inline asm assembles to the real ARMv5T form.
static inline u32 e_clz(u32 v) {
    u32 r;
    __asm { clz r, v }
    return r;
}

// ------------------------------------------------------------------ records

// 0x0201747c / 0x02017528 / 0x0201b278 walk linked structures.  A node carries its two
// neighbours at +0x7c and +0x80; 0x0201b278's queue uses +0x08 head / +0x0c tail and a
// plain link word at +0x00.
struct R1eNode {
    u32 f00;
    u8  pad04[0x6c];
    u32 key;       // +0x70
    u32 pad74;
    R1eNode* prv;  // +0x7c
    R1eNode* nxt;  // +0x80
};

// The queue global at 0x02129dac: +0x08 head, +0x0c tail.
struct R1eQueue {
    u32 f00;
    u32 f04;
    void* head;    // +0x08
    void* tail;    // +0x0c
};

// The 0x040002b0 hardware block.  +0x00 is the u16 status the ROM spins on, +0x08 and
// +0x0c are the low and high halves of a 64-bit accumulator.  It is 16 bytes, not 12:
// a short struct makes mwcc re-load the base for the second store.
struct R1eBank {
    volatile u16 status;  // +0x00
    u8        pad02[6];
    volatile u32 lo;      // +0x08
    volatile u32 hi;      // +0x0c
};

// 0x02018f0c reads a 64-bit descriptor out of this block.
struct R1eDesc {
    u16 f00;
    u8  pad02[6];
    u32 f08;
    u32 f0c;
};

// 0x02019064's scheduler node.  +0x0c/+0x10 are the running counters, +0x14..+0x20
// the free-list links and a stride pair.
struct R1eTask {
    u32 f00;
    u8  pad04[8];
    u32 f0c;
    u32 f10;
    void* prv;     // +0x14
    void* nxt;     // +0x18
    u32 f1c;
    u32 f20;
};

// 0x0201747c / 0x02017528 walk a keyed doubly-linked list.  The head record's +0x00
// is the scan cursor and +0x04 the insertion point; nodes compare on a u32 at +0x70
// and thread two neighbours at +0x7c and +0x80.
// 0x02017080's two-wire line.
struct R1eLine {
    u8 b00;
    u8 b01;
    u8 b02;
    u8 b03;
};

struct R1eList {
    R1eNode* cur;    // +0x00  the scan cursor
    R1eNode* ins;    // +0x04  the insertion point
    u8  pad08[0x78];
};

// 0x0201c490's blit descriptor.
struct R1eBlit {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u32 x0;   // +0x08
    u32 x1;   // +0x0c
    u32 y0;   // +0x10
    u32 y1;   // +0x14
};

// 0x02019a7c's free-list head: a 32-bit class mask at +0x00 and the 9 u16 block
// heads in the record that follows.
struct R1eAlloc {
    u32 f00;
};

// 0x0201c1e8's rectangle source: four s16 coordinates.
struct R1eRect {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
};

// 0x0201c1e8's latched display record.
struct R1eLatch {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s16 f30;
    s16 f32;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3a;
    s16 f3c;
    u16 h34;
    u16 pad36;
};

// 0x0201cccc / 0x0201c1e8 share this 16-byte hardware block shape.
struct R1eFb {
    u16 h00;
    u8  pad02[14];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
};

// 0x0201853c's panel-defaults record.
struct R1ePanel {
    u32 f00;        // "already done" flag
    u16 h00;
    u8  b02;
    u8  b03;
    u8  b04;
    u8  b05;
    u16 h06;
    u32 f08;
};

// 0x02017248's 16-bit generation record.
struct R1eGen {
    u32 f00;
    u16 gen;      // +0x04
};

// 0x02011534's transfer descriptor; only the fields the ROM reads are named.
struct R1eXfer {
    u32 f00;
    void* f04;
    u32 f08;
    union { u32 w; u16 h; } f0c;
    void* f10;
    u32 f14;
    union { u32 w; u16 h; } f18;
    u32 f1c;
    u32 f20;
    union { u32 w; u16 h; } f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    union { u32 w; u16 h; } f38;
    union { u32 w; u16 h; } f3a;
};

// ------------------------------------------------------------------ externs

EXTERN_C_DECL u32 L_0200f69c(void* self, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
EXTERN_C_DECL s32 L_0200f9fc(u32 a, void* b, void* c);
EXTERN_C_DECL void L_0200f3e8(R1Obj* self, s32 a);
EXTERN_C_DECL u32 L_02012508(void);
EXTERN_C_DECL void L_020102d4(void* self);
EXTERN_C_DECL void L_020112c(void* p, u32 n);
EXTERN_C_DECL s32 L_02019c4(void* p, u32 a, u32 b);
EXTERN_C_DECL void L_0201150c(void);
EXTERN_C_DECL u32 L_0201ed6c(void* p, u32 n);
EXTERN_C_DECL u32 L_0201f50c(void);
EXTERN_C_DECL u32 L_0201f49c(void);
EXTERN_C_DECL u32 L_020184b8_thumb(u32 a);
EXTERN_C_DECL void L_0201893a0(void* d, const void* s, u32 mode, u32 n);
EXTERN_C_DECL u32 L_02013144(void);
EXTERN_C_DECL void L_020156b0(void* d, const void* s, u32 n, u32 f);
EXTERN_C_DECL void L_020159cc(void* d, u32 n, u32 m);
EXTERN_C_DECL void L_0201ff8020(void* d, const void* s, u32 n, u32 mode, u32 tag);
EXTERN_C_DECL void L_0201a064(void);
EXTERN_C_DECL void L_020185e8(void);
EXTERN_C_DECL void L_02017160(void);
EXTERN_C_DECL void L_02018704(void);
EXTERN_C_DECL void L_02016dc8(void);
EXTERN_C_DECL void L_02016fd4(void);
EXTERN_C_DECL void L_02018d18(void);
EXTERN_C_DECL void L_020166c8(void);
EXTERN_C_DECL void L_020192f4(void);
EXTERN_C_DECL void L_02017714(void);
EXTERN_C_DECL u32 L_02019704(void);
EXTERN_C_DECL void L_02019718(u32 lock);
EXTERN_C_DECL u32 L_02019730(void);       // OS_DisableInterrupts_IrqAndFiq
EXTERN_C_DECL u32 L_02019744(u32 lock);   // OS_RestoreInterrupts_IrqAndFiq
EXTERN_C_DECL void L_02017aac(void* p);
EXTERN_C_DECL void L_020197f4(void);
EXTERN_C_DECL s32 L_0201849c(void* p, u32 n);
EXTERN_C_DECL void L_0201b00c(void);
EXTERN_C_DECL void L_02018fbc(void);
EXTERN_C_DECL u32 L_020173dc(void);
EXTERN_C_DECL s32 L_0201a1dc(u32 a, u32 b, u32 c);
EXTERN_C_DECL void L_02015ae4(u32 a, void* p, u32 n);
EXTERN_C_DECL u32 L_0201f50c(void);
EXTERN_C_DECL u32 L_0201f49c(void);
EXTERN_C_DECL void L_0202410(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
EXTERN_C_DECL void L_020256c(void* a, u32 b, u32 c);
EXTERN_C_DECL u32 L_0200fd08(void* a, u32 b, u32 c);
EXTERN_C_DECL u32 L_0200fce4(void* a);
EXTERN_C_DECL u32 L_020097d8(void);
EXTERN_C_DECL void* L_020a3944(void);
EXTERN_C_DECL s32 L_02009770(void* a);
EXTERN_C_DECL void L_0201112c(void* a, u32 b);
EXTERN_C_DECL s32 L_020119c4(void* a, u32 b, u32 c);
EXTERN_C_DECL u32 L_0200feb4(void* a);
EXTERN_C_DECL u32 L_0201d96c(void);
EXTERN_C_DECL void L_02015d0c(void* a, u32 b, u32 c);
EXTERN_C_DECL void L_0201ff8020_thumb(u32 a);
EXTERN_C_DECL void L_0201aff8(void);
EXTERN_C_DECL void L_0201af7c(s32 sel, u32 a, u32 b, u32 c, u32 d);
EXTERN_C_DECL u32 L_0201cc4c(u32 mode, u32 a, u32 b, u32 c);
EXTERN_C_DECL s32 L_0201cafc(u32* buf, u32 n, u32 v);
EXTERN_C_DECL s32 L_0201d314(u32 a, u32 b, u32 c, u32 d);
EXTERN_C_DECL void L_020158b0(u32 n);
EXTERN_C_DECL void L_02016f48(u32 n);
EXTERN_C_DECL void L_02018a6b0(u32 n);
EXTERN_C_DECL void L_0201e4c4(u32 a, u32 b, u32 c, u32 d, u32 e);
EXTERN_C_DECL u32 L_0201ee4c(u32 a, u32 b);
EXTERN_C_DECL u32 L_0201ec48(u32 a, void* b);
EXTERN_C_DECL u32 L_0201f348(void);
EXTERN_C_DECL void* L_0201eddc(void);
EXTERN_C_DECL s32 L_0201edec(void);
EXTERN_C_DECL s32 L_0201ecc0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
EXTERN_C_DECL u32 L_02018480(void* p, u32 n);
EXTERN_C_DECL s32 L_02019980(u32 v);
EXTERN_C_DECL u32 L_02013538(void);
EXTERN_C_DECL void L_02015af8(void* d, void* s, u32 n);
EXTERN_C_DECL void L_02015ac8(void* d, void* s, u32 n);
EXTERN_C_DECL s32 L_0201560c(void* d, void* s, u32 n, u32 mode);
EXTERN_C_DECL s32 L_020a44ac(void* self, u32 a, u32 b, u32 c, u32 d, u32 e);
EXTERN_C_DECL void L_02018510(void);
EXTERN_C_DECL void L_02019fa0(void);
EXTERN_C_DECL void L_0201c8b8(void);
EXTERN_C_DECL void L_0201aa50(void);
EXTERN_C_DECL void L_0201556c(void);
EXTERN_C_DECL void L_020a380c(void);

// ------------------------------------------------------------------ globals
//
// The ROM reaches each of these by a literal-pool word holding the ADDRESS and then
// loads through it (`ldr r1,=X ; ldrh r0,[r1]`), so they are OBJECTS at those
// addresses, not pointers to them.  Declaring one as a pointer adds a second
// `ldr r0,[r0]` and 4 bytes, which is the whole size residue on several rows.
extern R1eBank g_e_040002b0;          // 16-byte hardware block
extern volatile u32 g_e_040002b4;
extern volatile u32 g_e_04000000;
extern volatile u16 g_e_04000008;
extern volatile u32 g_e_02ffb0;
extern R1eAlloc g_e_02129c94;
extern R1eQueue g_e_02129dac;
extern volatile u32 g_e_040001a4;
extern volatile u16 g_e_02129c98[9];
extern volatile u16 g_e_04000100;    // u16 status at 0x04000100
extern volatile u32 g_e_04000114;
extern R1eDesc g_e_02129c60;
extern volatile u32 g_e_020dfb80;
extern u32 g_e_0212_0127a4;
extern R1eLatch g_e_0212b8e4;
extern R1eFb g_e_04000280;
extern R1eFb g_e_040002a0;
extern volatile u32 g_e_02129c98_mask;
extern R1eList g_e_02129c70;
extern R1eLatch g_e_0212b940;
extern volatile u32 g_e_021298e4[16];
extern volatile u32 g_e_021298e8[16];
extern volatile u32 g_e_021298ec[16];
extern R1eFb g_e_021297b8;
extern R1eFb g_e_021297c0;
extern u32 g_e_020dfb70;
extern u32 g_e_020dfb74;
extern u32 g_e_0212_0101b8;
extern u32 g_e_0212_0102c8;
extern u32 g_e_0212_0128a8;
extern u32 g_e_0212_0128c0;
extern u32 g_e_0212_0128d4;
extern u32 g_e_0212_0128dc;
extern void L_020046b8_thumb(u32 n);
EXTERN_C_DECL void L_0200f8c8(u32 a);
extern R1ePanel g_e_02129b90;

#endif
