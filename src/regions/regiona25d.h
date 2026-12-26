// Shared declarations for src/regions/regiona25.cpp — clusters 0x0205f848-0x02062e14 and 0x02064e74-0x02067040.
// Derived from regiona18.h (same actor subsystem), widened with the fields this range reads.
//
// This block is the "actor" subsystem: a fixed-size entity record driven by a byte state machine
// at +0x14, dispatched through a table indexed by that byte.  Every function in the cluster pokes
// the same ~0x94-byte Actor plus four shared globals, so one layout covers all of them:
//
//   0x0212c7c8  "g_ctx"   actor container: +0x14 state, +0x17 timer, +0x26 u16, +0x48 indexed by
//                        Actor_EnterThrow, +0x52 slot, +0x62/+0x64 u16 spawn counters,
//                        +0x6c/+0x6d u8 sweep cursors, +0x70 Actor[4]
//   0x0212ceb0  "g_party" 4 records of 0x94 bytes, indexed by player: +0x02 team, +0x08 kind,
//                        +0x29 mask, +0x8b busy flag, and the four sub-object words at
//                        +0x28/+0xbc/+0x150/+0x1e4 that the collision pass walks
//   0x0212c648  "g_cam"   +0x18/+0x1a u16 origin, +0x20/+0x22 s16 half-extent
//   0x0212c574  "g_view"  u16[3] viewport (x, y, unused) passed to Func_0205063c
//   0x0212c5bc  "g_timers" u16      0x0212c618 "g_active" u8     0x0212c504 "g_player" u8
//   0x0212c58c  u16[8] zone flags     0x02134954 u32[4] per-slot accumulation mask
//   0x020cf9b8  u32[16] team bit masks   0x020da00c u8[16]   0x020cf91c s8[16]
//   0x020da10c  s8[32]   0x020d9f98 s16[16]   0x020d9f50 s16[16]   0x020da0dc u16[2]
//
// Fields named wNN are raw byte arrays: the cluster reads that word at more than one width
// (u32/u16/u8), or indexes it as an array, which a single named field cannot express without
// changing the codegen.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Actor;

// --- shared globals ---------------------------------------------------------
// The actor container.  +0x70 holds the four live Actor pointers; +0x62 and +0x64 are the
// spawn-counter pair Ctx_Spawn bumps.
struct Ctx {
    u8     live     ; // +0x00
    u8     pad01    ; // +0x01
    u8   pad02[18];
    u8     state    ; // +0x14
    u8   pad15[2];
    u8     timer    ; // +0x17
    u8   pad18[14];
    u16    f26      ; // +0x26
    u8   pad28[32];
    u32    pad48    ; // +0x48
    u8   pad4c[6];
    u8     slot     ; // +0x52
    u8   pad53[15];
    u16    f62      ; // +0x62
    u16    f64      ; // +0x64
    u8   pad66[2];
    u8     a68      ; // +0x68
    u8   pad69[3];
    u8     counter  ; // +0x6c
    u8     counter2 ; // +0x6d
    u8   pad6e[2];
    u32    actors[4]; // +0x70
    u8   pad74[28];
};

// Camera box: 0x18/0x1a origin, 0x20/0x22 half-extent.
struct Cam {
    u8   pad00[24];
    u16    ox       ; // +0x18
    u16    oy       ; // +0x1a
    u8   pad1c[4];
    s16    hw       ; // +0x20
    s16    hh       ; // +0x22
    u8   pad24[12];
};

struct Party {
    u8 id;                             // +0x00
    u8   pad01[1];
    u8 team;                           // +0x02
    u8   pad03[5];
    u16 kind;                          // +0x08
    u8 a0a;                            // +0x0a
    u8   pad0b[2];
    u8 f0d;                            // +0x0d
    u8   pad0e[1];
    u8 f0f;                            // +0x0f
    u8   pad10[24];
    u8 w28[1];                          // +0x28
    u8   pad29[24];
    u8 f41;                            // +0x41
    u8   pad42[14];
    u16 f50;                           // +0x50
    u8   pad52[57];
    u8 f8b;                            // +0x8b
    u8   pad8c[23];
    u8 fa3;                            // +0xa3
    u8   pada4[24];
    u8 wbc[1];                          // +0xbc
    u8   padbd[122];
    u8 f137;                           // +0x137
    u8   pad138[24];
    u8 w150[1];                         // +0x150
    u8   pad151[122];
    u8 f1cb;                           // +0x1cb
    u8   pad1cc[24];
    u8 w1e4[1];                         // +0x1e4
    u8   pad1e5[11];
};

struct Actor {
    u8   pad00[8];
    u8 a08;                            // +0x08
    u8 a09;                            // +0x09
    u8 a0a;                            // +0x0a
    u8 a0b;                            // +0x0b
    u32 anim;                          // +0x0c
    u8   pad10[2];
    u8 a12;                            // +0x12
    u8   pad13[1];
    u8 state;                          // +0x14
    u8 a15;                            // +0x15
    u8 a16;                            // +0x16
    u8 timer;                          // +0x17
    u8 a18;                            // +0x18
    u8   pad19[2];
    u8 a1b;                            // +0x1b
    u32 flags;                         // +0x1c
    u8   pad20[1];
    u8 a21;                            // +0x21
    u8 a22;                            // +0x22
    u8 f23;                            // +0x23  (regiona18 reads +0x22 as an s16; here it is a byte)
    s16 a24;                           // +0x24
    u16 a26;                           // +0x26
    u8 w28[1];                          // +0x28
    u8 f29;                            // +0x29
    u8 f2a;                            // +0x2a
    u8 f2b;                            // +0x2b
    u16 touched;                       // +0x2c
    u8 a2e;                            // +0x2e
    u8   pad2f[3];
    s16 x;                             // +0x32
    s16 x34;                           // +0x34
    s16 y;                             // +0x36
    u16 w38;                           // +0x38  (the cluster reads +0x3a as a separate u16)
    u16 w3a;                           // +0x3a
    u8 a3c;                            // +0x3c
    u8   pad3d[2];
    u8 a3f;                            // +0x3f
    u8 a40;                            // +0x40
    u8 a41;                            // +0x41
    u8 a42;                            // +0x42
    u8 a43;                            // +0x43
    u8   pad44[2];
    u8 a46;                            // +0x46
    u8   pad47[1];
    u32 anim3;                         // +0x48  the stamp actor keeps its hitbox pointer here
    u32 a4c;                           // +0x4c
    u16 id;                            // +0x50
    u8 slot;                           // +0x52
    u8   pad53[1];
    u32 f54;                           // +0x54
    u32 f58;                           // +0x58
    u16 f5c;                           // +0x5c
    u8 f5e;                            // +0x5e
    u8   pad5f[1];
    u32 mask;                          // +0x60
    u32 mask2;                         // +0x64  second party mask, indexed like g_slots
    u8 w68[1];                          // +0x68
    u8   pad69[3];
    u8 w6c[1];                          // +0x6c
    u8   pad6d[3];
    u16 w70;                           // +0x70  also read as the u16 pair (w70, w72)
    u16 w72;                           // +0x72
    u16*  p74;                          // +0x74  pointer into a script stream (u16 records)
    u16   w78;                          // +0x78  countdown, u16 (not a byte)
    u16   a7a;                          // +0x7a
    u32   w7c;                          // +0x7c  saved camera pointer, 32-bit
    u8   pad80[20];
};

typedef void (*ActFn)(Actor*);      // a state-machine entry, called with the actor
typedef void (*ActFn2)(Actor*, void*);


extern "C" {
extern Ctx*   g_ctx;      // 0x0212c7c8
extern Party* g_party;   // 0x0212ceb0
extern Cam*   g_cam;     // 0x0212c648
extern s16   g_view[3];   // 0x0212c574  viewport (x, y, unused) passed to Func_0205063c
extern u16    g_timers;  // 0x0212c5bc
extern u8     g_active;  // 0x0212c618
extern u8*    g_cfg;     // 0x0212c504
extern u32    g_slots[4]; // 0x02134954  per-slot accumulation mask
extern u32    g_teams[16];// 0x020cf9b8  team bit masks, indexed by Actor::a0b
extern u8*    g_dir8;    // 0x020da00c
extern s8*    g_dirS8;   // 0x020cf91c
extern s8*    g_off32;   // 0x020da10c
extern s16*   g_dirS16;  // 0x020d9f98
extern s16*   g_lim;     // 0x020d9f50
extern const u16 g_pair[]; // 0x020da0dc
extern ActFn const g_disp21[4];  // 0x020da0e0
extern ActFn const g_disp2a[3];  // 0x020da1f0
extern ActFn const g_disp2b[5];  // 0x020da1fc
extern ActFn const g_disp28[2];  // 0x020da154
extern ActFn const g_disp25[2];  // 0x020da104
extern u16*   g_t1;      // 0x020da004
extern u16*   g_t2;      // 0x020da030
extern u16*   g_t3;      // 0x020da04c
extern u16*   g_t4;      // 0x020da210
extern u32*   g_t5;      // 0x020da22c
extern u16*   g_t6;      // 0x020da25c
extern const u32* g_tbl19[];  // 0x02103da4 - an ARRAY, not a pointer to one.
// Declared as a pointer-to-pointer this compiled to a double indirection - one extra load and
// the wrong address - where the ROM has a plain indexed load off this address. The `[]` is
// what removes the second load. Detector: grep for a pointer-to-pointer extern in a header.
extern ActFn* g_dispA;   // 0x020d9f70
extern ActFn* g_dispB;   // 0x02115a5c
extern ActFn const g_dispC[2];   // 0x02115a64
extern u8*    g_flags;   // 0x0212cebf
extern u16*   g_zones;   // 0x0212c58c
extern u32    g_init;    // 0x020d9f66
extern u16    g_tag;     // 0x000001a1
}

// --- additions this cluster needs ------------------------------------------
// 0x0212c5bc holds a *pointer* to the shared tick counter, not the counter itself.
extern "C" {
extern u16*  g_tick;      // 0x0212c5bc -> u16 tick counter
extern u8    g_gate[2];    // 0x021349c0, +1 is the "only player 'r' may act" gate
extern ActFn g_disp1[16];  // 0x020d91e4  state table indexed by Actor::state
extern u16   g_off1[];     // 0x020d91f4  u16 pairs of spawn offsets
extern u32   g_pal1[];     // 0x020d92a8  hitbox pointer per StampSize (see gStampHitboxes)
extern u16*  g_script[];   // 0x02103814  script streams, indexed by rand % 7
extern u16*  g_pattern[];  // 0x02103834  spawn patterns, indexed by the stream word
}

// --- the stamp actor (0x020614b0) --------------------------------------------
// Actor::a0a of a stamp: the side of its square, in map cells, less one.
enum StampSize {
    STAMP_1X1 = 0,
    STAMP_2X2 = 1,
    STAMP_3X3 = 2,
    STAMP_4X4 = 3
};

// The map is 64 cells of 16x16 pixels wide; a cell index is (row << 6) | column, so + 0x40 is
// the cell below and + 0x41 the one below and to the right.
#define CELL_SHIFT     4
#define MAP_ROW_SHIFT  6

#define SFX_STAMP_LARGE 0x15    // any stamp above 1x1
#define SFX_STAMP_SMALL 0x22c   // a 1x1 stamp

#define gStageOrigin   data_0212c648   // ox/oy: the map's top-left corner, in pixels
#define gStampHitboxes data_020d92a8   // per StampSize: { 0, 0, 0, half extents }, a little under the square
#define Stamp_SetCell  func_02061b88   // (cell, actor): changes one map cell under the stamp

// --- callees ----------------------------------------------------------------
extern "C" {
Actor* Func_0204bd80(u32 kind);                      // 0x0204bd80  allocate a 0x94 actor
void   Func_020266f8(void);                          // 0x020266f8
u32    SDK_0208455c(void);                           // 0x0208455c  global RNG word
void   SDK_02085934(Actor* a, int b);                // 0x02085934
void   SDK_020859a0(Actor* a, int b, int c);         // 0x020859a0
u8     Func_02061260(void);                          // 0x02061260  kind table pick
void   Func_02061b88(u16 cell, Actor* a);            // 0x02061b88  stamp one tile
}

// --- callees ----------------------------------------------------------------
extern "C" {
u32   Func_020460e8(u8 a);                            // 0x020460e8
void  Func_020497e4(void);                            // 0x020497e4
void* Func_0204bcc8(int a);                           // 0x0204bcc8
void  Func_0204be88(void* a);                         // 0x0204be88
s16*  Func_0204d634(u8 a, u8 b, u8 c, u32 d);        // 0x0204d634
u32   Func_0204fdf0(void);                            // 0x0204fdf0
void  Func_0205063c(s16* view, Actor* a);             // 0x0205063c
u32*  Func_02056f30(u16 a);                           // 0x02056f30
void* Func_02076858(int a, int b, u32 c);             // 0x02076858
void  Func_02076898(int a, int b, int c);             // 0x02076898
void Func_020768d8(Actor* a);                           // 0x020768d8
void  Func_02076fe0(int a);                           // 0x02076fe0
void  Func_02081088(Actor* a, u16 b);                 // 0x02081088
void* Func_02083f60(Actor* a, void* b);               // 0x02083f60
void* Func_02085024(void* a, void* b, u8 c);          // 0x02085024
void  Func_020852f8(void* a, int b, int c);           // 0x020852f8
void  Func_0208530c(Actor* a, u32 b, int c, u16 d);   // 0x0208530c
void  Func_020857c8(void* a);                         // 0x020857c8
void  Func_02085cf8(Actor* a);                        // 0x02085cf8
void* Func_02093b5c(void);                            // 0x02093b5c
void  Func_02099704(void* a, Actor* b, u32 c, int d, int e);  // 0x02099704
void* GetGlobalContext(void);                         // 0x0208da4c
int   Game_IsBusy(void* a);                            // 0x0208de54
}

// SDK / neighbouring runtime, reached through the ARM9 SDK block.
extern "C" {
void  SDK_020365c(u32 a, u16 b, u16 c, int d);        // 0x0208365c
void  SDK_0203694(u32 a, u16 b, u16 c, int d);        // 0x02083694
int   SDK_02083ccc(Actor* a, int b, int c);           // 0x02083ccc
int   SDK_02083d30(int x, int y, u16 z);              // 0x02083d30
void  SDK_02084180(Actor* a);                         // 0x02084180
void  SDK_020841b0(Actor* a);                         // 0x020841b0
void  SDK_02084200(Actor* a);                         // 0x02084200
void  SDK_02084228(Actor* a);                         // 0x02084228
int   SDK_02084634(u16 a);                            // 0x02084634
void  SDK_02085980(Actor* a);                         // 0x02085980
void  SDK_020859e0(Actor* a, int b);                  // 0x020859e0
void  SDK_02085d34(Actor* a);                         // 0x02085d34
void  SDK_02085f80(int a);                            // 0x02085f80
u32   SDK_020860dc(u32* a);                           // 0x020860dc
}
