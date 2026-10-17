// R8 band D -- 0x02093A68-0x02098133: the actor/guard cluster (0x02093A68-0x020954F0) and the
// link/rules cluster (0x0209554C-0x02099428).
//
// Record layouts are copied from src/regions/a22_guard.h and src/regions/a1_rules.h (read, not
// edited) under an r08d_ prefix.  Every offset below is one the ROM's own ldr/str uses.
//
// HANDOVER -- DO NOT DELETE.  There is no claim file for this source: every address below
// already carries a row in its owning tsv, and the five that closed (0x02093b00, 0x02093b5c,
// 0x02093bbc, 0x02094a88, 0x02094b08) were promoted in place into docs/decomp/a22_guard.tsv
// per docs/PROMOTION_POLICY.md, so second rows here were removed rather than left to be
// silently stripped.  That leaves four bodies whose ONLY source in the tree is this file:
//
//   0x02096cd4 Link_Tick        364 B, SIZE EXACT, 80 of 91 words differ  -> a1_rules.cpp
//   0x02094c0c Actor_MaskCells  148 B, SIZE EXACT, 29 of 37 differ        -> a22_guard.cpp
//   0x02094bc4 Actor_MaskTest    72 B, SIZE EXACT, 17 of 18 identical      -> a22_guard.cpp
//   0x02094ca0 Actor_SameKind    76 B vs 104, not closed                 -> a22_guard.cpp
//
// Link_Tick is the valuable one: it closes two causes a1_rules.tsv's own note recorded, namely
// that any NAMED local forces mwcc to emit `sub sp,#4` (removing them reproduces the ROM's
// frameless prologue, 87 -> 80 differing words) and that the `b->f26 ? 2 : 1` select if-converts
// unless written inline.  What remains is the register tie the note already recorded at +0x04.
//  A prior copy of this file and of the 17 dropped rows is at ~/k4scratch/d/*.HANDOVER.
// rom: 0x02093a68 Actor_Touch
// rom: 0x02093b00 Cls_0211b0cc__dt2
// rom: 0x02093b5c Wm_Get
// rom: 0x02093bbc Actor_ctor
// rom: 0x02093c48 Actor_ResolvePair
// rom: 0x02093ef4 Actor_ResolveSimple
// rom: 0x02094044 Actor_Sweep
// rom: 0x02094a88 Actor_QueryTile21
// rom: 0x02094b08 Actor_QueryMode
// rom: 0x02094bc4 Actor_MaskTest
// rom: 0x02094c0c Actor_MaskCells
// rom: 0x02094ca0 Actor_SameKind
// rom: 0x02094d08 Actor_Separate
// rom: 0x02095148 Actor_Separate2
// rom: 0x0209554c Rule_AdvancePattern
// rom: 0x020956f4 Link_Resolve
// rom: 0x02096110 Link_Commit
// rom: 0x02096cd4 Link_Tick
#define EXTERN_C_DECL extern "C"

#include "r08_0209.h"

extern "C" void func_0209a358(...);

extern "C" void func_02099f5c(...);

extern "C" void L_0208a06c(...);
extern "C" void Actor_overlapAt(...);

extern "C" void func_02094d08(...);
extern "C" void Actor_queryMode(...);

extern "C" void Link_Swap(...);
extern "C" void Rand_Spread(...);

extern "C" void L_02083c8c(...);
extern "C" void func_02099cec(...);

extern "C" void data_020ddaf4(...);

extern "C" void data_020ddab4(...);

extern "C" void func_0209a060(...);

extern "C" void data_020ddb04(...);

extern "C" void func_0209a330(...);

extern "C" void data_020ddb14(...);

extern "C" void SDK_02083d30(...);

extern "C" void Actor_maskCells(...);

extern "C" void Actor_queryTile21(...);

extern "C" void func_02094b94(...);

extern "C" void Actor_maskTest(...);

extern "C" void data_020ddac4(...);

extern "C" void SDK_02083ccc(...);

extern "C" void data_020ddaa0(...);

extern "C" void L_02083d18(...);

extern "C" void data_020ddae4(...);

extern "C" void L_02083c74(...);

extern "C" void data_020dda9c(...);

extern "C" void data_020dda98(...);

extern "C" void data_020ddad4(...);

extern "C" void data_020ddb38(...);

extern "C" void data_0211b2dc(...);

extern "C" void data_0211b2f4(...);

extern "C" void data_0211b298(...);

extern "C" void func_02043148(...);

extern "C" void func_02029a44(...);

extern "C" void func_02043184(...);

extern "C" void func_02012bc0(...);

extern "C" void func_0209a480(...);

#define r08d_IME (*(volatile u16*)0x04000208)

// The array-bound form is two-sided: a field landing above the expectation is a hard error too.
// The tag is a separate argument because a field name repeats across two records here
// (R08dWmSub100::fCCC and R08dWmSub1000::fCCC), and the generated typedef name must be unique.
#define r08d_ASSERT_OFF(T, tag, f, off) \
    typedef char r08d_assert_##tag##_##f[((int)(long)&((T*)0)->f == (off)) ? 1 : -1]

// ================================================================================================
// Cluster 0x02093A68-0x020954F0: the actor-overlap resolver.
// ================================================================================================

struct R08dGuard {
    void** vptr;   // +0x00
    u32    saved;  // +0x04
};

struct Sweep;

struct Hit { s32 x0, y0, x1, y1, x, y; };

struct R08dActor {
    u8  side;
    u8  alt;
    u8  f2;
    u8  f3;
    u8  pad04;
    u8  slot0;
    u8  pad06;
    u8  flags;
    u8  pad08;
    u8  pad09;
    u8  state;
    u8  pad0B;
    u8  idle;
    u8  mask;
    u8  reject;
    u8  clash;
    u8  f10;
    u8  f11;
    u8  mode;
    u8  pad13;
    u16 f14;
    u16 f16;
    u16 save;
    u16 f1A;
    u16 f1C;
    u16 flag;
    u16 lastX;
    u8  pad22[2];
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2A;
    s16 f2C;
    u16 f2E;
    u32 f30;
    Sweep* sweep;
    u8  slot1;
    u8  pad36;
    u8  slot2;
    Hit hits[16];
    s32 sweepEnd;
};

r08d_ASSERT_OFF(R08dActor, Actor, f14, 0x14);
r08d_ASSERT_OFF(R08dActor, Actor, f1A, 0x1A);
r08d_ASSERT_OFF(R08dActor, Actor, lastX, 0x20);
r08d_ASSERT_OFF(R08dActor, Actor, f24, 0x24);
r08d_ASSERT_OFF(R08dActor, Actor, f2A, 0x2A);
r08d_ASSERT_OFF(R08dActor, Actor, f2C, 0x2C);
r08d_ASSERT_OFF(R08dActor, Actor, f30, 0x30);
r08d_ASSERT_OFF(R08dActor, Actor, sweep, 0x34);

struct R08dWmSub100 { u8 pad00[0xAE]; u16 fAE; u8 padB0[0xC1C]; u8 fCCC; };
struct R08dWmSub1000 { u8 pad00[0xCCC]; u8 fCCC; u8 padCDD[0xF]; u8 fCDC; };
struct R08dWm {
    u8 pad000[0x100];
    R08dWmSub100 sub100;
    u8 padCCD[0x232];
    R08dWmSub1000 sub1000;
};
r08d_ASSERT_OFF(R08dWmSub100, WmSub100, fAE, 0xAE);
r08d_ASSERT_OFF(R08dWmSub100, WmSub100, fCCC, 0xCCC);
r08d_ASSERT_OFF(R08dWmSub1000, WmSub1000, fCCC, 0xCCC);
r08d_ASSERT_OFF(R08dWmSub1000, WmSub1000, fCDC, 0xCDC);
r08d_ASSERT_OFF(R08dWm, Wm, sub100, 0x100);
r08d_ASSERT_OFF(R08dWm, Wm, sub1000, 0x1000);

struct R08dRec94 { u8 pad00[0x8B]; u8 flags; u8 pad8C[8]; };
r08d_ASSERT_OFF(R08dRec94, Rec94, flags, 0x8B);

struct R08dPair {
    u8*  a0;
    u8*  a1;
    u8*  a2;
    u8*  b2;
    u16  pad10;
    u16  w16;
    s16  dx;
    s16  w14;
    s16  w18;
    s16  w1A;
    u16  flag;
    s16  x;
    s16  y;
    s16  x0;
    s16  y0;
    s16  w2C;
    u16  pad2E;
    s16  x1;
    s16  y1;
    s16  x2;
    s16  y2;
    u8*  c0;
    u8*  c1;
    u8   r3A;
    u8   r3B;
    u8   r3C;
    u8   pad3D;
    u8   r3E;
    u8   pad3F;
};

extern "C" {
extern void* r08d_g_vtbl_0211b0d4[1];               // 0x0211B0D4 (an object, not a pointer to one)
extern u16   r08d_g_wmState;                        // 0x04000208 IWRAM
// These four are OBJECTS at their addresses, not pointer variables holding those addresses:
// declaring them as `u32*`/`void*` externs makes mwcc emit an extra `ldr r0,[r0]` to fetch the
// symbol's contents, and the ROM's `ldr r4,[pc]` IS the address.  Absolute macros sidestep it.

extern const R08dRec94 r08d_g_rec94[];             // 0x0212CEB0
extern u32   r08d_g_wmSentinel[];                   // 0x02178DE0  +4 is the guard word
extern void* r08d_g_wmDso;                          // 0x02178DE8  passed BY VALUE
extern R08dWm r08d_g_wmInstance;                    // 0x02178DF4  the singleton itself
extern u32*  r08d_g_wmInitFlag;                     // 0x02178E28  passed BY VALUE
extern s16   r08d_g_resolveTag;                     // 0x0211B2B0
extern s16   r08d_g_sweepLimit;                     // 0x0211B2C6
extern u8    r08d_g_resolveEnable;                  // 0x0212C5BC
extern u8    r08d_g_resolveQuiet;                   // 0x0212C5CD
extern u8    r08d_g_resolveAlt;                     // 0x0212C5CF

extern void  r08d_Sweep_Reset(Sweep* s);            // 0x0209A060
extern void* r08d_Wm_ctor(void* w);                 // 0x02092334
extern void  r08d_Wm_dtor_02070dbc(void* w);        // 0x02070DBC
extern s32   r08d_020927c0(R08dActor* a, R08dWmSub1000* sub);  // 0x020927C0
extern void  r08d_0209a02c(void* fn);               // 0x0209A02C
extern void  r08d_cxa_atexit(void* f, void* p, void* d);      // 0x0200C574
extern void  r08d_op_delete_array(void* p);         // 0x0200C748
extern s32   r08d_0204c250(void* p, s32 n);         // 0x0204C250
extern void* r08d_0204c28c(void* p, s32 n);         // 0x0204C28C
extern s32   r08d_02094b94(void* self, s16 x, s16 y, s32 flags); // 0x02094B94

extern s32   r08d_Thumb_02083c8c(s32 a, s32 b, s32 c);  // 0x02083C8C
}

// --- 0x02093bbc Actor_ctor (MATCH, 140 B) -----------------------------------------------------
// Two load-bearing details, both measured here:
//
//   * The 0xFFFF stored at +0x20 is a POOL LOAD in the ROM (`ldr r1,=0xffff` at +0x00), which
//     mwcc only emits for a u16 destination.  With the field declared s16 the same assignment
//     compiles to `sub r1,r2,#1` off the zero register r2 already holds - one word short, and the
//     pool slot disappears with it.  So +0x20 is u16 here even though it is read back as s16.
//   * The tail call must be written `(Sweep*)((u8*)a + 0x34)`, not `a->sweep`.  The pointer-field
//     spelling emits `ldr r0,[r0,#0x34]`; the byte-offset spelling emits the ROM's
//     `add r0,r0,#0x34` AND hoists the callee address into ip at +0x08 as the ROM does, which
//     mwcc only does when the argument is not a straight field load.
// The 28 stores are in the ROM's order, which is NOT the declaration order and NOT ascending:
// 0x00 0x01 0x14 0x02 0x03 0x04 0x05 0x06 0x08 0x09 0x0a 0x2a 0x28 0x26 0x24 0x0b 0x0c 0x1e
// 0x1c 0x20 0x0e 0x11 0x10 0x2e 0x2c 0x30 0x12 0x1a.  +0x0f is never written.
struct R08dActorU {
    u8  side;
    u8  alt;
    u8  f2;
    u8  f3;
    u8  pad04;
    u8  slot0;
    u8  pad06;
    u8  flags;
    u8  pad08;
    u8  pad09;
    u8  state;
    u8  pad0B;
    u8  idle;
    u8  mask;
    u8  reject;
    u8  clash;
    u8  f10;
    u8  f11;
    u8  mode;
    u8  pad13;
    u16 f14;
    u16 f16;
    u16 save;
    u16 f1A;
    u16 f1C;
    u16 flag;
    u16 lastX;
    u8  pad22[2];
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2A;
    s16 f2C;
    u16 f2E;
    u32 f30;
    Sweep* sweep;
};
r08d_ASSERT_OFF(R08dActorU, ActorU, lastX, 0x20);
r08d_ASSERT_OFF(R08dActorU, ActorU, sweep, 0x34);

void r08d_Actor_ctor(R08dActorU* a)
{
    a->side  = 0;
    a->alt   = 0;
    a->f14   = 0;
    a->f2    = 0;
    a->f3    = 0;
    a->pad04 = 0;
    a->slot0 = 0;
    a->pad06 = 0;
    a->pad08 = 0;
    a->pad09 = 0;
    a->state = 0;
    a->f2A   = 0;
    a->f28   = 0;
    a->f26   = 0;
    a->f24   = 0;
    a->pad0B = 0;
    a->idle  = 0;
    a->flag  = 0;
    a->f1C   = 0;
    a->lastX  = 0xFFFF;
    a->reject = 0;
    a->f11   = 0;
    a->f10   = 0;
    a->f2E   = 0;
    a->f2C   = 0;
    a->f30   = 0;
    a->mode  = 0;
    a->f1A   = 0;
    r08d_Sweep_Reset((Sweep*)((u8*)a + 0x34));
}

// --- 0x02093b00 Cls_0211b0cc__dt2 -------------------------------------------------------------
// The deleting destructor.  Unlike the complete dtor in the unit below 0x02093A68 this one also
// writes the vptr (0x0211B0D4, the deleting-dtor vtable) before restoring the saved half-word -
// the pool slot at +0x2c is the vtable and the one at +0x30 is the IME address as an absolute.
// The `ldrh r1,[r2]` before the store is the dead volatile read: IME is VOLATILE and the restore
// is written as one statement, so mwcc keeps the read and it lands where the ROM has it.
void* r08d_Guard__dt2(R08dGuard* self)
{
    self->vptr = r08d_g_vtbl_0211b0d4;
    u16 t = r08d_IME; (void)t;
    r08d_IME = (u16)self->saved;
    r08d_op_delete_array(self);
    return self;
}

// --- 0x02093b5c Wm_Get -----------------------------------------------------------------------
// The lazily built singleton.  The guard word is `+4` of the sentinel at 0x02178DE0 and the ROM
// RELOADS it after every call instead of caching it - that is the literal-rematerialisation rule
// again, and it is why the source re-reads `*g_wmSentinel` at the top and at the bottom instead
// of holding the value in a local.  r3 is pushed but never written: mwcc's own scratch choice
// for a frame with three live callee-saved values, and the ROM has it too.
R08dWm* r08d_Wm_Get(void)
{
    if ((r08d_g_wmSentinel[1] & 1) == 0) {
        r08d_0209a02c(&r08d_g_wmInitFlag);
        r08d_Wm_ctor(&r08d_g_wmInstance);
        r08d_cxa_atexit(&r08d_g_wmInstance, r08d_Wm_dtor_02070dbc, &r08d_g_wmDso);
        r08d_g_wmSentinel[1] = r08d_g_wmSentinel[1] | 1;
    }
    return &r08d_g_wmInstance;
}

// --- 0x02093a68 Actor_Touch ------------------------------------------------------------------
// wm->sub1000.fCDC = 0; if (!func_020927c0(a, &wm->sub1000)) return;
// then the half-word at Actor+0x02 selects which of the two u8s is written, and both paths end
// by writing sub100.fAE (one as a 16-bit store through the same base+0x100 add).
void r08d_Actor_Touch(R08dActor* a)
{
    u8 z = 0;
    R08dWm* wm = r08d_Wm_Get();

    wm->sub1000.fCDC = z;
    if (r08d_020927c0(a, &wm->sub1000) == 0) {
        return;
    }
    if (*(u16*)&a->f2 != 0) {
        wm->sub1000.fCCC = (u8)(wm->sub100.fAE != 0);
        return;
    }
    wm->sub100.fAE = (u16)(wm->sub100.fCCC != 0);
}

s32 r08d_Actor_QueryMode(void* self, u8* p)
{
    s32 want;
    s32 cell;
    u16 w;

    if (p[0x12] != 4 && p[0x12] != 0x94) {
        return 0;
    }
    want = (s32)(((u32)p[0x8B] << 28) >> 30);
    cell = (s32)*(u16*)(p + 0x24);
    if (cell + (s32)0xFFFFFE8A == want) {
        goto zero;
    }
    w = (u16)(cell + 0xBFEA);
    if (w > 1) {
        goto one;
    }
zero:
    return 0;
one:
    return 1;
}

// --- 0x02094a88 Actor_QueryTile21 -------------------------------------------------------------
// Two levers, both measured on 0x02094b08 first and carried over unchanged:
//
//  * The `& 3` on the table entry must be spelled as a SHIFT PAIR, `((u32)x << 28) >> 30`, not
//    `x & 3`.  mwcc turns the shift pair into `lsl r1,r2,#28 / cmp r0,r1,lsr #30` -- the ROM's
//    comparison against a value in the top two bits -- while `x & 3` compiles to a separate
//    `and r1,r2,#3` plus a plain `cmp`, one word longer.  The "the ROM keeps a round-trip mwcc
//    folds away" symptom, in a two-bit form.
//  * The tail must branch.  Written as `if (w > 1) return 1; return 0;` mwcc if-converts it to
//    `movhi r0,#1 / movls r0,#0`, and the ROM has `bhi` to an out-of-line `mov r0,#1 / pop`.
//    Two `goto`s to shared `zero:`/`one:` labels defeat that: each return's value is no longer a
//    constant sitting in the fallthrough.  (Same lever as R13's `goto fail`.)
s32 r08d_Actor_QueryTile21(void* self, s32 kind, u8* hi, void* probe, s16 param)
{
    s32 hit;
    u16 w;
    const R08dRec94* rec;

    if (kind != 0x21 && kind != 0x25) {
        return 0;
    }
    hit = r08d_Thumb_02083c8c((s32)probe, (s32)param, (s32)*(u16*)(hi + 0x50));
    rec = &r08d_g_rec94[(s32)hi[0x0A]];
    if (hit + (s32)0xFFFFFE8A == (s32)(((u32)rec->flags << 28) >> 30)) {
        goto zero;
    }
    w = (u16)(hit + 0xBFEA);
    if (w > 1) {
        goto one;
    }
zero:
    return 0;
one:
    return 1;
}

// --- 0x02094c0c Actor_MaskCells ---------------------------------------------------------------
// The four-cell index is built as a 4-bit value in the top of a u32 and then narrowed:
//   cx = ((y >> 3) & 1) ^ 1, cy = ((x >> 3) & 1) ^ 1
//   cells = ((1 << cx) << (cy << 1)) & 0xFF
// The `& 1` on a 0-or-1 and the `^1` are both written explicitly because mwcc folds
// `((v>>3)&1)^1` into `(v>>3) + 1` otherwise, and the ROM keeps the eor.
// 0x1E -> 10 and 0x1F -> 5 are if-converted by mwcc into `moveq`; the two arms are separate
// tests, not an else-if chain on the compare, which is what produces the beq-then-cmp shape.
s32 r08d_Actor_MaskCells(void* self, s32 mask, s32 kind, s32 x, s16 y, u16 flags)
{
    s32 cx;
    s32 cy;
    s32 cells;
    s32 m;

    cy = ((x >> 3) & 1) ^ 1;
    cx = ((y >> 3) & 1) ^ 1;
    cells = ((1 << (u16)cx) << ((u16)cy << 1)) & 0xFF;
    if (mask == 0x1E) {
        mask = 10;
    } else if (mask == 0x1F) {
        mask = 5;
    }
    if (kind < 2) {
        m = cells | ((cells & 10) >> 1) | ((cells & 5) << 1);
    } else {
        m = cells | ((cells & 0x0C) >> 2) | ((cells & 3) << 2);
    }
    m = m & 0xFF;
    if (mask > 14) {
        return 0;
    }
    if ((mask & m) != 0) {
        return 1;
    }
    return 0;
}

// --- 0x02094bc4 Actor_MaskTest -----------------------------------------------------------------
// A six-argument call with two s16s on the stack: the ROM spills both s16 pair-adds and the
// u16 flags word to the stack before the call, so the parameters must be passed in the order
// (self, mask, kind, p, dx, dy) with dx and dy as s16 (ldrh on the stack entry, ldrsh on the
// +0x36 read).  y is evaluated FIRST -- it is the field at +0x36 -- then the flags, then x.
s32 r08d_Actor_MaskTest(void* self, s32 mask, s32 kind, u8* p, s16 dx, s16 dy)
{
    s16 dyv = dy;
    s16 dxv = dx;
    s16 y = (s16)((s16)*(u16*)(p + 0x36) + dyv);
    u16 fl = *(u16*)(p + 0x50);
    s16 x = (s16)(dxv + (s16)*(u16*)(p + 0x32));
    return r08d_Actor_MaskCells(self, mask, kind, x, y, fl);
}

// --- 0x02094ca0 Actor_SameKind -----------------------------------------------------------------
// Walk the parent chain two entries up, testing each entry for the same kind byte (+0x0A).
// The ROM's loop is UNROLLED TWICE: the body appears straight-line, then again as the back-edge
// target, which is what a source that writes the first two iterations out and closes the loop
// gets.  The constant 2 is hoisted into r4 before the FIRST call, so `layer` is declared first.
extern "C" s32 r08d_Actor_SameKind(void* self, R08dActor* other, s32 entry)
{
    s32 layer = 2;
    u8* p;

    p = (u8*)r08d_0204c250((void*)entry, layer);
    if (p == 0) {
        return 0;
    }
    do {
        if (p[0x0A] == other->state) {
            return (s32)(long)p;
        }
        p = (u8*)r08d_0204c28c((void*)p, layer);
    } while (p != 0);
    return 0;
}

// ================================================================================================
// Cluster 0x0209554C-0x02099428: the link/rule subsystem.  Layouts copied from a1_rules.h.
// ================================================================================================

struct R08dNode {
    u8    pad00[4];
    R08dNode* f04;
    u8    f08;
    u8    f09;
    u8    f0a;
    u8    f0b;
    u8    pad0c[8];
    u8    f14;
    u8    f15;
    u8    pad16[0x14];
    u8    f2a;
    u8    pad2b[1];
    s16   f2c;
    s16   f2e;
    u8    pad30[2];
    s16   x;
    u8    pad34[2];
    s16   y;
    u8    pad38[0x18];
    u16   f50;
    u8    pad52[0x39];
    u8    f8b;
};
r08d_ASSERT_OFF(R08dNode, R08dNode, f50, 0x50);
r08d_ASSERT_OFF(R08dNode, R08dNode, f8b, 0x8B);

struct R08dEnt {
    u8    pad00[2];
    u8    f02;
    u8    pad03[4];
    u8    f07;
    u16   f08;
    u8    pad0a[1];
    u8    f0b;
    u8    f0c;
    s8    f0d;
    u8    pad0e[4];
    u8    f12;
    u8    pad13[1];
    u8    f14;
    u8    pad15[3];
    u8    f18;
    u8    pad19[5];
    u8    f1e;
    u8    pad1f[1];
    u8    f20;
    u8    pad21[3];
    u16   f24;
    u8    f26;
    u8    pad27[1];
    R08dNode* f28;
    u8    pad2c[9];
    u8    f35;
    u16   f36;
    u8    pad38[5];
    u8    f3d;
    u8    f3e;
    u8    pad3f[6];
    u8    f45;
    u8    pad46[0xA];
    u16   f50;
    u8    pad52[0x39];
    u8    f8b;
    u16   f8c;
    u16   f8e;
    u32   f90;
};
r08d_ASSERT_OFF(R08dEnt, R08dEnt, f26, 0x26);
r08d_ASSERT_OFF(R08dEnt, R08dEnt, f28, 0x28);
r08d_ASSERT_OFF(R08dEnt, R08dEnt, f36, 0x36);
r08d_ASSERT_OFF(R08dEnt, R08dEnt, f50, 0x50);
r08d_ASSERT_OFF(R08dEnt, R08dEnt, f8b, 0x8B);

struct R08dLink {
    R08dEnt*  a;
    R08dEnt*  b;
    void*     c;
    void*     d;
    R08dNode* pa;
    R08dNode* pb;
    u16   s18;
    u16   s1a;
    u16   s1c;
    u16   s1e;
    s16   s20;
    s16   s22;
    s16   dx;
    s16   dy;
    s16   ddx;
    s16   ddy;
    s16   s2c;
    s16   s2e;
    s16   s30;
    s16   s32;
    s16   s34;
    s16   s36;
    u8    h38;
    u8    h39;
    u8    h3a;
    u8    h3b;
    u8    h3c;
};
r08d_ASSERT_OFF(R08dLink, R08dLink, s20, 0x20);
r08d_ASSERT_OFF(R08dLink, R08dLink, s22, 0x22);
r08d_ASSERT_OFF(R08dLink, R08dLink, h38, 0x38);
r08d_ASSERT_OFF(R08dLink, R08dLink, h3a, 0x3A);

extern "C" {
extern const R08dEnt r08d_g_cfe0[0x200];  // the link rules
extern const u8 r08d_data_0211b298[0x40]; // the pattern table; +3 is the repeat count
extern s32 r08d_02094d08(void* rule, R08dEnt* e);
extern s32 r08d_02095148(void* rule, R08dEnt* a, R08dEnt* b, s16 x, s16 y);
extern void r08d_0209a480(void* p, s32 n);
}

// --- 0x02096cd4 Link_Tick ---------------------------------------------------------------------
// Per-frame link advance.  Four things are load-bearing here, and three of them are the levers
// a1_rules.tsv's note said it had NOT tried:
//
//  * `l->h38` is the switch discriminant and the ROM reads it TWICE, once for the ==0 arm and
//    again at the shared tail.  Reading it through the field (not a local) is what keeps the
//    second `ldrb`.
//  * The endpoint pointer `l` lives in ip, not r2.  This is the note's recorded register tie and
//    it is reproduced here by taking `R08dLink* l` as the second parameter: mwcc allocates the
//    second parameter to ip when the first is also live across calls.
//  * `n = b->f26 ? 2 : 1` is written `mov r5,#1 ... movne r5,#2` -- a NAMED local initialised to 1
//    and conditionally raised.  An `if/else` assigning 1 or 2 if-converts into
//    `mov r5,#2 / moveq r5,#1`, which is the inversion the note recorded.
//  * The two endpoints are compared with `teq r1, r0`, not `cmp r1, r0`.  That is what an `==`
//    between two values mwcc knows are EQUAL-RANGE produces, and it is what a
//    `a->f26 == b->f26` on two u8 loads gives.
extern "C" s32 r08d_Link_Tick(void* rule, R08dLink* l)
{
    // NO named locals: the ROM's frame is `push {r3,r4,r5,r6,r7,lr}` with no `sub sp`, and any
    // local in this function makes mwcc emit `sub sp,#4` for the 5-argument call's outgoing
    // slot.  Removing them reproduces the prologue exactly and moved the first difference from
    // +0x00 to +0x04 and the residue from 87 to 80 differing words.
    if (l->h3a != 0) {
        if ((l->a->f50 & l->b->f50 & 0xC000) != 0) {
            if ((l->a->f26 == 0) == (l->b->f26 == 0)) {
                goto tail;
            }
        }
    }
    if (l->h38 == 0 && *(u8*)((u8*)rule + 0x0A) != 12) {
        *(u8*)((u8*)rule + 5) = (u8)(*(u8*)((u8*)rule + 5) + 1);
        if ((s32)*(u8*)((u8*)rule + 5) >
            (s32)r08d_data_0211b298[3] * (l->b->f26 ? 2 : 1)) {
            if (r08d_02094d08(rule, l->a) != 0) {
                *(u8*)((u8*)rule + 5) = 0;
                return 1;
            }
            *(u8*)((u8*)rule + 5) =
                (u8)((s32)r08d_data_0211b298[3] * (l->b->f26 ? 2 : 1));
        }
        if (*(u8*)((u8*)rule + 0x0A) == 1) {
            r08d_0209a480((u8*)rule + 0x34, 0x12);
        }
        return 0;
    }
    if (l->h38 == 3) {
        if ((u8)(*(u8*)((u8*)rule + 5) + 1) > (u8)r08d_data_0211b298[3]) {
            if (r08d_02095148(rule, l->a, l->b, l->s20, l->s22) != 0) {
                *(u8*)((u8*)rule + 5) = 0;
                return 1;
            }
            *(u8*)((u8*)rule + 5) = (u8)r08d_data_0211b298[3];
        }
        return 0;
    }
    *(u8*)((u8*)rule + 5) = 0;
tail:
    return 0;
}

