// Slice 1 (0x02020FBC-0x0202A128), part 1: the Ent damage/counter arithmetic and hit resolution.
// This unit is the carved extent 0x02024E9C-0x020250C4; the rest of the handler family lives in
// src/regions/w7_s1_ai_x.cpp.
//
// The block 0x020241E0-0x020254C8 is a family of small two-argument handlers that all take a pair
// of entities and move the same two counters, +0x3D and +0x42, between them.  +0x46 is a signed
// scale byte; the +/-16 and /4 idioms below are the two ways this code turns it into a magnitude.
//
// Both idioms split on bit 7 of the RAW byte, not on a sign test of the cast value, and both arms
// are if-converted rather than branched.  That is only reachable with the `(s8)v` spelling and a
// `v & 0x80` condition - `(s8)v < 0` compiles to a `cmp` plus an MI-predicated `rsb` instead.
#include "s1_ent.h"

// The scale-to-size step shared by 0x02024F04 / 0x02024F6C / 0x02024FDC (and 0x02025CE8):
// ((s8)v + (s8)v/4), negated on the non-negative side.  The condition is a bit test on the RAW
// byte, not a comparison of the cast value, or mwcc emits `cmp`/`rsbmi` instead of `tst`/`rsbeq`.
// `static inline` (not plain `static`) so it is inlined and the byte stays in one register.
static inline u8 scale_of(u8 raw)
{
    return (u8)(raw & 0x80 ? (s8)raw + (s8)raw / 4 : -((s8)raw + (s8)raw / 4));
}

// The midpoint spawn (0x02024AB0), called by all the 0x02024Fxx handlers.
void Ent_SpawnMid(Ent* a, Ent* b);

// rom: 0x02024e9c Ent_Rehit
s32 Ent_Rehit(Ent* a, Ent* b)
{
    Ent* self;
    Ent* other;

    if (a->f08 == 6 && a->f09 == 0) {
        a->f3c = (u8)(a->f3c & 0x7F);
        self = a;
        other = g_entslot[b->kind].ent;
    } else {
        b->f3c = (u8)(b->f3c & 0x7F);
        self = b;
        other = g_entslot[a->kind].ent;
    }
    func_0205784c(self, other);
    return 2;
}

// rom: 0x02024f04 Ent_ScalePair
s32 Ent_ScalePair(Ent* a, Ent* b)
{
    a->f3d = scale_of(b->f46);
    b->f3d = scale_of(a->f46);
    Ent_SpawnMid(a, b);
    return 1;
}

// rom: 0x02024f6c Ent_ScalePairCopyB
s32 Ent_ScalePairCopyB(Ent* a, Ent* b)
{
    a->f42 = b->f46;
    a->f3d = scale_of(b->f46);
    b->f3d = scale_of(a->f46);
    Ent_SpawnMid(a, b);
    return 1;
}

// rom: 0x02024fdc Ent_ScalePairCopyA
s32 Ent_ScalePairCopyA(Ent* a, Ent* b)
{
    b->f42 = a->f46;
    b->f3d = scale_of(a->f46);
    a->f3d = scale_of(b->f46);
    Ent_SpawnMid(a, b);
    return 1;
}

// rom: 0x0202504c Ent_ScalePairCopyTwice
s32 Ent_ScalePairCopyTwice(Ent* a, Ent* b)
{
    a->f42 = b->f46;
    a->f3d = scale_of(b->f46);
    b->f42 = a->f46;
    b->f3d = scale_of(a->f46);
    Ent_SpawnMid(a, b);
    return 1;
}
