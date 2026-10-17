extern "C" unsigned int g_subBgClearReady;
struct AnimationRecord;
extern "C" void* state_handlers_0211c69c[];
#define EXTERN_C_DECL extern "C"

#include "../region.h"

extern "C" void func_02015b10(...);

extern "C" void DC_FlushRange(...);

extern "C" void GXS_LoadBG0Scr(...);

extern "C" void GXS_LoadBG1Scr(...);

extern "C" void GXS_LoadBG2Scr(...);
extern "C" void func_0200c7b8(...);

extern "C" void GXS_LoadBG3Scr(...);
extern "C" void Ent_Free(...);
extern "C" void _ZN12Cls_0211c6e05resetEv(...);
extern "C" void func_0200c868(...);
extern "C" void _ZdaPv(...);

extern "C" unsigned char g_sub[];
extern "C" unsigned char g_0217c23c[];
extern "C" unsigned char g_0217d23c[];
extern "C" unsigned char* g_0212c53c;
extern "C" void Obj_SetTile(unsigned char* self, int tile);
extern "C" void func_0209dbc8(void);
extern "C" void func_0209dc24(void);
extern "C" void func_0209dc6c(void);
extern "C" void func_0209dcb4(void);
extern "C" void func_0209dcfc(void);
extern "C" void func_0209dd44(unsigned int layer);
extern "C" void func_0209ddfc(void* self);
extern "C" void func_0209de18(unsigned char* self);
extern "C" void func_0209dec0(unsigned char* self);
extern "C" unsigned short g_frameCounter;
extern "C" const signed char data_020ddc7c[8];
extern "C" void* Cls_0211c6e0__ct(void* self);
extern "C" void Cls_0211c6f0__ct(struct AnimationRecord* self);
extern "C" void Cls_0211c6f0_vf00(void);
extern "C" void Cls_0211c6f0__vptr_user1(void* self);
extern "C" void func_0209e000(void);
extern "C" void* Cls_0211c6e0__dt1(void* self);
extern "C" void* Cls_0211c6e0__dt2(void* self);
extern "C" void func_0209e0ac(void* self);
struct AnimationRecord { void* vtable; unsigned char pad[36]; int weight; void (*callback)(void*, const void*, const void*, int); };
#pragma cplusplus off

// rom: 0x209dbc8 func_0209dbc8
void func_0209dbc8(void)
{
    unsigned int i;
    for (i = 0; i < 4; i++) {
        *(unsigned int*)(g_sub + i * 12 + 0x2f7c) = 0;
        *(unsigned int*)(g_sub + i * 4 + 0x3014) = 0;
    }
    *(unsigned int*)(g_0217c23c + 0xfac) = 0;
    *(unsigned int*)(g_0217c23c + 0xfe0) = 0;
    *(unsigned int*)(g_0217d23c + 0xb4) = 0;
}

// 0x0217D314: the sub engine's {h, v} scroll offsets for BG0..BG3.  Each reset below goes
// through separate h/v pointers, which keeps the two pool words and the late store-to-load
// forwarding of the ROM (`and r2,r0,#0`).
struct BgOfsPair { unsigned int h, v; };
extern struct BgOfsPair data_0217d314[4];

// rom: 0x209dc24 func_0209dc24
void func_0209dc24(void)
{
    unsigned int* h;
    unsigned int* v;
    h = &data_0217d314[0].h;
    *h = 0;
    v = &data_0217d314[0].v;
    *v = 0;
    *(volatile unsigned int*)0x4001010 = (*h & 0x1ff) | ((*v << 16) & 0x1ff0000);
}

// rom: 0x209dc6c func_0209dc6c
void func_0209dc6c(void)
{
    unsigned int* h;
    unsigned int* v;
    h = &data_0217d314[1].h;
    *h = 0;
    v = &data_0217d314[1].v;
    *v = 0;
    *(volatile unsigned int*)0x4001014 = (*h & 0x1ff) | ((*v << 16) & 0x1ff0000);
}

// rom: 0x209dcb4 func_0209dcb4
void func_0209dcb4(void)
{
    unsigned int* h;
    unsigned int* v;
    h = &data_0217d314[2].h;
    *h = 0;
    v = &data_0217d314[2].v;
    *v = 0;
    *(volatile unsigned int*)0x4001018 = (*h & 0x1ff) | ((*v << 16) & 0x1ff0000);
}

// rom: 0x209dcfc func_0209dcfc
void func_0209dcfc(void)
{
    unsigned int* h;
    unsigned int* v;
    h = &data_0217d314[3].h;
    *h = 0;
    v = &data_0217d314[3].v;
    *v = 0;
    *(volatile unsigned int*)0x400101c = (*h & 0x1ff) | ((*v << 16) & 0x1ff0000);
}

// rom: 0x209dd44 func_0209dd44
void func_0209dd44(unsigned int layer)
{
    unsigned int* ready = &g_subBgClearReady;
    void* buffer = (void*)(REGW(0x02179a3c, 0x02179a1c, 0x02179afc));
    if (*ready == 0) { func_02015b10(0, buffer, 0x800); *ready = 1; }
    DC_FlushRange(buffer, 0x800);
    switch (layer) {
    case 0: GXS_LoadBG0Scr(buffer, 0, 0x800); break;
    case 1: GXS_LoadBG1Scr(buffer, 0, 0x800); break;
    case 2: GXS_LoadBG2Scr(buffer, 0, 0x800); break;
    case 3: GXS_LoadBG3Scr(buffer, 0, 0x800); break;
    }
}

// rom: 0x209ddfc func_0209ddfc
void func_0209ddfc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_0211c69c)[((unsigned char*)self)[20]](self); }

// rom: 0x209de18 func_0209de18
void func_0209de18(unsigned char* self)
{
    struct Ctl { unsigned int a : 2; unsigned int p1 : 12; unsigned int shadow : 2; unsigned int pal : 4; unsigned int p2 : 10; unsigned int lane : 2; };
    struct Ctl* ctrl = (struct Ctl*)(self + 0x1c);
    if (self[0xa] != 0) {
        ctrl->a = 2;
    } else {
        ctrl->a = 1;
        ctrl->pal = (*(unsigned char**)(g_0212c53c + 0x28))[0xa] + 7;
        *(unsigned char**)(self + 0x4c) = *(unsigned char**)(g_0212c53c + 0x28);
    }
    ctrl->shadow = 0;
    ctrl->lane = 1;
    self[0x17] = self[0xb];
    self[0x14]++;
    Obj_SetTile(self, 0);
    func_0209dec0(self);
}

// rom: 0x209dec0 func_0209dec0
void func_0209dec0(unsigned char* self)
{
    unsigned char* src = *(unsigned char**)(self + 0x4c);
    *(short*)(self + 0x32) = *(short*)(src + 0x32);
    *(short*)(self + 0x36) = *(short*)(src + 0x36);
    *(short*)(self + 0x3a) = *(short*)(src + 0x3a) + data_020ddc7c[self[0x18] & 7];
    if (self[0xa] == 1)
        *(short*)(self + 0x3a) -= 8;
    if (g_frameCounter & 1)
        self[0x18]++;
    if (self[0xb] != 0) {
        if (--self[0x17] == 0)
            Ent_Free(self);
    }
}

// rom: 0x209df50 Cls_0211c6e0__ct
void* Cls_0211c6e0__ct(void* self)
{
    *(void**)self = (void*)(REGW(0x0211c6e8, 0x0211c6c8, 0x0211c7a8));
    func_0200c7b8((unsigned char*)self + 0xc, 2, 0x30, Cls_0211c6f0__ct, Cls_0211c6f0_vf00);
    func_0200c7b8((unsigned char*)self + 0x80, 4, 0x38, Cls_0211c6f0__vptr_user1, func_0209e000);
    _ZN12Cls_0211c6e05resetEv(self);
    return self;
}

// rom: 0x209dfc4 Cls_0211c6f0__ct
void Cls_0211c6f0__ct(struct AnimationRecord* self)
{
    self->vtable = (void*)(REGW(0x0211c6f8, 0x0211c6d8, 0x0211c7b8));
    self->weight = 0;
    self->callback = 0;
}

// rom: 0x209dfe0 Cls_0211c6f0_vf00
void Cls_0211c6f0_vf00(void)
{ }

// rom: 0x209dfe4 Cls_0211c6f0__vptr_user1
void Cls_0211c6f0__vptr_user1(void* self)
{
    struct AnimationRecord* animation = (struct AnimationRecord*)((unsigned char*)self + 8);
    animation->vtable = (void*)(REGW(0x0211c6f8, 0x0211c6d8, 0x0211c7b8));
    animation->weight = 0;
    animation->callback = 0;
}

// rom: 0x209e000 func_0209e000
void func_0209e000(void)
{ }

// rom: 0x209e004 Cls_0211c6e0__dt1
void* Cls_0211c6e0__dt1(void* self)
{
    *(void**)self = (void*)(REGW(0x0211c6e8, 0x0211c6c8, 0x0211c7a8));
    _ZN12Cls_0211c6e05resetEv(self);
    func_0200c868((unsigned char*)self + 0x80, 4, 0x38, func_0209e000);
    func_0200c868((unsigned char*)self + 0xc, 2, 0x30, Cls_0211c6f0_vf00);
    return self;
}

// rom: 0x209e054 Cls_0211c6e0__dt2
void* Cls_0211c6e0__dt2(void* self)
{
    *(void**)self = (void*)(REGW(0x0211c6e8, 0x0211c6c8, 0x0211c7a8));
    _ZN12Cls_0211c6e05resetEv(self);
    func_0200c868((unsigned char*)self + 0x80, 4, 0x38, func_0209e000);
    func_0200c868((unsigned char*)self + 0xc, 2, 0x30, Cls_0211c6f0_vf00);
    _ZdaPv(self);
    return self;
}

// rom: 0x209e0ac func_0209e0ac
void func_0209e0ac(void* self)
{
    _ZN12Cls_0211c6e05resetEv(self);
    ((unsigned char*)self)[4] = 1;
}
