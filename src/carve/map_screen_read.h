#pragma once
// Names for what Screen6_ReadGameState (g_020a2380.cpp) reads to fill in the map screen.
#include "../state/map_screen_state.h"

struct MapStage {                       // g_0212c7c8
    unsigned char  playerCount;         // +0x00
    unsigned char  pad01[2];
    unsigned char  variant;             // +0x03
    unsigned char  level;               // +0x04
    unsigned char  pad05[2];
    unsigned char  area;                // +0x07
    unsigned char  pad08[0x14];
    unsigned int   timer;               // +0x1c  frames
    unsigned char  pad20[0x48];
    unsigned char  rupeeShards[4];      // +0x68  per player
    unsigned char  pad6c[0x14];
    short          placeX;              // +0x80  the map screen's place marker, both 0 = none
    short          placeY;              // +0x82
};
struct MapPlayerActor {
    unsigned char  pad00[0x32];
    short          x;                   // +0x32
    short          pad34;
    short          y;                   // +0x36
};
struct MapPlayer {                      // En_table
    unsigned char   pad00[0x28];
    MapPlayerActor* actor;              // +0x28
    unsigned char   pad2c[0x12];
    unsigned char   swordLevel : 2;     // +0x3e
    unsigned char   defenseLevel : 2;
    unsigned char   upgradeC : 2;       // see ITEM_UPGRADE_C
    unsigned char   pad3f[0x55];
};

#define Hud_HasPlayerPinged     func_0209eb58       // (hud, player): is its counter at +0x160 at frame 1?

#define gStage                  (*(MapStage*)&g_0212c7c8)
#define gPlayers                ((MapPlayer*)En_table)
#define gCurrentPlayer          (*(MapPlayer**)&g_0212c53c)     // this console's player's record
#define gLocalPlayer            g_0212c504          // in a wireless game
#define gRupeeShards            g_0212c830          // gStage.rupeeShards
#define gAreaTitles             data_020de6c4       // by area: index of its title on the map screen

enum {
    CONTEXT_HUD = 0x1f8,        // offset of the Cls_0211c6e0 object in the global context
    MAP_SCREEN_PLAYERS = 4,
    FRAMES_PER_SECOND = 60,
    AREA_OF_VARIANTS = 2        // whose title is shown when the stage's variant isn't 0
};

// The map shows an area of 1008 pixels in 144
#define TO_MAP_PIXELS(position) ((position) * 144 / 1008)
