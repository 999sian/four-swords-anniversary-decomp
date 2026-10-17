// Slice R5 - band 0x02050200-0x02050390 (arm9), the first functions of my range.
//
// Record layout, and the offset probe that pins it, live in r5_common.h.
#include "r5_common.h"

// u8[0x94 stride] at 0x0212cebd, indexed by Obj::type.  The stride is load-bearing: the ROM
// computes it with `smulbb r3, r1` against a `mov r1, #0x94`, so the table is an array of
// 0x94-byte records, not a flat byte array.  Declared `T[]`, NOT `T*` (a pointer declaration
// compiles to an extra load).



// 0x02050354 IS NOT MINE TO CLAIM.  Its row lives in docs/decomp/regiona7b.tsv, and
// docs/PROMOTION_POLICY.md forbids a second row for an address a peer holds.  So this
// deliberately carries NO `// rom:` directive: leaving one here would make carve.py from-src
// and the claim index see two claims on one address, which is the failure
// tools/orphans.py exists to catch, in the direction the brief calls out.
//
// The body is kept because it is the best spelling I measured for that address and the owner
// should have it: 48 bytes against the ROM's 60, where regiona7b's row reports 52.  The
// difference is that this has NO early return at all - the store is simply guarded:
//     if (m < 3) other->blend = (b & ~3u) | ((m + 1) & 3);
// Their note argues goto-to-shared-exit cannot work there because `pophs {r4,pc}` is a
// conditional pop of the frame rather than a branch past the body, so "there is nothing to
// branch to".  That is sound about goto and does not show the axis is exhausted; deleting the
// early return sidesteps the question, and it is a different axis from the seventeen variants
// they swept.  I am reporting the byte count as a measurement, not claiming it is closer.
void r5_try_02050354(Obj* self, Obj* other)
{
    r5_entRecalcBox(self);
    u32 b = other->blend;
    u32 m = (b << 30) >> 30;
    if (m < 3)
        other->blend = (b & ~3u) | ((m + 1) & 3);
}
