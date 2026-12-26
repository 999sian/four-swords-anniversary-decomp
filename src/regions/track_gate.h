// Object 0x54: a gate in a wall that the riders' object (En_blit, on its track) opens in front of it and
// closes behind it. Its variant is GateWall, plus GATE_CLOSING.
#ifndef TRACK_GATE_H
#define TRACK_GATE_H

enum GateWall { GATE_WALL_UP, GATE_WALL_RIGHT, GATE_WALL_DOWN, GATE_WALL_LEFT };
enum { GATE_WALL_MASK = 3, GATE_CLOSING = 4 };

#define GATE_VARIANT(a) ((a)[0xa])

// Bits of a tile write (and of an actor's +0x50): which of the room's two layers.
enum { MAP_LAYER_1 = 0x4000, MAP_LAYER_2 = 0x8000 };

enum { MAP_ROW = 0x40 };   // cells per row of the room's map

// The room's position in the actors' coordinates.
#define ROOM_ORIGIN_X (*(u16*)(data_0212c648 + 0x18))
#define ROOM_ORIGIN_Y (*(u16*)(data_0212c648 + 0x1a))

// The map cell (16x16 pixels) an actor stands on.
#define ACTOR_MAP_CELL(a) \
    (((*(s16*)((a) + 0x32) - ROOM_ORIGIN_X) >> 4) | (((*(s16*)((a) + 0x36) - ROOM_ORIGIN_Y) >> 4) << 6))

#define Map_SetTile func_02021c28   // (tile, cell, layer)

#endif
