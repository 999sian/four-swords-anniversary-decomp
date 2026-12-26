#pragma once
// Screen 5 (c1_Screen5.cpp): a panel per player with their animated character. func_0209d128 in
// c0_helpers.cpp draws it every frame.
#include "state.h"

enum { SCREEN5_PLAYERS = 4 };

// Where a player's character stands (C0Pane in c0_helpers.cpp), in pixels, 20.12
struct PlayerPane {
    s32 x, y;
    u8  pad08[0x10];
};

// A character's animation (C0ObjTick in c0_helpers.cpp)
struct PlayerAnim {
    u16   sequence;
    u16   pad02;
    s32   slot;                     // +0x04  of the cell animation, from Subtask_AllocSlot
    u32   speed;                    // +0x08  20.12
    void* cellAnim;                 // +0x0c
};

#define gPlayerPanes          ((PlayerPane*)(g_sub + 0x2eb0))
#define gPlayerAnims          ((PlayerAnim*)(g_sub + 0x1e0))
#define gObjGfx               (g_sub + 0x1c)          // the sprites' tiles, cells and animations
#define gPanelGfx             (g_sub + 0x9c)          // BG 1's screen map

enum { PLAYER_PANE_X = 44, PLAYER_PANE_TOP = 48, PLAYER_PANE_HEIGHT = 32 };

// Entries of the subtask pack
enum {
    PACK_SCREEN5_BG3_CHR = 44, PACK_SCREEN5_BG3_SCR = 45,
    PACK_PANEL_CHR = 18, PACK_PANEL_PAL = 19, PACK_PANEL_BG2_SCR = 20, PACK_PANEL_BG1_SCR = 21,
    PACK_PLAYER_PAL = 23, PACK_PLAYER_CHR = 26, PACK_PLAYER_CELLS = 27, PACK_PLAYER_ANIMS = 28,
    PACK_NONE = -1
};

enum { DISPCNT_PLANES = 0x1f00, DISPCNT_BG1_BG2_BG3_OBJ = 0x1e00 };   // REG_DISPCNT_SUB

#define FX_BITS               12
#define FX_ONE                (1 << FX_BITS)

#define MI_CpuCopy8                  func_02015d0c
#define NNS_G2dGetAnimSequenceByIdx  func_020c2e00
#define NNS_G2dInitCellAnimation     func_020c4010
#define gTextLayout                  data_0211c168    // the screen's texts (MsgSetup in g_020a2380.cpp)
#define TextLayout_Open              func_020a2b14    // (layout, language, provider)
#define Fade_In                      Dl_Op4           // (speed), from black
