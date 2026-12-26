// Band b4 of slice 05: 0x02043760..0x02045418.
//
// This band is the "spawner" half of the slice.  The low half of the slice (and the A14 cluster)
//drives one 0x80-byte gameplay object; here the code walks a *scene* instead: a control block at
//0x02134b48, a list of pending spawn records at 0x02134b60, a per-mode byte at 0x0212c4dc, and a
//table of 0x94-stride room records at 0x0212ced8.  The room records have the same shape as the
//0x80-byte object (type at +0x0a, x/y at +0x32/+0x36, a byte field at +0x5e) and are declared as
//struct Room below, independently of Obj in s05_obj.h.
//
// The same unit also holds the scene/level set-up and per-frame phase driver (Pad_UpdateRows,
// Pad_SpawnRows, Scene_Init, Scene_StateTick, Scene_PhaseTick, Scene_StartScene; formerly the
// holder file r11_e.cpp), which sits just below the on-screen-key / touch-panel feedback block
// documented in src/regions/regiona24.cpp (0x02045c20-0x02047414) and allocates the actors that
// block later draws into.  Two state records drive it:
//   * 0x021349C0  +0x00 u8 phase, +0x04 u16 timer, +0x0C u8 sub-index, +0x24 u32 flags
//                  (the u32 at +0x00 doubles as a DISPSTAT AND-mask),
//   * 0x0212C5AC  the 16-slot palette cross-fade state (see regiona24.cpp).
#define EXTERN_C_DECL extern "C"
#include "../region.h"

#include "s05_obj.h"
#include "s05_b4_start.h"

extern "C" void func_02049c34(...);

extern "C" void Palette_InitFromGameContext(...);

extern "C" void Msg_ClearCounters(...);

extern "C" void data_020f2a08(...);
extern "C" void En_sharedState(...);

extern "C" void Cls_020463f0(...);
extern "C" void g_frameCounter(...);
extern "C" void MM06_BlitVram(...);

extern "C" void data_020f29f0(...);
extern "C" void a5_sound(...);
extern "C" void Palette_Blend(...);
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" void _Z15Screen9_SpinFwdv(...);
extern "C" void data_020f29dc(...);

extern "C" void F_02076858(...);
extern "C" void g_mode500(...);
extern "C" void Ring_Update(...);
extern "C" void Pad_SetBlend(...);
extern "C" void a5_2029c60(...);
extern "C" void Msg_ClearBank(...);
extern "C" void _Z16Screen9_SpinStopv(...);

extern "C" void En_spawnKind86(...);

extern "C" void data_020d7e58(...);
struct Room;
struct S05FxSlot {
    /* 0x00 */ Room* room;      // +0x00
    /* 0x04 */ u8    pad04[0x90];
};
struct S05EnSlot {
    /* 0x00 */ u8   pad00[0x0C];
    /* 0x0C */ u8   state0c;    // +0x0C
    /* 0x0D */ u8   pad0d[0x1B];
    /* 0x28 */ Obj* obj;        // +0x28
    /* 0x2C */ u8   pad2c[0x68];
};
extern "C" S05FxSlot En_fxTable[];

extern "C" void data_020d4170(...);
extern "C" S05EnSlot En_table[];
// ---------------------------------------------------------------------------------------------
// the control block at 0x02134b48
// ---------------------------------------------------------------------------------------------
// 0x02134b60: the pending spawn records, 8 bytes each.
struct Spawn { u16 x; u16 y; u8 pad4; u8 done; u8 pad6; u8 pad7; };

struct Ctrl {
    u8   state;      // +0x00  mode index, also the jump-table selector
    u8   kind;       // +0x01  selects the callback in g_fntab_020d4150
    u8   pad02[2];
    u8   arg4;       // +0x04
    u8   arg5;       // +0x05
    u8   count;      // +0x06  how many spawn records are live
    u8   f7;         // +0x07
    u16  timer;      // +0x08
    u8   pad0a[6];
    Obj* obj;        // +0x10  the object whose row/tile drive the marching records
    u8*  list;       // +0x14  a 0x10-stride table indexed by arg5
    Spawn rows[8];   // +0x18  == g_02134b60
    u8   pad58[4];
    u16  origin;     // +0x5c
    u8   pad5e[8];
    u8   spread;     // +0x66
};

// The marching record: two half-word coordinates then two bytes.
struct Rec { u16 x; u16 y; u8 row; u8 blocked; u8 step; };

// 0x0212c5ac: a byte flag plus a word at +0xc.
struct Mode2 { u8 state; u8 pad[11]; s32 slot; };

// 0x021349c0: a byte state at +0, a half-word timer at +4, a word counter at +0x24, and the
// live object at +0x0c.
struct Mode1 {
    u8   state;    // +0x00
    u8   pad01[3];
    u16  timer;    // +0x04
    u8   pad06[6];
    union {
        Obj* obj;       // +0x0c
        u8   fadeLevel; // +0x0c
    };
    u8   pad10[0x14];
    s32  counter;  // +0x24
};

struct S05SpawnedObj {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  type;          // +0x0A
    /* 0x0B */ u8  pad0b[0x0C];
    /* 0x17 */ u8  timer;         // +0x17
    /* 0x18 */ u8  pad18[0x1A];
    /* 0x32 */ u16 x;             // +0x32
    /* 0x34 */ u16 halfw;         // +0x34
    /* 0x36 */ u16 y;             // +0x36
    /* 0x38 */ u8  pad38[0x34];
    /* 0x6C */ u16 duration6c;    // +0x6C
    /* 0x6E */ u16 life;          // +0x6E
    /* 0x70 */ u8  arg70;         // +0x70
    /* 0x71 */ u8  arg71;         // +0x71
};

struct S05ObjBank {
    /* 0x00 */ u8            pad00[2];
    /* 0x02 */ u8            busy2;   // +0x02
    /* 0x03 */ u8            pad03;
    /* 0x04 */ u8            mode4;   // +0x04
    /* 0x05 */ u8            pad05[7];
    /* 0x0C */ S05SpawnedObj* lead;   // +0x0C
    /* 0x10 */ u8            pad10[0x10];
    /* 0x20 */ Obj*          row0;    // +0x20
    /* 0x24 */ u8            pad24[0x10];
    /* 0x34 */ Obj*          row1;    // +0x34
    /* 0x38 */ u8            pad38[0x10];
    /* 0x48 */ Obj*          row2;    // +0x48
};

struct S05ScrollRecord {
    /* 0x00 */ S05SpawnedObj* leadObj; // +0x00
    /* 0x04 */ u8             pad04[0x14];
    /* 0x18 */ u16            scrollX; // +0x18 (u16[12])
    /* 0x1A */ u16            scrollY; // +0x1A (u16[13])
    /* 0x1C */ u8             pad1c[4];
    /* 0x20 */ u16            offsetX; // +0x20 (u16[0x10])
    /* 0x22 */ u16            offsetY; // +0x22 (u16[0x11])
};

struct S05BgLayoutShadow {
    /* 0x00 */ u16 dispcnt;       // +0x00 (u16[0x00])
    /* 0x02 */ u16 pad02[0x0F];
    /* 0x20 */ u16 bg2cnt;        // +0x20 (u16[0x10])
    /* 0x22 */ u16 bg2hofs;       // +0x22 (u16[0x11])
    /* 0x24 */ u16 bg2vofs;       // +0x24 (u16[0x12])
    /* 0x26 */ u16 pad26[3];
    /* 0x2C */ u16 bg3cnt;        // +0x2C (u16[0x16])
    /* 0x2E */ u16 bg3hofs;       // +0x2E (u16[0x17])
    /* 0x30 */ u16 bg3vofs;       // +0x30 (u16[0x18])
    /* 0x32 */ u16 pad32[0x1A];
    /* 0x66 */ u16 bldcnt;        // +0x66 (u16[0x33])
    /* 0x68 */ u16 bldalpha;      // +0x68 (u16[0x34])
};

struct S05StageCount {
    /* 0x00 */ u8 count;          // +0x00
    /* 0x01 */ u8 pad01[0x52];
    /* 0x53 */ u8 selectedIdx;    // +0x53
};

struct S05FaceCtrl {
    /* 0x00 */ u8          mode;   // +0x00
    /* 0x01 */ u8          pad01[2];
    /* 0x03 */ volatile u8 flags3; // +0x03
    /* 0x04 */ volatile u8 flags4; // +0x04
    /* 0x05 */ u8          pad05[3];
    /* 0x08 */ u32         count8; // +0x08
};

// 0x0212ced8: room records, stride 0x94.  Only the type byte and the +0x5e byte are touched.
struct Room { u8 pad00[0x0a]; u8 type; u8 pad0b; s32 facing; u32 attr10; u8 pad14[8];
             u32 attr; u8 pad20[0x0a]; u8 row; u8 tile; u8 pad2c[2]; u8 pal; u8 pad2f[3];
             s16 x; u16 halfw; s16 y; u8 pad38[2]; s16 depth; u8 pad3c[0x22];
             u8 at5e; };

// ---------------------------------------------------------------------------------------------
// globals
// ---------------------------------------------------------------------------------------------
EXTERN_C_DECL Ctrl   g_02134b48;      // 0x02134b48
EXTERN_C_DECL Spawn  g_02134b60[];    // 0x02134b60
EXTERN_C_DECL u8     g_021348e0;      // 0x021348e0
EXTERN_C_DECL u8     g_021348ec;      // 0x021348ec
EXTERN_C_DECL u8     g_0212c500;      // 0x0212c500
EXTERN_C_DECL s8     g_0212c81b;       // 0x0212C81B, the room selector
EXTERN_C_DECL u8     g_0212c4dc;      // 0x0212c4dc
EXTERN_C_DECL u8     data_0212c4f8;   // 0x0212c4f8
EXTERN_C_DECL void (*g_0212c564)();   // 0x0212c564
EXTERN_C_DECL const u16 g_0212c584[];// 0x0212c584
EXTERN_C_DECL u16    g_0212c594;      // 0x0212c594
EXTERN_C_DECL Mode2  g_0212c5ac;      // 0x0212c5ac
EXTERN_C_DECL S05BgLayoutShadow g_0212c75c; // 0x0212c75c
EXTERN_C_DECL Obj*   g_0212ceb0;      // 0x0212CEB0, +0x28 holds the paired object
EXTERN_C_DECL Room*  g_0212ced8;      // 0x0212ced8
EXTERN_C_DECL u32    g_02134914;      // 0x02134914
EXTERN_C_DECL u32    g_02134924;      // 0x02134924
EXTERN_C_DECL u32    g_02134954;      // 0x02134954
EXTERN_C_DECL Mode1  g_021349c0;      // 0x021349c0
EXTERN_C_DECL const s8  g_020d4170[]; // 0x020d4170
EXTERN_C_DECL void (*g_fntab_020d4150[])(void*, u32);    // 0x020D4150
EXTERN_C_DECL const s16 g_020d7e58[];// 0x020D7E58
EXTERN_C_DECL const s16 g_dirS8[];  // 0x020CF91C
typedef void (*VoidFn)(void);
EXTERN_C_DECL VoidFn g_020f29dc[];    // 0x020F29DC
EXTERN_C_DECL VoidFn g_020f29f0[];    // 0x020F29F0
EXTERN_C_DECL VoidFn g_020f29fc[];    // 0x020F29FC
EXTERN_C_DECL VoidFn g_020f2a08[];    // 0x020F2A08
EXTERN_C_DECL const u8  g_0215afa4[];// 0x0215AFA4
EXTERN_C_DECL const u8  g_02165fa8[];// 0x02165FA8
EXTERN_C_DECL const u8  data_02158fa0[];// 0x02158FA0, the same block as g_0215afa4 minus 0x2004
EXTERN_C_DECL const u8  data_02163fa4[];// 0x02163FA4
EXTERN_C_DECL u16    g_021355a0;      // 0x021355A0
EXTERN_C_DECL u8     g_0212c618[];    // 0x0212C618  0x30-byte HUD state record
EXTERN_C_DECL S05ScrollRecord g_0212c648; // 0x0212C648  the scroll record (Scene_Init stores a pointer at +0)
EXTERN_C_DECL u8     g_0212ccb0[];    // 0x0212CCB0
EXTERN_C_DECL u8     g_0212dd90[];    // 0x0212DD90
EXTERN_C_DECL S05ObjBank g_02134d30;  // 0x02134D30
EXTERN_C_DECL u8     g_021361a0[];    // 0x021361A0  double-buffered tile map
EXTERN_C_DECL S05FaceCtrl g_0217d384; // 0x0217D384  +0 face mode, +3/+4 5-bit fields, +8 u32
// ---------------------------------------------------------------------------------------------
// callees outside the block
// ---------------------------------------------------------------------------------------------
EXTERN_C_DECL u32   Rand32(void);                    // 0x0208455C
EXTERN_C_DECL Obj*  func_02076858(u32 a, u32 b, u32 c);   // 0x02076858
EXTERN_C_DECL u32   GetGlobalContext(void);          // 0x0208DA4C
EXTERN_C_DECL u32   Game_GetData(u32 a, u32 b);      // 0x0208DDCC
EXTERN_C_DECL Obj*   func_02072554(u32 a);              // 0x02072554
EXTERN_C_DECL u32   func_0204bd80(u32 a);            // 0x020BD80
EXTERN_C_DECL void  func_0204bbb8(void);             // 0x0204BBB8
EXTERN_C_DECL void  func_0204bb9c(void);             // 0x0204BB9C
EXTERN_C_DECL void  func_02045874(void);              // 0x02045874
EXTERN_C_DECL void  func_02050a50(void);             // 0x02050A50
EXTERN_C_DECL void  func_02050910(void);             // 0x02050910
EXTERN_C_DECL void  func_0204a048(void);             // 0x0204A048
EXTERN_C_DECL void  func_0204f978(void);             // 0x0204F978
EXTERN_C_DECL void  func_02054b64(void);             // 0x02054B64
EXTERN_C_DECL void  func_02029b38(u32 a);            // 0x02029B38
EXTERN_C_DECL void  func_02029fe8(u32 a);            // 0x02029FE8
EXTERN_C_DECL void  func_02029c60(u32 a, u32 b, u32 c);   // 0x02029C60
EXTERN_C_DECL void  func_02029650(void);             // 0x02029650
EXTERN_C_DECL u32   func_02028fe8(void);             // 0x02028FE8
EXTERN_C_DECL u32   func_020296e8(u32 a);            // 0x020296E8
EXTERN_C_DECL u32   func_020280d0(void);             // 0x020280D0
EXTERN_C_DECL void  func_02028078(u32 a);            // 0x02028078
EXTERN_C_DECL void  func_02023b50(void);             // 0x02023B50
EXTERN_C_DECL u32   func_02027dc4(void);             // 0x02027DC4
EXTERN_C_DECL void  func_0202a60c(void);             // 0x0202A60C
EXTERN_C_DECL void  func_0202903c(void);             // 0x0202903C
EXTERN_C_DECL void  func_02080ed4(void);             // 0x02080ED4
EXTERN_C_DECL void  func_0208309c(void);             // 0x0208309C
EXTERN_C_DECL void  func_020830ec(void);             // 0x020830EC
EXTERN_C_DECL void  func_02056f0c(void);             // 0x02056F0C
EXTERN_C_DECL void  func_0204f994(u32 a, u32 b, u32 c);   // 0x0204F994
EXTERN_C_DECL void  func_0204625c(u32 a, u32 b);     // 0x0204625C
EXTERN_C_DECL void  func_020463f0(u32 a);            // 0x020463F0
EXTERN_C_DECL void  func_02050880(u32 a, u32 b);     // 0x02050880
EXTERN_C_DECL void  func_02049f0c(void);             // 0x02049F0C
EXTERN_C_DECL void  func_0205030(void);              // 0x0205030
EXTERN_C_DECL void  func_02049eb8(void);             // 0x02049EB8
EXTERN_C_DECL void  func_02076fe0(u32 a);            // 0x02076FE0  play a sound id
EXTERN_C_DECL void  MIi_CpuClear16(u32 a, void* b, u32 c);  // 0x02015AB0
EXTERN_C_DECL void  func_02015b10(u32 a, void* b, u32 c);   // 0x02015B10  fill a memory block
EXTERN_C_DECL void  func_02026774(void);             // 0x02026774
EXTERN_C_DECL void  func_02080e58(void);             // 0x02080E58
EXTERN_C_DECL void  func_020ae2b8(void);             // 0x020AE2B8
EXTERN_C_DECL void  func_020ae294(void);             // 0x020AE294
EXTERN_C_DECL u32   func_02082ee0(u32 a);            // 0x02082EE0

void Spawn_reseed(void);
void March_fanOut(void);

// forward declarations for asm bodies that call ahead
void March_stepAlt(Rec* p, u32 arg);
void March_step(Rec* p, u32 arg);
extern "C" void Calls_fn_02076858_02045030(void);

// rom: 0x02043b54 Spawn_run
void Spawn_run(void) {
    if (g_021348ec == 0) {
        Spawn_reseed();
        return;
    }
    u16 i = 0;
    Ctrl* c = &g_02134b48;
    if ((s32)c->count > 0) {
        do {
            g_fntab_020d4150[c->kind](&g_02134b60[i], i);
            i = (u16)(i + 1);
        } while ((s32)i < (s32)c->count);
    }
    g_02134b48.timer = (u16)(g_02134b48.timer - 1);
    if (g_02134b48.timer == 0) {
        g_02134b48.state = (u8)(g_02134b48.state + 1);
        g_02134b48.timer = 0x31;
    }
}

// rom: 0x02043bf8 March_solve
void March_solve(Rec* p) {
    if (p->blocked != 0) return;
    s32 k = p->row * 8;
    u16 xn = (u16)((p->x + (g_020d7e58[k] >> 4)) & 0x3ff);
    u16 yn = (u16)((p->y + (g_020d7e58[k + 0x40] >> 4)) & 0x3ff);
    s32 yc = ((s32)yn - g_scroll_0212c648[13]) >> 4;
    s32 xc = ((s32)xn - g_scroll_0212c648[12]) >> 4;
    u16 cell = (u16)(yc * 64 | xc);
    if (g_0215afa4[cell] != 0 || g_02165fa8[cell] != 0) {
        p->blocked = 1;
    } else {
        p->x = xn;
        p->y = yn;
    }
}

// rom: 0x02043cb8 Calls_fn_02043bf8_02043cb8
extern "C" void Calls_fn_02043bf8_02043cb8(Rec* p, u32 a)
{
    if (p->step == 0) March_stepAlt(p, a);
    if (p->blocked == 0) ((void (*)(Rec*, u32))March_solve)(p, a);
}

// rom: 0x02043cf0 Calls_fn_02043bf8_02043cf0
extern "C" void Calls_fn_02043bf8_02043cf0(Rec* p, u32 a)
{
    if (p->step == 0) March_step(p, a);
    if (p->blocked == 0) ((void (*)(Rec*, u32))March_solve)(p, a);
}

// rom: 0x02043d28 March_roll
void March_roll(Rec* p) {
    if (p->step == 0) {
        p->step = (u8)(p->step + 1);
        p->row = (u8)(Rand32() & 0x3f);
    }
    s32 k = p->row * 4;
    p->x = (u16)((p->x + ((s32)g_020d7e58[k] << 4 >> 8)) & 0x3ff);
    p->y = (u16)((p->y + ((s32)g_020d7e58[k + 0x40] << 4 >> 8)) & 0x3ff);
}

// ---------------------------------------------------------------------------------------------
// 0x02043da8 - reset one marching record and reload the shared countdown
// ---------------------------------------------------------------------------------------------
// rom: 0x02043da8 Spawn_reset
void Spawn_reset(Rec* p) {
    p->x = 0;
    p->y = 0;
    g_02134b48.timer = 1;
}

// rom: 0x02043dc8 March_solveAlt
void March_solveAlt(Rec* p) {
    if (p->blocked != 0) return;
    s32 k = p->row * 8;
    u16 xn = (u16)((p->x + (g_020d7e58[k] >> 4)) & 0x3ff);
    u16 yn = (u16)((p->y + (g_020d7e58[k + 0x40] >> 4)) & 0x3ff);
    u16 i;
    u16 hits;
    s32 yc = ((s32)yn - g_scroll_0212c648[13]) >> 4;
    s32 xc = ((s32)xn - g_scroll_0212c648[12]) >> 4;
    u16 cell = (u16)(yc * 64 | xc);
    hits = 0;
    if (g_0215afa4[cell] != 0 || g_02165fa8[cell] != 0) hits = 2;
    for (i = 0; i < 4; i++) {
        s16 d = g_dirS8[i];
        if (data_02158fa0[cell + d + 0x2004] != 0 || data_02163fa4[cell + d + 0x2004] != 0) hits = (u16)(hits + 1);
    }
    if (hits >= 2) {
        p->blocked = 1;
    } else {
        p->x = xn;
        p->y = yn;
    }
}

// rom: 0x02043f00 Calls_fn_02043dc8_02043f00
extern "C" void Calls_fn_02043dc8_02043f00(Rec* p, u32 a)
{
    if (p->step == 0) March_stepAlt(p, a);
    if (p->blocked == 0) ((void (*)(Rec*, u32))March_solveAlt)(p, a);
}

// rom: 0x02043f38 Calls_fn_02043dc8_02043f38
extern "C" void Calls_fn_02043dc8_02043f38(Rec* p, u32 a)
{
    if (p->step == 0) March_step(p, a);
    if (p->blocked == 0) ((void (*)(Rec*, u32))March_solveAlt)(p, a);
}

// rom: 0x02043f70 March_step
// Advance one step along the followed object's facing (row<<2 when its tile has bit 7, else the
// tile's octant), offset by `arg` into the s8 {dx,dy} table at 0x020D4170.
void March_step(Rec* p, u32 arg)
{
    p->step = (u8)(p->step + 1);
    Obj* o = g_02134b48.obj;
    if (o->tile & 0x80)
        p->row = o->row << 2;
    else
        p->row = (o->tile + 4) & 0x18;
    u32 i = (p->row + arg) * 2;
    p->x += g_020d4170[i];
    p->y += g_020d4170[i + 1];
}

// rom: 0x02043fec March_stepAlt
// As March_step, but marching the opposite way (direction ^ 0x10).
void March_stepAlt(Rec* p, u32 arg)
{
    p->step = (u8)(p->step + 1);
    Obj* o = g_02134b48.obj;
    if (o->tile & 0x80)
        p->row = (o->row << 2) ^ 0x10;
    else
        p->row = ((o->tile + 4) & 0x18) ^ 0x10;
    u32 i = (p->row + arg) * 2;
    p->x += g_020d4170[i];
    p->y += g_020d4170[i + 1];
}

// ---------------------------------------------------------------- 0x0204406c
// Per-frame update of the 8-byte key-row records at 0x02134B60.  Count and mode come from
// 0x02134B48; +0x10 of that record points at the live box, whose +0x32/+0x36 hold the
// touch x/y that case 3 range-checks against and whose +0x18/+0x1A origin the two
// 16x16-cell coverage tables at 0x02158FA0 / 0x02163FA4 are indexed by.  The record's +0x05
// byte is the "pressed" flag: cleared at the top of every pass, then set by the coverage
// test and, for modes 3 and 4, by the touch box.
// rom: 0x0204406c Pad_UpdateRows
void Pad_UpdateRows(void)
{
    Spawn* p;
    u16 i;
    u16 tx = ((S05SpawnedObj*)g_02134b48.obj)->x;
    u16 ty = ((S05SpawnedObj*)g_02134b48.obj)->y;
    for (i = 0; i < g_02134b48.count; i++) {
        p = &g_02134b48.rows[i];
        p->done = 0;
        switch (g_02134b48.kind) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        default: {
            u16 cell;
            p->x = (p->x & 0x3f0) + 8;
            p->y = (p->y & 0x3f0) + 8;
            cell = (u16)(((p->y - g_0212c648.scrollY) >> 4) * 64 | ((p->x - g_0212c648.scrollX) >> 4));
            if (data_02158fa0[cell + 0x2004] != 0 || data_02163fa4[cell + 0x2004] != 0)
                p->done = 1;
        }
        case 3: {
            s16 dx = (s16)(p->x - tx);
            if (dx > -32 && dx < 32) {
                s16 dy = (s16)(p->y - ty);
                if (dy > -32 && dy < 32)
                    p->done = 1;
            }
        }
        case 4:
            break;
        }
    }
    g_02134b48.state++;
}

// ---------------------------------------------------------------- 0x020441cc
// Resolves the 8-byte key-row records at 0x02134B60 into draw slots.  Mode 4 at 0x02134B48+1
// is the retract pass: it only runs once the +8 u16 countdown has expired.  Every other mode
// spawns through 0x2076858; the +0x04/+0x05 bytes of the mode record are the tile set and the
// bank stamped onto the new slot.
// rom: 0x020441cc Pad_SpawnRows
extern "C" void L_0208ae30(u8* o);   // Thumb, 0x0208AE30
void Pad_SpawnRows(void)
{
    if (g_021348ec == 0) {
        Spawn_reseed();
        return;
    }
    if (g_02134b48.kind != 4) {
        Spawn* sp;
        u16 i;
        for (i = 0; (s32)i < (s32)g_02134b48.count; i++) {
            sp = &g_02134b60[i];
            if (sp->done != 0) continue;
            S05SpawnedObj* o = ((S05SpawnedObj* (*)(u32, u32, u32))F_02076858)(10, 0, 0);
            if (o == 0) continue;
            o->arg70 = g_02134b48.arg4;
            o->arg71 = g_02134b48.arg5;
            o->x = sp->x;
            o->y = sp->y;
            o->duration6c = 0x4b0;
            L_0208ae30((u8*)o);
        }
        Spawn_reseed();
        return;
    }
    g_02134b48.timer--;
    if (g_02134b48.timer != 0) return;
    for (u16 i = 0; (s32)i < (s32)g_02134b48.count; i++) {
        Spawn* sp = &g_02134b60[i];
        if (sp->done != 0) continue;
        S05SpawnedObj* o = (S05SpawnedObj*)func_0204bd80(g_02134b48.arg4);
        if (o == 0) continue;
        o->type = g_02134b48.arg5;
        o->x = sp->x;
        o->y = sp->y;
        o->duration6c = 0x4b0;
        L_0208ae30((u8*)o);
    }
    Spawn_reseed();
}

// rom: 0x02044324 Spawn_reseed
void Spawn_reseed(void) {
    u32 n = g_02134b48.spread;
    g_02134b48.state = 0;
    g_02134b48.timer = (u16)(g_02134b48.origin + (Rand32() & (n - 1)) - (n >> 1));
}

// rom: 0x0204435c Calls_fn_02082ee0
extern "C" void Calls_fn_02082ee0(void)
{
    func_02082ee0(9);
    g_0212c500 = 2;
}

// Main mode 9's trampoline (0x02117EF0[9]): forwards into the mode-9 handler table at 0x020F29FC,
// indexed by the main mode's sub-state byte at 0x0212C500.
// rom: 0x0204437c MainMode09
void MainMode09(void) { g_020f29fc[g_0212c500](); }

// ---------------------------------------------------------------- 0x020443a0
// One-shot scene set-up: bails out if a palette cross-fade is already running, clears VRAM
// and the palette, runs the whole subsystem-initializer list, then stamps the title actor's
// two box fields and hands control to the function pointer at 0x0212C564.
// rom: 0x020443a0 Scene_Init
void Scene_Init(void)
{
    u32  blk = 0xc0;
    u32  zero = 0;
    u16  w;
    S05ObjBank* e;

    if (g_0212c5ac.state) return;
    *(u16 *)0x05000000 = 0;
    g_021355a0 = 0;
    func_02076fe0(0x80010000);
    func_02015b10(blk, (void *)0x07000000, 0x400);
    func_02015b10(blk, g_0212dd90, 0x800);
    func_02015b10(zero, g_0212ccb0, 0x200);
    g_0212c618[0] = 0;
    func_02015b10(zero, g_021361a0, 0x1000);
    func_02026774();
    func_0204bb9c();
    func_0204bbb8();
    func_02080e58();
    func_02027dc4();
    func_0204a048();
    func_0204f978();
    func_02054b64();
    MIi_CpuClear16(zero, &g_021349c0, 0x28);
    func_02029fe8(8);
    g_02134954 = zero;
    w = 0x1f8;
    func_0204f994(0x5d, 1, zero);
    e = &g_02134d30;
    e->lead->x = w;
    e->lead->y = 0x1b8;
    g_0212c648.leadObj = e->lead;
    e->mode4 = 6;
    March_fanOut();
    {
        S05SpawnedObj* o = (S05SpawnedObj*)func_02076858(0x69, 4, zero);
        o->x = w;
        o->y = w;
    }
    g_0212c500 = 1;
    g_0212c4dc = 0;
    g_0212c564();
    g_02134914 = zero;
    func_02028078(5);
    g_021349c0.counter = zero;
}

// -------------------------------------------------------------------------------------------
// 0x02044530 - fan the marching records out across the room objects
// -------------------------------------------------------------------------------------------
// rom: 0x02044530 March_fanOut
struct FanAttr { u32 lo : 2; u32 mid : 28; u32 top : 2; };
struct FanBlend { u8 lo : 2; u8 mid : 2; u8 hi : 4; };
void March_fanOut(void) {
    u8 i;
    func_02045874();
    for (i = 0; i < g_count_0212c7c8; i++) {
        Obj* o = ((Obj* (*)(u32))En_spawnKind86)(i);
        ((FanAttr*)&o->attr)->lo = 1;
        o->x = 0x1f8 - (g_count_0212c7c8 - 1) * 8 + i * 16;
        o->y = 0x1d8;
        o->row = 0;
        ((FanAttr*)&o->attr)->top = 2;
        o->pal = 3;
        ((FanBlend*)&o->blend)->mid = 1;
        ((FanBlend*)&o->blend)->lo = (u8)(3 - i);
    }
    {
        Room* r = En_fxTable[((S05StageCount*)&g_count_0212c7c8)->selectedIdx].room;
        u8 old = ((FanBlend*)&r->at5e)->lo;
        ((FanBlend*)&r->at5e)->lo = 3;
        ((FanBlend*)&En_table->obj->blend)->lo = old;
    }
}

// rom: 0x02044638 Mode1_step
void Mode1_step(void) {
    if (!func_02028fe8()) return;
    func_02029650();
    g_021349c0.counter = g_021349c0.counter + 1;
    ((VoidFn*)data_020f29f0)[g_0212c4dc]();
    g_0212c564();
    if (g_0212c4dc < 2) {
        func_02056f0c();
        ((void (*)(void))Ring_Update)();
        func_0208309c();
    }
    func_02080ed4();
    func_020830ec();
    func_0202903c();
}

// rom: 0x020446b4 AnyBlocked
u32 AnyBlocked(void) {
    u8 i;
    u8 n = g_count_0212c7c8;
    for (i = 0; i < n; i = (u8)(i + 1)) {
        if (g_0212c584[i] & 0x1000) return 1;
    }
    return 0;
}

// rom: 0x02044700 func_02044700
#define Scene_IntroSequence func_02044700
extern "C" void Scene_IntroSequence(void)
{
    switch (g_021349c0.state) {
    case 0:
        if (g_02134954 & 1) {
            g_021349c0.state++;
            g_021349c0.timer = 0x1e;
        }
        return;
    case 1:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 0x78;
        g_02134954 |= 2;
        return;
    case 2:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        ((void (*)(u32))func_02049f0c)(0x1f6);
        g_0217d384.flags3 = (g_0217d384.flags3 & ~0x1f) | 1;
        g_0217d384.flags4 = g_0217d384.flags4 & ~0x1f;
        return;
    case 3:
        if ((g_0217d384.mode & 0x7f) != 6) return;
        ((void (*)(u32))a5_sound)(0x800b01b9);
        func_02049eb8();
        g_021349c0.state++;
        return;
    case 4:
        if (AnyBlocked() != 0) return;
        g_02134d30.mode4 = 7;
        g_021349c0.state++;
        return;
    case 5:
        if (g_02134d30.busy2 == 0) {
            g_021349c0.state++;
            g_021349c0.timer = 0x1e;
        }
        return;
    case 6:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 0x3c;
        Calls_fn_02076858_02045030();
        return;
    case 7:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        ((void (*)(u32))func_02049f0c)(0x1f8);
        g_0217d384.flags3 = (g_0217d384.flags3 & ~0x1f) | 1;
        g_0217d384.flags4 = g_0217d384.flags4 & ~0x1f;
        return;
    case 8:
        if ((g_0217d384.mode & 0x7f) != 6) return;
        func_02049eb8();
        g_021349c0.state++;
        return;
    case 9:
        if (AnyBlocked() == 0) {
            g_021349c0.timer = 0x3c;
            g_021349c0.state++;
        }
        return;
    case 10:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 0x3c;
        Calls_fn_02076858_02045030();
        return;
    case 11:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        ((void (*)(u32))func_02049f0c)(0x1fa);
        g_0217d384.flags3 = (g_0217d384.flags3 & ~0x1f) | 1;
        g_0217d384.flags4 = g_0217d384.flags4 & ~0x1f;
        g_0217d384.count8 = g_count_0212c7c8;
        return;
    case 12:
        if ((g_0217d384.mode & 0x7f) != 6) return;
        func_02049eb8();
        g_021349c0.state++;
        return;
    case 13:
        if (AnyBlocked() == 0) {
            g_021349c0.timer = 0x3c;
            g_021349c0.state++;
        }
        return;
    case 14: {
        Obj* o;
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        o = func_02076858(0x68, 3, 0);
        o->x = 0x1f8;
        o->y = 0x1ee;
        o = func_02076858(0x68, 3, 4);
        o->x = 0x1f8;
        o->y = 0x1ee;
        g_021349c0.state++;
        g_021349c0.timer = 0x3c;
        ((void (*)(u32))a5_sound)(0x80040000);
        return;
    }
    case 15: {
        u8 i;
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 0x78;
        Calls_fn_02076858_02045030();
        for (i = 0; i < g_count_0212c7c8; i++) En_table[i].obj->row = 4;
        return;
    }
    case 16:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_0212c4dc++;
        g_021349c0.state = 0;
        g_02134954 |= 4;
        return;
    }
}

// ---------------------------------------------------------------- 0x02044b44
// Second half of the cutscene, one call per frame after Scene_IntroSequence is done: fades the
// scene to near white, lets the players act, fades back, shows a message, then fades out and moves
// on to the next phase (g_0212c4dc).
// rom: 0x02044b44 Scene_StateTick
void Scene_StateTick(void)
{
    enum {
        STATE_START,
        STATE_FADE_TO_WHITE,
        STATE_START_PLAYERS,
        STATE_WAIT_PLAYERS,
        STATE_FADE_BACK,
        STATE_FACE_UP,
        STATE_OPEN_MESSAGE,
        STATE_WAIT_MESSAGE,
        STATE_WAIT_BUTTONS,
        STATE_LOOK_AROUND,
        STATE_LEAVE
    };
    enum {
        FADE_MAX = 0x10,            // fadeLevel goes up or down by 1 every 8 frames
        FACING_UP = 0,              // Obj::row
        FACING_RIGHT = 2,
        FACING_DOWN = 4,
        MESSAGE_DONE = 6            // g_0217d384.mode: everything has been read
    };
    u8 fadeLevel;
    switch (g_021349c0.state) {
    case STATE_START:
        g_021349c0.state++;
        g_021349c0.timer = 60;
        g_0212c5ac.slot = 0x8877ffff;       // one bit per palette: the ones that fade
        func_02050910();
        g_0212c5ac.pad[6] = 0x1c;           // the grey they fade to, 0x1f being white
        g_021349c0.fadeLevel = 0;
        ((void (*)(u32))a5_sound)(0x1fe);
        return;
    case STATE_FADE_TO_WHITE:
        fadeLevel = g_021349c0.fadeLevel;
        if (fadeLevel < FADE_MAX) {
            if ((g_021349c0.counter & 7) == 0) g_021349c0.fadeLevel = fadeLevel + 1;
        } else {
            g_021349c0.state++;
            g_021349c0.timer = 60;
        }
        ((void (*)(u32))Cls_020463f0)(g_021349c0.fadeLevel << 4);
        ((void (*)(u32, u32))Palette_Blend)(g_0212c5ac.pad[6], g_021349c0.fadeLevel << 4);
        return;
    case STATE_START_PLAYERS: {
        u8 i;
        u8 playerCount;
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        playerCount = g_count_0212c7c8;
        for (i = 0; i < playerCount; i++) En_table[i].state0c = 0xc;
        ((void (*)(u32))a5_sound)(0x205);
        g_021349c0.state++;
        return;
    }
    case STATE_WAIT_PLAYERS:
        if ((g_02134954 & 8) == 0) return;
        ((void (*)(u32))a5_sound)(0x1ff);
        g_021349c0.state++;
        return;
    case STATE_FADE_BACK:
        fadeLevel = g_021349c0.fadeLevel;
        if (fadeLevel != 0) {
            if ((g_021349c0.counter & 7) == 0) g_021349c0.fadeLevel = fadeLevel - 1;
        } else {
            g_0212c5ac.slot = -1;
            func_02050910();
            g_021349c0.state++;
            g_021349c0.timer = 60;
        }
        ((void (*)(u32))Cls_020463f0)(g_021349c0.fadeLevel << 4);
        ((void (*)(u32, u32))Palette_Blend)(g_0212c5ac.pad[6], g_021349c0.fadeLevel << 4);
        return;
    case STATE_FACE_UP:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 60;
        En_table->obj->row = FACING_UP;
        return;
    case STATE_OPEN_MESSAGE:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        ((void (*)(u32))func_02049f0c)(0x1fc);
        g_0217d384.flags3 = (g_0217d384.flags3 & ~0x1f) | 1;
        g_0217d384.flags4 = g_0217d384.flags4 & ~0x1f;
        return;
    case STATE_WAIT_MESSAGE:
        if ((g_0217d384.mode & 0x7f) != MESSAGE_DONE) return;
        func_02049eb8();
        g_021349c0.state++;
        return;
    case STATE_WAIT_BUTTONS:
        // Until no player has a message box open any more.
        if (AnyBlocked() != 0) return;
        g_021349c0.timer = 180;
        g_021349c0.state++;
        ((void (*)(u32))a5_sound)(0x800b0190);      // start BGM 0x190
        return;
    case STATE_LOOK_AROUND:
        if (g_021349c0.timer == 90) En_table->obj->row = FACING_RIGHT;
        else if (g_021349c0.timer == 82) En_table->obj->row = FACING_DOWN;
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.state++;
        g_021349c0.timer = 70;
        g_0212c5ac.slot = -1;
        func_02050910();
        ((void (*)(u32, u32))Pad_SetBlend)(1, 4);   // fade the screen out
        return;
    case STATE_LEAVE:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        func_0202a60c();
        *(volatile u16*)0x05000000 = 0;             // black backdrop
        g_021355a0 = 0;
        func_0204bb9c();
        func_0204bbb8();
        g_021349c0.state = STATE_START;
        g_0212c4dc++;
        return;
    }
}

// ---------------------------------------------------------------- 0x02044edc
// Per-frame phase driver: a three-way switch on the phase byte at 0x021349C0.  Phase 0 arms
// the VBlank interrupt, spawns the two title actors and turns on the key row; phase 1 waits
// on the timer then cross-fades the row out; phase 2 tears the scene down again.
// rom: 0x02044edc Scene_PhaseTick
void Scene_PhaseTick(void)
{
    switch (g_021349c0.state) {
    case 0:
        *(volatile u32*)0x04000000 = (*(volatile u32*)0x04000000 & 0xffcfffef) | 0x10 | 0x100000;
        func_02029b38(0xd);
        func_02029fe8(6);
        ((void (*)(u32, u32, u32))F_02076858)(0x28, 0, 0);
        ((void (*)(u32, u32, u32))F_02076858)(0x28, 3, 0);
        g_0212c75c.dispcnt |= 0x1000;
        g_021349c0.state++;
        g_021349c0.timer = 0xf0;
        ((void (*)(u32, u32))Pad_SetBlend)(0, 4);
        break;
    case 1:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        g_021349c0.timer = 0x3c;
        g_021349c0.state++;
        ((void (*)(u32, u32))Pad_SetBlend)(1, 4);
        break;
    case 2:
        g_021349c0.timer--;
        if (g_021349c0.timer != 0) return;
        func_0202a60c();
        *(volatile u16*)0x05000000 = 0;
        g_021355a0 = 0;
        func_0204bb9c();
        func_0204bbb8();
        *(volatile u32*)0x04000000 = (*(volatile u32*)0x04000000 & 0xffcfffef) | 0x10;
        func_02082ee0(0xa);
        break;
    }
}

// rom: 0x02045030 Calls_fn_02076858_02045030
extern "C" void Calls_fn_02076858_02045030(void)
{
    S05SpawnedObj* o = (S05SpawnedObj*)func_02076858(0x5a, 1, 0x32);
    o->timer = 1;
    o->x = 0x1f8;
    o->y = 0x1a0;
}

// rom: 0x02045060 Mode2_tick
void Mode2_tick(void) {
    ((VoidFn*)data_020f2a08)[g_0212c4dc]();
    if (g_02134954 & 0x10) return;
    if ((g_0212c594 & 3) == 0 && g_0212c5ac.state == 0) {
        u32 base = ((u32 (*)(u32, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0x3a);
        ((void (*)(u32, u32, u32))a5_2029c60)(base + (Rand32() & 3) * 0x20, 0xf, 1);
    }
}

// ---------------------------------------------------------------- 0x020450e4
// The other half of the set-up: bails out if a palette cross-fade is running, clears the
// display-control word, runs the subsystem initialiser list, fills the key-row layout
// record at 0x0212C75C, spawns four slots off 0x5A, and rotates the hero's 0x1C colour word.
// rom: 0x020450e4 Scene_StartScene
struct SsAttr { u32 lo : 2; u32 pad2 : 14; u32 b16 : 4; u32 b20 : 4; u32 pad24 : 6; u32 top : 2; };
struct SsBlend { u8 lo : 2; u8 mid : 2; u8 hi : 4; };
// Sets the cutscene's second place up once the screen has faded out: clears what the last one left, loads
// the graphics, places the camera, the scene's objects and the figure of this console's player, and starts
// waiting for the other players' consoles.
void Scene_StartScene(void)
{
    Obj* object;
    if (gSceneFade.state) return;
    gSoundDisabled = 0;
    ((void (*)(u32))a5_sound)(SOUND_BGM_FADE_OUT);

    Display_Reset();
    ((void (*)(void))func_02049c34)();
    ((void (*)(void))Palette_InitFromGameContext)();
    EntPool_InitLists();
    EntPool_ClearMemory();
    SpriteGraphics_FreeAll();
    ((void (*)(void))SpritePalettes_FreeAll)();
    *(u32*)En_sharedState = 0;
    func_0204a048();
    SceneSlots_Clear();
    MIi_CpuClear16(0, &gSceneState, sizeof(Mode1));
    ((void (*)(void))Players_ClearKeepColors)();
    Palettes_LoadSet(SCENE_PALETTES);
    Graphics_LoadSet(SCENE_GRAPHICS);

    gSceneDisplay.bg2cnt = SCENE_BG2_CONTROL;
    gSceneDisplay.bg3cnt = SCENE_BG3_CONTROL;
    gSceneDisplay.bldcnt = SCENE_BLEND_CONTROL;
    gSceneDisplay.bldalpha = SCENE_BLEND_HALF;
    gSceneDisplay.bg2hofs = 0;
    gSceneDisplay.bg2vofs = SCENE_CAMERA_Y;
    gSceneDisplay.bg3hofs = 0;
    gSceneDisplay.bg3vofs = SCENE_CAMERA_Y;
    gSceneCamera.offsetX = 0;
    gSceneCamera.offsetY = SCENE_CAMERA_Y;

    object = Object_Spawn(OBJECT_SCENE_5A, SCENE_5A_SUBTYPE_2, 0);
    object->x = 0x80;
    object->y = 0xf0;
    gSceneSlots[1].object = Object_Spawn(OBJECT_SCENE_5A, SCENE_5A_SUBTYPE_3, 0);
    gSceneSlots[2].object = Object_Spawn(OBJECT_SCENE_5A, SCENE_5A_SUBTYPE_3, 1);
    gSceneSlots[3].object = Object_Spawn(OBJECT_SCENE_5A, SCENE_5A_SUBTYPE_3, 2);

    object = ((Obj* (*)(u32))PlayerFigure_Spawn)(0);
    ((SsAttr*)&object->attr)->lo = FIGURE_DISPLAY_NORMAL;
    object->x = 0x70;
    object->y = 0x110;
    object->row = FIGURE_FACING_UP;
    ((SsAttr*)&object->attr)->top = 2;
    object->pal = 3;
    ((SsBlend*)&object->blend)->mid = 1;
    ((SsAttr*)&object->attr)->b16 = gLocalPlayerIndex + PLAYER_PALETTE_FIRST;
    ((SsAttr*)&object->attr)->b20 = ((SsAttr*)&object->attr)->b16;

    Scene_SpawnInSlot(OBJECT_SCENE_LEAD, 0, 0);
    object = gSceneSlots[0].object;
    object->x = 0x90;
    object->y = 0x110;

    g_02134914 = 0;
    gScenePhase++;
    ((void (*)(void))_Z15Screen9_SpinFwdv)();
    ((void (*)(u32))Link_StartMode)(LINK_MODE_SYNC);
}

// rom: 0x02045308 Mode1_advance
void Mode1_advance(void) {
    if (func_020280d0() != 1u) return;
    g_0212c4dc = (u8)(g_0212c4dc + 1);
    func_02028078(5);
    g_021349c0.counter = 0;
    g_0212c5ac.slot = -1;
    func_02050910();
    func_0204625c(0, 4);
    g_0212c75c.dispcnt = g_0212c75c.dispcnt | 0x1c00;
}

// rom: 0x0204537c Mode1_step2
void Mode1_step2(void) {
    if (!func_02028fe8()) return;
    func_02029650();
    g_021349c0.counter = g_021349c0.counter + 1;
    ((VoidFn*)data_020f29dc)[g_021349c0.state]();
    g_0212c564();
    func_020830ec();
    func_02080ed4();
    if (func_020296e8(8)) {
        g_0212c4dc = (u8)(g_0212c4dc + 1);
        g_0212c5ac.slot = -1;
        func_02050910();
        ((void (*)(void))_Z16Screen9_SpinStopv)();
    }
    func_0202903c();
}
