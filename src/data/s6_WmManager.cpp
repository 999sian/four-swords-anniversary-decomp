// rom: 0x020909c8 _Z12getWmManagerv
// rom: 0x02090a1c _ZN9WmManager4initEP6WmHeapi
#include "s6_WmManager.h"
#include "../region.h"
extern "C" void MI_CpuFill8(void*, unsigned, unsigned); // 0x02015b94
extern "C" int SdatLoad(void* buf, int arg);   // 0x0201e94c, returns 0 on success
extern "C" WmManager* Wm_ctor(WmManager*);   // WmManager::WmManager 0x02092334
extern "C" WmManager* Cls_0211b0bc_vf00(WmManager*); // WmManager::~WmManager 0x020923b4
// Same runtime registration layout as src/carve/g_0200c574.cpp. The runtime
// passes a second destructor flag, ignored by this manager's destructor.
struct DestructorChain {
    DestructorChain* next;
    void (*destructor)(void*, int);
    void* object;
};
extern "C" void func_0200c574(void*, void (*)(void*, int), DestructorChain*); // __register_global_object

extern unsigned g_wmLocalGuards[2];
extern DestructorChain g_wmLocalDtor;

// The BSS owner holds two singleton guard words: an earlier local static at
// index 0 and this manager at index 1. Its destructor-registration record and
// instance remain in that owner. Direct guard-array accesses preserve MWCC
// register allocation; a cached pointer rotates the guard and instance registers.
// rom: 0x020909c8 _Z12getWmManagerv
WmManager* getWmManager()
{
    if ((g_wmLocalGuards[1] & 1) == 0) {
        WmManager* manager = (WmManager*)REGW(0x21770e0, 0x21770c0, 0x21771a0);
        Wm_ctor(manager);
        func_0200c574(manager, (void (*)(void*, int))Cls_0211b0bc_vf00, &g_wmLocalDtor);
        g_wmLocalGuards[1] |= 1;
    }
    return (WmManager*)REGW(0x21770e0, 0x21770c0, 0x21771a0);
}

// Set the wireless session up: allocate its buffers from `allocator`, start the WM library on DMA channel
// `dmaChannel` and clear everything. Returns false, with nothing left allocated, when it can't (or when the
// session is already set up). The state it leaves, 0, is the one before wireless is powered on.
bool WmManager::init(WmHeap* allocator, int dmaChannel) {
    if (!allocator) return false;
    if (heap) return false;
    systemBuffer = (unsigned char*)allocator->alloc(WM_SYSTEM_BUF_SIZE, WM_BUF_ALIGN);
    if (!systemBuffer) return false;
    scanBuffer = (unsigned char*)allocator->alloc(WM_SCAN_BUF_SIZE, WM_BUF_ALIGN);
    if (!systemBuffer) {  // the game's bug: this should check scanBuffer, whose failure goes unnoticed
        allocator->free(systemBuffer);
        systemBuffer = 0;
        return false;
    }
    if (WM_Init(systemBuffer, dmaChannel)) {
        allocator->free(systemBuffer);
        allocator->free(scanBuffer);
        systemBuffer = 0;
        scanBuffer = 0;
        return false;
    }
    heap = allocator;
    MI_CpuFill8(beaconInfo, 0, sizeof(beaconInfo));
    MI_CpuFill8(a90, 0, sizeof(a90));
    MI_CpuFill8(parentParam, 0, sizeof(parentParam));
    MI_CpuFill8(dataSharingInfo, 0, sizeof(dataSharingInfo));
    MI_CpuFill8(parentBss, 0, sizeof(parentBss));
    MI_CpuFill8(receivedData, 0, sizeof(receivedData));
    MI_CpuFill8(sendData, 0, sizeof(sendData));
    MI_CpuFill8(scanBuffer, 0, WM_SCAN_BUF_SIZE);
    MI_CpuFill8(scanParam, 0, sizeof(scanParam));
    MI_CpuFill8(peerData, 0, sizeof(peerData));
    scanMode = 1;
    acceptingChildren = 1;
    mpReceiveBuffer = 0;
    mpSendBuffer = 0;
    mpReceiveBufferSize = 0;
    mpSendBufferSize = 0;
    scanCancelled = 0;
    channel = 0;
    state = 0;
    w1CC8 = 0;
    sharedSize = 0;
    phase = 0;
    requestPending = 0;
    dataPending = 0;
    error = 0;
    w1CE8 = 0;
    channelBusy = WM_CHANNEL_BUSY_MAX;
    channelMask = 0;
    tgid = 0;
    peerMask = 0;
    receivedMask = 0;
    for (int i = 0; i < WM_SCAN_ENTRIES; i++) beacons[i].clear();
    for (int i = 0; i < WM_MAX_CHILDREN; i++) slots[i].reset();
    return true;
}
