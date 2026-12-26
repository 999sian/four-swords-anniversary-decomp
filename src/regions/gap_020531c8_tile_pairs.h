#pragma once
// Names for the pairs of map tiles W3F1_PlaceRandomTilePairs puts along the sides of a room.

// Where the two tiles of a pair go, in pixels from the room's origin
struct TilePairSpot {
    unsigned short outerX, outerY;  // the tile nearer the room's edge
    unsigned short innerX, innerY;  // the one 0x30 pixels further in
};

// Tiles of a pair, named by which of the two they are on the screen
enum {
    PAIR_TILE_LOWER = 0x46e,
    PAIR_TILE_UPPER = 0x477,
    PAIR_TILE_RIGHT = 0x485,
    PAIR_TILE_LEFT = 0x490
};

// Three spots on each side of the room, in w3_data_09.cpp: u16[4] each, laid out as TilePairSpot
#define gPairSpotLeftUpper      data_02109484
#define gPairSpotLeftMiddle     data_0210948c
#define gPairSpotLeftLower      data_02109494
#define gPairSpotRightUpper     data_0210949c
#define gPairSpotRightMiddle    data_021094a4
#define gPairSpotRightLower     data_021094ac
#define gPairSpotTopLeft        data_021094b4
#define gPairSpotTopMiddle      data_021094bc
#define gPairSpotTopRight       data_021094c4
#define gPairSpotBottomLeft     data_021094cc
#define gPairSpotBottomMiddle   data_021094d4
#define gPairSpotBottomRight    data_021094dc
