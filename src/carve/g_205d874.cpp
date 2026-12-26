extern "C" void* state_handlers_020d8c50[];
extern "C" void* state_handlers_020d8c6c[];
extern "C" void* state_handlers_020d8c8c[];
extern "C" void* state_handlers_020d8cb0[];
extern "C" void* state_handlers_020d8d08[];
extern "C" void* state_handlers_020d8db0[];
extern "C" void* state_handlers_020d8efc[];
extern "C" void* state_handlers_02115898[];
extern "C" void* state_handlers_021158a0[];
extern "C" void* state_handlers_021158ac[];
extern "C" void* state_handlers_0211593c[];
extern "C" void* state_handlers_02115950[];
extern "C" void* state_handlers_02115998[];
extern "C" void* state_handlers_021159a0[];
extern "C" void* state_handlers_021159c4[];
extern "C" void* state_handlers_021159d4[];
#include "region.h"
#include "trap_block.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef int BOOL;

struct Flags1c {
    u32 a : 2;
    u32 b : 4;
    u32 c : 2;
    u32 r8 : 6;
    u32 d : 2;
    u32 e : 4;
    u32 f : 4;
    u32 g : 1;
    u32 r25 : 5;
    u32 h : 2;
};

struct Bits2 {
    u8 lo : 2;
    u8 hi : 6;
};

struct MapLayerData {
    u8 pad00[4];
    u16 tiles[0x1000];     // +0x0004
    u8 tileAttrs[0x1000];  // +0x2004
};

struct StageEnt {
    u8 pad00[0x08];
    u8 kind;               // +0x08
    u8 pad09[0x01];
    u8 subtype;            // +0x0a
    u8 param;              // +0x0b
    s32 speed;             // +0x0c
    s32 velZ;              // +0x10
    u8 state;              // +0x14
    u8 subState;           // +0x15
    u8 pad16[0x01];
    u8 timer17;            // +0x17
    u8 timer18;            // +0x18
    u8 pad19[0x01];
    u8 field1a;            // +0x1a
    u8 field1b;            // +0x1b
    union {
        u32 raw1c;
        Flags1c flags1c;
    };                     // +0x1c
    u8 bounceFactor;       // +0x20
    u8 animTrigger;        // +0x21
    u8 pad22[0x01];
    u8 animId;             // +0x23
    u8 pad24[0x05];
    u8 animFlags;          // +0x29
    u8 dirIdx;             // +0x2a
    u8 moveAngle;          // +0x2b
    u8 pad2c[0x02];
    u8 hitResult;          // +0x2e
    u8 pad2f[0x01];
    union {
        u32 posX;
        struct {
            u16 xSub;
            union {
                s16 x;
                u16 xU;
            };
        };
    };                     // +0x30
    union {
        u32 posY;
        struct {
            u16 ySub;
            union {
                s16 y;
                u16 yU;
            };
        };
    };                     // +0x34
    union {
        u32 posZ;
        s32 posZS;
        struct {
            u16 zSub;
            s16 z;
        };
    };                     // +0x38
    u8 colFlags;           // +0x3c
    u8 pad3d[0x02];
    u8 colMask;            // +0x3f
    u8 damageType;         // +0x40
    u8 colHitFlags;        // +0x41
    u8 pad42[0x02];
    u8 damage;             // +0x44
    u8 pad45[0x01];
    u8 pushForce;          // +0x46
    u8 pad47[0x01];
    union {
        const void* hitbox;
        u32 hitboxAddr;
    };                     // +0x48
    StageEnt* collider;    // +0x4c
    u16 layerId;           // +0x50
    u8 roomIdx;            // +0x52
    u8 palSlot;            // +0x53
    union {
        StageEnt* childEnt;
        u32 dropParam;
    };                     // +0x54
    StageEnt* linkedEnt;   // +0x58
    u16 mask5c;            // +0x5c
    Bits2 bits5e;          // +0x5e
    u8 pad5f[0x01];
    union {
        u32 ruleDataAddr;
        u16* ruleCursor;
        struct {
            s16 targetX;   // +0x60
            s16 targetY;   // +0x62
        };
    };                     // +0x60
    u16 timer64;           // +0x64
    u16 prevInputMask;     // +0x66
    union {
        u32 flag68;
        struct {
            u16 savedTile; // +0x68
            u8 savedAttr;  // +0x6a
            u8 bgmMuted;   // +0x6b
        };
    };                     // +0x68
    u8 pad6c[0x02];
    u16 savedBgmVol;       // +0x6e
    u8 pad70[0x08];
    union {
        struct {
            u16 idleDelay;      // +0x78
            u16 activeDuration; // +0x7a
            u16 activeTimer;    // +0x7c
            u16 cycleTimer;     // +0x7e
        };
        struct {
            u8 triggerVal;      // +0x78
            u8 triggered;       // +0x79
            u16 tileIdx;        // +0x7a
            u8* tileAttrPtr;    // +0x7c
        };
    };                     // +0x78
};

struct Scroll648 {
    u8 pad[0x18];
    u16 x;
    u16 y;
};

struct Gate9c0 {
    u8 pad[0x0f];
    u8 b0f;
};

struct Player94 {
    u8 pad00[0x28];
    StageEnt* ent;         // +0x28
    u8 pad2c[0x5f];
    Bits2 bits8b;          // +0x8b
    u8 pad8c[0x08];
};

struct StageState7c8 {
    u8 playerCount;        // +0x00
    u8 stagePalette;       // +0x01
    u8 isSubArea;          // +0x02
    u8 pad03[0x02];
    u8 spawnFlag;          // +0x05
    u8 pad06[0x49];
    u8 warpTargetId;       // +0x4f
    u8 pad50[0x1e];
    u8 warpState;          // +0x6e
    u8 warpReadyMask;      // +0x6f
    u8 pad70[0x10];
    s16 spawnX;            // +0x80
    s16 spawnY;            // +0x82
};

struct G594 {
    u32 pad;
    u8 b;
};

#define TILE_AT(tx, ty) ((((tx) - g_0212c648.x) >> 4) | ((((ty) - g_0212c648.y) >> 4) << 6))
#define TILE_IDX(p)     TILE_AT((p)->x, (p)->y)

struct EnDropEntry {
    u32 value;
    u8 pad[0x90];
};

struct EnFlagsEntry {
    u16 flags;
    u8 pad[0x92];
};

extern "C" void lbl_0208aea0(...);
extern "C" u8 g_0212ceb5[];
extern "C" EnDropEntry g_0212ced8[];

extern "C" void func_02085ccc(...);
extern "C" void func_0205d874(StageEnt* p);
extern "C" void func_0205d898(StageEnt* p);
extern "C" StageEnt* func_0205d8e4(StageEnt* p);
extern "C" void func_0205d940(StageEnt* p);
extern "C" void func_0205d9c8(StageEnt* self);
extern "C" void func_0205d9d4(StageEnt* self);
extern "C" void func_0205d9f0(StageEnt* p);
extern "C" void func_0205dad8(StageEnt* p);
extern "C" void func_0205dc1c(StageEnt* p);
extern "C" void func_0205dc90(StageEnt* self);
extern "C" void func_0205dcac(StageEnt* p);
extern "C" void func_0205dcec(void);
extern "C" void func_0205dcf0(StageEnt* self);
extern "C" void func_0205dd0c(StageEnt* p);
extern "C" void func_0205de34(StageEnt* self);
extern "C" void func_0205de50(StageEnt* p);
extern "C" void func_0205dec8(StageEnt* p);
extern "C" void func_0205df74(StageEnt* p);
extern "C" void func_0205e05c(StageEnt* src, StageEnt* dst);
extern "C" void func_0205e078(StageEnt* p);
extern "C" void func_0205e114(StageEnt* p);
extern "C" void func_0205e18c(StageEnt* self);
extern "C" void func_0205e1a8(StageEnt* p);
extern "C" void func_0205e204(StageEnt* p);
extern "C" void func_0205e280(StageEnt* self);
extern "C" void func_0205e29c(StageEnt* p);
extern "C" void func_0205e300(StageEnt* p);
extern "C" void func_0205e3b8(StageEnt* self);
extern "C" void func_0205e3d4(StageEnt* p);
extern "C" void func_0205e47c(StageEnt* p);
extern "C" void func_0205e4d0(StageEnt* p);
extern "C" void func_0205e53c(StageEnt* self);
extern "C" void func_0205e558(StageEnt* p);
extern "C" void func_0205e580(StageEnt* p);
extern "C" void func_0205e620(StageEnt* self);
extern "C" void func_0205e63c(StageEnt* p);
extern "C" void func_0205e714(StageEnt* p);
extern "C" void func_0205e758(StageEnt* p, u16 a);
extern "C" void func_0205e87c(StageEnt* self);
extern "C" void func_0205e898(StageEnt* p);
extern "C" void func_0205e8f8(StageEnt* p);
extern "C" void func_0205e914(StageEnt* p);
extern "C" void func_0205e9c0(StageEnt* self);
extern "C" void func_0205e9dc(StageEnt* p);
extern "C" void func_0205eb34(StageEnt* p);
extern "C" void func_0205ed90(StageEnt* self);
extern "C" void func_0205edac(StageEnt* p);
extern "C" void func_0205ee78(void);
extern "C" void func_0205ee7c(StageEnt* p);
extern "C" void func_0205eefc(StageEnt* p);
extern "C" void func_0205ef50(StageEnt* p);
extern "C" void func_0205f084(StageEnt* p);
extern "C" void func_0205f0a8(StageEnt* p);
extern "C" void func_0205f0b4(StageEnt* p);
extern "C" void func_0205f0e0(StageEnt* p);
extern "C" void func_0205f0f4(StageEnt* p);
extern "C" void func_0205f224(StageEnt* p, u32 v);
extern "C" void func_0205f250(StageEnt* p);
extern "C" void func_0205f448(StageEnt* self);
extern "C" void func_0205f464(StageEnt* self);
extern "C" void func_0205f480(StageEnt* p);
extern "C" void func_0205f524(StageEnt* p);
extern "C" void func_0205f560(StageEnt* p);
extern "C" void func_0205f610(StageEnt* p);
extern "C" void func_0205f670(StageEnt* p);
extern "C" void func_0205f6f4(StageEnt* p);
extern "C" void func_0205f78c(StageEnt* self);
extern "C" void func_0205f7a8(StageEnt* p);
extern "C" void func_0205f848(void);
extern "C" void func_0205f84c(StageEnt* self);

extern "C" void A6_Recompute(...);
extern "C" void func_020811a8(...);
extern "C" void _Z15Sound_IsPlayingj(...);

extern "C" u32 L_02083cdc(...);
extern "C" void GetGlobalContext(...);
extern "C" void Rand_Spread(...);
extern "C" u32 L_02083d18(...);
extern "C" void MapTileAt2(...);

extern "C" void func_02049f38(...);
extern "C" u32 data_0212c54c;
extern "C" void L_02083c84(...);
extern "C" void L_02085890(...);
extern "C" StageEnt* func_02076a20(...);
extern "C" void lbl_0208ae78(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" void Link_SetWant(...);
extern "C" void func_0204fd40(...);
extern "C" void SDK_0203694(...);
extern "C" u16 _Z18Sound_GetBgmVolumev(...);
extern "C" void func_02029d0c(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void Scroll_SetTarget(...);
extern "C" void F_02086080(...);
extern "C" void a5_sound(...);

extern "C" void Ent_Free(...);
extern "C" StageEnt* F_02076858(...);
extern "C" void Obj_SetTile(...);
extern "C" MapLayerData* Func_02056f30(...);
extern "C" Scroll648 g_0212c648;
extern "C" u8 g_0212c824[];
extern "C" const s16 data_020d7e58[];
extern "C" Gate9c0 g_021349c0;
extern "C" void L_020845b0(...);
extern "C" void Ent_PlaySfx(...);
extern "C" u32 func_02084110(...);
extern "C" Player94 g_0212ceb0[];
extern "C" s8 data_020d8d00[];
extern "C" u16 g_0212c5bc;
extern "C" StageState7c8 g_0212c7c8;
extern "C" void L_02085f98(...);
extern "C" void Obj_Commit(...);
extern "C" u32 GetEntryField(...);
extern "C" void func_02021c28(...);
extern "C" void lbl_0208ae30(...);
extern "C" void L_02089524(...);
extern "C" void _Z13Sound_StopBgmii(...);
extern "C" void func_0208919c(...);
struct WmManager {
    u8 localAid;
};
extern "C" WmManager* WmManager_instance(...);
extern "C" u32 Scroll_Update(...);
extern "C" u16 g_0212c75c;
extern "C" G594 g_0212C594;
extern "C" u32 Rand32(...);
extern "C" u16 s10g5_021349a0[];
extern "C" u32 g_entSlots[];
extern "C" u32 g_02134954[];
extern "C" const u16 data_02115990[];
extern "C" u32 data_021159ac[];
extern "C" const u16 data_021159b8[];
extern "C" u32 En_sharedState;
extern "C" u16 data_0212c58c[];
extern "C" u8 g_0212c504;
extern "C" u8 data_021158f0[];
extern "C" EnFlagsEntry En_flags[]; // 0x0212cee6: En_table[i] +0x36, 0x94 stride
extern "C" u8 data_0212cece[];      // 0x0212cece: En_table[i] +0x1e

typedef void (*StateHandler)(StageEnt*);

enum StageTileConst {
    TILE_STOP_MARKER      = 0x4002,
    TILE_PUSH_DIR_BASE    = 0x4003,
    TILE_SLIDE_STOP       = 0x400e,
    TILE_SLIDE_DIR_BASE   = 0x400f,
    TILE_DROP_TABLE_BASE  = 0x401a,
    TILE_ATTR_BLOCKED     = 0x1d
};

#define TrailEffect_TickTimer            func_0205d874
#define TrailEffect_FadeOutAndFree       func_0205d898
#define TrailEffect_SpawnSparkle         func_0205d8e4
#define BobbingObj_UpdateZ               func_0205d940
#define SlideBlock_MarkActive            func_0205d9c8
#define SlideBlock_Dispatch              func_0205d9d4
#define SlideBlock_Init                  func_0205d9f0
#define SlideBlock_WaitPush              func_0205dad8
#define SlideBlock_MoveStep              func_0205dc1c
#define StaticProp_Dispatch              func_0205dc90
#define StaticProp_Init                  func_0205dcac
#define StaticProp_Noop                  func_0205dcec
#define SpawnController_Dispatch         func_0205dcf0
#define SpawnController_InitPlayers      func_0205dd0c
#define WarpPortal_Dispatch              func_0205de34
#define WarpPortal_Init                  func_0205de50
#define WarpPortal_LoadPalette           func_0205dec8
#define WarpPortal_CheckPlayersReady     func_0205df74
#define WarpPortal_SnapEntityPos         func_0205e05c
#define WarpPortal_TriggerTransition     func_0205e078
#define WarpPortal_AlignTouchingPlayers  func_0205e114
#define DirProjectile_Dispatch           func_0205e18c
#define DirProjectile_Init               func_0205e1a8
#define DirProjectile_Update             func_0205e204
#define PlayerMarker_Dispatch            func_0205e280
#define PlayerMarker_Init                func_0205e29c
#define PlayerMarker_FollowOwner         func_0205e300
#define TimedTrap_Dispatch               func_0205e3b8
#define TimedTrap_Init                   func_0205e3d4
#define TimedTrap_WaitCycle              func_0205e47c
#define TimedTrap_ActiveTick             func_0205e4d0
#define RoomRuleEval_Dispatch            func_0205e53c
#define RoomRuleEval_Init                func_0205e558
#define RoomRuleEval_Update              func_0205e580
#define BreakableBlock2x2_Dispatch       func_0205e620
#define BreakableBlock2x2_Init           func_0205e63c
#define BreakableBlock2x2_Update         func_0205e714
#define BreakableBlock2x2_SetTiles       func_0205e758
#define TileAttrWatcher_Dispatch         func_0205e87c
#define TileAttrWatcher_Init             func_0205e898
#define TileAttrWatcher_WaitNonZero      func_0205e8f8
#define TileAttrWatcher_MonitorChange    func_0205e914
#define PushableTrapBlock_Dispatch       func_0205e9c0
#define PushableTrapBlock_Init           func_0205e9dc
#define PushableTrapBlock_WaitPush       func_0205eb34
#define PushableTrapBlock_SubDispatch    func_0205ed90
#define PushableTrapBlock_SubInit        func_0205edac
#define PushableTrapBlock_SubNoop        func_0205ee78
#define PushableTrapBlock_MuteBgm        func_0205ee7c
#define PushableTrapBlock_RestoreBgm     func_0205eefc
#define PushableTrapBlock_CheckCapture   func_0205ef50
#define PushableTrapBlock_BreakWithDrop  func_0205f084
#define PushableTrapBlock_Destroy        func_0205f0a8
#define PushableTrapBlock_CheckRelease   func_0205f0b4
#define PushableTrapBlock_ResetState     func_0205f0e0
#define PushableTrapBlock_SlideStep      func_0205f0f4
#define PushableTrapBlock_SpawnBreakFx   func_0205f224
#define PushableTrapBlock_UpdateCaptured func_0205f250
#define IntroFairy_Dispatch              func_0205f448
#define IntroFairy_StateDispatch         func_0205f464
#define IntroFairy_InitScroll            func_0205f480
#define IntroFairy_WaitScroll            func_0205f524
#define IntroFairy_HoverAroundHome       func_0205f560
#define IntroFairy_FastHover             func_0205f610
#define IntroSfxTimer_Update             func_0205f670
#define IntroSharedGate_Update           func_0205f6f4
#define IntroFairyFixed_Dispatch         func_0205f78c
#define IntroFairyFixed_Init             func_0205f7a8
#define IntroFairyFixed_Noop             func_0205f848
#define IntroFairySub_Dispatch           func_0205f84c

// rom: 0x205d874 func_0205d874
extern "C" void func_0205d874(StageEnt* p)
{
    u16 t = p->timer64;
    p->timer64 = t - 1;
    if (t == 0)
        p->state = 2;
    func_0205d8e4(p);
}

// rom: 0x205d898 func_0205d898
extern "C" void func_0205d898(StageEnt* p)
{
    if (p->timer17 != 0) {
        p->timer17--;
        func_0205d8e4(p);
        return;
    }
    data_0212c54c = 0;
    func_02049f38(0x44e);
    Ent_Free(p);
}

// rom: 0x205d8e4 func_0205d8e4
extern "C" StageEnt* func_0205d8e4(StageEnt* p)
{
    StageEnt* result = 0;
    u8 count = p->timer18;
    p->timer18 = count - 1;
    if (count == 0) {
        p->timer18 = 3;
        result = F_02076858(0x3d, 1, 0);
        if (result != 0) {
            result->posX = p->posX;
            result->posY = p->posY;
            result->posZ = p->posZ;
        }
    }
    return result;
}

// rom: 0x205d940 func_0205d940
extern "C" void func_0205d940(StageEnt* p)
{
    s32 d;
    s32 v;
    switch (p->timer17) {
    case 0:
        if (p->velZ < -0x8000)
            p->timer17++;
        d = 0x800;
        break;
    case 1:
        if (p->velZ > 0x8000)
            p->timer17 = 0;
        d = -0x800;
        break;
    }
    v = p->velZ - d;
    p->velZ = v;
    p->posZS -= v;
    if (p->moveAngle - 1 < 0xf)
        p->raw1c |= 4;
    else
        p->raw1c &= ~4;
}

// rom: 0x205d9c8 func_0205d9c8
extern "C" void func_0205d9c8(StageEnt* self)
{
    self->flag68 = 1;
}

// rom: 0x205d9d4 func_0205d9d4
extern "C" void func_0205d9d4(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8c50)[self->state](self);
}

// rom: 0x205d9f0 func_0205d9f0
extern "C" u8 data_020d8c48[];
extern "C" void func_0205d9f0(StageEnt* p)
{
    MapLayerData* m;
    p->state = 1;
    p->field1b = 0xb;
    p->bounceFactor = 0xe0;
    p->hitbox = data_020d8c48;
    p->flags1c.c = 2;
    p->flags1c.a = 1;
    lbl_0208ae30(p);
    p->speed = 0x180;
    m = Func_02056f30(p->layerId);
    p->timer64 = ((u16 (*)(StageEnt*))L_02083c84)(p);
    m->tiles[TILE_IDX(p)] = 0x400e;
    m->tileAttrs[TILE_IDX(p)] = 0x1d;
    Obj_SetTile(p, 0);
}

// rom: 0x205dad8 func_0205dad8
extern "C" const s8 data_020d8c40[];
extern "C" u8 data_021185aa[];
extern "C" u32 thumb_02085890(StageEnt* p, u8* d, u16 x, u16 y);
extern "C" void func_0205dad8(StageEnt* p)
{
    u32 t = ((u32 (*)(StageEnt*))L_02083c84)(p);
    MapLayerData* m;
    int i;
    if (t == 0x4002)
        return;
    switch (t) {
    case 0x400f:
    case 0x4010:
    case 0x4011:
    case 0x4012:
        u32 d = t - 0x400f;
        p->moveAngle = d << 3;
        p->dirIdx = d;
        i = p->moveAngle >> 2;
        if (thumb_02085890(p, data_021185aa, p->x + data_020d8c40[i], p->y + data_020d8c40[i + 1]) == 0) {
            func_02021c28(p->timer64, (u16)TILE_IDX(p), p->layerId);
            p->state++;
            Ent_PlaySfx(0x22c);
            return;
        }
        m = Func_02056f30(p->layerId);
        m->tiles[TILE_IDX(p)] = 0x400e;
        break;
    }
}

// rom: 0x205dc1c func_0205dc1c
extern "C" void func_0205dc1c(StageEnt* p)
{
    u8 t;
    if (p->speed < 0x300)
        p->speed += 0x10;
    A6_Recompute(p);
    t = L_02083cdc(p);
    if (t == 0x22)
        return;
    if (t == 0x43) {
        func_02076a20(p, 0, 0);
        Ent_Free(p);
        return;
    }
    func_02076a20(p, 4, 0);
    Ent_Free(p);
}

// rom: 0x205dc90 func_0205dc90
extern "C" void func_0205dc90(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8c6c)[self->state](self);
}

// rom: 0x205dcac func_0205dcac
extern "C" void func_0205dcac(StageEnt* p)
{
    p->state = 1;
    p->raw1c = (p->raw1c & ~3) | 1;
    p->bits5e.lo = 0;
    lbl_0208ae78(p);
    Obj_SetTile(p, p->subtype);
}

// rom: 0x205dcec func_0205dcec
extern "C" void func_0205dcec(void)
{
}

// rom: 0x205dcf0 func_0205dcf0
extern "C" void func_0205dcf0(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8c8c)[self->subtype](self);
}

// rom: 0x205dd0c func_0205dd0c
extern "C" u8 g_mainMode;
extern "C" s16* const data_02115870[4];
extern "C" void func_0205dd0c(StageEnt* p)
{
    u8 i;
    u8 n;
    s16* tbl;
    StageEnt* e;
    p->state = 1;
    if (g_0212c7c8.spawnFlag != 0) {
        if (g_0212c7c8.spawnFlag == 0)
            return;
        if (!(g_02134954[0] & 1))
            return;
    }
    i = 0;
    n = (g_mainMode == 2) ? g_0212c7c8.playerCount - 1 : 3;
    tbl = data_02115870[n];
    for (; i <= n; i++) {
        e = F_02076858(4, 1, p->param);
        if (e != 0) {
            e->x = p->x + tbl[i * 2];
            e->y = p->y + tbl[i * 2 + 1];
            lbl_0208ae30(e);
        }
    }
    if (g_0212c7c8.isSubArea == 0 && g_0212c7c8.spawnFlag == 0) {
        e = F_02076858(0x37, 0, 0);
        if (e != 0)
            Ent_RecalcBox(p, e);
    }
    g_0212c7c8.spawnX = p->x;
    g_0212c7c8.spawnY = p->y;
    Ent_Free(p);
}

// rom: 0x205de34 func_0205de34
extern "C" void func_0205de34(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8cb0)[self->state](self);
}

// rom: 0x205de50 func_0205de50
extern "C" void func_0205de50(StageEnt* p)
{
    p->state++;
    p->colFlags = 0;
    p->timer17 = 0x1e;
    p->timer18 = 0;
    p->flags1c.d = 3;
    p->bits5e.lo = 0;
    if (g_0212c7c8.isSubArea != 0) {
        p->flags1c.a = 1;
        p->state++;
    }
    Obj_SetTile(p, 0);
}

// rom: 0x205dec8 func_0205dec8
extern "C" void func_0205dec8(StageEnt* p)
{
    u8* d;
    u8 m;
    if (p->timer17 == 0) {
        if (((int (*)(StageEnt*))func_020811a8)(p) != 0)
            return;
        d = ((u8* (*)(void*, u32))_ZN11GameContext7getDataEj)(((void* (*)(void))GetGlobalContext)(), 0x9a);
        m = g_0212c7c8.stagePalette;
        if (m >= 5) {
            if (m == 5) {
                L_020845b0((u8*)0x6400000 + ((p->palSlot + 1) << 9), d + 0x400, 0x100);
            } else if (m == 6) {
                L_020845b0((u8*)0x6400000 + ((p->palSlot + 1) << 9), d + 0x500, 0x100);
            }
        } else {
            L_020845b0((u8*)0x6400000 + ((p->palSlot + 1) << 9), d + (m << 8), 0x100);
        }
        p->flags1c.a = 1;
        p->state++;
    } else {
        p->timer17--;
    }
}

// rom: 0x205df74 func_0205df74
extern "C" void func_0205df74(StageEnt* p)
{
    u8 r;
    Obj_Commit(p);
    if (g_0212c7c8.warpState >= 2) {
        p->state++;
        return;
    }
    r = ((u8 (*)(StageEnt*))func_02084110)(p);
    if (((int (*)(void*))_Z11Game_IsBusyv)(((void* (*)(void))GetGlobalContext)()) == 0 && r == 3)
        r = 1;
    if (((u32 (*)(u32))Rand_Spread)(r) == 1) {
        if (p->param != g_0212c7c8.warpTargetId) {
            g_0212c7c8.warpReadyMask = 0;
            g_0212c7c8.warpTargetId = p->param;
        }
        g_0212c7c8.warpReadyMask |= r;
        Link_SetWant(((void* (*)(void))WmManager_instance)(), g_0212c7c8.warpReadyMask, g_0212c7c8.warpTargetId);
        if (p->timer18 == 0) {
            Ent_PlaySfx(0x18);
            p->flags1c.e = 1;
        }
        p->timer18 = 1;
    } else {
        if (p->timer18 == 1)
            p->flags1c.e = 0;
        p->timer18 = 0;
    }
}

// rom: 0x205e05c func_0205e05c
extern "C" void func_0205e05c(StageEnt* src, StageEnt* dst)
{
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->z = 0;
}

// rom: 0x205e078 func_0205e078
extern "C" void func_0205e078(StageEnt* p)
{
    if (g_0212c7c8.warpState >= 3 && g_0212c7c8.warpTargetId == p->param) {
        u32 flag;
        StageEnt* e;
        p->state++;
        p->flags1c.e = 1;
        flag = 0;
        Obj_SetTile(p, flag);
        if (!(func_02084110(p) & 1))
            flag = 1;
        e = F_02076858(0x42, flag, 0);
        if (e != 0)
            Ent_RecalcBox(p, e);
    } else {
        Obj_Commit(p);
    }
    func_0205e114(p);
}

// rom: 0x205e114 func_0205e114
extern "C" void func_0205e114(StageEnt* p)
{
    u32 m = func_02084110(p);
    if (m & 1)
        func_0205e05c(p, g_0212ceb0[0].ent);
    if (m & 2)
        func_0205e05c(p, g_0212ceb0[1].ent);
    if (m & 4)
        func_0205e05c(p, g_0212ceb0[2].ent);
    if (m & 8)
        func_0205e05c(p, g_0212ceb0[3].ent);
}

// rom: 0x205e18c func_0205e18c
extern "C" void func_0205e18c(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8d08)[self->state](self);
}

// rom: 0x205e1a8 func_0205e1a8
extern "C" void func_0205e1a8(StageEnt* p)
{
    p->state = 1;
    p->dirIdx = p->moveAngle >> 2;
    Obj_SetTile(p, (u8)(p->dirIdx >> 1));
    p->bits5e.lo = 3;
    p->raw1c = (p->raw1c & ~3) | 1;
    L_02085f98(p, 0x89);
}

// rom: 0x205e204 func_0205e204
extern "C" void func_0205e204(StageEnt* p)
{
    u32 r = L_02083d18(p, data_020d8d00[p->dirIdx], data_020d8d00[p->dirIdx + 1]);
    if (r != 0 && r < 0x20) {
        Ent_Free(p);
        return;
    }
    func_0204fd40(p);
    Obj_Commit(p);
    if (g_0212c5bc & 2)
        p->flags1c.e = 6;
    else
        p->flags1c.e = 3;
}

// rom: 0x205e280 func_0205e280
extern "C" void func_0205e280(StageEnt* self)
{
    ((StateHandler*)state_handlers_02115898)[self->state](self);
}

// rom: 0x205e29c func_0205e29c
extern "C" void func_0205e29c(StageEnt* p)
{
    p->flags1c.a = 1;
    p->state++;
    p->flags1c.d = 0;
    p->bits5e.lo = 3;
    p->flags1c.h = 1;
    p->timer17 = g_0212c824[p->collider->subtype];
    Obj_SetTile(p, (u8)(p->timer17 - 1));
}

// rom: 0x205e300 func_0205e300
extern "C" void func_0205e300(StageEnt* p)
{
    StageEnt* o = p->collider;
    u8 v;
    p->x = o->x;
    p->y = o->y;
    p->z = o->z - 0x12;
    p->flags1c.a = (o->animId == 0xa9 || o->animId == 0xad) ? 0 : 1;
    v = g_0212c824[p->collider->subtype];
    if (p->timer17 == v)
        return;
    p->timer17 = v;
    switch (p->timer17) {
    case 1:
    case 2:
    case 3:
    case 4:
        Obj_SetTile(p, (u8)(p->timer17 - 1));
        break;
    default:
        Ent_Free(p);
        break;
    }
}

// rom: 0x205e3b8 func_0205e3b8
extern "C" void func_0205e3b8(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8db0)[self->state](self);
}

// rom: 0x205e3d4 func_0205e3d4
// Sets a fixed stat block on the pooled object and looks up its animation timings by the packed
// byte at +0x0B (high nibble scales the countdown at +0x7e by 60; low nibble indexes the
// (frame, delay) halfword pairs).
extern "C" const u32 data_020d8dc8[];
extern "C" const u16 data_020d8dbc[][2];
extern "C" void func_0205e3d4(StageEnt* p)
{
    int b = p->param;
    p->state = 1;
    p->colFlags = 0x19;
    p->colMask = 0x17;
    p->mask5c = 0x55;
    p->damageType = 0x24;
    p->pushForce = 6;
    p->damage = 4;
    p->hitboxAddr = data_020d8dc8[p->subtype];
    p->activeDuration = data_020d8dbc[0][(b & 0xf) * 2];
    p->idleDelay = data_020d8dbc[0][(b & 0xf) * 2 + 1];
    p->cycleTimer = ((int)b >> 4) * 0x3c;
    if (p->cycleTimer == 0)
        p->cycleTimer = 1;
    Obj_SetTile(p, p->subtype);
}

// rom: 0x205e47c func_0205e47c
extern "C" void func_0205e47c(StageEnt* p)
{
    p->cycleTimer--;
    if (p->cycleTimer != 0)
        return;
    p->cycleTimer = p->idleDelay;
    p->activeTimer = p->activeDuration;
    p->state = 2;
    p->raw1c = (p->raw1c & ~3) | 1;
    p->colFlags |= 0x80;
}

// rom: 0x205e4d0 func_0205e4d0
extern "C" void func_0205e4d0(StageEnt* p)
{
    Obj_Commit(p);
    if (p->animFlags & 1) {
        p->animFlags = 0;
        Ent_PlaySfx(0x7b);
    }
    if (p->activeTimer != 0) {
        p->activeTimer--;
        return;
    }
    if (!(p->animFlags & 0x80))
        return;
    p->state = 1;
    p->raw1c &= ~3;
    p->colFlags &= ~0x80;
}

// rom: 0x205e53c func_0205e53c
extern "C" void func_0205e53c(StageEnt* self)
{
    ((StateHandler*)state_handlers_021158a0)[self->state](self);
}

// rom: 0x205e558 func_0205e558
extern "C" void func_0205e558(StageEnt* p)
{
    p->ruleDataAddr = GetEntryField(p->roomIdx, p->subtype);
    p->state++;
}

// rom: 0x205e580 func_0205e580
extern "C" void func_0205e580(StageEnt* p)
{
    u16* r = p->ruleCursor;
    do {
        u16 key = *r++;
        u16 v = s10g5_021349a0[key & 0xf];
        u32 m = g_entSlots[(key >> 8) & 0x1f];
        u16 lo = *r++;
        u16 hi = *r++;

        if (v >= lo) {
            if (v <= hi || hi == 0)
                g_02134954[p->roomIdx] |= m;
        } else
            g_02134954[p->roomIdx] &= ~m;

    } while (*r != 0xffff);
}

// rom: 0x205e620 func_0205e620
extern "C" void func_0205e620(StageEnt* self)
{
    ((StateHandler*)state_handlers_021158ac)[self->state](self);
}

// rom: 0x205e63c func_0205e63c
extern "C" void func_0205e63c(StageEnt* p)
{
    p->layerId = 0x8000;
    p->flags1c.a = 1;
    p->flags1c.h = 1;
    p->state++;

    switch (((u32 (*)(StageEnt*))L_02083c84)(p)) {
    case 0xcd:
        p->x += 0x10;
        p->y += 0x10;
        break;
    case 0xce:
        p->y += 0x10;
        break;
    case 0xcf:
        p->x += 0x10;
        break;
    case 0xd0:
        break;
    default:
        Ent_Free(p);
        return;
    }
    p->x &= ~0xf;
    p->y &= ~0xf;
    Obj_SetTile(p, 0);
    func_0205e758(p, 0xd1);
    func_0205e714(p);
}

// rom: 0x205e714 func_0205e714
extern "C" void func_0205e714(StageEnt* p)
{
    u8 f;
    Obj_Commit(p);
    f = p->animFlags;
    if (f & 0x80) {
        func_0205e758(p, 0xcd);
        Ent_Free(p);
        return;
    }
    if (f & 1)
        Ent_PlaySfx(0x91);
}

// rom: 0x205e758 func_0205e758
extern "C" void func_0205e758(StageEnt* p, u16 a)
{
    func_02021c28(a, (u16)TILE_AT(p->x - 0x10, p->y - 0x10), 0x8000);
    func_02021c28((u16)(a + 1), (u16)TILE_AT(p->x, p->y - 0x10), 0x8000);
    func_02021c28((u16)(a + 2), (u16)TILE_AT(p->x - 0x10, p->y), 0x8000);
    func_02021c28((u16)(a + 3), (u16)TILE_IDX(p), 0x8000);
}

// rom: 0x205e87c func_0205e87c
extern "C" void func_0205e87c(StageEnt* self)
{
    ((StateHandler*)state_handlers_020d8efc)[self->state](self);
}

// rom: 0x205e898 func_0205e898
extern "C" void func_0205e898(StageEnt* p)
{
    MapLayerData* m;
    p->state = 1;
    m = Func_02056f30(p->layerId);
    p->tileIdx = TILE_IDX(p);
    p->tileAttrPtr = &m->tileAttrs[p->tileIdx];
}

// rom: 0x205e8f8 func_0205e8f8
extern "C" void func_0205e8f8(StageEnt* p)
{
    u8 v = *p->tileAttrPtr;
    if (v != 0) {
        p->triggerVal = v;
        p->state = 2;
    }
}

// rom: 0x205e914 func_0205e914
extern "C" const u16 data_020d8ef0[];
extern "C" void func_0205e914(StageEnt* p)
{
    if (((s32 (*)(u16, u16))MapTileAt2)(p->tileIdx, p->layerId) == 1) {
        if ((p->layerId >> 14) != 2)
            SDK_0203694(0x2f, p->tileIdx, p->layerId);
        else
            SDK_0203694(0x58, p->tileIdx, p->layerId);

        Ent_Free(p);
        return;
    }
    if (p->triggered != 0) {
        if (*p->tileAttrPtr != 0)
            p->triggered = 0;
        return;
    }
    if (p->triggerVal == *p->tileAttrPtr)
        return;
    p->triggered = 1;
    func_02021c28(data_020d8ef0[p->subtype], p->tileIdx, p->layerId);
}

// rom: 0x205e9c0 func_0205e9c0
extern "C" void func_0205e9c0(StageEnt* self)
{
    ((StateHandler*)state_handlers_0211593c)[self->state](self);
}

// rom: 0x205e9dc func_0205e9dc
extern "C" u8 data_02115921[];
extern "C" void func_0205e9dc(StageEnt* p)
{
    MapLayerData* m;
    p->flags1c.a = 1;
    p->state++;
    p->hitbox = data_02115921;
    p->speed = 0x80;
    p->y -= 1;
    p->field1a = 0;
    p->field1b = 0xb;
    p->flags1c.c = 3;
    p->bounceFactor = 0xf0;
    Obj_SetTile(p, 5);
    m = Func_02056f30(p->layerId);
    p->savedTile = m->tiles[TILE_IDX(p)];
    if (p->savedTile == 0x4002) {
        Ent_Free(p);
        return;
    }
    p->savedAttr = m->tileAttrs[TILE_IDX(p)];
    m->tiles[TILE_IDX(p)] = 0x4002;
    m->tileAttrs[TILE_IDX(p)] = 0x1d;
    lbl_0208ae30(p);
}

// rom: 0x205eb34 func_0205eb34
extern "C" s8 data_02115931[];
// PushableTrapBlock_WaitPush: wait until the tile under the block changes. Pushed: slide one tile that way,
// if there's room. Anything else breaks the block; a player who hit it is passed on to the drop.
extern "C" void func_0205eb34(StageEnt* block)
{
    MapLayerData* map = Map_GetLayer(block->layerId);
    u32 tile = ((u32 (*)(StageEnt*))Ent_GetTile)(block);
    int offset;
    if (tile != TILE_STOP_MARKER) {
        switch (tile) {
        case TILE_PUSH_UP:
        case TILE_PUSH_RIGHT:
        case TILE_PUSH_DOWN:
        case TILE_PUSH_LEFT:
            block->moveAngle = (tile - TILE_PUSH_DIR_BASE) << 3;
            offset = block->moveAngle >> 2;
            if (Ent_IsPointBlocked(block, gPushBlockingTiles, block->x + gTrapBlockPushOffsets[offset],
                                   block->y + gTrapBlockPushOffsets[offset + 1]) == 0) {
                map->tiles[TILE_IDX(block)] = block->savedTile;
                map->tileAttrs[TILE_IDX(block)] = block->savedAttr;
                block->timer17 = TRAP_BLOCK_SLIDE_FRAMES;
                block->state = TRAP_BLOCK_SLIDE;
                Ent_PlaySfx(SFX_BLOCK_PUSHED);
                return;
            }
            map->tiles[TILE_IDX(block)] = TILE_STOP_MARKER;
            return;
        }
        if (Ent_GetTileAttr(block) == TILE_ATTR_VANISH) {
            Ent_SpawnEffect(block, 0, 0);
            return;
        }
        map->tiles[TILE_IDX(block)] = block->savedTile;
        map->tileAttrs[TILE_IDX(block)] = block->savedAttr;
        PushableTrapBlock_SpawnBreakFx(block, (tile >= TILE_HIT_BY_PLAYER && tile <= TILE_HIT_BY_PLAYER + TRAP_BLOCK_PLAYERS - 1)
                                                  ? gPlayerEntities[tile - TILE_HIT_BY_PLAYER].value : 0);
    } else {
        L_02089524(block);
    }
}

// rom: 0x205ed90 func_0205ed90
extern "C" void func_0205ed90(StageEnt* self)
{
    ((StateHandler*)state_handlers_02115950)[self->subState](self);
}

// rom: 0x205edac func_0205edac
extern "C" u8 data_02115929[];
extern "C" void func_0205edac(StageEnt* p)
{
    MapLayerData* m = Func_02056f30(p->layerId);
    p->hitbox = data_02115929;
    p->colFlags = 0x89;
    p->colMask = 1;
    p->mask5c = g_0212ceb0[p->param].ent->mask5c & 0x55;

    m->tiles[TILE_IDX(p)] = p->savedTile;
    m->tileAttrs[TILE_IDX(p)] = p->savedAttr;
    p->subState++;
}

// rom: 0x205ee78 func_0205ee78
extern "C" void func_0205ee78(void)
{
}

// rom: 0x205ee7c func_0205ee7c
extern "C" void func_0205ee7c(StageEnt* p)
{
    if (p->bgmMuted != 0)
        return;
    p->savedTile = g_0212c75c;
    g_0212c75c &= 0xf1ff;
    g_0212C594.b = 1;
    p->flags1c.g = 1;
    p->linkedEnt->hitResult = 0;
    p->hitResult = 0;
    p->savedBgmVol = _Z18Sound_GetBgmVolumev();
    _Z13Sound_StopBgmii(10, 0x40);
    p->bgmMuted = 1;
}

// rom: 0x205eefc func_0205eefc
extern "C" void func_0205eefc(StageEnt* p)
{
    if (p->bgmMuted == 0)
        return;
    g_0212c75c = p->savedTile;
    g_0212C594.b = 0;
    p->raw1c &= ~0x1000000;
    _Z13Sound_StopBgmii(10, p->savedBgmVol);
    p->bgmMuted = 0;
}

// rom: 0x205ef50 func_0205ef50
extern "C" u8 g_objkind_0212ced6[];
extern "C" void func_0205ef50(StageEnt* p)
{
    u8 who;
    if ((p->colHitFlags & 0x80) && p->collider->kind == 1) {
        s32 idx = (s16)p->collider->subtype;
        if (En_flags[idx].flags == 0 && g_0212ceb5[idx * sizeof(Player94)] == 0 && g_objkind_0212ced6[idx * sizeof(Player94)] == 0
            && ((int (*)(void*))_Z11Game_IsBusyv)(((void* (*)(void))GetGlobalContext)()) != 0) {
            func_02029d0c(0, 0);
            En_flags[p->collider->subtype].flags |= 4;
            p->linkedEnt = p->collider;
            p->collider->linkedEnt = p;

            p->state = 4;
            p->posZ = 0;
            p->timer17 = 5;
            p->timer18 = 0;
            Obj_SetTile(p, 6);
            who = g_0212c504;
            if (((int (*)(void*))_Z11Game_IsBusyv)(((void* (*)(void))GetGlobalContext)()) == 0)
                who = WmManager_instance()->localAid;
            p->bgmMuted = 0;
            if (who == p->linkedEnt->subtype)
                func_0205ee7c(p);
            func_0208919c(p->linkedEnt);
            return;
        }
    }
    p->hitResult = 4;
    if (p->childEnt != 0)
        p->childEnt->timer17 = 2;
}

// rom: 0x205f084 func_0205f084
extern "C" void func_0205f084(StageEnt* p)
{
    func_0205f224(p, g_0212ced8[p->param].value);
}

// rom: 0x205f0a8 func_0205f0a8
extern "C" void func_0205f0a8(StageEnt* p)
{
    Ent_Free(p);
}

// rom: 0x205f0b4 func_0205f0b4
extern "C" void func_0205f0b4(StageEnt* p)
{
    if (g_0212ceb5[p->param * sizeof(Player94)] == 0)
        func_0205f0e0(p);
}

// rom: 0x205f0e0 func_0205f0e0
extern "C" void func_0205f0e0(StageEnt* p)
{
    p->state = 1;
    p->subState = 0;
}

// rom: 0x205f0f4 func_0205f0f4
extern "C" void func_0205f0f4(StageEnt* p)
{
    MapLayerData* m;
    if (p->timer17-- != 0) {
        func_0204fd40(p);
        lbl_0208aea0(p);
        return;
    }
    if (((u32 (*)(StageEnt*))func_02085ccc)(p) != 0)
        return;
    p->state = 1;
    m = Func_02056f30(p->layerId);
    p->savedTile = m->tiles[TILE_IDX(p)];
    if (p->savedTile == 0x4002) {
        func_0205f224(p, 0);
        return;
    }
    p->savedAttr = m->tileAttrs[TILE_IDX(p)];
    m->tiles[TILE_IDX(p)] = 0x4002;
    m->tileAttrs[TILE_IDX(p)] = 0x1d;
    L_02089524(p);
}

// rom: 0x205f224 func_0205f224
extern "C" void func_0205f224(StageEnt* p, u32 v)
{
    StageEnt* e = func_02076a20(p, 5, 0x80);
    if (e != 0)
        e->dropParam = v;
    Ent_Free(p);
}

// PushableTrapBlock_UpdateCaptured: hold the caught player until they've pressed enough buttons to break out,
// or something else frees them; then the block breaks. Meanwhile the music is turned down on that player's console.
extern "C" void func_0205f250(StageEnt* block)
{
    u8 localPlayer;
    block->colFlags = 0;
    if ((block->prevInputMask ^ 0xffff) & gKeysPressed[block->linkedEnt->subtype]) {
        block->timer18++;
        block->timer17 = TRAP_BLOCK_PRESS_TIMER;
        if (((int (*)(u32))Sound_IsPlaying)(SFX_BLOCK_STRUGGLE) == 0)
            Ent_PlaySfx(SFX_BLOCK_STRUGGLE);
    }
    // These free the player at once.
    switch (block->linkedEnt->state) {
    case 2:
    case 3:
    case 6:
    case 0x11:
        block->timer18 = gTrapBlockEscapePresses[0];
        break;
    }
    if (!(En_flags[block->linkedEnt->subtype].flags & PLAYER_FLAG_TRAPPED))
        block->timer18 = gTrapBlockEscapePresses[0];
    if (En_flags[block->linkedEnt->subtype].flags & PLAYER_FLAGS_LEAVE_TRAP)
        block->timer18 = gTrapBlockEscapePresses[0];
    if (gPlayerActionState[block->linkedEnt->subtype * sizeof(Player94)] & PLAYER_ACTION_LEAVES_TRAP)
        block->timer18 = gTrapBlockEscapePresses[0];
    localPlayer = gLocalPlayer;
    if (((int (*)(void*))Game_IsBusy)(((void* (*)(void))GetGlobalContext)()) == 0)
        localPlayer = WmManager_instance()->localAid;
    if (block->timer18 >= gTrapBlockEscapePresses[0]) {
        if (block->bgmMuted != 0)
            PushableTrapBlock_RestoreBgm(block);
        En_flags[block->linkedEnt->subtype].flags &= 0xffff & ~PLAYER_FLAG_TRAPPED;
        PushableTrapBlock_SpawnBreakFx(block, 0);
        return;
    }
    {
        u32 player = block->linkedEnt->subtype;
        // player ^ 1 is the other one of the pair
        if (localPlayer == player
            && (gPlayerRecords[player].bits8b.lo == 0 || (En_flags[player ^ 1].flags & PLAYER_FLAG_TRAPPED))) {
            PushableTrapBlock_MuteBgm(block);
            return;
        }
    }
    PushableTrapBlock_RestoreBgm(block);
}

// rom: 0x205f448 func_0205f448
extern "C" void func_0205f448(StageEnt* self)
{
    ((StateHandler*)state_handlers_021159d4)[self->subtype](self);
}

// rom: 0x205f464 func_0205f464
extern "C" void func_0205f464(StageEnt* self)
{
    ((StateHandler*)state_handlers_021159c4)[self->state](self);
}

// rom: 0x205f480 func_0205f480
extern "C" void func_0205f480(StageEnt* p)
{
    p->state++;
    p->flags1c.a = 1;
    p->flags1c.h = 2;
    p->flags1c.d = 1;
    p->flags1c.e = p->param + 0xd;
    p->xU = data_02115990[p->param];

    p->yU = 0;
    p->moveAngle = Rand32() & 0x1f;
    p->speed = 0x20;
    Scroll_SetTarget(p, &data_021159ac[p->param], 0x78);
    Obj_SetTile(p, 0);
}

// rom: 0x205f524 func_0205f524
extern "C" void func_0205f524(StageEnt* p)
{
    Obj_Commit(p);
    if (Scroll_Update(p) == 0)
        return;
    p->state++;
    p->targetX = p->x;
    p->targetY = p->y;
}

// rom: 0x205f560 func_0205f560
extern "C" u8 data_0211598c[];
extern "C" void func_0205f560(StageEnt* p)
{
    func_0204fd40(p);
    Obj_Commit(p);
    if ((u16)(p->targetX - p->x) > 0xc || (u16)(p->targetY - p->y) > 0xc) {
        p->moveAngle = ((u8 (*)(s32, s32, s32, s32))F_02086080)(p->x, p->y, p->targetX, p->targetY);
        p->moveAngle = (p->moveAngle + data_0211598c[Rand32() & 3]) & 0x1f;
    }
    s32 v = data_020d7e58[p->timer17 + 0x40];
    p->timer17 += 1;
    p->z = (v << 2) >> 8;
}

// rom: 0x205f610 func_0205f610
extern "C" void func_0205f610(StageEnt* p)
{
    Obj_Commit(p);
    Obj_Commit(p);
    s32 v = data_020d7e58[p->timer17 + 0x40];
    p->timer17 += 0x10;
    p->z = (v << 2) >> 8;

    if (g_021349c0.b0f != p->param)
        p->state = 2;
}

// rom: 0x205f670 func_0205f670
extern "C" void func_0205f670(StageEnt* p)
{
    switch (p->state) {
    case 0:
        p->flags1c.a = 1;
        p->flags1c.h = 0;
        p->state++;
        p->flags1c.d = 0;
        if (p->timer17 != 0)
            a5_sound(0x21e);
        else
            a5_sound(0x1f6);
        break;
    case 1:
        if (--p->param == 0)
            Ent_Free(p);
        break;
    }
}

// rom: 0x205f6f4 func_0205f6f4
extern "C" void func_0205f6f4(StageEnt* p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->flags1c.a = 1;
        p->flags1c.h = 2;
        p->flags1c.d = 1;
        break;
    case 1:
        if (!(En_sharedState & 1))
            break;
        p->state++;
        p->animTrigger = 1;
        a5_sound(0x1f5);
        break;
    case 2:
        if (En_sharedState & 2)
            Ent_Free(p);
        break;
    }
}

// rom: 0x205f78c func_0205f78c
extern "C" void func_0205f78c(StageEnt* self)
{
    ((StateHandler*)state_handlers_021159a0)[self->state](self);
}

// rom: 0x205f7a8 func_0205f7a8
extern "C" void func_0205f7a8(StageEnt* p)
{
    p->flags1c.a = 1;
    p->flags1c.h = 2;
    p->flags1c.d = 1;
    p->state = 2;
    p->flags1c.e = p->param + 0xd;
    p->xU = data_021159b8[p->param * 2];
    p->yU = data_021159b8[p->param * 2 + 1];

    p->targetX = p->x;
    p->targetY = p->y;
    p->moveAngle = Rand32() & 0x1f;
    p->speed = 0x20;
    Obj_SetTile(p, 0);
}

// rom: 0x205f848 func_0205f848
extern "C" void func_0205f848(void)
{
}

// rom: 0x205f84c func_0205f84c
extern "C" void func_0205f84c(StageEnt* self)
{
    ((StateHandler*)state_handlers_02115998)[self->state](self);
}
