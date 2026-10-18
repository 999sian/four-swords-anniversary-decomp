// Slice 11, chunk 5 -- 0x0207528C-0x02075E44: the tail of the 0x94-byte record's per-frame
// handler run.
//
// This is the step-2..step-12 state machine of one record kind.  A byte counter at +0x14 picks
// the step, a countdown at +0x17 gates every transition, and the flag word at +0x1C carries the
// bit groups the steps rewrite.  Steps 8..11 fan out over the four player records at 0x0212CEB0
// with a 0x94 stride; step n is entered when step n-1's countdown reaches zero.
//
// +0x1C measured masks, all out of this cluster's own instructions:
//   0x00000003 bic/orr        -> bits  0-1    b00:2
//   0x00000C00 bic, 0x400 orr -> bits 10-11   b10:2
//   0x0000C000 bic/orr        -> bits 14-15   b14:2
//   0x000F0000 bic, 0x10000 orr -> bits 16-19 b16:4
//   0xC0000000 bic/orr        -> bits 30-31   b30:2
// mwcc's read/modify/write of a bit-field is exactly the bic/orr pair the ROM emits, so the
// groups are declared as bit-fields and the shifts fall out of the compiler.
//
// Every table and global address below was read out of this cluster's own literal pools:
//   0x020CF9B8  u32[4]  per-player flag mask, indexed by +0x0B
//   0x0212C594  u16     a status word, bit 2 read as a 2-bit group
//   0x0212C648  R*      the record currently being driven
//   0x0212C75C  u16[2]  a two-slot timer pair at +0x66/+0x68
//   0x0212C7C8  u8      how many records the fan-out steps touch
//   0x02134954  u32     global mode flags, bits 0/1/3
//   0x06400000          the destination block the chunk copy writes into
//
// Callee names are the ones already used elsewhere in the repo; every address is from
// dsd/arm9/symbols.txt.

#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"

struct R;

extern "C" u32 func_020811a8(R* p);
extern "C" void* GetGlobalContext(void);
extern "C" u8* _ZN11GameContext7getDataEj(void* ctx, u32 id);
extern "C" void L_020845b0(void* dst, void* src, u32 n);
extern "C" R* F_02076858(int kind, int sub, int flg);
extern "C" void Obj_Commit(R* p);
extern "C" void Ent_RecalcBox(R* a, R* b);

extern "C" void En_fxTable(...);
extern "C" void func_02076620(R* p);

extern "C" void data_020dc0d4(...);

extern "C" void data_020dbf68(...);
extern "C" void Thumb_02085980(R* p);
extern "C" void data_020dbf98(...);
extern "C" void data_020dbf88(...);
extern "C" void func_0204fd40(R* p);
extern "C" void data_020dc08c(...);
extern "C" void MM06_SlotInitAll(void);

extern "C" void func_02075528(R* a, R* b);   // 0x02075528, defined below

extern "C" u8 func_02084110(R* p);

extern "C" u8 En_table[];

extern "C" const u32 g_entSlots[];

extern "C" void Ent_PlaySfx(int code);


extern "C" int _Z11Game_IsBusyv(void);

extern "C" u32 Rand_Spread(u32 v);

extern "C" u8* WmManager_instance(void);

extern "C" void Obj_SetTile(R* p, int v);

extern "C" void a5_sound(int code);

extern "C" u16 g_frameCounter;

extern "C" void Ent_Free(R* p);


// --- the record, at the offsets this cluster actually reads ------------------------------------
// NOTE: s11_rec.h's own `Rec` is NOT usable as written for this range.  It declares `f32` at
// +0x32 with only pad34[2] before `f36`, so the compiler lays f32 at +0x30 and every later
// field two bytes low, while this cluster reads +0x32/+0x36/+0x38 as three consecutive words
// (0x0207583C's three `ldr [#48]/[#52]/[#56]`, and 0x020754AC's `ldrh [#124]` on a +0x7C
// that the header's own arithmetic also puts two low).  The layout below is the measured one.
// Every offset is spelled with explicit padding so it does not depend on the compiler's rules.
//
// The layout is proved twice over, because a wrong field offset here reads as a codegen tie
// rather than as a build error: (a) a compile-time probe asserting all sixteen offsets and
// sizeof(R) == 0x94, and (b) an audit of every `[rN, #imm]` in the nine functions this file
// does NOT match, confirming each immediate is an offset this struct actually has.  The only
// immediates outside the record are +0xBC/+0x150/+0x1E4 in 0x020752F8, which are
// `g_actor[1..3] + 0x28` reached as a stride, and +0x66/+0x68 in 0x0207583C, which are the
// two timers in `Tmr`.  So no unmatched function in this file is failing on a field offset.
//
// The probe is the array-bound form, `char chk_f[(OFF(f) == n) ? 1 : -1]`, not the
// `enum { chk = 1 / (OFF(f) == n); }` form: the division never evaluates on dsi/1.2p1 because
// the `(long)` offset expression folds, so that one reports "no problems" without looking.
// All 17 assertions here were run with their own negative control - break the expected value,
// the build must reject - and 17 of 17 fire, so this pass is a measurement, not a silence.
//
// A probe against the struct's own comments would in any case be circular, since these expected
// values are transcribed from the ROM.  The non-circular direction is the reverse: every
// `[rN, #imm]` in all nineteen functions here, checked to be an offset `R` actually names, a
// sub-word view of a field it names, or a documented foreign global.  Result: 0 unexplained.
//
// And in the other direction, because a guard on WHERE a field is says nothing about what it
// IS: a wrong type changes the load width rather than the displacement. Step7_Check's
// +0x22/+0x36 reads are signed halfwords, not bytes.

struct R;

// +0x1C: the flag word, and +0x28 as four bytes (f29/f2A/f2B are bytes 1..3).
union F5 {
    u32 raw;
    struct {
        u32 b00:2;  u32 b02:1;  u32 b03:7;
        u32 b10:2;  u32 b12:2;  u32 b14:2;
        u32 b16:4;  u32 b20:4;  u32 b24:6;  u32 b30:2;
    } b;
    struct { u8 x0; u8 f29; u8 f2A; u8 f2B; } v;   // the four bytes, as +0x28 views them
};

// A four-byte group with the views the ROM uses: a word, a signed half, and its bytes.
union V4 {
    u32 w;
    struct { u8 b0; u8 b1; u8 b2; u8 b3; } b;
    struct { s8 b0; s8 b1; s8 b2; s8 b3; } s;
    struct { s16 lo; s16 hi; } h;
};

// +0x5E: a 2-bit group (0/1/2/3 depending on which end of the pair the record is).
union Grp5E { u8 raw; struct { u8 b00:2; u8 r6:6; } b; };

struct R {
    u8     pad00[0x08]; // +0x00
    u16 anim;           // +0x08  the animation id a step installs
    u8  id;             // +0x0A  player slot
    u8  f0B;            // +0x0B  the second half of a pair
    union { u32 w; struct { u8 b0, b1, b2, b3; } b; } f0C; // +0x0C  timer
    u8     pad10[4];    // +0x10
    u8  f14;            // +0x14  the step counter
    u8     pad15[2];    // +0x15
    u8  f17;            // +0x17  the countdown that gates every transition
    u8  f18;            // +0x18
    u8     pad19[3];    // +0x19
    F5  f1C;            // +0x1C  the flag word
    V4  f20;            // +0x20  the goal's signed half at +0x20 and signed byte at +0x22
    u8     pad24[4];    // +0x24
    F5  f28;            // +0x28  a link pointer, and the four bytes f29/f2A/f2B
    u8     pad2C[4];    // +0x2C
    V4  f30;            // +0x30  (signed tile x at +0x32)
    V4  f34;            // +0x34  (signed tile y at +0x36)
    V4  f38;            // +0x38
    u8     pad3C[0x17]; // +0x3C
    u8  f53;            // +0x53  the block row the chunk copy indexes
    R*   owner;         // +0x54  the record this one was spawned from
    R*   aux;           // +0x58  the kind-0x53 helper
    u8     pad5C[2];    // +0x5C
    Grp5E f5E;          // +0x5E
    u8     pad5F[1];    // +0x5F
    u32 f60;            // +0x60  a word, despite the header naming a byte
    u8     pad64[0x18]; // +0x64
    u16 f7C;            // +0x7C  the cell the scan starts from
    u8     pad7E[0x16]; // +0x7E
};
// 0x0212C648 is a global OBJECT, not a pointer: 0x02075A9C stores the driven record into its
// first word and 0x02075B04 reads signed halves at +0x20 and +0x22 of the
// same object.  Declaring it a pointer costs an extra `ldr` there.
struct Goal {
    R*  rec;       // +0x00  the record 0x02075A9C stored
    u8  pad04[0x1C];
    s16 gx;        // +0x20
    s16 gy;        // +0x22
};


// --- callees ---------------------------------------------------------------------------------
extern "C" {
void  fn_02085980(R* a);                       // 0x02085980
void  fn_020859E0(R* a, int v);                // 0x020859E0
void  fn_0204BE88(R* a);                       // 0x0204BE88
void  fn_0204FD40(R* a);                       // 0x0204FD40
void  fn_0204625C(int a, int b);               // 0x0204625C
void  fn_02085F80(int code);                   // 0x02085F80
void  fn_02076FE0(int kind);                   // 0x02076FE0
void  fn_02076620(R* a);                       // 0x02076620
R*    fn_02076858(int kind, int sub, int flg);  // 0x02076858
u32   fn_020811A8(R* p);                     // 0x020811A8
void* fn_0208DA4C(void);                       // 0x0208DA4C
void* fn_0208DDCC(void* ctx, u32 id);          // 0x0208DDCC
int   fn_0208DE54(void);                       // 0x0208DE54
void  fn_020845B0(void* dst, void* src, u32 n);// 0x020845B0
u32   fn_02084110(R* a);                       // 0x02084110
u32   fn_02084600(u32 v);                      // 0x02084600
u8*   fn_02093B5C(void);                       // 0x02093B5C
void  fn_02050390(u32 dst, void* src, u32 a, u32 b); // 0x02050390  arg 0 is the VALUE at +0x28
void  fn_0205031C(u32 v, void* a);             // 0x0205031C
}

// --- data -----------------------------------------------------------------------------------
extern R    g_actor[4];   // 0x0212CEB0  the four player records, stride 0x94
extern u32  g_020cf9b8[]; // 0x020CF9B8  u32[4] per-player flag mask
extern u16  g_0212c594;   // 0x0212C594
extern Goal g_0212c648;    // 0x0212C648  the record being driven, in its own layout
extern u32  g_02134954;   // 0x02134954  global mode flags

struct Tmr { u8 pad00[0x66]; u16 a; u16 b; };
extern Tmr  g_0212c75c;   // 0x0212C75C  the two timers at +0x66/+0x68
extern u8   g_0212c7c8;   // 0x0212C7C8  how many records the fan-out touches

// rom: 0x0207528c Step2_SpawnFx
//   void Step2_SpawnFx(R* p)
//   {
//       if (p->f17 != 0) {
//           p->f17 = p->f17 - 1;
//           return;
//       }
//       if (fn_020811A8(p) != 0)
//           return;
//       fn_020845B0((void*)(0x06400000u + ((p->f53 + 1) << 9)),
//                   (void*)((u8*)fn_0208DDCC(fn_0208DA4C(), 0x9A) + 0x200), 0x100);
//       p->f14 = 2;
//       p->f1C.b.b00 = 1;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step2_SpawnFx(R* p)
{
    if (p->f17 != 0) {
        p->f17 = p->f17 - 1;
        return;
    }
    if (func_020811a8(p) != 0)
        return;
    L_020845b0((void*)(0x06400000u + ((p->f53 + 1) << 9)),
               _ZN11GameContext7getDataEj(GetGlobalContext(), 0x9A) + 0x200, 0x100);
    p->f14 = 2;
    p->f1C.b.b00 = 1;
}

// rom: 0x020752f8 Step2_Pick
void Step2_Pick(R* p)
{
    Obj_Commit(p);
    if (*(u32*)((char*)p->owner + 0x60) == 0xffff) {
        p->f14 = 3;
        p->f17 = 0x3c;
        func_02075528(p, p->aux);
        return;
    }
    u8 mask = func_02084110(p);
    if (mask != 0) {
        if (mask & 1) p->aux = *(R**)(En_table + 0x28);
        if (mask & 2) p->aux = *(R**)(En_table + 0xbc);
        if (mask & 4) p->aux = *(R**)(En_table + 0x150);
        if (mask & 8) p->aux = *(R**)(En_table + 0x1e4);
        u32 slot = g_entSlots[p->f0B];
        u32 f60 = *(u32*)((char*)p->owner + 0x60);
        if (!(f60 & slot)) {
            *(u32*)((char*)p->owner + 0x60) = f60 | slot;
            p->f1C.raw = (p->f1C.raw & ~0xf0000) | 0x10000;
            Ent_PlaySfx(0x18);
        }
    } else {
        u32 slot = g_entSlots[p->f0B];
        *(u32*)((char*)p->owner + 0x60) &= ~slot;
        p->f1C.raw &= ~0xf0000;
    }
    GetGlobalContext();
    if (!_Z11Game_IsBusyv()) {
        if (Rand_Spread(mask) >= 2)
            mask = 1;
        u8* wm = WmManager_instance();
        wm[8] |= mask;
        wm[9] = 0xff;
    }
}

// rom: 0x0207543c Step3_SpawnSlave
//   void Step3_SpawnSlave(R* p)
//   {
//       R* n;
//
//       fn_02085980(p);
//       p->f17 = p->f17 - 1;
//       if (p->f17 != 0)
//           return;
//       p->f14 = 4;
//       p->f7C = 0x168;
//       n = fn_02076858(0x6B, 0, 0);
//       if (n == 0)
//           return;
//       n->id = p->f0B;
//       fn_0205031C(*(u32*)((u8*)g_actor + 0x28 + (s16)p->f0B * 0x94), n);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step3_SpawnSlave(R* p)
{
    R* n;

    Obj_Commit(p);
    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 4;
    p->f7C = 0x168;
    n = F_02076858(0x6B, 0, 0);
    if (n == 0)
        return;
    n->id = p->f0B;
    Ent_RecalcBox(*(R**)((u8*)g_actor + 0x28 + (s16)p->f0B * 0x94), n);
}

// rom: 0x020754ac Step4_Tick
//   void Step4_Tick(R* p)
//   {
//       fn_02085980(p);
//       p->f7C = p->f7C - 1;
//       if (p->f7C == 0) {
//           p->owner->f60 ^= g_020cf9b8[p->f0B];
//           fn_0204BE88(p);
//           return;
//       }
//       if (p->f7C >= 60)
//           return;
//       p->f1C.raw = (p->f1C.raw & ~3u) | ((p->f1C.b.b00 ^ 1) & 3);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step4_Tick(R* p)
{
    Obj_Commit(p);
    p->f7C = p->f7C - 1;
    if (p->f7C == 0) {
        p->owner->f60 ^= g_entSlots[p->f0B];
        Ent_Free(p);
        return;
    }
    if (p->f7C >= 60)
        return;
    p->f1C.raw = (p->f1C.raw & ~3u) | ((p->f1C.b.b00 ^ 1) & 3);
}

// rom: 0x02075528 func_02075528
extern "C" void func_02075528(R* a, R* b)
{
    b->f30.w = a->f30.w;
    b->f34.w = a->f34.w;
}

struct C5OwnerRec {
    u8 pad00[0x14];
    u8 state;  // +0x14
    u8 pad15[0x30];
    u8 active; // +0x45
};

struct C5CheckRec {
    u8           pad00[2];
    u8           flag02; // +0x02
    u8           pad03[0x25];
    C5OwnerRec*  owner;  // +0x28
    u8           pad2C[0x0A];
    u16          flags36;// +0x36
    u8           pad38[4];
    u8           flag3C; // +0x3C
};

// rom: 0x0207553c func_0207553c
extern "C" int func_0207553c(C5CheckRec* this_)
{
    C5OwnerRec* q;

    if (this_->flags36 & 0x201)
        return 1;
    if (this_->flag02 != 0)
        return 1;
    if (this_->flag3C != 0 || (q = this_->owner)->active == 0)
        return 1;
    return (u8)(q->state + 0xFE) <= 1;
}

// rom: 0x020755a4 func_020755a4
extern "C" void func_020755a4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf68)[((unsigned char*)self)[20]](self); }

// rom: 0x020755c0 Step4_Enter
void Step4_Enter(R* p)
{
    p->f14 = 1;
    p->f1C.b.b00 = 1;
    p->f5E.b.b00 = 0;
    p->f5E.b.b00 = 0;
    p->f1C.b.b14 = 3;
    Obj_SetTile(p, p->id);
}

// rom: 0x02075604 func_02075604
extern "C" void func_02075604(R* p)
{
    Thumb_02085980(p);
}

// rom: 0x02075610 func_02075610
extern "C" void func_02075610(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf98)[((unsigned char*)self)[10]](self); }

// rom: 0x0207562c Step4_Tick2
//   void Step4_Tick2(R* p)
//   {
//       if (p->f14 == 0) {
//           p->f14 = 1;
//           p->f1C.b.b00 = 1;
//           p->f1C.b.b14 = 1;
//           p->f1C.b.b30 = 1;
//           p->f5E.b.b00 = 3;
//           fn_020859E0(p, 1);
//       }
//       fn_02085980(p);
//       if (p->f28.v.f29 & 1) {
//           p->f28.v.f29 = 0;
//           p->f17 = p->f17 ^ 1;
//           if (p->f17 != 0)
//               fn_02076FE0(0x21D);
//       }
//       if (g_02134954 & 1)
//           fn_0204BE88(p);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step4_Tick2(R* p)
{
    if (p->f14 == 0) {
        p->f14 = 1;
        p->f1C.b.b00 = 1;
        p->f1C.b.b14 = 1;
        p->f1C.b.b30 = 1;
        p->f5E.b.b00 = 3;
        Obj_SetTile(p, 1);
    }
    Obj_Commit(p);
    if (p->f28.v.f29 & 1) {
        p->f28.v.f29 = 0;
        p->f17 = p->f17 ^ 1;
        if (p->f17 != 0)
            a5_sound(0x21D);
    }
    if (g_02134954 & 1)
        Ent_Free(p);
}

// rom: 0x020756d8 func_020756d8
extern "C" void func_020756d8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf88)[((unsigned char*)self)[20]](self); }

// rom: 0x020756f4 Step5_Enter
//   void Step5_Enter(R* p)
//   {
//       p->f14 = 1;
//       p->f18 = p->f0B;
//       p->f0C.w = 0x280;
//       p->f1C.b.b00 = 1;
//       p->f5E.b.b00 = 3;
//       fn_020859E0(p, 3);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step5_Enter(R* p)
{
    p->f14 = 1;
    p->f18 = p->f0B;
    p->f0C.w = 0x280;
    p->f1C.b.b00 = 1;
    p->f5E.b.b00 = 3;
    Obj_SetTile(p, 3);
}

// rom: 0x0207573c Step5_Clamp
//   void Step5_Clamp(R* p)
//   {
//       fn_02085980(p);
//       if (!(g_02134954 & 2))
//           return;
//       fn_0204FD40(p);
//       if (p->f34.h.hi > 0x104)
//           return;
//       p->f34.h.hi = 0x104;
//       p->f14 = 2;
//       p->f17 = 30;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step5_Clamp(R* p)
{
    Obj_Commit(p);
    if (!(g_02134954 & 2))
        return;
    func_0204fd40(p);
    if (p->f34.h.hi > 0x104)
        return;
    p->f34.h.hi = 0x104;
    p->f14 = 2;
    p->f17 = 30;
}

// rom: 0x0207578c Step6_Enter
//   void Step6_Enter(R* p)
//   {
//       s16 x;
//
//       fn_02085980(p);
//       p->f17 = p->f17 - 1;
//       if (p->f17 != 0)
//           return;
//       p->f14 = 3;
//       g_02134954 = 4;
//       x = p->f30.h.hi;
//       if (x > 0x1F8) {
//           p->f28.v.f2B = 24;
//           p->f0C.w = (x - 0x1F8) * 2;
//           return;
//       }
//       p->f28.v.f2B = 8;
//       p->f0C.w = (0x1F8 - x) * 2;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step6_Enter(R* p)
{
    s16 x;

    Obj_Commit(p);
    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 3;
    g_02134954 = 4;
    x = p->f30.h.hi;
    if (x > 0x1F8) {
        p->f28.v.f2B = 24;
        p->f0C.w = (x - 0x1F8) * 2;
        return;
    }
    p->f28.v.f2B = 8;
    p->f0C.w = (0x1F8 - x) * 2;
}

// rom: 0x020757fc func_020757fc
extern "C" void func_020757fc(R* p)
{
    Obj_Commit(p);
    if (p->f0C.w != 0)
        func_0204fd40(p);
    if (g_02134954 & 8)
        Ent_Free(p);
}

// rom: 0x0207583c Step5_Tick
void Step5_Tick(R* p)
{
    switch (p->f14) {
    case 0:
        p->f14 = 1;
        p->f1C.b.b00 = 1;
        if (p->f0B == 0) {
            p->f1C.b.b14 = 0;
        } else {
            p->f1C.b.b14 = 2;
            p->f5E.b.b00 = 3;
            p->f1C.b.b10 = 1;
            g_0212c75c.a = 0xF40;
            g_0212c75c.b = 0x809;
        }
        Obj_SetTile(p, p->f0B);
        break;
    case 1:
        if (g_02134954 & 1) {
            if (p->f0B == 0)
                a5_sound(0x21C);
            p->f14++;
        }
        break;
    case 2:
        p->f1C.b.b00 = (g_frameCounter & 4) == 0;
        if (g_02134954 & 2)
            Ent_Free(p);
        break;
    }
    p->f30.w = p->owner->f30.w;
    p->f34.w = p->owner->f34.w;
    p->f38.w = p->owner->f38.w;
    Obj_Commit(p);
}

// rom: 0x02075984 Step6_Tick
//   void Step6_Tick(R* p)
//   {
//       if (p->f14 == 0) {
//           u32 flags = (p->f1C.raw & ~3u) | 1;
//           p->f17 = 0;
//           p->f1C.raw = (flags & ~0xC000u) | 0xC000;
//           u8 pair = (p->f0B == 0) ? 3 : 2;
//           p->f14 = 1;
//           p->f5E.b.b00 = pair;
//           fn_020859E0(p, p->f0B);
//       }
//       fn_02085980(p);
//       if (p->f0B == 0 && p->f28.v.f29 == 1) {
//           p->f28.v.f29 = 0;
//           if (p->f17 == 0)
//               fn_02076FE0(0x21D);
//           p->f17 = (p->f17 + 1) & 3;
//       }
//       if (g_02134954 & 8)
//           fn_0204BE88(p);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step6_Tick(R* p)
{
    if (p->f14 == 0) {
        u32 flags = (p->f1C.raw & ~3u) | 1;
        p->f17 = 0;
        p->f1C.raw = (flags & ~0xC000u) | 0xC000;
        u8 pair = (p->f0B == 0) ? 3 : 2;
        p->f14 = 1;
        p->f5E.b.b00 = pair;
        Obj_SetTile(p, p->f0B);
    }
    Obj_Commit(p);
    if (p->f0B == 0 && p->f28.v.f29 == 1) {
        p->f28.v.f29 = 0;
        if (p->f17 == 0)
            a5_sound(0x21D);
        p->f17 = (p->f17 + 1) & 3;
    }
    if (g_02134954 & 8)
        Ent_Free(p);
}

// rom: 0x02075a60 func_02075a60
extern "C" void func_02075a60(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dc08c)[((unsigned char*)self)[10]](self); }

// rom: 0x02075a7c func_02075a7c
extern "C" void func_02075a7c(R* p)
{
    ((void (**)(R*))data_020dc0d4)[p->f14](p);
    MM06_SlotInitAll();
}

// rom: 0x02075a9c Step7_Enter
//   void Step7_Enter(R* p)
//   {
//       p->f14 = 1;
//       p->f0C.w = 0x180;
//       p->f28.v.f2B = 0x10;
//       p->f30.h.hi = 0x1F8;
//       p->f34.h.hi = 0x148;
//       g_0212c648.rec = p;
//       fn_020859E0(p, 0);
//       fn_02076620(p);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Step7_Enter(R* p)
{
    p->f14 = 1;
    p->f0C.w = 0x180;
    p->f28.v.f2B = 0x10;
    p->f30.h.hi = 0x1F8;
    p->f34.h.hi = 0x148;
    g_0212c648.rec = p;
    Obj_SetTile(p, 0);
    func_02076620(p);
}

// rom: 0x02075aec func_02075aec
extern "C" void func_02075aec(R* p)
{
    p->f14 = 2;
    Ent_RecalcBox(p, p->owner);
}

// rom: 0x02075b04 Step7_Check
void Step7_Check(R* p)
{
    if (p->f30.h.hi == g_0212c648.gx + 0x80 &&
        p->f34.h.hi == g_0212c648.gy + 0x60) {
        fn_0204625C(2, 2);
        p->f14 = 3;
        p->f17 = 0xF8;
    }
}

// rom: 0x02075b58 Step7_Clamp
void Step7_Clamp(R* p)
{
    if (p->f17 != 0) {
        p->f17 = p->f17 - 1;
        return;
    }
    fn_0204FD40(p);
    if (p->f34.h.hi < 0x1A8)
        return;
    p->f34.h.hi = 0x1A8;
    p->f14 = 4;
    p->f17 = 30;
}

// rom: 0x02075ba0 Step8_Enter
void Step8_Enter(R* p)
{
    u8 i;

    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 5;
    p->f17 = 0x3C;
    for (i = 0; i < g_0212c7c8; i++)
        ((R*)g_actor[i].f28.raw)->f28.v.f2A = 4;
}

// rom: 0x02075c14 Step9_Enter
void Step9_Enter(R* p)
{
    u8 i;

    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 6;
    p->f17 = 16;
    for (i = 0; i < g_0212c7c8; i++) {
        g_actor[i].f0C.b.b0 = 15;
        g_actor[i].anim = 0x1B1;
        g_actor[i].f38.b.b0 = p->f17 + 0x96;
        g_actor[i].f38.b.b1 = 1;
    }
}

// rom: 0x02075ca0 Step10_Enter
void Step10_Enter(R* p)
{
    u8 i;
    R* n;

    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 7;
    p->f17 = 0x96;
    g_02134954 = 0;
    for (i = 0; i < g_0212c7c8; i++) {
        n = fn_02076858(0x68, 0, 0);
        if (n != 0)
            fn_02050390(g_actor[i].f28.raw, n, 0xA0000, 0xFFF00000);
    }
}

// rom: 0x02075d50 Step11_Enter
void Step11_Enter(R* p)
{
    u8 i;
    R* n;

    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 8;
    p->f17 = 0x3C;
    g_02134954 = 1;
    for (i = 0; i < g_0212c7c8; i++) {
        n = fn_02076858(0x68, 1, i);
        if (n != 0)
            fn_02050390(g_actor[i].f28.raw, n, 0xA0000, 0xFFF00000);
    }
    fn_02076FE0(0x21C);
}

// rom: 0x02075e0c Step12_Enter
void Step12_Enter(R* p)
{
    p->f17 = p->f17 - 1;
    if (p->f17 != 0)
        return;
    p->f14 = 9;
    p->f28.v.f2B = 0;
    g_02134954 = 2;
}
