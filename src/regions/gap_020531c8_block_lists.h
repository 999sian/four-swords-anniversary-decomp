#pragma once
// Names for the block lists the room setup hooks of gap_020531c8.cpp choose from.
// A list is pairs of bytes, x and y in tiles (y | 0x80: on the second map layer), up to an 0xff.
// BlitTileList puts a small block (tile 0x136) on each of them.

// Three blocks on top of each other, y = 22 to 24
#define gBlockColumnLeft            data_021119e3       // at x = 10
#define gBlockColumnRight           data_021119dc       // at x = 18
