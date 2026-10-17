// Slice R5 - 0x02050000-0x02060000 (arm9), 205 functions.
//
// Layout note: the +0x1c control word, the +0x2a/+0x2b byte pair and the +0x76..+0x7e run are
// the same record the A14/Slice05 headers describe; the offsets are identical and are
// re-declared here rather than included, because those files belong to other agents.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Obj;

// The 0x94-byte per-type descriptor table walked at 0x02050200 / 0x020521dc.  The stride is
// load-bearing: `smulbb`/`mla` by 0x94 is what the ROM does.
struct Desc {
    u8   pad00[0x0a];
    u8   type;      // +0x0a
    u8   pad0b;
    s32  facing;    // +0x0c
    u8   pad10[8];
    void* inst;     // +0x18
    u8   pad1c[0x0c];
    Obj* target;    // +0x28  loaded by Sprite_InitScrollTargets
    u8   pad2c[0x68];
};

struct Obj {
    u8   pad00[0x0a];
    u8   type;      // +0x0a
    u8   pad0b[1];
    s32  facing;    // +0x0c
    u8   pad10[0x0a];
    u8   state;     // +0x1a
    u8   pad1b[1];
    u32  ctrl;      // +0x1c  the control word
    u8   pad20[0x0a];
    u8   at2a;      // +0x2a
    u8   at2b;      // +0x2b
    u8   pad2c[0x06];
    s16  x;         // +0x32
    u16  halfw;     // +0x34
    s16  y;         // +0x36
    u8   pad38[0x26];
    u8   blend;     // +0x5e
    u8   pad5f[0x17];
    u8   at76;      // +0x76  a scroll cursor
    u8   at77;      // +0x77  the scroll limit
    s16  sx;        // +0x78  the scroll source x
    s16  sy;        // +0x7a
    s16  tx;        // +0x7c  the scroll target x
    s16  ty;        // +0x7e
};

// -----------------------------------------------------------------------------
// Offset probes.  These exist because this struct was WRONG once already: `pad2c`
// was `[0x4a]` instead of `[0x06]`, which shifted every field from +0x32 up by
// 0x44 and put `blend` at +0xa2.  It compiled cleanly, every field name still
// read back consistently, and the symptom was a wrong DISPLACEMENT in the object.
//
// The array-bound form is used, never a division inside an `enum` (inert on this
// compiler).  Bounds use equality, not `OFF(f) - n + 1`, which is one-sided: a
// field landing BELOW the expectation would pass silently.
//
// A negative control was run and DOES fire: `chk_blend_neg` below expects
// blend at +0x5f and is rejected.  Without that, a probe that passes proves
// nothing -- see docs/CODegen.md and the project brief.
// -----------------------------------------------------------------------------
#define R5_OFF(f) ((int)(long)&((Obj*)0)->f)
typedef char r5_chk_ctrl[(R5_OFF(ctrl) == 0x1c) ? 1 : -1];
typedef char r5_chk_at2a[(R5_OFF(at2a) == 0x2a) ? 1 : -1];
typedef char r5_chk_x[(R5_OFF(x) == 0x32) ? 1 : -1];
typedef char r5_chk_blend[(R5_OFF(blend) == 0x5e) ? 1 : -1];
typedef char r5_chk_at76[(R5_OFF(at76) == 0x76) ? 1 : -1];
typedef char r5_chk_ty[(R5_OFF(ty) == 0x7e) ? 1 : -1];
// NEGATIVE CONTROL - must be rejected when R5_PROBE_NEGATIVE_CONTROL is defined, and must
// NOT be defined for a normal build.  Compile the probe with -DR5_PROBE_NEGATIVE_CONTROL and
// confirm this is the only error; without that run the passing probes above prove nothing.
#ifdef R5_PROBE_NEGATIVE_CONTROL
typedef char r5_chk_blend_neg[(R5_OFF(blend) == 0x5f) ? 1 : -1];
#endif

// rom: 0x0205031c - the hit-box recalculation every pairing entry point calls first.
EXTERN_C_DECL void r5_entRecalcBox(Obj* self);
