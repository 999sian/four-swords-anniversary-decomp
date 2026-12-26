
#include "../region.h"
#include "s08_scenery.h"
#include "s08_local_marker.h"
#include "s08_player_aura.h"

extern "C" void Func_0204bcc8(...);

extern "C" void data_021155f0(...);
extern "C" void func_0204fd40(...);
extern "C" void a5_sound(...);

#define F(T, p, o) (*(T *)((char *)(p) + (o)))
extern "C" char data_020d8a14[];
extern "C" char data_021155b8[];
extern "C" char data_021155c4[];
extern "C" char data_02115628[];
extern "C" char data_0211564c[];
extern "C" char data_02115654[];
extern "C" char data_0211572c[];
extern "C" char data_0211574c[];
extern "C" char data_02115754[];
extern "C" char data_0211575c[];

extern "C" void GetGlobalContext(...);

extern "C" void En_animId(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void WmManager_instance(...);

extern "C" void func_02029a44(...);

extern "C" void g_mainMode(...);

extern "C" void En_fxTable(...);

extern "C" void En_flags(...);

extern "C" void Func_02056f30(...);

extern "C" void MM06_MapOffset(...);

extern "C" void func_0200db54(...);

extern "C" void Ent_CommitDir(...);

extern "C" void L_0208ae78(...);

extern "C" void data_021155d0(...);

extern "C" void func_02021c28(...);


extern "C" void Rand32(...);

extern "C" void MM06_SortInsert(...);

extern "C" void En_table(...);

extern "C" void Mode6_ByteAt(...);

extern "C" void Ent_Free(...);

extern "C" const signed char data_020d8a34[];

extern "C" void g_frameCounter(...);

extern "C" void func_02025d8c(...);

extern "C" void data_02115638(...);


extern "C" void Obj_Commit(...);

extern "C" void Obj_SetTile(...);

extern "C" void Ent_PlaySfx(...);

extern "C" unsigned int Pad_BitMask(unsigned char pal);

extern "C" const unsigned int g_entSlots[];
// Cluster 0x02057ccc..0x0205f848, chunk 02: 0x02059c30 .. 0x0205af04.
//
// This run is the "spawner" half of the mask-actor subsystem.  The record is the
// same per-slot actor the rest of the slice uses, but the offsets that matter
// here are the ones the allocator and the draw-commit path touch:
//
//   +0x0A  kind / class id        - indexes g_0212CED8 (0x94-byte records) and
//                                   the per-kind u16 tables 0x02115630/0x02115638
//   +0x0B  sub-kind
//   +0x0C  u32 payload (a tile attribute word)
//   +0x14  state index 1..N, dispatched through the thunk tables
//                                   0x021155B8/0x021155C4/0x02115628/0x0211564C/
//                                   0x02115654/0x0211572C/0x0211574C/0x02115754/
//                                   0x0211575C with `blx r1`
//   +0x16  a latch byte
//   +0x17  down-counting sub-step timer
//   +0x18  direction / step index
//   +0x1B  animation id
//   +0x1C  packed control word; bits 0..1, 14..17, 20..23, 30..31 are poked
//   +0x20  palette / effect id
//   +0x29  a one-shot flag (0x80 is tested)
//   +0x2E  a one-shot flag
//   +0x30 / +0x34  a pair of u32s copied into a spawned record
//   +0x32 / +0x36  12.4 fixed-point screen x / y (signed halves)
//   +0x3A  signed half, a cooldown
//   +0x40 / +0x46  small byte counters
//   +0x4C  pointer to the "owner" record; x/y/0x3A are copied out of it
//   +0x50  a u16 tile-word (top bits are the palette / page)
//   +0x52  slot index into the global u32 table at 0x02134954
//   +0x5E  a two-bit field
//   +0x60  a 32-bit mask compared against g_msTable[+0x52]
//   +0x64  a 32-bit mask/counter (read as u16 by the pulse state)
//   +0x68..0x70  a block of u16 tile coordinates
//
// The 0x94-byte records: 0x0212CEB0 is indexed by *player* id (its +0x08 is a
// u16 flag word, its +0x28 an actor pointer); 0x0212CED8 is indexed by *kind*
// (its +0x00 is the actor pointer, its +0x0E the u16 flag word).  0x0212C7C8 is
// the global game state: +0x00 a record count, +0x4C and +0x6D byte flag words.
//
// rom: 0x02059c30 func_02059c30 (Ms_Timer60)
// rom: 0x02059c78 func_02059c78 (Ms_SpawnFx)
// rom: 0x02059d90 func_02059d90 (Ms_Scatter)
// rom: 0x02059e7c func_02059e7c (Ms_DropCopy)
// rom: 0x02059f28 func_02059f28 (Ms_Advance)
// rom: 0x02059f90 func_02059f90 (Ms_Retreat)
// rom: 0x02059fd8 func_02059fd8 (Ms_Enter)
// rom: 0x0205a050 func_0205a050 (Ms_Step3)
// rom: 0x0205a0d0 func_0205a0d0 (Ms_Warp)
// rom: 0x0205a1b0 func_0205a1b0 (Ms_Place)
// rom: 0x0205a42c func_0205a42c (Ms_Enter2)
// rom: 0x0205a480 func_0205a480 (Ms_Enter3)
// rom: 0x0205a508 func_0205a508 (Ms_Enter4)
// rom: 0x0205a560 func_0205a560 (Ms_Tick4)
// rom: 0x0205a594 func_0205a594 (Ms_Pulse)
// rom: 0x0205a758 Cls_02115724_vf00 (Ms_Vf00)
// rom: 0x0205a798 Cls_02115724_vf01 (Ms_Vf01)
// rom: 0x0205a80c func_0205a80c (Ms_Throw)
// rom: 0x0205a8e8 func_0205a8e8 (Ms_Sync)
// rom: 0x0205aa14 func_0205aa14 (Ms_Grab)
// rom: 0x0205aae8 func_0205aae8 (Ms_Drag)
// rom: 0x0205ad40 func_0205ad40 (Ms_Summon)
// rom: 0x0205ade8 func_0205ade8 (Ms_Enter5)
// rom: 0x0205ae5c func_0205ae5c (Ms_Follow)

#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// rom: 0x0211565c data_0211565c
// Ms_Place adds timer&15's signed phase to the stored base Y coordinate.
// The second union member preserves the original word alignment.
union MsVerticalBobPhases {
    s8 yOffsets[16];
    u32 wordAlignment;
};
typedef char MsVerticalBobPhases_size_check[(sizeof(MsVerticalBobPhases) == 16) ? 1 : -1];
extern "C" MsVerticalBobPhases data_0211565c = {
    { 0, 1, 2, 3, 3, 2, 1, 0, 0, -1, -2, -3, -3, -2, -1, 0 }
};
// rom: 0x0211566c data_0211566c
// Ms_Warp indexes eight-byte records: x/y go to actor +0x32/+0x36,
// tileAttribute to +0x0c, and the last bytes to control-word bits 14/30.
struct MsSpawnPlacement {
    s16 x;
    s16 y;
    s16 tileAttribute;
    u8 controlBits14;
    u8 controlBits30;
};
#define gMsSpawnPlacements data_0211566c
extern "C" MsSpawnPlacement gMsSpawnPlacements[23] = {
    { 0, 0, 0, 1, 1 },
    { 0, 0, 0, 0, 0 },
    { 0, 0, 16, 3, 3 },
    { 64, 16, 20, 3, 3 },
    { 128, 36, 22, 3, 3 },
    { 192, 48, 24, 3, 3 },
    { 128, 96, 10, 3, 2 },
    { 192, 128, 32, 3, 2 },
    { 0, 0, 40, 2, 2 },
    { 0, 0, 64, 2, 2 },
    { 54, 8, 0, 0, 0 },
    { 66, 8, 0, 0, 0 },
    { 78, 8, 0, 0, 0 },
    { 90, 8, 0, 0, 0 },
    { 102, 8, 0, 0, 0 },
    { 114, 8, 0, 0, 0 },
    { 132, 8, 0, 0, 0 },
    { 150, 8, 0, 0, 0 },
    { 162, 8, 0, 0, 0 },
    { 174, 8, 0, 0, 0 },
    { 186, 8, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
    { 120, 10, 0, 0, 0 },
};


struct P30 { u16 lo; s16 x; };
struct P34 { u16 lo; s16 y; };
union U30  { u32 w; P30 s; };
union U34  { u32 w; P34 s; };
union U64  { u32 w; u16 h; };

struct MsAct {
    u8      f00[0x0A];
    u8      f0A;        // kind
    u8      f0B;        // sub-kind
    u32     f0C;        // tile attribute word
    u8      f10[0x04];
    u8      f14;        // state
    u8      f15;
    u8      f16;        // latch
    u8      f17;        // sub-step timer
    u8      f18;        // direction / step index
    u8      f19[0x02];
    u8      f1B;        // anim id
    u32     f1C;        // packed control word
    u8      f20;        // palette id
    u8      f21[0x07];
    u8      f28;
    u8      f29;        // one-shot flag (0x80 tested)
    u8      f2A;
    u8      f2B;
    u8      f2C[0x02];
    u8      f2E;        // one-shot flag
    U30     f30;        // 0x30: a u32 word, or +0x32 as the 12.4 x
    U34     f34;        // 0x34: a u32 word, or +0x36 as the 12.4 y
    u8      f38[0x02];
    s16     f3A;        // cooldown
    u8      f3C[0x04];
    u8      f40;        // 0x40
    u8      f41[0x05];
    u8      f46;        // 0x46
    u8      f47[0x05];
    MsAct*  f4C;        // owner
    u16     f50;        // tile word
    u8      f52;        // slot index
    u8      f53[0x0B];
    u8      f5E;
    u32     f60;        // mask
    U64     f64;        // 0x64, a 32-bit mask or a u16 countdown
    u16     f68;
    u16     f6A;
    u16     f6C;
    u16     f6E;
    u16     f70;
};

// Type provenance.  The guards above fix WHERE each field lands; nothing there says
// what it IS, and a wrong type shows up as a wrong load WIDTH rather than a wrong
// displacement - so it reads as a register-choice tie, not as a layout bug.  The
// non-obvious ones, read off the ROM's access widths by hand:
//   +0x0C  str r2,[r4,#12]                word   -> u32
//   +0x30  ldr/str rN,[..,#48]            word   -> U30.w, with +0x32 as the s16 overlay
//   +0x34  ldr/str rN,[..,#52]            word   -> U34.w, with +0x36 as the s16 overlay
//   +0x4C  ldr r4,[r5,#76] and str r0,[..] word   -> pointer (the actor's; the
//         ldrb r3,[r0,#76] at 0x02059e8c is the GLOBAL's +0x4C byte, not this field)
//   +0x64  str r0,[r4,#100] word AND ldrh  both  -> U64, a word mask or a u16 countdown
// An automated width audit over the disassembly is NOT usable here: it cannot tell
// an actor base register from a table or global base, and that ambiguity produces
// exactly the contradictions above.

// The 0x94-byte per-player / per-kind record.  Both tables share the layout.
struct Rec94 {
    MsAct*  f00;        // kind table: the actor
    u8      f04[0x04];
    u16     f08;        // player table: flag word
    u8      f0A[0x04];
    u16     f0E;        // kind table: flag word
    u8      f10[0x18];
    MsAct*  f28;        // player table: the actor
    u8      f2C[0x14];
    u16     f40[34];
    u8      f84[0x10];
};

// The 8-byte per-kind spawn table at 0x0211566C.
struct Rec8 {
    s16     f00;
    s16     f02;
    u32     f04;
    u8      f06;
    u8      f07;
};

struct G7C8 {            // 0x0212C7C8, the global game state
    u8      f00;        // record count
    u8      f01[0x4B];
    u8      f4C;
    u8      f4D[0x20];
    u8      f6D;
};

struct G75C {            // 0x0212C75C
    u8      f00[0x0A];
    u16     f0A;
    u16     f0C;
    u8      f10[0x08];
    u16     f16;
    u16     f18;
};

struct G648 {            // 0x0212C648
    MsAct*  f00;
    u8      f04[0x1C];
    s16     f20;
    s16     f22;
};

extern u8      g_021349c0[0x15]; // 0x021349C0, u8 at +0x14
extern u16     g_212c594;           // 0x0212C594

// Offset guards.  These assert DIRECT members only.  I originally wrote that the
// nested overlay members at +0x32/+0x36 (inside the U30/U34 words) could not be
// asserted because `&((U30*)0)->s.x` is a non-constant expression on dsi/1.2p1.
// That was wrong, and I recorded it as a compiler limitation without testing it.
// Measured: the form is accepted for a *matching* expectation
// (`s.x == 0x02` compiles) and rejected for a non-matching one, while trivially-true
// expectations on the union itself (`w == 0x00`, `s.lo == 0x00`) are rejected too -
// so the form is unreliable on union members, not unsupported, and no conclusion
// about an offset can be drawn from it either way.  The overlay offsets are instead
// pinned by codegen: Ms_Throw and Ms_SpawnFx are byte-exact and emit `ldrsh [r4,#0x32]`
// and `ldrsh [r4,#0x36]`, which is the only evidence that matters for the layout.
//
// A field name here restates the offset it must land at, so the
// two defects this file actually hit - an anonymous union collapsing its overlay
// to the first member, and a widened field shifting everything after it - become
// build failures instead of wrong displacement immediates.  Verified against the
// target compiler with a planted-wrong expectation, not just a clean run.
#define OFF(f) ((int)(long)&((MsAct*)0)->f)
#define AT(f, n) typedef char off_##f##_##n[(OFF(f) == (n)) ? 1 : -1]
AT(f0A, 0x0A); AT(f0B, 0x0B); AT(f0C, 0x0C); AT(f14, 0x14); AT(f16, 0x16);
AT(f17, 0x17); AT(f18, 0x18); AT(f1B, 0x1B); AT(f1C, 0x1C); AT(f20, 0x20);
AT(f28, 0x28); AT(f29, 0x29); AT(f2B, 0x2B); AT(f2E, 0x2E); AT(f3A, 0x3A);
AT(f40, 0x40); AT(f46, 0x46); AT(f4C, 0x4C); AT(f50, 0x50); AT(f52, 0x52);
AT(f5E, 0x5E); AT(f60, 0x60); AT(f64, 0x64); AT(f68, 0x68); AT(f6C, 0x6C);
AT(f70, 0x70);
typedef char off_Rec94_f28[(int)(long)&((Rec94*)0)->f28 == 0x28 ? 1 : -1];
typedef char off_Rec94_f40[(int)(long)&((Rec94*)0)->f40 == 0x40 ? 1 : -1];
typedef char off_G7C8_f4C[(int)(long)&((G7C8*)0)->f4C == 0x4C ? 1 : -1];
typedef char off_G7C8_f6D[(int)(long)&((G7C8*)0)->f6D == 0x6D ? 1 : -1];

extern MsAct* F_0204bcc8(void);
extern void    F_0204be88(MsAct* a);
extern void    F_0204fd40(MsAct* a);
extern void    F_0204fe4(MsAct* a);
extern u32     F_02025d8c(u8 kind);
extern void    F_02021c28(u16 a, u16 b, u16 c);
extern long long F_0200db54(s32 seed, s32 v);  // 0x0200DB54: returns r0:r1, integer result in r1
extern s16     F_02029a44(s32 a);
extern u32     F_02055f18(MsAct* a);
extern u32     F_0205610c(u32 i);
extern u32     F_02056f30(u16 a);
extern MsAct*  F_02076858(int kind, int sub, int arg);
extern void    F_020768d8(MsAct* a);
extern void    F_02076fe0(s32 id);
extern u32     F_0208455c(void);
extern int     F_02085024(MsAct* a, void* p, u8 slot);
extern void    F_02085980(MsAct* a);
extern void    F_020859e0(MsAct* a, u32 v);
extern void    F_02085f80(u32 id);
extern void    F_0208ae30(MsAct* a);
extern void    F_0208ae78(MsAct* a);
extern void    F_0208da4c(void);
extern u32     F_0208de54(void);
extern u8*     F_02093b5c(void);

extern u32     g_msTable[];      // 0x02134954
extern u32     g_20cf9b8[];      // 0x020CF9B8
extern s8      g_208a34[];       // 0x020D8A34
extern u16     g_2155d0[];       // 0x021155D0
extern u8      g_2155f0[];       // 0x021155F0
extern const s8 g_215630[];       // 0x02115630
extern s8      g_215638[];       // 0x02115638
extern Rec8    g_21566c[];       // 0x0211566C
extern s8      g_21565c[];       // 0x0211565C
extern u8      g_212c4e4;        // 0x0212C4E4
extern u8      g_212c4f4;        // 0x0212C4F4

extern u8      g_212c618;        // 0x0212C618
extern G7C8    g_212c7c8;        // 0x0212C7C8
extern G648    g_212c648;        // 0x0212C648
extern G75C    g_212c75c;        // 0x0212C75C
extern u8      g_21348d8;       // 0x021348D8
extern Rec94   g_players[];      // 0x0212CEB0
extern Rec94   g_kinds[];        // 0x0212CED8

// The two Cls_02115724 vtable slots are named Ms_Vf00/Ms_Vf01 rather than dsd's
// Cls_02115724_vf00/vf01: those addresses were gaps, so _dsd_gap@main_64.o already
// defines the dsd names and `make link-src` fails with Multiply-defined. The name is
// not an input to codegen, so the bytes are unaffected.
extern "C" void func_0205a8e8(MsAct* a);
extern "C" void func_0205aae8(MsAct* a);
extern "C" void func_0205ae5c(MsAct* a);

// rom: 0x02059c30 func_02059c30 (Ms_Timer60)
extern "C" void func_02059c30(MsAct* a) {
    a->f17 = a->f17 - 1;
    if (a->f17 == 0) {
        a->f14 = a->f14 + 1;
        a->f17 = 60;
    }
}

// rom: 0x02059c58 func_02059c58 (Tiny_20_02059c58)
extern "C" int func_02059c58(int r0)
{
    int r1;
    r1 = F(u8, r0, 23);
    r1 = r1 - 1;
    F(u8, r0, 23) = r1;
    if ((r1 & 255) == 0) {
        r1 = F(u8, r0, 20);
        r1 = r1 + 1;
        F(u8, r0, 20) = r1;
    }
    return r0;
}
// rom: 0x02059c78 func_02059c78 (Ms_SpawnFx)
extern "C" void func_02059c78(MsAct* a) {
    u16 t = a->f70;
    a->f70 = t - 1;
    if (t != 0) {
        MsAct* n;
        u16 w, h;
        int rx, ry;
        if (F_0208455c() & 7) {
            return;
        }
        if (*(u8*)REGW(0x0212c4f4, 0x0212c4d4, 0x0212c5b4) >= 0x70) {
            return;
        }
        n = F_02076858(0, a->f34.s.y & 0xFF, 1);
        if (n == 0) {
            return;
        }
        w = a->f6C;
        h = a->f6E;
        rx = (F_0208455c() % w) * 16 + 8;
        ry = (F_0208455c() % h) * 16 + 8;
        n->f30.s.x = a->f68 + rx;
        n->f34.s.y = a->f6A + ry;
        n->f52 = a->f52;
        n->f17 = 3;
        n->f50 = a->f50;
        F_020768d8(n);
        ((void (*)(MsAct*))L_0208ae78)(n);
        return;
    }
    g_msTable[a->f52] = g_msTable[a->f52] | ((u32*)g_entSlots)[a->f0B];
    F_0204be88(a);
}

// rom: 0x02059d74 func_02059d74 (Dispatch_A_02059d74)
extern "C" int func_02059d74(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 10);
    r1 = ((int)data_021155c4);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02059d90 func_02059d90 (Ms_Scatter)
extern "C" void func_02059d90(MsAct* a) {
    MsAct* n;
    u8 r = F_0208455c() & 7;
    int k = r * 2;
    int k1 = k + 1;
    F_02021c28(0x132, (((u16*)data_021155d0)[k] >> 4) | (((((u16*)data_021155d0)[k1] + 0xE0) >> 4) << 6), a->f50);
    n = F_02076858(0, 3, 0);
    if (n) {
        n->f52 = a->f52;
        n->f50 = a->f50;
        n->f30.s.x = ((u16*)data_021155d0)[k];
        n->f34.s.y = ((u16*)data_021155d0)[k1];
    }
    n = F_02076858(0x19, 0, 0);
    if (n) {
        n->f52 = a->f52;
        n->f50 = a->f50;
        n->f30.s.x = ((u16*)data_021155d0)[k];
        n->f34.s.y = ((u16*)data_021155d0)[k1] + 0xD0;
    }
    F_0204be88(a);
}

// rom: 0x02059e7c func_02059e7c (Ms_DropCopy)
extern "C" void func_02059e7c(MsAct* a) {
    if (g_212c7c8.f4C & (1 << (a->f52 - 1))) {
        MsAct* n = F_02076858(0, 5, 0);
        if (n) {
            n->f52 = a->f52;
            n->f50 = a->f50;
            n->f30.s.x = a->f30.s.x;
            n->f34.s.y = a->f34.s.y;
        }
    }
    F_0204be88(a);
}

// rom: 0x02059ee8 func_02059ee8 (Dispatch_14_02059ee8)
extern "C" int func_02059ee8(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_021155b8);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02059f04 func_02059f04 (Calls_fn_020460e8)
extern "C" int func_02059f04(int r0)
{
    int r1, r4;
    r4 = (r0);
    r0 = F(u8, r4, 11);
    r0 = Pad_BitMask(r0);
    r1 = F(u8, r4, 20);
    F(int, r4, 96) = r0;
    r0 = r1 + 1;
    F(u8, r4, 20) = r0;
    return r0;
}
// rom: 0x02059f28 func_02059f28 (Ms_Advance)
extern "C" void func_02059f28(MsAct* a) {
    if (a->f60 != (a->f60 & g_msTable[a->f52])) {
        return;
    }
    MsAct* n = F_0204bcc8();
    if (n) {
        if (F_02085024(n, &g_2155f0[a->f17 * 8], a->f52)) {
            n->f52 = a->f52;
        }
    }
    a->f14 = a->f14 + 1;
}

// rom: 0x02059f90 func_02059f90 (Ms_Retreat)
extern "C" void func_02059f90(MsAct* a) {
    if (a->f60 != (a->f60 & g_msTable[a->f52])) {
        a->f14 = a->f14 - 1;
    }
}

// rom: 0x02059fbc func_02059fbc (Dispatch_14_02059fbc)
extern "C" int func_02059fbc(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115628);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02059fd8 func_02059fd8 (Ms_Enter)
extern "C" void func_02059fd8(MsAct* a) {
    a->f14 = a->f14 + 1;
    a->f1C = (a->f1C & ~3u) | 1;
    a->f1C = (a->f1C & ~0x30u) | 0x10;
    a->f2E = 1;
    a->f1C = (a->f1C & ~0xF0000u) | ((F_02025d8c(a->f0A) & 15) << 16);
    a->f20 = a->f20 + ((u8*)data_02115638)[a->f0A];
    a->f3A = -4;
}

// rom: 0x0205a050 func_0205a050 (Ms_Step3)
extern "C" void func_0205a050(MsAct* a)
{
    if (g_212c594 & 7) return;
    a->f17 = a->f17 + 1;
    a->f3A = g_215630[a->f17 & 7] - 8;
}

// rom: 0x0205a090 func_0205a090 (Dispatch_A_0205a090)
extern "C" int func_0205a090(int r0, int r1)
{
    int r2;
    r2 = F(u8, r0, 10);
    if ((u32)r2 < (u32)23) goto L_205a0b4;
    r1 = ((int)data_02115654);
    r2 = r2 - 23;
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
L_205a0b4:;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_0211564c);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205a0d0 func_0205a0d0 (Ms_Warp)
extern "C" void func_0205a0d0(MsAct* a) {
    MsSpawnPlacement* p;
    a->f1C = (a->f1C & ~3u) | 2;
    a->f2B = 8;
    a->f14 = a->f14 + 1;
    F_020859e0(a, a->f0A);
    p = gMsSpawnPlacements;
    a->f30.s.x = p[a->f0A].x;
    p = &p[a->f0A];
    a->f34.s.y = p->y;
    a->f0C = p->tileAttribute;
    a->f1C = (a->f1C & ~0xC000u) | ((u32)(p->controlBits14 << 30) >> 16);
    a->f1C = (a->f1C & ~0xC0000000u) | (p->controlBits30 << 30);
    if ((u8)(a->f0A + 0xF8) <= 1) {
        a->f30.s.x = F_0208455c() & 0xFF;
        a->f34.s.y = (F_0208455c() & 0x1F) + 0x70;
        a->f18 = a->f34.s.y;
        a->f17 = F_0208455c() & 15;
    }
    if (a->f0B != 0) {
        a->f30.s.x = a->f30.s.x + 0x100;
    }
}

// rom: 0x0205a1b0 func_0205a1b0 (Ms_Place)
// Moves a scenery actor for this frame, by its kind: some keep their place on a scrolling background (and are
// freed once g_021349c0[0x14] is set), others drift to the right and start again from the left.
// F_0204fd40 moves the actor by its speed (f0C), F_02085980 runs its animation, F_020859e0 starts one.
extern "C" void func_0205a1b0(MsAct* actor) {
    switch (actor->f0A) {
    case SCENERY_ON_BG_A:
        actor->f30.s.x = 88 - g_212c75c.f16;
        actor->f34.s.y = 60 - g_212c75c.f18;
        if (g_021349c0[0x14] != 0) {
            F_0204be88(actor);
        }
        return;
    case SCENERY_ON_BG_B:
        actor->f30.s.x = 88 - g_212c75c.f0A;
        actor->f34.s.y = 60 - g_212c75c.f0C;
        if (g_21348d8 == 0) {    // the language: the first one has it 3 pixels further right
            actor->f30.s.x = actor->f30.s.x + 3;
        }
        if (g_021349c0[0x14] != 0) {
            F_0204be88(actor);
        }
        return;
    case SCENERY_DRIFT_1:
    case SCENERY_DRIFT_2:
    case SCENERY_DRIFT_3:
    case SCENERY_DRIFT_4:
    case SCENERY_DRIFT_5:
        F_0204fd40(actor);
        if (actor->f30.s.x > 0x130) {
            actor->f30.s.x = -64;
        }
        return;
    case SCENERY_DRIFT_BIG:
        F_0204fd40(actor);
        if (actor->f30.s.x > 0x180) {
            actor->f30.s.x = -128;
        }
        return;
    case SCENERY_BOB_A:
    case SCENERY_BOB_B:
        F_02085980(actor);
        F_0204fd40(actor);
        // Off the right side: come back from the left at a random height and speed
        if (actor->f30.s.x > 0x100) {
            actor->f30.s.x = -(F_0208455c() & 63) - 16;
            actor->f34.s.y = (F_0208455c() & 31) + 0x70;
            actor->f18 = actor->f34.s.y;             // the height it bobs around
            actor->f0C = (F_0208455c() & 15) + 32;
            actor->f16 = 0;                          // not vanishing
            actor->f1C = (actor->f1C & ~MS_DISPLAY_MASK) | MS_DISPLAY_SCREEN;
            actor->f17 = F_0208455c() & 15;          // where in the bob it starts
            F_020859e0(actor, actor->f0A);
        }
        if (actor->f16 == 0) {
            // A 1 in 1024 chance each frame to vanish
            if ((F_0208455c() & 0x3FF) == 13) {
                F_020859e0(actor, SCENERY_ANIM_VANISH);
                actor->f16 = 1;
            }
        } else if (actor->f29 == MS_ANIM_ENDED) {
            // Gone: hide it at the right side, so that it soon comes back from the left
            actor->f1C = actor->f1C & ~MS_DISPLAY_MASK;
            actor->f30.s.x = 0x100;
        }
        actor->f34.s.y = actor->f18 + g_21565c[actor->f17 & 15];
        if ((g_212c594 & 31) == 0) {
            actor->f17 = actor->f17 + 1;
        }
        return;
    case SCENERY_FIXED:
        if (g_21348d8 != 0) {
            actor->f34.s.y = 9;
        }
        if (g_021349c0[0x14] != 0) {
            F_0204be88(actor);
        }
        return;
    }
}

// rom: 0x0205a42c func_0205a42c (Ms_Enter2)
extern "C" void func_0205a42c(MsAct* a) {
    if (a->f14 != 0) {
        return;
    }
    a->f14 = 1;
    a->f1B = 0x9F;
    a->f20 = 0;
    a->f1C = (a->f1C & ~3u) | 2;
    a->f1C = (a->f1C & ~0xC0u) | 0xC0;
    a->f30.s.x = 0x78;
    a->f34.s.y = 0x48;
}

// rom: 0x0205a480 func_0205a480 (Ms_Enter3) bpcxy
extern "C" void func_0205a480(MsAct* a) {
    if (a->f14 == 0) {
        a->f14 = 1;
        a->f1B = 0x6B;
        a->f20 = 0x80;
        a->f1C = (a->f1C & ~3u) | 2;
        a->f1C = (a->f1C & ~0xC0u) | 0xC0;
        a->f1C = (a->f1C & ~0xF0000u) | 0xF0000;
        a->f30.s.x = 0xE4;
        a->f34.s.y = 0x58;
        F_020859e0(a, 0);
        return;
    }
    F_02085980(a);
}

// rom: 0x0205a4ec func_0205a4ec (Dispatch_14_0205a4ec)
extern "C" int func_0205a4ec(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020d8a14);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205a508 func_0205a508 (Ms_Enter4)
extern "C" void func_0205a508(MsAct* a)
{
    a->f14 = a->f14 + 1;
    a->f1C = (a->f1C & ~3u) | 1;
    a->f2E = 0;
    if (a->f0A == 1) {
        a->f34.s.y = a->f34.s.y - 8;
        a->f17 = 40;
    }
    F_020859e0(a, 0);
    Ent_PlaySfx(0x2a);
}

// rom: 0x0205a560 func_0205a560 (Ms_Tick4)
extern "C" void func_0205a560(MsAct* a) {
    F_02085980(a);
    if (a->f0A == 1) {
        u8 t = a->f17;
        a->f17 = t - 1;
        if (t == 0) {
            F_0204be88(a);
        }
    }
}

// rom: 0x0205a594 func_0205a594 (Ms_Pulse)
struct MsR94h { u16 h; u8 pad[0x92]; };
struct MsCtl2 { u32 b : 2; u32 rest : 30; };
// PlayerAura_Update: actor type 0x2b (playerSlot is the player's index). For ten seconds the player blinks and gives
// off twinkles, can't be held by enemies and attacks with their own body; both effects slow down as framesLeft drops.
extern "C" void func_0205a594(MsAct* actor) {
    PlayerAuraActor* aura = (PlayerAuraActor*)actor;
    PlayerAuraActor* player;
    int offset;
    PlayerAuraActor* twinkle;
    u16 framesLeft;
    u8 blinkTimer;
    u8 twinkleTimer;
    player = ((PlayerActorRec*)En_fxTable)[aura->playerSlot].actor;
    if (aura->state != 0) {
        framesLeft = aura->framesLeft;
        aura->framesLeft = framesLeft - 1;
        if (framesLeft != 0) {
            player->displayFlags = (player->displayFlags & ~MS_DISPLAY_MASK) | MS_DISPLAY_NORMAL;
            blinkTimer = aura->blinkTimer;
            aura->blinkTimer = blinkTimer - 1;
            if (blinkTimer == 0) {
                ((MsDisplayBits*)&player->displayFlags)->display ^= MS_DISPLAY_NORMAL;
                aura->blinkTimer = AURA_BLINK_FAST;
                if (aura->framesLeft < AURA_FRAMES_ENDING) {
                    aura->blinkTimer = AURA_RATE_ENDING;
                    if (aura->framesLeft < AURA_FRAMES_LAST) {
                        aura->blinkTimer = AURA_RATE_LAST;
                    }
                }
            }
            twinkleTimer = aura->twinkleTimer;
            aura->twinkleTimer = twinkleTimer - 1;
            if (twinkleTimer == 0) {
                aura->twinkleTimer = AURA_TWINKLE_FAST;
                if (aura->framesLeft < AURA_FRAMES_ENDING) {
                    aura->twinkleTimer = AURA_RATE_ENDING;
                    if (aura->framesLeft < AURA_FRAMES_LAST) {
                        aura->twinkleTimer = AURA_RATE_LAST;
                    }
                }
                twinkle = (PlayerAuraActor*)Actor_Spawn(ACTOR_TYPE_EFFECT, EFFECT_TWINKLE, 0);
                if (twinkle) {
                    offset = Random32() & AURA_SPARKLE_SPREAD;
                    if (Random32() & 1) {
                        offset = -offset;
                    }
                    twinkle->posX = player->posX + offset;
                    offset = Random32() & AURA_SPARKLE_SPREAD;
                    if (Random32() & 1) {
                        offset = -offset;
                    }
                    twinkle->posY = player->posY + offset;
                }
            }
            ((PlayerFlagsRec*)En_flags)[aura->playerSlot].flags |= PLAYER_CANT_BE_HELD;
            player->attackType = AURA_ATTACK_TYPE;
            player->pushForce = AURA_PUSH_FORCE;
        } else {
            player->displayFlags = (player->displayFlags & ~MS_DISPLAY_MASK) | MS_DISPLAY_NORMAL;
            Actor_Free(actor);
        }
    } else {
        aura->state = aura->state + 1;
        aura->blinkTimer = AURA_RATE_ENDING;
        aura->twinkleTimer = AURA_RATE_LAST;
        aura->framesLeft = AURA_FRAMES;
    }
}

// rom: 0x0205a73c Cls_02115724__vptr_user1 (Cls_02115724__vptr_user1)
extern "C" int Cls_02115724__vptr_user1(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_0211572c);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205a758 Cls_02115724_vf00 (Ms_Vf00)
extern "C" void Cls_02115724_vf00(MsAct* a)
{
    a->f14 = a->f14 + 1;
    a->f60 = Pad_BitMask(a->f0B);
    a->f64.w = g_entSlots[a->f0A];
    a->f18 = 30;
}

// rom: 0x0205a798 Cls_02115724_vf01 (Ms_Vf01)
extern "C" void Cls_02115724_vf01(MsAct* a) {
    if (a->f18 != 0) {
        a->f18 = a->f18 - 1;
        return;
    }
    u32 slot = a->f52;
    if (a->f60 == (a->f60 & g_msTable[slot])) {
        g_msTable[slot] = g_msTable[slot] & ~a->f64.w;
    } else {
        g_msTable[slot] = g_msTable[slot] | a->f64.w;
        if (a->f17 == 0) {
            F_0204be88(a);
        }
    }
}

// rom: 0x0205a80c func_0205a80c (Ms_Throw)
extern "C" void func_0205a80c(MsAct* a) {
    switch (a->f14) {
    case 0:
        a->f14 = a->f14 + 1;
        a->f60 = Pad_BitMask(a->f0A);
        return;
    case 1:
        break;
    default:
        return;
    }
    u32 slot = a->f52;
    if (a->f60 != (a->f60 & g_msTable[slot])) {
        return;
    }
    F_020768d8(a);
    MsAct* n = F_02076858(0x21, a->f0B, 0);
    if (n) {
        n->f30.w = a->f30.w;
        n->f34.w = a->f34.w;
        F_0208ae30(n);
    }
    s32 v = ((a->f34.s.y >> 4) * 64) | (a->f30.s.x >> 4);
    F_02021c28(a->f17 + 9 + 0x100, (u16)v, a->f50);
    func_0205a8e8(a);
    F_02076fe0(16);
    F_0204be88(a);
}

// rom: 0x0205a8e8 func_0205a8e8 (Ms_Sync)
extern "C" void func_0205a8e8(MsAct* a) {
    Rec94* r;
    u8* map;
    int i;
    map = ((u8* (*)(u16))Func_02056f30)(a->f50);
    for (i = 0; i < g_212c7c8.f00; i++) {
        r = &((Rec94*)En_table)[i];
        MsAct* e = r->f28;
        if (e != 0 && (e->f30.s.x >> 4) == (a->f30.s.x >> 4) && (e->f34.s.y >> 4) == (a->f34.s.y >> 4)
            && (e->f50 >> 14) == (a->f50 >> 14)) {
            int j;
            for (j = 0; j <= 0x20; j += 2) {
                u16 t = r->f40[j];
                if (t != 0xFFFF) {
                    if (map[t + 0x2004] != 0xF) {
                        r->f28->f30.s.x = (t & 0x3F) * 16 + 8;
                        r->f28->f34.s.y = ((r->f40[j] & 0xFC0) >> 2) + 6;
                        break;
                    }
                    if (j == 0x1E) {
                        MM06_MapOffset(r->f28);
                    }
                }
            }
        }
    }
}

// rom: 0x0205a9f8 func_0205a9f8 (Dispatch_14_0205a9f8)
extern "C" int func_0205a9f8(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_0211574c);
    r1 = (((int*)r1)[r2]);
r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205aa14 func_0205aa14 (Ms_Grab)
extern "C" void func_0205aa14(MsAct* a) {
    if (a->f0A == 0) {
        a->f1C = (a->f1C & ~3u) | 1;
        Rec94* rec = *(Rec94**)REGW(0x0212c53c, 0x0212c51c, 0x0212c5fc);
        F_0208da4c();
        if (F_0208de54() == 0) {
            rec = &g_players[*F_02093b5c()];
        }
        a->f1C = (a->f1C & ~0xF0000u) | (((rec->f28->f0A + 7) & 0xF) << 16);
        a->f4C = rec->f28;
    } else {
        a->f1C = (a->f1C & ~3u) | 2;
    }
    a->f1C = a->f1C & ~0xC000u;
    a->f1C = a->f1C & ~0xC0000000u;
    a->f1C = a->f1C | 0x40000000u;
    a->f17 = a->f0B;
    a->f14 = a->f14 + 1;
    F_020859e0(a, 0);
    func_0205aae8(a);
}

// LocalMarker_Follow: keeps the marker bobbing over its player, and frees it when its time is up, when it's turned
// off or when the player isn't this console's any more. f0B is how many frames it lasts (0 = until turned off),
// f17 those left.
extern "C" void func_0205aae8(MsAct* marker) {
    MsAct* player = marker->f4C;
    marker->f30.s.x = player->f30.s.x;
    marker->f34.s.y = player->f34.s.y;
    marker->f3A = player->f3A + gMarkerBobHeights[marker->f18 & 7];
    if (marker->f0A == 1) marker->f3A -= 8;
    if (*(u16*)g_frameCounter & 1) marker->f18++;

    // Drawn only while the HUD is on
    void* context = ((void* (*)(void))GetGlobalContext)();
    if (*(u8*)REGW(0x0212c618, 0x0212c5f8, 0x0212c6d8) != 0
        && *(u16*)((u8*)En_animId + marker->f4C->f0A * 0x94) != PLAYER_ANIM_NO_MARKER
        && !(g_212c7c8.f6D & LOCAL_MARKER_HIDDEN)) {
        marker->f1C = (marker->f1C & ~MS_DISPLAY_MASK) | MS_DISPLAY_NORMAL;
    } else {
        marker->f1C = marker->f1C & ~MS_DISPLAY_MASK;
    }

    if (((u32 (*)(void*))_Z11Game_IsBusyv)(context) == 0) {
        if (marker->f4C != ((Rec94*)En_fxTable)[*F_02093b5c()].f00
            || (marker->f0B != marker->f17 && (F_02093b5c()[7] & SESSION_MARKER_RESTART))) {
            ((void (*)(MsAct*))Ent_Free)(marker);
            return;
        }
    }

    if (marker->f0B != 0) {
        // The time only runs while the player is in view
        MarkerCamera* camera = (MarkerCamera*)REGW(0x0212c648, 0x0212c628, 0x0212c708);
        if (marker->f4C == camera->target) {
            s16 width = (s16)((s16)((int (*)(s32))Math_Abs)(marker->f4C->f30.s.x - camera->x - 0x80) * 2);
            s16 height = (s16)((s16)((int (*)(s32))Math_Abs)(marker->f4C->f34.s.y - camera->y - 0x60) * 2);
            if (width < 0x120 && height < 0xe0) marker->f17--;
        } else if (*(u8*)g_mainMode == MAIN_MODE_10) {
            marker->f17--;
        }
        if (marker->f17 == 0) {
            ((void (*)(MsAct*))Ent_Free)(marker);
            g_212c7c8.f6D &= ~LOCAL_MARKER_TIMED;
            return;
        }
        if (!(g_212c7c8.f6D & LOCAL_MARKER_TIMED)) ((void (*)(MsAct*))Ent_Free)(marker);
        return;
    }
    if (g_212c7c8.f6D & LOCAL_MARKER_OFF) ((void (*)(MsAct*))Ent_Free)(marker);
}

// rom: 0x0205ad24 func_0205ad24 (Dispatch_A_0205ad24)
extern "C" int func_0205ad24(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 10);
    r1 = ((int)data_02115754);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205ad40 func_0205ad40 (Ms_Summon)
extern "C" void func_0205ad40(MsAct* a) {
    u8 i;
    a->f14 = a->f14 + 1;
    MM06_SortInsert();
    for (i = 0; i < g_212c7c8.f00; i++) {
        MsAct* n = F_02076858(0x51, 1, ((u8 (*)(int))Mode6_ByteAt)(i));
        if (n) {
            n->f4C = ((Rec94*)En_table)[i].f28;
        }
    }
    F_0204be88(a);
}

// rom: 0x0205adcc func_0205adcc (Dispatch_14_0205adcc)
extern "C" int func_0205adcc(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_0211575c);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0205ade8 func_0205ade8 (Ms_Enter5)
extern "C" void func_0205ade8(MsAct* a)
{
    a->f14 = a->f14 + 1;
    a->f1C = a->f1C & ~0xC000u;
    a->f5E = (a->f5E & ~3) | 3;
    a->f1C = a->f1C & ~0xC0000000u;
    a->f1C = (a->f1C & ~0xF0000u) | ((u32)((a->f4C->f0A + 7) << 28) >> 12);
    a->f17 = (4 - a->f0B) * 20;
    F_020859e0(a, a->f0B);
    func_0205ae5c(a);
}

// rom: 0x0205ae5c func_0205ae5c (Ms_Follow)
// data_020d8a34 is const: the ROM hoists its load above the s16 stores.
extern "C" void func_0205ae5c(MsAct* a)
{
    if (a->f17 == 0) {
        a->f1C = (a->f1C & ~3u) | 1;
        a->f30.s.x = a->f4C->f30.s.x;
        a->f34.s.y = a->f4C->f34.s.y;
        a->f3A = a->f4C->f3A + data_020d8a34[a->f18 & 7];
        if (g_212c594 & 1) {
            a->f18 = a->f18 + 1;
        }
    } else {
        a->f17 = a->f17 - 1;
    }
}
