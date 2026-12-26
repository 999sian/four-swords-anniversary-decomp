// The object that drops a rupee every time it's hit, until its time runs out (EntC_* in g_206b068.cpp).
#pragma once
#include "item_pickup.h"

// EntCActor::variant here
enum {
    RUPEE_PROP_EMPTY = 0,
    RUPEE_PROP_FULL = 1
};

// Its time starts with the first hit; the longer it has run, the better the rupees (EntCActor::elapsedTicks).
enum {
    RUPEE_PROP_5_TICKS = 5 * 60,
    RUPEE_PROP_20_TICKS = 8 * 60,
    RUPEE_PROP_100_TICKS = 15 * 60
};

enum {
    HIT_STATUS_HIT = 0x80,              // EntCActor::hitStatus
    MOVE_DIR_MASK = 0x1f,               // directions are 1/32 turns
    MOVE_DIR_LAUNCH = 0x80,             // EntCActor::moveDir of a pickup: it flies out that way
    RUPEE_PROP_FLASH = 0xfc,
    RUPEE_PROP_MAX_ENTITIES = 0x70,     // it drops nothing while the entity pool is this full
    PLAYER_READING = 0x1000,            // gPlayerStatus: the player has a message box open
    SFX_RUPEE_PROP_HIT = 0x8c
};

#define gPlayerStatus         data_0212c584     // per player: PLAYER_READING and the held buttons
#define gRecoilDirOffsets     data_02115d38     // 0, 0, 1, -1, 2, -2, 3, -3
#define gPrimaryEntCount      data_0212c4f4
#define Ent_CopyPosition      Ent_RecalcBox     // (from, to)
#define Actor_SpawnObject     F_02076858        // (type, subtype, param)
