#pragma once
// The four sprites that fly off to the upper left together (func_020688d8's states: func_020688f4 sets one
// up, func_0206897c moves it). Each has its own way of swinging around the straight path.
#include "s10.h"

struct FlyoffSprite {
    u8  pad00[0x0b];
    u8  variant;        // +0x0B  FlyoffVariant
    u8  pad0c[0x0b];
    u8  framesLeft;     // +0x17  of the swing's full turn
    u8  duration;       // +0x18  what framesLeft started at
    u8  pad19[0x19];
    s16 x;              // +0x32
    u8  pad34[2];
    s16 y;              // +0x36
    u8  pad38[0x2c];
    // Angles, 0x10000 being a full turn
    u16 pathAngle;      // +0x64  up to a quarter turn; its sine is how far along the path it is
    u16 halfTurn;       // +0x66  up to a half turn in `duration` frames
    u16 fullTurn;       // +0x68  a full turn in `duration` frames
    u16 doubleTurn;     // +0x6A  two turns; not used for the position
    u8  leaving;        // +0x6C  0 = the slow first part of the path, 1 = the rest
};

enum FlyoffVariant {
    FLYOFF_SWING_RIGHT_LEFT = 0,
    FLYOFF_CIRCLE = 1,
    FLYOFF_SWING_LEFT = 2,
    FLYOFF_SWING_RIGHT_LEFT_2 = 3
};

enum {
    FLYOFF_START_X = 0x9b,
    FLYOFF_START_Y = 0x6c,
    FLYOFF_PATH_X = -0x42000,       // where the path ends, from its start; 20.12 fixed point
    FLYOFF_PATH_Y = -0x5b000,
    FLYOFF_SWING = 0x20000,
    FLYOFF_SLOW_ANGLE = 0x1300,     // pathAngle at the end of the first part
    FLYOFF_FAST_ANGLE = 0x2d00,
    FLYOFF_END_ANGLE = 0x4000,
    FLYOFF_HALF_TURN = 0x8000
};

// Two places inside FX_SinCosTable_, 1408 and 3456 angles in. The directions at right angles to the path
// are 25 angles further on: 126 and 306 degrees.
#define gFlyoffSinCosRight data_020ca7fc
#define gFlyoffSinCosLeft  data_020cc7fc
enum { FLYOFF_SIDE_SIN = 25 * 2, FLYOFF_SIDE_COS = 25 * 2 + 1 };

#define Flyoff_Divide ((s32 (*)(s32, s32))a5_alloc)     // the runtime's signed division
