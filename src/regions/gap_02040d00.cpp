#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct SpawnedEffectActor {
    /* 0x00 */ u8  pad00[0x32];
    /* 0x32 */ u16 pixelX;       // +0x32: spawned X coordinate (copied from parent +0x70)
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ u16 pixelY;       // +0x36: spawned Y coordinate (copied from parent +0x72)
    /* 0x38 */ u8  pad38[0x1A];
    /* 0x52 */ u8  roomSlot;     // +0x52: room/area index
    /* 0x53 */ u8  pad53[0x1D];
    /* 0x70 */ u16 spawnOriginX; // +0x70: child spawn X
    /* 0x72 */ u16 spawnOriginY; // +0x72: child spawn Y
    /* 0x74 */ u16 param74;      // +0x74: copied effect parameter 0
    /* 0x76 */ u16 param76;      // +0x76: copied effect parameter 1
    /* 0x78 */ u16 param78;      // +0x78: copied effect parameter 2
    /* 0x7A */ u16 param7A;      // +0x7A: copied effect parameter 3
    /* 0x7C */ u16 lifeTimer;    // +0x7C: 600-frame duration (0x258)
};

extern "C" void L_0208ae30(SpawnedEffectActor*);
extern "C" {

extern "C" SpawnedEffectActor* func_0204bd80(int);
extern "C" void lbl_0208ae30(...);

// rom: 0x2040d00 func_02040d00
void func_02040d00(SpawnedEffectActor* this_)
{
    SpawnedEffectActor* o = func_0204bd80(0x26);
    if (o == 0)
        return;
    o->pixelX = this_->spawnOriginX;
    o->pixelY = this_->spawnOriginY;
    o->roomSlot = this_->roomSlot;
    o->param74 = this_->param74;
    o->param76 = this_->param76;
    o->param78 = this_->param78;
    o->param7A = this_->param7A;
    o->lifeTimer = 0x258;
    L_0208ae30(o);
}
}
