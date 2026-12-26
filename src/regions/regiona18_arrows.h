// The arrows at the screen's edge that point to the players outside it (regiona18.cpp): one actor that sorts
// the players by side (Ctx_UpdateZones) and an arrow per player that reads the result (Actor_WalkUpdate).
#pragma once
#include "regiona18.h"
#include "s08_local_marker.h"

enum {
    SCREEN_WIDTH = 256,
    SCREEN_HEIGHT = 192,
    ARROW_MARGIN = 16,          // a player this far outside the screen gets an arrow
    ARROW_NONE = 0xff,          // PlayerArrows::side of a player on the screen
    ARROW_SIDES = 8,
    MAX_PLAYERS = 4
};

// The actor that sorts the players, as an Actor.
struct PlayerArrows {
    u8  pad00[0x32];
    s16 x;                      // +0x32
    u8  pad34[2];
    s16 y;                      // +0x36
    u8  pad38[0x30];
    u8  side[MAX_PLAYERS];      // +0x68  MoveOctant from the screen to each player, or ARROW_NONE
    u8  sideCount[ARROW_SIDES]; // +0x6c  how many players are on each side
    u8  pad74[4];
    u8  sideOrder[MAX_PLAYERS]; // +0x78  each player's place among those on its side
};

// 0x0212ceb0
struct PlayerRecord {
    u8     pad00[0x28];
    Actor* actor;               // +0x28
    u8     pad2c[0x68];
};
#define gPlayers         ((PlayerRecord*)En_table)
#define gPlayerCount     data_0212c7c8.live
#define gMarkerFlags     data_0212c7c8.counter2     // LOCAL_MARKER_*
#define gCameraX         g_0212c648.hw              // the stage position of the screen's top left corner
#define gCameraY         g_0212c648.hh
#define gLocalPlayer     g_0212c504
#define gKeysPressed     data_0212c58c              // by player

enum { KEY_SELECT = 4 };

// More of the stage's LOCAL_MARKER_* flags: a request to hide it counts for the next frame only.
enum {
    LOCAL_MARKER_HIDE_NEXT = 4,
    LOCAL_MARKER_HIDE_MASK = LOCAL_MARKER_HIDE_NEXT | LOCAL_MARKER_HIDDEN
};

// The session's player in control is byte 0, its requests to show the local marker are byte 7:
// SESSION_MARKER_SHOW, or SESSION_MARKER_RESTART for when it's turned off.
#define SESSION_BYTES        (((u8* (*)(void))WmManager_instance)())
#define SESSION_MARKER_SHOW  1

enum {
    ACTOR_KIND_LOCAL_MARKER = 0x2e,
    MARKER_STAYS = 0,
    MARKER_TIME = 255           // frames
};
#define LocalMarker_Show(time)  Func_02076898(ACTOR_KIND_LOCAL_MARKER, 0, time)
