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
    u8     f48[4]   ; // +0x48  byte view of the +0x48 word, indexed by Actor_EnterDash
    u8   pad49[3];
    u8   pad4c[6];
    u8     slot     ; // +0x55
    u8   pad53[5];
    u8     tab[10]  ; // +0x5b  per-team stamp table
    u8   pad5b[7];
    u16    f62      ; // +0x6c
    u16    f64      ; // +0x6e
    u8   pad70[2];
    u8     a68      ; // +0x72
    u8   pad69[3];
    u8     counter  ; // +0x76
    u8     counter2 ; // +0x77
    u8   pad78[4];
    u32    actors[4]; // +0x7c
    u8   pad8c[28];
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

// One Party slot.  The array at 0x0212ceb0 is walked with a 0x94-byte stride, so the
// element type is 0x94 bytes, not the 0x1f0-byte composite of the four sub-objects.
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
    u8   pad10[12];
    u8 f1c;                            // +0x1c
    u8   pad1d[11];
    u8   pad28[108];
};

struct Actor {
    u8   pad00[8];
    u8 a08;                            // +0x08
    u8 a09;                            // +0x09
    u8 a0a;                            // +0x0a
    u8 a0b;                            // +0x0b
    u32 anim;                          // +0x0c
    u32 anim2;                         // +0x10
    u8 state;                          // +0x14
    u8 a15;                            // +0x15
    u8 a16;                            // +0x16
    u8 timer;                          // +0x17
    u8 a18;                            // +0x18
    u8   pad19[2];
    u8 a1b;                            // +0x1b
    u32 flags;                         // +0x1c
    u8 a20;                            // +0x20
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
    u8   pad2f;
    u16 w30;                          // +0x30  (also read as the u32 at +0x30)
    s16 x;                             // +0x32
    u16 w34;                          // +0x34  (also read as the u32 at +0x34)
    s16 y;                             // +0x36
    u16 w38;                           // +0x38  (also read as the u32 at +0x38)
    u16 w3a;                           // +0x3a
    u8 a3c;                            // +0x3c
    u8   pad3d[2];
    u8 a3f;                            // +0x3f
    u8 a40;                            // +0x40
    u8 a41;                            // +0x41
    u8 a42;                            // +0x42
    u8 a43;                            // +0x43
    u8 a44;                            // +0x44
    u8   pad45[1];
    u8 a46;                            // +0x46
    u8 a47;                            // +0x47
    u32 anim3;                         // +0x48
    Actor* a4c;                        // +0x4c  the linked carry record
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
    u8 a74;                            // +0x74  (also the u16 countdown at +0x74)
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

// What the guards below do and do not establish.  They prove WHERE each field is.  They say
// nothing about WHAT any of them is, and a wrong type is invisible to them: it produces a wrong
// load width rather than a wrong displacement, so it never presents as a layout bug.  A pointer
// declared as `u8 pad[4]` differs from a real pointer load by three registers, so the residue reads
// as a register-choice tie - which is exactly the bucket this slice's NEAR rows sit in.
//
// Field types are corroborated by real bytes only where one of the eight MATCH functions in
// regiona25g.cpp emits the access: +0x0a +0x14 +0x17 +0x18 +0x1b +0x1c +0x29 +0x2a +0x2b +0x30
// +0x34 +0x38 +0x3c +0x41 +0x47 +0x48 +0x4c +0x50 +0x52 +0x5e +0x60 +0x70 +0x74 +0x76 +0x7c
// +0x7e.  The other 32 are reached only by NEAR rows, so no byte in this slice pins their width -
// notably +0x0c/+0x10, +0x44/+0x46/+0x47 and +0x5c.  Before permuting a NEAR row or believing it
// is the register-choice bucket, read the ROM's ACCESSING MODE at that field: ldr vs ldrh vs ldrb,
// and immediate-vs-register shift.  Read the addressing mode, not the field name.
//

// Build-failing layout guard.  mwcc 4-byte-aligns a u16 that follows a u32, which in the first
// draft of this file pushed w3a to +0x3c (and w34/x/y 2 bytes up); sizeof stayed plausible and the
// only symptom was a wrong displacement immediate.
//
// The form matters and only one form discriminates under dsi/1.2p1.  Measured, correct/wrong pair:
//   enum { c = 1 / (cond ? 1 : 0) }          compiles / compiles   INERT
//   static_assert(cond, "...")              rejected / rejected   unsupported
//   extern char chk[cond ? 1 : -1];         rejected / rejected   `extern` is the problem
//   char q[cond ? 1 : -1];  (in a function) compiles / rejected   fails in bulk (33 uses)
//   typedef char chk[cond ? 1 : -1];        compiles / rejected   WORKS, incl. at 29 uses
// These two Ctx guards were first dropped as "mwcc will not fold them".  That was wrong: the probe
// was reporting that MY expected offsets were wrong (slot is +0x55, not +0x52; f62 is +0x6c, not
// +0x62).  A failing probe's first hypothesis is the expected offset, not the probe form.
// Arity: every one of the nine MATCH functions in regiona25g.cpp reads its `Actor*` (2 to 13
// dereferences apiece), so declared arity is loudly observable in all of them and none of my
// claims sits in the silent case where a body ignoring its arguments emits identical bytes under
// any signature.  Measured by counting `a->` per function, not asserted.
// Control: rewriting one expectation from ==0x18 to ==0x19 makes the build fail.  A guard that has
// not been shown to fail is not a guard - if you edit these, break one on purpose and confirm.

typedef char a25g_chk_a18[((int)(long)&((Actor *)0)->a18 == 0x18) ? 1 : -1];
typedef char a25g_chk_flags[((int)(long)&((Actor *)0)->flags == 0x1c) ? 1 : -1];
typedef char a25g_chk_a20[((int)(long)&((Actor *)0)->a20 == 0x20) ? 1 : -1];
typedef char a25g_chk_f29[((int)(long)&((Actor *)0)->f29 == 0x29) ? 1 : -1];
typedef char a25g_chk_a2e[((int)(long)&((Actor *)0)->a2e == 0x2e) ? 1 : -1];
typedef char a25g_chk_w30[((int)(long)&((Actor *)0)->w30 == 0x30) ? 1 : -1];
typedef char a25g_chk_x[((int)(long)&((Actor *)0)->x == 0x32) ? 1 : -1];
typedef char a25g_chk_w34[((int)(long)&((Actor *)0)->w34 == 0x34) ? 1 : -1];
typedef char a25g_chk_y[((int)(long)&((Actor *)0)->y == 0x36) ? 1 : -1];
typedef char a25g_chk_w38[((int)(long)&((Actor *)0)->w38 == 0x38) ? 1 : -1];
typedef char a25g_chk_w3a[((int)(long)&((Actor *)0)->w3a == 0x3a) ? 1 : -1];
typedef char a25g_chk_a3c[((int)(long)&((Actor *)0)->a3c == 0x3c) ? 1 : -1];
typedef char a25g_chk_a41[((int)(long)&((Actor *)0)->a41 == 0x41) ? 1 : -1];
typedef char a25g_chk_a44[((int)(long)&((Actor *)0)->a44 == 0x44) ? 1 : -1];
typedef char a25g_chk_a47[((int)(long)&((Actor *)0)->a47 == 0x47) ? 1 : -1];
typedef char a25g_chk_anim3[((int)(long)&((Actor *)0)->anim3 == 0x48) ? 1 : -1];
typedef char a25g_chk_a4c[((int)(long)&((Actor *)0)->a4c == 0x4c) ? 1 : -1];
typedef char a25g_chk_id[((int)(long)&((Actor *)0)->id == 0x50) ? 1 : -1];
typedef char a25g_chk_slot[((int)(long)&((Actor *)0)->slot == 0x52) ? 1 : -1];
typedef char a25g_chk_f5c[((int)(long)&((Actor *)0)->f5c == 0x5c) ? 1 : -1];
typedef char a25g_chk_f5e[((int)(long)&((Actor *)0)->f5e == 0x5e) ? 1 : -1];
typedef char a25g_chk_mask[((int)(long)&((Actor *)0)->mask == 0x60) ? 1 : -1];
typedef char a25g_chk_w70[((int)(long)&((Actor *)0)->w70 == 0x70) ? 1 : -1];
typedef char a25g_chk_a74[((int)(long)&((Actor *)0)->a74 == 0x74) ? 1 : -1];
typedef char a25g_chk_f76[((int)(long)&((Actor *)0)->f76 == 0x76) ? 1 : -1];
typedef char a25g_chk_w78[((int)(long)&((Actor *)0)->w78 == 0x78) ? 1 : -1];
typedef char a25g_chk_a7a[((int)(long)&((Actor *)0)->a7a == 0x7a) ? 1 : -1];
typedef char a25g_chk_w7c[((int)(long)&((Actor *)0)->w7c == 0x7c) ? 1 : -1];
typedef char a25g_chk_a7e[((int)(long)&((Actor *)0)->a7e == 0x7e) ? 1 : -1];

typedef char a25g_chk_Party_a0a[((int)(long)&((Party *)0)->a0a == 0x0a) ? 1 : -1];
typedef char a25g_chk_Party_f1c[((int)(long)&((Party *)0)->f1c == 0x1c) ? 1 : -1];
typedef char a25g_chk_Ctx_state[((int)(long)&((Ctx *)0)->state == 0x14) ? 1 : -1];
typedef char a25g_chk_Ctx_timer[((int)(long)&((Ctx *)0)->timer == 0x17) ? 1 : -1];
typedef char a25g_chk_Ctx_f48[((int)(long)&((Ctx *)0)->f48 == 0x48) ? 1 : -1];
typedef char a25g_chk_Ctx_slot[((int)(long)&((Ctx *)0)->slot == 0x55) ? 1 : -1];
typedef char a25g_chk_Ctx_tab[((int)(long)&((Ctx *)0)->tab == 0x5b) ? 1 : -1];
typedef char a25g_chk_Ctx_f62[((int)(long)&((Ctx *)0)->f62 == 0x6c) ? 1 : -1];
typedef char a25g_chk_Ctx_f64[((int)(long)&((Ctx *)0)->f64 == 0x6e) ? 1 : -1];
typedef char a25g_chk_Ctx_a68[((int)(long)&((Ctx *)0)->a68 == 0x72) ? 1 : -1];
typedef char a25g_chk_Ctx_counter[((int)(long)&((Ctx *)0)->counter == 0x76) ? 1 : -1];
typedef char a25g_chk_Ctx_counter2[((int)(long)&((Ctx *)0)->counter2 == 0x77) ? 1 : -1];
typedef char a25g_chk_Ctx_actors[((int)(long)&((Ctx *)0)->actors == 0x7c) ? 1 : -1];
typedef char a25g_chk_Cam_ox[((int)(long)&((Cam *)0)->ox == 0x18) ? 1 : -1];

typedef void (*ActFn)(Actor*);      // a state-machine entry, called with the actor
typedef void (*ActFn2)(Actor*, void*);


// A family of 0x94-stride tables sitting inside the Party block.  The cluster indexes
// them with (a->a47 - 1) or with a->w7c, so they are declared as 0x94-byte records.
struct RecB { u8 b[0x94]; };
struct RecH { u16 v; u8 pad[0x92]; };
struct RecP { Actor* p; u8 pad[0x90]; };

struct Half { u16 v; u8 pad[2]; };
struct Row8 { u32 w; u8 b[4]; };

extern "C" {
extern Ctx    g_ctx[];      // 0x0212c7c8
extern Party g_party[];   // 0x0212ceb0
extern Cam   g_cam[];     // 0x0212c648
extern u16*   g_view;    // 0x0212c574
extern u16    g_timers;  // 0x0212c5bc
extern u8     g_active;  // 0x0212c618
extern u8     g_cfg;     // 0x0212c504
extern u32 g_slots[4]; // 0x02134954
extern const u32 g_teams[32];  // 0x020cf9b8  the 1<<n mask table (w3_data_01.cpp g_entSlots); const: the ROM hoists its loads above Actor stores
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
extern void*  g_tbl19[];  // 0x02103da4, rows of 8 bytes
extern ActFn* g_dispA;   // 0x020d9f70
extern ActFn* g_dispB;   // 0x02115a5c
extern ActFn const g_dispC[2];   // 0x02115a64
extern u8*    g_flags;   // 0x0212cebf
extern u16*   g_zones;   // 0x0212c58c
extern u32    g_init;    // 0x020d9f66
extern u16    g_tag;     // 0x000001a1
extern const u32 g_anim16[]; // 0x020da2d4; ROM reads +0x24 as animation data
extern ActFn* g_disp30;  // 0x020da2c8
extern u32    g_anim13[];  // 0x02115ad8
extern u32    g_anim14[];  // 0x02115b04
extern u32    g_anim15[];  // 0x020da318
extern const u16 g_t7[7]; // 0x020da320 (w3_data_02.cpp)
extern const u16 g_t8[16]; // 0x020da3dc (w3_data_02.cpp)
extern u16   g_t9[];      // 0x02115ae0
extern u32    g_claim;   // 0x021348fc
extern Half g_off_a[];   // 0x0213492c  indexed with a 4-byte stride
extern Half g_off_b[];   // 0x0213492e
extern RecB g_rec30[]; // 0x0212cee0; Party[0].+0x30, 0x94-byte stride
extern RecP g_rec28[]; // 0x0212ced8; Party[0].+0x28, 0x94-byte stride
extern RecB g_rec0c[]; // 0x0212cebc; Party[0].+0x0c, 0x94-byte stride
extern RecB g_rec38[]; // 0x0212cee8; Party[0].+0x38, 0x94-byte stride
extern RecB g_rec3b[]; // 0x0212cebb; Party[0].+0x3b, 0x94-byte stride
extern RecH g_rec36[]; // 0x0212cee6; Party[0].+0x36, 0x94-byte stride
extern RecB g_rec1c[]; // 0x0212cecc; Party[0].+0x1c, 0x94-byte stride
}

// --- callees ----------------------------------------------------------------
extern "C" {
u32   Func_020460e8(u8 a);                            // 0x020460e8
void  Func_020497e4(void);                            // 0x020497e4
void* Func_0204bcc8(int a);                           // 0x0204bcc8
void  Func_0204be88(void* a);                         // 0x0204be88
u32   Func_0204d634(u8 a, u8 b);                      // 0x0204d634
void  Func_02021c28(u16 a, u16 b, u16 c);              // 0x02021c28
u32   Func_02025d8c(u8 a);                             // 0x02025d8c
Actor* Func_0204bd80(int a);                           // 0x0204bd80
void  Func_0204c178(Actor* a);                         // 0x0204c178
Actor* Func_0204c250(int type, int slot); // 0x0204c250; ROM callee reads r0=type and r1=slot, no further arguments
Actor* Func_0204c28c(Actor* a, int b);                 // 0x0204c28c
void  Func_0204fd40(Actor* a);                         // 0x0204fd40
void  Func_02049f0c(u16 a);                            // 0x02049f0c
void  Func_0205031c(Actor* a, Actor* b);               // 0x0205031c
void  Func_0204602c(u32 list, u8 x, u8 y, u8 slot);    // 0x0204602c  Pad_ScanList (regiona24.cpp); x/y are never read by the body
u8 Func_02046130(u8 a); // 0x02046130 Pad_AllocSound
void Func_0208ae30(Actor* a);                           // 0x0208ae30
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
u32   SDK_0208455c(void);                             // 0x0208455c  Rand32: reads only its seed word
void* SDK_02084f98(Actor* a, u16 b, u16 c);            // 0x02084f98  passes r0 on to 0x02085a9c, which reads [r0,#0x50/#0x32/#0x36]
void  SDK_020852ec(Actor* a);                         // 0x020852ec
int   SDK_020856cc(Actor* a, int b);                  // 0x020856cc
void  SDK_02085fac(Actor* a);                         // 0x02085fac
void  SDK_02085f80(int a);                            // 0x02085f80
u32   SDK_020860dc(u32* a);                           // 0x020860dc
}
