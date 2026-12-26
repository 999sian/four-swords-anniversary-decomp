#pragma once
// The screen before the results (MM06_ScrollUpdate in regiona10.cpp): every player rises by a height that goes with
// their share of the rupees. Its steps are counted by g_0212C4DC. Include after regiona10_results.h.
enum {
    CLIMB_STEP_FADE_IN = 0,
    CLIMB_STEP_RISE = 1,
    CLIMB_STEP_WAIT = 2,
    CLIMB_STEP_FADE_OUT = 3
};
enum {
    CLIMB_TOP_Y = -16,                  // above the screen: no player goes further
    CLIMB_WAIT_FRAMES = 180,
    CLIMB_ACTION_ARRIVED = 2            // Plr::action
};
// a5_sound's sounds
enum {
    SOUND_CLIMB_BGM = 0x195,
    SOUND_CLIMB_END_BGM = 0x196,
    SFX_CLIMB = 8,                      // every 16 frames
    SFX_CLIMB_ARRIVED = 9
};

#define gClimbHeights           data_021349d8           // per player: pixels left to rise, set by MM06_UpdateScroll
#define gClimbPlayers           ((Plr*)En_table)
#define gClimbStep              g_0212C4DC
#define gFrameCounter           (*(u16*)g_frameCounter)

#define Objects_Update          ((void (*)(void))g_0212C564)
#define Climb_FollowPlayer      MM06_ScrollTick         // scrolls towards the player the camera follows
