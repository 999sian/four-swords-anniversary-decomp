#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "pane.h"
using ntmv::m2d::Allocator;
using ntmv::m2d::Pane;
using ntmv::m2d::Page;

extern "C" void func_020a22cc(void*);

extern "C" void DC_FlushRange(const void*, unsigned int);

extern "C" void Vram_LoadScr(int, const void*, unsigned int, unsigned int);
extern "C" void func_020ac8b4(...);
extern "C" void NNS_FndFreeToAllocator(ntmv::m2d::Heap*, void*);
extern "C" int func_020b4d68(void);
extern "C" void func_020b4db0(int slot);
extern "C" void m2d_PageCtor(Page*);
extern "C" const unsigned char data_02126a48[];
extern "C" void _ZN4ntmv3m2d4Page7destroyEPNS0_9AllocatorE(Page* self, Allocator* allocator);
extern "C" void _ZN4ntmv3m2d7freePtrEPNS0_9AllocatorEPv(Allocator* allocator, void* pointer);
extern "C" void _ZN4ntmv3m2d11destroyPaneEPNS0_9AllocatorEPNS0_4PaneE(Allocator* allocator, Pane* pane);

// rom: 0x020b4d68 func_020b4d68
extern "C" int func_020b4d68(void)
{
    func_020a22cc((void*)REGW(0x02171c84, 0x02171c64, 0x02171d44));
    const void* screen = (const void*)REGW(0x0216f020, 0x0216f000, 0x0216f0e0);
    DC_FlushRange(screen, 0x600);
    Vram_LoadScr(0, screen, 0, 0x600);
    return 0;
}

struct Vec2_020b4db0 { int x, y; };
extern "C" unsigned char g_sceneMgr[];
extern "C" unsigned char g_subTail[];
extern "C" Vec2_020b4db0 data_020ded8c;

// rom: 0x020b4db0 func_020b4db0
extern "C" void func_020b4db0(int slot)
{
    unsigned char i = slot + 0x17;
    Vec2_020b4db0 v = data_020ded8c;
    *(int*)(*(unsigned char**)(*(unsigned char**)(g_sceneMgr + 4) + 0x34) + i * 0x58 + 0x28) = 0;
    *(int*)(*(unsigned char**)(*(unsigned char**)(g_sceneMgr + 4) + 0x34) + i * 0x58 + 0x30) = v.x << 12;
    *(int*)(*(unsigned char**)(*(unsigned char**)(g_sceneMgr + 4) + 0x34) + i * 0x58 + 0x34) = v.y << 12;
    *(unsigned char*)(*(unsigned char**)(*(unsigned char**)(g_sceneMgr + 4) + 0x34) + i * 0x58 + 0x01) = 0;
    func_020ac8b4(*(unsigned char**)(g_subTail + 0x10c) + 0x3e0, 0x10,
                  *(unsigned char**)(*(unsigned char**)(g_sceneMgr + 4) + 0x34) + i * 0x58);
}

// rom: 0x020b4e60 m2d_PageCtor
extern "C" void m2d_PageCtor(Page* self)
{
    *(const void**)self = data_02126a48;
    self->root = 0;
    self->x = 0;
    self->height = 0;
    self->texCount = 0;
    self->texTable = 0;
    self->y = 0;
}

// rom: 0x020b4e8c _ZN4ntmv3m2d4Page7destroyEPNS0_9AllocatorE
extern "C" void _ZN4ntmv3m2d4Page7destroyEPNS0_9AllocatorE(Page* self, Allocator* allocator)
{
    _ZN4ntmv3m2d11destroyPaneEPNS0_9AllocatorEPNS0_4PaneE(allocator, self->root);
    _ZN4ntmv3m2d7freePtrEPNS0_9AllocatorEPv(allocator, self->texTable);
}

// rom: 0x020b4eb4 _ZN4ntmv3m2d7freePtrEPNS0_9AllocatorEPv
extern "C" void _ZN4ntmv3m2d7freePtrEPNS0_9AllocatorEPv(Allocator* allocator, void* pointer)
{
    if (pointer) NNS_FndFreeToAllocator(allocator->heap, pointer);
}

// rom: 0x020b4ecc _ZN4ntmv3m2d11destroyPaneEPNS0_9AllocatorEPNS0_4PaneE
extern "C" void _ZN4ntmv3m2d11destroyPaneEPNS0_9AllocatorEPNS0_4PaneE(Allocator* allocator, Pane* pane)
{
    if (pane) {
        pane->destroy(allocator);
        NNS_FndFreeToAllocator(allocator->heap, pane);
    }
}
