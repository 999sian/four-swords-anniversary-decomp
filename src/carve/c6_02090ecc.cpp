#include "../region.h"
#include "wireless_defs.h"
#include "wireless_host_start.h"
#include "wireless_scan_start.h"

struct SharedPeerTable { unsigned char pad[0x1c5c]; void* peer[16]; };

struct ChannelMeasureCallback { unsigned short kind,result; unsigned char pad[4]; unsigned short channel,measuredValue; };
struct ScanCallback { unsigned short kind,result; unsigned char pad04[4]; unsigned short event; unsigned char pad0a[4]; unsigned short count; unsigned int entries[16]; unsigned short ids[16]; };
struct ParentCallback { unsigned short kind,result; unsigned char pad04[4]; unsigned short event; unsigned char keys[6]; unsigned short id; unsigned short pad12; unsigned char payload[24]; };
// The allocator interface uses slot0 for aligned allocation and slot1 for release.
struct WirelessAllocator { virtual void* allocate(unsigned int size,int alignment); virtual void release(void*); };
struct WirelessBuffers { unsigned char pad[0x1c9c]; WirelessAllocator* allocator; unsigned char pad1ca0[8]; void* first; void* second; unsigned int firstSize,secondSize; };

// WM callbacks start with a function kind and a 16-bit result code.
struct WmCallback { unsigned short kind, result; };
// Fields shared by the wireless state machine and its asynchronous callbacks.
struct WirelessState {
    unsigned char pad[0x1cb8];
    unsigned char scanMode;              // +0x1cb8
    unsigned char scanCancelled,pad1cba[2];
    int channel, measuredValue, state, unknown;
    unsigned char stateFlag, unknown2;
    volatile unsigned short channelMask; // +0x1cce; retain the 16-bit store/read roundtrip
    unsigned short unknown3, unknown4;
    int parameter, phase;                // phase at +0x1cd8
    unsigned char phaseFlag,dataPending;
    unsigned short peerMask,receivedMask,pad1ce2;
    int error;
};

// Explicit C ABI array callbacks preserve the ROM constructor/destructor shells.
typedef void* (*ElementCtor)(void*);
typedef void (*ElementDtor)(void*);

extern "C" unsigned int _Z14R1e_ChannelTagv(void);


extern "C" const char data_0211b1e8[];
extern "C" unsigned int func_02090ecc(const void* self);
extern "C" int wifi_Enable(WirelessState* self);
extern "C" int wifi_PowerOffReset(WirelessState* self);
extern "C" int wifi_Reset(WirelessState* self);
extern "C" int wifi_StartScanEx(WirelessState* self, unsigned char mode, const unsigned char* bssid);
extern "C" int func_02091464(WirelessState* self);
extern "C" int wifi_EndSharingAndMP(WirelessState* self);
extern "C" int wifi_EndSharingAndMP_2(WirelessState* self);
extern "C" unsigned int func_02091cd8(WirelessState* self);
extern "C" int func_02091d38(void);
extern "C" void* func_02091d40(const WirelessState* self, int i);
extern "C" int wifi_SetEntry(WirelessState* self, unsigned char value);
extern "C" unsigned int func_02091e7c(WirelessState* self);
extern "C" int wifi_SetGameInfo(WirelessState* self);
extern "C" int func_0209200c(const WirelessState* self);
extern "C" void Cls_0211b0cc__vptr_user12(WirelessState* self, const void* data);
extern "C" void* func_02092100(const WirelessState* self, int i);
extern "C" unsigned int func_02092168(const WirelessState*);
extern "C" unsigned int func_020921b0(const void* self);
extern "C" int Cls_0211b0cc__vptr_user13(const WirelessState* self);
extern "C" unsigned short Cls_0211b0cc__vptr_user14(const void* object);
extern "C" unsigned int func_020922d0(void*);
extern "C" unsigned int func_020922e0(void);
extern "C" void Cls_0211b09c_vf00(void*);
extern "C" void* Cls_0211b09c__ct(void* self);
extern "C" void* Cls_0211b0ac__ct(void* self);
extern "C" void Cls_0211b0ac_vf00(void*);
extern "C" void* Wm_ctor(void*);
extern "C" void* Cls_0211b0bc_vf00(void*);
extern "C" void* Cls_0211b0bc_vf01(void*);
extern "C" bool func_0209244c(WirelessState* self);
extern "C" void func_02092528(WirelessState* self);
extern "C" void func_02092590(WirelessState*);
extern "C" void Cls_0211b09c__vptr_user1(WirelessState*,const void*,unsigned int);
extern "C" bool wifi_CheckWMResult(WirelessState* self, int result, int resetOnError, const void* diagnostic);
extern "C" bool func_020927c0(WirelessState* self, const WmCallback* status);
extern "C" int wifi_ErrorReset(WirelessState*);
extern "C" void func_02092940(void);
extern "C" void wifi_PowerOn(WirelessState* self);
extern "C" void func_020929dc(WirelessState* self);
extern "C" void wifi_PowerOffDisable(WirelessState* self);
extern "C" void func_02092aac(WirelessState* self);
extern "C" void wifi_EndScanStartScan(WirelessState* self);
extern "C" void func_02092be0(WirelessState* self);
extern "C" void wifi_ParentStart(WirelessState* self);
extern "C" void wifi_StepDataSharing(WirelessState* self);
extern "C" void wifi_EndParent(WirelessState* self);
extern "C" void wifi_StartMP(WirelessState* self);
extern "C" void wifi_StepDataSharing_2(WirelessState* self);
extern "C" void wifi_Disconnect(WirelessState* self);
extern "C" void func_02093294(WirelessState*);
extern "C" void func_020932f4(void);
extern "C" void func_020932f8(void);
extern "C" void func_020932fc(const WmCallback* status);
extern "C" void func_02093340(const WmCallback* status);
extern "C" void func_0209338c(const WmCallback* status);
extern "C" void func_020933fc(const WmCallback* status);
extern "C" void func_02093448(const WmCallback*);
extern "C" void func_020934dc(const ScanCallback* status);
extern "C" void func_02093584(const WmCallback* status);
extern "C" void func_020935d0(const ChannelMeasureCallback* status);
extern "C" void func_02093644(const WmCallback* status);
extern "C" void func_02093690(const ParentCallback* status);
extern "C" void func_0209377c(const WmCallback* status);
extern "C" void func_020937c8(const ParentCallback* status);
extern "C" void func_020938e4(const WmCallback* status);
extern "C" void wifi_StartDataSharing(const WmCallback* status);
extern "C" void func_02093a1c(const WmCallback* status);


extern "C" int WM_SetParentParameter(void (*)(const WmCallback*),void*);

extern "C" int Vram_TryLock(void);
extern "C" unsigned short func_0201f7c8(void);
extern "C" const char data_0211b1fc[];
extern "C" void func_020932fc(const WmCallback* status);
extern "C" void func_020933fc(const WmCallback* status);
extern "C" void func_020935d0(const ChannelMeasureCallback* status);
extern "C" void func_020937c8(const ParentCallback* status);
extern "C" unsigned int func_020922d0(void*);
extern "C" void func_02093584(const WmCallback* status);
extern "C" void func_02093690(const ParentCallback* status);


extern "C" void Actor_touch(...);
extern "C" void func_02093adc(...);

extern "C" int WM_Enable(void (*)(const WmCallback*));
extern "C" void data_0211b0e8(...);
extern "C" unsigned short func_0201f730(...);
extern "C" int WM_MeasureChannel(void (*)(const ChannelMeasureCallback*),int,int,unsigned short,int);
extern "C" int WM_StartConnectEx(void (*)(const ParentCallback*), void*, int, int, int);
extern "C" int WM_SetEntry(...);
extern "C" int WM_SetGameInfo(...);
extern "C" int WM_PowerOff(void (*)(const WmCallback*));
extern "C" int WM_EndScan(void (*)(const WmCallback*));
extern "C" int WM_StartParent(void (*)(const ParentCallback*));

extern "C" const char data_0211b0dc[];
extern "C" int WM_EndDataSharing(...);
extern "C" void data_0211b100(...);
extern "C" void data_0211b10c(...);
extern "C" void data_0211b11c(...);
extern "C" void data_0211b130(...);
extern "C" void data_0211b150(...);
extern "C" void data_0211b160(...);
extern "C" void data_0211b180(...);
extern "C" void data_0211b18c(...);
extern "C" const char data_0211b1b4[];
extern "C" const char data_0211b1cc[];
extern "C" const char data_0211b214[];
extern "C" bool wifi_CheckWMResult(WirelessState* self, int result, int resetOnError, const void* diagnostic);
extern "C" void func_02093448(const WmCallback*);
extern "C" void func_02092528(WirelessState* self);
extern "C" int wifi_ErrorReset(WirelessState*);
extern "C" void func_0209338c(const WmCallback* status);
extern "C" void func_02093340(const WmCallback* status);
extern "C" void func_020934dc(const ScanCallback* status);
extern "C" void wifi_StartDataSharing(const WmCallback* status);
extern "C" void func_02093a1c(const WmCallback* status);
extern "C" void func_0209377c(const WmCallback* status);
extern "C" void func_020938e4(const WmCallback* status);


extern "C" unsigned short _ZN10WmBssEntry7getNumAEv(const void*);

extern "C" unsigned short _ZN10WmBssEntry7getNumBEv(const void*);

extern "C" const void* _ZN10WmBssEntry11getUserDataEv(const void*);
extern "C" int WM_StepDataSharing(void*,void*,void*);
extern "C" int WM_EndParent(void (*)(const WmCallback*));

extern "C" int WM_Reset(...);
extern "C" void MI_CpuFill8(void*,unsigned int,unsigned int);
extern "C" int WM_EndMP(...);
extern "C" unsigned int _ZN10WmBssEntry11getUserSizeEv(const void*);
extern "C" void data_0211b0d4(...);
extern "C" void* data_0211b0a4[];
extern "C" void* data_0211b0b4[];
extern "C" void* data_0211b0c4[];
extern "C" unsigned int func_0201f49c(void);
extern "C" void _ZN10WmBssEntry3setEPK9WmBssDescj(void*,const void*,unsigned int);
extern "C" int WM_PowerOn(void (*)(const WmCallback*));
extern "C" int WM_Disable(void (*)(const WmCallback*));
extern "C" int WM_StartScanEx(void (*)(const ScanCallback*),void*);
extern "C" int WM_StartMPEx(void (*)(const WmCallback*),void*,unsigned short,void*,unsigned short,int);
extern "C" const char data_0211b230[];
extern "C" void data_0211b244(...);
extern "C" const char data_0211b254[];
extern "C" const char data_0211b260[];
extern "C" int WM_Disconnect(void (*)(const WmCallback*),int);
extern "C" void func_0209a818(void*,unsigned short,const void*,const void*);
extern "C" int WM_StartDataSharing(void*,int,unsigned short,unsigned short,int);

extern "C" void data_0211b0f4(...);
extern "C" unsigned short func_0201f69c(void);
extern "C" void data_0211b144(...);
extern "C" void func_02015d0c(...);
extern "C" void data_0211b174(...);
extern "C" unsigned int func_0201f2e8(void);
extern "C" unsigned int func_0201f318(void);
extern "C" unsigned int func_02015528(unsigned int);
extern "C" void _ZN10WmBssEntry5clearEv(void*);
extern "C" void func_0209a854(void*);
extern "C" void func_0200c7b8(void*, unsigned int, unsigned int, ElementCtor, ElementDtor);
extern "C" void func_0200c868(void*, unsigned int, unsigned int, ElementDtor);
extern "C" void _ZdaPv(void*);
extern "C" unsigned int func_0201f50c(void);
extern "C" int _ZN10WmBssEntry7isValidEv(void*);
extern "C" void data_0211b19c(...);
extern "C" const char data_0211b1a8[];
extern "C" unsigned int func_0201f5d8(void);
extern "C" const char data_0211b1c0[];
extern "C" const char data_0211b1d8[];
extern "C" const char data_0211b224[];
extern "C" void* func_02020da4(void*,void*,int);
extern "C" const char data_0211b274[];
extern "C" WirelessState* GetWirelessSession(void);
extern "C" void func_02019dd4(void);
extern "C" const char data_0211b284[];
// Scan result descriptor (0xC0 bytes) and its game-info block, laid out as the ROM copies them.
struct WmGameInfo {
    unsigned short magicNumber;
    unsigned char  ver, platform;
    unsigned int   ggid;
    unsigned short tgid;
    unsigned char  userGameInfoLength;
    unsigned char  attribute;
    unsigned short parentMaxSize, childMaxSize;
    unsigned char  userGameInfo[112];
};
struct WmBssDesc {
    unsigned short length, rssi;
    unsigned char  bssid[6];
    unsigned short ssidLength;
    unsigned char  ssid[32];
    unsigned short capaInfo;
    unsigned short rateBasic, rateSupport;
    unsigned short beaconPeriod, dtimPeriod, channel, cfpPeriod, cfpMaxDuration;
    unsigned short gameInfoLength;
    unsigned short otherElementCount;
    WmGameInfo     gameInfo;
};
// One WmBssEntry (vtable 0x0211B09C): sixteen of them sit at +0xD04 of the session, 0xD0 apart.
struct WmBssEntryObj { void* vptr; WmBssDesc bss; unsigned char empty; unsigned char padc5[0xb]; };
#define WM_ENTRY(self, i) ((WmBssEntryObj*)((unsigned char*)(self) + 0x104 + 0xc00) + (i))
static inline int WmSameBssid(const unsigned char* a, const unsigned char* b)
{
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5];
}
struct Row28x { unsigned char b[0x28]; };
// rom: 0x02090ecc func_02090ecc
#define EXTERN_C_DECL extern "C"

extern "C" unsigned int func_02090ecc(const void* self)
{ return *(const unsigned char*)((const char*)self + 7388); }

// The 8-byte scoped IME guard { vptr, saved } (vtable Cls_0211b0cc, address point data_0211b0d4).
// The ROM inlines its ctor/dtor at every exit, including the dead volatile IME read before the
// restore (the out-of-line dtors live in s13_wifi.cpp / a22_guard.cpp).  Plain inline helpers, as
// in c6_02090c88.cpp: a C++ dtor would make mwcc emit an out-of-line copy this unit does not have.
struct WmImeGuard {
    const void* vptr;
    unsigned int saved;
};
// The original guard was polymorphic, so its object always lived on the stack; the raw[] member
// keeps mwcc from promoting this stand-in into registers.
union WmImeGuardSlot { WmImeGuard g; unsigned int raw[2]; };
static inline void WmImeGuard_enter(WmImeGuard* g)
{
    g->vptr = (const void*)data_0211b0d4;
    unsigned int saved = *(volatile unsigned short*)0x04000208;
    *(volatile unsigned short*)0x04000208 = 0;
    g->saved = saved;
}
// IME write that hands back the previous value; the guard's restore discards it.
static inline unsigned short WmSetIme(unsigned short v)
{
    unsigned short old = *(volatile unsigned short*)0x04000208;
    *(volatile unsigned short*)0x04000208 = v;
    return old;
}
static inline void WmImeGuard_leave(WmImeGuard* g)
{
    g->vptr = (const void*)data_0211b0d4;
    WmSetIme((unsigned short)g->saved);
}

// clz has no mwcc intrinsic: the ROM's clz (0x020915a0, 0x020925d8) shows these bodies used inline
// asm, and wifi_MeasureChannel's pool-loaded 0x64/0x14/0 constants are mwcc's inline-asm signature.
static inline unsigned int Clz(unsigned int v) { __asm { clz v, v } return v; }
static inline unsigned int Ctz(unsigned int v) { return 32 - Clz(~v & (v - 1)); }

// rom: 0x02090ed8 wifi_Enable
extern "C" int wifi_Enable(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 0) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (!Vram_TryLock()) { WmImeGuard_leave(&guard.g); return 0; }
    if (!wifi_CheckWMResult(self, WM_Enable(func_020932fc), 0, data_0211b0dc)) { WmImeGuard_leave(&guard.g); return 0; }
    self->state = 1;
    self->phase = 0;
    self->phaseFlag = 1;
    self->error = 0;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02090ff4 wifi_PowerOffReset
extern "C" int wifi_PowerOffReset(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state < 2) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (self->state == 2) {
        if (!wifi_CheckWMResult(self, WM_PowerOff(func_020933fc), 0, (const void*)data_0211b0e8)) {
            WmImeGuard_leave(&guard.g);
            return 0;
        }
        self->phase = 2;
    } else {
        if (self->state == 8 || self->state == 11)
            WM_EndDataSharing((unsigned char*)self + 0x1e0);
        if (!wifi_CheckWMResult(self, WM_Reset(func_02093448), 0, (const void*)data_0211b0f4)) {
            WmImeGuard_leave(&guard.g);
            return 0;
        }
        self->phase = 0;
    }
    self->phaseFlag = 1;
    self->state = 3;
    self->error = 0;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091184 wifi_Reset
extern "C" int wifi_Reset(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state < 2) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (self->state == 8 || self->state == 11)
        WM_EndDataSharing((unsigned char*)self + 0x1e0);
    if (!wifi_CheckWMResult(self, WM_Reset(func_02093448), 0, (const void*)data_0211b100)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->state = 13;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// Starts looking for parents on the allowed channels; with a bssid, only for that one. sameGameOnly keeps
// only parents of this game. Returns 0 when it can't start.
extern "C" int wifi_StartScanEx(WirelessState* self, unsigned char sameGameOnly, const unsigned char* bssid)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != WIRELESS_IDLE && self->state != WIRELESS_SCANNING) { WmImeGuard_leave(&guard.g); return 0; }
    if (wifi_IsBusy(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (self->channelMask == 0) { WmImeGuard_leave(&guard.g); return 0; }
    WirelessScanWork* work = (WirelessScanWork*)self;
    MI_CpuFill8(&work->param, 0, sizeof(work->param));
    work->param.scanBuf = work->scanBuffer;
    work->param.scanBufSize = WM_SCAN_BUFFER_SIZE;
    work->param.channelList = self->channelMask;
    work->param.maxChannelTime = WM_GetDispersionScanPeriod();
    if (bssid)
        MI_CpuCopy8(bssid, work->param.bssid, WM_BSSID_SIZE);
    else
        MI_CpuFill8(work->param.bssid, 0xff, WM_BSSID_SIZE);    // any parent
    work->param.scanType = WM_SCANTYPE_ACTIVE;
    work->param.ssidLength = 0;
    self->scanMode = sameGameOnly;
    if (!wifi_CheckWMResult(self, WM_StartScanEx(wifi_OnScan, &work->param), 0, (const void*)str_WM_StartScanEx)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->state = WIRELESS_SCAN_STARTING;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091464 func_02091464
extern "C" int func_02091464(WirelessState* self)
{
    volatile unsigned short* ime=(volatile unsigned short*)0x04000208;
    unsigned int saved=*ime;
    *ime=0;
    if(self->state!=5) {
        unsigned int unused=*ime;
        *ime=saved;
        return 0;
    }
    *(unsigned char*)((unsigned char*)self+0x1cb9)=1;
    unsigned int unused=*ime;
    *ime=saved;
    return 1;
}

// Start hosting a session for `players` consoles: measure how busy the first usable channel is (the
// host-starting state goes on from there) and fill in the beacon info (+0x20) and the parent
// parameters (+0x1A0). childSize is the data shared per console, without its 4-byte header; userData
// goes out with the beacon. Returns 0 when it can't start.
extern "C" int wifi_MeasureChannel(WirelessState* self, int players, int childSize, const void* userData,
                                   unsigned int userSize)
{
    WmImeGuardSlot guard;
    // The guard records IME before the TGID is made and only disables interrupts after it.
    guard.g.vptr = (const void*)WmImeGuard_vtable;
    guard.g.saved = *(volatile unsigned short*)0x04000208;
    unsigned short tgid = WM_GetNextTgid();
    guard.g.saved = WmSetIme(0);
    childSize += SHARED_HEADER_SIZE;
    if (self->state != WIRELESS_IDLE) { WmImeGuard_leave(&guard.g); return 0; }
    if (wifi_IsBusy(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (self->channelMask == 0) { WmImeGuard_leave(&guard.g); return 0; }  // no usable channel

    {
        // The children are at +0x1A04; the offset is split in two to match.
        unsigned char* base = (unsigned char*)self + 0x204;
        for (int i = 0; i < WIRELESS_MAX_CHILDREN; i++) WirelessChild_Clear(&((WirelessChild*)(base + 0x1800))[i]);
    }

    self->channel = Ctz(self->channelMask) + 1;
    self->measuredValue = CHANNEL_BUSY_MAX;
    if (!wifi_CheckWMResult(self, WM_MeasureChannel(wifi_OnMeasureChannel, 0, 0, (unsigned short)self->channel,
                                                    CHANNEL_MEASURE_TIME), 0,
                            (const void*)str_WM_MeasureChannel)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }

    unsigned char* session = (unsigned char*)self;
    ((WirelessBeaconInfo*)(session + 0x20))->magic = WIRELESS_INFO_MAGIC;
    ((WirelessBeaconInfo*)(session + 0x20))->maxPlayers = players - 1;
    ((WirelessBeaconInfo*)(session + 0x20))->players = 0;
    if (userData) MI_CpuCopy8(userData, ((WirelessBeaconInfo*)(session + 0x20))->userData, userSize);

    MI_CpuFill8(session + 0x1a0, 0, sizeof(WmParentParam));
    ((WmParentParam*)(session + 0x1a0))->userGameInfo = session + 0x20;
    ((WmParentParam*)(session + 0x1a0))->userGameInfoLength = userSize + 8;  // with the magic and the counts
    ((WmParentParam*)(session + 0x1a0))->ggid = WIRELESS_GGID;
    ((WmParentParam*)(session + 0x1a0))->tgid = tgid;
    ((WmParentParam*)(session + 0x1a0))->entryFlag = 1;
    ((WmParentParam*)(session + 0x1a0))->maxEntry = players - 1;
    ((WmParentParam*)(session + 0x1a0))->multiBootFlag = 0;
    ((WmParentParam*)(session + 0x1a0))->keySharingFlag = 0;
    ((WmParentParam*)(session + 0x1a0))->continuousFlag = 0;
    ((WmParentParam*)(session + 0x1a0))->beaconPeriod = WM_GetDispersionBeaconPeriod();
    ((WmParentParam*)(session + 0x1a0))->channel = 0;  // set by wifi_OnMeasureChannel
    ((WmParentParam*)(session + 0x1a0))->parentMaxSize = childSize * players + 4;
    ((WmParentParam*)(session + 0x1a0))->childMaxSize = childSize;

    self->unknown3 = tgid;
    self->stateFlag = 1;  // accepting children
    self->parameter = childSize;
    self->state = WIRELESS_HOST_STARTING;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091738 wifi_EndSharingAndMP
extern "C" int wifi_EndSharingAndMP(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 8) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (!wifi_CheckWMResult(self, WM_EndDataSharing((unsigned char*)self + 0x1e0), 0, (const void*)data_0211b130)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    if (!wifi_CheckWMResult(self, WM_EndMP(func_02093a1c), 0, (const void*)data_0211b144)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->state = 9;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// Join the parent of a scan entry as a child, sending it `ssid`: start the connection, then mirror
// the parent's game info into this session's beacon info (+0x20) and parent parameters (+0x1A0).
// childSize is the data shared per console, without its 4-byte header. Returns 0 when it can't start.
extern "C" int wifi_StartConnect(WirelessState* self, const WmBssEntryObj* entry, int childSize, int ssid)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 2) { WmImeGuard_leave(&guard.g); return 0; }        // not idle
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }     // a WM request is in progress
    if (self->channelMask == 0) { WmImeGuard_leave(&guard.g); return 0; }  // no usable channel
    unsigned char* session = (unsigned char*)self;
    *(WmBssDesc*)(session + 0xa00) = entry->bss;
    self->error = 0xff;  // connecting, no result yet
    if (!wifi_CheckWMResult(self, WM_StartConnectEx(func_020937c8, session + 0xa00, ssid, 1, 0), 0,
                            (const void*)data_0211b150)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    MI_CpuFill8(session + 0x1a0, 0, 0x40);

    // Beacon info: magic, player limit and player count (both minus one), user data.
    *(unsigned int*)(session + 0x20) = 0x464e4b;  // "KNF"
    *(unsigned short*)(session + 0x24) = _ZN10WmBssEntry7getNumAEv(entry) - 1;
    *(unsigned short*)(session + 0x26) = _ZN10WmBssEntry7getNumBEv(entry) - 1;
    func_02015d0c(_ZN10WmBssEntry11getUserDataEv(entry), session + 0x28, _ZN10WmBssEntry11getUserSizeEv(entry));

    // Parent parameters, laid out as the SDK's WMParentParam.
    *(const void**)(session + 0x1a0) = _ZN10WmBssEntry11getUserDataEv(entry);
    *(unsigned short*)(session + 0x1a4) = _ZN10WmBssEntry11getUserSizeEv(entry);
    *(unsigned int*)(session + 0x1a8) = entry->bss.gameInfo.ggid;
    *(unsigned short*)(session + 0x1ac) = entry->bss.gameInfo.tgid;
    *(unsigned short*)(session + 0x1ae) = (entry->bss.gameInfo.attribute & 1) ? 1 : 0;  // accepts children
    *(unsigned short*)(session + 0x1b0) = *(unsigned short*)(session + 0x24);           // most children
    *(unsigned short*)(session + 0x1b2) = (entry->bss.gameInfo.attribute & 2) ? 1 : 0;  // multiboot
    *(unsigned short*)(session + 0x1b4) = 0;  // key sharing
    *(unsigned short*)(session + 0x1b6) = 0;  // continuous transfer
    *(unsigned short*)(session + 0x1b8) = 0;  // beacon period
    *(unsigned short*)(session + 0x1d2) = 0;  // channel
    *(unsigned short*)(session + 0x1d4) = entry->bss.gameInfo.parentMaxSize;
    *(unsigned short*)(session + 0x1d6) = entry->bss.gameInfo.childMaxSize;

    self->parameter = childSize + 4;
    self->state = 10;  // joining
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091ba0 wifi_EndSharingAndMP_2
extern "C" int wifi_EndSharingAndMP_2(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 11) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    if (!wifi_CheckWMResult(self, WM_EndDataSharing((unsigned char*)self + 0x1e0), 0, (const void*)data_0211b160)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    if (!wifi_CheckWMResult(self, WM_EndMP(func_02093a1c), 0, (const void*)data_0211b174)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->state = 12;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091cd8 func_02091cd8
extern "C" unsigned int func_02091cd8(WirelessState* self)
{
    volatile unsigned short* ime=(volatile unsigned short*)0x04000208;
    unsigned int saved=*ime;
    int state=self->state;
    *ime=0;
    if(state==10) {
        unsigned int unused=*ime;
        *ime=saved;
        return 255;
    }
    if(state==11) {
        unsigned int unused=*ime;
        *ime=saved;
        return 1;
    }
    if(state==2) {
        unsigned int unused=*ime;
        *ime=saved;
        return *(unsigned int*)((unsigned char*)self+0x1ce4);
    }
    unsigned int unused=*ime;
    *ime=saved;
    return 0;
}

// rom: 0x02091d38 func_02091d38
extern "C" int func_02091d38(void)
{ return 0x10; }

// rom: 0x02091d40 func_02091d40
// No call in between, so the original guard object lived in registers here.
extern "C" void* func_02091d40(const WirelessState* self, int i)
{
    WmImeGuard guard;
    WmImeGuard_enter(&guard);
    const WmBssEntryObj* entry = WM_ENTRY(self, i);
    if (entry->empty) { WmImeGuard_leave(&guard); return 0; }
    WmImeGuard_leave(&guard);
    return (void*)entry;
}

// rom: 0x02091d84 wifi_SetEntry
extern "C" int wifi_SetEntry(WirelessState* self, unsigned char value)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 8) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    self->stateFlag = value;
    if (!wifi_CheckWMResult(self, WM_SetEntry(Actor_touch, value), 0, (const void*)data_0211b180)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02091e7c func_02091e7c
extern "C" unsigned int func_02091e7c(WirelessState* self)
{
    volatile unsigned short* ime=(volatile unsigned short*)0x04000208;
    unsigned int saved=*ime;
    int state=self->state;
    *ime=0;
    if(state!=8) {
        unsigned int unused=*ime;
        *ime=saved;
        return 0;
    }
    unsigned int unused=*ime;
    unsigned int result=self->stateFlag;
    *ime=saved;
    return result;
}

// rom: 0x02091eb4 wifi_SetGameInfo
extern "C" int wifi_SetGameInfo(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 8) { WmImeGuard_leave(&guard.g); return 0; }
    if (func_02090ecc(self)) { WmImeGuard_leave(&guard.g); return 0; }
    unsigned char* bytes = (unsigned char*)self;
    *(unsigned int*)(bytes + 0x20) = 0x464e4b;
    *(unsigned short*)(bytes + 0x24) = *(unsigned short*)(bytes + 0x1b0);
    *(unsigned short*)(bytes + 0x26) = func_020922d0(self) - 1;
    int hasExtra = 0;
    if (*(unsigned short*)(bytes + 0x1ae) != 0) hasExtra = 1;
    if (!wifi_CheckWMResult(self, WM_SetGameInfo(func_02093adc, bytes + 0x20, *(unsigned short*)(bytes + 0x1a4),
                                                 REGW(0x800602, 0x401345, 0x1590), self->unknown3, (unsigned char)hasExtra),
                            0, (const void*)data_0211b18c)) {
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x0209200c func_0209200c
extern "C" int func_0209200c(const WirelessState* self)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned short saved = *ime;
    *ime = 0;
    int state = self->state;
    if (state != 8 && state != 11) {
        unsigned short current = *ime;
        *ime = saved;
        return 0;
    }
    unsigned short current = *ime;
    int result = self->parameter;
    *ime = saved;
    return result - 4;
}

// rom: 0x0209205c Cls_0211b0cc__vptr_user12
extern "C" void Cls_0211b0cc__vptr_user12(WirelessState* self, const void* data)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 8 && self->state != 11) { WmImeGuard_leave(&guard.g); return; }
    unsigned char* bytes = (unsigned char*)self;
    *(unsigned short*)(bytes + 0xa0) = func_0201f318() | 1;
    *(unsigned short*)(bytes + 0xa2) = 0;
    func_02015d0c(data, bytes + 0xa4, self->parameter - 4);
    WmImeGuard_leave(&guard.g);
}

// rom: 0x02092100 func_02092100
extern "C" void* func_02092100(const WirelessState* self, int i)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned short saved = *ime;
    *ime = 0;
    int state = self->state;
    if (state != 8 && state != 11) {
        unsigned short current = *ime;
        *ime = saved;
        return 0;
    }
    char* p = *(char**)((const char*)self + 0x1c5c + i * 4);
    if (p == 0) {
        unsigned short current = *ime;
        *ime = saved;
        return 0;
    }
    unsigned short current = *ime;
    *ime = saved;
    return p + 4;
}

// rom: 0x02092168 func_02092168
extern "C" unsigned int func_02092168(const WirelessState* self)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned short saved = *ime;
    *ime = 0;
    int state = self->state;
    if (state != 8 && state != 11) {
        unsigned short current = *ime;
        *ime = saved;
        return 0;
    }
    unsigned short current = *ime;
    unsigned short result = *(const unsigned short*)((const char*)self + 0x1ce0);
    *ime = saved;
    return result;
}

// rom: 0x020921b0 func_020921b0
extern "C" unsigned int func_020921b0(const void* self)
{ return *(const unsigned char*)((const char*)self + 7389); }

// rom: 0x020921bc Cls_0211b0cc__vptr_user13
extern "C" int Cls_0211b0cc__vptr_user13(const WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    if (self->state != 8 && self->state != 11) { WmImeGuard_leave(&guard.g); return -1; }
    int result = func_0201f2e8();
    WmImeGuard_leave(&guard.g);
    return result;
}

// rom: 0x02092234 Cls_0211b0cc__vptr_user14
extern "C" unsigned short Cls_0211b0cc__vptr_user14(const void* object)
{
    const WirelessState* self = (const WirelessState*)object;
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    int state = self->state;
    if (state == 8) {
        unsigned short result = func_0201f318() | 1;
        WmImeGuard_leave(&guard.g);
        return result;
    }
    if (state == 11) {
        unsigned short result = *(const unsigned short*)((const unsigned char*)self + 0x1cde);
        WmImeGuard_leave(&guard.g);
        return result;
    }
    WmImeGuard_leave(&guard.g);
    return 0;
}

// rom: 0x020922d0 func_020922d0
extern "C" unsigned int func_020922d0(void* self)
{
    return func_02015528(Cls_0211b0cc__vptr_user14(self));
}

// rom: 0x020922e0 func_020922e0
extern "C" unsigned int func_020922e0(void)
{
    return _Z14R1e_ChannelTagv();
}

// rom: 0x020922ec Cls_0211b09c_vf00
extern "C" void Cls_0211b09c_vf00(void*)
{ }

// rom: 0x020922f0 Cls_0211b09c__ct
extern "C" void* Cls_0211b09c__ct(void* self)
{
    *(void***)self = data_0211b0a4;
    _ZN10WmBssEntry5clearEv(self);
    return self;
}

// rom: 0x02092310 Cls_0211b0ac__ct
extern "C" void* Cls_0211b0ac__ct(void* self)
{
    *(void***)self = data_0211b0b4;
    func_0209a854(self);
    return self;
}

// rom: 0x02092330 Cls_0211b0ac_vf00
extern "C" void Cls_0211b0ac_vf00(void*)
{ }

// rom: 0x02092334 Wm_ctor
extern "C" void* Wm_ctor(void* self)
{
    *(void***)self = data_0211b0c4;
    // Sixteen scan-result entries followed by fifteen connection slots.
    func_0200c7b8((char*)self + 0xd04, 16, 0xd0, Cls_0211b09c__ct, Cls_0211b09c_vf00);
    func_0200c7b8((char*)self + 0x1a04, 15, 0x28, Cls_0211b0ac__ct, Cls_0211b0ac_vf00);
    *(void**)((char*)self + 0x1c9c) = 0;
    return self;
}

// rom: 0x020923b4 Cls_0211b0bc_vf00
extern "C" void* Cls_0211b0bc_vf00(void* self)
{
    func_0200c868((char*)self + 0x1a04, 15, 0x28, Cls_0211b0ac_vf00);
    func_0200c868((char*)self + 0xd04, 16, 0xd0, Cls_0211b09c_vf00);
    return self;
}

// rom: 0x020923fc Cls_0211b0bc_vf01
extern "C" void* Cls_0211b0bc_vf01(void* self)
{
    func_0200c868((char*)self + 0x1a04, 15, 0x28, Cls_0211b0ac_vf00);
    func_0200c868((char*)self + 0xd04, 16, 0xd0, Cls_0211b09c_vf00);
    _ZdaPv(self);
    return self;
}

// rom: 0x0209244c func_0209244c
extern "C" bool func_0209244c(WirelessState* self)
{
    WirelessBuffers* buffers=(WirelessBuffers*)self;
    func_02092528(self);
    unsigned int size=func_0201f49c();
    buffers->secondSize=size;
    if(size==0||size>0x200) {
        func_02092528(self);
        return false;
    }
    buffers->second=buffers->allocator->allocate(size,32);
    if(!buffers->second) {
        func_02019dd4();
        func_02092528(self);
        return false;
    }
    size=func_0201f50c();
    buffers->firstSize=size;
    if(size==0||size>0x400) {
        func_02092528(self);
        return false;
    }
    buffers->first=buffers->allocator->allocate(size,32);
    if(buffers->first) return true;
    func_02019dd4();
    func_02092528(self);
    return false;
}

// rom: 0x02092528 func_02092528
extern "C" void func_02092528(WirelessState* self)
{
    WirelessBuffers* buffers=(WirelessBuffers*)self;
    if(buffers->second) buffers->allocator->release(buffers->second);
    buffers->second=0;
    buffers->secondSize=0;
    if(buffers->first) buffers->allocator->release(buffers->first);
    buffers->first=0;
    buffers->firstSize=0;
}


// Advance to the next channel (1-based) enabled in channelMask above the current one; 0 when none.
// rom: 0x02092590 func_02092590
extern "C" void func_02092590(WirelessState* self)
{
    unsigned int mask = self->channelMask & (unsigned short)~((1 << self->channel) - 1);
    if (mask == 0) {
        self->channel = 0;
        return;
    }
    self->channel = Ctz(mask) + 1;
}

// rom: 0x020925e8 Cls_0211b09c__vptr_user1
// A scan result: build a temporary entry from the descriptor and, when filtering is on, keep it
// only if it is valid, flagged as ours and carries our GGID.  Then refresh the slot already holding
// that BSSID, or else the first empty slot.
extern "C" void Cls_0211b09c__vptr_user1(WirelessState* self, const void* desc, unsigned int len)
{
    WmBssEntryObj e;
    int i;
    int freeSlot;
    e.vptr = data_0211b0a4;
    _ZN10WmBssEntry5clearEv(&e);
    _ZN10WmBssEntry3setEPK9WmBssDescj(&e, desc, len);
    freeSlot = -1;
    if (self->scanMode) {
        if (!_ZN10WmBssEntry7isValidEv(&e)) return;
        if (!(e.bss.gameInfo.attribute & 1)) return;
        if ((e.bss.gameInfo.attribute & 2) || e.bss.gameInfo.ggid != REGW(0x800602, 0x401345, 0x1590)) return;
    }
    for (i = 0; i < 16; i++) {
        if (((WmBssEntryObj*)((unsigned char*)self + 0xd04))[i].empty) {
            if (freeSlot < 0) freeSlot = i;
        } else {
            WmBssEntryObj* ent = WM_ENTRY(self, i);
            if (WmSameBssid(ent->bss.bssid, e.bss.bssid)) {
                _ZN10WmBssEntry3setEPK9WmBssDescj(ent, desc, len);
                return;
            }
        }
    }
    if (freeSlot < 0) return;
    _ZN10WmBssEntry3setEPK9WmBssDescj(WM_ENTRY(self, freeSlot), desc, len);
}

// rom: 0x02092758 wifi_CheckWMResult
extern "C" bool wifi_CheckWMResult(WirelessState* self, int result, int resetOnError, const void* diagnostic)
{
    if (result == 6 || (unsigned int)(result - 3) <= 1) { wifi_ErrorReset(self); return false; }
    if (result == 8) { self->state = 15; self->phase = 0; return false; }
    if (result == 1) { if (resetOnError) wifi_ErrorReset(self); return false; }
    return true;
}

// rom: 0x020927c0 func_020927c0
extern "C" bool func_020927c0(WirelessState* self, const WmCallback* status)
{
    unsigned short result = status->result;
    if (result == 6 || (unsigned short)(result + 0xfffd) <= 1) { self->phase = -999; return false; }
    if (result == 8) { self->phase = -1000; return false; }
    return true;
}

// rom: 0x02092820 wifi_ErrorReset
extern "C" int wifi_ErrorReset(WirelessState* self)
{
    WmImeGuardSlot guard;
    WmImeGuard_enter(&guard.g);
    int state = self->state;
    self->phaseFlag = 0;
    if (state < 2) {
        func_02019dd4();
        self->state = 14;
        self->phase = 0;
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    if (state == 8 || state == 11)
        WM_EndDataSharing((unsigned char*)self + 0x1e0);
    if (!wifi_CheckWMResult(self, WM_Reset(func_02093448), 0, (const void*)data_0211b19c)) {
        self->state = 14;
        self->phase = 0;
        WmImeGuard_leave(&guard.g);
        return 0;
    }
    self->state = 13;
    self->phase = 0;
    self->phaseFlag = 1;
    WmImeGuard_leave(&guard.g);
    return 1;
}

// rom: 0x02092940 func_02092940
extern "C" void func_02092940(void)
{ }

// rom: 0x02092944 wifi_PowerOn
extern "C" void wifi_PowerOn(WirelessState* self)
{
    switch(self->phase) {
        case 0: break;
        case 1: if(wifi_CheckWMResult(self,WM_PowerOn(func_0209338c),0,(const void*)data_0211b1a8)) self->phase=2;
        break;
        case 2: break;
        case 3: self->state=2;
        self->phase=0;
        self->phaseFlag=0;
        break;
        case 4: break;
        case 5: self->state=0;
        self->phase=0;
        self->phaseFlag=0;
        break;
        default: break;
    }
}

// rom: 0x020929dc func_020929dc
extern "C" void func_020929dc(WirelessState* self)
{
    self->channelMask = func_0201f5d8();
}

// rom: 0x020929f4 wifi_PowerOffDisable
extern "C" void wifi_PowerOffDisable(WirelessState* self)
{
    switch(self->phase) {
        case 0: break;
        case 1: if(wifi_CheckWMResult(self,WM_PowerOff(func_020933fc),0,(const void*)data_0211b1b4)) self->phase=2;
        break;
        case 2: break;
        case 3: if(wifi_CheckWMResult(self,WM_Disable(func_02093340),0,(const void*)data_0211b1c0)) self->phase=4;
        break;
        case 4: break;
        case 5: self->state=0;
        self->phase=0;
        self->phaseFlag=0;
        break;
        default: break;
    }
}

// rom: 0x02092aac func_02092aac
extern "C" void func_02092aac(WirelessState* self)
{
    if (self->phase == 0) return;
    if (self->phase == 1) { self->state = 5; self->phase = 0; self->phaseFlag = 0; }
}

// rom: 0x02092ad8 wifi_EndScanStartScan
extern "C" void wifi_EndScanStartScan(WirelessState* self)
{
    // Select the largest value across16 scan descriptors and either finish a cancelled scan or queue another scan; named scanCancelled preserves shared object-base addressing.
    if (self->phase == 1)
        return;
    self->unknown = 0;
    for (int i = 0; i < 16; ++i)
    {
        int value = *(int *)((unsigned char *)self + 0xdcc + i * 208);
        if (self->unknown < value)
            self->unknown = value;
    }
    if (self->scanCancelled)
    {
        self->scanCancelled = 0;
        if (!wifi_CheckWMResult(self, WM_EndScan(func_02093584), 0, (const void *)data_0211b1cc))
        {
            wifi_ErrorReset(self);
            return;
        }
        self->state = 6;
        self->phaseFlag = 1;
        self->phase = 0;
    }
    else
    {
        if (!wifi_CheckWMResult(self, WM_StartScanEx(func_020934dc, (unsigned char *)self + 0xcc0), 0,
                                (const void *)data_0211b1d8))
        {
            wifi_ErrorReset(self);
            return;
        }
        self->state = 5;
        self->phase = 1;
        self->phaseFlag = 0;
    }
}

// rom: 0x02092be0 func_02092be0
extern "C" void func_02092be0(WirelessState* self)
{
    if (self->phase == 0) return;
    if (self->phase == 1) { self->state = 2; self->phase = 0; self->phaseFlag = 0; }
}

// Runs the next step of becoming a parent (WIRELESS_HOST_STARTING): measures how busy each allowed channel is, so
// that the quietest is used, sets the parent's parameters, starts it, and starts MP communication with data sharing.
// Then the session is WIRELESS_HOSTING. If a WM call can't be made the session is reset.
// rom: 0x02092c0c wifi_ParentStart
extern "C" void wifi_ParentStart(WirelessState* self)
{
    WirelessMpBuffers *buffers = (WirelessMpBuffers *)self;
    switch (self->phase)
    {
    case HOST_WAIT_MEASURE:
        break;
    case HOST_MEASURE_NEXT:
        wifi_NextAllowedChannel(self);
        if (self->channel > 0)
        {
            if (wifi_CheckWMResult(self,
                                   WM_MeasureChannel(wifi_OnMeasureChannel, 0, 0, (unsigned short)self->channel,
                                                     CHANNEL_MEASURE_TIME),
                                   0, (const void *)str_WM_MeasureChannel_2))
                self->phase = HOST_WAIT_MEASURE;
            else
                wifi_ErrorReset(self);
            return;
        }
        if (wifi_CheckWMResult(self, WM_SetParentParameter(wifi_OnSetParentParameter, WIRELESS_PARENT_PARAM(self)), 0,
                               (const void *)str_WM_SetParentParameter))
            self->phase = HOST_WAIT_PARAMETER;
        else
            wifi_ErrorReset(self);
        return;
    case HOST_WAIT_PARAMETER:
        break;
    case HOST_START_PARENT:
        if (wifi_CheckWMResult(self, WM_StartParent(wifi_OnParentEvent), 0, (const void *)str_WM_StartParent))
            self->phase = HOST_WAIT_PARENT;
        else
            wifi_ErrorReset(self);
        return;
    case HOST_WAIT_PARENT:
        break;
    case HOST_START_MP:
        if (wifi_AllocateMpBuffers(self))
        {
            if (wifi_CheckWMResult(self,
                                   WM_StartMPEx(wifi_OnStartMP, buffers->receiveBuffer,
                                                (unsigned short)buffers->receiveBufferSize, buffers->sendBuffer,
                                                (unsigned short)buffers->sendBufferSize, WM_MP_ONCE_PER_FRAME),
                                   0, (const void *)str_WM_StartMP))
                self->phase = HOST_WAIT_MP;
            else
                wifi_ErrorReset(self);
            return;
        }
        wifi_ErrorReset(self);
        return;
    case HOST_WAIT_MP:
        break;
    case HOST_READY:
        self->state = WIRELESS_HOSTING;
        self->phase = 0;
        self->phaseFlag = 0;
        break;
    default:
        break;
    }
}

// rom: 0x02092e0c wifi_StepDataSharing
extern "C" void wifi_StepDataSharing(WirelessState* self)
{
    // Submit one data-sharing step and track the received peer mask; distinguish no-data result5 from received data and errors while advancing asynchronous phase.
    func_0201f318();
    switch (self->phase)
    {
    case 0:
    {
        MI_CpuFill8((unsigned char *)self + 0x1c5c, 0, 64);
        self->receivedMask = 0;
        int result = WM_StepDataSharing((unsigned char *)self + 0x1e0, (unsigned char *)self + 0xa0,
                                        (unsigned char *)self + 0xac0);
        if (!wifi_CheckWMResult(self, result, 0, (const void *)data_0211b230))
        {
            self->phase = 1;
            return;
        }
        if (result == 5)
        {
            self->dataPending = 1;
            return;
        }
        self->receivedMask = *(unsigned short *)((unsigned char *)self + 0xac2);
        for (unsigned short i = 0; i < *(unsigned short *)((unsigned char *)self + 0x1b0) + 1; ++i)
        {
            if (self->receivedMask & (1 << i))
            {
                void *entry = func_02020da4((unsigned char *)self + 0x1e0, (unsigned char *)self + 0xac0, i);
                ((SharedPeerTable *)self)->peer[i] = entry;
            }
        }

        break;
    }
    case 1:
        wifi_ErrorReset(self);
        break;
    default:
        break;
    }
}

// rom: 0x02092f24 wifi_EndParent
// Parent teardown: phase 1 ends the parent (and resets on error); phase 3 clears the fifteen
// 0x28-byte child records at +0x1A04 and drops back to state 2.
extern "C" void wifi_EndParent(WirelessState* self)
{
    switch (self->phase) {
    case 0: break;
    case 1:
        func_02092528(self);
        if (wifi_CheckWMResult(self, WM_EndParent(func_0209377c), 0, (const void*)data_0211b244)) self->phase = 2;
        else wifi_ErrorReset(self);
        break;
    case 2: break;
    case 3:
        { unsigned char* p = (unsigned char*)self + 0x204; for (int j = 0; j < 15; j++) func_0209a854(&((Row28x*)(p + 0x1800))[j]); }
        self->state = 2;
        self->phase = 0;
        self->phaseFlag = 0;
        break;
    }
}

// rom: 0x02092fd8 wifi_StartMP
extern "C" void wifi_StartMP(WirelessState* self)
{
    // Queue MP using the two allocated wireless buffers; combine peer bitmap with local WM id and complete transition to state11.
    WirelessBuffers *buffers = (WirelessBuffers *)self;
    switch (self->phase)
    {
    case 0:
        break;
    case 1:
        if (func_0209244c(self))
        {
            if (wifi_CheckWMResult(self,
                                   WM_StartMPEx(wifi_StartDataSharing, buffers->first,
                                                (unsigned short)buffers->firstSize, buffers->second,
                                                (unsigned short)buffers->secondSize, 1),
                                   0, (const void *)data_0211b254))
                self->phase = 2;
            else
                wifi_ErrorReset(self);
            return;
        }
        wifi_ErrorReset(self);
        return;
    case 2:
        break;
    case 3:
    {
        unsigned int mask = func_0201f318();
        unsigned int id = func_0201f2e8();
        *(unsigned short *)((unsigned char *)self + 0x1cde) = mask | (1 << id);
        self->state = 11;
        self->phase = 0;
        self->phaseFlag = 0;
        break;
    }
    default:
        break;
    }
}

// rom: 0x020930d8 wifi_StepDataSharing_2
extern "C" void wifi_StepDataSharing_2(WirelessState* self)
{
    // Step active multiplayer data sharing with peer and received masks; mark pending data and report unexpected WM errors.
    switch (self->phase)
    {
    case 0:
    {
        MI_CpuFill8((unsigned char *)self + 0x1c5c, 0, 64);
        self->receivedMask = 0;
        int result = WM_StepDataSharing((unsigned char *)self + 0x1e0, (unsigned char *)self + 0xa0,
                                        (unsigned char *)self + 0xac0);
        if (!wifi_CheckWMResult(self, result, 0, (const void *)data_0211b260))
        {
            self->phase = 1;
            return;
        }
        if (result == 5)
        {
            self->dataPending = 1;
            return;
        }
        self->receivedMask = *(unsigned short *)((unsigned char *)self + 0xac2);
        for (unsigned short i = 0; i < *(unsigned short *)((unsigned char *)self + 0x1b0) + 1; ++i)
        {
            if (self->receivedMask & (1 << i))
            {
                void *entry = func_02020da4((unsigned char *)self + 0x1e0, (unsigned char *)self + 0xac0, i);
                ((SharedPeerTable *)self)->peer[i] = entry;
            }
        }
        if (((SharedPeerTable *)self)->peer[0])
            self->peerMask = *(unsigned short *)((SharedPeerTable *)self)->peer[0];
        break;
    }
    case 1:
        wifi_ErrorReset(self);
        break;
    default:
        break;
    }
}

// rom: 0x02093200 wifi_Disconnect
extern "C" void wifi_Disconnect(WirelessState* self)
{
    switch(self->phase) {
        case 0: break;
        case 1: func_02092528(self);
        if(wifi_CheckWMResult(self,WM_Disconnect(func_020938e4,0),0,(const void*)data_0211b274)) self->phase=2;
        else wifi_ErrorReset(self);
        break;
        case 2: break;
        case 3: self->state=2;
        self->phase=0;
        self->phaseFlag=0;
        break;
        default: break;
    }
}

// rom: 0x02093294 func_02093294
extern "C" void func_02093294(WirelessState* self)
{
    if (self->phase != 9999)
        return;

    unsigned char* entries = (unsigned char*)self + 0x204;
    entries += 0x1800;
    int index = 0;
    while (index < 15) {
        func_0209a854(entries + index * 40);
        ++index;
    }

    self->state = 2;
    self->phase = 0;
    self->phaseFlag = 0;
}

// rom: 0x020932f4 func_020932f4
extern "C" void func_020932f4(void)
{ }

// rom: 0x020932f8 func_020932f8
extern "C" void func_020932f8(void)
{ }

// rom: 0x020932fc func_020932fc
extern "C" void func_020932fc(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = 5;
}

// rom: 0x02093340 func_02093340
extern "C" void func_02093340(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x0209338c func_0209338c
extern "C" void func_0209338c(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) {
     self->channelMask = func_0201f5d8();
     if (self->channelMask == 0) self->phase = 5;
     ++self->phase;
    } else self->phase = 5;
}

// rom: 0x020933fc func_020933fc
extern "C" void func_020933fc(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x02093448 func_02093448
extern "C" void func_02093448(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    switch (status->result) {
    case 0:
        if (self->state == 13)
            self->phase = 9999;
        else
            self->phase++;
        break;
    case 1:
        self->phase = -999;
        break;
    case 8:
        self->phase = -1000;
        break;
    default:
        func_02019dd4();
        self->phase = -999;
        break;
    }
}

// rom: 0x020934dc func_020934dc
extern "C" void func_020934dc(const ScanCallback* status)
{
    WirelessState* self=GetWirelessSession();
    if(!func_020927c0(self,(const WmCallback*)status)) return;
    if(status->result==1) {
        self->phase=-999;
        return;
    }
    if(status->event==4) {
        ++self->phase;
        return;
    }
    if(status->event!=5) return;
    int count=status->count;
    for(int i=0;i<count;++i) Cls_0211b09c__vptr_user1(self,(void*)status->entries[i],status->ids[i]);
    ++self->phase;
}

// rom: 0x02093584 func_02093584
extern "C" void func_02093584(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x020935d0 func_020935d0
extern "C" void func_020935d0(const ChannelMeasureCallback* status)
{
    WirelessState* self=GetWirelessSession();
    if(!func_020927c0(self,(const WmCallback*)status)) return;
    if(status->result==0) {
        unsigned short value=status->measuredValue;
        if(value<self->measuredValue) {
            self->measuredValue=value;
            *(unsigned short*)((unsigned char*)self+0x1d2)=status->channel;
        }
        ++self->phase;
    } else self->phase=-999;
}

// rom: 0x02093644 func_02093644
extern "C" void func_02093644(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x02093690 func_02093690
extern "C" void func_02093690(const ParentCallback* status)
{
    WirelessState* self=GetWirelessSession();
    if(!func_020927c0(self,(const WmCallback*)status)) return;
    if(status->result==1) {
        self->phase=-999;
        return;
    }
    switch(status->event) {
        case 0: ++self->phase;
        break;
        case 7: func_0209a818((unsigned char*)self+0x1a04+(status->id-1)*40,status->id,status->keys,status->payload);
        break;
        case 9: func_0209a854((unsigned char*)self+0x1a04+(status->id-1)*40);
        break;
        case 26: func_0209a854((unsigned char*)self+0x1a04+(status->id-1)*40);
        break;
        default:break;
    }
}

// rom: 0x0209377c func_0209377c
extern "C" void func_0209377c(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x020937c8 func_020937c8
extern "C" void func_020937c8(const ParentCallback* status)
{
    WirelessState* self=GetWirelessSession();
    if(!func_020927c0(self,(const WmCallback*)status)) {
        self->error=5;
        return;
    }
    unsigned short result=status->result;
    if(result==1) {
        self->error=5;
        self->phase=-999;
        return;
    }
    switch(status->event) {
        case 6: switch(result) {
            case 0: return;
            case 11: self->error=3;
            self->phase=-999;
            break;
            case 12:self->error=2;
            self->phase=-999;
            break;
            default:break;
        }break;
        case 7:++self->phase;
        break;
        case 9:if(*(const unsigned short*)((const unsigned char*)status+12)==19) self->error=3;
        else self->error=4;
        self->phase=-999;
        break;
        case 26:self->error=4;
        break;
        default:break;
    }
}

// rom: 0x020938e4 func_020938e4
extern "C" void func_020938e4(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}

// rom: 0x02093930 wifi_StartDataSharing
extern "C" void wifi_StartDataSharing(const WmCallback* status)
{
    // Handle MP-start callback, derive the mask from the configured peer count, and start data sharing; shared failure label preserves exact native branch layout.
    WirelessState *self = GetWirelessSession();
    if (!func_020927c0(self, status))
    {
        self->error = 5;
        return;
    }
    unsigned short result = status->result;
    if (result == 1)
    {
        self->error = 5;
        self->phase = -999;
        return;
    }
    if (((const unsigned short *)status)[2] != 10 || result != 0)
        return;
    unsigned short mask =
        (unsigned short)((1 << (*(unsigned short *)((unsigned char *)self + 0x1b0) + 1)) - 1);
    if (!wifi_CheckWMResult(
            self,
            WM_StartDataSharing((unsigned char *)self + 0x1e0, 12, mask, (unsigned short)self->parameter, 1),
            0, (const void *)data_0211b284))
        goto fail;
    self->error = 1;
    ++self->phase;
    return;
fail:
    self->error = 5;
    self->phase = -999;
}

// rom: 0x02093a1c func_02093a1c
extern "C" void func_02093a1c(const WmCallback* status)
{
    WirelessState* self = GetWirelessSession();
    if (!func_020927c0(self, status)) return;
    if (status->result == 0) ++self->phase;
    else self->phase = -999;
}
