#pragma once
// The questions asked before leaving the map screen (func_0207abb4 in d_phase.cpp), opened with Start.

struct MapPrompt {              // data_02171d7c; all of it is PromptWindow in carve/prompt_window.h
    u8 pad0[4];
    s8 cursor;                  // +0x04  the choice picked
};
#define gMapPrompt              (*(MapPrompt*)&data_02171d7c)

enum {                          // data_0212c4dc
    LEAVE_STEP_ASK = 0,
    LEAVE_STEP_CONFIRM = 1
};
enum { LEAVE_CHOICE_NO = 0 };   // MapPrompt::cursor
enum {                          // Prompt_GetResult
    PROMPT_PICKED = 1,
    PROMPT_CANCELLED = 2
};
enum {                          // g_mode500, the map screen's state
    MAP_STATE_PLAY = 4,
    MAP_STATE_SAVE_AND_LEAVE = 10       // func_0207a8e4
};
enum {                          // for Prompt_Open
    MSG_CONFIRM_LEAVE_LOCAL = 0x8ff,
    MSG_CONFIRM_LEAVE_WIRELESS = 0x900,
    MSG_ASK_LEAVE = 0x901
};
#define SOUND_BGM_FADE_OUT      0x80040000      // a5_sound command

#define gLeaveStep              data_0212c4dc
#define gMapState               g_mode500
#define gLocalPlayer            data_0212c504
#define gKeysPressed            g_0212c58c      // by player

#define Keys_FrameReady         ((int (*)(void))func_02028fe8)      // in a wireless game: every console's keys are here
#define Keys_Update             func_02029650
#define Keys_Send               func_0202903c
#define Game_IsWireless         ((int (*)(void))_Z11Game_IsBusyv)
#define Map_UpdateScroll        func_0207ad60
#define Prompt_Open             _Z15FileIcon_Createiiii             // (message, ...)
#define Prompt_LoadPalette      _Z20FileIcon_LoadPalettev
#define Prompt_Update           ((void (*)(MapPrompt*))func_020a22cc)
#define Prompt_GetResult        ((int (*)(MapPrompt*))func_020a1d20)    // 0 while it's open
