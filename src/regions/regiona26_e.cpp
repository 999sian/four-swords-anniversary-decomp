// Band E of cluster 0x0202A128-0x02030F8C: 0x0202E9C8-0x0202EF7C.
//
// The "scene" object this band walks is the 0x80+ byte record the screen-mode driver in
// regiona26.cpp hands to its per-object helpers.  Fields used here, read straight off the
// disassembly: +0x0B byte, +0x0C word, +0x14 state, +0x15 selector, +0x17/+0x18 timers,
// +0x1C packed flags, +0x2A/+0x2B counters, +0x32/+0x36 fixed-point position, +0x3C flag byte,
// +0x48 callback word, +0x6E countdown, +0x70/+0x74 the 8-byte command record cursor (and its
// spare), +0x78/+0x7A the "wanted" position halfwords and +0x7C/+0x7E its saved copy.
//
// Every field offset here is proven by the byte-exact matches below rather than by assertion:
// a displacement that disagreed with the ROM would change the emitted instruction and the
// function would stop matching.  The one field no function in this band reads (+0x21) is left
// as padding so it cannot drift.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"

extern "C" u16 g_entTick;

extern "C" void data_020d0294(...);
extern "C" s8 data_020d0290[];

extern "C" u8 data_020d020c[];
extern "C" u8 func_02045a8c(...);
extern "C" void data_020d02b4(...);
extern "C" void data_020d02a8(...);
extern "C" u32* GetEntryField(...);
extern "C" void data_020d02cc(...);

extern "C" u32 Rand32(...);
extern "C" void Obj_Commit(...);
extern "C" void F_02084700(...);
extern "C" s32 Ent_GetExitState(...);
extern "C" s32 L_020847f8(...);
extern "C" u8 data_0212c540[];

extern "C" void Obj_SetTile(...);

struct ScnE {
    u8  pad00[0x0b];
    u8  f0b;        // +0x0B
    u32 f0c;        // +0x0C
    u8  pad10[4];
    u8  f14;        // +0x14  state byte
    u8  f15;        // +0x15
    u8  pad16;
    u8  f17;        // +0x17  frame timer
    u8  f18;        // +0x18
    u8  pad19[3];
    // +0x1C  packed flags.  The low two bits are a 2-bit bitfield in the source: 0x0202ECF4
    // reads them back with `^ 1` and emits the `lsl #30 / lsr #30` round trip that only a
    // bitfield read produces; `(w & 3) ^ 1` folds to a single `and` and is two words short.
    union {
        u32 f1c;
        struct { u32 lo : 2; u32 hi : 30; } bf;
    } u1c;
    u8  pad21[9];   // +0x20..+0x28
    u8  f29;        // +0x29
    u8  f2a;        // +0x2A
    u8  f2b;        // +0x2B
    u8  pad2c[2];
    u8  f2e;        // +0x2E
    u8  pad2f[3];
    s16 x;          // +0x32
    u8  pad34[2];
    s16 y;          // +0x36
    u8  pad38[2];
    s16 f3a;        // +0x3A
    u8  f3c;        // +0x3C
    u8  pad3d[0x0b];
    u32 f48;        // +0x48
    u8  pad4c[6];
    u8  f52;        // +0x52
    u8  pad53[0x1b];
    u16 f6e;        // +0x6E
    u32* f70;       // +0x70  command-record cursor
    u32* f74;       // +0x74  its spare
    u16 u78;        // +0x78
    u16 u7a;        // +0x7A
    u16 u7c;        // +0x7C  saved x
    u16 u7e;        // +0x7E  saved y
};

// The second sub-object 0x0202EBE8 allocates: same layout, only four fields are written.
struct ScnSub {
    u8  pad00[0x0b];
    u8  f0b;        // +0x0B
    u8  pad0c[0x26];
    u16 f32;        // +0x32
    u8  pad34[2];
    u16 f36;        // +0x36
    u8  pad38[0x36];
    u16 f6e;        // +0x6E
};

// --- callees ---------------------------------------------------------------------------------
// The live C calls these under their link (symbols.txt) names.
EXTERN_C_DECL u16  F_02076858(u32 a, u8 b, int c);                    // 0x02076858
EXTERN_C_DECL void Ent_RecalcBox(void* e, void* sub);                 // 0x0205031C
EXTERN_C_DECL u16  func_0204bd80(int size);                           // 0x0204BD80
EXTERN_C_DECL void Ent_Free(void* e);                                 // 0x0204BE88
EXTERN_C_DECL void func_0204fd40(void* e);                            // 0x0204FD40
// Band-local spellings of the matched C kept as comments above the asm transcriptions.
EXTERN_C_DECL u8   E5_02045a8c(u8 a);                                 // 0x02045A8C
EXTERN_C_DECL u32  E5_0204d634(u8 a, u8 b);                           // 0x0204D634
EXTERN_C_DECL s32  E5_020847f8(void* e);                              // 0x020847F8
EXTERN_C_DECL u32  E5_Rand32(void);                                   // 0x0208455C thumb
EXTERN_C_DECL void E5_02085980(void* e);                              // 0x02085980 thumb
EXTERN_C_DECL void E5_020859e0(void* e, u8 arg);                     // 0x020859E0 thumb

// --- data read out of this band's literal pools ---------------------------------------------
// Element type follows the ROM's addressing mode, not the address: ldrb -> u8, ldrsb -> s8,
// ldr with lsl #2 -> pointer array.  All three of these sit in 1-based or 3-entry pools; the
// pool word ORDER is source first-use order and is the same as the ROM's (checked).
EXTERN_C_DECL u8   g_e5_020d020c[];  // 0x020D020C  ldrb r1,[r1,r0],      (rand & 3)
EXTERN_C_DECL s8   g_e5_020d0290[];  // 0x020D0290  ldrsb r1,[r1,r2],    signed byte load
EXTERN_C_DECL u32  g_e5_020d0294;    // 0x020D0294  stored into +0x48
EXTERN_C_DECL void (*g_e5_020d02cc[])(void*);  // 0x020D02CC  ldr r1,[r1,r2,lsl #2]
EXTERN_C_DECL u16  g_e5_c5bc16;      // 0x0212C5BC  read as a halfword here

void A26e_0202eb54(ScnE* e);
void A26e_0202ef7c(ScnE* e);

// rom: 0x0202e9c8 A26e_0202e9c8
void A26e_0202e9c8(ScnE* e)
{
    if (--e->f17 != 0)
        return;
    e->f17 = (Rand32() & 0x70) + 0x4b;
    e->f2b = Rand32() & 0x1f;
    e->f2a = e->f2b >> 4;
    Obj_SetTile(e, e->f2a);
    e->f14++;
    e->f0c = 0xe0;
}

// rom: 0x0202ea2c A26e_0202ea2c
//   void A26e_0202ea2c(ScnE* e)
//   {
//       E5_02085980(e);
//       e->f17--;
//       if (e->f17 == 0) {
//           // The ROM branches over the whole body to a block that sits at the end of the
//           // function, so the source shape is a forward jump, not an early return.
//           goto restart;
//       }
//       if ((e->f17 & 0xf) == 0) {
//           u8 d = g_e5_020d020c[E5_Rand32() & 3];
//           e->f2b = (u8)((e->f2b + d) & 0x1f);
//           if (d != 0) {
//               A26e_0202eb54(e);
//           }
//       }
//       if (E5_020847f8(e) == 0) {
//           return;
//       }
//       A26e_0202eb54(e);
//       return;
//   restart:
//       e->f17 = 60;
//       e->f14++;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void A26e_0202ea2c(ScnE* e)
{
    Obj_Commit(e);
    e->f17--;
    if (e->f17 == 0)
        goto restart;
    if ((e->f17 & 0xf) == 0) {
        u8 d = data_020d020c[Rand32() & 3];
        e->f2b = (u8)((e->f2b + d) & 0x1f);
        if (d != 0)
            A26e_0202eb54(e);
    }
    if (L_020847f8(e))
        A26e_0202eb54(e);
    return;
restart:
    e->f17 = 0x3c;
    e->f14++;
}

// rom: 0x0202eabc Calls_fn_0202eb54
extern "C" void func_0202eabc(ScnE* e)
{
    Obj_Commit(e);
    if (--e->f17 == 0) {
        e->f14++;
        Obj_SetTile(e, (u8)(e->f2a + 2));
        return;
    }
    if ((s32)e->f0c > 0x10)
        e->f0c -= 2;
    if (L_020847f8(e))
        A26e_0202eb54(e);
}

// rom: 0x0202eb2c A26e_0202eb2c
//   void A26e_0202eb2c(ScnE* e)
//   {
//       E5_02085980(e);
//       if (e->f29 == 0x80) {
//           e->f17 = 0x3c;
//           e->f14 = 1;
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void A26e_0202eb2c(ScnE* e)
{
    Obj_Commit(e);
    if (e->f29 == 0x80) {
        e->f17 = 0x3c;
        e->f14 = 1;
    }
}

// rom: 0x0202eb54 A26e_0202eb54
//   void A26e_0202eb54(ScnE* e)
//   {
//       u8 v = E5_02045a8c(e->f2b);
//       if (v != 0xff && v != e->f2a) {
//           e->f2a = v;
//           E5_020859e0(e, v);
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void A26e_0202eb54(ScnE* e)
{
    u8 v = func_02045a8c(e->f2b);
    if (v != 0xff && v != e->f2a) {
        e->f2a = v;
        Obj_SetTile(e, v);
    }
}

struct StagePhase540 { u16 pad00; u16 phase; };
// rom: 0x0202eb88 Tail_fn_02084700_0202eb88
extern "C" void func_0202eb88(ScnE* e)
{
    if (((StagePhase540*)data_0212c540)->phase > 1)
        F_02084700(e);
    ((void (**)(ScnE*))data_020d02b4)[Ent_GetExitState(e)](e);
}

// rom: 0x0202ebcc Dispatch_14_0202ebcc
extern "C" void func_0202ebcc(ScnE* e)
{ typedef void (*StateHandler)(ScnE*); ((StateHandler*)data_020d02a8)[((unsigned char*)e)[20]](e); }

// rom: 0x0202ebe8 A26e_0202ebe8
void A26e_0202ebe8(ScnE* e)
{
    void* s = (void*)F_02076858(0x20, 0xff, 0);
    if (s != 0) {
        Ent_RecalcBox(e, s);
    }
    ScnSub* b = (ScnSub*)func_0204bd80(0x1a);
    if (b != 0) {
        Ent_RecalcBox(e, b);
        b->f32 = e->u7c;
        b->f36 = e->u7e;
        b->f0b = e->f0b;
        b->f6e = 720;
    }
    Ent_Free(e);
}

// rom: 0x0202ec58 A26e_0202ec58
//   void A26e_0202ec58(ScnE* e)
//   {
//       e->f18 = E5_Rand32();
//       e->f2e = 6;
//       e->f48 = (u32)&g_e5_020d0294;
//       e->u7c = e->x;
//       e->u7e = e->y;
//       u32* p = (u32*)E5_0204d634(e->f52, e->f0b);
//       e->f70 = p;
//       e->f74 = p;
//       A26e_0202ef7c(e);
//       E5_020859e0(e, 0);
//       if (e->f6e != 0) {
//           e->f14 = 1;
//           e->f3c &= 0x7f;
//           return;
//       }
//       e->f14 = 2;
//       e->u1c.f1c = (e->u1c.f1c & 0xfffffffcu) | 1u;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void A26e_0202ec58(ScnE* e)
{
    e->f18 = Rand32();
    e->f2e = 6;
    e->f48 = (u32)data_020d0294;
    e->u7c = e->x;
    e->u7e = e->y;
    u32* p = GetEntryField(e->f52, e->f0b);
    e->f70 = p;
    e->f74 = p;
    A26e_0202ef7c(e);
    Obj_SetTile(e, 0);
    if (e->f6e != 0) {
        e->f14 = 1;
        e->f3c &= 0x7f;
        return;
    }
    e->f14 = 2;
    e->u1c.f1c = (e->u1c.f1c & 0xfffffffcu) | 1u;
}

// rom: 0x0202ecf4 A26e_0202ecf4
void A26e_0202ecf4(ScnE* e)
{
    e->f6e--;
    if (e->f6e == 0) {
        e->f14 = 2;
        e->u1c.f1c = (e->u1c.f1c & 0xfffffffcu) | 1u;
        e->f3c |= 0x80;
        return;
    }
    if (e->f6e >= 120) {
        return;
    }
    e->u1c.bf.lo = e->u1c.bf.lo ^ 1;
}

// rom: 0x0202ed60 A26e_0202ed60
//   void A26e_0202ed60(ScnE* e)
//   {
//       e->f3a = g_e5_020d0290[((g_e5_c5bc16 + e->f18) & 0x30) >> 4];
//       E5_02085980(e);
//       g_e5_020d02cc[e->f15](e);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void A26e_0202ed60(ScnE* e)
{
    e->f3a = data_020d0290[((g_entTick + e->f18) & 0x30) >> 4];
    Obj_Commit(e);
    ((void (**)(ScnE*))data_020d02cc)[e->f15](e);
}

// rom: 0x0202edb4 Calls_fn_0202ef7c_0202edb4
extern "C" void func_0202edb4(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a >= e->y) {
        e->y = e->u7a;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202ede0 A26e_0202ede0
void A26e_0202ede0(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a < e->y) {
        return;
    }
    if (e->u78 > e->x) {
        return;
    }
    e->x = e->u78;
    e->y = e->u7a;
    A26e_0202ef7c(e);
}

// rom: 0x0202ee20 Calls_fn_0202ef7c_0202ee20
extern "C" void func_0202ee20(ScnE* e)
{
    func_0204fd40(e);
    if (e->u78 <= e->x) {
        e->x = e->u78;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202ee4c A26e_0202ee4c
void A26e_0202ee4c(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a <= e->y && e->u78 <= e->x) {
        e->x = e->u78;
        e->y = e->u7a;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202ee88 Calls_fn_0202ef7c_0202ee88
extern "C" void func_0202ee88(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a <= e->y) {
        e->y = e->u7a;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202eeb4 A26e_0202eeb4
void A26e_0202eeb4(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a > e->y) {
        return;
    }
    if (e->u78 < e->x) {
        return;
    }
    e->x = e->u78;
    e->y = e->u7a;
    A26e_0202ef7c(e);
}

// rom: 0x0202eef4 Calls_fn_0202ef7c_0202eef4
extern "C" void func_0202eef4(ScnE* e)
{
    func_0204fd40(e);
    if (e->u78 >= e->x) {
        e->x = e->u78;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202ef20 A26e_0202ef20
void A26e_0202ef20(ScnE* e)
{
    func_0204fd40(e);
    if (e->u7a >= e->y && e->u78 >= e->x) {
        e->x = e->u78;
        e->y = e->u7a;
        A26e_0202ef7c(e);
    }
}

// rom: 0x0202ef5c Calls_fn_0202ef7c
extern "C" void func_0202ef5c(ScnE* e)
{
    if (--e->f17 == 0)
        A26e_0202ef7c(e);
}

// rom: 0x0202ef7c A26e_0202ef7c
void A26e_0202ef7c(ScnE* e)
{
    if (*(u16*)e->f70 == 0xffff) {
        e->f70 = e->f74;
    }
    u16* rec = (u16*)e->f70;
    if (rec[0] & 0x8000) {
        e->f15 = 8;
        e->f17 = rec[1];
    } else {
        s32 k = (s32)(rec[0] & 0xff) >> 2;
        e->f2b = rec[0];
        e->f15 = k;
        // The eight directions: each diagonal is one axis step plus its neighbour's, so the
        // ROM lays the odd cases out as fall-through heads (7->6, 5->4, 3->2, 1->0).  rec[1]
        // is spelled at every use, not named: e->u78/u7a are u16 stores that may alias a u16
        // load through `rec`, so the ROM reloads it after each store, and a named `d` shares
        // one load and moves the registers.  Switching on the stored e->f15 (rather than
        // `(u8)k`) is what puts the ROM's `and #255` on the index only, while the strb of
        // the field keeps the unmasked k.
        switch (e->f15) {
        case 1:
            e->u78 = e->x + rec[1];
        case 0:
            e->u7a = e->y - rec[1];
            break;
        case 3:
            e->u7a = e->y + rec[1];
        case 2:
            e->u78 = e->x + rec[1];
            break;
        case 5:
            e->u78 = e->x - rec[1];
        case 4:
            e->u7a = e->y + rec[1];
            break;
        case 7:
            e->u7a = e->y - rec[1];
        case 6:
            e->u78 = e->x - rec[1];
            break;
        default:
            break;
        }
        if (rec[2] != 0) {
            e->f0c = rec[2];
        }
    }
    e->f70 = e->f70 + 2;
}
