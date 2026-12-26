#ifndef WIRELESS_MENU_H
#define WIRELESS_MENU_H

// The wireless menu node (Cls_02124b14, a NodeV3): host a game or go on to its child, the next menu.
// NodeV3::f5e is the cursor, f5f the state, f5c the frame count of the error box, f60 set when the
// error box still has to be opened.
enum WirelessMenuState {
    MENU_ENTER_FROM_RIGHT = 0,
    MENU_ENTER_FROM_LEFT = 1,   // coming back from the child menu
    MENU_CHOOSE = 2,
    MENU_CANCEL = 3,            // slides out, powers wireless off, then returns to the parent node
    MENU_HOST_WAIT = 4,         // until the session is up
    MENU_HOST_LEAVE = 5,
    MENU_OPEN_CHILD = 6,
    MENU_ERROR = 7
};

enum { MENU_ITEM_HOST = 0, MENU_ITEM_CHILD = 1 };

// Game_MgrCheck(): the wireless session's state.
enum WirelessState {
    WIRELESS_OFF = 0,
    WIRELESS_IDLE = 2,          // switched on, no session yet
    WIRELESS_CLOSING = 3,
    WIRELESS_HOSTING = 8
};

// g_keyInput, compared whole: exactly this key and no other.
enum { INPUT_A = 0x01, INPUT_B = 0x02, INPUT_UP = 0x40, INPUT_DOWN = 0x80 };

enum { MENU_SFX_CURSOR = 0x3d, MENU_SFX_CONFIRM = 0x3e, MENU_SFX_CANCEL = 0x44 };

enum { FX_ONE = 0x1000, FX_BITS = 12 };

// The helpers with placeholder or misleading names, as this menu uses them.
#define Menu_SlideInFromRight  func_020ab6d0
#define Menu_SlideInFromLeft   func_020ab81c
#define Menu_SlideOutRight     func_020ab968
#define Menu_SlideOutLeft      func_020aba60
#define Menu_StartHosting      func_020abf5c
#define MessageBox_Open        Node_Scroll
#define MessageBox_Close       func_020ac308
#define Node_DetachTop         func_020ace40
#define Layer_GetProgress      Vram_LayerFree              // FX_ONE once its movement is over
#define Scene_DrawEntry        _Z15Scene7_AddEntryP9SceneWorki
#define ClampS8                Node_Sync2
#define Wireless_GetState      Game_MgrCheck
#define Wireless_GetLastError  func_02091cd8

#endif
