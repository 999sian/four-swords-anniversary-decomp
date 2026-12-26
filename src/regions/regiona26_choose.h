// The stage select screen while a stage is being picked (func_0202af70 in regiona26_b.cpp). What comes after the
// choice is func_0202b18c; the screen's work area is StageSelectWork.
#pragma once
#include "regiona26.h"

// Steps (data_0212c4dc)
enum {
    STAGE_CHOOSE_START = 0,
    STAGE_CHOOSE_INPUT = 1,
    STAGE_CHOOSE_CANCELLED = 2      // B was pressed: the screen fades out
};

// More variants of ENTITY_STAGE_SELECT_SPRITE. All but the first are only on some of the consoles.
enum {
    STAGE_SELECT_SPRITE_3 = 3,      // three of them, on every console
    STAGE_SELECT_SPRITE_C = 0xc,    // from here on, on the first player's, who picks the stage
    STAGE_SELECT_SPRITE_D = 0xd,
    STAGE_SELECT_SPRITE_F = 0xf,
    STAGE_SELECT_SPRITE_10 = 0x10,  // three of them
    STAGE_SELECT_SPRITE_E = 0xe     // on the other players'
};

enum { STAGE_CHOICE_FIRST = 0, STAGE_CHOICE_LAST = 2 };     // with two choices, the middle one is left out
enum { KEY_RIGHT = 0x10, KEY_LEFT = 0x20 };
enum { SFX_MENU_MOVE = 0x3d };
enum { DISPCNT_WITHOUT_BG1 = 0xfdff };
enum { MAIN_MODE_5 = 5 };                       // where cancelling leads

#define gStageSelectStep            data_0212c4dc
#define gKeysPressed                g_pflagB            // by player
#define gLocalPlayer                data_0212c504
#define gDisplayControl             g_0212c75c[0]       // copied to DISPCNT once a frame

#define StageSelect_HandleButtons   func_0202aee4       // A takes the stage, B cancels
#define StageSelect_SpawnSprite(variant, index) F_02076858(ENTITY_STAGE_SELECT_SPRITE, variant, index)
#define Keys_StartSync              func_0202b54c       // link mode 5, with no keys held or pressed
#define Keys_FrameReady             func_02028fe8       // in a wireless game: every console's keys are here
#define Keys_Update                 func_02029650       // every player's held and pressed keys for this frame
#define Keys_Send                   func_0202903c       // this console's keys
#define Display_Reset               func_0202a60c
#define Link_Reset                  func_0202809c
#define MainMode_Set                func_02082ee0
