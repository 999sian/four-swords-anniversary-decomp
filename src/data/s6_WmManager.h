#pragma once
#include "s6_WmBeacon.h"
// Generic heap interface used by WmManager::init: vtable slot 0 = alloc(size, align), slot 1 = free(p).
struct WmHeap {
    virtual void* alloc(unsigned size, int align);
    virtual void  free(void* p);
};
struct WmSlot { unsigned char b[40]; void reset(); };   // 15 x 40-byte records at +0x1a04; reset = 0x0209a854 (other slice)
// Wi-Fi session manager singleton (ctor 0x02092334, dtor 0x020923b4; instance 0x021770e0). Only the fields init() touches are named.
struct WmManager {
    unsigned char pad0[32];
    unsigned char a20[112];      // +0x020
    unsigned char a90[16];       // +0x090
    unsigned char aA0[256];      // +0x0a0
    unsigned char a1A0[64];      // +0x1a0
    unsigned char a1E0[0x820];   // +0x1e0
    unsigned char aA00[192];     // +0xa00
    unsigned char aAC0[512];     // +0xac0 (ends 0xcc0)
    unsigned char aCC0[68];      // +0xcc0
    WmBssEntry    beacons[16];   // +0xd04 scan results
    WmSlot        slots[15];     // +0x1a04
    unsigned char a1C5C[64];     // +0x1c5c
    WmHeap*       heap;          // +0x1c9c 0 until init() succeeds
    unsigned char* bufA;         // +0x1ca0 0xf00 bytes
    unsigned char* bufB;         // +0x1ca4 0x400 bytes
    unsigned int  w1CA8, w1CAC, w1CB0, w1CB4;
    unsigned char b1CB8, b1CB9;
    unsigned char pad1CBA[2];
    unsigned int  w1CBC;
    int           w1CC0;         // = 100
    unsigned int  w1CC4, w1CC8;
    unsigned char b1CCC;
    unsigned char pad1CCD;
    unsigned short h1CCE, h1CD0;
    unsigned int  w1CD4, w1CD8;
    unsigned char b1CDC, b1CDD;
    unsigned short h1CDE, h1CE0;
    unsigned int  w1CE4, w1CE8;
    WmManager();
    ~WmManager();
    bool init(WmHeap* h, int arg);   // 0x02090a1c
};
WmManager* getWmManager();           // 0x020909c8 function-local static
