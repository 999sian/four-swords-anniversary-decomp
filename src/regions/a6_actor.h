// Shared declarations for cluster 0x02083000-0x02085b70 (src/regions/a6_actor.cpp).
//
// The block is the game's actor/collision engine.  Every record is reached through a
// pointer and its fields sit at fixed offsets, so the accesses are written as explicit
// `(T*)((u8*)p + OFF)` casts rather than named struct members: the access *width* and the
// signedness are what the ROM's instruction stream pins down, and a cast states both
// directly.  `A_*` / `HB_*` name the offsets so the code still reads as prose.
#ifndef A6_ACTOR_H
#define A6_ACTOR_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

#define EXTERN_C_DECL extern "C"

// --- actor record: the pointer every helper in the block takes as its first argument -----
#define A_SUB      0x08  // u8  actor kind
#define A_SUB2     0x09  // u8  sub-kind, indexes the per-actor handler table
#define A_FLAGS    0x0B  // u8  general flag byte
#define A_SIDE     0x14  // u8  side / facing
#define A_P15      0x15  // u8
#define A_ANIM     0x17  // u8
#define A_VELX     0x1A  // s8
#define A_P21      0x21  // u8  current animation id
#define A_P22      0x22  // u8  previous animation id
#define A_P23      0x23  // u8  animation counter
#define A_P24      0x24  // u32 pointer to the 4-byte animation descriptor
#define A_P28      0x28  // u32 packed state word
#define A_P29      0x29  // u8
#define A_P2A      0x2A  // u8
#define A_P2B      0x2B  // u8  animation/hitbox selector
#define A_RESULT   0x2C  // u16 accumulated collision-result bitmap
#define A_P30      0x30  // u8
#define A_X        0x32  // u16 world x
#define A_Y        0x36  // u16 world y
#define A_P38      0x38  // u32
#define A_HEIGHT   0x3A  // s16 z offset
#define A_ACT      0x3C  // u8  active flags (bit 7 = "enabled")
#define A_P3D      0x3D  // u8
#define A_P40      0x40  // u8
#define A_P41      0x41  // u8  link-partner id
#define A_P42      0x42  // u8
#define A_P43      0x43  // u8
#define A_P44      0x44  // u8
#define A_P45      0x45  // u8  "has children" flag
#define A_HITBOX   0x48  // void* per-actor collision data
#define A_LAYER    0x50  // u16 room/layer bitfield (bit 14 = "same layer")
#define A_OWNER    0x54  // void* owning actor
#define A_P5B      0x5B  // u8
#define A_P5C      0x5C  // u16
#define A_P5E      0x5E  // u8  packed state byte
#define A_P5F      0x5F  // u8
#define A_CONTACT  0x60  // u32 contact bits
#define A_P6B      0x6B  // u8
#define A_P6C      0x6C  // u16

// --- the 0x30-byte collision block reached through Actor::hitbox --------------------------
// func_02084374 walks it as prev/next links at +0x00/+0x04; the tests read +0x3C..+0x43
// of the *node*, which is this block's +0x0C..+0x13.
#define HB_PREV    0x00  // u32
#define HB_NEXT    0x04  // u32
#define HB_OWNER   0x08  // void* the actor this block belongs to
#define HB_X       0x12  // u16
#define HB_Y       0x14  // u16
#define HB_LAYER   0x16  // u16

// --- the 0x94-byte collision-list node -------------------------------------------------------
// Actor::hitbox chains through NODE_NEXT; the list this block walks starts at 0x0212CED8 and
// its entries are 0x94 bytes apart.  +0x0D is the "in use" byte, +0x08 the owning actor.
#define NODE_PREV    0x00  // u32
#define NODE_NEXT    0x04  // u32
#define NODE_OWNER   0x08  // void*
#define NODE_INUSE   0x0D  // u8
#define NODE_ISHEAD  0x0E  // u8
#define NODE_BOX     0x30  // u8  the 0x30-byte collision block, addressed as HB_*

// --- the packed per-frame "command" record read at +0x04/+0x06 of a sub-state ----------------
#define CMD_W0    0x04  // u16
#define CMD_W1    0x06  // u16

// Accessor shorthands.  Each is a macro so the offset appears once at every use site.
#define ACT(p)    ((u8*)(p))
#define ACT8(p, o)  (*(u8*)((u8*)(p) + (o)))
#define ACT16(p, o) (*(u16*)((u8*)(p) + (o)))
#define ACT32(p, o) (*(u32*)((u8*)(p) + (o)))
#define ACTS8(p, o) (*(s8*)((u8*)(p) + (o)))
#define ACTS16(p, o) (*(s16*)((u8*)(p) + (o)))
#define ACTP(p, o)  (*(void**)((u8*)(p) + (o)))

#endif
