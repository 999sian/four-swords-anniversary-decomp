// Cluster 0x02093a68-0x020954f0 (agent RegionA22) - the tail of Cls_0211b0cc's method set.
//
// WHAT THE CLASS IS
// -----------------
// The vtable at 0x0211B0CC holds exactly two slots and both are destructors:
//     [0] 0x02090E80  complete dtor      (the neighbouring unit, 0x02090C88-0x020922D0)
//     [1] 0x02093B00  deleting dtor      (THIS unit)
// so the class has no other virtual.  Its whole body is eight bytes:
//
//     +0x00  the vptr
//     +0x04  the saved value
//
// and its only job is save/restore of one global, the IWRAM half-word at 0x04000208:
//     ctor : this->saved = g_wmState;  g_wmState = <new>;
//     dtor : g_wmState = this->saved;
// Both bodies are inlined by the compiler at 0x02090C88, which is where the 8-byte object
// is visible: `str <vtable>,[sp]` / `str <old g>,[sp,#4]` on the way in, and the mirror
// image on the way out.  0x02090C88 is the proof of the layout; this unit owns the out-of-line
// dtor pair.  Field offsets recovered here for the coordinating agents:
//
//     Cls_0211b0cc : { void** vptr @ +0x00 ; u32 saved @ +0x04 }   sizeof == 8
//     global g_wmState : u16 @ 0x04000208   (IWRAM)
//
// SIBLING VTABLE FAMILIES (same shape, 2 dtor slots, all sharing the guard body):
//     Cls_0211b09C  vtable 0x0211B09C  dtor 0x020922EC  deleting 0x02093B48
//     Cls_0211b0AC  vtable 0x0211B0AC  dtor 0x02092330  deleting 0x02093B34
//     Cls_0211b0BC  vtable 0x0211B0BC  vf00 0x020923B4   vf01 0x020923FC
// The 0x02093B34 / 0x02093B48 deleting dtors inside this range are already claimed by
// docs/decomp/trivial.tsv; they are not re-claimed here.
//
// THE REST OF THE BLOCK
// ---------------------
// The remaining functions are the "does this pair of actors still overlap, and if so nudge
// them apart" resolver.  Two record types recur, both recovered from the disassembly:
//
//   Actor  (r0 in the entry points, `A` below) - the moving box, 0x38+ bytes.
//   Pair   (r1 in the small helpers, `P` below) - the overlap record; four pointers to the
//          two Actors' shared sub-records plus the resolved X/Y and a flag word.
//
// `A` also owns a sub-object at +0x34 whose five methods are 0x0209A060 / 0x0209A2E0 /
// 0x0209A31C / 0x0209A330 / 0x0209A358 / 0x0209A39C / 0x0209A480 (the sweep/AABB helper).
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// The guard class: { vptr, saved }.  Its only virtuals are the dtor pair - the complete dtor
// lives in the unit below 0x02093A68, the deleting dtor (rom: 0x02093B00) is here.
struct Cls_0211b0cc {
    void** vptr;   // +0x00
    u32    saved;  // +0x04  the g_wmState value put back by the destructor
    virtual ~Cls_0211b0cc();
};

// --- globals -------------------------------------------------------------------------------
// 0x04000208 IWRAM: the half-word the Cls_0211b0cc guard saves and restores.
EXTERN_C_DECL u16 g_wmState;        // 0x04000208
// 0x02178DE0: the singleton's guard word (bit0 = "already built"), +4 the ctor/dtor pair
// registered for it, and 0x02178DF4 the singleton itself.
EXTERN_C_DECL u32* g_wmSentinel;     // 0x02178DE0
EXTERN_C_DECL void* g_wmInstance;    // 0x02178DF4
// 0x0211B2B0 / 0x0211B2C6: the two constants the resolver writes into the pair records.
EXTERN_C_DECL s16 g_resolveTag;      // 0x0211B2B0
EXTERN_C_DECL s16 g_sweepLimit;      // 0x0211B2C6
// 0x0212C5BC: set once the resolve is allowed to run; 0x0212C5CD an early-out.
EXTERN_C_DECL u8 g_resolveEnable;    // 0x0212C5BC
EXTERN_C_DECL u8 g_resolveQuiet;     // 0x0212C5CD
EXTERN_C_DECL u8 g_resolveAlt;       // 0x0212C5CF

// --- the sweep sub-object owned by Actor at +0x34 -----------------------------------------
struct Sweep;                          // opaque: only its five methods are called here
EXTERN_C_DECL void  Sweep_Reset(Sweep* s);                              // 0x0209A060
EXTERN_C_DECL s32   Sweep_Seed(Sweep* s, void* a, s16 b, u32 c);        // 0x0209A2E0
EXTERN_C_DECL u16*  Sweep_Cur(Sweep* s);                                // 0x0209A31C
EXTERN_C_DECL u32   Sweep_Pair(Sweep* s);                               // 0x0209A330
EXTERN_C_DECL u32   Sweep_Pair2(Sweep* s);                              // 0x0209A358
EXTERN_C_DECL u32   Sweep_Mid(Sweep* s);                                // 0x0209A39C
EXTERN_C_DECL void  Sweep_Push(Sweep* s, s32 n);                        // 0x0209A480

// --- the actor -----------------------------------------------------------------------------
// 24-byte records at Actor+0x38, indexed by Actor::slot0 (+0x35) / Actor::slot1 (+0x37).
struct Hit { s32 x0, y0, x1, y1, x, y; };

struct Actor {
    u8  side;        // +0x00  0 / 1 - selects which branch of the resolver runs
    u8  alt;         // +0x01  non-zero: take the Sweep_Reset path, not the AABB one
    u8  f2;          // +0x02  the half-word at +0x02 is tested by func_02093a68
    u8  f3;          // +0x03
    u8  pad04;
    u8  slot0;       // +0x05  written when the two sides disagree
    u8  pad06;
    u8  flags;       // +0x07  bit2 pushes the caller's mask into +0x18, bit7 short-circuits
    u8  pad08;
    u8  pad09;
    u8  state;       // +0x0A  index into the 0x94-stride table at 0x0211B298
    u8  pad0B;
    u8  idle;        // +0x0C
    u8  mask;        // +0x0D  bitfield tested against `1 << Actor::side`
    u8  reject;      // +0x0E  7 = "do not resolve against this pair"
    u8  clash;       // +0x0F
    u8  f10;         // +0x10  copied from the first Actor's +0x14
    u8  f11;         // +0x11  copied from the second Actor's +0x14
    u8  mode;        // +0x12  4 or 0x94 selects the query in func_02094b08
    u8  pad13;
    u16 f14;         // +0x14  cleared, then consumed by func_02099864
    u16 f16;         // +0x16  OR-ed with +0x1A at the end
    u16 save;        // +0x18  the mask the caller passes in
    u16 f1A;         // +0x1A  AND-ed with the caller's mask at the end
    u16 f1C;         // +0x1C
    u16 flag;        // +0x1E  the result bits: 0x10 / 0x20 / 0x40 / 0x80
    s16 lastX;       // +0x20  compared with the other Actor's +0x22
    u8  pad22[2];
    u16 f24;         // +0x24  compared against the 0x94-stride table entry
    u16 f26;         // +0x26
    u16 f28;         // +0x28
    u16 f2A;         // +0x2A
    s16 f2C;         // +0x2C
    u16 f2E;         // +0x2E
    u32 f30;         // +0x30
    Sweep* sweep;    // +0x34  the seven-method sweep sub-object
    u8  slot1;       // +0x35  index into hits[]
    u8  pad36;
    u8  slot2;       // +0x37  index into hits[]
    Hit hits[16];    // +0x38  0x18 stride
    s32 sweepEnd;    // +0xC38  the sweep budget compared against 0x12000
};

// The WmManager singleton (s6_WmManager.h) seen through the three fields this block uses, each in
// its own sub-struct: +0x1AE a half-word the resolver toggles, +0x1CCC/+0x1CDC the resolver's
// scratch.  Actor_Touch reaches it through getWmManager (0x020909C8), not Wm_Get (0x02093B5C).
struct WmSub100 {
    u8  pad00[0xAE];
    u16 fAE;         // +0xAE
};

struct WmSub1000 {
    u8  pad00[0xCCC];
    u8  fCCC;        // +0xCCC
    u8  padCDD[0xF];
    u8  fCDC;        // +0xCDC
};

struct Wm {
    u8       pad000[0x100];
    WmSub100 sub100;    // +0x100
    u8       pad1B0[0xE50];
    WmSub1000 sub1000;  // +0x1000
};

// The 0x94-stride per-kind record table at 0x0212CEB0, indexed by the byte at +0x0A of the
// record being tested.  Only `flags` is read in this block, and only its low two bits.
struct Rec94 {
    u8 pad00[0x8B];
    u8 flags;      // +0x8B  bits 0..1 are the cell index compared against 0x176
    u8 pad8C[8];
};
EXTERN_C_DECL const Rec94 g_rec94[];   // 0x0212CEB0

// --- the overlap record --------------------------------------------------------------------
// Four pointers into the two Actors' shared sub-records (their `lo` / `hi` views, +0x24 and
// +0x28) plus the resolved position.  `hi` is the Actor that gets moved.
struct Pair {
    u8*  a0;         // +0x00  Actor A's base  (its +0x36 / +0x07 / +0x1E / +0x8B)
    u8*  a1;         // +0x04  Actor A's lo    (its +0x3E / +0x0B / +0x12 / +0x36)
    u8*  a2;         // +0x08  Actor A's hi    (its +0x32 / +0x34 / +0x36 / +0x50)
    u8*  b2;         // +0x0C  Actor B's hi
    u16  pad10;
    u16  w16;        // +0x10
    s16  dx;         // +0x12
    s16  w14;        // +0x14
    s16  w18;        // +0x18
    s16  w1A;        // +0x1A
    u16  flag;       // +0x1E  the result bits
    s16  x;          // +0x20  the resolved x
    s16  y;          // +0x22  the resolved y
    s16  x0;         // +0x28
    s16  y0;         // +0x2A
    s16  w2C;        // +0x2C
    u16  pad2E;
    s16  x1;         // +0x30
    s16  y1;         // +0x32
    s16  x2;         // +0x34
    s16  y2;         // +0x36
    u8*  c0;         // +0x38
    u8*  c1;         // +0x3C
    u8   r3A;        // +0x3A
    u8   r3B;        // +0x3B
    u8   r3C;        // +0x3C
    u8   pad3D;
    u8   r3E;        // +0x3E
    u8   pad3F[1];
};

// --- the singleton, and the library / other-TU callees --------------------------------------
EXTERN_C_DECL u32*  g_wmInitFlag;                                       // 0x02178E28
EXTERN_C_DECL void* g_wmDso;                                           // 0x02178DE8
EXTERN_C_DECL void  Wm_dtor_02070dbc(void* w);                         // 0x02070DBC
EXTERN_C_DECL s32 func_020927c0(Wm* wm, Actor* a);                         // 0x020927C0
EXTERN_C_DECL s32   func_020954f0(Actor* a, void* snapshot);           // 0x020954F0
EXTERN_C_DECL s32   func_02099da8(void* out);                          // 0x02099DA8
EXTERN_C_DECL s32   func_02099864(Actor* a, u8* p2, u8* p3);           // 0x02099864
EXTERN_C_DECL void  func_020997fc(Actor* a, u8* p2, u8* p3);           // 0x020997FC
EXTERN_C_DECL void  func_02099e18(void* out, u8 side, u8* p2, u8* p3); // 0x02099E18
EXTERN_C_DECL void  func_02099428(Actor* a, u8* lo, u8* hi);           // 0x02099428
EXTERN_C_DECL void  func_02099570(Actor* a, u8 flag);                  // 0x02099570
EXTERN_C_DECL void  func_02099cec(Actor* a);                           // 0x02099CEC
EXTERN_C_DECL void  func_0209a02c(void* fn);                           // 0x0209A02C
EXTERN_C_DECL void  func_0205031c(u8* dst, void* src);                 // 0x0205031C
EXTERN_C_DECL void  func_020768d8(u8* a);                              // 0x020768D8
EXTERN_C_DECL s32   func_02029a44(s32 a);                              // 0x02029A44
EXTERN_C_DECL s32   func_02012bc0(void);                               // 0x02012BC0
EXTERN_C_DECL s32   func_0204c250(void* p, s32 n);                     // 0x0204C250
EXTERN_C_DECL void* func_0204c28c(void* p, s32 n);                     // 0x0204C28C
EXTERN_C_DECL void  operator_delete_array(void* p);                    // 0x0200C748
EXTERN_C_DECL void  __cxa_atexit(void* f, void* p, void* d);          // 0x0200C574
EXTERN_C_DECL s32   func_02094b94(void* self, s16 x, s16 y, s32 flags);// 0x02094B94

// The four thumb helpers reached with `blx` from the big resolvers; they are jump-table
// entries, so dsd has them as labels rather than functions.
EXTERN_C_DECL s32   Thumb_02083c8c(s32 a, s32 b, s32 c);              // 0x02083C8C
EXTERN_C_DECL s32   Thumb_02083c74(s32 a, s32 b, s32 c);              // 0x02083C74
EXTERN_C_DECL s32   Thumb_02083d18(s32 a, s32 b, s32 c);              // 0x02083D18
EXTERN_C_DECL s32   Thumb_02083d30(s32 a, s32 b, s32 c);              // 0x02083D30
EXTERN_C_DECL s32   Thumb_020898b4(void);                             // 0x020898B4
EXTERN_C_DECL void  Thumb_0208a06c(u8* a);                            // 0x0208A06C
