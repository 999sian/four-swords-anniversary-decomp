#pragma once
// The two handles a boss of the 0x02030A14 family puts out, one on each side: a player grabs one and pulls it
// away from the boss (a13_p1.cpp). Include after a13_actor.h.
struct PullHandle {
    u8     pad00[0xb];
    u8     player;          // +0x0b  who pulls it
    u8     pad0c[8];
    u8     state;           // +0x14  index into data_020d101c
    u8     f15;             // +0x15  5 while a player holds it
    u8     f16;
    u8     timer;           // +0x17
    u8     sfxTimer;        // +0x18
    u8     pad19[0x17];
    AU30   x;               // +0x30
    AU34   y;               // +0x34
    u8     pad38[0x1c];
    Actor* boss;            // +0x54
    u8     pad58[0x18];
    u16    restX;           // +0x70  where the pull started
    u8     pulled;          // +0x72  how far out it is, in pixels
    u8     pulledSeen;      // +0x73  the part of it already taken from the chain
    u8     grabbed;         // +0x74
    u8     side;            // +0x75  HANDLE_LEFT or HANDLE_RIGHT
    u8     sideBit;         // +0x76  its bit in the chain's f6e
    u8     tugFrames;       // +0x77
    u8     pad78[4];
    Actor* chain;           // +0x7c  shared by both handles; f6e has the sides pulled out
};

enum { HANDLE_LEFT = 0, HANDLE_RIGHT = 1 };
enum {
    HANDLE_STATE_GRABBED = 2,
    HANDLE_STATE_BACK = 3,                  // let go: it moves back in
    HANDLE_STATE_OUT = 4                    // it blinks for HANDLE_OUT_FRAMES
};
enum { HANDLE_HELD = 5 };                   // f15
enum { GRAB_NONE = 0, GRAB_HELD = 1, GRAB_PULLED = 2 };     // grabbed
enum { BOSS_TILE_PULLED = 0x1c, SFX_BOSS_PULLED = 0xa4 };   // when a pull starts
// Where a player holding a handle stands, x and y from it, by facing (0, 2, 4, 6: up, right, down, left)
#define sGrabOffsets          data_020d0f0a
#define Handle_CheckHolder    Sprite_ResetAnimState     // f15 = 6, letting go, if g_0212c5bc[0x12] is set or the player's record has 0 at +5
enum {
    HANDLE_PULL_LENGTH = 48,                // pixels
    HANDLE_TUG_FRAMES = 15,                 // pushing on at the end, to get it out
    HANDLE_OUT_FRAMES = 60,
    HANDLE_WAIT_FRAMES = 1200,
    HANDLE_SFX_FRAMES = 8
};
enum { HANDLE_BOTH_SIDES = 0xc0 };          // the chain's f6e
enum { BOSS_STATE_BOTH_HANDLES = 6 };       // the boss's f14: both handles have to come out together
enum { PLAYER_PULL_SPEED = 0x40 };          // 1/256 pixels a frame
enum { SFX_HANDLE_OUT = 0x12, SFX_HANDLE_DRAG = 0x8b };
enum { PLAYER_STRIDE = 0x94 };

// By side
#define sHandlePullAngles     data_020d0eb8     // in 1/32 turns clockwise from up: left, right
#define sHandlePullKeys       data_020d0ebe     // D-pad left, right
#define sHandleOutOffsetX     data_020d0ebc
#define sHandleDropOffsetX    data_020d0ec0
#define gHandleWaitFrames     g_021348b8        // frames a finished pull still counts, for the other side
#define gHandlePulledOnce     (*(u32*)&g_021348b4)      // picks the hint the boss shows

#define sHandleDropKinds      data_020d0f02
#define Player_status         g_0212c584        // per player: the held buttons
#define Actor_Spawn           F_02076858        // (class, kind, variant)
#define Actor_MoveByAngle     Func_020852f8     // (actor, 1/256 pixels, angle in 1/32 turns)
#define Handle_UpdatePulled   F_020340a8
#define Actor_PlaceAtOffset   ((void (*)(Actor*, Actor*, s32, s32))func_02050390)    // (from, actor, dx, dy)
