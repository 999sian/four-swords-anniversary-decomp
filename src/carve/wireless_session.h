#ifndef WIRELESS_SESSION_H
#define WIRELESS_SESSION_H

#include "wm_types.h"
#include "wireless_defs.h"

// The wireless session (GetWirelessSession()): a state machine around the asynchronous WM library.
// A wifi_* request starts a WM call and sets the state; the WM callbacks move `phase` on, and the
// per-frame update runs the state's next step.

// The data this console shares each cycle.
struct WirelessSendData {
    unsigned short peerMask;
    unsigned short pad02;
    unsigned char  data[0xfc];
};

// A scan result (WmBssEntry, vtable 0x0211B09C).
struct WmBssEntryObj {
    void*         vptr;
    WmBssDesc     bss;
    unsigned char empty;               // slot is free
    unsigned char padc5[3];
    int           linkLevel;
    int           framesLeft;          // dropped when the parent isn't seen again in time
};

struct WirelessAllocator;

struct WirelessState {
    void*              vptr;
    unsigned char      pad0004[0x1c];
    WirelessBeaconInfo beaconInfo;                       // +0x20
    unsigned char      pad0090[0x10];
    WirelessSendData   sendData;                         // +0xa0
    WmParentParam      parentParam;                      // +0x1a0
    unsigned char      dataSharingInfo[0x820];           // +0x1e0: WM's own work area
    WmBssDesc          parentBss;                        // +0xa00: the parent being joined
    WmDataSet          receivedData;                     // +0xac0
    WmScanExParam      scanParam;                        // +0xcc0
    WmBssEntryObj      scanEntries[WIRELESS_SCAN_ENTRIES];  // +0xd04
    WirelessChild      children[WIRELESS_MAX_CHILDREN];  // +0x1a04
    void*              peerData[16];                     // +0x1c5c: by AID, inside receivedData
    WirelessAllocator* allocator;                        // +0x1c9c
    unsigned int       pad1ca0;
    void*              scanBuffer;                       // +0x1ca4
    void*              mpReceiveBuffer;
    void*              mpSendBuffer;
    unsigned int       mpReceiveBufferSize, mpSendBufferSize;
    unsigned char      scanMode;                         // +0x1cb8: keep only parents of this game
    unsigned char      scanCancelled, pad1cba[2];
    int                channel, measuredValue, state, unknown;
    unsigned char      stateFlag, unknown2;
    volatile unsigned short channelMask;                 // +0x1cce; keeps the 16-bit store/read roundtrip
    unsigned short     unknown3, unknown4;
    int                parameter;                        // bytes shared per console, with the header
    int                phase;                            // +0x1cd8
    unsigned char      phaseFlag;                        // a WM request is in progress
    unsigned char      dataPending;
    unsigned short     peerMask, receivedMask, pad1ce2;
    int                error;                            // WirelessConnectResult
};

// WmBssEntry's methods.
#define WmBssEntry_GetMaxPlayers  _ZN10WmBssEntry7getNumAEv
#define WmBssEntry_GetPlayers     _ZN10WmBssEntry7getNumBEv
#define WmBssEntry_GetUserData    _ZN10WmBssEntry11getUserDataEv
#define WmBssEntry_GetUserSize    _ZN10WmBssEntry11getUserSizeEv

#endif
