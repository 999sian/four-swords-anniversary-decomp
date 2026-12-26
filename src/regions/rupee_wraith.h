// The Rupee Wraith: the ghost that follows a player and drains their rupees. Used by a16.cpp.
#pragma once

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct WraithSprite {
    u32 visible : 2;
    u32 b2 : 30;
};

// Act (a16.cpp) as the wraith and the sparkles it leaves behind use it.
struct RupeeWraith {
    u8  pad00[0x0a];
    u8  part;               // +0x0a  0: the wraith, else a sparkle of its trail
    u8  player;             // +0x0b  the player it's after
    s32 speed;              // +0x0c  8.8 pixels a frame
    s32 f10;
    u8  state;              // +0x14  WRAITH_*
    u8  pad15[2];
    u8  timer;              // +0x17
    u8  pad18[4];
    WraithSprite sprite;    // +0x1c
    u8  pad20;
    u8  frame;              // +0x21  sparkle: animation frame
    u8  pad22[9];
    u8  direction;          // +0x2b  1/32 turns clockwise from up
    u8  pad2c[4];
    s32 x;                  // +0x30  16.16
    s32 y;                  // +0x34
    s32 z;                  // +0x38
    u8  collisionFlags;     // +0x3c
    u8  iframes;            // +0x3d
    u8  pad3e[0x12];
    u16 layer;              // +0x50  map layer
    u8  pad52[0x0a];
    u16 f5c;                // +0x5c
    u8  pad5e[6];
    u16 stateTimer;         // +0x64
    u8  pad66[2];
    s32 framesLeft;         // +0x68
    s32 drainTimer;         // +0x6c  frames to the next drain
};

// Index into the state table data_020d8c24.
enum {
    WRAITH_ENTER,
    WRAITH_DESCEND,
    WRAITH_CHASE,
    WRAITH_HAUNT,
    WRAITH_SWITCH_PLAYER,   // waits, then chases again
    WRAITH_LEAVE
};

enum {
    WRAITH_HAUNT_SPEED = 0x180,
    WRAITH_FIRST_DRAIN = 90,        // frames
    WRAITH_TOUCH_RANGE = 8,         // pixels
    WRAITH_COLLISION = 0x99,
    SPARKLE_FRAMES = 5,
    SFX_WRAITH_TOUCH = 0x28
};

// The players' 0x94-byte records start at En_table; the other tables are fields of the same records, reached
// with the byte offset of the player's record.
enum {
    PLAYER_RECORD_SIZE = 0x94,
    PLAYER_STATE_NORMAL = 1,        // the player actor's state
    PLAYER_FLAG_10 = 0x10,
    PLAYER_ACTION_WRAITH = 0xe,     // what the player does when the wraith touches them
    PLAYER_ANIM_WRAITH = 0xae,
    PLAYER_WRAITH_FRAMES = 0x78,
    PLAYER_WRAITH_IFRAMES = 0x7f
};
#define PLAYER_ACTOR_AT(offset)       (*(RupeeWraith**)((u8*)En_fxTable + (offset)))     // +0x28
#define PLAYER_ACTOR(player)          PLAYER_ACTOR_AT((s16)(player) * (s16)PLAYER_RECORD_SIZE)
#define PLAYER_SWITCH_BIT(player)     (((ActB7*)((u8*)En_table + (player) * PLAYER_RECORD_SIZE))[0x8b].b7)
#define PLAYER_ACTION(offset)         (((u8*)En_dirtyByte)[offset])                      // +0x0c
#define PLAYER_KIND(offset)           (g_objkind_0212ced6[offset])                       // +0x26
#define PLAYER_FLAGS(offset)          (((u16*)((u8*)En_flags + (offset)))[0])            // +0x36
#define PLAYER_ACTION_ANIM(offset)    (((u8*)En_slotA)[offset])                          // +0x38
#define PLAYER_ACTION_ARG(offset)     (((u8*)En_slotB)[offset])                          // +0x39
#define PLAYER_ACTION_FRAMES(offset)  (data_0212ceea[offset])                            // +0x3a

#define Wraith_SpawnSparkle   f205d8e4
#define Ent_MoveByAngle       func_0204fd40
#define Ent_DirectionTo       ((u8 (*)(RupeeWraith*, RupeeWraith*))F_02086078)
#define Ent_IsWithin          ((s32 (*)(RupeeWraith*, RupeeWraith*, s32, s32))L_02085a88)  // (a, b, x range, y range)
#define Game_IsWireless       ((s32 (*)(void))_Z11Game_IsBusyv)
#define Sound_Play            ((void (*)(s32))a5_sound)
