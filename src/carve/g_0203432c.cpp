// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/carve/g_0203432c.cpp (ROM 0x0203432C..0x02035FF8)
// Multi-Headed Boss & Tethered Neck/Head Actor State Machine (Actor 0x2C/0x2D)
// Target compiler: Metrowerks CodeWarrior for Nintendo DS (dsi/1.2p1)
// ============================================================================

#include "../region.h"

extern "C" void _Z10F_020360c0P5Actor(...);
extern "C" void _Z10F_02036064P5Actor(...);
extern "C" void a5_sound(...);
extern "C" void _Z10F_0203614cP5Actor(...);

extern "C" void func_0204c178(...);
extern "C" void func_02050390(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void func_0204fd40(...);
extern "C" void _Z10F_02035ff8P5Actor(...);
extern "C" void func_0200db54(...);
extern "C" void Ent_Free(...);
#pragma cplusplus off

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

// OAM / sprite attribute bitfield at BossActor+0x1C
typedef struct {
    u32 b0  : 2;
    u32 lo  : 14;
    u32 b16 : 4;
    u32 b20 : 4;
    u32 hi  : 8;
} Bits1c;

// Secondary render bitfield at BossActor+0x5E
typedef struct {
    u8 lo : 2;
    u8 hi : 6;
} Bits5e;

// Boss / neck / head entity structure (size 0x80 bytes)
typedef struct BossActor {
    /* 0x00 */ u8  pad00[8];
    /* 0x08 */ u8  category;        // Entity category (3 = boss/enemy part)
    /* 0x09 */ u8  actorId;         // Actor type ID (0x2C = head/neck, 0x2D = body/base)
    /* 0x0A */ u8  variant;         // Part role (0 = head, 1 = neck root, 2 = neck segment, 3 = base, 4 = effect)
    /* 0x0B */ u8  subType;         // Phase / head configuration index (0, 1, 2)
    /* 0x0C */ u32 moveSpeed;       // Movement speed (8.8 fixed-point)
    /* 0x10 */ u8  pad10[4];
    /* 0x14 */ u8  state;           // Primary state-machine phase index
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;           // Primary frame countdown timer
    /* 0x18 */ u8  timer2;          // Secondary countdown timer
    /* 0x19 */ u8  pad19[3];
    /* 0x1C */ union {
        u32    flags1c;             // Raw 32-bit OAM / color-affinity word
        Bits1c bits1c;              // Bitfield view (b0 = visible, b16/b20 = player color affinity)
    };
    /* 0x20 */ u8  pad20[8];
    /* 0x28 */ u8  animFrame;       // Animation frame / phase offset
    /* 0x29 */ u8  animFlags;       // Animation status flags (0x01 = cue, 0x80 = finished)
    /* 0x2A */ u8  facingOctant;    // 8-way facing direction (0..7)
    /* 0x2B */ u8  moveAngle;       // 32-step movement direction angle
    /* 0x2C */ u8  pad2C[4];
    /* 0x30 */ union {
        s32 fixedX;                 // 16.16 fixed-point world X position
        struct {
            u16 fracX;              // Sub-pixel X fraction
            s16 posX;               // Integer pixel X coordinate (+0x32)
        };
    };
    /* 0x34 */ union {
        s32 fixedY;                 // 16.16 fixed-point world Y position
        struct {
            u16 fracY;              // Sub-pixel Y fraction
            s16 posY;               // Integer pixel Y coordinate (+0x36)
        };
    };
    /* 0x38 */ u8  pad38[2];
    /* 0x3A */ s16 posZ;            // World Z / vertical height offset
    /* 0x3C */ u8  colFlags;        // Collision active flags (0x80 = vulnerable/solid)
    /* 0x3D */ u8  hitFlashTimer;   // Hit-flash / knockback timer
    /* 0x3E */ u8  pad3E;
    /* 0x3F */ u8  hitMask;         // Hitbox interaction mask (0x3F, 0x40)
    /* 0x40 */ u8  pad40;
    /* 0x41 */ u8  hitStatus;       // Hit detection status (0x80 = struck this frame)
    /* 0x42 */ u8  pad42[2];
    /* 0x44 */ u8  attackPower;     // Damage dealt by colliding weapon/actor
    /* 0x45 */ u8  health;          // Remaining health points
    /* 0x46 */ s8  recoilSpeed;     // Signed knockback impulse speed
    /* 0x47 */ u8  pad47;
    /* 0x48 */ u8* hitboxData;      // Pointer to hitbox descriptor table
    /* 0x4C */ struct BossActor* collider; // Actor that struck this entity
    /* 0x50 */ u8  pad50[4];
    /* 0x54 */ struct BossActor* parent;   // Owner / controller entity pointer
    /* 0x58 */ struct BossActor* link;     // Next segment in neck chain or base anchor
    /* 0x5C */ u8  pad5C[2];
    /* 0x5E */ Bits5e flags5e;      // Secondary 2-bit render mode field
    /* 0x5F */ u8  pad5F[5];
    /* 0x64 */ u32 targetActor;     // Target player actor pointer/handle
    /* 0x68 */ u8  pad68[6];
    /* 0x6E */ u16 phaseFlags;      // Head combat phase flags
    /* 0x70 */ struct BossActor* subActor0; // Companion overlay sprite or neck slot 0
    /* 0x74 */ union {
        struct BossActor*  subActor1; // Neck slot 1 on base anchor
        struct BossActor** slotRef;   // Pointer to the base anchor's occupied neck slot
        struct {
            u8 pad74;
            u8 sideIndex;           // Left/right head index (0 or 1)
            u8 orbitAngle;          // Orbit angle byte (0x40 or 0x80)
            u8 pad77;
        };
    };
    /* 0x78 */ struct BossActor* subActor2; // Neck slot 2 on base anchor
    /* 0x7C */ union {
        struct BossActor* partner;  // Linked neck/base actor pointer
        struct {
            union {
                u16 tetherDist;     // Radial tether distance / step counter
                struct {
                    u8 headCount;   // Number of active heads remaining on controller
                    u8 readyMask;   // Bitmask of heads that have finished intro
                };
            };
            u8 slotIndex;           // Head slot index into g_entSlots (0 or 1)
            u8 tickCounter;         // Per-frame free-running counter
        };
    };
} BossActor;

// Per-player 0x94-byte slot entry in En_fxTable
typedef struct {
    u32 actor;
    u8  pad04[0x90];
} PlayerSlotEntry;

enum BossConstants {
    BOSS_ACTOR_HEAD      = 0x2C,
    BOSS_ACTOR_BASE      = 0x2D,
    BOSS_COLOR_BASE      = 7,
    BOSS_SFX_ROAR        = 0x9E,
    BOSS_SFX_VULNERABLE  = 0xA2,
    BOSS_SFX_SHOOT       = 0xA5,
};

// Descriptive aliases mapped to exact ROM symbol names
#define Boss_SpawnDualHeads       func_0203432c
#define Boss_SpawnSingleHead      func_02034508
#define Boss_PullSegmentToward    func_0203464c
#define Boss_UpdateNeckChain      func_02034730
#define Boss_SpawnTrailEffect     func_020347a8
#define Boss_DispatchPart         func_020347dc
#define BossHead_Init             func_02034878
#define BossHead_IntroExtend      func_02034a64
#define BossHead_IntroWait        func_02034b44
#define BossHead_Phase0Move       func_02034bb4
#define BossHead_Phase0Open       func_02034c2c
#define BossHead_Phase0Stunned    func_02034c78
#define BossHead_Phase0Recover    func_02034cf4
#define BossHead_Phase1Intro      func_02034d64
#define BossHead_Phase1Aim        func_02034db4
#define BossHead_Phase1Charge     func_02034ea0
#define BossHead_Phase1Attack     func_02034f74
#define BossHead_Phase1Open       func_02034fd8
#define BossHead_Phase1Stunned    func_02035020
#define BossHead_Phase1Recover    func_0203507c
#define BossHead_Phase2Intro      func_020350cc
#define BossHead_Phase2Orbit      func_02035148
#define BossHead_Phase2Open       func_02035194
#define BossHead_Phase2Stunned    func_020351dc
#define BossHead_Phase2Recover    func_020352c8
#define BossHead_Phase2Aim        func_02035370
#define BossHead_Phase2Chase      func_02035438
#define BossHead_Phase2Bite       func_02035588
#define BossHead_DeathThrash      func_02035600
#define BossHead_DeathShake       func_02035658
#define BossHead_DeathWait        func_0203569c
#define BossJaw_Init              func_020356bc
#define BossJaw_Idle              func_020356f4
#define BossJaw_ChargeShot        func_02035740
#define BossJaw_FireShot          func_02035780
#define BossHead_ApplyDamage      func_02035860
#define BossHead_CheckHit         func_020358c4
#define BossHead_AssignColor      func_02035a8c
#define BossHead_AssignSplitColor func_02035ba4
#define BossHead_EnableWeakPoint  func_02035c3c
#define BossHead_CloseWeakPoint   func_02035c98
#define BossHead_ResetColor       func_02035ce8
#define BossHead_SpawnNeckNodes   func_02035d50
#define BossHead_Explode          func_02035f18
#define BossHead_SpawnProjectile  func_02035f9c

BossActor* func_0204bd80();
BossActor* Func_0204bcc8();
BossActor* func_0204bd00();
void Obj_SetTile();
void Obj_Commit();
u32 Rand32();

extern const u16 data_020f2680[];
typedef void (*ActFn)(BossActor*);
extern ActFn data_020d11e0[];
extern ActFn data_020d11c0[];
extern u32 data_021348c0[];
extern const u8 data_020d119f[][3];
void* GetGlobalContext();
s32 _Z11Game_IsBusyv();
u8* WmManager_instance();
BossActor* F_02076858();
s32 Ent_InheritDir();
extern PlayerSlotEntry En_fxTable[];
u32 Layout_FindNext();
s32 L_02084fd0();
void L_02086200();
extern const s16 data_020d7e58[];
extern const s8 data_020f2671[];
s32 L_02086220();
#define ABS(x) ((x) < 0 ? -(x) : (x))
extern const u8 data_020f266e[];
extern const u8 data_020f266b[];
extern const u8 data_020f2668[];
extern u8 data_020d11ac[];
extern s8 data_020f2686[];
extern u8 data_0212c7c8[];
extern const u16 data_020f267a[];
BossActor* func_0204bdb8();
extern u8 data_020d119c[];
extern u8 data_020d11a4[];
extern const u32 g_entSlots[];
void Ent_PlaySfx();
void Thumb_02085f80();
extern s8 data_020f2675[];

void Boss_PullSegmentToward();
void BossHead_ApplyDamage();
s32 BossHead_CheckHit();
void BossHead_AssignColor();
void BossHead_AssignSplitColor();
void BossHead_EnableWeakPoint();
void BossHead_CloseWeakPoint();
void BossHead_ResetColor();
s32 BossHead_SpawnNeckNodes();
void BossHead_Explode();
void BossHead_SpawnProjectile();

// rom: 0x203432c func_0203432c
// Spawns the dual-headed boss configuration (two heads, two bases, and two anchors).
s32 Boss_SpawnDualHeads(BossActor* p)
{
    BossActor* e0;
    BossActor* e1;
    BossActor* e2;
    BossActor* e3;
    BossActor* e4;
    BossActor* e5;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    if ((e4 = func_0204bd00()) == 0)
        goto fail;
    if ((e5 = func_0204bd00()) == 0)
        goto fail;
    e0->category = 3;
    e1->category = 3;
    e2->category = 3;
    e3->category = 3;
    e4->category = 3;
    e5->category = 3;
    e0->actorId = BOSS_ACTOR_HEAD;
    e1->actorId = BOSS_ACTOR_HEAD;
    e2->actorId = BOSS_ACTOR_BASE;
    e3->actorId = BOSS_ACTOR_BASE;
    e4->actorId = BOSS_ACTOR_HEAD;
    e5->actorId = BOSS_ACTOR_HEAD;
    e0->variant = 1;
    e1->variant = 1;
    e4->variant = 3;
    e5->variant = 3;
    e2->subType = 1;
    e3->subType = 1;
    e4->subType = 1;
    e5->subType = 1;
    e0->parent = p;
    e1->parent = p;
    e2->parent = p;
    e3->parent = p;
    e4->parent = p;
    e5->parent = p;
    e0->link = e4;
    e1->link = e5;
    e2->link = e4;
    e3->link = e5;
    e0->sideIndex = 0;
    e1->sideIndex = 1;
    e0->orbitAngle = 0x80;
    e1->orbitAngle = 0x80;
    e0->partner = e2;
    e1->partner = e3;
    e3->slotIndex = 1;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    func_02050390(p, e2, 0, -0x180000);
    func_02050390(p, e3, 0, 0x180000);
    func_02050390(p, e4, 0, -0x180000);
    func_02050390(p, e5, 0, 0x180000);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(4, e3);
    func_0204c178(5, e4);
    func_0204c178(5, e5);
    p->headCount = 2;
    p->readyMask = 0;
    return 1;
fail:
    return 0;
}

// rom: 0x2034508 func_02034508
// Spawns the single-headed boss configuration (two orbiters, one base, one anchor).
s32 Boss_SpawnSingleHead(BossActor* p)
{
    BossActor* e0;
    BossActor* e1;
    BossActor* e2;
    BossActor* e3;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    e0->category = 3;
    e1->category = 3;
    e2->category = 3;
    e3->category = 3;
    e0->actorId = BOSS_ACTOR_HEAD;
    e1->actorId = BOSS_ACTOR_HEAD;
    e2->actorId = BOSS_ACTOR_BASE;
    e3->actorId = BOSS_ACTOR_HEAD;
    e0->variant = 1;
    e1->variant = 1;
    e3->variant = 3;
    e2->subType = 2;
    e3->subType = 2;
    e0->parent = p;
    e1->parent = p;
    e2->parent = p;
    e3->parent = p;
    e0->link = e3;
    e1->link = e3;
    e2->link = e3;
    e0->sideIndex = 0;
    e1->sideIndex = 1;
    e0->orbitAngle = 0x80;
    e1->orbitAngle = 0x40;
    e0->partner = e2;
    e1->partner = e2;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    Ent_RecalcBox(p, e2);
    Ent_RecalcBox(p, e3);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(5, e3);
    e2->moveAngle = 0x20;
    p->readyMask = 0;
    p->headCount = 1;
    return 1;
fail:
    return 0;
}

// rom: 0x203464c func_0203464c
// Pulls actor `a` toward anchor `b` while maintaining maximum tether radius `c`.
void Boss_PullSegmentToward(BossActor* a, BossActor* b, u32 c)
{
    s32 ang;
    ang = L_02086220((s16)(b->posX - a->posX), (s16)(b->posY - a->posY));
    if (c < 4)
        c = 4;
    {
        s32 d = b->fixedX - a->fixedX;
        s32 s = (c * data_020d7e58[ang]) << 8;
        s32 m = d - s;
        if (s < 0)
            s = -s;
        if (d < 0)
            d = -d;
        if (d - s <= 0)
            m = 0;
        a->fixedX += m;
    }
    {
        s32 d = b->fixedY - a->fixedY;
        s32 s = -((c * data_020d7e58[ang + 0x40]) << 8);
        s32 m = d - s;
        if (s < 0)
            s = -s;
        if (d < 0)
            d = -d;
        if (d - s <= 0)
            m = 0;
        a->fixedY += m;
    }
}

// rom: 0x2034730 func_02034730
// Updates the 4-segment neck chain connecting the head to its base.
void Boss_UpdateNeckChain(BossActor* a, BossActor* b)
{
    BossActor* c;
    BossActor* d;
    Boss_PullSegmentToward(b, a, b->parent->tetherDist);
    c = b->link;
    Boss_PullSegmentToward(c, b, c->parent->tetherDist);
    d = c->link;
    Boss_PullSegmentToward(d, c, d->parent->tetherDist);
    c = d->link;
    Boss_PullSegmentToward(c, d, c->tetherDist);
    func_02050390(c, c->subActor0, 0, 1);
}

// rom: 0x20347a8 func_020347a8
// Spawns an afterimage / trail effect actor at `a`'s position.
void Boss_SpawnTrailEffect(BossActor* a)
{
    BossActor* e = func_0204bd80(BOSS_ACTOR_HEAD);
    if (e == 0)
        return;
    e->variant = 4;
    e->timer = a->timer;
    Ent_RecalcBox(a, e);
}

// rom: 0x20347dc func_020347dc
// Dispatches the state machine for a boss head (variant 0) or auxiliary part.
void Boss_DispatchPart(BossActor* a)
{
    if (a->variant == 0) {
        data_020d11e0[a->state](a);
        a->tickCounter--;
    } else {
        data_020d11c0[a->state](a);
    }
    if (_Z11Game_IsBusyv(GetGlobalContext()) != 0)
        return;
    if (data_021348c0[1] != *WmManager_instance()) {
        u32 v = *WmManager_instance();
        data_021348c0[0] = 0xb4;
        data_021348c0[1] = v;
    }
    if (data_021348c0[0] != 0)
        data_021348c0[0]--;
}

// rom: 0x2034878 func_02034878
// Initializes a boss head and spawns its neck chain according to `subType` (0..2).
void BossHead_Init(BossActor* a)
{
    BossActor* e;
    if (BossHead_SpawnNeckNodes(a) == 0)
        return;
    switch (a->subType) {
    case 0:
        a->state = 1;
        a->timer = 0x78;
        a->timer2 = 0x96;
        a->moveSpeed = 0x100;
        a->health = data_020f266e[data_0212c7c8[6] - 1];
        a->tetherDist = 0x10;
        Obj_SetTile(a, 3);
        break;
    case 1:
        a->state = 7;
        a->timer = 0x3c;
        a->health = data_020f266b[data_0212c7c8[6] - 1];
        a->tetherDist = 0x10;
        Obj_SetTile(a, 3);
        e = F_02076858(0xf, 2, 0x20);
        if (e != 0)
            Ent_RecalcBox(a, e);
        break;
    case 2: {
        u8 d;
        a->state = 0xe;
        a->timer = 0x96;
        a->moveSpeed = 0x100;
        a->health = data_020f2668[data_0212c7c8[6] - 1];
        a->tetherDist = 0x10;
        a->moveAngle = Rand32() & 0x1f;
        d = ((a->moveAngle + 2) >> 2) & 7;
        a->facingOctant = d;
        Obj_SetTile(a, (u8)(d + 0x14));
        e = F_02076858(0xf, 2, 0x20);
        if (e != 0)
            Ent_RecalcBox(a, e);
        Ent_PlaySfx(BOSS_SFX_ROAR);
        break;
    }
    }
    a->bits1c.b20 = a->parent->bits1c.b16;
    a->bits1c.b16 = a->bits1c.b20;
    a->bits1c.b0 = 1;
    a->hitboxData = data_020d119c;
    a->tickCounter = Rand32();
    data_021348c0[0] = 0;
    data_021348c0[1] = 0;
}

// rom: 0x2034a64 func_02034a64
// Extends the head outward from its parent base during the intro sequence.
void BossHead_IntroExtend(BossActor* a)
{
    s16 x;
    s16 y;
    if (data_0212c7c8[5] & 0x80)
        return;
    if (a->timer != 0) {
        u8 d;
        if (--a->timer != 0)
            return;
        d = ((a->moveAngle + 0x10) >> 5) & 7;
        a->facingOctant = d;
        Obj_SetTile(a, (u8)(d + 0x14));
        Ent_PlaySfx(BOSS_SFX_ROAR);
    }
    x = (a->tetherDist * data_020d7e58[a->moveAngle]) >> 8;
    y = -4 - ((a->tetherDist * data_020d7e58[a->moveAngle + 0x40]) >> 8);
    func_02050390(a->parent, a, x << 16, y << 16);
    a->tetherDist += 1;
    if (a->tetherDist >= 0x40) {
        a->state = 2;
        a->timer = 0x3c;
    }
}

// rom: 0x2034b44 func_02034b44
// Waits after intro extension, then marks this head slot ready on the parent.
void BossHead_IntroWait(BossActor* a)
{
    if (--a->timer != 0)
        return;
    a->state = 3;
    a->timer = 0x5a;
    a->moveSpeed = data_020f267a[data_0212c7c8[6] - 1];
    a->parent->readyMask |= g_entSlots[a->slotIndex];
}

// rom: 0x2034bb4 func_02034bb4
// Moves the head in phase 0 and transitions to the color-vulnerable state.
void BossHead_Phase0Move(BossActor* a)
{
    _Z10F_020360c0P5Actor(a);
    if (--a->timer != 0)
        return;
    a->state = 4;
    BossHead_AssignColor(a);
    a->subActor0->bits1c.b20 = a->bits1c.b20;
    a->subActor0->bits1c.b16 = a->subActor0->bits1c.b20;
}

// rom: 0x2034c2c func_02034c2c
// Plays the mouth-opening animation before exposing the phase-0 weak point.
void BossHead_Phase0Open(BossActor* a)
{
    _Z10F_02036064P5Actor(a);
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->state = 5;
    a->timer = 0x5a;
    BossHead_EnableWeakPoint(a);
}

// rom: 0x2034c78 func_02034c78
// Handles player hits while vulnerable in phase 0.
void BossHead_Phase0Stunned(BossActor* a)
{
    if (BossHead_CheckHit(a) != 0 && a->health == 0) {
        BossHead_Explode(a);
        return;
    }
    if (a->timer == 0) {
        if (a->hitFlashTimer == 0) {
            a->state = 6;
            BossHead_CloseWeakPoint(a);
        }
    } else {
        a->timer--;
    }
    _Z10F_02036064P5Actor(a);
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
}

// rom: 0x2034cf4 func_02034cf4
// Closes the weak point and returns the head to phase-0 movement.
void BossHead_Phase0Recover(BossActor* a)
{
    u8 d;
    _Z10F_02036064P5Actor(a);
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->state = 3;
    a->timer = 0x3c;
    BossHead_ResetColor(a);
    d = ((a->moveAngle + 2) >> 2) & 7;
    a->facingOctant = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2034d64 func_02034d64
// Completes the phase-1 intro countdown and signals readiness.
void BossHead_Phase1Intro(BossActor* a)
{
    if (--a->timer != 0)
        return;
    a->state = 8;
    a->parent->readyMask |= g_entSlots[a->slotIndex];
    Ent_PlaySfx(BOSS_SFX_ROAR);
}

// rom: 0x2034db4 func_02034db4
// Selects a target player and aims the head for a phase-1 charge.
void BossHead_Phase1Aim(BossActor* a)
{
    u8 d;
    if (a->timer != 0) {
        a->timer--;
        return;
    }
    a->state = 9;
    a->timer = (Rand32() & 0x3f) + 0xb4;
    a->moveSpeed = data_0212c7c8[0] != 2 ? 0x120 : 0x100;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        if (data_021348c0[0] == 0)
            a->targetActor = En_fxTable[*WmManager_instance()].actor;
        if (a->targetActor == 0)
            a->targetActor = Layout_FindNext();
    } else {
        a->targetActor = Layout_FindNext();
    }
    if (a->targetActor == 0)
        return;
    a->moveAngle = L_02084fd0(a, a->targetActor);
    d = ((a->moveAngle + 2) >> 2) & 7;
    a->facingOctant = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2034ea0 func_02034ea0
// Steers the head toward its target during phase 1.
void BossHead_Phase1Charge(BossActor* a)
{
    if (a->phaseFlags & 0x80) {
        a->state = 0xb;
        BossHead_AssignColor(a);
        return;
    }
    if (a->hitStatus & 0x80) {
        u8 i = a->collider->variant;
        if (i < 4)
            a->targetActor = En_fxTable[i].actor;
    }
    if (--a->timer != 0) {
        if ((a->timer & 3) == 0) {
            s32 d;
            L_02086200(a, L_02084fd0(a, a->targetActor));
            d = ((a->moveAngle + 2) >> 2) & 7;
            if (d != a->facingOctant) {
                a->facingOctant = d;
                Obj_SetTile(a, (u8)(a->facingOctant + 0x14));
            }
        }
        func_0204fd40(a);
        return;
    }
    a->state = 0xa;
}

// rom: 0x2034f74 func_02034f74
// Fires a projectile during the phase-1 attack animation.
void BossHead_Phase1Attack(BossActor* a)
{
    if (a->phaseFlags & 0x80) {
        a->state = 0xb;
        BossHead_AssignColor(a);
        Ent_RecalcBox(a->link, a);
        return;
    }
    Obj_Commit(a);
    if (a->animFlags & 1) {
        a->animFlags = 0;
        BossHead_SpawnProjectile(a);
        return;
    }
    if (a->animFlags & 0x80)
        a->state = 8;
}

// rom: 0x2034fd8 func_02034fd8
// Opens the weak point when stunned in phase 1.
void BossHead_Phase1Open(BossActor* a)
{
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->state = 0xc;
    a->timer = 0xf0;
    BossHead_EnableWeakPoint(a);
}

// rom: 0x2035020 func_02035020
// Processes damage while vulnerable in phase 1.
void BossHead_Phase1Stunned(BossActor* a)
{
    if (a->timer != 0) {
        a->timer--;
        if (BossHead_CheckHit(a) == 0)
            return;
        if (a->health != 0)
            return;
        BossHead_Explode(a);
        return;
    }
    if (a->hitFlashTimer != 0)
        return;
    a->state = 0xd;
    BossHead_CloseWeakPoint(a);
}

// rom: 0x203507c func_0203507c
// Recovers from stun in phase 1 and resets color affinity.
void BossHead_Phase1Recover(BossActor* a)
{
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->state = 8;
    a->timer = 0x1e;
    a->tetherDist = 0x10;
    BossHead_ResetColor(a);
}

// rom: 0x20350cc func_020350cc
// Advances the head during the phase-2 intro and sets its initial speed.
void BossHead_Phase2Intro(BossActor* a)
{
    func_0204fd40(a);
    if (--a->timer != 0)
        return;
    a->state = 0xf;
    a->moveSpeed = data_020f2680[data_0212c7c8[6] - 1];
    a->phaseFlags = 1;
    a->parent->readyMask |= g_entSlots[a->slotIndex];
}

// rom: 0x2035148 func_02035148
// Orbits the head in phase 2 until both heads trigger the dual-color stun.
void BossHead_Phase2Orbit(BossActor* a)
{
    if ((a->phaseFlags & 0xc0) == 0xc0) {
        a->state = 0x10;
        BossHead_AssignColor(a);
        BossHead_AssignSplitColor(a);
        Ent_RecalcBox(a->link, a);
        return;
    }
    a->phaseFlags &= 0x3f;
    _Z10F_02035ff8P5Actor(a);
}

// rom: 0x2035194 func_02035194
// Opens the weak point when stunned in phase 2.
void BossHead_Phase2Open(BossActor* a)
{
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->state = 0x11;
    a->timer = 0xf0;
    BossHead_EnableWeakPoint(a);
}

// rom: 0x20351dc func_020351dc
// Processes hits in phase 2 and triggers death thrashing when health reaches zero.
void BossHead_Phase2Stunned(BossActor* a)
{
    if (a->timer != 0) {
        a->timer--;
        if (BossHead_CheckHit(a) == 0)
            return;
        if (a->health != 0)
            return;
        a->health = 0xff;
        a->state = 0x16;
        a->timer = 0xb4;
        a->colFlags &= 0x7f;
        a->flags5e.lo = 3;
        if (a->subActor0 != 0) {
            a->subActor0->colFlags &= 0x7f;
            a->subActor0->flags5e.lo = 3;
        }
        a->moveAngle = Rand32() & 0xf;
        a->moveSpeed = 0x400;
        a->tetherDist = 0xf;
        a->parent->phaseFlags = 0xffff;
        return;
    }
    if (a->hitFlashTimer != 0)
        return;
    a->state = 0x12;
    a->phaseFlags ^= 2;
    BossHead_CloseWeakPoint(a);
}

// rom: 0x20352c8 func_020352c8
// Recovers from phase-2 stun and alternates between orbit and chase sub-phases.
void BossHead_Phase2Recover(BossActor* a)
{
    u8 d;
    if (a->subActor0 != 0)
        Obj_Commit(a->subActor0);
    Obj_Commit(a);
    if (!(a->animFlags & 0x80))
        return;
    a->tetherDist = 0x10;
    BossHead_ResetColor(a);
    if (a->phaseFlags & 2) {
        a->state = 0x13;
        a->timer = 0x1e;
        return;
    }
    a->state = 0xe;
    a->timer = 0x96;
    a->moveSpeed = 0x100;
    a->moveAngle = Ent_InheritDir(a->parent, a);
    d = ((a->moveAngle + 2) >> 2) & 7;
    a->facingOctant = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2035370 func_02035370
// Aims at a player before beginning a phase-2 chase.
void BossHead_Phase2Aim(BossActor* a)
{
    u8 d;
    if (a->timer != 0) {
        a->timer--;
        return;
    }
    a->state = 0x14;
    a->timer = 0x78;
    a->moveSpeed = 0x120;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        if (data_021348c0[0] == 0)
            a->targetActor = En_fxTable[*WmManager_instance()].actor;
        if (a->targetActor == 0)
            a->targetActor = Layout_FindNext();
    } else {
        a->targetActor = Layout_FindNext();
    }
    a->moveAngle = L_02084fd0(a, a->targetActor);
    d = ((a->moveAngle + 2) >> 2) & 7;
    a->facingOctant = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2035438 func_02035438
// Chases the targeted player during phase 2.
void BossHead_Phase2Chase(BossActor* a)
{
    if ((a->phaseFlags & 0xc0) == 0xc0) {
        a->state = 0x10;
        BossHead_AssignColor(a);
        BossHead_AssignSplitColor(a);
        Ent_RecalcBox(a->link, a);
        return;
    }
    a->phaseFlags &= 0x3f;
    if ((a->hitStatus & 0x80) && a->collider->variant < 4) {
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
            if (data_021348c0[0] == 0)
                a->targetActor = En_fxTable[*WmManager_instance()].actor;
            if (a->targetActor == 0)
                a->targetActor = En_fxTable[a->collider->variant].actor;
        } else {
            a->targetActor = En_fxTable[a->collider->variant].actor;
        }
    }
    if (--a->timer != 0) {
        if ((a->timer & 3) == 0) {
            s32 d;
            L_02086200(a, L_02084fd0(a, a->targetActor));
            d = ((a->moveAngle + 2) >> 2) & 7;
            if (d != a->facingOctant) {
                a->facingOctant = d;
                Obj_SetTile(a, (u8)(a->facingOctant + 0x14));
            }
        }
        func_0204fd40(a);
        return;
    }
    a->state = 0x15;
}

// rom: 0x2035588 func_02035588
// Executes the projectile attack at the end of a phase-2 chase.
void BossHead_Phase2Bite(BossActor* a)
{
    if ((a->phaseFlags & 0xc0) == 0xc0) {
        a->state = 0x10;
        BossHead_AssignColor(a);
        BossHead_AssignSplitColor(a);
        Ent_RecalcBox(a->link, a);
        return;
    }
    a->phaseFlags &= 0x3f;
    Obj_Commit(a);
    if (a->animFlags & 1) {
        a->animFlags = 0;
        BossHead_SpawnProjectile(a);
        return;
    }
    if (a->animFlags & 0x80)
        a->state = 0x13;
}

// rom: 0x2035600 func_02035600
// Thrashes around randomly after taking fatal damage in phase 2.
void BossHead_DeathThrash(BossActor* a)
{
    u8 t;
    if (a->hitFlashTimer != 0)
        return;
    t = --a->timer;
    if (t == 0) {
        a->state = 0x17;
        return;
    }
    if ((t & 0xf) == 0) {
        a->moveAngle = Rand32() & 0x1f;
        a5_sound(0x2e);
    }
    func_0204fd40(a);
}

// rom: 0x2035658 func_02035658
// Shakes horizontally for 60 frames before final destruction.
void BossHead_DeathShake(BossActor* a)
{
    a->posX += data_020f2675[a->timer & 3];
    if (++a->timer >= 0x3c) {
        a->timer = 0x1e;
        a->state = 0x18;
    }
}

// rom: 0x203569c func_0203569c
// Waits 30 frames after shaking, then explodes the head.
void BossHead_DeathWait(BossActor* a)
{
    if (--a->timer == 0)
        BossHead_Explode(a);
}

// rom: 0x20356bc func_020356bc
// Initializes the companion jaw/overlay entity attached to a boss head.
void BossJaw_Init(BossActor* a)
{
    a->state = 1;
    a->health = 0xff;
    a->colFlags &= 0x7f;
    a->hitMask = 0x3f;
    a->hitboxData = data_020d11ac;
}

// rom: 0x20356f4 func_020356f4
// Waits for the parent head to become vulnerable in single-head mode before firing.
void BossJaw_Idle(BossActor* a)
{
    BossActor* p = a->parent;
    if (p->subType != 0 || p->parent->headCount != 1)
        return;
    if (!(a->colFlags & 0x80))
        return;
    a->state = 2;
    a->timer = (Rand32() + 0x1e) & 0xf;
}

// rom: 0x2035740 func_02035740
// Counts down before firing a defensive shot while the weak point is open.
void BossJaw_ChargeShot(BossActor* a)
{
    if (--a->timer == 0) {
        a->state = 3;
        Obj_SetTile(a, 9);
    }
    if (!(a->colFlags & 0x80))
        a->state = 1;
}

// rom: 0x2035780 func_02035780
// Animates the jaw height offset and spawns a projectile aimed at a random player.
void BossJaw_FireShot(BossActor* a)
{
    a->posZ = data_020f2671[(a->animFlags >> 4) & 3];
    a->parent->posZ = a->posZ;
    if (a->animFlags & 1) {
        BossActor* e = func_0204bdb8(0xd);
        if (e != 0) {
            e->moveAngle = Ent_InheritDir(a, En_fxTable[Rand32() % data_0212c7c8[0]].actor);
            Ent_RecalcBox(a, e);
            a->animFlags = 0;
            Ent_PlaySfx(BOSS_SFX_SHOOT);
        }
    } else if (a->animFlags == 0x80) {
        a->state = 2;
        a->timer = (Rand32() + 0x1e) & 0xf;
        Obj_SetTile(a, 8);
    }
    if (!(a->colFlags & 0x80))
        a->state = 1;
}

// rom: 0x2035860 func_02035860
// Deducts health from `a` based on `b`'s collider attack power and sets hit-flash.
void BossHead_ApplyDamage(BossActor* a, BossActor* b)
{
    s32 k;
    a->phaseFlags |= 1;
    if (a->health < b->collider->attackPower)
        a->health = 0;
    else
        a->health -= b->collider->attackPower;
    k = b->collider->recoilSpeed;
    if (k < 0)
        k = -0x10 - k;
    else
        k = k + 0x10;
    a->hitFlashTimer = k;
    if (a->subActor0 != 0)
        a->subActor0->hitFlashTimer = a->hitFlashTimer;
    Thumb_02085f80(0x2d); /* Ent_PlaySfx; tail call needs the Thumb-bit alias */
}

// rom: 0x20358c4 func_020358c4
// Verifies whether the head (and/or its split-color overlay) was struck by matching player color(s).
s32 BossHead_CheckHit(BossActor* a)
{
    BossActor* o = a->subActor0;
    u32 flags;
    if (o != 0 && o->bits1c.b20 == a->bits1c.b20) {
        if (a->hitStatus & 0x80) {
            if ((u16)(a->hitStatus - 0x84) <= 0x9f) {
                if (a->bits1c.b20 - BOSS_COLOR_BASE != a->collider->variant)
                    goto end;
                BossHead_ApplyDamage(a, a);
                return 1;
            }
            a->hitFlashTimer = 0xf8;
            o->hitFlashTimer = 0xf8;
            goto end;
        }
        if (o->hitStatus & 0x80) {
            if ((u16)(o->hitStatus - 0x84) <= 0x9f) {
                if (o->bits1c.b20 - BOSS_COLOR_BASE != o->collider->variant)
                    goto end;
                BossHead_ApplyDamage(a, o);
                return 1;
            }
            a->hitFlashTimer = 0xf8;
            o->hitFlashTimer = 0xf8;
        }
        goto end;
    }
    flags = 0;
    if ((a->hitStatus & 0x80) && (u16)(a->hitStatus - 0x84) <= 0x9f) {
        flags = 0x10;
        if (a->bits1c.b20 - BOSS_COLOR_BASE == a->collider->variant)
            flags |= 1;
    }
    if (o != 0 && (o->hitStatus & 0x80) && (u16)(o->hitStatus - 0x84) <= 0x9f) {
        flags |= 0x20;
        if (o->bits1c.b20 - BOSS_COLOR_BASE == o->collider->variant)
            flags |= 2;
    }
    if (flags == 0)
        goto end;
    flags &= 3;
    if (flags == 3) {
        BossActor* t = a;
        if (o != 0 && a->collider->attackPower < o->collider->attackPower)
            t = o;
        BossHead_ApplyDamage(a, t);
        return 1;
    }
    if (flags == 0) {
        a->hitFlashTimer = 0xf8;
        if (a->subActor0 != 0)
            a->subActor0->hitFlashTimer = 0xf8;
    }
end:
    return 0;
}

// rom: 0x2035a8c func_02035a8c
// Assigns a random player color affinity to the head and its jaw overlay.
void BossHead_AssignColor(BossActor* a)
{
    void* ctx;
    BossActor* o;
    a->bits1c.b20 = Rand32() % data_0212c7c8[0] + BOSS_COLOR_BASE;
    a->bits1c.b16 = a->bits1c.b20;
    if (a->subActor0 != 0) {
        ctx = GetGlobalContext();
        if (a->phaseFlags != 0 && _Z11Game_IsBusyv(ctx) != 0) {
            u32 r = Rand32();
            o = a->subActor0;
            o->bits1c.b20 = r % data_0212c7c8[0] + BOSS_COLOR_BASE;
            a->subActor0->bits1c.b16 = a->subActor0->bits1c.b20;
        } else {
            a->subActor0->bits1c.b20 = a->bits1c.b16;
            a->subActor0->bits1c.b16 = a->subActor0->bits1c.b20;
        }
        a->subActor0->bits1c.b0 = 1;
        Obj_SetTile(a->subActor0, 5);
    }
    Obj_SetTile(a, 4);
    Ent_PlaySfx(BOSS_SFX_VULNERABLE);
}

// rom: 0x2035ba4 func_02035ba4
// Assigns a distinct second player color to the jaw overlay in multiplayer mode.
void BossHead_AssignSplitColor(BossActor* a)
{
    u32 r;
    BossActor* o;
    if (a->subActor0 == 0)
        return;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0)
        return;
    r = Rand32();
    o = a->subActor0;
    o->bits1c.b20 = data_020d119f[a->bits1c.b16][r % (data_0212c7c8[0] - 1)];
    a->subActor0->bits1c.b16 = a->subActor0->bits1c.b20;
}

// rom: 0x2035c3c func_02035c3c
// Enables the vulnerable hitbox and weak-point animation on the head and jaw.
void BossHead_EnableWeakPoint(BossActor* a)
{
    BossActor* o = a->subActor0;
    if (o == 0)
        return;
    a->hitMask = 0x3f;
    a->hitboxData = data_020d11a4;
    o->colFlags |= 0x80;
    Obj_SetTile(a->subActor0, 8);
    a->subActor0->animFrame += Rand32() & 7;
}

// rom: 0x2035c98 func_02035c98
// Disables the weak-point hitbox and starts the mouth-closing animation.
void BossHead_CloseWeakPoint(BossActor* a)
{
    BossActor* o = a->subActor0;
    a->hitMask = 0x40;
    a->hitboxData = data_020d119c;
    if (o != 0) {
        o->colFlags &= 0x7f;
        Obj_SetTile(a->subActor0, 7);
    }
    Obj_SetTile(a, 6);
}

// rom: 0x2035ce8 func_02035ce8
// Restores the head's default neutral color and hides the jaw overlay.
void BossHead_ResetColor(BossActor* a)
{
    a->phaseFlags &= 0x3f;
    a->bits1c.b20 = a->parent->bits1c.b16;
    a->bits1c.b16 = a->bits1c.b20;
    if (a->subActor0 != 0)
        a->subActor0->flags1c &= ~3;
    Obj_SetTile(a, 3);
}

// rom: 0x2035d50 func_02035d50
// Spawns the jaw overlay (`e0`) and three neck chain segments (`e1..e3`) for head `p`.
s32 BossHead_SpawnNeckNodes(BossActor* p)
{
    BossActor* e0;
    BossActor* e1;
    BossActor* e2;
    BossActor* e3;
    BossActor* q;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    e0->category = 3;
    e1->category = 3;
    e2->category = 3;
    e3->category = 3;
    e0->actorId = BOSS_ACTOR_BASE;
    e1->actorId = BOSS_ACTOR_HEAD;
    e2->actorId = BOSS_ACTOR_HEAD;
    e3->actorId = BOSS_ACTOR_HEAD;
    e0->variant = 1;
    e1->variant = 2;
    e2->variant = 2;
    e3->variant = 2;
    e1->subType = (p->subType << 4) | 3;
    e2->subType = (p->subType << 4) | 2;
    e3->subType = (p->subType << 4) | 1;
    e0->parent = p;
    e1->parent = p;
    e2->parent = p;
    e3->parent = p;
    e1->link = p;
    e2->link = e1;
    e3->link = e2;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    Ent_RecalcBox(p, e2);
    Ent_RecalcBox(p, e3);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(4, e3);
    p->subActor0 = e0;
    if (p->subType == 2) {
        e1->timer = 0x1e;
        e2->timer = 0x3c;
        e3->timer = 0x5a;
    } else {
        e1->timer = 0xf;
        e2->timer = 0x1e;
        e3->timer = 0x2d;
    }
    q = p->link;
    if (q->subActor0 == 0) {
        q->subActor0 = e3;
        p->slotRef = &p->link->subActor0;
        return 1;
    }
    if (q->subActor1 == 0) {
        q->subActor1 = e3;
        p->slotRef = &p->link->subActor1;
        return 1;
    }
    q->subActor2 = e3;
    p->slotRef = &p->link->subActor2;
    return 1;
fail:
    return 0;
}

// rom: 0x2035f18 func_02035f18
// Destroys a defeated boss head, detaches its neck slot, and frees its jaw overlay.
void BossHead_Explode(BossActor* a)
{
    BossActor* e;
    *a->slotRef = 0;
    a->parent->headCount--;
    e = F_02076858(0xf, 1, 0);
    if (e != 0)
        Ent_RecalcBox(a, e);
    _Z10F_0203614cP5Actor(a);
    a->state = 0x19;
    a->flags1c &= ~3;
    a->colFlags &= 0x7f;
    a->health = 0;
    if (a->subActor0 != 0)
        Ent_Free(a->subActor0);
}

// rom: 0x2035f9c func_02035f9c
// Spawns a directional projectile in front of the head's current facing octant.
void BossHead_SpawnProjectile(BossActor* a)
{
    BossActor* e = func_0204bdb8(0xe);
    if (e == 0)
        return;
    e->moveAngle = a->facingOctant << 2;
    func_02050390(a, e, data_020f2686[a->facingOctant * 2] << 16, data_020f2686[a->facingOctant * 2 + 1] << 16);
    Ent_PlaySfx(BOSS_SFX_SHOOT);
}
