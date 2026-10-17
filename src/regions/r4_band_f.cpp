//
// DONOR FILE - files NO rows, and every address below is owned by another tsv.  Kept only
// because it holds the only bodies in existence for addresses that are still open with one
// NEAR row each.  An integrator must NOT carve from these `// rom:` directives: the owners
// are Slice02/Slice12/Slice04/Slice05, and the corresponding docs/decomp/*.tsv rows already
// describe each address.  Safe to delete once the owners adopt or close the bodies.
// Band F of slice 0x02030000-0x02040000 (R4): 0x0203b000-0x0203ff00.
//
// The record these functions operate on is the 0x94-byte `Actor` recovered in
// docs/decomp/a12_actor.md and declared in src/regions/a13_actor.h; that header is shared and
// is included, not copied, so this band and the a13 bands agree on every field offset by
// construction.  Callee and global names this band needs are declared here under the r4f_ prefix
// so nothing in this file can collide with a neighbouring band.
//
// 0x0203c25c, 0x0203c36c, 0x0203c3ac, 0x0203c514, 0x0203c570 and 0x0203c84c fall in this address
// range but belong to band A; they are deliberately absent here and from the tsv.
// SCOPE, re-read after tools/unclaimed.py was fixed: 0x0203b000-0x0203ff00 has 66 functions with
// no MATCH row and ZERO of them are FRESH - every one carries a NEAR row in a peer's tsv
// (s4_g3 12, s4_g4 20, s4_g5 16, s4_a 1, s05_a 3, s05_b1 14).  Under docs/PROMOTION_POLICY.md that
// makes this file a handover, not a claim site.  Only the three 4-byte stubs below carry a
// `// rom:` directive, because those are the only three with no prior row anywhere; they are filed
// by the orphan scanner in docs/decomp/orphaned.tsv naming this source.  Every other function here
// has its directive demoted to `// rom-address` so the claim index and carve.py cannot read this
// file as a second claim on an address another band owns.  The bodies are kept because they are
// measured spellings the owners can lift, not because this file claims anything.
//
// Promoted out of this file before filing: 0x0203f27c Obj_spawnShadow, closed byte-exact in
// src/regions/s05_b1.cpp with Slice05.Slice05B1's consent (gate 21/21, rowcount +1, placement 0).
//
// See docs/CODegen.md for the codegen findings the sources are written against.
#include "a13_actor.h"

// --------------------------------------------------------------------------- callees
EXTERN_C_DECL u16   r4f_F_02084ac8(Actor* self, int a);  // returns a flag halfword
EXTERN_C_DECL void  r4f_F_020847f8(Actor* self);
EXTERN_C_DECL void  r4f_F_02084828(Actor* self);
EXTERN_C_DECL void  r4f_F_02084f54(Actor* self);          // blx, called on every tick
EXTERN_C_DECL void  r4f_F_0205031c1(Actor* self);         // the 1-arg form of F_0205031c
EXTERN_C_DECL int   r4f_F_02076858(int a, int b, int c);
EXTERN_C_DECL void  r4f_F_02050390p(Actor* self, Actor* other, int b, int c);
EXTERN_C_DECL void  r4f_0203c694(Actor* self);           // gap function, not in this slice
EXTERN_C_DECL void  r4f_0203d440(Actor* self);
EXTERN_C_DECL void  r4f_0203dfd0(Actor* self);
EXTERN_C_DECL void  r4f_0203e720(Actor* self);

// per-actor state callbacks the ROM installs into `cb` (+0x48) from a literal pool
EXTERN_C_DECL void  r4f_F_020d2460(void* self);
EXTERN_C_DECL void  r4f_F_020d2320(void* self);
EXTERN_C_DECL void  r4f_F_020d1b8c(void* self);
EXTERN_C_DECL void  r4f_F_020d27e0(void* self);

// --------------------------------------------------------------------------- globals
EXTERN_C_DECL u8     g_020d2980[];    // 0x020D2980  one byte per actor phase
EXTERN_C_DECL s8     g_020d2992[];    // 0x020D2992  (flag29 & 1) + f2a*2 index table
EXTERN_C_DECL s8     g_020d293c[];    // 0x020D293C  one s8 per flag29 value

// Two halfwords at +0x70.  a13_actor.h models the slot as a union of several views and picking
// the wrong member here reads the same word twice, so this band states the two loads it needs.
struct R4f70 { u16 h70, h72; };

// ---------------------------------------------------------------------------
// rom-address 0x0203cd1c  (s4_a.tsv owns this row - handover, not a claim)
// The ROM's `mvneq r0,#1 / strheq r0,[r4,#0x3a]` is a conditional halfword store.  Reduced
// single-function probes make mwcc emit strb for this shape, but that is a TU-context effect
// and not a ceiling: Slice08.Chunk01 0x02059b40 and Slice06.S6EntB 0x0204b4dc are byte-exact
// with the conditional strh.  Same shape as band A's 0x0203c25c / 0x0203c84c.
void Act_0203cd1c(Actor* a)
{
    r4f_F_02084f54(a);
    if (a->f43 != 0)
        a->f38.s.h3a = 1;
}

// rom-address 0x0203cd3c  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203cd3c(Actor* a)
{
    u32 v = (u32)(a->f17 + 1) * 30;
    a->f14 = 1;
    a->f38.s.h3a = -2;
    a->f74.h = (u16)v;
    a->f2e = 5;
    a->cb = (void*)&r4f_F_020d2460;
}

// rom-address 0x0203c86c  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203c86c(Actor* a)
{
    u32 v = (u32)(a->f17 + 1) * 30;
    a->f14 = 1;
    a->f38.s.h3a = -2;
    a->f74.h = (u16)v;
    a->f2e = 5;
    a->cb = (void*)&r4f_F_020d2320;
}

// rom-address 0x0203c9e0  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203c9e0(Actor* a)
{
    F_02085980(a);
    r4f_0203c694(a);
    if (a->f17 != 0)
        return;
    u16 v = a->f74.h;
    a->f14 = 7;
    a->f74.xy.y = (s16)v;
    a->f1c = a->f1c & ~3u;
}

// rom-address 0x0203ceb8  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203ceb8(Actor* a)
{
    F_02085980(a);
    r4f_0203c694(a);
    if (a->f17 != 0)
        return;
    u16 v = a->f74.h;
    a->f14 = 7;
    a->f74.xy.y = (s16)v;
    a->f1c = a->f1c & ~3u;
}

// rom-address 0x0203c764  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203c764(Actor* a)
{
    R4f70* p = (R4f70*)&a->f70;
    u8 m = a->f3c;
    s16 x = a->f30.s.x;
    s16 y = a->f34.s.y;
    a->f3c = m & 0x7f;
    a->f17 = 0x10;
    p->h70 = (u16)x;
    p->h72 = (u16)y;
    F_02085f80(0x5c);
}

// rom-address 0x0203d440  (s4_g4.tsv owns this row - handover, not a claim)
void Act_0203d440(Actor* a)
{
    u8 t = a->f28.s.dir >> 3;
    u8 v = (u8)(t + 4);
    a->f14 = 1;
    a->f64.w = 0;
    a->f28.s.f2a = t;
    F_020859e0(a, v);
}

// rom-address 0x0203df14  (s4_g5.tsv owns this row - handover; this body IS byte-exact)
void Act_0203df14(Actor* a)
{
    a->f1c = (a->f1c & ~3u) | 1;
    a->f2e = 0;
    a->cb = (void*)&r4f_F_020d1b8c;
    a->f14 = 1;
    r4f_0203dfd0(a);
    F_020859e0(a, 0);
}

// rom-address 0x0203d3ac  (s4_g4.tsv already MATCH - handover, not a claim)
void Act_0203d3ac(Actor* a)
{
    if (a->prev == 0)
        goto tail;
    if (a->f64.w == 0)
        return;
    u8 v = (u8)(a->f28.s.f2a + 8);
    a->f14 = 8;
    a->f0c.w = 0x200;
    a->f46 = 20;
    F_020859e0(a, v);
    return;
tail:
    r4f_0203d440(a);
}

// rom-address 0x0203d628  (s4_g5.tsv owns this row - handover, not a claim)
void Act_0203d628(Actor* a)
{
    a->f1c = (a->f1c & ~3u) | 1;
    a->f3c = a->f3c | 0x10;
    a->f14 = 1;
    a->f17 = 1;
    a->f2e = 5;
    a->cb = (void*)&r4f_F_020d27e0;
    a->f1a = 0;
    a->f28.s.f2a = 0;
    F_020859e0(a, 0);
}

// rom-address 0x0203ecb8  (s05_a.tsv owns this row - handover, not a claim)
void Act_0203ecb8(Actor* a)
{
    u8 t = a->f28.s.dir >> 3;
    a->f1c = (a->f1c & ~3u) | 1;
    a->f14 = 1;
    a->f2e = 4;
    a->f3c = 0;
    a->f0c.w = 0x100;
    a->f10 = 0x12000;
    a->f28.s.f2a = t;
    F_020859e0(a, (u8)(t + 8));
}

// rom-address 0x0203e468  (s4_g5.tsv owns this row - handover, not a claim)
void Act_0203e468(Actor* a)
{
    F_02085980(a);
    if (a->f28.s.flag29 & 0x80) {
        a->f14 = 6;
        a->f28.s.f2a = 4;
        F_020859e0(a, 4);
        return;
    }
    u16 f = r4f_F_02084ac8(a, 14);
    if (f & 0x80)
        r4f_0203e720(a);
}

// rom-address 0x0203e6c8  (s4_g5.tsv owns this row - handover, not a claim)
void Act_0203e6c8(Actor* a)
{
    u8 d = (u8)(a->f1c & 3);
    if (a->parent == 0) {
        r4f_F_0205031c1(a);
        return;
    }
    r4f_F_02050390p(a, a->parent, 0, 0x10000);
    a->parent->f38.s.h3a = g_020d2992[(a->f28.s.flag29 & 1) + a->f28.s.f2a * 2];
}

// rom-address 0x0203e7a0  (s4_g5.tsv owns this row - handover, not a claim)
void Act_0203e7a0(Actor* a)
{
    if (r4f_F_02076858(15, g_020d2980[a->phase], 0) == 0)
        return;
    r4f_F_0205031c1(a);
}

// rom-address 0x0203f228  (s05_b1.tsv Obj_probeTile - handover; spelling below is exact size)
void Act_0203f228(Actor* a)
{
    s8* sp = (s8*)&a->f42;
    u8 save = a->f28.s.dir;
    a->f28.s.dir = a->f3e;
    if (*sp > 0)
        a->f42 = (u8)(a->f42 - 1);
    else
        a->f42 = (u8)(a->f42 + 1);
    u32 w = a->f0c.w;
    a->f0c.w = 0x280;
    r4f_F_02084828(a);
    a->f0c.w = (u16)w;
    a->f28.s.dir = save;
}

// rom-address 0x0203f27c  (s05_b1.tsv - PROMOTED to MATCH there, do not file again)
void Act_0203f27c(Actor* a)
{
    R4f70* p = (R4f70*)&a->f70;
    Actor* o = F_0204bd80(33);
    if (o != 0) {
        F_0205031c(a, o);
        o->f30.s.x = (s16)p->h70;
        o->f34.s.y = (s16)p->h72;
        o->f38.s.h3a = 0;
        o->f74.h = 0x23a;
        o->phase = a->phase;
    }
    F_02045ac0(a);
}

// rom-address 0x0203df5c  (s4_g5.tsv owns this row - handover, not a claim)
void Act_0203df5c(Actor* a)
{
    F_02085980(a);
    if (a->f28.s.flag29 & 0x80) {
        r4f_0203dfd0(a);
        F_020859e0(a, 0);
        goto out;
    }
    r4f_F_020847f8(a);
    a->f38.s.h3a = g_020d293c[a->f28.s.flag29];
out:
    return;
}
