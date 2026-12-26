// Where the players stand side by side in the scene Step7_Enter (s11_c5.cpp) starts: func_02076620 in s11_c6.cpp.
#pragma once

enum {
    LINEUP_CENTER_X = 0x1f8,
    LINEUP_Y = 0x1c8,
    LINEUP_SPACING = 36,            // between two players
    FACING_UP = 0                   // Rec +0x2a; 2 = right, 4 = down, 6 = left
};

#define gPlayerCount            data_0212c7c8
#define PLAYER_ACTOR(player)    SLOT(player)

// Puts a player in the line, `offset` pixels right of its centre, facing up.
#define PLACE_IN_LINE(player, offset) \
    F32(PLAYER_ACTOR(player)) = LINEUP_CENTER_X + (offset); \
    F36(PLAYER_ACTOR(player)) = LINEUP_Y; \
    F3A(PLAYER_ACTOR(player)) = 0; \
    PLAYER_ACTOR(player)->f28.v.f2A = FACING_UP
