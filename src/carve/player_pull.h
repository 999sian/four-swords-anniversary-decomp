#pragma once
// What Layout_ResolveHits (g_02045b74.cpp) uses: players on two opposite sides of an actor, facing it, cancel
// each other out; the others pull it towards them.

struct PullActor {
    unsigned char  pad00[0x2a];
    unsigned char  facing;          // +0x2a  0 = up, 2 = right, 4 = down, 6 = left
    unsigned char  pad2b[7];
    short          x;               // +0x32
    unsigned char  pad34[2];
    short          y;               // +0x36
    unsigned char  pad38[0x18];
    unsigned short layers;          // +0x50  bits 14-15: the floors it is on
};
struct PullPlayer {                 // En_table
    unsigned char  pad00[0x0f];
    unsigned char  pullFlags;       // +0x0f
    unsigned char  pad10[0x18];
    PullActor*     actor;           // +0x28
    unsigned char  pad2c[0x68];
};
#define gPullPlayers            ((PullPlayer*)En_table)
#define gPlayerCount            (g_0212c7c8[0])

enum {
    PULL_FLAGS_IGNORED = 0xd2,      // the player pulls if any other bit of pullFlags is set
    PULL_REACH = 12,                // pixels off the actor's row or column, to either side
    PULL_SIDE_SPEED = 0x80,         // 1/256 pixels
    PULL_NONE = 0xff
};

// Angles are in 1/32 turns clockwise from up
enum { ANGLE_QUARTER = 8, ANGLE_HALF = 16, ANGLE_MASK = 0x1f };
#define ANGLE_TO_SIDE(angle)            (((angle) + 4) & 0x18)      // the nearest of up, right, down and left
#define ANGLE_TO_OPPOSITE_SIDE(angle)   (((angle) + 0x14) & 0x18)
#define SIDE_TO_FACING(side)            ((side) >> 2)               // PullActor::facing

#define Actor_MoveByAngle       Func_020852f8       // (actor, 1/256 pixels, angle)
#define Actor_AngleTo           Ent_InheritDir      // (from, to)
