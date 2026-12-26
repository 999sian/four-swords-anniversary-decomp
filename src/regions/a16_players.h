#pragma once
// The player records and the game state with their whole types, as Actor_TickW (a16.cpp) uses them. Declared this
// way the compiler addresses a member as symbol + offset, as the ROM's literal pool does.
struct Act;
struct WraithPlayer {                   // 0x0212ceb0, by player
    unsigned char  pad00[0x28];
    Act*           actor;               // +0x28
    unsigned char  pad2c[0x10];
    unsigned char  disabled;            // +0x3c
    unsigned char  pad3d[0x4e];
    unsigned char  f8b_0 : 7;           // +0x8b
    unsigned char  switchPlayer : 1;
    unsigned char  pad8c[8];
};
struct WraithGame {                     // 0x0212c7c8
    unsigned char  playerCount;
    unsigned char  pad01[11];
    unsigned int   rupees[4];           // +0x0c
    unsigned char  pad1c[0x52];
    unsigned char  mode;                // +0x6e
};
namespace wraith {
extern "C" WraithPlayer En_table[4];
extern "C" WraithGame   g_0212C7C8;
}
