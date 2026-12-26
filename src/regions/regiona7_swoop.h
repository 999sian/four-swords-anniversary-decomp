#pragma once
// The intro cutscene's fourth phase (StateMachine_D in regiona7.cpp): one creature flies off, another swoops
// down on the player. The creatures move by themselves (func_0207481c on and func_02074b0c in s11_c4.cpp):
// they wait for a cue here, and move the phase on to its next step once they have left the screen.
#include "regiona7_intro.h"

// Steps
enum {
    SWOOP_DELAY = 0,
    SWOOP_FIRST_LEAVES = 1,         // ended by the first creature
    SWOOP_CAMERA_TO_PLAYER = 2,
    SWOOP_SECOND_ATTACKS = 3,       // ended by the second creature
    SWOOP_PAUSE = 4,
    SWOOP_FADE_OUT = 5,
    SWOOP_END = 6
};

enum { CUE_FIRST_LEAVES = 4, CUE_SECOND_ATTACKS = 5 };

// In frames
enum { SWOOP_CAMERA_FRAMES = 120, SWOOP_PAUSE_FRAMES = 180, SWOOP_END_FRAMES = 90 };

enum { FADE_LEVELS = 0x10 };
enum { SOUND_BGM_FADE_OUT = 0x80040000 };       // a5_sound command, see there
enum {
    OBJECT_SCENE_5A = 0x5a,
    SCENE_5A_SUBTYPE_1 = 1,         // shown at the player's head for as many frames as its variant says
    SCENE_5A_FRAMES = 0x14
};
enum { DIR_RIGHT = 8, PLAYER_ACTION_8 = 8 };

#define gSwoop                  data_021349c0
#define gSwoopCue               data_021349c0.f0e   // tells the creatures to go ahead
#define gSwoopFadeLevel         data_021349c0.ctr   // 0..FADE_LEVELS, applied by Video_ApplyPaletteFrame
#define gCutscenePhase          g_0212c4dc[0]       // which StateMachine_* runs
#define gFrameCount             (*(u16*)g_0212c594)
#define gFadePalettes           (*(vu32*)(g_0212c5ac + 0xc))        // IntroFade::palettes

#define gCameraTarget           (*(u32*)g_0212c648)                 // the object the camera scrolls to
#define gFirstPlayerObject      (*(u32*)(En_table + 0x28))
#define gFirstPlayerAction      En_table[0xc]
#define OBJECT_X(object)        (*(s16*)((object) + 0x32))
#define OBJECT_Y(object)        (*(s16*)((object) + 0x36))

#define Swoop_SpawnObject       ((u8* (*)(int, int, int))F_02076858)    // (class, subtype, variant)
#define Player_Walk             En_setKindFlags                     // (player, frames, direction)
#define Camera_Follow           Scroll_EaseStep                     // a pixel a frame towards gCameraTarget
#define MessageBox_Close        func_02049eb8
