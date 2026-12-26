// Names for what the map screen (src/state/c2_Screen6.cpp) uses.
#pragma once

#define MI_WaitDma                func_02015854
#define gGXDefaultDma             g_s6Dfb80           // DMA channel the GX functions copy with
#define gHudActive                (g_s6State618[0])
#define gGameplayStep             g_mode500           // step of the main mode

#define MI_CpuCopy8               func_02015d0c       // (src, dst, size)
#define Main_AllocAlign           _Z15Main_AllocAlignji
#define Subtask_InitBgSub         _Z17Subtask_InitBgSubi
#define Subtask_LoadGfxSetA       _Z19Subtask_LoadGfxSetAiiii  // (chr, pal, cell, anim): sprites
#define Subtask_LoadGfxSetB       _Z19Subtask_LoadGfxSetBiii   // (chr, pal, scr): BG 2
#define Subtask_LoadGfxSetC       _Z19Subtask_LoadGfxSetCiii   // (chr, pal, scr): BG 3
#define Subtask_LoadVarGfxA       _Z19Subtask_LoadVarGfxAii    // (chr, offset): sprites, in the game's language
#define Subtask_LoadVarGfxB       _Z19Subtask_LoadVarGfxBii    // (chr, offset): BG 2, in the game's language
#define LineScroll_SetEnabled     func_0209a974       // (enabled): the scanlines' own scroll offsets
#define SubBg_ClearMap            func_0209dd44       // (bg)
#define WirelessIcon_SetTile      func_020a3778       // (tile): the signal icon main() draws
#define Fade_In                   func_0209b90c       // (speed), from black

#define Screen6_ReadGameState     func_020a3570       // fills in a MapScreenState
#define Screen6_DrawTitle         func_020a6480       // (titleIndex, map)
#define Screen6_DrawSubtitle      func_020a64c8       // (subtitleIndex, map)
#define Screen6_DrawTime          func_020a650c       // (seconds, map): MM:SS
#define Screen6_DrawLevelRow0     func_020a6658       // (level, map): lights up to two icons
#define Screen6_DrawLevelRow1     func_020a66f0
#define Screen6_DrawLevelRow2     func_020a6788
#define Screen6_DrawRupeeShards   func_020a6830       // (count, map): lights up to four icons
#define Screen6_DrawPlayerMarker  func_020a6a50       // (player, x, y, pingTimer, isLocalPlayer)
#define Screen6_DrawPlaceMarker   func_020a6cc0       // (x, y): a marker that isn't a player's

// What the two counters in g_s6Anim are
#define gFirstMarker              (g_s6Anim[0])       // player whose marker is drawn first this frame
#define gMarkerFrame              (g_s6Anim[1])       // frame of the markers' animation

#include "map_screen_state.h"       // MapScreenState: Screen6Objs, by its fields' meaning

// Entries of the subtask pack
enum {
    PACK_MAP_BG2_SCR = 0x24, PACK_MAP_BG3_SCR = 0x25, PACK_MAP_BG3_CHR = 0x26, PACK_MAP_BG2_PAL = 0x27,
    PACK_MAP_OBJ_CHR = 0x28,
    PACK_NONE = -1
};
// Entries of the pack in the game's language
enum { LANG_PACK_MAP_BG2_CHR = 3, LANG_PACK_MAP_OBJ_CHR = 4 };

#define REG_BG3CNT_SUB (*(volatile u16*)0x400100e)
enum {
    BGCNT_KEEP_MASK = 0x43,             // priority and mosaic
    MAP_BG3CNT = 0x1010                 // 16 colors, tiles at 0x10000, map at 0x8000
};
enum { SUB_LAYERS_BG2_BG3_OBJ = 0x1c00 };   // REG_DISPCNT_SUB, see SUB_LAYERS_MASK

enum {
    WIRELESS_ICON_X = 0x18,             // where the signal icon goes on this screen
    WIRELESS_ICON_Y = 0xa8,
    WIRELESS_ICON_TILE = 8,
    MAP_FADE_SPEED = 0x888
};

enum {
    MAP_PLAYER_COUNT = 4,
    MAP_PING_FRAMES = 48,
    MAP_MARKER_FRAMES = 24,
    MAIN_MODE_IN_GAME = 2
};
