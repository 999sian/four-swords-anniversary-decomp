// Region A14 - cluster 0x0204138c..0x0204370c (50 functions).
//
// The block is the method set of one 0x80-byte gameplay object ("Ent") plus a few free helpers.
// Every method takes `Ent*` in r0 and touches the same field set, so the layout below is read
// straight off the block's ldr/str offsets.  Two of those offsets ALIAS and must be unions:
// +0x38 is a word counted by 0x8000 whose high half is the z-order at +0x3a, and +0x70/+0x72 are
// written both as half-words and as single bytes.
//
// Data addresses are BSS/data-pool symbols; the verifier masks every literal-pool word, so only
// the *offsets inside* the referenced tables have to be reproduced, not their contents.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Ent;

// Per-type descriptor: 0x94 bytes per entry, a word at +0x00 and a half-word at +0x0e.
struct EntDesc {
    void* inst;       // +0x00  the singleton instance of that type (compared against Ent*)
    u8   pad0[0xe];
    u16  flags;       // +0x0e  0x1091 = "cannot spawn", 0x100 = "not a valid target"
    u8   pad1[0x80];  // total 0x94: the ROM multiplies the type index by 0x94
};
EXTERN_C_DECL const EntDesc En_fxTable[];

// s8[0x14] at 0x020d346c, indexed by Ent::type.  (0x020d346f is the same array +3.)
EXTERN_C_DECL const s8 g_entOfs[0x14];
// {u16 w; u16 h;}[0x14] at 0x020d347a, indexed by Ent::type.  (0x020d3486 is the same +0xc.)
struct Size { u16 w; u16 h; };
EXTERN_C_DECL const Size g_entSize[0x14];
// u32[8] at 0x020cf9b8, indexed by Ent::follow.
EXTERN_C_DECL const u32 g_entSlots[8];
// u32[16] at 0x020d341c: the per-(anim,tile) hit-box table.
EXTERN_C_DECL const void* g_entBox[16];
// void (*)(Ent*)[6] at 0x020d34a4, indexed by Ent::state.
EXTERN_C_DECL void (*g_entState[6])(Ent*);
// s8[8] at 0x020d34c4, indexed by (room->anim & 0x70) >> 4.
EXTERN_C_DECL const s8 g_entDepth[8];
// The hit-box objects Ent::anchor points at.
EXTERN_C_DECL const u8 g_box_020d34ca[];
EXTERN_C_DECL const u8 g_box_020d34d2[];
EXTERN_C_DECL const u8 g_box_020d34da[];
EXTERN_C_DECL const u8 g_box_020d34e2[];
// u16[2] at 0x0212c660/0x0212c662 (base symbol 0x0212c648): the scroll origin.
EXTERN_C_DECL const u16 g_scroll[2];
// u16 frame cursor at 0x0212c5bc; the room-map cell index is (this & 7).
EXTERN_C_DECL u16 g_entTick;
// u16[8] at 0x0212c584, indexed by Ent::type.
EXTERN_C_DECL const u16 g_entFlags[8];
// u16[3] at 0x0212c574 - the hardware window every state function writes.
EXTERN_C_DECL u16 g_win[3];
// 0x02042044 walks a list through these two.
EXTERN_C_DECL u8 g_lists[];   // 0x0212c6b0, +0x14 is the head
EXTERN_C_DECL u8 g_listsEnd;  // 0x0212c6c0, the sentinel

// The object.  Every offset is the one the block's ldr/str actually uses.
struct Ent {
    u8   pad00[0x0a];
    u8   type;      // +0x0a  index into g_entSize / g_entOfs / g_entFlags
    u8   follow;    // +0x0b  index into g_entSlots; non-zero also means "snap to the room"
    s32  facing;    // +0x0c  0x100 = right
    u8   pad10[1];
    u8   flags11;   // +0x11
    u8   pad12[2];
    u8   state;     // +0x14  index into g_entState
    u8   sub;       // +0x15
    u8   pad16[1];
    u8   timer;     // +0x17  countdown
    u8   pad18[4];
    // +0x1c: the ROM rewrites three separate bit runs of this word.
    u32 attr;      // +0x1c  the ROM reads/writes bits 8..9 with the rotate-pair form
    u8   pad20[9];
    u8   anim;      // +0x29  low bits pick the animation row
    u8   tile;      // +0x2a  8x8 tile index
    u8   tileAlt;   // +0x2b  the "partner" tile
    u8   pad2c[2];
    u8   flags2e;   // +0x2e
    u8   pad2f[3];
    s16  x;         // +0x32
    u16  halfw;     // +0x34
    s16  y;         // +0x36
    // +0x38 counts by 0x8000; +0x3a is the z-order, i.e. the high half of that same word.
    union { u32 spin; struct { u16 spinLo; s16 depth; } h; } v38;
    u8   flags3c;   // +0x3c  bit 7 = "animation overridden by the parent"
    u8   copy3d;    // +0x3d  copied from the room when the room's flags41 is 0xff
    u8   pad3e[3];
    u8   flags41;   // +0x41
    u8   pad42[3];
    u8   flags45;   // +0x45
    u8   pad46[2];
    void* anchor;   // +0x48  the 6-byte hit box {pad,pad,x0,y0,x1,y1}
    u8   pad4c[4];
    u16  layer;     // +0x50
    u8   pad52[2];
    Ent*  room;     // +0x54  the room / level object
    Ent*  prev;     // +0x58  the entity this one is attached to
    u8   pad5c[2];
    u8   blend;     // +0x5e
    u8   pad5f[5];
    Ent*  next;     // +0x64
    u8   pad68[6];
    u16  life;      // +0x6e
    u8   pad70[0];
    u16  w;         // +0x70  drawn width
    u16  h;         // +0x72  drawn height
    u8   flags74;   // +0x74
    u8   which;     // +0x75  the partner slot currently being animated
    u8   slot;      // +0x76  the partner slot being requested
    u8   cooldown;  // +0x77
    // +0x78 is a half-word counter, unlike the bytes around it.  For a spinner the two words
    // at +0x78/+0x7c are its two orbiting partners; for a plain entity the same bytes are the
    // room-map occupancy nibbles, so cast where a pointer is meant.
    u16  hold;      // +0x78
    u8   pad7a[3];
    u8   flags7d;   // +0x7d  on the room object: 0 = the room is settled, 1 = still moving
    u8   flags7f;   // +0x7f
};
