
#include "../region.h"

extern "C" void GetGlobalContext(...);

extern "C" void func_02050390(...);
extern "C" int func_020248f0(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void L_02085e08(...);
extern "C" int SDK_020860dc(...);

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef int BOOL;

typedef struct ObjBits1c {
    u32 p0 : 14;
    u32 layer : 2;
    u32 p16 : 14;
    u32 priority : 2;
} ObjBits1c;

typedef struct CollisionActor {
    u8 pad00[0x0a];
    u8 playerIdx;      // +0x0a
    u8 pad0b[0x0a];
    u8 subState;       // +0x15
    u8 pad16[0x06];
    ObjBits1c bits1c;  // +0x1c
    u8 pad20[0x1c];
    u8 hitFlags;       // +0x3c
    u8 recoilTimer;    // +0x3d
    u8 pad3e[0x04];
    u8 recoilDir;      // +0x42
    u8 recoilVelZ;     // +0x43
    u8 pad44[0x01];
    u8 hitAngle;       // +0x45
    u8 pushForce;      // +0x46
    u8 pad47[0x29];
    u8 clashTimer;     // +0x70
} CollisionActor;

typedef struct EnEntry {
    u8 pad0[2];
    u8 actionState;    // +0x02
    u8 pad3[7];
    u8 animFlags;      // +0x0a
    u8 padb[0xf];
    u8 statusFlags;    // +0x1a
    u8 pad1b[3];
    u8 stateFlags;     // +0x1e
    u8 pad1f[7];
    u8 grabTimer;      // +0x26
    u8 pad27[0xf];
    u16 condFlags;     // +0x36
    u8 pad38[0x5c];
} EnEntry;

extern "C" EnEntry En_table[];
extern "C" u16 En_flags[];
extern "C" u8 g_objkind_0212ced6[];
extern "C" u8 g_0212ceba[];
extern "C" u8 g_0212ceb2[];
extern "C" u8 data_0212cece[];
extern "C" u8 data_0212ceca[];

#pragma cplusplus off

#define HitReaction_ForwardAndCancel      func_020250c4
#define HitReaction_ApplyBounceRecoil     func_020250d4
#define HitReaction_TryCapturePlayer      func_020250f8
#define HitReaction_ApplyScaledPush       func_020251ec
#define HitReaction_DeflectProjectile     func_02025254
#define HitReaction_ApplyMutualClash      func_020252c0

// rom: 0x20250c4 func_020250c4
int HitReaction_ForwardAndCancel(void* a, void* b)
{
    L_02085e08(a, b);
    return 0;
}

// rom: 0x20250d4 func_020250d4
int HitReaction_ApplyBounceRecoil(CollisionActor* a, CollisionActor* b)
{
    b->subState = 0xff;
    b->recoilTimer = 0xf4;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x20250f8 func_020250f8
int HitReaction_TryCapturePlayer(CollisionActor* a, CollisionActor* b)
{
    if (SDK_020860dc(a, b) != 0) {
        if (!(En_table[a->playerIdx].condFlags & 0x81) && En_table[a->playerIdx].grabTimer == 0) {
            En_table[a->playerIdx].statusFlags |= 0x80;
            En_table[a->playerIdx].animFlags |= 0x80;
            En_table[a->playerIdx].condFlags |= 0x10;
            En_table[a->playerIdx].actionState = 0;
            func_02050390(b, a, 0, 1);
            a->bits1c.layer = b->bits1c.layer;
            a->bits1c.priority = b->bits1c.priority;
            a->recoilTimer = 0xff;
            b->recoilTimer = 0xf8;
            return 1;
        }
    }
    return 0;
}

// rom: 0x20251ec func_020251ec
int HitReaction_ApplyScaledPush(CollisionActor* a, CollisionActor* b)
{
    if (data_0212cece[a->playerIdx * sizeof(EnEntry)] & 0x60) {
        b->hitFlags &= 0x7f;
    } else {
        a->recoilDir = b->pushForce;
        a->recoilTimer = (b->pushForce & 0x80)
            ? (s8)b->pushForce + (s8)b->pushForce / 4
            : -((s8)b->pushForce + (s8)b->pushForce / 4);
    }
    return 1;
}

// rom: 0x2025254 func_02025254
int HitReaction_DeflectProjectile(CollisionActor* a, CollisionActor* b)
{
    b->hitAngle = func_020248f0(b, a);
    b->recoilDir = a->pushForce;
    b->recoilTimer = a->pushForce;
    b->recoilTimer = (a->pushForce & 0x80) ? -16 - (s8)a->pushForce : (s8)a->pushForce + 16;
    b->recoilVelZ = 0xf0;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x20252c0 func_020252c0
int HitReaction_ApplyMutualClash(CollisionActor* a, CollisionActor* b)
{
    GetGlobalContext();
    if (_Z11Game_IsBusyv() != 0 && a->clashTimer == 0 && b->clashTimer == 0) {
        a->recoilDir = b->pushForce;
        a->clashTimer = (b->pushForce & 0x80) ? (s8)b->pushForce : -(s8)b->pushForce;
        b->recoilDir = a->pushForce;
        b->clashTimer = (a->pushForce & 0x80) ? (s8)a->pushForce : -(s8)a->pushForce;
        return 1;
    }
    return 0;
}
