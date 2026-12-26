// Cutscene party lineup (func_020608cc in regiona25c.cpp): places the 2-4 active
// players in a centered horizontal row south of the arena center (0x1f8, 0x1f8)
// on the ground, facing up before they walk north.
#pragma once

enum {
    CUTSCENE_CENTER_X    = 0x1f8,   // horizontal center of the arena (px)
    CUTSCENE_PARTY_Y     = 0x278,   // starting row before players walk north (px)
    CUTSCENE_PARTY_Z     = 0,       // ground height (px)
    CUTSCENE_ROW_SPACING = 0x10,    // 16 px step between adjacent players
    PLAYER_FACING_UP     = 0        // PartyActor::facing; 0 = up, 2 = right, 4 = down, 6 = left
};

// Player actor fields written by func_020608cc (same layout as Slot in regiona25c.h).
struct PartyActor {
    u8   pad00[0x2a];
    u8   facing;            // +0x2a  0 = up, 2 = right, 4 = down, 6 = left
    u8   moveDir;           // +0x2b
    u8   pad2c[4];
    u32  xFixed;            // +0x30  16.16 fixed-point world X
    u32  yFixed;            // +0x34  16.16 fixed-point world Y
    u32  zFixed;            // +0x38  16.16 fixed-point world Z
};

// 16.16 fixed-point world coordinate (pixel coordinate in the high halfword).
#define FIXED16(px) ((u32)(px) << 16)

// Stage/party context at 0x0212c7c8 (PAL), 0x0212c7a8 (USA), 0x0212c888 (JPN).
#define gPartyCtx ((Ctx*)REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888))

// Places a player actor on the ground `offsetX` pixels right of CUTSCENE_CENTER_X,
// facing up. Macro (not helper) so En_table[player].sub0 is reloaded per store as in ROM.
#define PLACE_PARTY_PLAYER(player, offsetX) do { \
        ((PartyActor*)En_table[player].sub0)->xFixed = FIXED16(CUTSCENE_CENTER_X + (offsetX)); \
        ((PartyActor*)En_table[player].sub0)->yFixed = FIXED16(CUTSCENE_PARTY_Y); \
        ((PartyActor*)En_table[player].sub0)->zFixed = FIXED16(CUTSCENE_PARTY_Z); \
        ((PartyActor*)En_table[player].sub0)->facing = PLAYER_FACING_UP; \
    } while (0)
