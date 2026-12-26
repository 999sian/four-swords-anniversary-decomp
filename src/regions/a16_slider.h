#pragma once
// Names for the object that slides away when it's hit (Actor_TickP to Actor_TickS in a16.cpp), until it runs into
// a tile that waits for it.

// Act::f2C: which walls the object touches, three bits a side
enum {
    WALL_ABOVE = 0x000e,
    WALL_BELOW = 0x00e0,
    WALL_LEFT  = 0x0e00,
    WALL_RIGHT = 0xe000
};

// Angles, 256 to the turn, clockwise from up
enum { ANGLE_UP = 0, ANGLE_RIGHT = 0x40, ANGLE_DOWN = 0x80, ANGLE_LEFT = 0xc0 };

enum {
    TILE_AWAITS_HIT = 0x4000,       // set by the object standing there, which polls the tile...
    TILE_HIT        = 0x4008,       // ...for this
    SLIDER_NO_SWITCH = 0xff,        // Act::f0B: it sets none of the room's switches
    HALF_TILE_SHIFT = 11            // sine (8 bits of fraction) << this = 8 pixels in 16.16
};

#define gSineTable          data_020d7e58       // s16[320]; the cosine is a quarter turn further on
#define gRoomSwitches       g_02134954          // by room (Act::f52), a bit per switch
#define gSwitchMasks        g_020CF9B8          // 1 << switch
#define ACT_X_FIXED(actor)  (*(s32*)&(actor)->f30)      // 16.16
#define ACT_Y_FIXED(actor)  (*(s32*)&(actor)->f34)
#define Map_GetTile         ((u32 (*)(u16, u16))MapTileAt2)             // (cell, layer)
#define Map_SetTile         ((void (*)(u16, u16, u16))A6_TileStore16)   // (tile, cell, layer)
