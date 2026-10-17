// Group A's copy of regiona25.h — regiona25a.cpp, functions 0x0205f868-0x0205fdf0.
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
//
// Group A (0x0205f868-0x0205fdf0) changes three things in the shared layout.  All three were
// found by measuring the compiled offsets, not by reading the comments:
//   * +0x3a is the top half of the u32 at +0x38.  The shared header declares both, which mwcc
//     cannot honour -- a u16 cannot sit at 0x3a inside a u32 -- so it silently pushed every
//     field from +0x3a onwards up by four.  Here only the u32 is declared and the halfword is
//     reached by address (ACTOR_W3A / ACTOR_S16).
//   * +0x68 is stored as a u32 (a packed 12.4 delta against the camera origin) and read back
//     as a u16 by the helpers that hand it to the draw call, so the u8[1] of the shared header
//     is widened; its old trailing pad is dropped to keep +0x6c where it was.
//   * +0x60 is read as a u32 team mask by the +0x14 machine and as a pointer to a per-actor
//     sprite record by the +0x15 machine.  A union is the natural spelling and mwcc accepts it,
//     but it gives a pointer union double-word size and pushes everything past +0x60 up by
//     four, so ACTOR_SPR is a cast instead.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Actor;

// Spr25a: the per-actor record the +0x60 pointer points at.  Only bytes 0x00-0x06 are touched
// by this group.
struct Spr25a {
    u16 f00;    // +0x00  u16, low byte compared against the actor's +0x23
    u8  f02;    // +0x02  written 1 by the hand-off, 0 by the wind-up and the fire release
    u8  f03;    // +0x03
    u8  f04;    // +0x04  written by the hand-off and the +0x17 countdown
    u8  f05;    // +0x05
    u8  f06;    // +0x06
};

// +0x60 is a u32 team mask in the +0x14 machine and a pointer to the sprite record in the
// +0x15 machine.  A union is the natural spelling, but mwcc gives a pointer union double-word
// size, which pushes every field past +0x60 up by four; the cast keeps the layout flat.
#define ACTOR_SPR(a) ((Spr25a*)(s32)(a)->mask)

// +0x3a is the top half of the u32 at +0x38.  Declaring both shifts everything after +0x38 up
// by four (a u16 cannot sit at 0x3a inside a u32), so the halfword is reached by address.
#define ACTOR_W3A(a) (*(u16*)((u8*)(a) + 0x3a))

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
    u32 w38;                           // +0x38  read as a s16 pair too; see ACTOR_W3A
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
    u32 anim3;                         // +0x48
    u32 a4c;                           // +0x4c
    u16 id;                            // +0x50
    u8 slot;                           // +0x52
    u8   pad53[1];
    u32 f54;                           // +0x54
    u32 f58;                           // +0x58
    u16 f5c;                           // +0x5c
    u8 f5e;                            // +0x5e
    u8   pad5f[1];
    u32 mask;                          // +0x60  u32 team mask, or a Spr25a* (see ACTOR_SPR)
    u32 mask2;                         // +0x64  second party mask, indexed like g_slots
    u32 w68;                             // +0x68  packed 12.4 delta vs the camera origin; read back as a u16
    u8 w6c[1];                          // +0x6c
    u8   pad6d[3];
    u16 w70;                           // +0x70  also read as the u16 pair (w70, w72)
    u16 w72;                           // +0x72
    u8 a74;                            // +0x74
    u8 a75;                            // +0x75
    u16 f76;                           // +0x76
    u8 w78[1];                          // +0x78
    u8   pad79[1];
    u16 a7a;                           // +0x7a
    u8 w7c[1];                          // +0x7c
    u8 a7d;                            // +0x7d
    s16 a7e;                           // +0x7e
    u8   pad80[20];
};

typedef void (*ActFn)(Actor*);      // a state-machine entry, called with the actor
typedef void (*ActFn2)(Actor*, void*);


extern "C" {
extern Ctx*   g_ctx;      // 0x0212c7c8
extern Party* g_party;   // 0x0212ceb0
extern Cam*   g_cam;     // 0x0212c648
extern u16*   g_view;    // 0x0212c574
extern u16    g_timers;  // 0x0212c5bc
extern u8     g_active;  // 0x0212c618
extern u8*    g_cfg;     // 0x0212c504
extern u32 g_slots[4];   // 0x02134954
extern u32 g_teams[32];   // 0x020cf9b8
extern u8*    g_dir8;    // 0x020da00c
extern s8*    g_dirS8;   // 0x020cf91c
extern s8*    g_off32;   // 0x020da10c
extern s16*   g_dirS16;  // 0x020d9f98
extern s16*   g_lim;     // 0x020d9f50
extern u16*   g_pair;    // 0x020da0dc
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

// --- callees ----------------------------------------------------------------
extern "C" {
u32   Func_020460e8(u8 a);                            // 0x020460e8
void  Func_020497e4(void);                            // 0x020497e4
void* Func_0204bcc8(int a);                           // 0x0204bcc8
void  Func_0204be88(void* a);                         // 0x0204be88
s16*  Func_0204d634(u8 a, u8 b, u8 c, u32 d);        // 0x0204d634
u32   Func_0204fdf0(void);                            // 0x0204fdf0
void  Func_0205063c(u16* view, Actor* a);             // 0x0205063c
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

// --- group A additions -------------------------------------------------------
// Data blocks this group addresses *directly* rather than through the shared header's
// pointer variables.  §13u: a pointer variable costs an extra load, and the ROM has none --
// it loads the block address from its pool and indexes off it.
extern u16 g_view3[];                               // 0x0212c574  viewport, u16[3]
extern u32 g_slots_at[];                            // 0x02134954  per-slot u32, stride 4
extern u16 g_pair1_at[];                            // 0x0213492c  per-slot u16, stride 4
extern u16 g_pair2_at[];                            // 0x0213492e  per-slot u16, stride 4
extern Cam g_cam_at;                                // 0x0212c648
// The two pair tables are the two halves of one u32-per-slot record, so the u16 element type
// has to be indexed with a doubled slot: the ROM's index is `slot << 2`.
#define PAIR_HALF(t, i) ((t)[(i) * 2])
// +0x3a written as a signed halfword, so the ROM's single `mvn` register feeds both the store
// and the fourth argument; a u16 store truncates and splits the constant in two.
#define ACTOR_S16(a) (*(s16*)((u8*)(a) + 0x3a))
//
// Signatures taken from the call sites in 0x0205f868-0x0205fdf0, not from the shared header,
void* Func_0204d634_2r(u8 a, u8 b);                     // 0x0204d634, the 2-argument call site
void* Func_0204d634_3r(u8 a, u8 b, u8 c);                // 0x0204d634, 3 args, returns a pointer
void  Func_0204602c(void* a, u8 b, u8 c, u32 d);         // 0x0204602c
void  Func_0204fa60(Actor* a, int b, int c, int d);      // 0x0204fa60
void  Func_0204fa60_2(Actor* a, int b);                  // 0x0204fa60, two-argument call site
void  Func_0204fd40(Actor* a);                           // 0x0204fd40
u32   Func_0208455c(void);                              // 0x0208455c
int   Func_0208583c(void);                              // 0x0208583c
u32   Func_02027ec4(u32 a);                             // 0x02027ec4
void  Func_02021a94(u32 a, u16 b, u16 c);               // 0x02021a94
void  Func_02021df4(u16 a, u16 b);                      // 0x02021df4
// 0x0205fa50 is already implemented by the trivial sweep as Calls_fn_02021a94, so call that
// rather than declaring a second name for the same address.
int   Calls_fn_02021a94(int a);                          // 0x0205fa50
}
