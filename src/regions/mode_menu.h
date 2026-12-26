#ifndef MODE_MENU_H
#define MODE_MENU_H

#include "../carve/wireless_menu.h"   // keys, sounds, wireless states and helper names

// The first menu node (Cls_02124af0): play over wireless, which goes on to the wireless menu, or
// play on this system alone. Include after a3_class_02124b80.h.
struct ModeMenu {
    u8    pad00[0x34];
    void* wirelessMenu;      // +0x34  the node opened by MODE_ITEM_WIRELESS (a Cls_02124b14)
    int   historyCount;      // +0x38
    int   history[8];        // +0x3c  cursors to restore when a child menu is left again
    u8    leaveTimer;        // +0x5c
    s8    cursor;            // +0x5d
    u8    state;             // +0x5e  ModeMenuState
};
#define MODE_MENU(node) ((ModeMenu*)(node))

enum ModeMenuState {
    MODE_ENTER_FROM_RIGHT = 0,
    MODE_ENTER_FROM_LEFT = 1,   // coming back from the wireless menu
    MODE_CHOOSE = 2,
    MODE_CANCEL = 3,            // slides out, then returns to the parent node
    MODE_OPEN_WIRELESS = 4,     // slides out, waits for the radio, then opens the wireless menu
    MODE_LOCAL_WAIT = 5,        // until the local lobby is ready
    MODE_LOCAL_LEAVE = 6,
    MODE_LOCAL_START = 7
};

enum { MODE_ITEM_WIRELESS = 0, MODE_ITEM_LOCAL = 1, MODE_ITEMS = 2 };

// func_020280e0(): the players present, and whether the game can start.
enum { LOBBY_PLAYERS = 0x0f, LOBBY_IS_READY = 0x40 };

// Scene layers this menu uses besides its items' own.
enum { LAYER_CURSOR = 3, LAYER_BACK_BUTTON = 23 };

// Bits 8-12 of the display control register: which backgrounds (and the sprites) are shown.
#define REG_DISPCNT_SUB       (*(vu32*)0x04001000)
#define DISPCNT_PLANES        0x1f00
#define DISPCNT_BG0_BG3_OBJ   0x1900

#define gModeMenuLayers       data_020de780      // per item: { highlighted, normal } layer
#define gModeCursorPos        data_020de88c      // per item, in pixels
#define gModeItemLayer        data_0217f1b4      // layer 19, the first item: all slide together
#define gPlayerCount          g_0212c7c8[0]
#define gNextScreen           g_namebase[0x53e]
#define SCREEN_GAME           0x84

#define ModeMenu_SlideInFromRight  func_020aad08
#define ModeMenu_SlideInFromLeft   func_020aaf4c
#define ModeMenu_SlideOutRight     func_020ab098
#define ModeMenu_SlideOutLeft      func_020aae54
#define Menu_ClearBackgrounds      func_020ab4c4
#define Lobby_Open                 func_020280f0
#define Lobby_GetStatus            func_020280e0
#define Lobby_Reset                func_0202809c
#define CountPlayers               L_02084600    // the number of bits set
#define Wireless_IsAvailable       Vram_TryLock  // the console's own wireless setting

#endif
