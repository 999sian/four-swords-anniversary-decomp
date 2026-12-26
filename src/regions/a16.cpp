
extern "C" void func_020503d0(...);

extern "C" void func_0200db54(...);

extern "C" void func_02049f38(...);

extern "C" void func_0205d8e4(...);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void En_table(...);

extern "C" void func_0204fd40(...);

extern "C" void L_02085a88(...);

extern "C" void En_flags(...);

extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" void En_slotB(...);

extern "C" void data_020d7e58(...);

extern "C" void MapTileAt2(...);

extern "C" void A6_TileStore16(...);

extern "C" void g_entSlots(...);

extern "C" void func_0202b828(...);

extern "C" void a5_alloc(...);

extern "C" void data_020d8a98(...);

extern "C" void data_020d8a9a(...);

extern "C" void data_020d8a8c(...);

extern "C" void data_020d8ae0(...);

extern "C" void data_020d8a8e(...);

extern "C" void data_020d8a74(...);

extern "C" void data_02115800(...);

extern "C" void Actor_PushOffset(...);

extern "C" void Layout_FindNext(...);

extern "C" void En_fxTable(...);

extern "C" void F_02086078(...);

// 12-byte initialized data included in this carved unit.
extern "C" unsigned char data_02115864[12] = {0, 0, 0, 0, 0, 0, 0x06, 0x06, 0x30, 0, 0, 0};
extern "C" void data_02115764(...);
extern "C" void data_021157b8(...);
extern "C" void data_021157c4(...);
extern "C" void data_021157d0(...);
extern "C" void data_021157e0(...);
extern "C" void data_021157f0(...);
extern "C" void data_02115824(...);

extern "C" const unsigned char data_020d8ac8[];   // 4 x {target y, ., .} rows, indexed by GSTATE->f1A

extern "C" void Actor_TickFlash(...);

extern "C" void data_020d8bae(...);

extern "C" void data_020d8aa4(...);

extern "C" void Scroll_SetTarget(...);

extern "C" void Scroll_Update(...);

extern "C" unsigned short data_021157a8[];

extern "C" void data_020d8c24(...);

extern "C" void L_0208ae30(...);

extern "C" void func_0205d940(...);

extern "C" void a5_sound(...);

extern "C" void Rand32(...);

extern "C" void Ent_PlaySfx(...);

extern "C" void L_020847dc(...);

extern "C" void Actor_TryContact(...);

extern "C" void Actor_ChaseStep(...);

extern "C" void Ent_Free(...);

extern "C" void Pad_BitMask(...);

extern "C" void data_020d8c04(...);

extern "C" void F_02076858(...);

extern "C" void Obj_SetTile(...);

extern "C" void Obj_Commit(...);
// Cluster 0x0205b67c..0x0205d874 (54 functions) - mid-image actor/enemy subsystem.
//
// Identification: every function here drives a 0x80-byte-per-field "actor" record (referred to
// below as `Act`) that lives in a per-slot array.  The recurring fingerprint is
//   - byte +0x14 = a 1..N state index, +0x15 a sub-state, +0x17 a sub-step counter;
//   - word +0x1C = a packed attribute word (bits 0..1, 14..17, 20..23 and 30..31 are poked
//     individually all over this block);
//   - the halfword pair +0x32/+0x36 = a 12.4 fixed-point screen position;
// - table per-slot state-machine thunk pointers selected by +0x14, dispatched via
//   `blx r1`; the small thunk bodies are kept in this TU because the carve owns them;
// - actor "kinds" allocated through shared spawner 0x02076858 ids 58/59.
// The 148-byte-stride tables at 0x0212CEB0 / 0x0212CEBC and the 20-byte-stride table at
// 0x0211576C are per-actor-kind data for those slots.

#define EXTERN_C_DECL extern "C"
#include "../region.h"
#include "a16_players.h"
#include "a16_slider.h"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C extern "C"

struct Act;

// --- library / engine helpers (addresses from dsd/arm9/symbols.txt) -----------------------
EXTERN_C void*  Spawn(int id, s32 a, s32 b);          // 0x02076858
EXTERN_C void  Sfx_Play(int id);                       // 0x02076FE0
EXTERN_C void  f2076804(u32* p);                       // 0x02076804
EXTERN_C void  f2076904(void);                        // 0x02076904
EXTERN_C void  SetBgMode(u8 a, u8 b);                  // 0x0204625C
EXTERN_C void  f202b598(void);                         // 0x0202B598
EXTERN_C void  f202b5d4(u16 a, u16 b);                 // 0x0202B5D4
EXTERN_C void  f202b828(s32 x, s32 y, s32 t, s32 f);   // 0x0202B828
EXTERN_C s32   Div(s32 a, s32 b);                      // 0x0200D948
EXTERN_C u32   Rand(s32 n);                            // 0x0208455C
EXTERN_C void  Decompress(void* src, void* dst);       // 0x02016528
EXTERN_C u32   f20460e8(s32 a, s32 b);                // 0x020460E8
EXTERN_C void* GetCtx(void);
EXTERN_C s32   f205ccf8(Act* a);                           // 0x0208DA4C
EXTERN_C s32   CtxCall(void* ctx, void* fn);           // 0x0208DDCC
EXTERN_C s32   CtxBusy(s32 ctx);                     // 0x0208DE54
EXTERN_C void  f2049f38(u32 a);                        // 0x0209F38-style global poke
EXTERN_C void  f204be88(Act* a);                       // 0x0204BE88
EXTERN_C void* f204eb4(void);                          // 0x0204EB4 -> GetPlayer
EXTERN_C void  f204fd40(Act* a);                       // 0x0204FD40
EXTERN_C void  f205069c(Act* a, u8* src, u32 n);       // 0x0205069C  (copies n bytes to a+...)
EXTERN_C s32   f20506d8(Act* a);                       // 0x020506D8
EXTERN_C void  f20503d0(s32 a, s32 b, s32 c);          // 0x020503D0
EXTERN_C void  f205031c(Act* a, Act* b);               // 0x0205031C
EXTERN_C void  f208366c(u32* p, u16 v);                // 0x0208366C
EXTERN_C s32   f2083ca8(s32 a, s32 b, s16 c);          // 0x02083CA8
EXTERN_C s32   f20847dc(Act* a);                       // 0x020847DC
EXTERN_C s32   f2085a88(Act* a, void* p, s32 n);       // 0x02085A88
EXTERN_C s32   f2085ccc(Act* a);                       // 0x02085CCC
EXTERN_C void  f2085f80(s32 a, s32 b, s32 c);          // 0x02085F80
EXTERN_C void  f2085980(Act* a);                         // 0x02085980
EXTERN_C void  f20859e0(Act* a, s32 b, s32 c);         // 0x020859E0
EXTERN_C s32   f2086078(Act* a, void* p);              // 0x02086078
EXTERN_C void  f208ae30(Act* a, s32 b, u32 c);         // 0x0208AE30
EXTERN_C s32   f200db54(s32 n, s32 lim);               // 0x0200DB54
EXTERN_C s32   f205d8e4(Act* a);                       // 0x0205D8E4
EXTERN_C void  f205d940(Act* a);                       // 0x0205D940

// --- shared globals ---------------------------------------------------------------------
EXTERN_C u8    g_0211576C[];    // 0x0211576C  20-byte-stride per-slot actor table
EXTERN_C u16   g_0212C75C[];    // 0x0212C75C  BG / VRAM control shadow
EXTERN_C u8    g_021349C0[];    // 0x021349C0  shared actor-state block
EXTERN_C u32   g_02134954[];    // 0x02134954  per-team spawn bitmask
EXTERN_C u8    g_021348D8[];    // 0x021348D8  one byte
EXTERN_C u32   g_020CF9B8[];    // 0x020CF9B8  per-slot spawn bitmask
EXTERN_C u32  *g_020D7E58;      // 0x020D7E58  camera/table of s16 offsets
EXTERN_C u16  *g_020D7E48;      // (unused in this block)
EXTERN_C u8    g_020D8AA4[];    // 0x020D8AA4  per-actor 3-slot palette table
EXTERN_C u32   g_020D8A8C[];    // 0x020D8A8C  per-actor source tables
EXTERN_C u16   g_020D8A98[];    // 0x020D8A98
EXTERN_C u16   g_020D8A9A[];    // 0x020D8A9A
EXTERN_C u8    g_020D8AC8[];    // 0x020D8AC8  6-byte-stride table
EXTERN_C u32   g_020D8A8C2[];   // (unused)
EXTERN_C u32   g_020D8BAE;      // 0x020D8BAE
EXTERN_C u32   g_020D8AE0[];    // 0x020D8AE0
typedef void (*ActFn)(Act*);
EXTERN_C ActFn g_020D8C18[];    // 0x020D8C18  per-state thunk table
EXTERN_C ActFn g_020D8C24[];    // 0x020D8C24  per-state thunk table
EXTERN_C u8    g_0212C5AC[];    // 0x0212C5AC  shared 8-byte "ready" block
EXTERN_C u8    g_02171D1C[];    // 0x02171D1C
EXTERN_C u8    g_02171DF8[];    // 0x02171DF8
EXTERN_C u16   g_021157A8[];    // 0x021157A8  per-slot u16 table
EXTERN_C u16   g_020D8A8E[];    // 0x020D8A8E
EXTERN_C u8    g_020D8A74[];    // 0x020D8A74
EXTERN_C u8    g_0212CEEC[];    // 0x0212CEEC  148-byte-stride table, +0x00 byte
EXTERN_C u8    g_0212C7C8[];    // 0x0212C7C8  per-slot record array
EXTERN_C u32   g_0212C7D4[];    // 0x0212C7D4
EXTERN_C u8    g_0212C504[];    // 0x0212C504
EXTERN_C s8    g_021350F7[];    // 0x021350F7
EXTERN_C s8    g_021157AE[];    // 0x021157AE
EXTERN_C u32   g_02171D20[];    // 0x02171D20
EXTERN_C u8    g_0212C594[];    // 0x0212C594
EXTERN_C u8    g_0212C648[];    // 0x0212C648
EXTERN_C void *g_0212CED8[];    // 0x0212CED8  148-byte-stride table, +0x1C is a pointer
EXTERN_C u8   *g_0212CEB0;      // 0x0212CEB0  148-byte-stride table, +0x8B is a byte
EXTERN_C u8   *g_0212CEBC;      // 0x0212CEBC  148-byte-stride table

// --- the actor record -------------------------------------------------------------------
struct Act {
    u8    f00;
    u8    f01;
    u8    f02;
    u8    f03;
    s32   f04;
    u8    f08;
    u8    f09;
    u8    f0A;   // actor kind
    u8    f0B;   // slot 0..3, 0xFF = "none"
    s32   f0C;
    s32   f10;
    u8    f14;   // state
    u8    f15;   // sub-state
    u8    f16;
    u8    f17;   // sub-step
    u8    f18;
    u8    f19;
    u8    f1A;
    u8    f1B;
    u32   f1C;   // packed attribute word
    s8    f20;
    s8    f21;
    s8    f22;
    s8    f23;
    s8    f24;
    s8    f25;
    s8    f26;
    s8    f27;
    void* f28;   // partner actor
    u16   f2C;   // contact flags
    u16   f2E;
    s16   f30;
    s16   f32;   // x
    s16   f34;
    s16   f36;   // y
    s16   f38;
    s16   f3A;
    u8    f3C;
    s8    f3D;
    s8    f3E;
    s8    f3F;
    s8    f40;
    s8    f41;
    s8    f42;
    u8    f43;
    s8    f44;
    s8    f45;
    s8    f46;
    s8    f47;
    s32   f48;
    void* f4C;
    u16   f50;
    u8    f52;
    s8    f53;
    void* f54;   // owner
    void* f58;   // auxiliary actor
    u16   f5C;
    u8    f5E;
    u8    f5F;
    s16   f60;   // also read/written as a 32-bit handle
    s16   f62;
    u8    f64;   // 0x64..0x67 are four bytes that the ROM also touches as halfwords
    u8    f65;
    u8    f66;
    u8    f67;
    s32   f68;
    s32   f6C;
    s32   f70;
    u8    f74;
    u8    f75;
    u16   f76;
    u8    f78;
    s8    f79;
    s8    f7A;
    s8    f7B;
    s8    f7C;
    s8    f7D;
    s16   f7E;
};

// 0x2B is the top byte of the 0x28 pointer field: reached with a cast, not a member.
#define F2B(a) (((u8*)(a))[0x2B])

// 0x0211576C record: 20 bytes = ten halfwords.  The ROM computes the record address as
// base + (idx * 10) * 2, i.e. it indexes a u16 array, not a 20-byte struct.
#define ENTP(i) (&(((u16*)g_0211576C)[(i) * 10]))

// 0x020D8AC8 record, 6 bytes.
struct Ent6 { u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; };
#define ENT6(i) (((Ent6*)g_020D8AC8)[i])

// 0x0212CEBC record, 148 bytes.
struct Ent148 {
    u8    pad00[0x1A];
    u8    f1A;
    u8    pad1B[1];
    void* f1C;
    u8    pad20[0xA];
    u16   f2A;
    u8    f2C;
    u8    f2D;
    u8    f2E;
    u8    pad2F[0x5C];
    u8    f8B;
};
#define E148(i) (((Ent148*)g_0212CEBC)[i])

// Bitfield view of the +0x1C attribute word (the ROM's lsl/lsr inserts come from these).
struct ActAttr {
    u32 b0 : 2;
    u32 p2 : 12;
    u32 b14 : 2;
    u32 b16 : 4;
    u32 b20 : 4;
    u32 p24 : 6;
    u32 b30 : 2;
};
#define ATTR(a) (*(ActAttr*)&(a)->f1C)
struct B5E { u8 b0 : 2; u8 rest : 6; };
#define F5E(a) (*(B5E*)&(a)->f5E)

// Field view of g_021349C0: member reads are not CSE'd across stores, array reads are.
struct GState { u8 f00, f01, f02, f03, f04, f05, f06, f07, f08, f09, f0A, f0B, f0C, f0D, f0E, f0F, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19, f1A, f1B, f1C, f1D, f1E, f1F, f20, f21, f22, f23, f24, f25, f26, f27; };
#define GSTATE ((GState*)g_021349C0)
// Unsigned byte at a raw offset (fields the struct types as s8 are read with ldrb).
#define U8F(a, o) (((u8*)(a))[o])
// Bit 7 of a byte, read as a one-bit field (lsl #24 / lsr #31).
struct ActB7 { u8 lo : 7; u8 b7 : 1; };
extern "C" u8 g_objkind_0212ced6[];
extern "C" u8 data_0212ceea[];

// --- forward declarations of the in-cluster functions --------------------------------------
void Actor_Slide(Act* a);
void Actor_Step(Act* a);
void Actor_StepD(Act* a);
void Actor_TickH(Act* a);
void f205c770(Act* a, s32 dx, s32 dy);
// =======================================================================================
// =======================================================================================

// rom: 0x0205b67c Actor_Enter
void Actor_Enter(Act* a, s32 slot) {
    Act* aux;
    u16* t = (u16*)(g_0211576C + slot * 20);
    aux = (Act*)Spawn(58, slot & 0xFF, 0);
    if (aux) {
        aux->f54 = a;
        g_02171D1C[0] = 0;
    } else {
        g_02171D1C[0] = 1;
    }
    g_0212C5AC[4] = 0;
    SetBgMode((u8)t[0], (u8)t[1]);
}
// rom: 0x0205b6f0 Tiny_10_0205b6f0
int Tiny_10_0205b6f0(void) { return g_02171D1C[0]; }

// rom: 0x0205b700 Actor_Cleanup
void Actor_Cleanup(void) {
    f202b598();
    g_02171D1C[0] = 1;
    g_0212C5AC[4] = 1;
    g_0212C5AC[0] = 0;
}
// rom: 0x0205b730 Dispatch_14_0205b730
void Dispatch_14_0205b730(Act* a)
{
    if (g_02171D1C[0] == 1) {
        ((void(*)(Act*))Ent_Free)(a);
        return;
    }
    ((ActFn*)data_02115764)[a->f14](a);
}

// rom: 0x0205b768 Actor_Start
void Actor_Start(Act* a) {
    u16* t = ENTP(a->f0A);
    a->f7E = t[2];
    a->f7D = t[3];
    a->f7C = t[4];
    a->f7B = t[5];
    a->f7A = t[6];
    a->f79 = t[7];
    a->f76 = t[2];
    f202b5d4((u16)((g_0212C75C[0x30] & 0xFF00) | t[8]), t[9]);
    a->f14 = a->f14 + 1;
    Actor_Slide(a);
}

// rom: 0x0205b800 Actor_Slide
void Actor_Slide(Act* a) {
    Act* o = (Act*)a->f54;
    if (o == 0) {
        a->f32 = 0x80;
        a->f36 = 0x60;
    } else {
        a->f32 = o->f32 - *(s16*)(g_0212C648 + 0x20);
        a->f36 = o->f36 - *(s16*)(g_0212C648 + 0x22);
    }
    if (a->f7E < 0) {
        ((void(*)(s32, s32, s32, s32))func_0202b828)(a->f32, a->f36, 0, 0);
        g_02171D1C[0] = 1;
        ((void(*)(Act*))Ent_Free)(a);
        return;
    }
    if (a->f7E > 500) {
        ((void(*)(s32, s32, s32, s32))func_0202b828)(a->f32, a->f36, 500, 0);
        g_02171D1C[0] = 1;
        ((void(*)(Act*))Ent_Free)(a);
        return;
    }
    a->f7E += a->f7D;
    a->f7D += a->f7C;
    if (a->f7D > 16) a->f7D = 16;
    if (a->f7D < -16) a->f7D = -16;
    if (a->f7D < 0) {
        if (a->f7E <= 0) {
            *(u16*)(g_0212C5AC + 8) = 0;
        } else {
            *(u16*)(g_0212C5AC + 8) = ((s32(*)(s32, s32))a5_alloc)(a->f7E << 8, (s16)a->f76);
            g_0212C5AC[3] = 0;
        }
    }
    U8F(a, 0x7B) = U8F(a, 0x7B) + a->f7A;
    a->f7A += a->f79;
    if (a->f7A > 16) a->f7A = 16;
    if (a->f7A < -16) a->f7A = -16;
    ((void(*)(s32, s32, s32, s32))func_0202b828)(a->f32, a->f36, a->f7E, (u8)a->f7B);
}
// rom: 0x0205b988 Dispatch_A_0205b988
int Dispatch_A_0205b988(Act* a)
{ typedef int (*StateHandler)(Act*); return ((StateHandler*)data_02115824)[((unsigned char*)a)[10]](a); }

// rom: 0x0205b9a4 Dispatch_14_0205b9a4
int Dispatch_14_0205b9a4(Act* a)
{ typedef int (*StateHandler)(Act*); return ((StateHandler*)data_021157f0)[((unsigned char*)a)[20]](a); }

// rom: 0x0205b9c0 Actor_Init
void Actor_Init(Act* a)
{
    Act* p;
    a->f14 = 1;
    F5E(a).b0 = a->f0B;
    a->f17 = 0;
    ATTR(a).b0 = 2;
    ATTR(a).b30 = 1;
    ATTR(a).b14 = 1;
    ATTR(a).b16 = 6;
    a->f67 = 0xff;
    a->f21 = a->f0B;
    g_021349C0[0x1B] = 1;
    p = (Act*)Spawn(0x3b, 3, a->f0B);
    a->f58 = p;
    if (p) p->f54 = a;
}
// rom: 0x0205ba4c Actor_Tick
void Actor_Tick(Act* a) {
    if (a->f67 == 0xFF) {
        u8 st = a->f17;
        if (st != 3) {
            if (st != 4) {
                a->f67 = st;
            }
        } else {
            a->f67 = (g_02171DF8[4] * 3 + 3) + a->f0B;
        }
        if (a->f67 != 0xFF) {
            ((void(*)(Act*, void*, s32))Scroll_SetTarget)(a, (u8*)data_020d8bae + a->f67 * 4, ((u8*)data_020d8aa4)[a->f0B + a->f17 * 3]);
            a->f17++;
        } else {
            a->f14++;
            if (a->f58) {
                ((Act*)a->f58)->f15++;
            }
        }
    }
    if (((s32(*)(Act*))Scroll_Update)(a)) {
        a->f67 = 0xFF;
    }
}


// rom: 0x0205bb1c Actor_SwitchSlot
void Actor_SwitchSlot(Act* a) {
    u8 v;
    if (g_021349C0[0x1E] == a->f0B) {
        v = 3;
    } else if (g_021349C0[0x1F] == a->f0B) {
        v = 4;
    } else {
        v = 6;
    }
    ATTR(a).b16 = v;
    ((s32(*)(Act*))Scroll_Update)(a);
    a->f1C = (a->f1C & ~0xC000) | 0xC000;
    if (g_021349C0[0x1F] == a->f0B) {
        if (g_021349C0[0x24] != 0) {
            a->f1C &= ~0xC000;
        }
        ((void(*)(Act*, s32, s32))Actor_PushOffset)(a, 0, 12);
    }
    if (g_021349C0[0x1E] < 3) {
        return;
    }
    if (g_021349C0[0x1A] == 3) {
        g_021349C0[0x1B] = 1;
        if (g_021349C0[0x1F] != a->f0B) {
            ((void(*)(Act*))Ent_Free)(a);
            return;
        }
        a->f14 = 3;
        a->f15 = 0;
        v = 6;
    } else {
        v = a->f0B;
        if (g_021349C0[0x1F] < v) {
            v += 3;
        }
    }
    if (v == a->f67) {
        return;
    }
    a->f67 = v;
    ((void(*)(Act*, void*, s32))Scroll_SetTarget)(a, (u8*)data_020d8ae0 + v * 4, 8);
}

// rom: 0x0205bc48 Actor_Phase
void Actor_Phase(Act* a) {
    switch (a->f15) {
    case 0:
        a->f1C &= ~0xC0000000;
        a->f1C = (a->f1C & ~0xC000) | 0x4000;
        if (((s32(*)(Act*))Scroll_Update)(a) != 0) {
            a->f15 = 1;
            a->f18 = 0x20;
            g_0212C75C[0] |= 0x2E00;
            g_0212C75C[0x30] = 9;
            g_0212C75C[0x31] = 0x1F3F;
            g_0212C75C[0x2C] = 0x8E8;
            g_0212C75C[0x2E] = 0x2898;
            g_0212C75C[0x33] = 0x844;
            g_0212C75C[0x34] = 0x80C;
            f2076804((u32*)data_02115800);
        }
        g_021349C0[0x1B] = 1;
        break;
    case 1:
        if (a->f18 < 0x98) {
            a->f18 += 8;
            g_0212C75C[0x2E] = (a->f18 << 8) | 0x98;
        } else {
            g_0212C75C[0] &= ~0x2000;
            a->f15 = 2;
        }
        g_021349C0[0x1B] = 1;
        break;
    }
    ((void(*)(Act*, s32, s32))Actor_PushOffset)(a, 0, 12);
}
// rom: 0x0205bd60 Dispatch_14_0205bd60
int Dispatch_14_0205bd60(Act* a)
{ typedef int (*StateHandler)(Act*); return ((StateHandler*)data_021157c4)[((unsigned char*)a)[20]](a); }

// rom: 0x0205bd7c Actor_EnterB
void Actor_EnterB(Act* a) {
    a->f1C = (a->f1C & ~0xC0000000) | 0xC0000000;
    a->f14 = 1;
    a->f1C = (a->f1C & ~0xC000) | 0xC000;
    a->f5E = (a->f5E & ~3) | 1;
    a->f18 = 0;
    a->f21 = 17;
        Actor_Step(a);

}

// rom: 0x0205bdc8 Actor_EnterC
void Actor_EnterC(Act* a) {
    Act *p, *q;
    g_021349C0[0x1B] = 1;
    Actor_Step(a);
    if (a->f15 == 0) {
        return;
    }
    a->f1C = (a->f1C & ~3) | 2;
    a->f14 = a->f14 + 1;
    p = (Act*)Spawn(59, 4, a->f0B);
    a->f58 = p;
    if (p == 0) {
        return;
    }
    p->f54 = a;
    ((Act*)a->f58)->f58 = a->f54;
    q = (Act*)Spawn(59, 4, a->f0B);
    if (q) {
        q->f54 = a->f58;
        q->f58 = a->f54;
        q->f16 = 1;
    }
}

// rom: 0x0205be6c Actor_TickC
void Actor_TickC(Act* a) {
    s32 v;
    if (a->f18 < 0x88) {
        a->f18 = a->f18 + 8;
        g_021349C0[0x1B] = 1;
    }
    Actor_Step(a);
    a->f1C = (a->f1C & ~3) | (((g_021349C0[0x1C] & 3) == a->f0B ? 0 : 2) & 3);
    if (g_021349C0[0x1A] == 3) {
        f204be88(a);
    }
}

// rom: 0x0205bee8 Actor_Step
void Actor_Step(Act* a) {
    s32 t;
    if (a->f54 == 0) {
        a->f36 = 0xD0;
        return;
    }
    f205031c((Act*)a->f54, a);
    t = a->f18;
    a->f32 = a->f32 + (s16)(t + 16);
    a->f36 = a->f36 + 20;
}

// rom: 0x0205bf34 Actor_EnterD
void Actor_EnterD(Act* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1C = (a->f1C & ~0xC0000000) | 0xC0000000;
        a->f1C = (a->f1C & ~3) | 2;
        a->f1C = (a->f1C & ~0xC000) | 0xC000;
        F5E(a).b0 = 0;
        a->f21 = a->f16 ? 15 : 16;
    }
    Actor_StepD(a);
    a->f1C = (a->f1C & ~3) | (((g_021349C0[0x1C] & 3) == a->f0B ? 0 : 2) & 3);
    if (g_021349C0[0x1A] == 3) {
        ((void(*)(Act*))Ent_Free)(a);
    }
}

// rom: 0x0205bfe8 Actor_StepD
void Actor_StepD(Act* a) {
    s32 v;
    if (a->f54 == 0 || a->f58 == 0) {
        a->f36 = 0xD0;
        return;
    }
    f205031c((Act*)a->f54, a);
    a->f32 = a->f32 - 0x30;
    v = ((Act*)a->f58)->f32 + 16;
    if (v > a->f32) {
        a->f32 = v;
    }
}
// rom: 0x0205c03c Dispatch_14_0205c03c
void Dispatch_14_0205c03c(Act* a)
{
    if (g_021349C0[0x1C] & 0x80) a->f14 = 1;
    ((ActFn*)data_021157b8)[a->f14](a);
}

// rom: 0x0205c070 Actor_EnterE
void Actor_EnterE(Act* a) {
    a->f14 = 2;
    g_021349C0[0x1C] = 0xC3;
}

// rom: 0x0205c08c Actor_EnterF
void Actor_EnterF(Act* a)
{
    u32 v = g_021349C0[0x1C];
    u32 k;
    if (!(v & 0x80)) return;
    k = v & 3;
    a->f0B = k;
    g_021349C0[0x1C] = k | 0x40;
    g_021349C0[0x1B] = 1;
    if (k >= 3) {
        g_0212C75C[0] &= 0xF9FF;
        return;
    }
    g_0212C75C[0] |= 0x2600;
    g_0212C75C[0x30] = 0x3F;
    g_0212C75C[0x31] = 0x1F39;
    g_0212C75C[0x2C] = 0xF0;
    g_0212C75C[0x2E] = data_021157a8[k];
    g_0212C75C[0x0C] = g_0212C75C[0x12] = -(u8)data_021157a8[k];
    a->f17 = data_021157a8[k];
    a->f18 = 0;
    a->f14++;
    a5_sound(0x43);
}

// rom: 0x0205c158 Actor_TickF
void Actor_TickF(Act* a)
{
    g_021349C0[0x1B] = 1;
    if (a->f18 < 0x28) {
        a->f18 += 4;
        g_0212C75C[0x2E] = (a->f17 + a->f18) | (a->f17 << 8);
        return;
    }
    g_0212C75C[0] &= 0xDFFF;
    g_021349C0[0x1C] = a->f0B;
    a->f14 = 1;
}
// rom: 0x0205c1c4 Dispatch_14_0205c1c4
int Dispatch_14_0205c1c4(Act* a)
{ typedef int (*StateHandler)(Act*); return ((StateHandler*)data_021157e0)[((unsigned char*)a)[20]](a); }

// rom: 0x0205c1e0 Actor_EnterG
void Actor_EnterG(Act* a) {
    a->f14 = 1;
    a->f1C = ((a->f1C & ~3) | 2);
    a->f1C = (a->f1C & ~0xC000) | 0xC000;
}

// rom: 0x0205c204 Actor_TickG
void Actor_TickG(Act* a)
{
    g_021349C0[0x1B] = 1;
    if (a->f15 == 0) {
        u32 idx;
        const u8* row;
        a->f15++;
        a->f18 = GSTATE->f1A;
        switch (GSTATE->f1A) {
        case 0: idx = 0; break;
        case 2: idx = 1; break;
        case 3: idx = 3; break;
        default: idx = 2; break;
        }
        row = data_020d8ac8 + idx * 6;
        a->f62 = row[a->f0B * 2];
        a->f65 = row[a->f0B * 2 + 1];
        a->f60 = a->f32;
        ((void(*)(Act*, void*, s32))Scroll_SetTarget)(a, &a->f60, 0x14);
    } else if (((s32(*)(Act*))Scroll_Update)(a)) {
        a->f14 = 2;
        a->f15 = 0;
    }
    Actor_TickFlash(a);
}

// rom: 0x0205c2d8 Actor_EnterH
void Actor_EnterH(Act* a) {
    Actor_TickH(a);
    if (a->f18 == g_021349C0[0x1A]) {
        return;
    }
    a->f60 = a->f32;
    a->f62 = 0xC0;
    f205069c(a, (u8*)&a->f60, 20);
    a->f14 = 3;
    g_021349C0[0x1B] = 1;
}
// rom: 0x0205c330 Calls_fn_020506d8
void Calls_fn_020506d8(Act* a)
{
    g_021349C0[0x1B] = 1;
    Actor_TickH(a);
    if (((s32(*)(Act*))Scroll_Update)(a)) {
        a->f14 = 1;
        g_021349C0[0x1D] = 1;
    }
}

// rom: 0x0205c364 Actor_TickH
void Actor_TickH(Act* a) {
    u8 n;
    if (g_021349C0[0x1F] == 3 && a->f0B == g_021349C0[0x20]) {
        f205c770(a, -33, -10);
        a->f64 = 0;
    } else {
        a->f64 = 1;
    }
    n = a->f65;
    a->f21 = n + a->f64;
}
// rom: 0x0205c3bc Dispatch_14_0205c3bc
int Dispatch_14_0205c3bc(Act* a)
{ typedef int (*StateHandler)(Act*); return ((StateHandler*)data_021157d0)[((unsigned char*)a)[20]](a); }

// rom: 0x0205c3d8 Actor_EnterI
void Actor_EnterI(Act* a) {
    a->f14 = 1;
    a->f0B = 255;
    a->f17 = 32;
}

// rom: 0x0205c3f4 Actor_TickI
void Actor_TickI(Act* a) {
    if (a->f0B != g_021349C0[0x1A]) {
        a->f0B = g_021349C0[0x1A];
        a->f14 = 2;
        g_021349C0[0x1B] = 1;
    }
}

// rom: 0x0205c420 Actor_EnterJ
void Actor_EnterJ(Act* a) {
    u32 v;
    v = g_0212C75C[6];
    if (v < 32) {
        g_0212C75C[6] = v + 2;
    } else {
        Decompress((void*)(u32)CtxCall(GetCtx(), (void*)g_02171D20[g_021349C0[0x1A]]), (void*)(u32)0x0600E000);
        a->f14 = 3;
    }
    g_021349C0[0x1B] = 1;
}

// rom: 0x0205c488 Actor_TickJ
void Actor_TickJ(Act* a) {
    s32 v = g_0212C75C[6];
    if (v != 0) {
        g_0212C75C[6] = v - 2;
    } else {
        g_0212C75C[6] = 0;
        a->f14 = 1;
    }
    g_021349C0[0x1B] = 1;
}

// rom: 0x0205c4c4 Actor_EnterK
void Actor_EnterK(Act* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        ATTR(a).b30 = 2;
        ATTR(a).b14 = 3;
        a->f21 = 14;
    }
    a->f1C = (a->f1C & ~3) | ((GSTATE->f03 >= 5 ? 0 : 2) & 3);
    a->f32 = GSTATE->f02 * 16 + 0x18;
    a->f36 = GSTATE->f03 * 16 + 0x35;
}

// rom: 0x0205c54c Actor_TickK
void Actor_TickK(Act* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        ATTR(a).b0 = 2;
        if (g_021348D8[0] == 0) {
            a->f21 = 9;
            a->f20 = a->f0B << 3;
        } else {
            if (a->f0B == 4) {
                ((void(*)(Act*))Ent_Free)(a);
                return;
            }
            a->f21 = 10;
            a->f32 += (s16)(a->f0B * 13);
            a->f20 = a->f0B * 10;
        }
    }
    ATTR(a).b16 = (g_021349C0[3] == 5 && g_021349C0[0x20] == a->f0B) ? 5 : 6;
}

// rom: 0x0205c618 Actor_EnterL
void Actor_EnterL(Act* a) {
    u32 n, x;
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1C = (a->f1C & ~3) | 2;
        a->f1C = a->f1C & ~0xC0000000;
        a->f1C = a->f1C & ~0xC000;
        ((void(*)(Act*, s32))f20859e0)(a, 1);
    }
    n = g_021349C0[0x22];
    x = (n >= 6) ? 0x4C : n * 8 + 36;
    a->f36 = 13;
    a->f32 = x;
    a->f3A = g_021157AE[(*(u16*)g_0212C594 >> 2) & 7];
    f2085980(a);
}

// rom: 0x0205c6a8 Actor_TickL
void Actor_TickL(Act* a)
{
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1C = (a->f1C & ~0xC000) | 0x8000;
        a->f1C = (a->f1C & ~0xC0000000) | 0x80000000;
        ((void(*)(Act*, s32))f20859e0)(a, 2);
        *(Act**)(g_021349C0 + 8) = a;
    }
    f2085980(a);
}

// rom: 0x0205c6fc Actor_EnterM
void Actor_EnterM(Act* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1C = (a->f1C & ~3) | 2;
        a->f32 = (s16)a->f0B * (s16)0xB0 + 0x20;
        ((void(*)(Act*, s32))f20859e0)(a, 2);
    }
    a->f36 = (g_021348D8[0] - 1) * 28 - 2;
    f2085980(a);
}

// rom: 0x0205c770 f205c770
void f205c770(Act* a, s32 dx, s32 dy) {
    Act* p = *(Act**)&g_021349C0[8];
    if (p == 0) {
        return;
    }
    p->f32 = a->f32 + dx;
    p->f36 = a->f36 + dy;
    p->f1C = (p->f1C & ~3) | 2;
}

// rom: 0x0205c7b0 Actor_EnterN
void Actor_EnterN(Act* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1C = (a->f1C & ~0xC00) | 0x400;
        a->f1C = (a->f1C & ~0xC000) | 0x8000;
        a->f1C = (a->f1C & ~0xC0000000) | 0x80000000;
        a->f1C = (a->f1C & ~3) | 2;
        a->f32 = 0x78;
        a->f36 = (a->f0B - 1) * 28 - 2;
        a->f21 = 11;
    }
    ATTR(a).b16 = a->f0B == g_021348D8[0] ? 2 : 1;
}

// rom: 0x0205c84c Actor_TickN
void Actor_TickN(Act* a)
{
    switch (a->f0B) {
    case 1:
        a->f21 = GSTATE->f26 + 0x1E;
        a->f5E = (a->f5E & ~3) | 2;
        break;
    case 2:
        a->f21 = GSTATE->f27 + 0x21;
        a->f5E = (a->f5E & ~3) | 2;
        break;
    default:
        a->f21 = GSTATE->f25 + 0x1C;
        a->f5E = (a->f5E & ~3) | 1;
        break;
    }
    GSTATE->f1B = 1;
    switch (a->f14) {
    case 0:
        a->f14 = 1;
        a->f1C = (a->f1C & ~0xC0000000) | 0x40000000;
        a->f1C = (a->f1C & ~3) | 2;
        a->f1C = (a->f1C & ~0xC000) | 0x8000;
        a->f32 = ((u16*)data_020d8a98)[GSTATE->f1F * 2];
        a->f36 = ((u16*)data_020d8a9a)[GSTATE->f1F * 2];
        ((void(*)(Act*, void*, s32))Scroll_SetTarget)(a, (u8*)data_020d8a8c + GSTATE->f1F * 4, 0x10);
    case 1:
        if (((s32(*)(Act*))Scroll_Update)(a)) {
            a->f14 = 2;
            GSTATE->f1B = 0;
        }
        return;
    case 2:
        if (GSTATE->f24 == 2) {
            return;
        }
        a->f14 = 3;
        ((void(*)(Act*, void*, s32))Scroll_SetTarget)(a, (u8*)data_020d8a98 + GSTATE->f1F * 4, 10);
        ((void(*)(s32))a5_sound)(0x44);
        return;
    default:
        if (((s32(*)(Act*))Scroll_Update)(a)) {
            ((void(*)(Act*))Ent_Free)(a);
        }
        return;
    }
}
// rom: 0x0205c9c8 r5_epilogue_0205c9c8
void r5_epilogue_0205c9c8(void)
{ }

// rom: 0x0205c9cc Actor_TickO
void Actor_TickO(Act* a) {
    if (a->f14 == 0) {
        s32 t;
        a->f14 = 1;
        a->f1C = (a->f1C & ~0xC0000000) | 0x40000000;
        if (a->f0B != 0) {
            a->f1C = (a->f1C & ~0xF0000) | 0x80000;
            U8F(a, 0x20) = 0xE0;
            ((void(*)(Act*, s32))f20859e0)(a, 0);
        } else {
            a->f1C = (a->f1C & ~0xC000) | 0xC000;
            ((void(*)(Act*, s32))f20859e0)(a, 3);
        }
    }
    f2085980(a);
    a->f1C &= ~3;
    if (a->f0B != 0) {
        a->f36 = ((u16*)data_020d8a8e)[g_021349C0[0x1C] * 2] + 0x10;
        if (g_021349C0[0x24] == 2) {
            a->f1C = (a->f1C & ~3) | 2;
        }
        return;
    }
    if (g_021349C0[0x1A] == 0 && g_021349C0[0x24] == 0) {
        u8 k = g_021349C0[0x1C];
        if (k < 3 && g_021350F7[k * 0x50] > 0) {
            u8 y = ((u8*)data_020d8a74)[k];
            a->f1C = (a->f1C & ~3) | 2;
            a->f36 = y;
        }
    }
}

// rom: 0x0205caf0 Actor_TickP
void Actor_TickP(Act* a)
{
    if (f2085ccc(a)) {
        if (a->f0B == 0xFF) return;
        g_02134954[a->f52] |= g_020CF9B8[a->f0B];
        return;
    }
    g_020D8C18[a->f14](a);
}

// rom: 0x0205cb54 Actor_EnterQ
void Actor_EnterQ(Act* a) {
    if (a->f0A == 0xFF) {
        a->f14 = 2;
        a->f1C = (a->f1C & ~3) | 1;
        a->f3C = 0x89;
    } else {
        a->f14 = 1;
        a->f3C = 9;
        *(u32*)&a->f60 = ((u32(*)(u32))Pad_BitMask)(a->f0A);
    }
    a->f3F = 0x2A;
    a->f46 = 8;
    a->f40 = 0x38;
    a->f5C = 0x21FF;
    a->f48 = (s32)data_020d8c04;
    ((void(*)(Act*, s32))f20859e0)(a, 0);
    *(u16*)&a->f66 = F2B(a);
}

// rom: 0x0205cbec Actor_TickQ
void Actor_TickQ(Act* a) {
    s32 m = *(s32*)&a->f60;
    if ((m & g_02134954[a->f52]) != m) {
        return;
    }
    a->f14 = 2;
    a->f1C = (a->f1C & ~3) | 1;
    a->f3C = a->f3C | 0x80;
    f2076904();
}

// rom: 0x0205cc3c Actor_TickR
void Actor_TickR(Act* a) {
    if (U8F(a, 0x41) & 0x80) {
        if (U8F(a, 0x41) != 0x80) {
            U8F(a, 0x42) = (((u32(*)(void))Rand32)() & 7) + 0x40;
        }
        F2B(a) = U8F(a, 0x3E);
        a->f3D = 0;
        a->f0C = 0x400;
        ((void(*)(s32))Ent_PlaySfx)(0x8C);
    }
    if (U8F(a, 0x42) != 0) {
        U8F(a, 0x42)--;
        if (U8F(a, 0x42) < 12) {
            a->f0C -= 0x40;
        }
        if (((s32(*)(Act*))L_020847dc)(a) && F2B(a) != *(u16*)&a->f66) {
            ((void(*)(s32))Ent_PlaySfx)(0x8C);
            *(u16*)&a->f66 = F2B(a);
        }
        if (((s32(*)(Act*))Actor_TryContact)(a)) {
            return;
        }
    }
    f2085980(a);
}

// Actor_TickS: probe the tile ahead of the shot in each direction group.  The ROM keeps dir*2 in a
// register of its own ahead of the table loads and never merges the two index scalings, which is what
// opt_common_subs/opt_propagation off reproduce (default folds them and swaps x/y and the table register).
#define TS_CELL(x, y) ((u16)(((u32)(((x) >> 16) - *(u16*)(g_0212C648 + 0x18)) >> 4) | (((u32)(((y) >> 16) - *(u16*)(g_0212C648 + 0x1a)) >> 4) << 6)))
#pragma opt_common_subs off
#pragma opt_propagation off
// Checks the tile the sliding object has run into, first to the side, then above or below. If that tile waits for a
// hit, marks it as hit, sets the object's switch and removes the object. Returns whether it did.
s32 Actor_TickS(Act* actor)
{
    if (actor->f2C & (WALL_LEFT | WALL_RIGHT)) {
        u16 angle = (actor->f2C & WALL_RIGHT) ? ANGLE_RIGHT : ANGLE_LEFT;
        u32 sineOffset = angle << 1;
        const s16* sine = (const s16*)gSineTable;
        s32 y = ACT_Y_FIXED(actor) - (sine[angle + 0x40] << HALF_TILE_SHIFT);
        s32 x = ACT_X_FIXED(actor) + (*(s16*)((u8*)sine + sineOffset) << HALF_TILE_SHIFT);
        if (Map_GetTile(TS_CELL(x, y), actor->f50) == TILE_AWAITS_HIT) {
            Map_SetTile(TILE_HIT, TS_CELL(x, y), actor->f50);
            if (actor->f0B != SLIDER_NO_SWITCH)
                gRoomSwitches[actor->f52] |= gSwitchMasks[actor->f0B];
            ((void (*)(Act*))Ent_Free)(actor);
            return 1;
        }
    }
    if (actor->f2C & (WALL_ABOVE | WALL_BELOW)) {
        u16 angle = (actor->f2C & WALL_ABOVE) ? ANGLE_UP : ANGLE_DOWN;
        u32 sineOffset = angle << 1;
        const s16* sine = (const s16*)gSineTable;
        s32 y = ACT_Y_FIXED(actor) - (sine[angle + 0x40] << HALF_TILE_SHIFT);
        s32 x = ACT_X_FIXED(actor) + (*(s16*)((u8*)sine + sineOffset) << HALF_TILE_SHIFT);
        if (Map_GetTile(TS_CELL(x, y), actor->f50) == TILE_AWAITS_HIT) {
            Map_SetTile(TILE_HIT, TS_CELL(x, y), actor->f50);
            if (actor->f0B != SLIDER_NO_SWITCH)
                gRoomSwitches[actor->f52] |= gSwitchMasks[actor->f0B];
            ((void (*)(Act*))Ent_Free)(actor);
            return 1;
        }
    }
    return 0;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#undef TS_CELL

// rom: 0x0205ceec Actor_TickT
void Actor_TickT(Act* a) {
    ((ActFn*)data_020d8c24)[a->f14](a);
    if (a->f0A == 0) {
        u32 b14 = ATTR(a).b14;
        u32 b30 = ATTR(a).b30;
        ((void(*)(Act*))L_0208ae30)(a);
        ATTR(a).b14 = b14;
        ATTR(a).b30 = b30;
    }
    if (a->f0A != 0) {
        return;
    }
    if (a->f14 == 1 || a->f14 == 5) {
        return;
    }
    ((void(*)(Act*))func_0205d940)(a);
    if (a->f68-- == 0) {
        ((void(*)(s32))a5_sound)(0x4C);
        a->f17 = 0x40;
        a->f14 = 5;
        a->f1C = (a->f1C & ~3) | 1;
    }
}

// rom: 0x0205cfac Actor_EnterU
void Actor_EnterU(Act* a) {
    a->f14++;
    a->f10 = 0x4000;
    a->f1C = (a->f1C & ~3) | 1;
    a->f1C = (a->f1C & ~0xC0000000) | 0x40000000;
    if (a->f0A == 0) {
        u8 k = ((Act*(*)(void))Layout_FindNext)()->f0A;
        a->f0B = k;
        F2B(a) = ((u8(*)(Act*, void*))F_02086078)(a, *(void**)((u8*)En_fxTable + (s16)k * (s16)0x94));
        *(u16*)&a->f64 = 0x78;
        a->f21 = 0;
        a->f1C &= ~0xC000;
        *(u8*)&a->f2E = 4;
        a->f0C = 0xAA;
        a->f3F = 1;
        a->f40 = 0x3F;
        a->f3C = 0xD9;
        a->f48 = (s32)data_02115864;
        ((void(*)(s32))a5_sound)(0x5F);
        a->f74 = 0;
        a->f75 = 0;
        return;
    }
    a->f21 = 1;
    a->f1C = (a->f1C & ~0xC000) | 0x4000;
    a->f14++;
}

// rom: 0x0205d0a0 Actor_TickU
void Actor_TickU(Act* a) {
    if (a->f3A != -32) {
        s32* w = (s32*)&a->f38;
        *w = *w - 0x8000;
    } else {
        f2049f38(0x0000044D);
        a->f68 = 0x00000A8C;
        a->f14 = 4;
    }
    f205d8e4(a);
}

// rom: 0x0205d0ec Actor_TickV
void Actor_TickV(Act* a)
{
    if (a->f0A != 0) {
        if (*(s32*)&a->f30 != 0 || *(s32*)&a->f34 != 0) ATTR(a).b0 ^= 1;
        if (a->f17++ > 1) {
            a->f17 = 0;
            if (++U8F(a, 0x21) == 5) Ent_Free(a);
        }
        return;
    }
    f205d8e4(a);
    GetGlobalContext();
    if (!((s32 (*)(void))_Z11Game_IsBusyv)()) {
        u8 k = a->f0B;
        if (((ActB7*)((u8*)En_table + k * 0x94))[0x8b].b7) a->f0B = k ^ 1;
    }
    F2B(a) = ((u8 (*)(Act*, void*))F_02086078)(a, *(void**)((u8*)En_fxTable + (s16)a->f0B * (s16)0x94));
    func_0204fd40(a);
    if (((s32 (*)(Act*, void*, s32, s32))L_02085a88)(a, *(void**)((u8*)En_fxTable + (s16)a->f0B * (s16)0x94), 8, 8) == 0) return;
    u32 off;
    a->f14++;
    off = a->f0B * 0x94;

    a->f0C = 0x180;
    *(u16*)&a->f64 = 2;
    a->f6C = 0x5a;
    a->f5C = (*(Act**)((u8*)En_fxTable + off))->f5C & 0x55;
    a->f3C = 0x99;
    a->f50 = (*(Act**)((u8*)En_fxTable + off))->f50;
    Act* p = *(Act**)((u8*)En_fxTable + off);
    if (p->f14 == 1) {

        if (g_objkind_0212ced6[off] == 0 && !(((u16*)((u8*)En_flags + off))[0] & 0x10) && *(s32*)&p->f38 == 0) {
            ((u8*)En_dirtyByte)[off] = 0xe;
            ((u8*)En_slotA)[off] = 0xae;
            ((u8*)En_slotB)[off] = 0;
            data_0212ceea[off] = 0x78;
        }
        (*(Act**)((u8*)En_fxTable + (s16)a->f0B * (s16)0x94))->f3D = 0x7f;
    }
    ((void (*)(s32))a5_sound)(0x28);
}

// rom: 0x0205d2f8 Actor_TickW
void Actor_TickW(Act* self)
{
    // Fields of Act used here: f0B haunted player, f14 state, f64 countdown of the next state, f68
    // frames left to live, f6C frames to the next drain, f74 drains so far, f75 drains in a row that
    // found too few rupees, +0x2B direction (0..31), +0x41 0x80 | hit code; +0x45 of a player: health.
    enum {
        LIFETIME = 0xa8c,           // 45 seconds
        DRAIN_5_AFTER = 1800,       // 30 seconds
        DRAIN_20_AFTER = 2400,      // 40 seconds
        DRAIN_INTERVAL = 90,
        SWITCH_FRAMES = 120,
        SWITCH_SOUND = 95,
        SWITCH_MESSAGE = 0x44f
    };
    u32 ctx = ((u32(*)(void))GetGlobalContext)();
    if (wraith::g_0212C7C8.mode < 2) {
        if (--self->f6C == 0) {
            u32 player = self->f0B;
            if (wraith::En_table[player].disabled == 0 && U8F(wraith::En_table[player].actor, 0x45) != 0) {
                u16 age = LIFETIME - self->f68;
                u32 amount;
                if (age < DRAIN_5_AFTER) amount = 1;
                else { amount = 5; if (age >= DRAIN_20_AFTER) amount = 20; }
                if (wraith::g_0212C7C8.rupees[player] < amount) self->f75++;
                else self->f75 = 0;
                u32 scatterDir = ((u32(*)(void))Rand32)() & 31;
                ((void(*)(u8,u32,u32))func_020503d0)(self->f0B, amount, scatterDir);
                self->f6C = DRAIN_INTERVAL;
                self->f74++;
                if (!((u32(*)(u32))_Z11Game_IsBusyv)(ctx)) {
                    if (self->f74 >= 3) self->f68 = 0;
                }
            } else self->f6C = DRAIN_INTERVAL;
        }
    }
    // In a wireless game only the haunted player sees the actor and its trail.
    Act* trail = ((Act*(*)(Act*))func_0205d8e4)(self);
    if (trail && g_0212C504[0] != self->f0B) {
        if (((u32(*)(u32))_Z11Game_IsBusyv)(ctx)) {
            *(s32*)&trail->f30 = 0;
            *(s32*)&trail->f34 = 0;
        }
    }
    if (g_0212C504[0] == self->f0B || !((u32(*)(u32))_Z11Game_IsBusyv)(ctx))
        self->f1C = (self->f1C & ~3u) | 1;
    else self->f1C &= ~3u;
    self->f50 = wraith::En_table[self->f0B].actor->f50;
    func_0204fd40(self);
    // Turn one step towards the player, the shorter way round.
    u32 dir = ((u32(*)(Act*,Act*))F_02086078)(self, wraith::En_table[self->f0B].actor);
    if (((dir - F2B(self)) & 31) >= 16) F2B(self)--;
    else F2B(self)++;
    F2B(self) &= 31;
    // The haunted player is out of play: move to a random player who still has health.
    u8 haunted = self->f0B;
    Act* target;
    if (wraith::En_table[haunted].disabled || U8F((target = wraith::En_table[haunted].actor), 0x45) == 0) {
        u8 candidates[4] = {haunted,haunted,haunted,haunted};
        u32 count = 0;
        for (u32 i = 0; i < wraith::g_0212C7C8.playerCount; i++) {
            if (!wraith::En_table[i].disabled && U8F(wraith::En_table[i].actor,0x45)) candidates[count++] = i;
        }
        if (!count) return;
        self->f14++;
        self->f1C = (self->f1C & ~3u) | 1;
        self->f0B = candidates[((u32(*)(void))Rand32)() % count];
        self->f3C = 0;
        self->f0C = 0xaa;
        *(u16*)&self->f64 = SWITCH_FRAMES;
        a5_sound(SWITCH_SOUND);
        func_02049f38(SWITCH_MESSAGE);
        self->f75 = 0;
        return;
    }
    // Hit with code 0 (wireless only) or 4: move to the player behind the hit.
    if (U8F(target,0x23) != 0xae) {
        u32 hit = U8F(self,0x41);
        if (!(hit & 128)) return;
        hit &= 127;
        if (hit != 0 && hit != 4) return;
        if (!((u32(*)(u32))_Z11Game_IsBusyv)(ctx) && !(U8F(self,0x41) & 127)) return;
        self->f14++;
        self->f1C = (self->f1C & ~3u) | 1;
        self->f0B = ((Act*)self->f4C)->f0A;
        self->f3C = 0;
        self->f0C = 0xaa;
        self->f75 = 0;
        *(u16*)&self->f64 = SWITCH_FRAMES;
        a5_sound(SWITCH_SOUND);
        func_02049f38(SWITCH_MESSAGE);
        return;
    }
    // Nothing left to take: move to a random player who can pay the current amount.
    if (self->f14 == 3 && ((u32(*)(u32))_Z11Game_IsBusyv)(ctx) && self->f75 >= 3) {
        u16 age = LIFETIME - self->f68;
        u8 candidates[4] = {self->f0B,self->f0B,self->f0B,self->f0B};
        self->f75 = 3;
        u32 count = 0;
        u16 amount;
        if (age < DRAIN_5_AFTER) amount = 1;
        else { amount = 5; if (age >= DRAIN_20_AFTER) amount = 20; }
        for (u32 i = 0, playerCount = wraith::g_0212C7C8.playerCount; i < playerCount; i++) {
            if (wraith::g_0212C7C8.rupees[i] >= amount) {
                if (!wraith::En_table[i].disabled && U8F(wraith::En_table[i].actor,0x45)) candidates[count++] = i;
            }
        }
        if (!count) return;
        self->f14++;
        self->f1C = (self->f1C & ~3u) | 1;
        self->f0B = candidates[((u32(*)(void))Rand32)() % count];
        self->f3C = 0;
        self->f0C = 0xaa;
        *(u16*)&self->f64 = SWITCH_FRAMES;
        a5_sound(SWITCH_SOUND);
        func_02049f38(SWITCH_MESSAGE);
        self->f75 = 0;
        return;
    }
    if (((u32(*)(u32))_Z11Game_IsBusyv)(ctx)) return;
    // Outside wireless games, bit 7 of the player's +0x8B sends it to the other of the two players.
    if (!wraith::En_table[self->f0B].switchPlayer) return;
    self->f14++;
    self->f1C = (self->f1C & ~3u) | 1;
    self->f0B ^= 1;
    self->f3C = 0;
    self->f0C = 0xaa;
    *(u16*)&self->f64 = SWITCH_FRAMES;
    a5_sound(SWITCH_SOUND);
    func_02049f38(SWITCH_MESSAGE);
    self->f75 = 0;
}
