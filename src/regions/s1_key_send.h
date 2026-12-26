#pragma once
// Handing this console's keys to the game (func_0202903c in s1_drv.cpp), and what a single player does with
// two Links: they control one, and the game makes up the other one's keys and its packet. How the two
// Links work together is in a1_rules.h; DrvNetWireless is the start of its Rule: slot is the Link being
// controlled, client how the partner follows (0: it doesn't), keys the partner's keys and clear those
// the controlled Link must not see.

enum {
    PAD_START = 0x0008,
    PAD_R = 0x0100,
    PAD_L = 0x0200,
    PAD_X = 0x0400,
    PAD_READING = 0x1000,           // not a button: the player has a message box open
    KEYS_MISSING = 0xc000           // in a player's ring until their packet for the frame comes in
};

enum { KEY_RING_MASK = 15 };        // gNetKeys holds the last 16 frames
enum { LINK_PARTNER = 1, KEY_PLAYERS = 4 };

// Main modes in which the player moves around, and their states for it (g_mode500)
enum {
    MAIN_MODE_GAME = 2,
    GAME_STATE_PLAY = 9,
    MAIN_MODE_WITH_LINKS_10 = 10,
    MODE_10_STATE_PLAY = 4
};

#define gLocalPlayerId          data_0212c504
#define gKeyFrame               data_0212c538       // counts the frames keys were sent for
#define gNewLocalKeys           data_0212c510       // pressed on this console since the last frame
#define gGameState              g_mode500[0]

#define Keys_AnyPlayerPressed   func_020296e8       // (keys): the first player who pressed all of them, or 0
#define LinkPair_ToggleFollow   Link_Cancel         // (pair)
#define LinkPair_SetFollow      func_02099620       // (pair, how)
#define LinkPair_SwitchLink     Rule_MarkRemove     // (pair)
#define LinkPair_Update         func_02093c48       // (pair, Link 0, Link 1, held keys, new keys)
#define LinkPair_UpdateIdle     func_02093ef4       // (pair, Link 0, Link 1): while nobody can move
#define Tiles_LinkSwitched      _Z13SetTileCursoriii    // has the tiles that depend on the Link redrawn
