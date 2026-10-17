//
// DONOR FILE - files NO rows, and every address below is owned by another tsv.  Kept only
// because it holds the only bodies in existence for addresses that are still open with one
// NEAR row each.  An integrator must NOT carve from these `// rom:` directives: the owners
// are Slice02/Slice12/Slice04/Slice05, and the corresponding docs/decomp/*.tsv rows already
// describe each address.  Safe to delete once the owners adopt or close the bodies.
// Band C of slice 0x02030000-0x02040000 (R4).
//
// The record these functions operate on is the 0x94-byte `Actor` recovered in
// docs/decomp/a12_actor.md and declared in src/regions/a13_actor.h; that header is shared and
// is included, not copied, so this band and the a13 bands agree on every field offset by
// construction.  Callees this band needs that the shared header does not declare are declared
// here under the r4c_ prefix, so nothing in this file can collide with a neighbouring band.
//
// See docs/CODegen.md for the codegen findings the sources are written against.
#include "a13_actor.h"

// Callees outside the shared header's set.
EXTERN_C_DECL void r4c_020325f8(Actor* self);
EXTERN_C_DECL s8  r4c_020d0ab2[];                    // 0x020D0AB2, pairs of s8

// rom: 0x02032328
void Act_02032328(Actor* a)
{
    u32 idx = a->f70.s.b72 * 2;
    a->f74.xy.x = a->parent->f30.s.x + r4c_020d0ab2[idx];
    a->f74.xy.y = a->parent->f34.s.y + r4c_020d0ab2[idx + 1];
    a->f18 = 0;
    a->f0c.w = 0x300;
    a->f10 = 0x30000;
    F_020859e0(a, 11);
}

// rom: 0x02031b04
void Act_02031b04(Actor* a)
{
    F_02085980(a);
    F_0204fd40(a);
    if (a->f17 != 0) {
        a->f17--;
    } else {
        a->f17 = 0;
        a->f14 = 10;
    }
    r4c_020325f8(a);
}
