// Slice 05 - region 0x0203e950..0x02046130 (arm9).
//
// The low half of this range is the method set of ONE 0x80-byte gameplay object.  It is the same
// object the A14 cluster (src/regions/a14_ent.h, 0x0204138c..0x0204370c) drives: +0x14 is the
// state index, +0x17 the countdown, +0x0c the facing, +0x2a/+0x2b the animation row / gfx tile
// pair, +0x54 the room and +0x58 the object this one is attached to.  A14's header is *not*
// included: that file belongs to another agent and disagrees on the meaning of a few offsets,
// so the layout here is read straight off this range's ldr/str offsets and kept independent.
//
// Offsets that are genuinely dual-purpose -- written as a byte in one function and as a half-word
// or a word in another -- are declared as byte arrays and cast at the point of use.  Do NOT
// "tidy" those into typed fields: the cast is what the ROM's codegen depends on.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Obj;

// The 6-byte hit box every object points at through +0x48.  Only +1 (a signed y nudge) and the
// pair at +4 are read by this range.
struct Box { u8 pad0; s8 dy; u8 pad1[2]; s16 x0, y0; };

// +0x1c: the low two bits are a 2-bit field.  Reading and writing it through a bitfield is what
// produces the ROM's `lsl #30 / lsr #30` pair (see 0x0203ed44); the `(attr & 3) ^ 1` spelling
// collapses to a single `and` and is one word short.
struct Attr { u32 f : 2; u32 rest : 30; };

// ---------------------------------------------------------------------------
// A WARNING THAT APPLIES TO EVERY FIELD NAME IN `Obj` BELOW, and it is the
// defect class that has now bitten this struct twice, found independently by
// band b2 (at +0x7e) and band b1 (at +0x43).
//
// Some field NAMES here are *nominal offset* labels and are one byte past where
// the field actually lands, because an earlier pad byte in the same run already
// occupies the nominal offset.  The LAYOUT is correct and is not being changed -
// it is what five band sources compile against and what the ROM needs.  Only the
// labels lie, and the symptom is a ONE-BIT displacement error that the gate
// reports as a near-miss with no visible cause.
//
// A per-field compile-time probe CANNOT catch this: the struct is
// self-consistent, so the probe reads the header back to itself and passes.  A
// probe is also worthless unless it has been shown to fail - use the array-bound
// form `typedef char k[(OFF(f)==n)?1:-1]`, never a division inside an `enum`,
// and run one negative control before believing a pass.  What actually settles
// a label is the ROM's own displacement immediates, unmasked.
// ---------------------------------------------------------------------------

// s8[] at 0x020d2a9c: the four per-(animation row) hit-box offsets, indexed by row * 4.
EXTERN_C_DECL const s8 g_boxofs_020d2a9c[];
// u16[] at 0x0212c648: the scroll origin.  [12] is the x origin, [13] the y origin.
EXTERN_C_DECL const u16 g_scroll_0212c648[];
// u16[] at 0x020cf91c, indexed by (tile >> 3): a per-row cell stride / size.
EXTERN_C_DECL const u16 g_rowscale_020cf91c[];
// u8 at 0x0212c7c8: how many objects are live.
EXTERN_C_DECL u8 g_count_0212c7c8;

struct Obj {
    u8   pad00[0x0a];
    u8   type;      // +0x0a  object type index
    u8   pad0b;
    s32  facing;    // +0x0c  0x100 = facing right
    u32  attr10;    // +0x10  a per-state constant (0x12000, 0x18000, ...)
    u8   state;     // +0x14  index into the state dispatch
    u8   pad15[2];
    u8   timer;     // +0x17  countdown
    u8   pad18[4];
    u32  attr;      // +0x1c  control word; see struct Attr
    u8   pad20[9];
    u8   anim;      // +0x29
    u8   row;       // +0x2a  low bits pick the animation row
    u8   tile;      // +0x2b  the 8x8 gfx tile index
    u8   pad2c[2];
    u8   pal;       // +0x2e
    u8   pad2f[3];
    s16  x;         // +0x32
    u16  halfw;     // +0x34
    s16  y;         // +0x36
    u8   pad38[2];
    s16  depth;     // +0x3a  the z-order
    u8   flags3c;   // +0x3c
    u8   copy3d;    // +0x3d
    u8   pad3e;
    u8   kind;      // +0x3f  the sub-kind; 6 means "no target"
    u8   pad40;
    u8   flags41;   // +0x41
    // Same trap as the +0x7d tail below, and found by band b1: there is ONE MORE BYTE here than
    // the names assume.  `pad42b` occupies +0x42, so `dir42` lands at +0x43, `pad44` at +0x45 and
    // `flags45` at +0x46.  Measured, not arithmetic: a compile-time probe with the array-bound
    // form and a negative control that fires.  Use `dir42` for +0x43 and `flags45` for +0x46.
    u8   pad42b;    // +0x42
    s8   dir42;     // nominally +0x42, REALLY +0x43  walks between 0 and 1
    u8   pad43;     // +0x44
    u8   pad44;     // +0x45
    u8   flags45;   // nominally +0x45, REALLY +0x46
    u8   pad46[1];  // +0x47
    void* anchor;   // +0x48  the hit box, see struct Box
    // +0x4c is a POINTER, not four pad bytes.  The ROM only ever reaches it with a word `ldr`
    // (never ldrb/ldrh) in every function of this range, and b3 measured the same for the
    // sibling header a14_ent.h, where the `u8 pad4c[4]` spelling cost it several words before
    // they found it.  A load-width question is independent of the offset question: a probe
    // verifies WHERE a field is and says nothing about WHAT it is, and a wrong type shows up as
    // a wrong load width rather than a wrong displacement, so it never reads as a layout bug.
    // Same four bytes as before, so every offset in the struct is unchanged.
    Obj*  linkObj;  // +0x4c  (not `link`: that name collides in a TU that declares its own)
    u16  layer;     // +0x50  the map layer this object tests against
    u8   pad52[2];
    Obj*  room;     // +0x54
    Obj*  prev;     // +0x58  the object this one is attached to
    u8   pad5c[2];
    u8   blend;     // +0x5e
    u8   pad5f[5];
    Obj*  next;     // +0x64
    u8   pad68[6];
    u16  life;      // +0x6e
    // +0x70..+0x7f are read at three different widths across the range (byte counter, drawn
    // w/h half-words, and the two partner words at +0x78/+0x7c).  Bytes + casts, deliberately.
    u8   at70[2];   // +0x70  a per-object byte counter
    u8   at72[2];   // +0x72  drawn width / height
    u8   at74[2];   // +0x74
    u8   at76[2];   // +0x76  the partner slot
    u8   at78[4];   // +0x78  two partner words for a spinner, occupancy nibbles otherwise
    u8   at7c[2];   // +0x7c
    // NAMING CONVENTION FOR THIS TAIL, and it is a trap.  The three names below are *nominal
    // offset* labels and they are one byte short of where the fields actually land, because
    // `at7c[2]` already covers +0x7c AND +0x7d.  So `flags7d` is really at +0x7e, `pad7e` at
    // +0x7f, `flags7f` at +0x80, and `sizeof(Obj)` is 0x84 -- mwcc pads the tail to 4-byte
    // alignment, since the last member is a `u8` at +0x80.  (b2 first reported 0x81, which was
    // arithmetic done on paper and labelled as measured; 0x84 is the measured value.)  All 34
    // field offsets are correct and individually confirmed.
    //
    // The LAYOUT is deliberately NOT changed: four other band sources compile against these exact
    // offsets and it is the layout the ROM needs.  Only the labels were wrong.  The tell was
    // `sizeof` disagreeing with the last member while every field-offset probe passed -- the
    // struct is self-consistent, so a probe that checks it against *itself* cannot catch this;
    // only reading the *name* against the layout, or against the ROM's own displacements, can.
    // A name that restates an offset is a claim, and it has to be checked against both.
    //
    // Concretely: the half-word the ROM keeps at +0x7e is `((u16*)&o->flags7d)`, and
    // `&o->pad7e` for a +0x7e access is a one-bit displacement error (e1d407be vs e1d407bf).
    u8   flags7d;   // really +0x7e
    u8   pad7e;     // really +0x7f
    u8   flags7f;   // really +0x80
};
