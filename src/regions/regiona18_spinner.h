// The actor that keeps turning in quarter turns and takes the players who hold on to it around with it
// (Actor_EnterSpin and Actor_ScanParty in regiona18.cpp).
#pragma once
#include "regiona18.h"

// Angles are in 1/32 turns clockwise from up, like MoveDir. A quarter turn is four animation steps.
enum {
    SPINNER_REACH = 16,             // pixels from the spinner to a player who can hold it, on each axis
    SPINNER_STEP_ANGLE = 2,
    SPINNER_STEP_IN_QUARTER = 3,    // SPINNER_STEP: 0 in these bits while it rests between two quarter turns
    ANGLE_HALF_TURN = 0x10,
    ANGLE_SIDE_MASK = 0x18,         // up, right, down or left
    ANGLE_STEP_MASK = 0x1e,
    TILE_SOLID = 0xf,
    ACTOR_MIRRORED = 4,             // Actor::flags: the sprite is flipped, for facing left
    PLAYER_PULL_FLAG_40 = 0x40,     // the player record's +0x0f
    PLAYER_RECORD_SIZE = 0x94
};

// The spinner's fields, as an Actor
#define SPINNER_STEP(a)         ((a)->w28[1])   // of the animation, set by its current frame
#define SPINNER_OLD_STEP(a)     ((a)->w7c[0])   // the step in the last frame
#define SPINNER_ANGLES(a)       ((a)->w78)      // by player: where around the spinner they are
#define SPINNER_HOLDERS(a)      ((a)->a7d)      // one bit per player holding on

#define ACTOR_FACING(a)         ((a)->w28[2])   // MoveOctant
#define ACTOR_PLAYER(a)         ((a)->a0a)      // the player a player's actor belongs to

#define gPlayerBits             ((u32*)g_entSlots)      // 1 << player
#define gSpinnerOffsets         ((s8*)&g_off32)         // x, y for every 2/32 turn: a circle of 14 pixels
#define gPlayerPullFlags        data_0212cebf           // in steps of PLAYER_RECORD_SIZE

#define Actor_AngleTo           ((u32 (*)(Actor*, Actor*))Ent_InheritDir)   // (from, to)
#define Map_GetTileKindAt       SDK_02083d30                                // (x, y, layer)
