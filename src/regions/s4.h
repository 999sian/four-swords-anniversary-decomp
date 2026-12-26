// Shared declarations for the slice-4 entity cluster (ARM9 0x02037cb4-0x0203e950).
//
// The struct is deliberately byte-granular, one named u8 per offset: the block pokes the same
// base pointer at the same offsets with byte, halfword AND word widths in different functions
// (e.g. +0x28 is loaded as a word in one routine while +0x29 is a flag byte in the next), so
// giving the fields natural types inserts padding and shifts every later offset.  Wide
// accesses go through B()/H()/W() at a fixed offset.  See docs/decomp/s4_ent.md.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile u8 vu8;
typedef volatile s16 vs16;
typedef volatile u16 vu16;
typedef volatile s32 vs32;

// All three are VOLATILE-qualified, so every access through them is already pinned against
// mwcc's store scheduling.  The named u8 fields of S4Ent are not: routing a byte store through
// B() rather than `e->fXX` is a real codegen difference, and is what several functions in this
// slice depend on (see docs/decomp/s4_ent.md 3.9).
#define B(e, off) (*(vu8 *) ((u8 *) (e) + (off)))
#define H(e, off) (*(vs16 *) ((u8 *) (e) + (off)))
#define W(e, off) (*(vs32 *) ((u8 *) (e) + (off)))

struct S4Ent {
    u8 f00;         // +0x00
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;         // +0x0b  owner / character id, compared as a byte
    u8 f0c;         // +0x0c  word in some routines
    u8 f0d;
    u8 f0e;
    u8 f0f;
    u8 f10;         // +0x10  word
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;         // +0x14  action / next state (the most written byte in the block)
    u8 f15;         // +0x15
    u8 f16;
    u8 f17;         // +0x17  phase timer, decremented all over the cluster
    u8 f18;         // +0x18  also read as a halfword elsewhere
    u8 f19;
    u8 f1a;         // +0x1a  halfword
    u8 f1b;
    u8 f1c;         // +0x1c  ctrl word: |0x40004000 / &~3
    u8 f1d;
    u8 f1e;
    u8 f1f;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
    u8 f28;         // +0x28  word in some routines
    u8 f29;         // +0x29  flag byte: bit 7 and bit 0 are tested
    u8 f2a;         // +0x2a
    u8 f2b;         // +0x2b
    u8 f2c;         // +0x2c  halfword
    u8 f2d;
    u8 f2e;         // +0x2e
    u8 f2f;
    u8 f30;
    u8 f31;
    u8 f32;         // +0x32  x, read back signed
    u8 f33;
    u8 f34;         // +0x34
    u8 f35;
    u8 f36;         // +0x36  y, read back signed
    u8 f37;
    u8 f38;
    u8 f39;
    u8 f3a;         // +0x3a  halfword store of a byte value (three identical functions)
    u8 f3b;
    u8 f3c;         // +0x3c
    u8 f3d;         // +0x3d
    u8 f3e;         // +0x3e
    u8 f3f;         // +0x3f
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;         // +0x43  the "already handled this frame" guard byte
    u8 f44;
    u8 f45;         // +0x45  parent selector, 0 = no parent
    u8 f46;         // +0x46
    u8 f47;
    u8 f48;         // +0x48  word
    u8 f49;
    u8 f4a;
    u8 f4b;
    u8 f4c;         // +0x4c  word
    u8 f4d;
    u8 f4e;
    u8 f4f;
    u8 f50;         // +0x50  halfword
    u8 f51;
    u8 f52;         // +0x52  index into a word table
    u8 f53;
    u8 f54;         // +0x54  low byte of the S4Ent* parent pointer
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;         // +0x58  word
    u8 f59;
    u8 f5a;
    u8 f5b;
    u8 f5c;         // +0x5c  halfword
    u8 f5d;
    u8 f5e;         // +0x5e
    u8 f5f;
    u8 f60;         // +0x60  word
    u8 f61;
    u8 f62;
    u8 f63;
    u8 f64;         // +0x64  word
    u8 f65;
    u8 f66;
    u8 f67;
    u8 f68;         // +0x68
    u8 f69;         // +0x69
    u8 f6a;         // +0x6a
    u8 f6b;         // +0x6b
    u8 f6c;         // +0x6c  halfword
    u8 f6d;
    u8 f6e;         // +0x6e  halfword
    u8 f6f;
    u8 f70;         // +0x70  word, and the low byte of the 16-bit value 0x3c
    u8 f71;         // +0x71
    u8 f72;         // +0x72
    u8 f73;         // +0x73
    u8 f74;         // +0x74  halfword
    u8 f75;
    u8 f76;         // +0x76  halfword
    u8 f77;
    u8 f78;         // +0x78  halfword
    u8 f79;
    u8 f7a;         // +0x7a  halfword
    u8 f7b;
    u8 f7c;         // +0x7c  halfword / byte
    u8 f7d;         // +0x7d
    u8 f7e;         // +0x7e  halfword
    u8 f7f;
};

// S4Ent as the enemy that chases the players inside its territory and walks home when they leave
// (Ent_pick_target and the functions around it in s4_g3.cpp).
struct S4Chaser {
    u8 pad00[0x10];
    s32 riseSpeed;      // +0x10  16.16 pixels a frame, set when it hops
    u8 state;           // +0x14  CHASER_*
    u8 pad15[0x14];
    u8 animEvent;       // +0x29  CHASER_ANIM_*, from the animation's current frame
    u8 facing;          // +0x2a  quarter turns: direction >> 3
    u8 direction;       // +0x2b  0-31, a full turn
    u8 pad2c[6];
    s16 x;              // +0x32
    u16 subY;           // +0x34
    s16 y;              // +0x36
    u8 pad38[4];
    u8 hitFlags;        // +0x3c  bit 7 is set only while it's awake
    u8 pad3d[0x13];
    u16 layer;          // +0x50  map layer flags
    u8 pad52[6];
    s32 target;         // +0x58  the player being chased (S4Ent*)
    u8 pad5c[0x14];
    u8 f70;
    u8 goingHome;       // +0x71  0 while chasing; bit 7: arrived
    u8 detour;          // +0x72  DETOUR_*: the way home around an obstacle
    u8 detourDirection; // +0x73  direction it was blocked in
    s16 homeX;          // +0x74
    s16 homeY;          // +0x76
    u16 territoryX;     // +0x78
    u16 territoryY;     // +0x7a
    u16 territoryWidth;  // +0x7c
    u16 territoryHeight; // +0x7e
};
#define CHASER(e) ((S4Chaser *) (e))

// S4Chaser.state: a statue that wakes up, hops after the players and turns back into a statue at home
enum {
    CHASER_WAITING = 2,     // a statue, until a player enters its territory
    CHASER_WAKING = 3,
    CHASER_CHASING = 4,     // also hopping home
    CHASER_SETTLING = 5,    // home: hops on the spot until it faces down
    CHASER_PETRIFYING = 6
};

// S4Chaser.animEvent
enum {
    CHASER_ANIM_JUMP = 1,
    CHASER_ANIM_AIRBORNE = 2,
    CHASER_ANIM_EVENT = 7,      // mask of the two above
    CHASER_ANIM_DONE = 0x80
};

enum {
    CHASER_TILE_AIRBORNE = 4,   // + facing; the tiles on the ground are 0 + facing
    CHASER_TILE_PETRIFY = 14,
    CHASER_JUMP_SPEED = 0x11800,
    CHASER_GRAVITY = 0x1c00,
    CHASER_AWAKE = 0x80,        // hitFlags
    CHASER_PLAYER_SEEN = 0xff,  // goingHome, while settling: a player is in the territory again
    SFX_CHASER_JUMP = 0x5d,
    SFX_CHASER_LAND = 0x5e
};

#define Obj_Fall L_020856cc     // (entity, gravity): 0 once it's on the ground

// S4Chaser.detour
enum {
    DETOUR_BLOCKED = 0x01,       // couldn't move
    DETOUR_BLOCKED_AGAIN = 0x02, // couldn't move during the detour either
    DETOUR_LAST_STEP = 0x08,     // the countdown is a bit shifted right on each call, down to here
    DETOUR_TURN_BACK = 0x10,     // time to try the blocked direction again
    DETOUR_SHORT = 0x20,
    DETOUR_LONG = 0x40,
    DETOUR_COUNTDOWN = 0x70,
    DETOUR_ACTIVE = 0x80
};
enum { DIRECTION_QUARTER = 8, DIRECTION_HALF = 0x10, DIRECTION_QUARTERS = 0x18 };

// The players' 0x94-byte records in En_table; En_fxTable is the same table from its actor pointers.
struct S4PlayerRecord { u8 pad[0x28]; S4Ent* actor; u8 tail[0x68]; };
struct S4PlayerActor { S4Ent* actor; u8 tail[0x90]; };
enum { S4_MAX_PLAYERS = 4 };

// S4Ent viewed as a Wizzrobe (enemies 0x14/0x15 in s4_g4.cpp) or one of the player actors it targets.
struct S4Wizzrobe {
    u8          pad00[0x0a];
    u8          playerSlot;     // +0x0a  player index (0..3) on a player actor
    u8          pad0b[0x20];
    u8          direction;      // +0x2b  32-step angle (0..31; multiples of 8 are cardinal)
    u8          pad2c[0x19];
    u8          health;         // +0x45  current HP (0 = KO'd)
    u8          pad46[0x12];
    S4Wizzrobe* target;         // +0x58  player actor currently targeted
};

// 4x8 rank table at data_020d2400 indexed by [playerCount - 1][Rand32() & 7], selecting a
// sorted-by-HP player rank (0 = lowest HP .. 3 = highest HP), weighted toward the weakest player:
//   1p: {0,0,0,0,0,0,0,0}   2p: {0,0,0,0,0,1,1,1}
//   3p: {0,0,0,0,1,1,1,2}   4p: {0,0,0,0,1,1,2,3}
#define gWizzrobeTargetWeights  ((u8 (*)[8]) data_020d2400)
#define gPlayerCount            (data_0212c7c8[0])  // active player count (1..4)
#define gPlayerHeldKeys         data_0212c584       // per-player held button bits (u16[4])

#define Wizzrobe_ChooseTarget     func_0203ca40
#define Players_PickRandomAlive() ((S4Wizzrobe*) Layout_FindNext())
#define Actor_AngleTo(from, to)   Ent_InheritDir((S4Ent*) (from), (S4Ent*) (to))
#define Game_IsWireless           _Z11Game_IsBusyv  // nonzero in wireless multiplayer; 0 in single-player

enum {
    WIZZROBE_WEIGHT_MASK   = 7,      // 8 entries per row of gWizzrobeTargetWeights
    KEY_READING            = 0x1000, // gPlayerHeldKeys bit: player has a message box open
    DIRECTION_HALF_QUARTER = 4       // +45 deg offset before masking with DIRECTION_QUARTERS (0x18)
};

// Wizzrobe cardinal teleport offset table (data_020d2420, .rodata) seen as const s16[].
namespace s4w { extern "C" const s16 data_020d2420[]; }

#define PARENT(e) ((S4Ent *) W(e, 0x54))

// 0x020cf9b8 - word table indexed by (f71 + 2) in the early functions of the block.
extern u32 g_s4_020cf9b8[];

extern "C" {
// Shared out-of-line helpers; all reached with blx (they are Thumb callees).
void s4_common_2085980(S4Ent* e);   // 0x02085980: reads [r0,#0x28]; callers pass their entity
void s4_common_2084f54();
void s4_common_2089524();
void s4_common_20849f4(S4Ent* e, void* tbl);
void s4_common_20859e0(S4Ent* e, s32 a);   // 0x020859e0: overwrites r2 before use; two arguments
void s4_common_208455c();
void s4_common_2084a7c(void* a);
void s4_common_2084ac8(s32 a);
void s4_common_205031c(S4Ent* e);
}
