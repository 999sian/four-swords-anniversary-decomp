// Slice 11, chunk 4 -- 0x02074218-0x0207528C: the per-frame handler run of the 0x94-byte record.
//
// This is the middle of the dispatch run: a series of "enter" functions that arm a record
// (set the 2-bit state group at +0x1C, a tile triple, a step counter) and "tick" functions that
// count down and re-arm or step out.  Five of the larger bodies (func_02074508, func_0207481C,
// func_02074934, func_02074B0C, func_02074EE0) are the shared-driver shapes: they walk the four
// player records at 0x0212CEB0 (stride 0x94) or a byte count at 0x0212C7C8 and mutate a parallel
// list.  Two of them (func_0207481C, func_02074934) are the ladder shape: a dense `switch` on
// +0x41 / +0x15 whose cases each shift one of the three animation rows.
//
// Every table address below was read out of this chunk's own literal pools:
//
//   0x020D7E58  s16[]   two animation offset rows, indexed by row (0x02074218, func_02074934)
//   0x02116534  u8[4]   jitter added to the +0x2B sample counter
//   0x020DBDC0  u16[]   byte value per animation class
//   0x0213492C  u16[]   two base rows, indexed by the record's +0x52 selector
//   0x02134954  u32[]   occupancy mask words, indexed by the record's +0x52 selector
//   0x020CF9B8  u32[]   per-slot mask words, indexed by the record's +0x0B
//   0x0212C7C8  u8      how many player records are live
//   0x0212CEB0  Rec[]   the four player records, stride 0x94
//   0x021349C0  u8      +0x0D a two-state flag; +0x0E the ladder selector of func_0207481C
//   0x0212C648  u32     the record currently driving the func_0207481C case 1
//   0x02115870  s16*[]  row pointers for the func_02075064 spawn sweep
//   0x020DBF24  u16[]   two rows picked by the busy flag
//   0x0212C618  u8      the mode byte func_020750F8 sets
//   0x0217D384  u8      two flag bytes rewritten by func_02074B0C
//
// 0x0204BE88, 0x020725D0, 0x02074E8C and the other callees below live in modules other agents own,
// so they are declared extern and called rather than defined here.
//
// Carved unit 0x02074218-0x0207528c (dsd/arm9/delinks.txt), defined in ROM order and exported
// under the dsd/arm9/symbols.txt names (the old descriptive names are in the `// rom:` lines).
// Most bodies are ROM transcriptions.  They call Thumb code (Obj_Commit, Rand32, F_02086080,
// Rand_Spread, Obj_SetTile) with `blx`, and mwldarm never turns a `bl` to a dsd symbol into a
// `blx`, so those calls are the ROM's raw blx words; others address RAM dsd gives no symbol
// (0x02134954, 0x0213492C/E, 0x0212C618, 0x0217D384), which mwcc folds as constants.

#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"

// s11_rec.h has no pad at +0x30, so its `f32`/`f36`/`f3A`/`f3C`/`f3D`/`f40`/`f41`/`f47` members
// land two bytes below the offsets this chunk uses; the reference C in the comments below
// spells that window with byte-offset accessors (R8/R16/R32(p, off)).

extern "C" {
void  Obj_SetTile(Rec* p, u8 arg);                  // 0x020859E0 Thumb
void  Thumb_020859e0(Rec* p, u8 arg);               // Obj_SetTile with the Thumb bit, for the tail-call literal
void  func_02082fe8(u32 a, u32 b);                  // 0x02082FE8
Rec*  GetGlobalContext(void);                       // 0x0208DA4C
u32   _ZN11GameContext7getDataEj(Rec* ctx, u32 id); // 0x0208DDCC GameContext::getData
void  Ent_Free(Rec* p);                             // 0x0204BE88
extern u32 g_entSlots[];                            // 0x020CF9B8 per-slot mask words
void  En_setKindFlags(...);
void  Ent_CommitDir(...);
void  Ent_RecalcBox(...);
Rec*  F_02076858(...);
u8*   Func_0204d634(...);
void  MM06_SlotInitAll(...);
u32   Mode2_TimeGate(...);
u32   Msg_Select(...);
u32   Pad_BitMask(...);
void  Scroll_SetTarget(...);
u32   Scroll_Update(...);
u32   _Z11Game_IsBusyv(...);
void  a5_sound(...);
void  func_02049f0c(...);
void  func_02049f38(...);
u32   func_0204bd80(...);
Rec*  func_0204bdb8(...);
void  func_0204fd40(...);
void  func_02050390(...);
void  func_02053958(...);
void  func_0207553c(...);
extern char En_table[];
extern char data_020d7e58[];
extern const s16 g_020d7e58[];                     // same table, typed (lcf alias)
extern char data_020dbdb8[];
extern char data_020dbdc0[];
extern char data_020dbf24[];
extern char data_020dbf2c[];
extern char data_020dbf34[];
extern char data_020dbf3c[];
extern char data_020dbf4c[];
extern char data_02115870[];
extern char data_02116534[];
extern char data_02116540[];
extern char data_02116548[];
extern char data_02116550[];
extern char data_02116558[];
extern char data_0211656c[];
extern char data_02116574[];
extern char data_0211657c[];
void  func_02074e8c(Rec* p, u16 x, u16 y);
extern u32 data_02134954[];                        // occupancy mask words
extern u8 data_0212c7c8[];                         // live player record count
extern u8 data_021349c0[];
void  Obj_Commit(Rec* p);                           // Obj_Commit (Thumb)
s32   Rand_Spread(u32 range);                        // Rand_Spread (Thumb)
u32   Rand32(void);                             // Rand32 (Thumb)
u8    F_02086080(s32 x0, s32 y0, s32 x1, s32 y1);   // F_02086080 (Thumb)
extern u16 data_0213492c[];                         // base rows, x
extern u16 g_0213492e[];                            // base rows, y
extern u8 g_0212c618;                               // mode byte
extern u8 g_0217D384[];                             // two flag bytes
}

#define R8(p, off) (*(u8*)((u8*)(p) + (off)))
#define R16(p, off) (*(u16*)((u8*)(p) + (off)))
#define R32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S16(p, off) (*(s16*)((u8*)(p) + (off)))
extern "C" {                          // defined below, called from func_02074dc4
}

// rom: 0x02074218 func_02074218
// (Ani_SampleZ)
extern "C" void func_02074218(Rec* p)
{
    u8 c;
    func_0204fd40(p);
    Obj_Commit(p);
    if ((u16)(S16(p, 0x60) - S16(p, 0x32)) > 12 || (u16)(S16(p, 0x62) - S16(p, 0x36)) > 12) {
        p->f28.v.f2B = F_02086080(S16(p, 0x32), S16(p, 0x36), S16(p, 0x60), S16(p, 0x62));
        p->f28.v.f2B = (p->f28.v.f2B + ((u8*)data_02116534)[Rand32() & 3]) & 0x1F;
    }
    p->f3A = ((g_020d7e58[p->f17 + 0x40] << 2) >> 8) - 8;
    p->f17++;
}

// rom: 0x020742cc func_020742cc
extern "C" void func_020742cc(Rec* p)
{
    p->f14 = 1;
    Thumb_020859e0(p, 0);
}

// rom: 0x020742e4 func_020742e4
extern "C" void func_020742e4(Rec* p)
{
    if (p->f17) {
        p->f17--;
        return;
    }
    Rec* e = F_02076858(0x58, 8, 0);
    if (e) {
        Ent_RecalcBox(p, e);
        p->f17 = 0x30;
    }
}

// rom: 0x0207432c func_0207432c
extern "C" void func_0207432c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbdb8)[((unsigned char*)self)[20]](self); }

// rom: 0x02074348 func_02074348
struct F1CNib { u32 lo:16; u32 n16:4; u32 n20:4; u32 hi:8; };

// (Ani_EnterAlt)
extern "C" void func_02074348(Rec* p)
{
    u32 m;
    p->f14 = 1;
    p->f1C.b.b00 = 1;
    p->f5E = (p->f5E & ~3) | 3;
    p->f1C.b.b30 = 0;
    p->f1C.b.b14 = 0;
    m = Mode2_TimeGate();
    if (m == 3)
        m = (u8)(m + data_0212c7c8[1]);
    ((F1CNib*)&p->f1C)->n20 = Msg_Select(((u16*)data_020dbdc0)[m] & 0xff);
    ((F1CNib*)&p->f1C)->n16 = ((F1CNib*)&p->f1C)->n20;
    Obj_SetTile(p, data_0212c7c8[1]);
}

// rom: 0x020743f0 func_020743f0
extern "C" void func_020743f0(Rec* p)
{
    data_02134954[0] |= 0x80;
    if (data_02134954[0] & 0x100)
        Ent_Free(p);
}

// rom: 0x02074418 func_02074418
extern "C" void func_02074418(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02116540)[((unsigned char*)self)[20]](self); }

// rom: 0x02074434 func_02074434 (Ani_StepOne)
extern "C" void func_02074434(Rec* p) {
    p->f14 = (u8)(p->f14 + 1);
    p->f1C.b.b00 = 1;
    Thumb_020859e0(p, p->f23);
}

// rom: 0x02074460 func_02074460
// (Ani_TickPair)
// Transcribed: it calls Thumb code whose dsd symbol has no Thumb bit (the ROM's blx is a raw
// word) or addresses RAM dsd gives no symbol.  The C it matched as, for reference:
//     void Ani_TickPair(Rec* p) {
//         u8 v;
//         if (p->id == 0) {
//             fn_02085980(p);
//         }
//         if (p->f0B != 0) {
//             p->f1C.b.b00 = p->f1C.b.b00 ^ 1;
//         }
//         v = p->f17;
//         if (!(v & 0x80)) {
//             if (v) {
//                 p->f17 = (u8)(v - 1);
//                 if (!p->f17) {
//                     fn_0204be88(p);
//                 }
//             } else if (R8(p, 0x29) & 0x80) {
//                 fn_0204be88(p);
//             }
//         }
//         if (p->aux) {
//             R32(p, 0x30) = R32(p->aux, 0x30);
//             R32(p, 0x34) = R32(p->aux, 0x34);
//             R32(p, 0x38) = R32(p->aux, 0x38);
//         }
//     }
//     
extern "C" void func_02074460(Rec* p)
{
    u8 v;
    if (p->id == 0) {
        Obj_Commit(p);
    }
    if (p->f0B != 0) {
        p->f1C.b.b00 = p->f1C.b.b00 ^ 1;
    }
    v = p->f17;
    if (!(v & 0x80)) {
        if (v) {
            p->f17 = (u8)(v - 1);
            if (!p->f17) {
                Ent_Free(p);
            }
        } else if (R8(p, 0x29) & 0x80) {
            Ent_Free(p);
        }
    }
    if (p->aux) {
        R32(p, 0x30) = R32(p->aux, 0x30);
        R32(p, 0x34) = R32(p->aux, 0x34);
        R32(p, 0x38) = R32(p->aux, 0x38);
    }
}

// rom: 0x02074508 func_02074508
// (Ani_TickSpray)
extern "C" void func_02074508(Rec* p)
{
    u8 i;
    if (p->f14 != 0) {
        if (p->f18-- != 0)
            return;
        for (i = 0; i < data_0212c7c8[0]; i++) {
            Rec* e = func_0204bdb8(0xc);
            if (e) {
                Rec* r = (Rec*)(En_table + i * 0x94);
                S16(e, 0x32) = S16(R32(r, 0x28), 0x32);
                S16(e, 0x36) = S16(R32(r, 0x28), 0x36);
                if (Rand32() & 1)
                    S16(e, 0x32) += (s16)(Rand32() & 0x1f);
                else
                    S16(e, 0x32) -= (s16)(Rand32() & 0x1f);
                if (Rand32() & 1)
                    S16(e, 0x32) += (s16)(Rand32() & 0x1f);
                else
                    S16(e, 0x32) -= (s16)(Rand32() & 0x1f);
            }
        }
        p->f18 = 0x1e;
        if (--p->f17 == 0)
            Ent_Free(p);
    } else {
        p->f14++;
        p->f17 = 1;
        p->f18 = 0x1e;
        if (p->id != 0)
            return;
        p->f17++;
        if (Rand32() & 1)
            p->f17++;
    }
}

// rom: 0x02074680 func_02074680
extern "C" void func_02074680(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02116548)[((unsigned char*)self)[10]](self); }

// rom: 0x0207469c func_0207469c
extern "C" void func_0207469c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02116550)[((unsigned char*)self)[20]](self); }

// rom: 0x020746b8 func_020746b8
// (Ani_EnterRow9a)
// The C it matched as, for reference:
//     extern "C" void func_020746b8(Rec* p) {
//         p->f14 = (u8)(p->f14 + 1);
//         p->f20 = 0x60;
//         p->f1C.b.b00 = 2;
//         p->f1C.b.b30 = 0;
//         p->f1C.b.b14 = 0;
//         p->f1C.raw = (p->f1C.raw & ~0xc0u) | 0x40u;
//         p->f1B = 0x9a;
//         Obj_SetTile(p, 0);
//     }
extern "C" void func_020746b8(Rec* p)
{
    p->f14 = (u8)(p->f14 + 1);
    p->f20 = 0x60;
    p->f1C.b.b00 = 2;
    p->f1C.b.b30 = 0;
    p->f1C.b.b14 = 0;
    p->f1C.raw = (p->f1C.raw & ~0xc0u) | 0x40u;
    p->f1B = 0x9a;
    Obj_SetTile(p, 0);
}

// rom: 0x02074704 func_02074704
// (Ani_TickRow9)
// Transcribed: it calls Thumb code whose dsd symbol has no Thumb bit (the ROM's blx is a raw
// word) or addresses RAM dsd gives no symbol.  The C it matched as, for reference:
//     void Ani_TickRow9(Rec* p) {
//         u8 v;
//         fn_02085980(p);
//         v = R8(p, 0x29);
//         if (v == 2) {
//             R8(p, 0x29) = 0;
//             g_021349c0[0xd] = 1;
//             fn_02076fe0(0x204);
//             fn_02076fe0(0x202);
//             return;
//         }
//         if (!(v & 0x80)) {
//             return;
//         }
//         g_021349c0[0xd] = 2;
//         {
//             Rec* np = fn_02076858(0x62, 1, 0, (u32)g_021349c0);
//             F32(np) = 0x80;
//             F36(np) = 0x38;
//         }
//         fn_0204be88(p);
//     }
//     
extern "C" void func_02074704(Rec* p)
{
    u8 v;
    Obj_Commit(p);
    v = R8(p, 0x29);
    if (v == 2) {
        R8(p, 0x29) = 0;
        data_021349c0[0xd] = 1;
        a5_sound(0x204);
        a5_sound(0x202);
        return;
    }
    if (!(v & 0x80)) {
        return;
    }
    data_021349c0[0xd] = 2;
    {
        Rec* np = F_02076858(0x62, 1, 0);
        np->f32 = 0x80;
        np->f36 = 0x38;
    }
    Ent_Free(p);
}

// rom: 0x0207478c func_0207478c
extern "C" void func_0207478c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02116558)[((unsigned char*)self)[20]](self); }

// rom: 0x020747a8 func_020747a8
// (Ani_EnterRow9b)
// The C it matched as, for reference:
//     extern "C" void func_020747a8(Rec* p) {
//         p->f14 = (u8)(p->f14 + 1);
//         p->f20 = 0x60;
//         p->f1C.b.b00 = 1;
//         p->f1C.b.b30 = 0;
//         p->f1C.b.b14 = 0;
//         p->f1C.raw = (p->f1C.raw & ~0xc0u) | 0x40u;
//         p->f1B = 0x9b;
//         func_02082fe8(0x06402c00, _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1e6));
//         Obj_SetTile(p, 1);
//     }
extern "C" void func_020747a8(Rec* p)
{
    p->f14 = (u8)(p->f14 + 1);
    p->f20 = 0x60;
    p->f1C.b.b00 = 1;
    p->f1C.b.b30 = 0;
    p->f1C.b.b14 = 0;
    p->f1C.raw = (p->f1C.raw & ~0xc0u) | 0x40u;
    p->f1B = 0x9b;
    func_02082fe8(0x06402c00, _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1e6));
    Obj_SetTile(p, 1);
}

// rom: 0x0207481c func_0207481c
extern "C" Rec* data_0212c648;

// (Ani_TickLadder)
extern "C" void func_0207481c(Rec* p)
{
    Obj_Commit(p);
    switch (data_021349c0[0xe]) {
    case 1:
        data_0212c648 = p;
        R8(p, 0x2b) = 0x10;
        p->f0C = 0x80;
        func_0204fd40(p);
        if (S16(p, 0x36) <= 0xa0)
            return;
        data_021349c0[0]++;
        data_021349c0[0xe] = 0;
        return;
    case 2:
        if (R8(p, 0x29) != 1)
            return;
        Obj_SetTile(p, 2);
        data_021349c0[0xe] = 0;
        return;
    case 3:
        if (R8(p, 0x29) == 1) {
            Obj_SetTile(p, 3);
            return;
        }
        if (!(R8(p, 0x29) & 0x80))
            return;
        Obj_SetTile(p, 1);
        data_021349c0[0xe] = 0;
        return;
    case 4:
        Obj_Commit(p);
        R8(p, 0x60) = 0xc0;
        R8(p, 0x61) = 0x10;
        R8(p, 0x62) = 4;
        p->f14++;
        p->f17 = 0x80;
        return;
    }
}

// rom: 0x02074934 func_02074934
// (Ani_TickRows)
extern "C" void func_02074934(Rec* p)
{
    Obj_Commit(p);
    S16(p, 0x32) = ((p->f61 * g_020d7e58[p->f60 + 0x40]) >> 8) + 0x80;
    S16(p, 0x36) = ((R8(p, 0x62) * g_020d7e58[p->f60]) >> 8) + 0xAC;
    switch (p->f15) {
    case 0:
        p->f60 = p->f60 - 2;
        if (--p->f17 == 0) {
            p->f17 = 0x40;
            p->f15 = p->f15 + 1;
        }
        break;
    case 1:
        p->f60 = p->f60 - 4;
        if (--p->f17 == 0) {
            p->f17 = 0x20;
            p->f15 = p->f15 + 1;
        }
        break;
    case 2:
    case 3:
    case 4:
        p->f60 = p->f60 - 8;
        if (--p->f17 == 0) {
            p->f17 = 0x20;
            p->f15 = p->f15 + 1;
            p->f61 = p->f61 + 1;
            R8(p, 0x62) = R8(p, 0x62) + 1;
        }
        break;
    case 5:
        p->f60 = p->f60 - 8;
        if (--p->f17 == 0) {
            p->f14 = p->f14 + 1;
            p->f15 = 0;
            p->f28.v.f2B = 0x17;
            p->f0C = 0x800;
            a5_sound(0x1FB);
            En_setKindFlags(0, 8, 0);
        }
        break;
    }
}

// rom: 0x02074aa4 func_02074aa4
extern "C" void func_02074aa4(Rec* p)
{
    Obj_Commit(p);
    func_0204fd40(p);
    if (*(s16*)&p->f32 >= -0x40)
        return;
    p->f14++;
    (*(u8**)(En_table + 0x28))[0x2a] = 6;
    En_setKindFlags(0, 0x10, 0);
    data_021349c0[0]++;
}

// rom: 0x02074b0c func_02074b0c
// (Ani_TickStage)
// Transcribed: it calls Thumb code whose dsd symbol has no Thumb bit (the ROM's blx is a raw
// word) or addresses RAM dsd gives no symbol.  The C it matched as, for reference:
//     void Ani_TickStage(Rec* p) {
//         struct { s16 x; s16 y; } pt;
//         Rec* e;
//         fn_02085980(p);
//         if (g_021349c0[0xe] < 5) {
//             return;
//         }
//         switch (p->f15) {
//         case 0:
//             e = PTR28(&g_0212ceb0[0]);
//             pt.x = F32(e);
//             pt.y = F36(e);
//             fn_0205069c(p, &pt, 0x1e);
//             fn_02076fe0(0x1fb);
//             p->f15++;
//             return;
//         case 1:
//             if (fn_020506d8(p) == 0) {
//                 return;
//             }
//             pt.x = 300;
//             pt.y = (s16)(F36(PTR28(&g_0212ceb0[0])) - 32);
//             fn_0205069c(p, &pt, 0x1e);
//             R8(&g_0212ceb0[0], 0x0C) = 9;
//             fn_02049f0c(7);
//             R8(g_0217d384, 3) = (u8)((R8(g_0217d384, 3) & ~31) | 1);
//             R8(g_0217d384, 4) = (u8)((R8(g_0217d384, 4) & ~31) | 16);
//             fn_02076fe0(0x202);
//             p->f15++;
//             return;
//         case 2:
//             if (fn_020506d8(p) == 0) {
//                 return;
//             }
//             g_021349c0[0] = (u8)(g_021349c0[0] + 1);
//             fn_0204be88(p);
//             return;
//         default:
//             return;
//         }
//     }
//     
extern "C" void func_02074b0c(Rec* p)
{
    struct { s16 x; s16 y; } pt;
    Rec* e;
    Obj_Commit(p);
    if (data_021349c0[0xe] < 5) {
        return;
    }
    switch (p->f15) {
    case 0:
        e = (Rec*)R32(En_table, 0x28);
        pt.x = S16(e, 0x32);
        pt.y = S16(e, 0x36);
        Scroll_SetTarget(p, &pt, 0x1e);
        a5_sound(0x1fb);
        p->f15++;
        return;
    case 1:
        if (Scroll_Update(p) == 0) {
            return;
        }
        pt.x = 300;
        pt.y = (s16)(S16(R32(En_table, 0x28), 0x36) - 32);
        Scroll_SetTarget(p, &pt, 0x1e);
        R8(En_table, 0x0C) = 9;
        func_02049f0c(7);
        g_0217D384[3] = (u8)((g_0217D384[3] & ~31) | 1);
        g_0217D384[4] = (u8)((g_0217D384[4] & ~31) | 16);
        a5_sound(0x202);
        p->f15++;
        return;
    case 2:
        if (Scroll_Update(p) == 0) {
            return;
        }
        data_021349c0[0] = (u8)(data_021349c0[0] + 1);
        Ent_Free(p);
        return;
    default:
        return;
    }
}

// rom: 0x02074c6c func_02074c6c
extern "C" void func_02074c6c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_0211656c)[((unsigned char*)self)[20]](self); }

// rom: 0x02074c88 func_02074c88
extern "C" void func_02074c88(Rec* p)
{
    p->f14++;
    *(u32*)((u8*)p + 0x60) = Pad_BitMask(p->id);
}

// rom: 0x02074cac func_02074cac
// (Ani_ReleaseMask)
// Transcribed: it addresses 0x02134954, which dsd gives no symbol and mwcc folds as a constant.
// The C it matched as, for reference:
//     extern "C" void func_02074cac(Rec* p) {
//         if ((R32(p, 0x60) & g_02134954[R8(p, 0x52)]) != R32(p, 0x60)) {
//             return;
//         }
//         g_02134954[R8(p, 0x52)] &= ~g_entSlots[p->f0B];
//         Ent_Free(p);
//     }
extern "C" void func_02074cac(Rec* p)
{
    if ((R32(p, 0x60) & data_02134954[R8(p, 0x52)]) != R32(p, 0x60)) {
        return;
    }
    data_02134954[R8(p, 0x52)] &= ~g_entSlots[p->f0B];
    Ent_Free(p);
}

// rom: 0x02074cf8 func_02074cf8
extern "C" void func_02074cf8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_0211657c)[((unsigned char*)self)[20]](self); }

// rom: 0x02074d14 func_02074d14
// (Ani_EnterCursor)
extern "C" void func_02074d14(Rec* p)
{
    p->f14++;
    R32(p, 0x60) = Pad_BitMask(p->id);
    p->cur64 = Func_0204d634(R8(p, 0x52), p->f17);
    p->f6A = (S16(p, 0x32) >> 8) & 1;
    p->f18 = S16(p, 0x32);
    R8(p, 0x16) = S16(p, 0x36);
    R8(p, 0x68) = (p->f0B >> 5) & 7;
    p->f0B &= 0x1f;
    {
        u16 v = 0x4000;
        if (p->f6A)
            v = 0x8000;
        p->f6A = v;
    }
}

// rom: 0x02074d90 func_02074d90
// (Ani_AdvanceCursor)
// Transcribed: it addresses 0x02134954, which dsd gives no symbol and mwcc folds as a constant.
// The C it matched as, for reference:
//     extern "C" void func_02074d90(Rec* p) {
//         if ((R32(p, 0x60) & g_02134954[R8(p, 0x52)]) == R32(p, 0x60)) {
//             p->f14 = (u8)(p->f14 + 1);
//             p->f17 = p->f18;
//         }
//     }
extern "C" void func_02074d90(Rec* p)
{
    if ((R32(p, 0x60) & data_02134954[R8(p, 0x52)]) == R32(p, 0x60)) {
        p->f14 = (u8)(p->f14 + 1);
        p->f17 = p->f18;
    }
}

// rom: 0x02074dc4 func_02074dc4
// (Ani_TickCursor)
// Transcribed: it calls Thumb code whose dsd symbol has no Thumb bit (the ROM's blx is a raw
// word) or addresses RAM dsd gives no symbol.  The C it matched as, for reference:
//     void Ani_TickCursor(Rec* p) {
//         u8* cur = (u8*)R32(p, 0x64);
//         if (cur[0] == 0xff) {
//             g_02134954[R8(p, 0x52)] |= g_020cf9b8[p->f0B];
//             fn_0204be88(p);
//             return;
//         }
//         if (--p->f17) {
//             return;
//         }
//         p->f17 = p->f18;
//         {
//             u32 sel = R8(p, 0x52) * 2;
//             fn_02074e8c(p,
//                         (u16)((((u16)cur[0] << 4) | 8) + g_0213492c[sel]),
//                         (u16)((((u16)cur[1] << 4) | 8) + g_0213492e[sel]));
//         }
//         R32(p, 0x64) = R32(p, 0x64) + 2;
//     }
//     
extern "C" void func_02074dc4(Rec* p)
{
    u8* cur = p->cur64;
    if (cur[0] == 0xff) {
        data_02134954[R8(p, 0x52)] |= g_entSlots[p->f0B];
        Ent_Free(p);
        return;
    }
    if (--p->f17) {
        return;
    }
    p->f17 = p->f18;
    {
        u32 sel = R8(p, 0x52) * 2;
        func_02074e8c(p,
                      (u16)((((u16)cur[0] << 4) | 8) + data_0213492c[sel]),
                      (u16)((((u16)cur[1] << 4) | 8) + g_0213492e[sel]));
    }
    R32(p, 0x64) = R32(p, 0x64) + 2;
}

// rom: 0x02074e8c func_02074e8c
extern "C" void func_02074e8c(Rec* p, u16 x, u16 y)
{
    Rec* e = F_02076858(0, (u8)data_02116574[((u8*)p)[0x68]], 1);
    if (!e)
        return;
    e->f32 = x;
    e->f36 = y;
    e->f17 = ((u8*)p)[0x16];
    e->f50 = p->f6A;
    Ent_CommitDir(e);
}

// rom: 0x02074ee0 func_02074ee0
// (Ani_TickOwner)
extern "C" void func_02074ee0(Rec* p)
{
    u8 i;
    if (p->owner->id >= 5)
        p->f18 = 1;
    if (p->owner->id != 0 && p->f18 == 0) {
        if (p->id != p->owner->id)
            R32(p, 0x64) = 0;
        if (R32(p, 0x64) != 0) {
            R32(p, 0x64)--;
        } else {
            GetGlobalContext();
            {
            u32 busy = _Z11Game_IsBusyv();
            func_02049f38(busy ? ((u16*)data_020dbf24)[p->owner->id - 1] : ((u16*)data_020dbf2c)[p->owner->id - 1]);
            }
            R32(p, 0x64) = 0x708;
        }
        p->id = p->owner->id;
    }
    for (i = 0; i < data_0212c7c8[0]; i++) {
        Rec* r = (Rec*)(En_table + i * 0x94);
        Rec* q = (Rec*)R32(r, 0x28);
        if (S16(q, 0x32) > 0x2aa && q->f14 == 1 && R8(q, 0x3d) == 0 && !(R16(r, 0x36) & 0x880)) {
            Rec* e = F_02076858(0x55, 0, 0);
            if (e) {
                e->aux = (Rec*)R32(r, 0x28);
                R16(r, 0x36) = 0x800;
                R8(r, 0xc) = 0xd;
            }
        }
    }
}

// rom: 0x0207502c func_0207502c
extern "C" void func_0207502c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf34)[((unsigned char*)self)[10]](self); }

// rom: 0x02075048 func_02075048
extern "C" void func_02075048(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf3c)[((unsigned char*)self)[20]](self); }

// rom: 0x02075064 func_02075064
// (Ani_SpawnRing)
extern "C" void func_02075064(Rec* p)
{
    s16* row = ((s16**)data_02115870)[data_0212c7c8[0] - 1];
    u16 i;
    for (i = 0; i < data_0212c7c8[0]; i++) {
        Rec* e = F_02076858(0x66, 1, (u8)i);
        if (e) {
            e->owner = p;
            func_02050390(p, e, row[0] << 16, row[1] << 16);
            row += 2;
        }
    }
    p->f14 = 1;
}

// rom: 0x020750f8 func_020750f8
// (Ani_TickRing)
extern "C" void func_020750f8(Rec* p)
{
    u8 i;
    u8 n = data_0212c7c8[0];
    if (n != Rand_Spread(*(u32*)((u8*)p + 0x60))) {
        return;
    }
    for (i = 0; i < n; i++) {
        if (((u32 (*)(Rec*))func_0207553c)((Rec*)(En_table + i * 0x94))) {
            return;
        }
        n = data_0212c7c8[0];
    }
    p->f14 = 2;
    *(u32*)((u8*)p + 0x60) = 0xFFFF;
    *(u8*)REGW(0x0212c618, 0x0212c5f8, 0x0212c6d8) = 2;
    MM06_SlotInitAll();
    func_02053958();
    for (i = 0; i < *(volatile u8*)data_0212c7c8; i++) {
        Rec* e = (Rec*)(En_table + i * 0x94);
        R8(e, 0x0C) = 0xF;
        e->anim = 0xC3;
        R8(e, 0x38) = 0xB4;
        R8(e, 0x39) = 1;
        R8(e->f28.raw, 0x2A) = 4;
    }
}

// rom: 0x020751e4 func_020751e4
extern "C" void func_020751e4(Rec* p)
{
    MM06_SlotInitAll(p);
    if (16 - data_0212c7c8[0] == Rand_Spread(*(u32*)((u8*)p + 0x60)))
        p->f14 = 3;
}

// rom: 0x02075218 func_02075218
extern "C" void func_02075218(Rec* p)
{
    MM06_SlotInitAll(p);
    if (func_0204bd80(0x2f))
        Ent_Free(p);
}

// rom: 0x02075240 func_02075240
extern "C" void func_02075240(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dbf4c)[((unsigned char*)self)[20]](self); }

// rom: 0x0207525c func_0207525c
// (Ani_EnterRowCd)
// The C it matched as, for reference:
//     extern "C" void func_0207525c(Rec* p) {
//         p->f14 = 1;
//         p->f17 = 0x1e;
//         p->f1C.b.b14 = 3;
//         Obj_SetTile(p, 0);
//     }
extern "C" void func_0207525c(Rec* p)
{
    p->f14 = 1;
    p->f17 = 0x1e;
    p->f1C.b.b14 = 3;
    Obj_SetTile(p, 0);
}
