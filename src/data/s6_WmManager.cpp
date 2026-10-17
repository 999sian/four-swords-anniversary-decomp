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

bool WmManager::init(WmHeap* h, int arg) {
    if (!h) return false;
    if (heap) return false;
    bufA = (unsigned char*)h->alloc(0xf00, 32);
    if (!bufA) return false;
    bufB = (unsigned char*)h->alloc(0x400, 32);
    if (!bufA) {
        h->free(bufA);
        bufA = 0;
        return false;
    }
    if (SdatLoad(bufA, arg)) {
        h->free(bufA);
        h->free(bufB);
        bufA = 0;
        bufB = 0;
        return false;
    }
    heap = h;
    MI_CpuFill8(a20, 0, sizeof(a20));
    MI_CpuFill8(a90, 0, sizeof(a90));
    MI_CpuFill8(a1A0, 0, sizeof(a1A0));
    MI_CpuFill8(a1E0, 0, sizeof(a1E0));
    MI_CpuFill8(aA00, 0, sizeof(aA00));
    MI_CpuFill8(aAC0, 0, sizeof(aAC0));
    MI_CpuFill8(aA0, 0, sizeof(aA0));
    MI_CpuFill8(bufB, 0, 0x400);
    MI_CpuFill8(aCC0, 0, sizeof(aCC0));
    MI_CpuFill8(a1C5C, 0, sizeof(a1C5C));
    b1CB8 = 1;
    b1CCC = 1;
    w1CA8 = 0;
    w1CAC = 0;
    w1CB0 = 0;
    w1CB4 = 0;
    b1CB9 = 0;
    w1CBC = 0;
    w1CC4 = 0;
    w1CC8 = 0;
    w1CD4 = 0;
    w1CD8 = 0;
    b1CDC = 0;
    b1CDD = 0;
    w1CE4 = 0;
    w1CE8 = 0;
    w1CC0 = 100;
    h1CCE = 0;
    h1CD0 = 0;
    h1CDE = 0;
    h1CE0 = 0;
    for (int i = 0; i < 16; i++) beacons[i].clear();
    for (int i = 0; i < 15; i++) slots[i].reset();
    return true;
}
