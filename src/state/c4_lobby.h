#pragma once
// The lobby (screen 4, c4_Screen4.cpp and c4_Entity.cpp): the players choose their colors, wait for each
// other and start the game.
#include "state.h"

// Scene::phase, each with its own PhaseN_Update
enum LobbyPhase {
    LOBBY_OPEN = 0,
    LOBBY_CHOOSE_COLOR = 1,
    LOBBY_COLOR_SENT = 2,           // until the host answers
    LOBBY_CANCEL_SENT = 3,          // the same, for giving the color back
    LOBBY_WAIT_FOR_PLAYERS = 4,     // until everyone has a color
    LOBBY_CONFIRM_START = 5,
    LOBBY_START = 7,
    LOBBY_LEAVE = 8
};

// Scene::step in LOBBY_WAIT_FOR_PLAYERS
enum { WAIT_STEP_ENTER = 0, WAIT_STEP_SLIDE = 5 };

// Scene::request, sent to the host: the kind, the player << 8, and the color
enum { LOBBY_REQUEST_TAKE_COLOR = 0x1000, LOBBY_REQUEST_FREE_COLOR = 0x2000, LOBBY_REQUEST_READY = 0x3000 };

// Scene::hint: the message that explains the current step. Named by when each is shown; what they say
// hasn't been checked.
enum LobbyHint {
    LOBBY_HINT_HOST_ALONE = 0x83f,          // LOBBY_OPEN: no one has joined yet
    LOBBY_HINT_HOST_OPEN = 0x840,           // 2 or 3 players
    LOBBY_HINT_GUEST_OPEN = 0x841,
    LOBBY_HINT_WAIT_FOR_COLORS = 0x84b,     // the host, and guests who have their color
    LOBBY_HINT_CHOOSE_COLOR = 0x84c,
    LOBBY_HINT_SINGLE_CONSOLE = 0x84d,      // not a wireless game
    LOBBY_HINT_HOST_FULL = 0x850,           // LOBBY_OPEN with 4 players
    LOBBY_HINT_GUEST_FULL = 0x851,
    LOBBY_HINT_CONFIRM_START = 0x852,
    LOBBY_HINT_START_CONFIRMED = 0x853      // this player pressed A, the others haven't all yet
};
enum { LOBBY_MAX_PLAYERS = 4, LOBBY_HINT_DELAY = 4 };

// Scene::step in LOBBY_CONFIRM_START
enum { CONFIRM_STEP_ASK = 0, CONFIRM_STEP_READY = 1 };

// Scene::pool
enum LobbyLayerId { LOBBY_LAYER_TOP_BAR = 1, LOBBY_LAYER_BOTTOM_BAR = 3, LOBBY_LAYER_WAITING = 5 };

struct LobbyCellAnim {              // an NNSG2dCellAnimation
    u8  pad00[0x14];
    u32 f14;
};

// One of the scene's 32 sprite layers (VramLayer in s16_vram.cpp, CellObj in g_020ab4c4.cpp)
struct LobbyLayer {
    u8  pad00[3];
    u8  visible;                    // +0x03
    u8  blink;                      // +0x04  shown only from tick 60 on
    u8  blinkTick;                  // +0x05
    u8  pad06[0x4e];
    LobbyCellAnim* cellAnim;        // +0x54
};

// The scene object (Scene in c4_Entity.cpp and c4_Screen4.cpp), by its fields' meaning
struct LobbyScene {
    s8  colorOwner[4];              // +0x00  the player who took each color, 0 = nobody
    u8  pad04[0x24];
    s8  phase;                      // +0x28  LobbyPhase
    u8  pad29;
    s16 countdown;                  // +0x2a  frames
    u16 hint;                       // +0x2c  LobbyHint
    u16 request;                    // +0x2e  LOBBY_REQUEST_... | player << 8 | color
    u8  pad30[4];
    LobbyLayer* layers;             // +0x34
    s8  layerCount;                 // +0x38
    s8  step;                       // +0x39  within the phase
    s8  localPlayer;                // +0x3a  this console's player, 0 = the host
    s8  playerCount;                // +0x3b
    u8  pad3c[0x68];
    s8  isHost;                     // +0xa4  this console was hosting when the lobby opened
    u8  padA5[3];
    s8  hostLost;                   // +0xa8  the connection to the host is gone
    s8  hintDelay;                  // +0xa9  frames since the color was taken, up to LOBBY_HINT_DELAY
    u8  padAA[0xe];
    u8* messageTiles;               // +0xb8
};

// g_subTail + 0xd0: tells the menu that opens next that it's being returned to
struct MenuReturn {
    u8  pad00[0xd0];
    u8  reason;                     // +0xd0  MENU_RETURN_..., 0 = none
    u8  from;                       // +0xd1
    u8  error;                      // +0xd2  -1: the wireless menu opens its error box
};
#define gMenuReturn           ((MenuReturn*)g_subTail)
enum { MENU_RETURN_HOST_LEFT = 1, MENU_RETURN_HOST_LOST = 2 };
enum { MENU_RETURN_FROM_LOBBY = 3 };

enum { LOBBY_LEAVE_FRAMES = 2 };
enum { LOBBY_SFX_LINK_LOST = 0x40 };
enum { MESSAGE_TILEMAP_BYTES = 0x400 };             // the part of gMessageTilemap a prompt covers
#define LOBBY                 ((LobbyScene*)g_sceneMgr.scene)
#define gLobbyOams            (WORKPTR + 0x3e0)       // room for LOBBY_LAYER_OAMS sprites
enum { LOBBY_LAYER_OAMS = 16 };

#define PLAYER_KEYS_PRESSED(player)  (*(u16*)(g_edgeNew + (player) * 2))
enum { LOBBY_KEY_A = 0x01, LOBBY_KEY_B = 0x02 };

enum { LOBBY_READY_FRAMES = 5 };    // everyone has to be ready for this long
enum { LOBBY_MESSAGE_CONFIRM_START = 9 };
enum { SLIDE_OUT = 1, SLIDE_IN = 2 };                 // Layer_SlideTo's mode: speeds up, slows down
enum { LOBBY_SFX_CONFIRM = 0x3e };

enum { SCREEN_WIDTH = 256, SCREEN_HEIGHT = 192 };
#define FX_BITS               12
#define FX_ONE                (1 << FX_BITS)

// The helpers with placeholder or misleading names, as in mode_menu.h, wireless_menu.h and name_entry.h
#define gBarSlideFrames       data_020de83c
#define gMessageTilemap       g_poolScratch
#define Game_IsWireless       _Z11Game_IsBusyv        // players on several consoles
#define Player_GetColor       _Z9Panel_Geti
#define Lobby_IsEveryoneReady func_020b2580           // everyone but the host has a color
#define Lobby_Reset           func_0202809c
#define Hint_Show             func_02053258           // (message id)
#define Layer_GetProgress     Vram_LayerFree          // FX_ONE once its movement is over
#define Layer_SlideTo         Vram_Blit               // (layer, x, y, frames, mode)
#define Layer_Draw            func_020ac8b4           // (oam buffer, its size, layer)
#define MessageBox_Open       Node_Scroll             // (message, text argument, tiles, tilemap)
#define MessageBox_Close      func_020ac308
#define gLobbyPrompt          g_subMsg                // a PromptWindow (prompt_window.h)
#define Prompt_IsOpen         func_020a1d08
#define Prompt_CloseNow       func_020a20e0           // without the closing animation
#define Link_Stop             func_0202811c           // ends the exchange of game data between consoles
#define wifi_GetPlayerCount   func_020922d0           // consoles connected, with this one
