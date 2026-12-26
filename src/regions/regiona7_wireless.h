#pragma once
#include "regiona7.h"

extern "C" void wifi_SetEntry(...);
extern "C" void Rand_Spread(...);
extern "C" void Pad_SetBlend(u32 kind, u32 arg);
extern "C" void a5_sound(s32 id);

// Wireless session states, as returned by Game_MgrCheck.  States below WIFI_IDLE have the radio off.
enum WifiState {
    WIFI_OFF = 0,
    WIFI_ENABLING = 1,
    WIFI_IDLE = 2,
    WIFI_POWERING_OFF = 3,
    WIFI_SCAN_STARTING = 4,
    WIFI_SCANNING = 5,
    WIFI_SCAN_ENDING = 6,
    WIFI_PARENT_STARTING = 7,
    WIFI_PARENT = 8,            // hosting, data sharing active
    WIFI_PARENT_ENDING = 9,
    WIFI_CONNECTING = 10,
    WIFI_CHILD = 11,            // joined a host, data sharing active
    WIFI_DISCONNECTING = 12,
    WIFI_RESETTING = 13,
    WIFI_ERROR = 14,
    WIFI_FATAL_ERROR = 15
};

// Bits of the key words at 0x0212C510 / 0x0212C514 / 0x0212C58C (DS key register order).
enum LobbyKeys {
    LOBBY_KEY_CANCEL = 0x02,    // B
    LOBBY_KEYS_CONFIRM = 0x09   // A or START
};

// func_020280e0(): low nibble is the player mask, bit 6 is set once the lobby is ready to start.
enum LobbyStatus {
    LOBBY_PLAYER_MASK = 0x0f,
    LOBBY_READY = 0x40
};

enum {
    LOBBY_READY_FRAMES = 120,   // the lobby must stay ready this long before a start is accepted
    LOBBY_START_ENABLED = 0x80, // Cam::flags of the video record: the wait above is over
    LOBBY_INPUT_DELAY = 4,      // frames B is ignored after a confirm press
    LOBBY_CHILD_DATA_SIZE = 0x34
};

// The state machine's phase byte, and the save slot picked in the file menu.
#define G_PHASE       ((Cam*)g_0212c4dc)
#define SELECTED_SLOT (((SrcB*)g_021350b0)[((Sel*)g_02171df8)->idx])

// Commit the chosen entry once the wireless lobby accepts it.
static inline void WirelessCommitSelection(Cam* video, void* session, int state)
{
    Cam* phase = (Cam*)g_0212c4dc;
    u8 oldPhase = phase->state;
    video->state = 0;
    phase->state = oldPhase + 1;
    if (state == 8) wifi_SetEntry(session);
    g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
    func_0202809c();
    ((Cam*)g_0212c5ac)->objptr = -1;
    func_02050910();
    Pad_SetBlend(3, 8);
    a5_sound(0x80040000);
}

// Same commit, with the cleared phase value passed in (path 1 passes its zero local).
static inline void WirelessCommitPhase(Cam* video, void* session, int state, int zero)
{
    video->state = zero;
    ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state + 1;
    if (state == 8) wifi_SetEntry(session);
    g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
    func_0202809c();
    ((Cam*)g_0212c5ac)->objptr = zero - 1;
    func_02050910();
    Pad_SetBlend(3, 8);
    a5_sound(0x80040000);
}
extern "C" void Wireless_UpdateFlags(...);
extern "C" void func_02050910(void);

// Holding the button for 120 frames commits the current selection.
static inline void WirelessHoldCommit(Cam* video, void* session, int state)
{
    if (func_020280e0() & 64) {
        if (++((WirelessVideoView*)video)->heldFrames <= 120) return;
        video->flags |= 128;
        Wireless_UpdateFlags();
        if (*(u16*)g_0212c58c & 9) {
            video->state = 0;
            ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state + 1;
            if (state == 8) wifi_SetEntry(session);
            g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
            func_0202809c();
            ((Cam*)g_0212c5ac)->objptr = -1;
            func_02050910();
            Pad_SetBlend(3, 8);
            a5_sound(0x80040000);
        }
        *(u16*)g_0212c58c = 0;
    } else {
        *(volatile u8*)&video->flags &= 127;
        *(volatile u32*)&((WirelessVideoView*)video)->heldFrames = 0;
    }
}
