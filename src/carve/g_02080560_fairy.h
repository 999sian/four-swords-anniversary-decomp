#pragma once
// The Great Fairy scene at the end of a stage (main mode 4, g_02080560.cpp): what func_02081d3c sets up.
// Its steps are data_02117e18, counted by gModeStep.

struct FairySceneDisplay {                      // g_0212c75c, copied to the display registers once a frame
    unsigned short          control;            // +0x00  DISPCNT, low half
    unsigned char           pad02[6];
    unsigned short          bg0Control;         // +0x08
    unsigned short          bg0ScrollX;
    unsigned short          bg0ScrollY;
    unsigned char           pad0E[2];
    unsigned char*          bg0Map;             // +0x10
    unsigned char           pad14[0x52];
    volatile unsigned short blendControl;       // +0x66
};
struct FairySceneCamera {                       // data_0212c648
    void*                   target;
    unsigned char           pad04[0x1c];
    unsigned short          x;                  // +0x20
    unsigned short          y;                  // +0x22
    unsigned short          unk24;              // +0x24
};
struct FairySceneWork {                         // data_021349c0
    unsigned char           pad00[4];
    unsigned short          timer;              // +0x04
};
// One of the graphics slots sprites load their tiles into (SpriteTileSlot in regiona10.h too)
struct FairySceneTileSlot {
    unsigned char           slot;
    unsigned char           users;              // 0: free
    unsigned short          graphics;
};

enum {
    TILE_SLOT_RESERVED = 0xff,
    FAIRY_FIRST_RESERVED_SLOT = 8,
    FAIRY_END_RESERVED_SLOT = 0x22
};
enum {
    FAIRY_PALETTES = 2,
    FAIRY_GRAPHICS_COMMON = 1,
    FAIRY_GRAPHICS_10 = 0x10,
    FAIRY_GRAPHICS_ALL_FLAG_200 = 0x2a          // the scenery when every player has PLAYER_FLAG_200
};
enum {
    FAIRY_DISPCNT = 0x40,                       // 1D sprite tiles, no layer on yet
    FAIRY_BG0_SCROLL_Y = 0xffe0,                // -32
    FAIRY_CAMERA_X = 0x20,
    FAIRY_START_FRAMES = 30,
    BG_CONTROL_TILES_14000 = 0x12               // index into gBgControlValues
};
enum { SOUND_STOP_ALL = 0x80010000, SOUND_BGM_START = 0x800b0000, BGM_GREAT_FAIRY = 0x193 };   // see a5_sound
enum { LINK_MODE_KEYS = 5 };                    // the consoles exchange their keys every frame

#define REG_BACKDROP_COLOR      (*(vu16*)0x05000000)
#define gBackdropColor          (*(u16*)g_021355a0)     // copied to REG_BACKDROP_COLOR
#define BG_VRAM                 ((void*)0x06000000)
#define BG0_MAP_SIZE            0x800
#define BG_MAP_BUFFERS_SIZE     0x1000

#define gFadeRunning            g_0212c5ac[0]
#define gSoundDisabled          data_0212c4f8[0]        // a5_sound does nothing while it's set
#define gModeStep               g_mode500[0]
#define gSceneStep              data_0212c4dc[0]
#define gSceneFlags             (*(u32*)g_02134954)     // how the scene and its actors signal each other
#define gStageIndex             g_0212c7c8[1]
#define gFairyGraphicsByStage   data_02117e0c           // the scenery
#define gBgControlValues        ((u16*)data_020ce4d0)
#define gSpriteTileSlots        ((FairySceneTileSlot*)data_021351a0)
#define gFairyDisplay           ((FairySceneDisplay*)g_0212c75c)
#define gFairyCamera            ((FairySceneCamera*)data_0212c648)
#define gFairyWork              ((FairySceneWork*)data_021349c0)

// The helpers with placeholder or misleading names
#define Display_Reset           func_0202a60c           // clears the sprites, the BG palette and the BG maps' buffers
#define Link_StartMode          Msg_ClearBank           // (mode)
#define EntPool_ClearMemory     func_0204bb9c
#define EntPool_InitLists       func_0204bbb8
#define SpritePalettes_FreeAll  Msg_ClearCounters
#define SpriteGraphics_FreeAll  func_02080e58
#define MapLayers_Reset         func_02021a10           // BG 1 and BG 2: their control values, and turns them on
#define StageBlocks_ResetPrimary func_0204a0b4
#define StageBlocks_ResetSecondary Heap_Commit
#define Palettes_LoadSet        func_02029b38
#define Graphics_LoadSet        func_02029fe8
#define Players_AllHaveFlag200  func_02081b64
#define FairyScene_SpawnActors  func_02081c50           // the players, and the actor the camera follows
#define Map_LoadStageLayers     _Z15ResetLayerTablev
#define MIi_CpuClearFast        func_02015b10           // (value, dst, size)
#define BgPalette_SetColor      func_02029d0c           // (index, color)
