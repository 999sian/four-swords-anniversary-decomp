// What Scene_StartScene (s05_b4.cpp) sets up: the cutscene's display registers, camera and actors.
#pragma once

// BGnCNT: priority in bits 0-1, tiles from bit 2 on (16 KB steps), map from bit 8 on (2 KB steps)
enum {
    SCENE_BG2_CONTROL = 0x841a,     // priority 2, tiles 6, map 4, 256x512
    SCENE_BG3_CONTROL = 0x0687,     // priority 3, tiles 1, map 6, 256 colours
    SCENE_BLEND_CONTROL = 0x3c66,   // BG1, BG2 and the backdrop over BG2, BG3, the sprites and the backdrop
    SCENE_BLEND_HALF = 0x0808       // 8/16 of each
};

enum {
    SCENE_PALETTES = 0x17,
    SCENE_GRAPHICS = 2,
    SCENE_CAMERA_Y = 0x10,
    SOUND_BGM_FADE_OUT = 0x80040000 // a5_sound command, see there
};

// Types of the objects in it, for func_02076858 (type, subtype, param)
enum {
    OBJECT_SCENE_5A = 0x5a,
    OBJECT_SCENE_LEAD = 0x5d,
    SCENE_5A_SUBTYPE_2 = 2,
    SCENE_5A_SUBTYPE_3 = 3          // three of them, in the cutscene slots 1-3
};

// How the player's figure is shown
enum {
    FIGURE_FACING_UP = 0,           // Obj::row
    FIGURE_DISPLAY_NORMAL = 1,      // SsAttr::lo
    PLAYER_PALETTE_FIRST = 7        // SsAttr::b16 and b20: one palette per player from here on
};

// The cutscene's objects by slot (g_02134d30, 8 slots); func_0204f994 puts one into the first free slot.
struct SceneSlot {
    unsigned char pad00[0x0c];
    Obj*          object;           // +0x0c
    unsigned char pad10[4];
};
#define gSceneSlots                 ((SceneSlot*)&g_02134d30)

#define gSceneFade                  g_0212c5ac      // state: a palette fade is running
#define gSceneDisplay               g_0212c75c      // copied to the display registers once a frame
#define gSceneCamera                g_0212c648
#define gScenePhase                 g_0212c4dc
#define gSceneState                 g_021349c0
#define gSoundDisabled              data_0212c4f8   // a5_sound does nothing while it's set
#define gLocalPlayerIndex           (((S05StageCount*)&g_count_0212c7c8)->selectedIdx)

// The helpers with placeholder or misleading names
#define Display_Reset               func_0202a60c   // clears the sprites, the BG palette and the BG maps' buffers
#define EntPool_InitLists           func_0204bbb8
#define EntPool_ClearMemory         func_0204bb9c
#define SpriteGraphics_FreeAll      func_02080e58
#define SpritePalettes_FreeAll      Msg_ClearCounters
#define SceneSlots_Clear            func_0204f978
#define Scene_SpawnInSlot           func_0204f994   // (type, subtype, param)
#define Players_ClearKeepColors     MM06_BlitVram
#define Palettes_LoadSet            func_02029b38
#define Graphics_LoadSet            func_02029fe8
#define Object_Spawn                func_02076858   // (type, subtype, param)
#define PlayerFigure_Spawn          En_spawnKind86  // (player)
#define Link_StartMode              Msg_ClearBank   // (mode): LinkState::mode, see link_state.h

// Link mode in which the consoles wait for each other and take over the first player's data_0212c550;
// Mode1_advance goes on once that's done.
enum { LINK_MODE_SYNC = 4 };
