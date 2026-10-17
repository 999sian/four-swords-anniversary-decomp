// DONOR FILE - this file files NO rows, and every address in it is owned by another tsv.
//
// Kept deliberately: it holds the only body in existence for 0x0203c570, which is still open
// with one NEAR row in s4_g4.tsv.  The measurements behind it are in
// ~/k4scratch/r4b/r4_band_a.tsv.handover.
//
// Byte-exact bodies that used to be here have been REMOVED once their owners verified, because an
// integrator carving from `// rom:` lines would otherwise carve a second copy:
//   0x0203c25c / 0x0203c84c  ->  MATCH in docs/decomp/s4_a.tsv,  src/regions/w7_s4_a_x.cpp
//   0x0203c514              ->  MATCH in docs/decomp/r4_fresh.tsv, src/regions/r4_fresh.cpp
//   0x0203c36c / 0x0203c3ac  ->  MATCH in docs/decomp/s4_g3.tsv, src/regions/s4_g3.cpp
//
// See docs/PROMOTION_POLICY.md - a second row on a claimed address is silently stripped, and
// deleting or promoting a row away orphans the address just as effectively.

// Band A of slice 0x02030000-0x02040000 (R4).
//
// The record these functions operate on is the 0x94-byte `Actor` recovered in
// docs/decomp/a12_actor.md and declared in src/regions/a13_actor.h; that header is shared and
// is included, not copied, so this band and the a13 bands agree on every field offset by
// construction.  Only the callees this band needs are declared here, under the r4a_ prefix, so
// nothing in this file can collide with a neighbouring band.
//
// See docs/CODegen.md for the codegen findings the sources are written against.
#include "a13_actor.h"

EXTERN_C_DECL u32   r4a_F_02083d4c(u32 v, u32 flag);// 0x02083D4C  thumb
EXTERN_C_DECL void  r4a_F_0203c798(Actor* self);   // 0x0203C798, gap function
EXTERN_C_DECL s16   r4a_tab_020d22e0[];           // 0x020D22E0, 4 entries

// The 0x0212C648 head record: only the two halfwords at +0x18 / +0x1A are read here.
struct R4aHub { u8 pad[0x18]; u16 x, y; };
// The eight halfwords at +0x70 .. +0x7F that 0x0203C570 reads and writes.  a13_actor.h models
// each four-byte slot as a union of several views; this function needs all eight as halfwords,
// so the band states them once.
struct R4aTail { u16 h70, h72, h74, h76, tx, ty, w7c, w7e; };

// rom: 0x0203c570
u32 r4a_0203c570(Actor* a)
{
    R4aHub* g = (R4aHub*)g_0212c648;
    s32 t = ((a->f30.s.x - (s32)g->x) >> 4) << 6;
    t |= (a->f34.s.y - (s32)g->y) >> 4;
    u16 v = (u16)((s32)(s16)r4a_tab_020d22e0[(F_0208455c() >> 5) & 3] + (u16)t);
    if (r4a_F_02083d4c(v, 0x4000) != 0)
        goto fail;
    if (r4a_F_02083d4c(v, 0x8000) != 0)
        goto fail;
    u16 px = (u16)(((v >> 6) & 0xf) + 8 + g->x);
    u16 py = (u16)(((v & 0xfc0) >> 2) + 8 + g->y);
    R4aTail* q = (R4aTail*)&a->f70;
    if (q->w7c == 0 && q->w7e == 0) {
        q->h70 = px;
        q->h72 = py;
        return 1;
    }
    if (q->w7c >= (u16)(px - q->tx) && q->w7e >= (u16)(py - q->ty)) {
        q->h70 = px;
        q->h72 = py;
        return 1;
    }
    return 0;
fail:
    r4a_F_0203c798(a);
    return 0;
}
