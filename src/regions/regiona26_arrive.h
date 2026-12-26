// The start of the stage select screen (func_0202abfc in regiona26_b.cpp): the players walk in from below.
#pragma once
#include "regiona26_choose.h"

// Steps (data_0212c4dc)
enum {
    STAGE_ARRIVE_SPAWN = 0,
    STAGE_ARRIVE_WALK = 1,
    STAGE_ARRIVE_WAIT = 2
};

// What the main mode does next (g_mode500, an index into data_020f25f0)
enum {
    STAGE_SELECT_MODE_INTRO = 3,    // func_0202adc8, leads to the next one
    STAGE_SELECT_MODE_CHOOSE = 4,   // func_0202af70
    STAGE_SELECT_MODE_CHOSEN = 5    // func_0202b18c
};

enum {
    ARRIVE_FRAMES = 0x40,           // how long the players walk
    ARRIVE_DIR_UP = 0,
    ARRIVE_FACING_UP = 0
};

// A player's figure, as far as it's set up here
struct ArrivingPlayerFlags { u32 display : 2; u32 unk2 : 4; u32 unk6 : 2; u32 unk8 : 6; u32 unk14 : 2; u32 unk16 : 14; u32 unk30 : 2; };
struct ArrivingPlayerFlags5E { u8 unk0 : 2; u8 unk2 : 2; u8 unk4 : 4; };
struct ArrivingPlayer {
    u8  pad00[0x1c];
    ArrivingPlayerFlags flags;      // +0x1C
    u8  graphicsSlot;       // +0x20  0x20 apart for each player
    u8  pad21[9];
    u8  facing;             // +0x2A
    u8  pad2b[3];
    u8  unk2e;              // +0x2E
    u8  pad2f[3];
    s16 x;                  // +0x32
    u8  pad34[2];
    s16 y;                  // +0x36
    u8  pad38[0x26];
    ArrivingPlayerFlags5E flags5e;  // +0x5E
};

#define gPlayerCount                data_0212c7c8[0]
#define gStageSelectMode            g_mode500
#define gArrivePositions            data_020f260c   // x, y of every player, for games of 2, then 3, then 4

#define Arrive_PositionOf(table, player)    ((s16*)func_0202abb8((u8*)(table), player))     // by the player count
#define PlayerFigure_Spawn(player)          ((ArrivingPlayer*)En_spawnKind86(player))
#define Player_Walk                         En_setKindFlags     // (player, frames, direction)
