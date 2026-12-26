#pragma once
/* The setup of the stage select screen, a step of main mode 3. src/regions/regiona26.h describes the screen's work
   area (StageSelectWork), and regiona26_choose.h what happens on it once it's set up. */

/* The kind of game, ModeConfig's submode: each has its own stages, palettes and graphics */
enum {
    GAME_MODE_STORY = 2,
    GAME_MODE_EXTRA_A = 5,          /* these two were added to the DS version */
    GAME_MODE_EXTRA_B = 6
};

/* Indices of Palettes_LoadSet and Graphics_LoadSet */
enum {
    PALETTES_COMMON = 2,
    PALETTES_STAGE_SELECT_STORY = 0x23,
    PALETTES_STAGE_SELECT_EXTRA_A = 0x35,
    PALETTES_STAGE_SELECT_EXTRA_B = 0x34,
    GRAPHICS_STAGE_SELECT_STORY = 0x0c,
    GRAPHICS_STAGE_SELECT_EXTRA_A = 0x29,
    GRAPHICS_STAGE_SELECT_EXTRA_B = 0x28
};

enum {
    STAGE_SELECT_BG0_CONTROL = 0x1e40,      /* priority 0, map 30, mosaic */
    STAGE_SELECT_BG1_CONTROL = 0x1d41,      /* priority 1, map 29, mosaic */
    STAGE_SELECT_BG2_CONTROL = 0x1c42,      /* priority 2, map 28, mosaic */
    STAGE_SELECT_LAYERS = 0x1700,           /* DISPCNT: BG0-BG2 and the sprites */
    STAGE_SELECT_ORBIT_SPEED = 2,
    STAGE_SELECT_PLAYERS = 4,
    STAGE_SELECT_MAX_CHOICES = 3,
    STAGE_TRANSITION_OPEN = 1
};

#define gGameConfig             ((struct ModeConfig_0202a9a0*)&data_0212c7c8)
#define gDisplay                ((volatile struct BgLayers_0202a9a0*)g_0212C75C)    /* copied to the registers */
#define gPlayerColors           SubModeValueTable       /* the ones the players chose */
#define gStageSelectSprites     data_020cfc3c
#define gStageSelectStep        data_0212c4dc
#define gMainModeStep           g_0212c500
#define gCameraX                ((volatile struct BgLayers_0202a9a0*)data_0212c648)->bg2control
#define gCameraY                ((volatile struct BgLayers_0202a9a0*)data_0212c648)->bg2x

/* ModeConfig's options: how far the players are in the added stages, 2 bits each */
#define EXTRA_A_PROGRESS(options)   ((options) & 3)
#define EXTRA_B_PROGRESS(options)   (((options) >> 2) & 3)

/* data_021349c0's fields */
#define STAGE_SELECT_CHOICE         data_021349c0.b2
#define STAGE_SELECT_CHOICE_COUNT   data_021349c0.b3
#define STAGE_SELECT_DISMISS_PHASE  data_021349c0.b8
#define STAGE_SELECT_ORBIT          data_021349c0.ba
#define STAGE_SELECT_WORK_SIZE      0x28

#define StageSelect_Init        func_0202a9a0
#define Display_Reset           func_0202a60c       /* clears the sprites, the BG palette and the BG maps' buffers */
#define EntPool_ClearMemory     func_0204bb9c
#define EntPool_InitLists       func_0204bbb8
#define Rooms_ClearMaps         func_0202a92c
#define Palettes_LoadSet        func_02029b38
#define Graphics_LoadSet        func_02029fe8
#define Actor_SpawnList         f2076804            /* (list): {class, kind, variant, x, y} up to class 0 */
#define Players_GetBestKey      Mode2_FaceCount     /* the best key all players have for all stages, 0 = none */
#define Transition_Start        _Z11Actor_EnterP3Acti   /* (object it centres on or null, type) */
