#include "regiona20.h"
#include "s1_ent.h"

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

// --- NitroSDK WM data sharing (wm_ds.c) --------------------------------------------------------
struct WMDataSet {
    u16 aidBitmap;
    u16 receivedBitmap;
    u16 data[254];
};

struct WMDataSharingInfo {
    WMDataSet ds[4];
    u16 seqNum[4];
    u16 writeIndex, sendIndex, readIndex, aidBitmap, dataLength, stationNumber, dataSetLength, port,
        doubleMode, currentSeqNum, state, reserved;
};

extern "C" u16* WMi_GetSharedDataAddress(WMDataSharingInfo* dsInfo, u32 aidBitmap, u16* receiveBuf, u32 aid); // 0x02020df8

// --- glyph / canvas tiles ----------------------------------------------------------------------
extern "C" int func_02021b78(...); // 0x02021b78
extern "C" void func_02021a94(u32, u32, int);
extern "C" u16 data_020cd724[]; // 0x020cd724

// rom: 0x020247b4 func_020247b4
extern "C" void func_020247b4(void)
{
}

// --- Ent pair handlers (the 0x02024C64-0x02025D9C half of slice 1) -------------------------------
// The +/-16 step shared with s1_ai.cpp / s1_spawn.cpp.
static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}

// rom: 0x02025ac4 func_02025ac4
s32 func_02025ac4(Ent* a, Ent* b)
{
    g_0212ceca[a->kind * 0x94] = 1;
    F(u16, a, 0x72) = 600;
    a->f42 = b->f46;
    a->f3d = centre_of(b->f46);
    if ((u8)b->f3d == 0)
        b->f3d = 0xFF;
    return 1;
}
