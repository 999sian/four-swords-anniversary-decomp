#include "region.h"
#include "g_0206dc1c_bgfn.h"

struct Chime_s32x8 { int v[8]; };
struct Chime_s32x10 { int v[10]; };
struct Chime_s32x12 { int v[12]; };
extern "C" const Chime_s32x8 data_020dae9c;

extern "C" const Chime_s32x12 data_020daf0c;

extern "C" const Chime_s32x12 data_020daf3c;

extern "C" const Chime_s32x10 data_020daebc;
extern "C" const unsigned int g_entSlots[];

extern "C" unsigned char* _ZN11GameContext7getDataEj(void*, unsigned int);
extern "C" const Chime_s32x10 data_020daee4;
// Per-mode (0..2) halfwords Chime_EnterN copies onto the stack and stores at +0x32 / +0x36.
struct Chime_hw3 { unsigned short v[3]; };
extern "C" const Chime_hw3 data_020dade8;
extern "C" void Pad_BitMask(...);

extern "C" const unsigned short data_02115fa4[];
extern "C" const short FX_SinCosTable_[];
extern "C" const Chime_hw3 data_020dade0;
extern "C" void data_020db0bc(...);
extern "C" void a5_sound(...);
extern "C" void g_dirS8(...);

extern "C" void a5_2029c60(void*, int, int);
extern "C" void a5_alloc(...);
extern "C" int Mode2_FaceCount(void);
extern "C" void A6_TileStore16(...);
extern "C" void _Z15Chime_ScanCellsP3Rec(...);
extern "C" void data_020db4e0(...);
extern "C" void data_020db510(...);

extern "C" void Ent_Free(...);
extern "C" const unsigned char data_02115eb1[];
extern "C" void F_02076858(...);
extern "C" void Obj_SetTile(...);
extern "C" void Obj_Commit(...);
extern "C" void A6_TileStore8(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void data_020db4da(...);
// Cluster 0x0206dc1c..0x02070194 -- the "chime" / cog-puzzle minigame state machine.
//
// One 0x90+-byte actor object ("Chime") is driven by a per-screen dispatch table.  Every other
// function in the cluster is either
//   * a table trampoline   (ldrb state / ldr tab[state] / blx), one per screen, or
//   * a per-state entry body: bump the state byte, reprogram the 0x1C control word, reset the
//     0x17/0x18 timers and hand over to the animation library.
// The shared "leave the state" tail is
//     if (this->f0b != GetGlobalContext()->curChar) func_0204be88(this);
// and the shared "still in this state" gate is `func_02085980/func_020859e0(this, x)` (thumb).

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

// ---------------------------------------------------------------- external callees
EXTERN_C_DECL void  func_0206d5e0(void* self);                        // 0x0206D5E0
EXTERN_C_DECL void  func_0206dcc8(void* self);                        // 0x0206DCC8
EXTERN_C_DECL void  func_0206e1b8(void* self);                        // 0x0206E1B8
EXTERN_C_DECL void  func_0206e210(void* self);                        // 0x0206E210
EXTERN_C_DECL void  func_0204be88(void* self);                        // 0x0204BE88  leave state
EXTERN_C_DECL void* Alloc_Class(int cls, int count, int index);       // 0x02076858
EXTERN_C_DECL u32   Rand32(void);                                    // 0x0208455C
EXTERN_C_DECL void  func_02085980(void* self);                       // 0x02085980  thumb
EXTERN_C_DECL void  func_020859e0(void* self, u8 arg);               // 0x020859E0  thumb
EXTERN_C_DECL void* GetGlobalContext(void);                          // 0x0208DA4C
EXTERN_C_DECL void* Game_getData(void* ctx, u32 id);                 // 0x0208DDCC
EXTERN_C_DECL void  func_02029c60(void* p, int a, int b);             // 0x02029C60
EXTERN_C_DECL int   func_0200d948(int a, void* b, int c);             // 0x0200D948
EXTERN_C_DECL void  func_02085f80(int id);                            // 0x02085F80  thumb
EXTERN_C_DECL int   func_02048ee4(void);                             // 0x02048EE4
EXTERN_C_DECL void* func_020460e8(int a);                            // 0x020460E8
EXTERN_C_DECL void  func_02076fe0(int a);                            // 0x02076FE0
EXTERN_C_DECL void  func_020366c(void* a, int b, int c, int d, int e);// 0x0208366C  thumb
EXTERN_C_DECL void  func_020365c(void* a, int b, int c, int d, int e);// 0x0208365C  thumb
EXTERN_C_DECL u16   func_0203ca8(u16 a, u16 b);                      // 0x02083CA8  thumb
EXTERN_C_DECL void  func_0201c28(u16 a, u16 b, int c);               // 0x02021C28

// GetGlobalContext()->byte 0xCB0 : which player/character slot is live this frame.
EXTERN_C_DECL u8 g_curChar[0xCB1];

// per-screen dispatch tables (one trampoline each, see the // rom: lines below)
EXTERN_C_DECL void (*data_02115f10[])(void*); // 0x02115F10
EXTERN_C_DECL void (*data_02115f30[])(void*); // 0x02115F30
EXTERN_C_DECL void (*data_02115ef0[])(void*); // 0x02115EF0
EXTERN_C_DECL void (*data_02115eb8[])(void*); // 0x02115EB8
EXTERN_C_DECL void (*data_02115ee0[])(void*); // 0x02115EE0
EXTERN_C_DECL void (*data_02115ec8[])(void*); // 0x02115EC8
EXTERN_C_DECL void (*data_02115f08[])(void*); // 0x02115F08
EXTERN_C_DECL void (*data_02115f38[])(void*); // 0x02115F38
EXTERN_C_DECL void (*data_02115ed0[])(void*); // 0x02115ED0
EXTERN_C_DECL void (*data_02115ed8[])(void*); // 0x02115ED8
EXTERN_C_DECL void (*data_02115f18[])(void*); // 0x02115F18
EXTERN_C_DECL void (*data_02115ec0[])(void*); // 0x02115EC0
EXTERN_C_DECL void (*data_02115f28[])(void*); // 0x02115F28
EXTERN_C_DECL void (*data_02115f40[])(void*); // 0x02115F40
EXTERN_C_DECL void (*data_020db0c8[])(void*); // 0x020DB0C8
EXTERN_C_DECL void (*data_020db0d4[])(void*); // 0x020DB0D4

// shared data pools
EXTERN_C_DECL u8    g_02116104[];     // 8-byte records, indexed by Rand32()&3
EXTERN_C_DECL u8    g_0212c75c[];     // per-character s16 pairs
EXTERN_C_DECL u8    g_0211618e[];
EXTERN_C_DECL u8    g_02115fa4[];
EXTERN_C_DECL u8    g_02115eb1[];
EXTERN_C_DECL u8    g_0212c594[];
EXTERN_C_DECL u8    g_0212c7c8[];     // global count / player table
EXTERN_C_DECL u8    g_02115ea3[];     // shift table
EXTERN_C_DECL u8    g_02115eaa[];
EXTERN_C_DECL u8    g_02115e9c[];
EXTERN_C_DECL u8    g_02115f8a[];
EXTERN_C_DECL u8    g_02171d24[];     // per-character counters
EXTERN_C_DECL u8    g_0212c7f5[];
EXTERN_C_DECL u8    g_020c91fc[];     // s16 lut indexed 2*v
EXTERN_C_DECL u8    g_020cf9b8[];     // per-player u32
EXTERN_C_DECL u8    g_02134954[];     // per-cog u32
EXTERN_C_DECL u8    g_020db0dc[];     // u16 lut
EXTERN_C_DECL u8    g_020db0c8[];     // u16 lut
EXTERN_C_DECL u8    g_0212c648[];     // screen globals
EXTERN_C_DECL u8    g_020db408[];     // u32 lut
EXTERN_C_DECL u8    g_020db1f0[];
EXTERN_C_DECL u8    g_02103da4[];
EXTERN_C_DECL u8    g_020db4e0[];     // u8 lut
EXTERN_C_DECL u8    g_020db4da[];     // u16 lut
EXTERN_C_DECL u8    g_020db4f0[];
EXTERN_C_DECL u8    g_020db4f8[];
EXTERN_C_DECL u8    g_020db510[];     // per-player cogs (8 bytes each)
     // 3 s16 per player





     // 18 s16 per player

EXTERN_C_DECL u8    g_020db0bc[];     // u32 lut
EXTERN_C_DECL u8    g_020cf91c[];     // s16 lut
     // 3 s16 per player
EXTERN_C_DECL u8    g_020db0e0[];     // u16 lut
EXTERN_C_DECL u8    g_020db1c8[];
EXTERN_C_DECL u8    g_020db200[];
EXTERN_C_DECL u8    g_020db130[];
EXTERN_C_DECL u8    g_021348d8[];

// 68-byte s16 blocks copied verbatim onto the stack by 0x0206E4F4 / 0x0206E9AC.
struct Chime_pos34 { s16 v[34]; };
struct Chime_pos3  { u32 v[3]; };
struct Chime_pos6  { u32 v[6]; };
struct Chime_pos5  { u32 v[5]; };
EXTERN_C_DECL Chime_pos34 g_020dae44;
EXTERN_C_DECL Chime_pos34 g_020dae58;
EXTERN_C_DECL Chime_pos34 g_020dae9c;
EXTERN_C_DECL Chime_pos34 g_020daf0c;
EXTERN_C_DECL Chime_pos34 g_020daf3c;
EXTERN_C_DECL Chime_pos34 g_020daeBc;
EXTERN_C_DECL Chime_pos34 g_020daee4;
EXTERN_C_DECL Chime_pos3  g_020dae38;
EXTERN_C_DECL Chime_pos3  g_020dadf0;
EXTERN_C_DECL Chime_pos3  g_020dae20;
EXTERN_C_DECL Chime_pos3  g_020dae08;
EXTERN_C_DECL Chime_pos3  g_020dadfc;
EXTERN_C_DECL Chime_pos3  g_020dae14;
EXTERN_C_DECL Chime_pos6  g_020dae6c;
EXTERN_C_DECL Chime_pos6  g_020dae84;
EXTERN_C_DECL Chime_pos3  g_020dae2c;

EXTERN_C_DECL Chime_pos3 data_020dae2c;
EXTERN_C_DECL const Chime_pos5 data_020dae44;
EXTERN_C_DECL const Chime_pos5 data_020dae58;
EXTERN_C_DECL u16 MapTileAt2(u16 cell, u16 layer);
EXTERN_C_DECL const u16 data_020db0dc[];
EXTERN_C_DECL u8 data_02115eaa[];
EXTERN_C_DECL const u8 data_02115e9c[];
EXTERN_C_DECL const u8 data_02115ea3[];
EXTERN_C_DECL const u8 data_02115f8a[];
// 0x0212C7C8: the per-stage block; 8-byte player records from +0x28.
struct ChStageRec { u32 flags; u8 pad04; u8 face; u8 pad06[2]; };
struct ChStage { u8 count; u8 pad01[0x27]; ChStageRec rec[4]; };
EXTERN_C_DECL ChStage g_stageInfo;

EXTERN_C_DECL const s8 data_0211618e[];
EXTERN_C_DECL u16 g_frameCounter;
EXTERN_C_DECL const Chime_pos6 data_020dae6c;
EXTERN_C_DECL const Chime_pos6 data_020dae84;
// The +0x1C control word.  The ROM reads bits 20..23 as `lsl #8 / lsr #28` and inserts them at
// 16..19 as `lsl #28 / lsr #12`: bitfield codegen, which no mask-and-shift spelling reproduces.
struct ChimeCtrl {
    u32 low : 2;    // bits  0..1
    u32     : 12;
    u32 f14 : 2;    // bits 14..15
    u32 f16 : 4;    // bits 16..19
    u32 f20 : 4;    // bits 20..23
    u32     : 6;
    u32 f30 : 2;    // bits 30..31
};
#define CTRL(p) (*(ChimeCtrl *)((char *)(p) + 0x1c))

// +0x5E: a 2-bit group in the low bits.
struct Grp5E { u8 low : 2; u8 : 6; };
#define G5E(p) (*(Grp5E *)((char *)(p) + 0x5e))

// ---------------------------------------------------------------- shared fragments
// "did somebody else take over this object?"  (the ROM's common tail)
static inline void chime_check_owner(void* p)
{
    if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0))
        func_0204be88(p);
}

// common 0x1C control-word reprogramming: (x & ~0xf00000) | (v << 20)
static inline void chime_set_mid(void* p, u32 v)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xf00000u) | v;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xf0000u)
                    | (((F(u32, p, 0x1c) >> 20) & 0xf) << 16);
}

// and the low two bits
static inline void chime_set_low(void* p, u32 v)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | v;
}


// rom: 0x0206dc1c func_0206dc1c
//   void func_0206dc1c(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0x8000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 1;
//       F(u8, p, 0x18) = 8;
//       func_0206d5e0(p);
//       Obj_SetTile(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206dc1c(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0x8000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 1;
    F(u8, p, 0x18) = 8;
    func_0206d5e0(p);
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206dc6c func_0206dc6c
void func_0206dc6c(void* p)
{
    if (F(u8, p, 0x18) == 0) {
        chime_set_low(p, 1);
    } else {
        F(u8, p, 0x18) = F(u8, p, 0x18) - 1;
        return;
    }
    {
        u8 t = F(u8, p, 0x17);
        F(u8, p, 0x17) = t - 1;
        if (t != 0)
            return;
    }
    F(u8, p, 0x17) = 16;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    func_0206dcc8(p);
}

// rom: 0x0206dcc8 func_0206dcc8
//   void func_0206dcc8(void* p)
//   {
//       u32 rnd = Rand32();
//       u32 base = (u32)g_02116104;
//       u32 idx = (rnd & 3) * 8;
//       char* rec = (char *)(base + idx);
//       void* o = Alloc_Class(0x46, 11, F(u8, p, 0x0b));
//       if (o == 0)
//           return;
//       F(u16, o, 0x32) = F(u16, rec, 0);
//       F(u16, o, 0x36) = F(u16, rec, 2);
//       F(u8, o, 0x2b) = F(u16, rec, 4);
//       F(u32, o, 0x0c) = F(u16, rec, 6) & 0xff;
//       switch (Rand32() & 15) {
//       case 0: F(u8, o, 0x2b) = F(u8, o, 0x2b) + 1; break;
//       case 1: F(u8, o, 0x2b) = F(u8, o, 0x2b) - 1; break;
//       case 2: F(u8, o, 0x2b) = F(u8, o, 0x2b) + 2; break;
//       case 3: F(u8, o, 0x2b) = F(u8, o, 0x2b) - 2; break;
//       }
//       F(u8, o, 0x2b) = F(u8, o, 0x2b) & 31;
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206dcc8(void* p)
{
    u32 rnd = Rand32();
    u32 base = (u32)g_02116104;
    u32 idx = (rnd & 3) * 8;
    char* rec = (char *)(base + idx);
    void* o = Alloc_Class(0x46, 11, F(u8, p, 0x0b));
    if (o == 0)
        return;
    F(u16, o, 0x32) = F(u16, rec, 0);
    F(u16, o, 0x36) = F(u16, rec, 2);
    F(u8, o, 0x2b) = F(u16, rec, 4);
    F(u32, o, 0x0c) = F(u16, rec, 6) & 0xff;
    switch (Rand32() & 15) {
    case 0: F(u8, o, 0x2b) = F(u8, o, 0x2b) + 1; break;
    case 1: F(u8, o, 0x2b) = F(u8, o, 0x2b) - 1; break;
    case 2: F(u8, o, 0x2b) = F(u8, o, 0x2b) + 2; break;
    case 3: F(u8, o, 0x2b) = F(u8, o, 0x2b) - 2; break;
    }
    F(u8, o, 0x2b) = F(u8, o, 0x2b) & 31;
}

// rom: 0x0206dd84 func_0206dd84
//   void func_0206dd84(void* p)
//   {
//       u8 t = F(u8, p, 0x17);
//       F(u8, p, 0x17) = t - 1;
//       if (t == 0) {
//           F(u8, p, 0x17) = (Rand32() << 28) >> 25;
//           F(u8, p, 0x14) = F(u8, p, 0x14) - 1;
//       }
//       func_02085980(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_TickF17(void* p)
{
    u8 t = F(u8, p, 0x17);
    F(u8, p, 0x17) = t - 1;
    if (t == 0) {
        F(u8, p, 0x17) = (Rand32() << 28) >> 25;
        F(u8, p, 0x14) = F(u8, p, 0x14) - 1;
    }
    func_02085980(p);
}

// rom: 0x0206ddc8 func_0206ddc8
extern "C" void Chime_DispatchA(void* p)
{
    data_02115f10[*((unsigned char*)p + 0x14)](p);
}

// rom: 0x0206dde4 func_0206dde4
//   void func_0206dde4(void* p)
//   {
//       if (F(u8, p, 0x18) == 0) {
//           chime_set_low(p, 1);
//       } else {
//           F(u8, p, 0x18) = F(u8, p, 0x18) - 1;
//           return;
//       }
//       func_02085980(p);
//       u8 t = F(u8, p, 0x17);
//       F(u8, p, 0x17) = t - 1;
//       if (t == 0) {
//           F(u8, p, 0x17) = 120;
//           func_020859e0(p, F(u8, p, 0x0a));
//       }
//       chime_check_owner(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_AdvanceA(void* p)
{
    if (F(u8, p, 0x18) == 0) {
        chime_set_low(p, 1);
    } else {
        F(u8, p, 0x18) = F(u8, p, 0x18) - 1;
        return;
    }
    Obj_Commit(p);
    u8 t = F(u8, p, 0x17);
    F(u8, p, 0x17) = t - 1;
    if (t == 0) {
        F(u8, p, 0x17) = 120;
        Obj_SetTile(p, F(u8, p, 0x0a));
    }
    chime_check_owner(p);
}

// rom: 0x0206de60 func_0206de60
#pragma push
#pragma optimization_level 3
extern "C" void Chime_SpinA(void* p)
{
    struct Shake {
        // Moves the scroll by this step's {x, y} and goes on to the next step every 16 frames
        static inline void run(void* p)
        {
            u16 tick;
            int next;
            ChimeBgControl* hud;
            int entry;
            s8* table;
            int step;
            u8 state;
            if (F(u8, p, 0x18) < 0xc) {
                F(u8, p, 0x18)++;
                return;
            }
            state = F(u8, p, 0x14);
            if (state == 0) {
                state = 1;
                F(u8, p, 0x17) = 0;
                F(u8, p, 0x14) = state;
            }
            table = (s8*)chimeshake::data_0211618e;
            step = F(u8, p, 0x17);
            entry = step * 2;
            hud = (ChimeBgControl*)REGW(0x0212c75c, 0x0212c73c, 0x0212c81c);
            hud->scrollX += (u16)table[entry];
            entry++;
            s8 dy = table[entry];
            tick = g_frameCounter;
            hud->scrollY += (u16)dy;
            if (!(tick & 0xf)) {
                next = 0;
                if (step != 0x17) next = step + 1;
                F(u8, p, 0x17) = next;
            }
            if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
                Ent_Free(p);
            }
        }
    };
    Shake::run(p);
}
#pragma pop
// rom: 0x0206df1c func_0206df1c
void func_0206df1c(void* p)
{
    if (F(u8, p, 0x14) == 0) {
        F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
        F(u8, p, 0x17) = 12;
        F(u8, p, 0x18) = 0;
    }
    u8 t = F(u8, p, 0x17);
    F(u8, p, 0x17) = t - 1;
    if (t == 0) {
        u8* d = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x34);
        a5_2029c60(d + data_02115fa4[F(u8, p, 0x18)], 15, 1);
        F(u8, p, 0x17) = 12;
        F(u8, p, 0x18) = (F(u8, p, 0x18) == 5) ? 0 : F(u8, p, 0x18) + 1;
    }
    if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
        a5_2029c60(_ZN11GameContext7getDataEj(GetGlobalContext(), 0x33) + 0x1e0, 15, 1);
        Ent_Free(p);
    }
}

// rom: 0x0206dfe4 func_0206dfe4
void func_0206dfe4(void* p)
{
    data_02115f30[F(u8, p, 0x14)](p);
}

// rom: 0x0206e000 func_0206e000
//   void func_0206e000(void* p)
//   {
//       if (F(u8, p, 0x18) == 0) {
//           chime_set_low(p, 1);
//       } else {
//           F(u8, p, 0x18) = F(u8, p, 0x18) - 1;
//           return;
//       }
//       func_02085980(p);
//       chime_check_owner(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e000(void* p)
{
    if (F(u8, p, 0x18) == 0) {
        chime_set_low(p, 1);
    } else {
        F(u8, p, 0x18) = F(u8, p, 0x18) - 1;
        return;
    }
    Obj_Commit(p);
    chime_check_owner(p);
}

// rom: 0x0206e054 func_0206e054
void func_0206e054(void* p)
{
    u8 s = F(u8, p, 0x14);
    switch (s) {
    case 0:
        F(u8, p, 0x14) = s + 1;
        CTRL(p).f14 = 1;
        G5E(p).low = 0;
        CTRL(p).f30 = 1;
        func_0206e1b8(p);
    case 1:
        F(u8, p, 0x21) = g_0212c7c8[0] + data_02115eb1[F(u8, GetGlobalContext(), 0xcb0)] - 2;
        F(s16, p, 0x32) = F(s16, F(void*, p, 0x54), 0x32) + 0x1c;
        F(s16, p, 0x36) = F(s16, F(void*, p, 0x54), 0x36) - 8;
        if (F(u8, GetGlobalContext(), 0xcb0) == 4 || F(u8, GetGlobalContext(), 0xcb0) == 5) {
            F(s16, p, 0x36) = 0xff;
            F(s16, p, 0x32) = 0xff;
        }
        break;
    }
}

// rom: 0x0206e11c func_0206e11c
void func_0206e11c(void* p)
{

    u8 s = F(u8, p, 0x14);
    switch (s) {
    case 0:
        F(u8, p, 0x14) = s + 1;
        CTRL(p).f14 = 1;
        G5E(p).low = 1;
        CTRL(p).f30 = 1;
    case 1:
        CTRL(p).low = CTRL(F(void*, p, 0x54)).low;
        F(s16, p, 0x32) = F(s16, F(void*, p, 0x54), 0x32) + 10 + F(u8, p, 0x0b) * 11;
        F(s16, p, 0x36) = F(s16, F(void*, p, 0x54), 0x36) + 16;
        func_0206e210(p);
        break;
    }
}

// rom: 0x0206e1b8 func_0206e1b8
void func_0206e1b8(void* p)
{
    u8 i;
    for (i = 0; i < g_0212c7c8[0]; i++) {
        void* n = Alloc_Class(0x46, 0x15, i);
        if (n != 0)
            F(void*, n, 0x54) = p;
    }
}

// rom: 0x0206e210 func_0206e210
// Pick the tile for the player's facing: the stage record's face bits masked by the live
// character, shifted to this character's lane; lane value 3 selects the character's own tile.
void func_0206e210(void* p)
{
    u8 cur = F(u8, GetGlobalContext(), 0xcb0);
    u8 face = g_stageInfo.rec[F(u8, p, 0x0b)].face;
    u8 bits = face & data_02115eaa[cur];
    if (bits == 0) {
        CTRL(p).low = 0;
        return;
    }
    bits >>= data_02115e9c[F(u8, GetGlobalContext(), 0xcb0)];
    F(u8, p, 0x21) = data_02115ea3[F(u8, GetGlobalContext(), 0xcb0)];
    u8 tile;
    if (bits != 3)
        tile = data_02115f8a[bits];
    else
        tile = data_02115f8a[F(u8, GetGlobalContext(), 0xcb0) + 4];
    CTRL(p).f16 = tile;
}

// rom: 0x0206e2c8 func_0206e2c8
extern "C" void Chime_DispatchC(void* p)
{
    data_02115ef0[F(u8, p, 0x14)](p);
}

// rom: 0x0206e2e4 func_0206e2e4
//   void func_0206e2e4(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 120;
//       F(u8, p, 0x18) = 8;
//       if (F(u8, p, 0x0a) == 10)
//           F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x80000000u;
//       func_0206d5e0(p);
//       func_020859e0(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e2e4(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 120;
    F(u8, p, 0x18) = 8;
    if (F(u8, p, 0x0a) == 10)
        F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x80000000u;
    func_0206d5e0(p);
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206e34c func_0206e34c
//   void func_0206e34c(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       if (F(u8, p, 0x18) == 0) {
//           CTRL(p).low = 1;
//       } else {
//           F(u8, p, 0x18)--;
//           return;
//       }
//       func_02085980(p);
//       if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
//           func_0204be88(p);
//           F(u8, p, 0x1b) = 0x6a;
//       }
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e34c(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    if (F(u8, p, 0x18) == 0) {
        CTRL(p).low = 1;
    } else {
        F(u8, p, 0x18)--;
        return;
    }
    Obj_Commit(p);
    if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
        func_0204be88(p);
        F(u8, p, 0x1b) = 0x6a;
    }
}

// rom: 0x0206e3d0 func_0206e3d0
void func_0206e3d0(void* p)
{
    data_02115eb8[F(u8, p, 0x14)](p);
}

// rom: 0x0206e3ec func_0206e3ec
//   void func_0206e3ec(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 120;
//       F(u8, p, 0x18) = 8;
//       if (F(u8, p, 0x0a) == 10)
//           F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x80000000u;
//       func_0206d5e0(p);
//       func_020859e0(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e3ec(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 120;
    F(u8, p, 0x18) = 8;
    if (F(u8, p, 0x0a) == 10)
        F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x80000000u;
    func_0206d5e0(p);
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206e454 func_0206e454
//   void func_0206e454(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb1;
//       CTRL(p).f20 = 8;
//       CTRL(p).f16 = CTRL(p).f20;
//       if (F(u8, p, 0x18) == 0) {
//           CTRL(p).low = 1;
//       } else {
//           F(u8, p, 0x18)--;
//           return;
//       }
//       func_02085980(p);
//       if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
//           func_0204be88(p);
//           F(u8, p, 0x1b) = 0x6a;
//       }
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e454(void* p)
{
    F(u8, p, 0x1b) = 0xb1;
    CTRL(p).f20 = 8;
    CTRL(p).f16 = CTRL(p).f20;
    if (F(u8, p, 0x18) == 0) {
        CTRL(p).low = 1;
    } else {
        F(u8, p, 0x18)--;
        return;
    }
    Obj_Commit(p);
    if (F(u8, p, 0x0b) != F(u8, GetGlobalContext(), 0xcb0)) {
        func_0204be88(p);
        F(u8, p, 0x1b) = 0x6a;
    }
}

// rom: 0x0206e4d8 func_0206e4d8
void func_0206e4d8(void* p)
{
    data_02115ee0[F(u8, p, 0x14)](p);
}

// rom: 0x0206e4f4 func_0206e4f4
void func_0206e4f4(void* p)
{
    CTRL(p).f14 = 3;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    CTRL(p).f30 = 1;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    {
        Chime_pos5 x = data_020dae44;
        Chime_pos5 y = data_020dae58;
        F(s16, p, 0x32) = x.v[F(u8, p, 0x0b)];
        F(s16, p, 0x36) = y.v[F(u8, p, 0x0b)];
    }
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206e598 func_0206e598
//   void func_0206e598(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb1;
//       CTRL(p).f20 = 7;
//       CTRL(p).f16 = CTRL(p).f20;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (++F(u8, p, 0x17) == 29)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e598(void* p)
{
    F(u8, p, 0x1b) = 0xb1;
    CTRL(p).f20 = 7;
    CTRL(p).f16 = CTRL(p).f20;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (++F(u8, p, 0x17) == 29)
        func_0204be88(p);
}

// rom: 0x0206e5fc func_0206e5fc
extern "C" void Chime_DispatchF(void* p)
{
    data_02115ec8[F(u8, p, 0x14)](p);
}

// rom: 0x0206e618 func_0206e618
//   void func_0206e618(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       u8 k = F(u8, p, 0x0b);
//       F(u8, p, 0x17) = 0;
//       F(u8, p, 0x18) = 0;
//       F(u32, g_02171d24, k * 4) = 0 - 10;
//       F(s16, p, 0x32) = 0xe0;
//       F(s16, p, 0x36) = 0x40;
//       if (k == 7)
//           F(s16, p, 0x32) = 0xff;
//       func_020859e0(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e618(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    u8 k = F(u8, p, 0x0b);
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    F(u32, g_02171d24, k * 4) = 0 - 10;
    F(s16, p, 0x32) = 0xe0;
    F(s16, p, 0x36) = 0x40;
    if (k == 7)
        F(s16, p, 0x32) = 0xff;
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206e688 func_0206e688
void func_0206e688(void* p)
{
    u8 k = F(u8, p, 0x0b);
    s32* t = (s32*)g_02171d24;
    F(u8, p, 0x1b) = 0xb1;
    CTRL(p).f20 = 7;
    CTRL(p).f16 = CTRL(p).f20;
    switch (k) {
    case 0:
        t[k]++;
        F(s16, p, 0x32) = 0xe4 - t[k] / 2;
        F(s16, p, 0x36) = t[k] * t[k] / 20 + 0x4e;
        if (t[k] > 20) Ent_Free(p);
        break;
    case 1:
        t[k]++;
        F(s16, p, 0x32) = t[k] / 2 + 0xee;
        F(s16, p, 0x36) = t[k] * t[k] / 10 + 0x52;
        if (t[k] > 15) Ent_Free(p);
        break;
    case 2:
        t[k]++;
        F(s16, p, 0x32) = t[k] / 3 + 0xea;
        F(s16, p, 0x36) = t[k] * t[k] / 30 + 0x4a;
        if (t[k] > 20) Ent_Free(p);
        break;
    case 3:
        t[k]++;
        F(s16, p, 0x32) = 0xe0 - t[k] / 3;
        F(s16, p, 0x36) = t[k] * t[k] / 30 + 0x4c;
        if (t[k] > 15) Ent_Free(p);
        break;
    case 7:
        t[k]++;
        if (t[k] > 90) Ent_Free(p);
        return;
    }
    CTRL(p).low = 1;
    Obj_Commit(p);
}

// rom: 0x0206e87c func_0206e87c
extern "C" void Chime_DispatchG(void* p)
{
    data_02115f08[F(u8, p, 0x14)](p);
}

// rom: 0x0206e898 func_0206e898
//   void func_0206e898(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(s16, p, 0x32) = 120;
//       F(s16, p, 0x36) = 88;
//       func_020859e0(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e898(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(s16, p, 0x32) = 120;
    F(s16, p, 0x36) = 88;
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206e8e4 func_0206e8e4
//   void func_0206e8e4(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(u8, p, 0x21) == 0x60)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e8e4(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(u8, p, 0x21) == 0x60)
        func_0204be88(p);
}

// rom: 0x0206e93c func_0206e93c
extern "C" void Chime_DispatchH(void* p)
{
    data_02115f38[F(u8, p, 0x14)](p);
}

// rom: 0x0206e958 func_0206e958
//   void func_0206e958(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(u8, p, 0x18) = 0;
//       func_020859e0(p, F(u8, p, 0x0a));
//       F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206e958(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    Obj_SetTile(p, F(u8, p, 0x0a));
    F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
}

// rom: 0x0206e9ac func_0206e9ac
// Orbit step: advance the +0x17 angle by the slot speed (a), place the object on the slot's
// ellipse (centre b/c, cos/sin divided by d/e), and free it once its counter passes 0x400.
void func_0206e9ac(void* p)
{
    Chime_s32x8 a;
    Chime_s32x12 b;
    Chime_s32x12 c;
    Chime_s32x10 d;
    Chime_s32x10 e;
    u8 k;
    int t;
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    a = data_020dae9c;
    k = F(u8, p, 0x0b);
    F(u8, p, 0x17) = F(u8, p, 0x17) + (u8)a.v[k];
    t = (u16)(F(u8, p, 0x17) * 255) >> 4;
    b = data_020daf0c;
    c = data_020daf3c;
    d = data_020daebc;
    e = data_020daee4;
    F(s16, p, 0x32) = b.v[k] + 0x12 + FX_SinCosTable_[t * 2 + 1] / d.v[k];
    F(s16, p, 0x36) = c.v[F(u8, p, 0x0b)] + 8 + FX_SinCosTable_[t * 2] / e.v[F(u8, p, 0x0b)];
    CTRL(p).low = 1;
    F(s16, p, 0x36) += 9;
    Obj_Commit(p);
    if (((s32*)g_02171d24)[F(u8, p, 0x0b)]++ > 0x400) Ent_Free(p);
}


// rom: 0x0206eba0 Dispatch_14_0206eba0
extern "C" void Chime_DispatchI(void* p)
{
    data_02115ed0[F(u8, p, 0x14)](p);
}
// rom: 0x0206ebbc func_0206ebbc
//   void func_0206ebbc(void* p)
//   {
//       Chime_pos3 a;
//       Chime_pos3 b;
//       u8 k;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(u8, p, 0x18) = 0;
//       a = g_020dae38;
//       b = g_020dadf0;
//       k = F(u8, p, 0x0b);
//       F(s16, p, 0x32) = (s16)a.v[k];
//       F(s16, p, 0x36) = (s16)(b.v[k] - 12);
//       F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
//       func_020859e0(p, F(u8, p, 0x0a));
//       F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_EnterI(void* p)
{
    Chime_pos3 a;
    Chime_pos3 b;
    u8 k;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    a = g_020dae38;
    b = g_020dadf0;
    k = F(u8, p, 0x0b);
    F(s16, p, 0x32) = (s16)a.v[k];
    F(s16, p, 0x36) = (s16)(b.v[k] - 12);
    F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
    Obj_SetTile(p, F(u8, p, 0x0a));
    F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
}

// rom: 0x0206ec68 func_0206ec68
//   void func_0206ec68(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       F(u8, p, 0x17)++;
//       F(s16, p, 0x36) -= 8;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(s16, p, 0x36) < -8)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206ec68(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    F(u8, p, 0x17)++;
    F(s16, p, 0x36) -= 8;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(s16, p, 0x36) < -8)
        func_0204be88(p);
}


// rom: 0x0206ecdc Dispatch_14_0206ecdc
extern "C" int Chime_DispatchJ(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = (int)data_02115ed8;
    r1 = ((int *)r1)[r2];
    return ((int (*)(int, int, int))(r1))(r0, r1, r2);
}
// rom: 0x0206ecf8 func_0206ecf8
void func_0206ecf8(void* p)
{
    Chime_pos6 a;
    Chime_pos6 b;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    a = data_020dae6c;
    b = data_020dae84;
    F(s16, p, 0x32) = a.v[F(u8, p, 0x0b)];
    F(s16, p, 0x36) = b.v[F(u8, p, 0x0b)] - 8;
    F(s16, p, 0x36) += 9;
    Obj_SetTile(p, F(u8, p, 0x0a));
    F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
}

// rom: 0x0206edbc func_0206edbc
//   void func_0206edbc(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       F(u8, p, 0x17)++;
//       if (F(u8, p, 0x0b) <= 2)
//           F(s16, p, 0x36) -= 8;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(s16, p, 0x36) < -8)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206edbc(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    F(u8, p, 0x17)++;
    if (F(u8, p, 0x0b) <= 2)
        F(s16, p, 0x36) -= 8;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(s16, p, 0x36) < -8)
        func_0204be88(p);
}


// rom: 0x0206ee40 Dispatch_14_0206ee40
extern "C" int Dispatch_14_0206ee40(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115f18);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0206ee5c
//   void func_0206ee5c(void* p)
//   {
//       Chime_pos3 a;
//       Chime_pos3 b;
//       u8 k;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(u8, p, 0x18) = 0;
//       a = g_020dae20;
//       b = g_020dae08;
//       k = F(u8, p, 0x0b);
//       F(s16, p, 0x32) = (s16)a.v[k];
//       F(s16, p, 0x36) = (s16)(b.v[k] - 4);
//       F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
//       func_020859e0(p, F(u8, p, 0x0a));
//       F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206ee5c(void* p)
{
    Chime_pos3 a;
    Chime_pos3 b;
    u8 k;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    a = g_020dae20;
    b = g_020dae08;
    k = F(u8, p, 0x0b);
    F(s16, p, 0x32) = (s16)a.v[k];
    F(s16, p, 0x36) = (s16)(b.v[k] - 4);
    F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
    Obj_SetTile(p, F(u8, p, 0x0a));
    F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
}

// rom: 0x0206ef08 func_0206ef08
//   void func_0206ef08(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       F(u8, p, 0x17)++;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(u8, p, 0x17) > 600)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206ef08(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    F(u8, p, 0x17)++;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(u8, p, 0x17) > 600)
        func_0204be88(p);
}


// rom: 0x0206ef6c Dispatch_14_0206ef6c
extern "C" int Chime_DispatchL(int r0)
{
    int r1, r2;
    r2 = *(u8*)(r0 + 20);
    r1 = (int)data_02115ec0;
    r1 = ((int *)r1)[r2];
    return ((int (*)(int, int, int))(r1))(r0, r1, r2);
}
// rom: 0x0206ef88
//   void func_0206ef88(void* p)
//   {
//       Chime_pos3 a;
//       Chime_pos3 b;
//       u8 k;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(u8, p, 0x18) = 0;
//       a = g_020dadfc;
//       b = g_020dae14;
//       k = F(u8, p, 0x0b);
//       F(s16, p, 0x32) = (s16)a.v[k];
//       F(s16, p, 0x36) = (s16)(b.v[k] - 12);
//       F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
//       func_020859e0(p, F(u8, p, 0x0a));
//       F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_EnterL(void* p)
{
    Chime_pos3 a;
    Chime_pos3 b;
    u8 k;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(u8, p, 0x18) = 0;
    a = g_020dadfc;
    b = g_020dae14;
    k = F(u8, p, 0x0b);
    F(s16, p, 0x32) = (s16)a.v[k];
    F(s16, p, 0x36) = (s16)(b.v[k] - 12);
    F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
    Obj_SetTile(p, F(u8, p, 0x0a));
    F(u32, g_02171d24, F(u8, p, 0x0b) * 4) = 0;
}

// rom: 0x0206f034 func_0206f034
//   void func_0206f034(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       F(u8, p, 0x17)++;
//       F(s16, p, 0x36) -= 8;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(s16, p, 0x36) < -8)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_TickL(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    F(u8, p, 0x17)++;
    F(s16, p, 0x36) -= 8;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(s16, p, 0x36) < -8)
        Ent_Free(p);
}


// rom: 0x0206f0a8 Dispatch_14_0206f0a8
extern "C" int Chime_DispatchM(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = (int)data_02115f28;
    r1 = ((int*)r1)[r2];
    return ((int (*)(int, int, int))(r1))(r0, r1, r2);
}
// rom: 0x0206f0c4 func_0206f0c4
//   void func_0206f0c4(void* p)
//   {
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
//       F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
//       F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
//       F(u8, p, 0x17) = 0;
//       F(s16, p, 0x32) = 120;
//       F(s16, p, 0x36) = 88;
//       F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
//       func_020859e0(p, F(u8, p, 0x0a));
//   }
// Transcribed ROM ARM-to-Thumb BLX words
void func_0206f0c4(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000u;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc0000000u) | 0x40000000u;
    F(u8, p, 0x17) = 0;
    F(s16, p, 0x32) = 120;
    F(s16, p, 0x36) = 88;
    F(s16, p, 0x36) = (s16)(F(s16, p, 0x36) + 9);
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206f114 func_0206f114
//   void func_0206f114(void* p)
//   {
//       F(u8, p, 0x1b) = 0xb0;
//       CTRL(p).f20 = 6;
//       CTRL(p).f16 = CTRL(p).f20;
//       CTRL(p).low = 1;
//       func_02085980(p);
//       if (F(u8, p, 0x17)++ == 0xf0)
//           func_0204be88(p);
//   }
// Transcribed ROM ARM-to-Thumb BLX words
extern "C" void Chime_TickM(void* p)
{
    F(u8, p, 0x1b) = 0xb0;
    CTRL(p).f20 = 6;
    CTRL(p).f16 = CTRL(p).f20;
    CTRL(p).low = 1;
    Obj_Commit(p);
    if (F(u8, p, 0x17)++ == 0xf0)
        Ent_Free(p);
}


// rom: 0x0206f174 Dispatch_14_0206f174
extern "C" int Dispatch_14_0206f174(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115f40);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// Number of players (g_0212c7c8[0], 8-byte records whose flag word sits at +0x28) with `mask` set.
static inline int Chime_CountPlayersWith(u32 mask)
{
    int found = 0;
    int i;
    for (i = 0; i < g_0212c7c8[0]; i++)
        if (F(u32, g_0212c7c8 + i * 8, 0x28) & mask) found++;
    return found;
}

// rom: 0x0206f190 func_0206f190
void func_0206f190(void* p)
{
    Chime_hw3 hi = data_020dade8;
    Chime_hw3 lo = data_020dade0;
    int delta = 0;
    u32 flags;
    int found;
    F(u8, p, 0x14)++;
    F(u16, p, 0x36) = lo.v[F(u8, p, 0x0b)];
    F(u8, p, 0x17) = 0;
    F(u16, p, 0x32) = hi.v[F(u8, p, 0x0b)];
    CTRL(p).f14 = 3;
    CTRL(p).f30 = 1;
    CTRL(p).f16 = 0;
    CTRL(p).low = 0;
    switch (F(u8, p, 0x0b)) {
    case 0:
        flags = F(u32, g_0212c7c8, 0x28);
        if (flags & 0x40000) delta = 1;
        if (flags & 0x80000) delta = 2;
        break;
    case 1:
        flags = F(u32, g_0212c7c8, 0x28);
        if (flags & 0x2000) delta = 1;
        if (flags & 0x4000) delta = 2;
        break;
    case 2:
        delta = Mode2_FaceCount() - 1;
        found = Chime_CountPlayersWith(0x1000000);
        if (found == g_0212c7c8[0]) {
            delta = 8;
            break;
        }
        found = Chime_CountPlayersWith(0x800000);
        if (found == g_0212c7c8[0]) {
            delta += 5;
            break;
        }
        found = Chime_CountPlayersWith(8);
        if (found == g_0212c7c8[0]) delta += 3;
        break;
    }
    Obj_SetTile(p, (u8)(F(u8, p, 0x0a) + delta));
}

// rom: 0x0206f354 func_0206f354
void func_0206f354(void* p)
{
    Chime_pos3 t = data_020dae2c;
    F(u8, p, 0x1b) = 0xb4;
    CTRL(p).f16 = 0;
    if (++F(u8, p, 0x17) >= 12)
        CTRL(p).low = 1;
    Obj_Commit(p);
    if (t.v[F(u8, p, 0x0b)] != F(u8, GetGlobalContext(), 0xcb0))
        Ent_Free(p);
}

// rom: 0x0206f3e0 func_0206f3e0
extern "C" void func_0206f3e0(void) {}

// rom: 0x0206f3e4 func_0206f3e4
extern "C" int func_0206f3e4(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020db0c8);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// the tile-map cell under the object: ((y - scrollY) >> 4) * 64 | ((x - scrollX) >> 4)
static inline u16 chime_cell(void* p)
{
    return (u16)((((F(s16, p, 0x36) - F(u16, g_0212c648, 0x1a)) >> 4) * 64) | ((F(s16, p, 0x32) - F(u16, g_0212c648, 0x18)) >> 4));
}

// rom: 0x0206f400 func_0206f400
void func_0206f400(void* p)
{
    F(u8, p, 0x14) = 1;
    CTRL(p).low = 1;
    F(u32, p, 0x60) = g_entSlots[F(u8, p, 0x0a)];
    if (F(u8, p, 0x0b) != 0xff) {
        F(u32, p, 0x7c) = ((u32 (*)(void))Pad_BitMask)();
        F(u8, p, 0x14) = 2;
    }
    CTRL(p).f16 = (F(u32, p, 0x60) & ((u32*)g_02134954)[F(u8, p, 0x52)]) ? 0x8001 : 0x8000;
    F(void*, p, 0x48) = (void*)data_020db0bc;
    F(u8, p, 0x3f) = 0x39;
    F(u16, p, 0x5c) = 0x21aa;
    F(u8, p, 0x3c) = 0x99;
    F(u8, p, 0x40) = 0x3f;
    Obj_SetTile(p, 0);
    A6_TileStore16(0, chime_cell(p), F(u16, p, 0x50));
    A6_TileStore8(0xf, chime_cell(p), F(u16, p, 0x50));
}

// rom: 0x0206f544 func_0206f544
extern "C" void Chime_SelectCell(void* p)
{
    u32* g;
    u32 w;
    if (!(F(u8, p, 0x41) & 0x80))
        return;
    g = (u32*)g_02134954 + F(u8, p, 0x52);
    w = *g ^ F(u32, p, 0x60);
    *g = w;
    CTRL(p).f16 = (F(u32, p, 0x60) & w) ? 0x8001 : 0x8000;
    F(u8, p, 0x3d) = 0xe8;
    Ent_PlaySfx(0x16);
}

// rom: 0x0206f5a8 func_0206f5a8
void func_0206f5a8(void* p)
{
    if (F(u8, p, 0x41) & 0x80) {
        u32 mask = F(u32, p, 0x60);
        ((u32*)g_02134954)[F(u8, p, 0x52)] = mask ^ (((u32*)g_02134954)[F(u8, p, 0x52)] & ~(F(u32, p, 0x7c) ^ mask));
        F(u32, p, 0x78) = ((u32*)g_02134954)[F(u8, p, 0x52)];
        CTRL(p).f16 = (mask & ((u32*)g_02134954)[F(u8, p, 0x52)]) ? 0x8001 : 0x8000;
        F(u8, p, 0x3d) = 0xe8;
        Ent_PlaySfx(0x16);
    }
    {
        u32 g = ((u32*)g_02134954)[F(u8, p, 0x52)];
        if (F(u32, p, 0x60) & (F(u32, p, 0x78) ^ g)) {
            CTRL(p).f16 = (F(u32, p, 0x60) & g) ? 0x8001 : 0x8000;
            F(u32, p, 0x78) = ((u32*)g_02134954)[F(u8, p, 0x52)];
            Ent_PlaySfx(0x16);
        }
    }
}


// rom: 0x0206f680 func_0206f680
extern "C" int func_0206f680(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020db0d4);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0206f69c func_0206f69c
void func_0206f69c(void* p)
{
    const u16* q;
    u16 t, c;
    F(u8, p, 0x14) = 1;
    F(u16, p, 0x7c) = ((F(s16, p, 0x32) - F(u16, g_0212c648, 0x18)) >> 4)
                    | (((F(s16, p, 0x36) - F(u16, g_0212c648, 0x1a)) >> 4) << 6);
    t = MapTileAt2(F(u16, p, 0x7c), F(u16, p, 0x50));
    q = data_020db0dc;
    c = 0x3c6;   // data_020db0dc[0], folded by the compiler from the table's own definition
    do {
        if (t == c) {
            F(u8, p, 0x0a) = ((u32)q - (u32)data_020db0dc) >> 1;
            if (F(u8, p, 0x0a) >= 8)
                a5_sound(0x10);
            _Z15Chime_ScanCellsP3Rec(p);
            return;
        }
        c = *++q;
    } while (c != 0xffff);
    Ent_Free(p);
}
// Per-kind board records (8 bytes; +0 points at the cell bytes) and the fg/bg tile-id tables.
struct ChKindRec { const u8* cells; u32 pad; };
EXTERN_C_DECL const ChKindRec* const g_tbl19[];
EXTERN_C_DECL const u16* const data_020db408[];
EXTERN_C_DECL const u16* const data_020db1f0[];
EXTERN_C_DECL void func_02021c28(u16 tile, u16 pos, u16 attr);
// rom: 0x0206f750 func_0206f750
//
// Walks the 3x3 cog grid of the current puzzle kind and copies every cell's sprite tile ids into
// the OAM-ish window at +0x7C (foreground layer, attr 0x4000) and +0x7E (background, attr 0x8000).
// `a` is the 3x3 window of tile ids around the player, `b` the 3x3 window of the partner view.
void func_0206f750(void* p)
{
    const u16* a;
    const u16* b;
    u32 d;
    u8 kind = F(u8, &g_stageInfo, 1);
    if (kind >= 5) {
        int dir = F(u8, p, 0x0a);
        u8 idx = g_tbl19[kind][F(u8, &g_stageInfo, 0x48)].cells[1];
        d = dir & 3;
        a = data_020db408[idx] + d * 6;
        b = data_020db408[idx + 15] + dir * 3;
    } else {
        int dir = F(u8, p, 0x0a);
        d = dir & 3;
        a = data_020db1f0[kind] + d * 6;
        b = data_020db1f0[kind + 7] + dir * 3;
    }
    switch (d) {
    case 0:
        func_02021c28(a[0], F(u16, p, 0x7c) - 0x41, 0x4000);
        func_02021c28(a[1], F(u16, p, 0x7c) - 0x40, 0x4000);
        func_02021c28(a[2], F(u16, p, 0x7c) - 0x3f, 0x4000);
        func_02021c28(a[3], F(u16, p, 0x7c) - 0x1, 0x4000);
        func_02021c28(a[4], F(u16, p, 0x7c), 0x4000);
        func_02021c28(a[5], F(u16, p, 0x7c) + 0x1, 0x4000);
        func_02021c28(b[0], F(u16, p, 0x7c) - 0x41, 0x8000);
        func_02021c28(b[1], F(u16, p, 0x7c) - 0x40, 0x8000);
        func_02021c28(b[2], F(u16, p, 0x7c) - 0x3f, 0x8000);
        if (F(u16, p, 0x7e) == 0xffff)
            break;
        func_02021c28(a[12], F(u16, p, 0x7e) - 0x1, 0x4000);
        func_02021c28(a[13], F(u16, p, 0x7e), 0x4000);
        func_02021c28(a[14], F(u16, p, 0x7e) + 0x1, 0x4000);
        func_02021c28(a[15], F(u16, p, 0x7e) + 0x3f, 0x4000);
        func_02021c28(a[16], F(u16, p, 0x7e) + 0x40, 0x4000);
        func_02021c28(a[17], F(u16, p, 0x7e) + 0x41, 0x4000);
        func_02021c28(b[6], F(u16, p, 0x7e) + 0x3f, 0x8000);
        func_02021c28(b[7], F(u16, p, 0x7e) + 0x40, 0x8000);
        func_02021c28(b[8], F(u16, p, 0x7e) + 0x41, 0x8000);
        break;
    case 1:
        func_02021c28(a[0], F(u16, p, 0x7c) - 0x40, 0x4000);
        func_02021c28(a[1], F(u16, p, 0x7c) - 0x3f, 0x4000);
        func_02021c28(a[2], F(u16, p, 0x7c), 0x4000);
        func_02021c28(a[3], F(u16, p, 0x7c) + 0x1, 0x4000);
        func_02021c28(a[4], F(u16, p, 0x7c) + 0x40, 0x4000);
        func_02021c28(a[5], F(u16, p, 0x7c) + 0x41, 0x4000);
        func_02021c28(b[0], F(u16, p, 0x7c) - 0x3f, 0x8000);
        func_02021c28(b[1], F(u16, p, 0x7c) + 0x1, 0x8000);
        func_02021c28(b[2], F(u16, p, 0x7c) + 0x41, 0x8000);
        if (F(u16, p, 0x7e) == 0xffff)
            break;
        func_02021c28(a[12], F(u16, p, 0x7e) - 0x41, 0x4000);
        func_02021c28(a[13], F(u16, p, 0x7e) - 0x40, 0x4000);
        func_02021c28(a[14], F(u16, p, 0x7e) - 0x1, 0x4000);
        func_02021c28(a[15], F(u16, p, 0x7e), 0x4000);
        func_02021c28(a[16], F(u16, p, 0x7e) + 0x3f, 0x4000);
        func_02021c28(a[17], F(u16, p, 0x7e) + 0x40, 0x4000);
        func_02021c28(b[6], F(u16, p, 0x7e) - 0x41, 0x8000);
        func_02021c28(b[7], F(u16, p, 0x7e) - 0x1, 0x8000);
        func_02021c28(b[8], F(u16, p, 0x7e) + 0x3f, 0x8000);
        break;
    case 2:
        func_02021c28(a[0], F(u16, p, 0x7c) - 0x1, 0x4000);
        func_02021c28(a[1], F(u16, p, 0x7c), 0x4000);
        func_02021c28(a[2], F(u16, p, 0x7c) + 0x1, 0x4000);
        func_02021c28(a[3], F(u16, p, 0x7c) + 0x3f, 0x4000);
        func_02021c28(a[4], F(u16, p, 0x7c) + 0x40, 0x4000);
        func_02021c28(a[5], F(u16, p, 0x7c) + 0x41, 0x4000);
        func_02021c28(b[0], F(u16, p, 0x7c) + 0x3f, 0x8000);
        func_02021c28(b[1], F(u16, p, 0x7c) + 0x40, 0x8000);
        func_02021c28(b[2], F(u16, p, 0x7c) + 0x41, 0x8000);
        if (F(u16, p, 0x7e) == 0xffff)
            break;
        func_02021c28(a[-12], F(u16, p, 0x7e) - 0x41, 0x4000);
        func_02021c28(a[-11], F(u16, p, 0x7e) - 0x40, 0x4000);
        func_02021c28(a[-10], F(u16, p, 0x7e) - 0x3f, 0x4000);
        func_02021c28(a[-9], F(u16, p, 0x7e) - 0x1, 0x4000);
        func_02021c28(a[-8], F(u16, p, 0x7e), 0x4000);
        func_02021c28(a[-7], F(u16, p, 0x7e) + 0x1, 0x4000);
        func_02021c28(b[-6], F(u16, p, 0x7e) - 0x41, 0x8000);
        func_02021c28(b[-5], F(u16, p, 0x7e) - 0x40, 0x8000);
        func_02021c28(b[-4], F(u16, p, 0x7e) - 0x3f, 0x8000);
        break;
    case 3:
        func_02021c28(a[0], F(u16, p, 0x7c) - 0x41, 0x4000);
        func_02021c28(a[1], F(u16, p, 0x7c) - 0x40, 0x4000);
        func_02021c28(a[2], F(u16, p, 0x7c) - 0x1, 0x4000);
        func_02021c28(a[3], F(u16, p, 0x7c), 0x4000);
        func_02021c28(a[4], F(u16, p, 0x7c) + 0x3f, 0x4000);
        func_02021c28(a[5], F(u16, p, 0x7c) + 0x40, 0x4000);
        func_02021c28(b[0], F(u16, p, 0x7c) - 0x41, 0x8000);
        func_02021c28(b[1], F(u16, p, 0x7c) - 0x1, 0x8000);
        func_02021c28(b[2], F(u16, p, 0x7c) + 0x3f, 0x8000);
        if (F(u16, p, 0x7e) == 0xffff)
            break;
        func_02021c28(a[-12], F(u16, p, 0x7e) - 0x40, 0x4000);
        func_02021c28(a[-11], F(u16, p, 0x7e) - 0x3f, 0x4000);
        func_02021c28(a[-10], F(u16, p, 0x7e), 0x4000);
        func_02021c28(a[-9], F(u16, p, 0x7e) + 0x1, 0x4000);
        func_02021c28(a[-8], F(u16, p, 0x7e) + 0x40, 0x4000);
        func_02021c28(a[-7], F(u16, p, 0x7e) + 0x41, 0x4000);
        func_02021c28(b[-6], F(u16, p, 0x7e) - 0x3f, 0x8000);
        func_02021c28(b[-5], F(u16, p, 0x7e) + 0x1, 0x8000);
        func_02021c28(b[-4], F(u16, p, 0x7e) + 0x41, 0x8000);
        break;
    }
    Ent_Free(p);
}
