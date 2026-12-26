#pragma once
// What the map screen (src/state/c2_Screen6.cpp) shows: rebuilt every frame by Screen6_ReadGameState
// (src/carve/g_020a2380.cpp), except for the ping timers, which it only starts.
struct MapScreenState {
    int titleIndex;       // +0x00  picks the tiles at the bottom left
    int subtitleIndex;    // +0x04  picks the tiles next to them
    int seconds;          // +0x08  the time
    int levels[3];        // +0x0C  0..2 each, from the player record's bits at +0x3E
    int rupeeShards;      // +0x18  0..4
    int localPlayer;      // +0x1C  this console's player
    int pingTimer[4];     // +0x20  per player, frames since the ping, -1 = none
    int pos[4][2];        // +0x30  per player, x and y on the map in pixels
    int isPlaying[4];     // +0x50  per player
    int placeX;           // +0x60  the other marker, both 0 = none
    int placeY;           // +0x64
};
