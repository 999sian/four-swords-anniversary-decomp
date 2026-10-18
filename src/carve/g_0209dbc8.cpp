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
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct AnimationRecord {
    void* vtable;
    u8    pad[36];
    int   weight;
    void  (*callback)(void*, const void*, const void*, int);
} AnimationRecord;

typedef struct VramReqSlot {
    u32 n;
    u32 off;
    u32 src;
} VramReqSlot;

typedef struct SubVramQueues {
    u8          pad00[0x2F7C];
    VramReqSlot scrReq[4];   // +0x2F7C (stride 12)
    u8          pad2FAC[0x68];
    u32         chrCount[4]; // +0x3014 (stride 4)
} SubVramQueues;

typedef struct PalQueueArena {
    u8  pad00[0xFAC];
    u32 bgPalCount;  // +0xFAC
    u8  padFB0[0x30];
    u32 objPalCount; // +0xFE0
} PalQueueArena;

typedef struct ObjChrQueueArena {
    u8  pad00[0xB4];
    u32 objChrCount; // +0xB4
} ObjChrQueueArena;

typedef struct ShadowFollowActor {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  variant;    // +0x0A: 0 = player follower, 1 = elevated shadow
    /* 0x0B */ u8  duration;   // +0x0B: initial lifetime (0 = infinite)
    /* 0x0C */ u8  pad0C[8];
    /* 0x14 */ u8  state;      // +0x14: state handler index
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;      // +0x17: remaining lifetime countdown
    /* 0x18 */ u8  bobPhase;   // +0x18: bobbing LUT index (incremented every odd frame)
    /* 0x19 */ u8  pad19[3];
    /* 0x1C */ struct {
        u32 a      : 2;
        u32 p1     : 12;
        u32 shadow : 2;
        u32 pal    : 4;
        u32 p2     : 10;
        u32 lane   : 2;
    } ctrl;                    // +0x1C: OAM control bitfield
    /* 0x20 */ u8  pad20[0x12];
    /* 0x32 */ s16 pixelX;     // +0x32: world X coordinate
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ s16 pixelY;     // +0x36: world Y coordinate
    /* 0x38 */ u8  pad38[2];
    /* 0x3A */ s16 offsetZ;    // +0x3A: vertical Z offset
    /* 0x3C */ u8  pad3C[0x10];
    /* 0x4C */ struct ShadowFollowActor* target; // +0x4C: followed target actor
} ShadowFollowActor;

typedef struct ActiveTargetHolder {
    u8                 pad00[0x28];
    ShadowFollowActor* target; // +0x28
} ActiveTargetHolder;

#pragma cplusplus off

// rom: 0x209dbc8 func_0209dbc8
void func_0209dbc8(void)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        ((SubVramQueues*)g_sub)->scrReq[i].n = 0;
        ((SubVramQueues*)g_sub)->chrCount[i] = 0;
    }
    ((PalQueueArena*)g_0217c23c)->bgPalCount = 0;
    ((PalQueueArena*)g_0217c23c)->objPalCount = 0;
    ((ObjChrQueueArena*)g_0217d23c)->objChrCount = 0;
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
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_0211c69c)[((ShadowFollowActor*)self)->state](self);
}

// rom: 0x209de18 func_0209de18
void func_0209de18(unsigned char* rawSelf)
{
    ShadowFollowActor* this_ = (ShadowFollowActor*)rawSelf;
    if (this_->variant != 0) {
        this_->ctrl.a = 2;
    } else {
        this_->ctrl.a = 1;
        this_->ctrl.pal = ((ActiveTargetHolder*)g_0212c53c)->target->variant + 7;
        this_->target = ((ActiveTargetHolder*)g_0212c53c)->target;
    }
    this_->ctrl.shadow = 0;
    this_->ctrl.lane = 1;
    this_->timer = this_->duration;
    this_->state++;
    Obj_SetTile(rawSelf, 0);
    func_0209dec0(rawSelf);
}

// rom: 0x209dec0 func_0209dec0
void func_0209dec0(unsigned char* rawSelf)
{
    ShadowFollowActor* this_ = (ShadowFollowActor*)rawSelf;
    ShadowFollowActor* src = this_->target;
    this_->pixelX = src->pixelX;
    this_->pixelY = src->pixelY;
    this_->offsetZ = src->offsetZ + data_020ddc7c[this_->bobPhase & 7];
    if (this_->variant == 1)
        this_->offsetZ -= 8;
    if (g_frameCounter & 1)
        this_->bobPhase++;
    if (this_->duration != 0) {
        if (--this_->timer == 0)
            Ent_Free(rawSelf);
    }
}

extern u8 data_0211c6e8[];
extern u8 data_0211c6f8[];

// rom: 0x209df50 Cls_0211c6e0__ct
void* Cls_0211c6e0__ct(void* self)
{
    *(void**)self = (void*)data_0211c6e8;
    func_0200c7b8((unsigned char*)self + 0xc, 2, 0x30, Cls_0211c6f0__ct, Cls_0211c6f0_vf00);
    func_0200c7b8((unsigned char*)self + 0x80, 4, 0x38, Cls_0211c6f0__vptr_user1, func_0209e000);
    _ZN12Cls_0211c6e05resetEv(self);
    return self;
}

// rom: 0x209dfc4 Cls_0211c6f0__ct
void Cls_0211c6f0__ct(struct AnimationRecord* self)
{
    self->vtable = (void*)data_0211c6f8;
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
    animation->vtable = (void*)data_0211c6f8;
    animation->weight = 0;
    animation->callback = 0;
}

// rom: 0x209e000 func_0209e000
void func_0209e000(void)
{ }

// rom: 0x209e004 Cls_0211c6e0__dt1
void* Cls_0211c6e0__dt1(void* self)
{
    *(void**)self = (void*)data_0211c6e8;
    _ZN12Cls_0211c6e05resetEv(self);
    func_0200c868((unsigned char*)self + 0x80, 4, 0x38, func_0209e000);
    func_0200c868((unsigned char*)self + 0xc, 2, 0x30, Cls_0211c6f0_vf00);
    return self;
}

// rom: 0x209e054 Cls_0211c6e0__dt2
void* Cls_0211c6e0__dt2(void* self)
{
    *(void**)self = (void*)data_0211c6e8;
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
