#pragma once
// What Stage_PickNext (Mode2_ActorState7 in s6_mode2_tail.cpp) decides with: the stage being played and how far
// the players are in it. A stage has three levels.

struct StageProgress {                      // g_0212c7c8
    unsigned char  playerCount;             // +0x00
    unsigned char  stage;                   // +0x01
    unsigned char  isSubArea;               // +0x02
    unsigned char  course;                  // +0x03  COURSE_*
    unsigned char  level;                   // +0x04  counted on through the stages of a course
    unsigned char  isLastLevel;             // +0x05  of the stage: set by Level_UpdateIsLast
    unsigned char  pad06[2];
    unsigned int   totalRupees;             // +0x08  all players' together
    unsigned int   rupees[4];               // +0x0c  each player's
    unsigned char  pad1c[8];
    unsigned char  fullHealthLatch;         // +0x24
    unsigned char  pad25[0x29];
    unsigned char  usedLastStages;          // +0x4e  a bit per stage whose last level was picked
    unsigned char  exitFlags;               // +0x4f  EXIT_*, from the exit the players took
    unsigned char  pad50[8];
    unsigned char  item[4];                 // +0x58  what each player holds
    unsigned char  pad5c[4];
    unsigned char  health[4];               // +0x60  8 a heart
    unsigned char  pad64[4];
    unsigned char  rupeeShards[4];          // +0x68
};
#define gProgress               ((StageProgress*)g_0212c7c8)

enum {
    COURSE_ONE_STAGE = 0,
    COURSE_RANDOM_LEVELS = 1,               // levels of random stages, the last one of STAGE_FINAL
    COURSE_ALL_STAGES = 2                   // random too, with the last level of each stage and STAGE_FINAL's at the end
};
enum {
    STAGE_FINAL = 2,
    STAGE_NONE = 0xff,
    STAGE_FIRST_EXTRA = 5                   // stages 5 and 6: played on their own, whatever the course
};
enum { LEVELS_PER_STAGE = 3, COURSE_ALL_FINAL_LEVEL = 11 };

// Where an exit of a sub area leads
enum {
    EXIT_TO_LEVEL_1 = 0x10,
    EXIT_START_AFRESH = 0x20,               // level 0, without rupees and with 5 hearts
    EXIT_TO_NEXT_LEVEL = 0x40,
    EXIT_END = 0xf0                         // and above: the game is over
};
enum { STARTING_ITEM = 9, STARTING_HEALTH = 5 * 8 };

#define Level_UpdateIsLast      Mode2_CycleDigit    // sets isLastLevel for the current level, returns if it is
#define Stage_PickRandom        func_0204942c       // stage = one of 0-3, not the one it was
#define Players_ClearKeepColors MM06_BlitVram
