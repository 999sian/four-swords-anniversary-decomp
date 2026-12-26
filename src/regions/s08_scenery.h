// The scenery actors of s08_c02.cpp (Ms_Warp places them, Ms_Place moves them).
#pragma once

// Their kinds (MsAct::f0A), which also index gMsSpawnPlacements
enum {
    SCENERY_ON_BG_A   = 0,     // stays in place on a scrolling background
    SCENERY_ON_BG_B   = 1,     // the same on another one
    SCENERY_DRIFT_1   = 2,     // 2-7 cross the screen to the right, over and over
    SCENERY_DRIFT_2   = 3,
    SCENERY_DRIFT_3   = 4,
    SCENERY_DRIFT_4   = 5,
    SCENERY_DRIFT_5   = 6,
    SCENERY_DRIFT_BIG = 7,
    SCENERY_BOB_A     = 8,     // 8 and 9 also bob up and down, and vanish now and then
    SCENERY_BOB_B     = 9,
    SCENERY_FIXED     = 22
};

#define SCENERY_ANIM_VANISH 21      // the animation 8 and 9 vanish with

#define MS_DISPLAY_MASK   3u        // MsAct::f1C, bits 0-1: 0 when the actor isn't drawn
#define MS_DISPLAY_SCREEN 2         // the value the scenery is drawn with
#define MS_ANIM_ENDED     0x80      // MsAct::f29
