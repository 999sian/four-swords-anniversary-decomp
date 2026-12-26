#pragma once
// The results screen's steps (MM06_SortRun in regiona10.cpp), counted by g_0212C4DC. Include after regiona10.h.
enum {
    RESULTS_STEP_START = 0,
    RESULTS_STEP_FADE_IN = 1,
    RESULTS_STEP_SHOW = 2,
    RESULTS_STEP_FADE_OUT = 3
};

// How long the results stay, in frames
enum {
    RESULTS_FRAMES_LOCAL = 180,
    RESULTS_FRAMES_NO_WINNER = 300,     // wireless play, without the winner's sprite (see MM06_SortBuild)
    RESULTS_FRAMES_WINNER = 660
};

enum {
    RESULTS_DISPCNT = 0x1c40,           // BG 2, BG 3 and the sprites, 1D sprite tiles
    RESULTS_SCROLL_Y = 0x130,
    RESULTS_NEXT_STAGE_FLAGS = 0x28     // 0x20: the players start afresh, without rupees and with 5 hearts
};

enum { MAIN_MODE_GAME = 2 };
enum { FADE_IN_FROM_BLACK = 0, FADE_OUT_TO_BLACK = 1 };     // Fade_Start's mode
enum { SOUND_STOP_ALL = 0x80010000, SOUND_BGM_FADE_OUT = 0x80040000 };      // a5_sound commands

#define REG_BACKDROP_COLOR      (*(vu16*)0x5000000)
#define gBackdropColor          (*(u16*)g_021355A0)     // copied to REG_BACKDROP_COLOR
#define BG_VRAM                 0x6000000
#define BG_VRAM_SIZE            0x20000

// MM06DispRegs calls BG 2 bg1 and BG 3 bg2
#define gResultsDisplay         ((MM06DispRegs*)&g_0212C75C)
#define gResultsScroll          ((MM06ScrollFollow*)g_0212C648)
#define gResultsStep            g_0212C4DC
#define gResultsTimer           g_entTick[1]
#define gFadeRunning            g_0212C5AC[0]
#define gModeStep               g_mode500[0]

#define Fade_Start              Pad_SetBlend            // (mode, speed)
#define MainMode_Set            func_02082ee0           // (mode)
#define Stage_PickNext          Mode2_ActorState7
#define Display_Reset           func_0202a60c           // clears the sprites, the BG palette and the BG maps' buffers
#define EntPool_ClearMemory     func_0204bb9c
#define EntPool_InitLists       func_0204bbb8
#define SpriteGraphics_FreeAll  func_02080e58
#define MIi_CpuClearFast        func_02015b10           // (value, dst, size)
