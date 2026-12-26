// What a defeated boss leaves behind (s08_actor.cpp): Ms_TickU picks the rupee tier from the time the stage took,
// func_02058fc0 throws the rupees and then places the rest.
#pragma once

#include "../carve/item_pickup.h"

// An MsAct, as the boss's death and the things it spawns use it.
struct BossDeath {
    unsigned char   pad00[0x0a];
    unsigned char   variant;        // +0x0a  of the boss that died
    unsigned char   pad0b;
    int             speed;          // +0x0c  8.8 pixels a frame
    int             velZ;           // +0x10
    unsigned char   pad14[3];
    unsigned char   wavesLeft;      // +0x17  one wave of rupees a frame
    unsigned char   pad18[0x13];
    unsigned char   direction;      // +0x2b  1/32 turns clockwise from up
    unsigned char   pad2c[6];
    short           x;              // +0x32
    short           pad34;
    short           y;              // +0x36
    unsigned char   pad38[0x18];
    unsigned short  colFlags;       // +0x50
    unsigned char   pad52[0x2a];
    unsigned char   rupeeTier;      // +0x7c  0..3, the faster the stage the better
};

struct BossRewardPos { unsigned short x, y; };

enum {
    BOSS_RUPEES_PER_WAVE = 8,
    BOSS_RUPEE_SPEED = 0x60,
    BOSS_HEART_ITEMS = 4,
    BOSS_REWARD_COL_FLAGS = 0x4000,
    DIRECTION_MASK = 0x1f,
    DIRECTION_FLAG_80 = 0x80,
    ROOM_FLAG_BOSS_DEFEATED = 1     // in g_msTable[0]
};

// BossDeath::variant of the bosses that leave something else
enum { BOSS_VARIANT_0F = 0x0f, BOSS_VARIANT_2C = 0x2c };

// Actor types a boss leaves
enum {
    ACTOR_PICKUP = 0,               // variant: ItemPickup
    ACTOR_BOSS_REWARD = 4,
    ACTOR_BOSS_REWARD_0F = 0x66,    // in its place for BOSS_VARIANT_0F
    ACTOR_BOSS_2C_EXTRA = 0x67
};

#define gBossRupeeItems         data_020d88c4   // [rupeeTier][wave & 1][BOSS_RUPEES_PER_WAVE], ItemPickup
#define gBossRewardPositions    data_020d8884   // a BossRewardPos per stage
#define gBossRupeeVelZ          data_021154f0   // 4 to choose from
#define gCurrentStage           (((volatile unsigned char*)g_0212c7c8)[1])
#define Ent_CopyPosition(from, to) (((void (*)(BossDeath*, BossDeath*))Ent_RecalcBox)(from, to))
