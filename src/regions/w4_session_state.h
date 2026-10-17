#ifndef W4_SESSION_STATE_H
#define W4_SESSION_STATE_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// WM singleton view, not GameContext. Offsets follow s13_wifi's +0x1000 view.
struct SessionScanParameters {
    u32 buffer;                  // manager +0xCC0
    u16 bufferSize;              // +0xCC4
    u16 channelMask;             // +0xCC6
    u16 maximumChannelTime;      // +0xCC8
    u8 bssid[6];                 // +0xCCA
    u16 scanType;                // +0xCD0
    u16 ssidLength;              // +0xCD2
    u8 reserved[0x30];
};
struct SessionManagerSub {
    u8 pad000[0xCA4];
    u32 scanBuffer;              // manager +0x1CA4
    u8 padCA8[0x10];
    u8 scanSelection;            // +0x1CB8
    u8 padCB9[0xB];
    s32 state;                  // +0x1CC4
    u8 padCC8[6];
    u16 scanChannels;            // +0x1CCE
    u8 padCD0[8];
    s32 substate;               // +0x1CD8
    u8 pending;                 // +0x1CDC
    u8 padCDD[7];
    s32 retryState;              // +0x1CE4
};
struct SessionManager {
    u8 pad000[0xCC0];
    SessionScanParameters scan;
    u8 padD04[0x2FC];
    SessionManagerSub sub;
};

#define SESSION_OFFSET(T, f, offset) \
    typedef char session_offset_##f[((int)(long)&((T*)0)->f == (offset)) ? 1 : -1]
SESSION_OFFSET(SessionManager, scan, 0xCC0);
SESSION_OFFSET(SessionManager, sub, 0x1000);
SESSION_OFFSET(SessionManagerSub, scanBuffer, 0xCA4);
SESSION_OFFSET(SessionManagerSub, scanSelection, 0xCB8);
SESSION_OFFSET(SessionManagerSub, state, 0xCC4);
SESSION_OFFSET(SessionManagerSub, scanChannels, 0xCCE);
SESSION_OFFSET(SessionManagerSub, substate, 0xCD8);
SESSION_OFFSET(SessionManagerSub, pending, 0xCDC);
SESSION_OFFSET(SessionManagerSub, retryState, 0xCE4);
SESSION_OFFSET(SessionScanParameters, bssid, 0xA);
SESSION_OFFSET(SessionScanParameters, scanType, 0x10);
SESSION_OFFSET(SessionScanParameters, ssidLength, 0x12);

extern "C" s32 Session_Enable(SessionManager*);
extern "C" s32 Session_RequestPowerOff(SessionManager*);
extern "C" s32 Session_RequestReset(SessionManager*);
extern "C" s32 Session_StartScanEx(SessionManager*, s32, const void*);
#undef SESSION_OFFSET

#endif
