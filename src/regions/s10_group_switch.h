#pragma once
// The floor switch that several players have to stand on together (func_02068e18 sets it up, func_02068f58 is
// it waiting, func_02069030 is it held down). It sinks a little with every player on it.
#include "s10.h"

struct GroupSwitch {
    u8 pad00[0x0b];
    u8 playersNeeded;       // +0x0B  minus 2
    u8 pad0c[0x1e];
    u8 level;               // +0x2A  how far it is down: the players on it, or 4 once it is pressed
};

// What the switch reads of an actor
struct GroupSwitchActor {
    u8 pad00[8];
    u8 kind;                // +0x08  ACTOR_KIND_PLAYER
    u8 pad09;
    u8 player;              // +0x0A  of a player's actor: 0-3
    u8 pad0b[0x4d];
    GroupSwitchActor* target;       // +0x58  of a carry object: the actor being carried
    u8 pad5c[0x10];
    GroupSwitchActor* carry;        // +0x6C  of a player's actor: its carry object, or null
};

// What it uses of a player's record in En_table
struct GroupSwitchPlayer {
    u8 pad00[0x28];
    GroupSwitchActor* actor;        // +0x28
    u8 pad2c[0x0a];
    u16 flags;              // +0x36
    u8 pad38[7];
    s8 height;              // +0x3F  moves the player's picture along with the switch
};

enum {
    ACTOR_KIND_PLAYER = 1,
    PLAYER_RECORD_SIZE = 0x94,
    PLAYER_NOT_ON_FLOOR = 0x90      // the bits of a player's flags that keep them from weighing it down
};

// Names for what the game's symbols only know by address.
#define GroupSwitch_CountPlayers    func_020690a0
#define gGroupSwitchHeights         data_020da6f8       // by GroupSwitch::level
#define gPlayerMasks                g_entSlots          // 1 << player
#define Actor_PlayersOn             ((u8 (*)(void*))func_02084110)  // a bit for each player touching the actor
#define CountBits                   ((u8 (*)(u32))Rand_Spread)
