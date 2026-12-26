// Shared declarations for src/regions/regiona23.cpp (cluster 0x0202604c-0x0202809c).
//
// The whole run is the "message window / letterbox" subsystem.  Everything pokes these blobs:
//
//   0x0212C4A0  Disp      display-control shadow (palette bank + frame counter)
//   0x0212C4A8            an object handed to func_02029a50 during init
//   0x0212C4C8  u8        a "screen dirty" flag read by Msg_PushIndex
//   0x0212C504  u8        current message id
//   0x0212C530/544  u32   two globals zeroed by Msg_ResetAll
//   0x0212C584  u16[]     per-message flags (bit 0x400 = "window open")
//   0x0212C58C  u16[]     per-message flags (bit 0x400 = "collectable")
//   0x0212C594  u16       bit 0x3F = "cursor animation allowed"
//   0x0212C5BC  C5BC      u16 f00 | u8 f11 | u8 f14
//   0x0212C618  Main      the 0x30-byte HUD state record
//   0x0212C63C  u16[]
//   0x0212C75C  Bg        the BG / window block
//   0x0212C7C8  HP        the health record
//   0x0212C824  u8[]      per-actor attach counters
//   0x0212C82C  u8[]      per-actor HP counters
//   0x0212C830  u8[]      per-actor release counters
//   0x0212C9A8  u8[0x148]
//   0x0212CEB0  EntHead   the first 0x94-stride entity record
//   0x0212CEEC  u8[]      a 0x94-stride shadow table
//   0x0212CF44  Cf44      u8 f0F | u8 f1C
//   0x02134AA8  u8[0x40]  the 16 four-byte "slot" records
//   0x02134AD4  u8[0x10]  the 4 four-byte "group" records
//   0x021361A0  u8[]      the 8 x 0x800-byte tile map
//   0x0217D36C  Tmr       the frame timer
//   0x0217D384  u8        a bitfield flag
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// 0x0212C618 - the 0x30-byte HUD state record, zeroed by Msg_Init.
struct Main {
    u8  f00;      // +0x00  "window active"
    u8  f01;      // +0x01
    u8  dirty;    // +0x02
    union { u8 f03; u8 drawBank; };          // +0x03  tile-map bank (0/1) being drawn; the other one is on screen
    u8  f04;      // +0x04  per-bank pending bit
    u8  f05;      // +0x05  window animation phase
    u8  f06;      // +0x06
    u8  f07;      // +0x07  palette bank being shown
    u8  f08;      // +0x08  cursor row
    u8  f09;      // +0x09  bar count
    u8  f0A;      // +0x0A
    u8  f0B;      // +0x0B
    union { u8 f0C; u8 item; };              // +0x0C  this player's item icon
    u8  f0D;      // +0x0D
    union { u8 f0E; u8 itemFlag; };          // +0x0E  picks the other palette for item 7
    u8  f0F;
    u32 f10;      // +0x10  the animated rupee total
    union { u32 f14; u32 rupeeChange; };     // +0x14  the change shown above the total
    union { u32 f18; u32 rupeesGained; };    // +0x18  added up while gainTimer runs
    union { u32 f1C; u32 rupeesLost; };      // +0x1C  (negative) added up while lossTimer runs
    union { u16 f20; u16 gainTimer; };       // +0x20
    union { u16 f22; u16 lossTimer; };       // +0x22
    union { u16 f24[4]; u16 shardTimer[4]; }; // +0x24  per player, until the reward for four rupee shards
    union { u8 f2C; u8 secondItem; };        // +0x2C  the second character's, when playing alone
    union { u8 f2D; u8 secondItemFlag; };    // +0x2D
    u8  f2E;
    u8  f2F;
};

// 0x0212C7C8 - the health record.
struct HP {
    union { u8 cnt; u8 playerCount; }; // +0x00
    u8  f01;      // +0x01
    u8  f02;      // +0x02
    u8  f03;      // +0x03
    u8  pad04[4];
    union { u32 cur; u32 totalRupees; };     // +0x08  all players' together
    union { u32 deficit[4]; u32 rupees[4]; }; // +0x0C .. +0x1B, each player's (g_0212c7d4 too)
    u8  f20;      // +0x1C
    u8  f21;
    u8  f22;
    u8  f23;
    u8  pad20[4];
    union { u8 f24; u8 rupeeDoubler; };      // +0x24  not 0: rupees gained count twice, unless RUPEE_DOUBLER_OFF is set
    union { u8 rot; u8 lastPayer; };         // +0x25  who paid last for a player who had too few rupees
    u8  pad26[0x16];
    u8  f3C;      // +0x3C
    u8  pad3D[0x20];
    u8  f5D;      // +0x5D
    u8  pad5E[0x0A];
    union { u8 f68; u8 rupeeShards; }; // +0x68  the first of four, one per player
    u8  pad69[0x05];
    u8  f6E;      // +0x6E
    u8  pad6F[0x1F];
    u8  f8E;      // +0x8E
    u8  pad8F[0x14];
    u8  fA3;      // +0xA3
};

// One 0x94-stride entity record.
struct Actor {
    u8    pad00[0x0A];
    union { u8 f0A; u8 player; }; // +0x0A
    u8    pad0B[0x04];
    u8    f0F;    // +0x0F
    u8    pad10[0x0C];
    u8    f1C;    // +0x1C
    u8    pad1D[0x0B];
    Actor* body; // +0x28
    u8    pad2C[0x12];
    u8    f3E;    // +0x3E
    u8    pad3F[0x06];
    u8    f45;    // +0x45
    u8    pad46[0x1A];
};


struct Ent {
    u8    pad00[0x28];
    Actor* body;  // +0x28
    u8    pad2C[0x10];
    u8    f3C;    // +0x3C
    u8    pad3D[0x57];
};

// The head of the entity array, with the fields past the first 0x94 bytes.
struct EntHead {
    u8    pad00[0x28];
    Actor* body;  // +0x28
    u8    pad2C[0x10];
    u8    f3C;    // +0x3C
    u8    pad3D[0x66];
    u8    fA3;    // +0xA3
    u8    padA4[0x18];
    Actor* sub;   // +0xBC
    u8    padC0[0x10];
    u8    fD0;    // +0xD0
};

// The record 0x0212C53C points at.

// 0x0212C75C - the BG / window block.
struct Bg {
    u16 f00;
    u8  pad02[6];
    u32 f08;
    u16 f0C;
    u16 f0E;
    u32 f10;
    u8  pad14[0x52];
    u16 f66;
};

// 0x0212C4A0 - the display-control shadow.
struct Disp {
    u32 f00;
    u32 f04;      // a 0..47 frame counter
    union { u32 raw; struct { u32 lo : 8; u32 mode : 2; u32 hi : 22; } b; } w08;
    union { u16 raw; struct { u16 lo : 12; u16 pal : 4; } b; } w0C;
    u16 f0E;
    union { u32 raw; struct { u32 lo : 8; u32 mode : 2; u32 hi : 22; } b; } w10;
    union { u16 raw; struct { u16 lo : 12; u16 pal : 4; } b; } w14;
};

// 0x0212C5BC
struct C5BC {
    u16 f00;
    u8  pad02[0x0F];
    union { u8 f11; u8 paused; }; // +0x11
    u8  pad12[2];
    u8  f14;      // +0x14
};

// 0x0212CF44
struct Cf44 {
    u8  pad00[0x0F];
    u8  f0F;
    u8  pad10[0x0C];
    u8  f1C;
};

// 0x0217D36C - the frame timer.
struct Tmr {
    u32 f00;
    u32 f04;
    union { u32 f08; u32 player; };  // +0x08  1-based player number for the message
    u16 f0C;
    u16 pad0E;
    union { u32 f10; u32 amount; };  // +0x10  rupee amount for the message
};

enum {
    RUPEE_SHARDS_PER_REWARD = 4,
    RUPEE_SHARD_REWARD = 500,
    MSG_RUPEE_SHARDS_COMPLETE = 0x517,
    EFFECT_RUPEE_SHARDS_COMPLETE = 0x15,
    PLAYER_ITEM_FLAG = 2  // in the player record's f0F
};

enum {
    PLAYER_SLOTS = 4,
    RUPEES_MAX = 99999,         // per player
    RUPEE_CHANGE_MAX = 9999,    // shown above the total
    RUPEE_GAIN_FRAMES = 120,    // how long the change stays up
    RUPEE_LOSS_FRAMES = 60,
    RUPEE_DOUBLER_OFF = 0x80,
    SFX_RUPEES = 8,
    SFX_RUPEES_DOUBLED = 0x8f
};

// The HUD's tile map: 32 entries a row, each a tile number and how it's flipped.
enum {
    HUD_MAP_WIDTH = 32,
    TILE_FLIP_X = 0x400,
    TILE_FLIP_Y = 0x800,
    BOX_TILE_FILL = 0x0a,
    BOX_TILE_CORNER = 0x4c,     // top left
    BOX_TILE_TOP = 0x4d,
    BOX_TILE_LEFT = 0x4e
};

// What the names this file's code came with stand for.
#define gHud                    g_0212c618
#define gGameState              g_0212c7c8
#define gPlayerRupees           g_0212c7d4      // gGameState.rupees
#define Math_Abs                func_02029a44
#define Math_AddClamped         func_020260ac   // a + b, kept within 0..max
#define Players_CheckLowHealth  func_02026d6c   // warns once while anyone is at two hearts or less

extern Main     g_0212c618;
extern HP       g_0212c7c8;
extern Ent      g_ent[8];
extern EntHead  g_enthead;
extern Actor*   g_0212c53c;
extern Bg       g_0212c75c;
extern Disp     g_0212c4a0;
extern C5BC     g_0212c5bc;
extern Cf44     g_0212cf44;
extern Tmr      g_0217d36c;
extern u8       g_0212c504;
extern u16      g_0212c594;
extern u8       g_0212c4c8;
extern u8       g_0217d384;
extern u16      g_0212c584[4];
extern u16      g_0212c58c[4];
extern u16      g_0212c63c[16];
extern u8       g_0212c824[16];
extern u8       g_0212c82c[16];
extern u8       g_0212c830[16];
extern u8       g_0212c9a8[0x148];
extern u32      g_0212c530;
extern u32      g_0212c544;
extern void*    g_0212c4a8;
extern u8       g_02134aa8[0x40];
extern u8       g_02134ad4[0x10];
extern u8       g_02134ae4[1];
extern u8       g_02134ae8[1];
extern s32      g_0212c7d4[8];
extern u8       g_tiles[8 * 0x800];
extern u8       g_0212ceec[8 * 0x94];
extern void*    g_02171c84;

// read-only tables in the 0x020CF8xx window and the u16 table at 0x020CF810
extern u8  g_020cf810[0x100];
extern u8  g_020cf81c[0x20];
extern u8  g_020cf82d[0x20];
extern u8  g_020cf842[0x20];
extern u8  g_020cf85a[0x20];
extern u8  g_020cf868[0x80];
extern u8  g_020cf8d4[0x40];
extern u32 g_020dd8ec[0x20];

// --- callees (ROM addresses from dsd/arm9/symbols.txt) -----------------------------------
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);       // 0x02015B5C
EXTERN_C_DECL void Mem_Fill32(u32 v, void* dst, u32 n);                // 0x02015AE4
EXTERN_C_DECL void Mem_Fill(u32 v, void* dst, u32 n);                  // 0x02015B10
EXTERN_C_DECL void MIi_CpuClear16(u16 v, u16* p, u32 n);              // 0x02015AB0

EXTERN_C_DECL s32  func_02029a44(s32 v);                              // 0x02029A44
EXTERN_C_DECL void func_02029a50(void* p, s32 n);                     // 0x02029A50
EXTERN_C_DECL void func_02029c60(void* p, s32 a, s32 b); // 0x02029C60
EXTERN_C_DECL void func_02029fe8(s32 n);                             // 0x02029FE8

EXTERN_C_DECL void func_020497e4(void);                              // 0x020497E4
EXTERN_C_DECL void func_02049f38(s32 n);                             // 0x02049F38
EXTERN_C_DECL void func_0204ed00(void);                              // 0x0204ED00
EXTERN_C_DECL void func_0204edc4(void);                              // 0x0204EDC4

EXTERN_C_DECL void func_02069d64(void);                              // 0x02069D64

EXTERN_C_DECL void* func_02076858(s32 id, s32 a, s32 b);              // 0x02076858
EXTERN_C_DECL void func_02076a20(void* p, s32 a, s32 b);             // 0x02076A20
EXTERN_C_DECL void func_02076fe0(s32 id);                            // 0x02076FE0

EXTERN_C_DECL void func_02080ac(s32 n);                              // 0x02080AC
EXTERN_C_DECL void func_020845b0(void* dst, const void* src, s32 n);  // 0x020845B0
EXTERN_C_DECL s32  func_020867cc(void);                             // 0x020867CC

EXTERN_C_DECL void* GetGlobalContext(void);                           // 0x0208DA4C
EXTERN_C_DECL void* GameContext_getData(void* self, u32 n);           // 0x0208DDCC
// 0x0208DE54 is _Z11Game_IsBusyv: its DEFINITION takes no argument and never reads r0, but
// every call site in this run loads the context into r0 first (`bl GetGlobalContext` leaves it
// there, and the second call in a function reloads it with `mov r0,r4`).  Declaring it with no
// parameter and calling it with none is semantically right and measures 8-16 bytes WORSE on all
// five affected rows, because r0 then has no live range across the call and the frame narrows.
// So the caller-side declaration keeps the parameter.
EXTERN_C_DECL int   func_0208de54(void* self);                        // 0x0208DE54 _Z11Game_IsBusyv

EXTERN_C_DECL void* func_02093b5c(void);                              // 0x02093B5C

EXTERN_C_DECL void func_0209e0ac(void* p);                           // 0x0209E0AC
EXTERN_C_DECL void func_0209e26c(void* p, s32 n);                    // 0x0209E26C
EXTERN_C_DECL void func_0209e31c(void* p, s32 n);                    // 0x0209E31C
EXTERN_C_DECL void func_0209e788(void* p, s32 a, s32 b);             // 0x0209E788
EXTERN_C_DECL s32  func_0209eb3c(void* p, s32 n);                    // 0x0209EB3C
EXTERN_C_DECL void func_0209ecc8(void* p);                           // 0x0209ECC8

EXTERN_C_DECL s32  func_020a1c60(void* p, s32* a, s32* b, s32* c, s32* d); // 0x020A1C60
EXTERN_C_DECL s32  func_020a1d08(void* p);                           // 0x020A1D08

// External helper declarations used by this region.
EXTERN_C_DECL int  Tiny_1C(int a, int b, int lim);                    // 0x020260AC
EXTERN_C_DECL int  Tiny_14_02026774(void);                            // 0x02026774
EXTERN_C_DECL int  Calls_fn_02026774(int a, int b);                  // 0x020267D8
EXTERN_C_DECL int  Calls_fn_02026cf4(void);                          // 0x02026D6C
EXTERN_C_DECL int  Calls_fn_020273c0(void);                          // 0x020272A8
EXTERN_C_DECL void Stub_02027778();                             // 0x02027778
EXTERN_C_DECL void Calls_fn_02028068(u8 bank);                       // 0x02028068

EXTERN_C_DECL void func_02015b10(...);
EXTERN_C_DECL void Msg_WindowStep(void);

static inline void Msg_IdleStep(void) {}

// 0x0217D384 viewed as its bitfields.
struct Flag7 {
    u8 v  : 7;
    u8 hi : 1;
};