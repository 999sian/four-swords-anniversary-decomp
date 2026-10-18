
#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct HitActor HitActor;

struct HitActor {
    u8 pad00[0x08];
    u8 kind;            // +0x08
    u8 pad09;           // +0x09
    u8 playerIdx;       // +0x0a
    u8 pad0b[0x09];
    u8 state;           // +0x14
    u8 pad15[0x15];
    u8 facingDir;       // +0x2a
    u8 moveAngle;       // +0x2b
    u8 pad2c[0x10];
    u8 hitFlags;        // +0x3c
    u8 recoilTimer;     // +0x3d
    u8 reflectAngle;    // +0x3e
    u8 pad3f;           // +0x3f
    u8 hitAttr;         // +0x40
    u8 reflectAttr;     // +0x41
    u8 recoilDir;       // +0x42
    u8 recoilVelZ;      // +0x43
    u8 pad44;           // +0x44
    u8 health;          // +0x45
    u8 pushForce;       // +0x46
    u8 pad47[0x11];
    HitActor* owner;    // +0x58
    u8 pad5c[0x16];
    u16 stunTimer;      // +0x72
};

typedef struct WmManager {
    u8 localPlayerIdx;  // +0x00
    u8 isActive;        // +0x01
} WmManager;

typedef struct GameState {
    u8 playerCount;         // +0x00
    u8 pad01[0x23];
    u8 fullHealthLatch;     // +0x24
    u8 pad25[0x3b];
    u8 playerHealth[4];     // +0x60
    u8 playerMaxHearts[4];  // +0x64
    u8 pad68[0x26];
    u8 gameMode;            // +0x8e
} GameState;

// 0x0212CEB0: the four 0x94-byte player records.  The ROM addresses the +0x0c and +0x36 fields
// through literals with the field offset folded in, which only a struct-typed array produces.
typedef struct PlayerRec {
    u8 pad00[0x07];
    u8 invulnFlags;     // +0x07
    u8 pad08[0x04];
    u8 dirty;           // +0x0c
    u8 pad0d[0x0d];
    u8 stunLatch;       // +0x1a
    u8 pad1b[0x0d];
    HitActor* fx;       // +0x28
    u8 pad2c[0x0a];
    u16 flags;          // +0x36
    u8 pad38[0x04];
    u8 koState;         // +0x3c
    u8 pad3d[0x57];
} PlayerRec;

typedef struct PlayerRecFx {
    HitActor* fx;
    u8 pad[0x90];
} PlayerRecFx;

typedef struct PlayerRecFlags {
    u16 flags;
    u8 pad[0x92];
} PlayerRecFlags;

typedef struct PlayerRecStun {
    u8 stunLatch;
    u8 pad[0x93];
} PlayerRecStun;

typedef struct PlayerRecKo {
    u8 koState;
    u8 pad[0x93];
} PlayerRecKo;

extern "C" u32 _Z11Game_IsBusyv(...);
extern "C" void a5_sound(...);

extern "C" void func_020249fc(...);
extern "C" WmManager* WmManager_instance(...);
extern "C" void* GetGlobalContext(...);
extern "C" void func_02049f38(...);

extern "C" void func_020249b0(...);
extern "C" void func_02024a44(...);
extern "C" HitActor* F_02076858(...);
extern "C" u8 func_020248f0(...);
extern "C" void _Z12Ent_SpawnMidP3EntS0_(...);
extern "C" u32 _ZN11GameContext7getDataEj(...);
extern "C" void func_02026d6c(...);
extern "C" void L_02085f98(...);   // Thumb (lcf alias = addr+1)
extern "C" const u8 data_020ce53c[];
#pragma cplusplus off

extern PlayerRecFx En_fxTable[];      // 0x0212CED8: per-player record pointer, stride 0x94
extern PlayerRecFlags En_flags[];     // 0x0212CEE6: per-player flag halfword, stride 0x94
extern u8 En_dirtyByte[];             // 0x0212CEBC: per-player byte, stride 0x94
extern PlayerRecStun data_0212ceca[]; // 0x0212CECA: per-player byte, stride 0x94
extern PlayerRec g_players[];

#define EN_FX(i) (En_fxTable[i].fx)
#define EN_FLAGS(i) (En_flags[i].flags)

// Knockback speed from a record's signed +0x46 velocity byte.
static inline s32 Knock(u8 v)
{
    if (v & 0x80)
        return (s8)v + (s8)v / 4;
    return -((s8)v + (s8)v / 4);
}

static inline s32 Knock16(u8 v)
{
    if (v & 0x80)
        return -16 - (s8)v;
    return (s8)v + 16;
}

#define HitReaction_KillTargetA          func_02025470
#define HitReaction_KillTargetB          func_0202549c
#define HitReaction_BounceTargetB        func_020254c8
#define HitReaction_CancelTargetB        func_020254ec
#define HitReaction_PushTargetA          func_02025518
#define HitReaction_PushTargetB          func_020255b0
#define HitReaction_PushBothTargets      func_02025628
#define HitReaction_ShockTargetA         func_02025758
#define HitReaction_ElectrocuteTargetA   func_02025808
#define HitReaction_ShieldBlockOrDamage  func_020258f0
#define HitReaction_ShieldDeflectOrBounce func_020259e4
#define HitReaction_StunTargetA          func_02025ac4
#define HitReaction_DirGuardOrDamage     func_02025b28
#define HitReaction_ReflectToPlayerFx    func_02025c18
#define HitReaction_KnockAndSpawnSpark   func_02025ce8
#define Game_GetDataEntryAddr            func_02025d2c
#define Game_GetTableByte                func_02025d8c
#define Player_AddHealth                 func_02025d9c

// rom: 0x2025470 func_02025470
s32 HitReaction_KillTargetA(HitActor* a, HitActor* b)
{
    a->health = 0;
    a->hitFlags &= 0x7f;
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x202549c func_0202549c
s32 HitReaction_KillTargetB(HitActor* a, HitActor* b)
{
    b->health = 0;
    b->hitFlags &= 0x7f;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x20254c8 func_020254c8
s32 HitReaction_BounceTargetB(HitActor* a, HitActor* b)
{
    b->recoilTimer = 0xf0;
    b->recoilVelZ = 0xf0;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x20254ec func_020254ec
s32 HitReaction_CancelTargetB(HitActor* a, HitActor* b)
{
    b->hitFlags &= 0x7f;
    b->health = 0;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2025518 func_02025518
s32 HitReaction_PushTargetA(HitActor* a, HitActor* b)
{
    HitActor* fx;
    a->recoilDir = b->pushForce;
    a->recoilTimer = Knock(b->pushForce);
    fx = EN_FX(a->playerIdx);
    if (fx->recoilTimer == 0)
        fx->recoilTimer = 0x80;
    func_020249fc(b, a);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    func_020249b0(a, b);
    return 1;
}

// rom: 0x20255b0 func_020255b0
s32 HitReaction_PushTargetB(HitActor* a, HitActor* b)
{
    HitActor* fx;
    b->recoilDir = a->pushForce;
    b->recoilTimer = Knock(a->pushForce);
    fx = EN_FX(b->playerIdx);
    if (fx->recoilTimer == 0)
        fx->recoilTimer = 0x80;
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2025628 func_02025628
s32 HitReaction_PushBothTargets(HitActor* a, HitActor* b)
{
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()->isActive != 0 && b->kind == 1 && a->kind == 8 && a->playerIdx < 2)
        return 0;
    a->recoilDir = b->pushForce;
    a->recoilTimer = Knock(b->pushForce);
    if (a->kind == 8) {
        HitActor* fx = EN_FX(a->playerIdx);
        if (fx->recoilTimer == 0)
            fx->recoilTimer = 0x80;
    }
    b->recoilDir = a->pushForce;
    b->recoilTimer = Knock(a->pushForce);
    if (b->kind == 8) {
        HitActor* fx = EN_FX(b->playerIdx);
        if (fx->recoilTimer == 0)
            fx->recoilTimer = 0x80;
    }
    func_02024a44(a, b);
    return 1;
}

// rom: 0x2025758 func_02025758
s32 HitReaction_ShockTargetA(HitActor* a, HitActor* b, s32 dir)
{
    if (!(EN_FLAGS(a->playerIdx) & 0x1401)) {
        HitActor* e = F_02076858(0x55, 1, 0);
        if (e) {
            e->owner = a;
            EN_FLAGS(a->playerIdx) = 0x400;
            a->facingDir = (dir ^ 0x10) >> 2;
        }
    }
    a->recoilDir = b->pushForce;
    a->recoilTimer = Knock16(b->pushForce);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2025808 func_02025808
s32 HitReaction_ElectrocuteTargetA(HitActor* a, HitActor* b)
{
    u16 flags = g_players[a->playerIdx].flags;
    if ((flags & 0x1881) == 0) {
        if (g_players[a->playerIdx].dirty == 0 && a->state == 1) {
            HitActor* e = F_02076858(0x55, 0, 0);
            if (e != 0) {
                e->owner = a;
                a->health = func_020248f0(a, b);
                g_players[a->playerIdx].flags = 0x800;
                g_players[a->playerIdx].dirty = 0x0d;
            }
        }
    } else if ((flags & 0x80) != 0) {
        a->health = func_020248f0(a, b);
    }
    a->recoilDir = b->pushForce;
    a->recoilTimer = Knock16(b->pushForce);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x20258f0 func_020258f0
s32 HitReaction_ShieldBlockOrDamage(HitActor* a, HitActor* b, s32 dir)
{
    dir = (u8)(((dir ^ 0x10) - 0xc) & 0x1f);
    if ((s32)(u8)((b->moveAngle - dir) & 0x1f) <= 0x18) {
        a->recoilDir = b->pushForce;
        a->recoilTimer = Knock(b->pushForce);
        b->recoilDir = a->pushForce;
        b->recoilTimer = Knock(a->pushForce);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b->health = func_020248f0(b, a);
        b->recoilDir = a->pushForce;
        b->recoilTimer = Knock16(b->pushForce);
        if (a->recoilTimer == 0)
            a->recoilTimer = 0xff;
    }
    return 1;
}

// rom: 0x20259e4 func_020259e4
s32 HitReaction_ShieldDeflectOrBounce(HitActor* a, HitActor* b, s32 dir)
{
    dir = (u8)(((dir ^ 0x10) - 0xc) & 0x1f);
    if ((s32)(u8)((b->moveAngle - dir) & 0x1f) <= 0x18) {
        a->recoilTimer = Knock(b->pushForce);
        b->recoilTimer = Knock(a->pushForce);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b->recoilDir = a->pushForce;
        b->recoilTimer = a->pushForce;
        b->recoilTimer = Knock(a->pushForce);
        b->recoilVelZ = 0xf0;
        if (a->recoilTimer == 0)
            a->recoilTimer = 0xff;
    }
    return 1;
}

// rom: 0x2025ac4 func_02025ac4
s32 HitReaction_StunTargetA(HitActor* a, HitActor* b)
{
    data_0212ceca[a->playerIdx].stunLatch = 1;
    a->stunTimer = 0x258;
    a->recoilDir = b->pushForce;
    a->recoilTimer = Knock16(b->pushForce);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2025b28 func_02025b28
s32 HitReaction_DirGuardOrDamage(HitActor* a, HitActor* b, s32 dir)
{
    u8 b2a = b->facingDir;
    dir = (u8)((((dir ^ 0x10) + 4) & 0x18) >> 3);
    if (data_020ce53c[b2a] == dir) {
        a->recoilTimer = Knock(b->pushForce);
        b->recoilTimer = Knock(a->pushForce);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b->health = func_020248f0(b, a);
        b->recoilDir = a->pushForce;
        b->recoilTimer = Knock16(b->pushForce);
        if (a->recoilTimer == 0)
            a->recoilTimer = 0xff;
    }
    return 1;
}

void lbl_0208ab50(HitActor* p); // Thumb

// rom: 0x2025c18 func_02025c18
s32 HitReaction_ReflectToPlayerFx(HitActor* a, HitActor* b, s32 dir)
{
    EN_FX(a->playerIdx)->reflectAttr = b->hitAttr | 0x80;
    EN_FX(a->playerIdx)->recoilTimer = Knock16(b->pushForce);
    EN_FX(a->playerIdx)->recoilDir = b->pushForce;
    EN_FX(a->playerIdx)->reflectAngle = dir ^ 0x10;
    EN_FX(a->playerIdx)->health = func_020248f0(EN_FX(a->playerIdx), b);
    lbl_0208ab50(a);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2025ce8 func_02025ce8
s32 HitReaction_KnockAndSpawnSpark(HitActor* a, HitActor* b)
{
    if (b->pushForce & 0x80)
        a->recoilTimer = (s8)b->pushForce + (s8)b->pushForce / 4;
    else
        a->recoilTimer = -((s8)b->pushForce + (s8)b->pushForce / 4);
    b->recoilTimer = 0xff;
    _Z12Ent_SpawnMidP3EntS0_(a, b);
    return 1;
}

extern GameState data_0212c7c8;
extern u32* data_020f253c[];

static inline s32 IsMode1or4(void)
{
    u8 m = data_0212c7c8.gameMode;
    s32 r = 1;
    if (m != 1 && m != 4)
        r = 0;
    return r;
}

// rom: 0x2025d2c func_02025d2c
u32 Game_GetDataEntryAddr(u32 i)
{
    u32 base;
    if (IsMode1or4())
        base = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x287);
    else
        base = _ZN11GameContext7getDataEj(GetGlobalContext(), 0xa1);
    return base + *data_020f253c[i];
}

extern u8 data_020cf81c[];

// rom: 0x2025d8c func_02025d8c
u8 Game_GetTableByte(u32 i)
{
    return data_020cf81c[i];
}

// rom: 0x2025d9c func_02025d9c
extern PlayerRec En_table[];    // 0x0212CEB0: per-player records, stride 0x94
extern u16 g_0212c584[];        // per-player status halfword
extern PlayerRecKo g_0212ceec[];// En_table + 0x3C, stride 0x94
extern u8 g_0212c82c[];         // per-player maximum (in eighths)
extern u8 data_0212c828[];      // per-player current value mirror
extern GameState g_0212c7c8;    // actor container: +0 count, +0x24 latch, +0x60/+0x64 per-slot pairs
u8 Player_AddHealth(HitActor* a, s32 delta)
{
    s16 v = a->health + delta;
    void* ctx = GetGlobalContext();
    WmManager* wm = WmManager_instance();
    if (delta < 0) {
        if (En_table[a->playerIdx].invulnFlags & 0x80)
            return a->health;
        if (g_0212c584[a->playerIdx] & 0x1000)
            return a->health;
        if (!_Z11Game_IsBusyv(ctx)) {
            if (wm->isActive != 0) {
                if (a->playerIdx != wm->localPlayerIdx)
                    return a->health;
            } else if (a->playerIdx != wm->localPlayerIdx) {
                return a->health;
            }
            if (En_table[0].koState != 0 || En_table[1].koState != 0 || En_table[0].fx->health == 0 || En_table[1].fx->health == 0)
                return a->health;
        }
    } else if (!_Z11Game_IsBusyv(ctx)) {
        if (g_0212ceec[a->playerIdx].koState == 0 && g_0212ceec[a->playerIdx ^ 1].koState != 0)
            return a->health;
    }
    if (v >= g_0212c82c[a->playerIdx] * 8)
        v = g_0212c82c[a->playerIdx] * 8;
    else if (v < 0)
        v = 0;
    a->health = v;
    data_0212c828[a->playerIdx] = v;
    if (!_Z11Game_IsBusyv(ctx)) {
        if (v <= 0 && wm->isActive == 0) {
            EN_FX(a->playerIdx ^ 1)->health = 0x28;
            data_0212c828[a->playerIdx ^ 1] = 0x28;
        } else {
            EN_FX(a->playerIdx ^ 1)->health = v;
            data_0212c828[a->playerIdx ^ 1] = v;
        }
    }
    if (delta < 0) {
        g_0212c7c8.fullHealthLatch = 0;
    } else {
        int ok = 1;
        L_02085f98(a, 7);
        if (g_0212c7c8.fullHealthLatch == 0) {
            u8 j;
            for (j = 0; j < g_0212c7c8.playerCount; j++) {
                if (g_0212c7c8.playerHealth[j] != g_0212c7c8.playerMaxHearts[j] * 8) {
                    ok = 0;
                    break;
                }
            }
            if (ok && _Z11Game_IsBusyv(ctx)) {
                g_0212c7c8.fullHealthLatch = 1;
                a5_sound(0x3e);
                func_02049f38(0x3e9);
            }
        }
    }
    func_02026d6c();
    return a->health;
}
