#pragma once
#include "s6_WmBeacon.h"
// Generic heap interface used by WmManager::init: vtable slot 0 = alloc(size, align), slot 1 = free(p).
struct WmHeap {
    virtual void* alloc(unsigned size, int align);
    virtual void  free(void* p);
};
enum {
    WM_SYSTEM_BUF_SIZE = 0xf00,
    WM_SCAN_BUF_SIZE = 0x400,
    WM_BUF_ALIGN = 32,             // the buffers are used by DMA: whole cache lines
    WM_SCAN_ENTRIES = 16,
    WM_MAX_CHILDREN = 15,
    WM_CHANNEL_BUSY_MAX = 100      // percent
};
#define WM_Init SdatLoad           // the SDK's: (its buffer, DMA channel), 0 = success
struct WmSlot { unsigned char b[40]; void reset(); };   // a connected child (WirelessChild); reset = 0x0209a854 (other slice)
// The wireless session singleton (ctor 0x02092334, dtor 0x020923b4; instance 0x021770e0), as init() sees it.
// Its other methods are in src/carve/c6_02090ecc.cpp, with the types of these blocks in
// src/carve/wireless_session.h (WirelessState).
struct WmManager {
    unsigned char pad0[32];
    unsigned char beaconInfo[112];         // +0x020
    unsigned char a90[16];                 // +0x090
    unsigned char sendData[256];           // +0x0a0 what this console shares each cycle
    unsigned char parentParam[64];         // +0x1a0
    unsigned char dataSharingInfo[0x820];  // +0x1e0 WM's own work area
    unsigned char parentBss[192];          // +0xa00 the parent being joined
    unsigned char receivedData[512];       // +0xac0
    unsigned char scanParam[68];           // +0xcc0
    WmBssEntry    beacons[WM_SCAN_ENTRIES];  // +0xd04 scan results
    WmSlot        slots[WM_MAX_CHILDREN];    // +0x1a04
    unsigned char peerData[64];            // +0x1c5c a pointer into receivedData per console
    WmHeap*       heap;                    // +0x1c9c 0 until init() succeeds
    unsigned char* systemBuffer;           // +0x1ca0 WM_SYSTEM_BUF_SIZE bytes
    unsigned char* scanBuffer;             // +0x1ca4 WM_SCAN_BUF_SIZE bytes
    unsigned int  mpReceiveBuffer, mpSendBuffer;          // +0x1ca8
    unsigned int  mpReceiveBufferSize, mpSendBufferSize;  // +0x1cb0
    unsigned char scanMode;                // +0x1cb8 1 = keep only parents of this game
    unsigned char scanCancelled;
    unsigned char pad1CBA[2];
    unsigned int  channel;                 // +0x1cbc
    int           channelBusy;             // +0x1cc0 how busy the channel is
    unsigned int  state;                   // +0x1cc4
    unsigned int  w1CC8;
    unsigned char acceptingChildren;       // +0x1ccc
    unsigned char pad1CCD;
    unsigned short channelMask;            // +0x1cce the usable channels
    unsigned short tgid;                   // +0x1cd0
    unsigned int  sharedSize;              // +0x1cd4 bytes shared per console, with the header
    unsigned int  phase;                   // +0x1cd8 step within the state
    unsigned char requestPending;          // +0x1cdc a WM request is in progress
    unsigned char dataPending;             // +0x1cdd
    unsigned short peerMask, receivedMask; // +0x1cde
    unsigned int  error;                   // +0x1ce4
    unsigned int  w1CE8;
    WmManager();
    ~WmManager();
    bool init(WmHeap* h, int arg);   // 0x02090a1c
};
WmManager* getWmManager();           // 0x020909c8 function-local static
