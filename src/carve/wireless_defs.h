#ifndef WIRELESS_DEFS_H
#define WIRELESS_DEFS_H

#include "../region.h"

// Constants, parameter blocks and helper names of the wireless session (see wireless_session.h).

// WirelessState::state
enum WirelessSessionState {
    WIRELESS_OFF = 0,
    WIRELESS_OPENING = 1,
    WIRELESS_IDLE = 2,             // switched on, no session yet
    WIRELESS_CLOSING = 3,
    WIRELESS_SCAN_STARTING = 4,
    WIRELESS_SCANNING = 5,
    WIRELESS_SCAN_ENDING = 6,
    WIRELESS_HOST_STARTING = 7,
    WIRELESS_HOSTING = 8,          // parent, sharing data
    WIRELESS_HOST_ENDING = 9,
    WIRELESS_JOINING = 10,
    WIRELESS_JOINED = 11,          // child, sharing data
    WIRELESS_LEAVING = 12,
    WIRELESS_RESETTING = 13,
    WIRELESS_ERROR = 14,
    WIRELESS_FATAL_ERROR = 15      // the wireless hardware stopped answering
};

// WirelessState::error: how the last connection to a parent went.
enum WirelessConnectResult {
    CONNECT_NONE = 0,
    CONNECT_OK = 1,
    CONNECT_PARENT_FULL = 2,
    CONNECT_REFUSED = 3,
    CONNECT_LOST = 4,
    CONNECT_FAILED = 5,
    CONNECT_PENDING = 0xff
};

// WirelessState::phase after a failed callback.
enum { PHASE_ERROR = -999, PHASE_FATAL_ERROR = -1000 };

enum {
    WIRELESS_INFO_MAGIC = 0x464e4b,    // "KNF"
    WIRELESS_SCAN_ENTRIES = 16,
    WIRELESS_MAX_CHILDREN = 15,
    SHARED_HEADER_SIZE = 4,            // bytes before each console's shared data
    CHANNEL_MEASURE_TIME = 20,         // per channel, in ms
    CHANNEL_BUSY_MAX = 100             // a channel's measured use, in percent
};

// Game group ID in the beacon: only consoles with the same one can play together.
#define WIRELESS_GGID REGW(0x800602, 0x401345, 0x1590)

// Four Swords' part of the beacon, sent as the WM user game info. Both counts are without one console.
struct WirelessBeaconInfo {
    unsigned int   magic;              // WIRELESS_INFO_MAGIC
    unsigned short maxPlayers;
    unsigned short players;
    unsigned char  userData[0x68];
};

// A connected child, while hosting (vtable 0x0211B0AC).
struct WirelessChild { unsigned char bytes[0x28]; };

// WM_SetParentParameter argument.
struct WmParentParam {
    const void*    userGameInfo;
    unsigned short userGameInfoLength;
    unsigned short pad06;
    unsigned int   ggid;
    unsigned short tgid;
    unsigned short entryFlag;            // accept children
    unsigned short maxEntry;             // most children at once
    unsigned short multiBootFlag;
    unsigned short keySharingFlag;
    unsigned short continuousFlag;
    unsigned short beaconPeriod;
    unsigned short reserved1a[12];
    unsigned short channel;
    unsigned short parentMaxSize, childMaxSize;   // bytes sent per MP cycle
    unsigned short reserved38[4];
};

// Names for helpers the game's symbols only know by address.
#define wifi_Update                   Cls_0211b0cc__vptr_user1  // once per frame
#define wifi_StepOff                  func_02092940     // the steps wifi_Update runs, by state
#define wifi_StepIdle                 func_020929dc     // reads which channels may be used
#define wifi_StepScanStarting         func_02092aac
#define wifi_StepScanEnding           func_02092be0
#define wifi_StepResetting            func_02093294
#define wifi_StepError                func_020932f4
#define wifi_StepFatalError           func_020932f8
#define WmBssEntry_Tick               _ZN10WmBssEntry4tickEv    // forgets a parent that isn't heard any more
#define wifi_IsBusy                   func_02090ecc
#define wifi_OnConnectStatus          func_020937c8
#define wifi_OnMeasureChannel         func_020935d0
#define WirelessChild_Clear           func_0209a854
#define WM_GetNextTgid                func_0201f7c8
#define WM_GetDispersionBeaconPeriod  func_0201f69c
#define MI_CpuCopy8                   func_02015d0c       // (src, dst, size)
#define str_WM_StartConnect           data_0211b150
#define str_WM_MeasureChannel         data_0211b11c
#define WmImeGuard_vtable             data_0211b0d4

#endif
