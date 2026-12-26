#pragma once
// Names for the floor switch (Actor_BigStep to Actor_BigProbe in s08_c3.cpp): a player standing on it, or an object
// whose tile lies on it, holds it down.

// Act::f0B: what happens once nothing holds it down. Other values are how many frames it takes to come back up.
enum { SWITCH_STAYS_DOWN = 0, SWITCH_COMES_UP = 1 };

// Act::f14
enum { SWITCH_STATE_UP = 1, SWITCH_STATE_DOWN = 2, SWITCH_STATE_RELEASED = 3 };

// The switch's tiles
enum { TILE_SWITCH_UP = 0x148, TILE_SWITCH_DOWN = 0x149, TILE_SWITCH_DOWN_FOR_GOOD = 0x14b };

enum {
    SWITCH_NO_OBJECT = 0xffff,      // Act::f78, the tile of the object lying on it
    PLAYER_NOT_ON_FLOOR = 0x90,     // the bits of a player's flags at +0x36 that keep them from pressing it
    SFX_SWITCH_DOWN = 0x12
};

// The flags at +0x36 of the 0x94-byte player records, by halfword offset
#define PLAYER_FLAGS(flags, player) ((flags)[0x1b + (player) * 0x4a])

#define gRoomSwitches       g_02134954      // by room (Act::f52), a bit per switch
#define gSwitchMasks        g_020cf9b8      // 1 << switch
#define Ent_PlaySfxAt       f2085f98
#define Map_SetTile         f2021c28        // (tile, cell, layer): with its picture
#define Map_StoreTile       ((void (*)(u16, u16, u16))f208366c)     // (tile, cell, layer): only the number
#define Map_StoreTileAttr   f208365c        // (attribute, cell, layer)
#define Actor_Free          f204be88
