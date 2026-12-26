#pragma once
// The blower on a wall (actor type of s10_g5.cpp's func_0206c8b0 to func_0206cb84): while it runs, its wind pushes
// the players in front of it away, as far as the first wall.
#include "s10.h"

struct Blower {
    u8    pad00[0x0a];
    u8    side;             // +0x0a  BLOW_*
    u8    pad0b;
    u32   windSpeed;        // +0x0c  1/256 pixels a frame
    u8    pad10[4];
    u8    state;            // +0x14
    u8    pad15[0x16];
    u8    windAngle;        // +0x2b  in 1/32 turns clockwise from up
    u8    pad2c[0x24];
    u16   layers;           // +0x50  bits 14-15: the floors it is on
    u8    pad52[0x21];
    u8    windTiles;        // +0x73  how far the wind goes, in tiles
    u8*   tile;             // +0x74  where the blower is on the floor's map of tile types
    union {                 // +0x78  where the wind starts: its corner in line with the blower, in pixels
        struct { s16 windX, windY; };
        struct { u16 windXU, windYU; };
    };
    u16   windWidth;        // +0x7c
    u16   windHeight;       // +0x7e
};
enum { BLOW_DOWN = 0, BLOW_LEFT = 1, BLOW_UP = 2, BLOW_RIGHT = 3 };

struct BlownActor {
    u8    pad00[0x32];
    s16   x;                // +0x32
    u8    pad34[2];
    s16   y;                // +0x36
    u8    pad38[0x18];
    u16   layers;           // +0x50
};
struct BlownPlayer {        // En_table
    u8    pad00[0x28];
    void* actor;            // +0x28
    u8    pad2c[0x68];
};
#define gBlownPlayers           ((BlownPlayer*)En_table)

#define Blower_MeasureWind      func_0206cb84       // sets windTiles, and windWidth or windHeight
#define Blower_PushPlayer       s10g6_hit           // (blower, &actor, wind's left, wind's top)
