// Game state machine: shared declarations for src/state/*.
//
// main() (0x02005084) drives two tables per frame:
//   PTR_MainMode[g_mainMode]   @0x02117EF0 (13 entries, index u8 @0x0212C4E4)
//   PTR_SubMode [g_subMode]    @0x02117E6C (33 entries, index u8 @0x0212C4D0)
// The 33 sub-mode entries are three 11-entry tables laid out back to back, so the real index is
// 0..10 and each screen has three handlers:
//   v0 = per-frame update (what main() calls)
//   v1 = exit  } called by func_020827a8(mode) == the transition function
//   v2 = enter }
// The object they all operate on is one 0x3110-byte blob at 0x0217A23C ("g_sub" in
// src/data/s7_Subtask.h, which owns the low half of it). Several dsd data symbols are just
// shifted views of the same blob:
//   0x0217A23C = g_sub + 0x0000   the screen/gfx state
//   0x0217C23C = g_sub + 0x2000   the display-list arena (count @+0x2F50, records @+0x2F54)
//   0x0217D23C = g_sub + 0x3000
//   0x0217D348 = g_sub + 0x310C = &g_work  (WorkArea* == s7_Subtask.h's SubState::big)
// g_work points at the 0x948-byte work area at 0x02FE00A8.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#ifdef __cplusplus
#define EXTERN_C_DECL extern "C"
#else
#define EXTERN_C_DECL extern
#endif

#define REG_DISPCNT_SUB (*(vu32*)0x04001000)

// --- state object views (see header comment) ---------------------------------------------
// The ROM loads each of these four addresses as a literal, hence the four symbols.
extern "C" u8 g_sub[];      // 0x0217A23C  screen/gfx state (0x3110 bytes)
struct DisplayArena {          // 0x1110-byte view at g_sub + 0x2000
    u8 bytes0000[0xf3c];
    u32 f3c, f40, f44, f48, f4c;
    s32 pendingCount;           // +0xf50
    u8 padF54[0x10];
    u32 f64, f68, f6c, f70;
    u8 bytes0f74[0x1110 - 0xf74];
};
extern "C" DisplayArena g_dl;       // 0x0217C23C  == g_sub + 0x2000, display-list arena
extern "C" u8 g_subTail[];  // 0x0217D23C  == g_sub + 0x3000

struct SceneManager { u8 pad0[4]; void* scene; };
extern "C" SceneManager g_sceneMgr;  // 0x02181860

struct WorkArea {              // 0x02FE00A8, 0x948 bytes (s7_Subtask.h calls it `Big`)
    u8 pad0[0x51c];
    s32 phase;                 // +0x51C  transition phase counter
    s32 subPhase;              // +0x520  secondary screen-5 transition state
    u8 pad1[8];
    u32 timer;                 // +0x52C  frames since the screen became active
    u32 blink;                 // +0x530  toggles every 45 frames
};
extern "C" WorkArea* g_work;   // 0x0217D348 == &g_sub[0x310C]

// The work area as screen 6 (src/state/c2_Screen6.cpp) lays it out: its own block at +0xB4,
// with the 0x68-byte object block (Screen6Objs there) at that block's +0x400.
struct Screen6Area {
    u8  pad0[0x400];
    u32 id[7];                 // +0x400 (WORK+0x4B4)
    s32 traced;                // +0x41C
    s32 life[4];               // +0x420
    u8  pad430[0x38];
};
struct Screen6Work {
    u8          pad0[0xb4];
    Screen6Area s6;            // +0xB4
    s32         phase;         // +0x51C
    u8          pad520[0x934 - 0x520];
    void*       map;           // +0x934
};

struct Screen6ContextView { u8 pad00[0x10]; s32 x, y; };

struct SubHead {               // low half of g_sub as named fields
    u8 pad0[0xfc];
    s32 counter;               // +0xFC  screen-1 frame counter
};
// Screen 3 (src/state/c5_Screen3.cpp): the menu with two options, the second being the manual.
struct Screen3DlState {        // g_dl as screen 3 uses it
    u8  pad0[0xeb0];
    s32 cameraX;               // +0xEB0
    s32 cameraY;               // +0xEB4
    u8  padEb8[8];
    u32 confirmed;             // +0xEC0  1 = an option was chosen, the menu is leaving
    u8  padEc4[0xa0];
    s32 selection;             // +0xF64  highlighted option, 0 or 1
};
struct Screen3SubState {       // g_sub as screen 3 uses it
    u8  pad0[0x1e8];
    s32 leaveProgress;         // +0x1E8  0..0x1000 while the menu leaves
};
struct Screen3AnimIds { u8 id[4]; };  // animation sequence of each Screen3SlotId
enum Screen3SlotId { S3_SLOT_OPTION0, S3_SLOT_OPTION1, S3_SLOT_CURSOR, S3_SLOT_PROMPT, S3_SLOT_COUNT };
// SubTail.variantReq as Screen3_Enter reads it
enum { S3_REQ_NONE = 0, S3_REQ_SOUND = 1, S3_REQ_SHARED_GFX = 2 };
// The BG and OBJ layers shown on the sub engine (REG_DISPCNT_SUB)
enum { SUB_LAYERS_MASK = 0x1f00, SUB_LAYERS_BG0_BG3 = 0x900, SUB_LAYERS_BG0_BG3_OBJ = 0x1900 };

// The ROM reaches the work area through shifted views of the state blob, not through the
// pointer symbol directly (which changes mwcc's register allocation); WORK reproduces the
// `ldr r4,[g_dl+0x110C]` form the state TUs use.
#define WORK (*(WorkArea**)(g_dl.bytes0f74 + (0x110c - 0xf74)))       // g_sub + 0x310C
#define WORK_TAIL (*(WorkArea**)(g_subTail + 0x10c))

// --- mode indices and input ---------------------------------------------------------------
extern "C" u8 g_mainMode;      // 0x0212C4E4  index into PTR_MainMode (0..12)
extern "C" u8 g_subMode;       // 0x0212C4D0  index into PTR_SubMode (0..10, 127 = none)
extern "C" u8 g_subModeReq;    // 0x0212C508  last sub-mode handed to func_020827a8
extern "C" u8 g_subModePrev;   // 0x0212C4F0  previous g_subMode (if non-zero)
extern "C" u16 g_keyInput;     // 0x0212C510  key input mirror (read by 0x02028140)

// --- source order: screen 0/1/2 (cluster 0x0209C6C8) --------------------------------------
// Subtask TU (src/data/s7_Subtask.cpp) owns 0x0209BBB4..0x0209C6C8.
EXTERN_C_DECL void Subtask_InitBgSub(int flag);                       // 0x0209BF00
EXTERN_C_DECL void Subtask_LoadGfxSetC(int chr, int pal, int scr);    // 0x0209C02C
EXTERN_C_DECL void Subtask_LoadGfxSetB(int chr, int pal, int scr);    // 0x0209C1D0
EXTERN_C_DECL void Subtask_LoadVarGfxB(int chr, int off);             // 0x0209C384
EXTERN_C_DECL void Subtask_LoadGfxSetA(int chr, int pal, int cell, int anim);  // 0x0209C41C
EXTERN_C_DECL void Subtask_LoadVarGfxA(int chr, int off);             // 0x0209C62C
EXTERN_C_DECL void Subtask_ClearSlotUsed(void);                       // 0x0209BEE4

// display-list arena (g_dl)
EXTERN_C_DECL u32 Dl_Count(void);                                     // 0x0209B78C
EXTERN_C_DECL void* Dl_Append(void);                                  // 0x0209B79C
EXTERN_C_DECL void Dl_Op2(void);                                      // 0x0209B830
EXTERN_C_DECL void Dl_Op3(u32 a);                                     // 0x0209B880  (record word3 = -a)
EXTERN_C_DECL void Dl_Op4(u32 a);                                     // 0x0209B90C
EXTERN_C_DECL void Dl_Op6(u32 a);                                     // 0x0209B9CC

// screen object slots (4 x 0x20 at g_sub+0x7C)
EXTERN_C_DECL void Obj_Free(int i);                                   // 0x0209D690
EXTERN_C_DECL void Obj_FreeGfx(void* p);                              // 0x0209D714
EXTERN_C_DECL void Obj_Init0(int i);                                  // 0x0209DD44
EXTERN_C_DECL void Gfx2_0(int v);                                     // 0x020A3778 screen-object id

EXTERN_C_DECL void* GetGlobalContext(void);                           // 0x0208DA4C
EXTERN_C_DECL void func_020827a8(int mode);                           // sub-mode transition
EXTERN_C_DECL int func_020510F0(void);                                // 0x020510F0
EXTERN_C_DECL void func_02051070(void);                               // 0x02051070
EXTERN_C_DECL void func_02076FE0(int id);                             // 0x02076FE0

#define SubMode_Set          func_020827a8     // (subMode): leaves the current screen and enters this one
#define Title_IsLeaving      func_020510F0     // the top screen's title has started its transition (g_mode500 is 2)
#define Title_StartLeaving   func_02051070     // starts that transition, unless it already runs
#define Sound_Play           func_02076FE0     // (sound id)

// Screen 2 (src/state/c0_Screen0.cpp): the title's touch screen, whose picture is on BG2.
enum { SUB_LAYERS_BG2 = 0x400 };               // REG_DISPCNT_SUB, see SUB_LAYERS_MASK
enum { TITLE_KEYS_START = 0x0009 };            // g_keyInput: A or Start
enum { TITLE_MAIN_MODE_BOOT = 0, TITLE_MAIN_MODE_SAVE_ERROR = 11 };    // g_mainMode: no title shown
enum { TITLE_SFX_START = 0x3e };
enum { TITLE_BLINK_FRAMES = 45, TITLE_INPUT_DELAY = 30 };
