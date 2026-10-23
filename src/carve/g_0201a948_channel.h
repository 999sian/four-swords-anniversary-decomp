#pragma once
#include "r1.h"

struct SDKChannelRecord {
    u8 pad0[2];
    u8 envStatus;
    u8 active : 1;
    u8 pad4[0x1f];
    u8 pan;
    u16 volume;
    u8 pad26[0x2e];
};
struct SDKDriverState {
    SDKChannelRecord ch[16];
    u8 pad540[0x1180 - 0x540];
    u32 chCtrl[16];
    void* work;
    u32 lockedCh;
};
struct SDKChannelInfoView {
    BOOL active : 1;
    BOOL locked : 1;
    u16 volume;
    u8 pan;
    u8 pad_;
    int envStatus;
};
