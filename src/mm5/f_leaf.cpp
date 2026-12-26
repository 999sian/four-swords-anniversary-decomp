// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/mm5/f_leaf.cpp (ROM 0x0207C040..0x0207E0B4)
// Main Mode 5: Rupee / Item Drop Tables, Deficit Balancing & Projectile Actors
// Target compiler: Metrowerks CodeWarrior for Nintendo DS (dsi/1.2p1)
// ============================================================================

#define EXTERN_C_DECL extern "C"
#include "mm5.h"
#include "../region.h"
#include "f_leaf_projectile.h"

// 32-bit OAM / render attribute bitfield at LeafActor+0x1C
struct LeafFlags {
    u32 mode : 2; // +0x1C [1:0]   OAM render mode (0 = hidden, 1 = normal)
    u32 b2   : 2; // +0x1C [3:2]   OAM mode extension
    u32 b4   : 2; // +0x1C [5:4]   Mosaic / layer flags
    u32 b6   : 2; // +0x1C [7:6]   Graphics bank high bits
    u32 b8   : 6; // +0x1C [13:8]  Affine / flip flags
    u32 b14  : 2; // +0x1C [15:14] BG/OBJ priority
    u32 b16  : 4; // +0x1C [19:16] Active 16-color palette bank
    u32 b20  : 4; // +0x1C [23:20] Base 16-color palette bank
    u32 b24  : 6; // +0x1C [29:24] Reserved attribute bits
    u32 b30  : 2; // +0x1C [31:30] OAM shape / layer order
};

// Secondary render bitfields at LeafActor+0x5E
struct LeafB5e2 {
    u8 lo  : 2;
    u8 mid : 2;
    u8     : 4;
};

// 4-byte spawn descriptor in data_02117ad4
struct LeafSpawn {
    u8 a; // Actor class ID
    u8 b; // Actor subkind
    u8 c; // Actor variant
    u8 d; // Reserved parameter
};

// 6-byte local stack voice/SFX table copied by value in Leaf_ProjectileInit
struct LeafU16x3 {
    u16 v[3];
};

// 8-byte per-player stage clear record embedded in LeafStageRecord+0x2C
struct LeafPlayerStat {
    u8  pad00;
    u8  collectionMask; // +0x01 (0x2D): collected item bitmask (0x3F = complete)
    u16 clearTimer;     // +0x02 (0x2E): stage clear time metric
    u8  pad04[4];
};

// Global stage & multiplayer scoring state block at data_0212c7c8
struct LeafStageRecord {
    /* 0x00 */ u8             playerCount;       // Active player count (1..4)
    /* 0x01 */ u8             gameMode;          // Current stage/difficulty mode index (0..6)
    /* 0x02 */ u8             pad02[4];
    /* 0x06 */ u8             stageRank;         // Base stage rank (1-based)
    /* 0x07 */ u8             pad07[5];
    /* 0x0C */ s32            playerScores[4];   // Per-player rupee/point totals
    /* 0x1C */ u32            totalScore;        // Combined party score
    /* 0x20 */ u8             pad20[0x0C];
    /* 0x2C */ LeafPlayerStat playerStats[4];    // Per-player collection & clear time records
    /* 0x4C */ u8             pendingBehavMask;  // Per-player pending behaviour 0x10 bitmask
    /* 0x4D */ u8             bonusTier;         // Computed party bonus tier
    /* 0x4E */ u8             pad4E[6];
    /* 0x54 */ u8             deficitRank[4];    // Per-player deficit bracket (0..7)
};

// LeafActor (size >= 0x7A bytes): item drop, hazard, and magic projectile actor
struct LeafActor {
    /* 0x00 */ u8          pad00[8];
    /* 0x08 */ u8          kind;            // Actor class ID
    /* 0x09 */ u8          subKind;         // Actor subkind / table row index
    /* 0x0A */ u8          variant;         // Subtype / player slot index
    /* 0x0B */ u8          param;           // Behaviour parameter / projectile type
    /* 0x0C */ u32         speed;           // Horizontal movement speed (fixed-point)
    /* 0x10 */ u32         velZ;            // Vertical / bounce velocity (fixed-point)
    /* 0x14 */ u8          state;           // Primary state-machine phase index
    /* 0x15 */ u8          subState;        // Secondary sub-state
    /* 0x16 */ u8          pad16;
    /* 0x17 */ u8          timer;           // Primary frame countdown / target player index
    /* 0x18 */ u8          subTimer;        // Secondary timer / directional overlap mask
    /* 0x19 */ u8          initFlags;       // Initialization completion bitmask (bit 0)
    /* 0x1A */ u8          pad1A;
    /* 0x1B */ u8          spriteBank;      // Sprite graphics bank ID
    /* 0x1C */ union {
        u32       flagsWord;                // Raw 32-bit OAM / render attribute word
        LeafFlags flags;                    // Bitfield view of OAM / render attributes
    };
    /* 0x20 */ u8          animFlags;       // Animation control flags
    /* 0x21 */ u8          pad21[2];
    /* 0x23 */ u8          tileIndex;       // Current sprite tile / animation index
    /* 0x24 */ u8          pad24[5];
    /* 0x29 */ u8          animFrame;       // Animation frame & completion flags (0x80 = finished)
    /* 0x2A */ u8          facing;          // Cardinal facing direction
    /* 0x2B */ u8          direction;       // 32-step movement angle
    /* 0x2C */ u16         collisionFlags;  // Tile / wall collision result flags (0xFFFF = pit)
    /* 0x2E */ u8          hitGroup;        // Collision group / hurtbox state
    /* 0x2F */ u8          pad2F[3];
    /* 0x32 */ s16         pixelX;          // World X coordinate (pixels)
    /* 0x34 */ union {
        s32 fixedY;                         // 16.16 fixed-point Y coordinate
        struct {
            u16 fracY;                      // Fractional Y subpixel word
            s16 pixelY;                     // World Y coordinate (pixels)
        };
    };
    /* 0x38 */ union {
        s32 fixedZ;                         // 16.16 fixed-point Z height
        struct {
            u16 fracZ;                      // Fractional Z subpixel word
            s16 pixelZ;                     // Height / Z offset (pixels)
        };
    };
    /* 0x3C */ u8          flags3C;         // Entity collision / visibility mask (0x80 = active)
    /* 0x3D */ u8          flashTimer;      // Hit flash / invulnerability timer
    /* 0x3E */ u8          hitDir;          // Knockback direction from hit
    /* 0x3F */ u8          hitReaction;     // Hit reaction code
    /* 0x40 */ u8          damage;          // Attack damage value
    /* 0x41 */ u8          hitStatus;       // Incoming hit status (0x80 = hit, bits 0..6 = type)
    /* 0x42 */ u8          pad42[2];
    /* 0x44 */ u8          knockback;       // Knockback force value
    /* 0x45 */ u8          health;          // Current HP / active shield charge
    /* 0x46 */ u8          stunTimer;       // Stun duration
    /* 0x47 */ u8          pad47;
    /* 0x48 */ union {
        const void* hitbox;                 // Active hitbox descriptor pointer
        u32         hitboxRaw;              // Raw 32-bit hitbox table entry
    };
    /* 0x4C */ LeafActor*  attacker;        // Colliding / attacking actor pointer
    /* 0x50 */ u16         roomFlags;       // Room layer / elevation flags (0x4000, 0x8000)
    /* 0x52 */ u8          pad52[2];
    /* 0x54 */ LeafActor*  parent;          // Owner / parent actor pointer
    /* 0x58 */ LeafActor*  target;          // Target / linked actor pointer
    /* 0x5C */ u16         stateFlags;      // Per-entity state / tile configuration word
    /* 0x5E */ union {
        u8       flags5E;                   // Raw secondary render byte
        LeafB5e2 bits5E;                    // Bitfield view of secondary render byte
    };
    /* 0x5F */ u8          pad5F[0x0F];
    /* 0x6E */ u16         voiceCycle;      // Cycling voice SFX index (0..2)
    /* 0x70 */ union {
        u32 bounceCount;                    // Remaining rebound count for magic tennis ball
        s32 lifeTimer;                      // Homing projectile lifetime countdown
        struct {
            u8 pad70;
            u8 activeProjFlag;              // +0x71: non-zero while child projectile is live
            u8 pad72[2];
        };
    };
    /* 0x74 */ u32         orbitTicks;      // Elapsed frame counter for projectile (wraps at 0x21C)
    /* 0x78 */ u8          pad78;
    /* 0x79 */ u8          parentPhase;     // Parent actor phase (4 = release follower)
};

// 0x94-byte stride per-player slot views into En_table (0x0212CEB0..0x0212CEE8)
struct LeafPlayerSlot {
    u8         pad00[3];
    u8         active;    // +0x03: non-zero when player slot is active
    u8         pad04[0x24];
    LeafActor* fxActor;   // +0x28: player FX / body actor pointer
    u8         pad2C[0x68];
};

struct LeafFxSlot {
    LeafActor* actor;     // +0x00 (En_fxTable): player actor pointer
    u8         pad04[0x90];
};

struct LeafFlagSlot {
    u16 flags;            // +0x00 (En_flags): per-player status flags (0x400 = effect spawned)
    u8  pad02[0x92];
};

enum LeafConstants {
    LEAF_BEHAV_FIXED_0F    = 0x0F,   // Fallback behaviour ID when random check passes
    LEAF_BEHAV_FORCED_10   = 0x10,   // Pending player behaviour ID triggered by message bit
    LEAF_COLLECTION_ALL    = 0x3F,   // 6-bit mask indicating all stage items collected
    LEAF_DROP_KIND_FAIRY   = 0x0E,   // Special drop entry spawning a fairy helper
    LEAF_DROP_KIND_RUPEE_A = 0x11,   // Mode-scaled rupee drop entry
    LEAF_DROP_KIND_RUPEE_B = 0x12,   // Bonus-tier-scaled rupee drop entry
    LEAF_PIT_COLLISION     = 0xFFFF, // Collision flag indicating actor fell into a pit
    LEAF_SCORE_CAP         = 0x8CA0, // Score threshold (36,000) above which bonus drops stop
    LEAF_ORBIT_TICK_MAX    = 0x21C,  // 540-frame wrap period for energy ball orbit counter
};

extern "C" LeafStageRecord data_0212c7c8;
extern "C" u8 data_0212c81c[];
#define LEAF_REC data_0212c7c8
#define LEAF_TAB data_0212c81c
typedef void (*LeafFn)(LeafActor*);

extern "C" LeafPlayerSlot En_table[];
extern "C" const u8 data_020dcb13[];
extern "C" const u8 data_020dcb10[];
extern "C" LeafFn data_020dcb48[];
extern "C" const u16 data_020dcb28[];
extern "C" void data_02117a48(void);
extern "C" void data_02117a28(void);
extern "C" void data_02117a68(void);
extern "C" LeafFlagSlot En_flags[];
extern "C" const u8 data_020dcb17[];
extern "C" void A6_Recompute(LeafActor*);
extern "C" int A6_BoxOverlaps_bool(LeafActor*, LeafActor*, int, int);
extern "C" u8 L_02085620(const u8*);
// Descriptive aliases mapped to exact ROM symbol names
#define Leaf_DispatchMsgBehavA    func_0207c040
#define Leaf_NoOp                 func_0207c0c8
#define Leaf_DispatchBehavB       func_0207c0cc
#define Leaf_DispatchMsgBehavB    func_0207c0f8
#define Leaf_DispatchBehavC       func_0207c180
#define Leaf_DispatchFixedBehav0F func_0207c1e0
#define Leaf_SampleBehavTable     func_0207c1fc
#define Leaf_CalcPlayerDeficit    func_0207c228
#define Leaf_UpdateDeficitRanks   func_0207c26c
#define Leaf_UpdateBonusTier      func_0207c334
#define Leaf_TrySpawnDrop         func_0207c408
#define Leaf_SpawnShadowFollower  func_0207c5d8
#define Leaf_InitFromStatTable    func_0207c648
#define Leaf_RockDispatch         func_0207c7f0
#define Leaf_RockHit              func_0207c80c
#define Leaf_RockInit             func_0207c834
#define Leaf_RockSlide            func_0207c898
#define Leaf_RockBounce           func_0207c8f8
#define Leaf_RockShatter          func_0207c92c
#define Leaf_ChargeEffectInit     func_0207c9a8
#define Leaf_ChargeEffectTick     func_0207ca34
#define Leaf_MeteorInit           func_0207cb58
#define Leaf_MeteorFall           func_0207cc1c
#define Leaf_SparkInit            func_0207ccfc
#define Leaf_SparkMove            func_0207cd40
#define Leaf_SpawnerInit          func_0207cdb4
#define Leaf_SpawnerWait          func_0207ce40
#define Leaf_SpawnerFree          func_0207ce9c
#define Leaf_DebrisInit           func_0207cf44
#define Leaf_DebrisBounce1        func_0207cfcc
#define Leaf_DebrisBounce2        func_0207d034
#define Leaf_DebrisBounce3        func_0207d06c
#define Leaf_DebrisFade           func_0207d0b4
#define Leaf_ProjectileInit       func_0207d3cc
#define Leaf_EnergyBallTick       func_0207d794
#define Leaf_HomingShotTick       func_0207db04
#define Leaf_BlastWaveTick        func_0207db90
#define Leaf_BarrierNodeTick      func_0207dc3c
#define Leaf_OrbitFollowerTick    func_0207de68
#define Leaf_SpawnSubItem         func_0207df44
#define Leaf_CritterInit          func_0207df98
#define Leaf_CritterHop           func_0207dfd8
#define Leaf_CritterWalk          func_0207e04c

extern "C" void Leaf_DispatchMsgBehavA(const u8* m, LeafActor* e, int b);
extern "C" void Leaf_NoOp(void);
extern "C" void Leaf_DispatchBehavB(int, LeafActor* e, int b);
extern "C" void Leaf_DispatchMsgBehavB(const u8* m, LeafActor* e, int b);
extern "C" void Leaf_DispatchBehavC(int, LeafActor* e, int b);
extern "C" void Leaf_DispatchFixedBehav0F(int, int a, int b);
extern "C" u8 Leaf_SampleBehavTable(void* tab, u8 idx);
extern "C" s32 Leaf_CalcPlayerDeficit(int i);
extern "C" void Leaf_UpdateDeficitRanks(void);
extern "C" void Leaf_UpdateBonusTier(void);
extern "C" void Leaf_TrySpawnDrop(LeafActor* e, u32 idx, LeafActor* o);
extern "C" void Leaf_SpawnShadowFollower(LeafActor* e);
extern "C" int Leaf_InitFromStatTable(LeafActor* e);
extern "C" void Cls_020dc918_vf00(LeafActor* e);
extern "C" void Leaf_RockDispatch(LeafActor* e);
extern "C" void Leaf_RockHit(LeafActor* e);
extern "C" void Leaf_RockInit(LeafActor* e);
extern "C" void Leaf_RockSlide(LeafActor* e);
extern "C" void Leaf_RockBounce(LeafActor* e);
extern "C" void Leaf_RockShatter(LeafActor* e);
extern "C" void Cls_020dc918_vf10(LeafActor* e);
extern "C" void Leaf_ChargeEffectInit(LeafActor* e);
extern "C" void Leaf_ChargeEffectTick(LeafActor* e);
extern "C" void Cls_020dc918_vf11(LeafActor* e);
extern "C" void Leaf_MeteorInit(LeafActor* e);
extern "C" void Leaf_MeteorFall(LeafActor* e);
extern "C" void Leaf_SparkInit(LeafActor* e);
extern "C" void Leaf_SparkMove(LeafActor* e);
extern "C" void Cls_020dc918_vf12(LeafActor* e);
extern "C" void Leaf_SpawnerInit(LeafActor* e);
extern "C" void Leaf_SpawnerWait(LeafActor* e);
extern "C" void Leaf_SpawnerFree(LeafActor* e);
extern "C" void Cls_020dc918_vf13(LeafActor* e);
extern "C" void Leaf_DebrisInit(LeafActor* e);
extern "C" void Leaf_DebrisBounce1(LeafActor* e);
extern "C" void Leaf_DebrisBounce2(LeafActor* e);
extern "C" void Leaf_DebrisBounce3(LeafActor* e);
extern "C" void Leaf_DebrisFade(LeafActor* e);
extern "C" void Cls_020dc918_vf14(LeafActor* e);
extern "C" void Cls_020dc918_vf15(LeafActor* e);
extern "C" void Leaf_ProjectileInit(LeafActor* e);
extern "C" void Leaf_EnergyBallTick(LeafActor* e);
extern "C" void Leaf_HomingShotTick(LeafActor* e);
extern "C" void Leaf_BlastWaveTick(LeafActor* e);
extern "C" void Leaf_BarrierNodeTick(LeafActor* e);
extern "C" void Leaf_OrbitFollowerTick(LeafActor* e);
extern "C" void Leaf_SpawnSubItem(LeafActor* e, int n);
extern "C" void Cls_020dc918_vf01(LeafActor* e);
extern "C" void Leaf_CritterInit(LeafActor* e);
extern "C" void Leaf_CritterHop(LeafActor* e);
extern "C" void Leaf_CritterWalk(LeafActor* e);

extern "C" const u8 data_02116824[];
extern "C" int func_0202a728(LeafActor*);
extern "C" u8*** const data_021179f8[];
extern "C" LeafSpawn data_02117ad4[];
extern "C" LeafActor* Func_0204bcc8(void);
extern "C" void func_0204c178(int, LeafActor*);
extern "C" const u8 data_0211682c[];
extern "C" LeafSpawn data_02117b08;
extern "C" LeafSpawn data_02117aec;
extern "C" void data_020dcb08(void);
extern "C" const LeafU16x3 data_020dcb60;
extern "C" const u8 data_02116834[];
extern "C" const u16 data_020dd0d0[];
extern "C" void func_02076930(LeafActor*);
extern "C" const LeafU16x3 data_020dcb68;
extern "C" LeafSpawn data_02117af4;
extern "C" const u16* const data_020dd068[];
extern "C" void data_020dca68(void);
extern "C" const u8 data_020dcad9[];
extern "C" const u8 data_020dcb00[];
extern "C" void func_02049f38(u16);
extern "C" LeafSpawn data_02117af0;
extern "C" int F_02081088(LeafActor*, u32);
extern "C" LeafFn data_020dc9ec[];
extern "C" LeafActor* Layout_FindNext(void);
extern "C" LeafFn data_020dca78[];
extern "C" void func_0200db54(void);
extern "C" LeafActor* func_0204bdb8(int);
extern "C" void data_020dca70(void);
extern "C" void f2076904(LeafActor*);
extern "C" void func_02076a20(LeafActor*, int, int);
extern "C" void Ent_RecalcBox(LeafActor*, LeafActor*);
extern "C" u8 data_020dcad0[];
extern "C" u16 g_entTick;
extern "C" void Obj_SetTile(LeafActor*, int);
extern "C" void L_0208b628(LeafActor*);
extern "C" void L_0208ae78(LeafActor*);
extern "C" int L_02083d28(LeafActor*);
extern "C" void L_0208b644(LeafActor*);
extern "C" u8 F_02086078(LeafActor*, LeafActor*);
extern "C" void L_0208b668(LeafActor*);
extern "C" void L_0208af0c(LeafActor*);
extern "C" void L_02085a60(LeafActor*);
extern "C" void Ent_PlaySfx(int);
extern "C" int L_02085294(LeafActor*);
extern "C" int L_020856cc(LeafActor*, int);
extern "C" void Obj_Commit(LeafActor*);
extern "C" u8 F_02085608(void);
extern "C" int L_02085a88(LeafActor*, LeafActor*, int, int);
extern "C" void L_0208ae30(LeafActor*);
extern "C" void a5_sound(int);
extern "C" const u8 data_020dcb1b[];
extern "C" u8 func_0204fdfc(LeafActor*, LeafActor*, int, int);
extern "C" void _Z22Ent5_BehaviourDispatchiiP4Ent5(int, int, LeafActor*);
extern "C" int _Z11Game_IsBusyv(void);
extern "C" const u8 (* const data_02117a0c[])[4];
extern "C" LeafActor* F_02076858(int, int, int);
extern "C" int Msg_Select(int);
extern "C" LeafFn data_020dc9c4[];
extern "C" LeafFn data_020dc970[];
extern "C" void data_020dc968(void);
extern "C" void Ent_Free(LeafActor*);
extern "C" LeafFn data_020dca60[];
extern "C" u8 Ent_InheritDir(LeafActor*, LeafActor*);
extern "C" void Thumb_020859e0(LeafActor*, int);
extern "C" LeafFn data_020dcabc[];
extern "C" void data_020dcab4(void);
extern "C" LeafFn data_020dcaec[];
extern "C" const u16 data_020dcac8[];
extern "C" void func_0204fd40(LeafActor*);
extern "C" LeafActor* func_020769d4(LeafActor*, int);
extern "C" u32 data_02117b90[];
extern "C" LeafFxSlot En_fxTable[];
extern "C" LeafFn data_020dcb88[];
extern "C" void data_020dcb74(void);

// Leaf_CalcPlayerDeficit computes a player's maximum deficit against the other players;
// Leaf_UpdateDeficitRanks selects the first of seven thresholds exceeding that deficit.
// Eight halfwords occupy each mode row; the last value is retained after the
// seven thresholds even though the loop does not read it.
#define gPlayerDeficitThresholdsByMode data_02117b20
extern "C" u16 gPlayerDeficitThresholdsByMode[7][8] = {
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
};

// rom: 0x0207c040 func_0207c040
// A pending flag for the message's player (bits 5-7 of m[2], 1-based) forces behaviour 0x10
// once and is consumed; otherwise the behaviour comes from table 0x02117a48.
extern "C" void Leaf_DispatchMsgBehavA(const u8* m, LeafActor* e, int b)
{
    LeafStageRecord* rec = &LEAF_REC;
    u8 bit = ((m[2] >> 5) & 7) - 1;
    bit = 1 << bit;
    if (rec->pendingBehavMask & bit) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0x10, b, e);
        rec->pendingBehavMask &= (u8)~bit;
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(Leaf_SampleBehavTable(data_02117a48, e->variant), b, e);
}

// rom: 0x0207c0c8 func_0207c0c8
extern "C" void Leaf_NoOp(void)
{ }

// rom: 0x0207c0cc func_0207c0cc
extern "C" void Leaf_DispatchBehavB(int, LeafActor* e, int b)
{
    _Z22Ent5_BehaviourDispatchiiP4Ent5(Leaf_SampleBehavTable(data_02117a28, e->variant), b, e);
}

// rom: 0x0207c0f8 func_0207c0f8
// Same as Leaf_DispatchMsgBehavA with behaviour table 0x02117a28.
extern "C" void Leaf_DispatchMsgBehavB(const u8* m, LeafActor* e, int b)
{
    LeafStageRecord* rec = &LEAF_REC;
    u8 bit = ((m[2] >> 5) & 7) - 1;
    bit = 1 << bit;
    if (rec->pendingBehavMask & bit) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0x10, b, e);
        rec->pendingBehavMask &= (u8)~bit;
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(Leaf_SampleBehavTable(data_02117a28, e->variant), b, e);
}

// rom: 0x0207c180 func_0207c180
extern "C" void Leaf_DispatchBehavC(int, LeafActor* e, int b)
{
    if (*(u32*)REGW(0x0212c54c, 0x0212c52c, 0x0212c60c) == 0 && (Rand32() & 1)) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0xf, b, e);
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(Leaf_SampleBehavTable(data_02117a68, e->variant), b, e);
}

// rom: 0x0207c1e0 func_0207c1e0
extern "C" void Leaf_DispatchFixedBehav0F(int, int a, int b)
{
    _Z22Ent5_BehaviourDispatchiiP4Ent5(0xf, b, (LeafActor*)a);
}

// rom: 0x0207c1fc func_0207c1fc
extern "C" u8 Leaf_SampleBehavTable(void* tab, u8 idx)
{
    u32 r = Rand32();
    return ((u8**)tab)[LEAF_TAB[idx]][r & 0x1f];
}

// rom: 0x0207c228 func_0207c228
extern "C" s32 Leaf_CalcPlayerDeficit(int i)
{
    s32 base = LEAF_REC.playerScores[i];
    s32 max = 0;
    s8 j;
    for (j = 3; j >= 0; j--) {
        s32 d = LEAF_REC.playerScores[j] - base;
        if (d > max)
            max = d;
    }
    return max;
}

// rom: 0x0207c26c func_0207c26c
extern "C" void Leaf_UpdateDeficitRanks(void)
{
    u8 i;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0) {
        u8 r = Rand32();
        u8 v;
        if (r < 8)
            v = (r & 1) + 1;
        else
            v = 0;
        LEAF_REC.deficitRank[0] = LEAF_REC.deficitRank[1] = v;
        return;
    }
    for (i = 0; i < LEAF_REC.playerCount; i++) {
        s32 d = Leaf_CalcPlayerDeficit(i);
        u16* t = gPlayerDeficitThresholdsByMode[LEAF_REC.gameMode];
        u8 j;
        for (j = 0; j < 7; j++, t++) {
            if (*t > d)
                break;
        }
        if (j > 7)
            j = 7;
        LEAF_REC.deficitRank[i] = j;
    }
}

// rom: 0x0207c334 func_0207c334
extern "C" void Leaf_UpdateBonusTier(void)
{
    LeafStageRecord* rec = &LEAF_REC;
    u8 n = rec->playerCount;
    u8 k = rec->stageRank - 1;
    u8 i;
    u32 m;
    for (i = 0; i < n; i++) {
        if (rec->playerStats[i].collectionMask != 0x3f)
            break;
    }
    if (i == n)
        k++;
    m = 0xffff;
    for (i = 0; i < n; i++) {
        if (m > LEAF_REC.playerStats[i].clearTimer)
            m = LEAF_REC.playerStats[i].clearTimer;
    }
    if (m == 0)
        m = 0;
    else if (m < 6)
        m = 1;
    else if (m < 0xb)
        m = 2;
    else
        m = 3;
    LEAF_REC.bonusTier = data_02117a0c[LEAF_REC.gameMode][k][m];
}

// rom: 0x0207c408 func_0207c408
extern "C" void Leaf_TrySpawnDrop(LeafActor* e, u32 idx, LeafActor* o)
{
    u8 k;
    u8 r;
    LeafSpawn* s;
    LeafActor* f;
    if (*(u8*)REGW(0x0212c4f4, 0x0212c4d4, 0x0212c5b4) > 0x70)
        return;
    if (L_02083d28(e) != 0)
        return;
    if (o == 0)
        return;
    if ((u8)Rand32() >= data_02116824[idx])
        return;
    if (func_0202a728(o) != 0 && o->kind != 3 && o->variant <= 3)
        k = LEAF_TAB[o->variant];
    else
        k = 5;
    r = Rand32() & 0x1f;
    r = data_021179f8[idx][LEAF_REC.gameMode][k][r];
    s = &data_02117ad4[r];
    switch (r) {
    case 0xe:
        f = Func_0204bcc8();
        if (f == 0)
            return;
        f->kind = 8;
        f->subKind = 4;
        f->variant = 0xff;
        Ent_RecalcBox(e, f);
        f->pixelX = e->pixelX;
        f->pixelY = e->pixelY;
        f->bits5E.lo = 0;
        func_0204c178(2, f);
        return;
    case 0x11:
        if (data_0211682c[LEAF_REC.gameMode] >= (Rand32() & 0x1f))
            s = &data_02117b08;
        else
            s = &data_02117aec;
        break;
    case 0x12:
        if (data_02116834[LEAF_REC.bonusTier] >= (Rand32() & 0x1f))
            s = &data_02117af4;
        else
            s = &data_02117af0;
        break;
    }
    f = F_02076858(s->a, s->b, s->c);
    if (f == 0)
        return;
    f->pixelX = e->pixelX;
    f->pixelY = e->pixelY;
    f->roomFlags = e->roomFlags & ~0x3000;
    L_0208ae78(f);
}

// rom: 0x0207c5d8 func_0207c5d8
extern "C" void Leaf_SpawnShadowFollower(LeafActor* e)
{
    LeafActor* o = F_02076858(0x24, 0, 0);
    if (o == 0)
        return;
    o->pixelX = e->pixelX;
    o->pixelY = e->pixelY;
    o->attacker = e;
    L_0208ae30(o);
    if ((e->roomFlags & 0x4000) && (o->roomFlags & 0x8000)) {
        o->roomFlags &= 0x7fff;
        o->roomFlags |= 0x4000;
    }
}

// rom: 0x0207c648 func_0207c648
extern "C" int Leaf_InitFromStatTable(LeafActor* e)
{
    const u16* rec;
    u16 m;
    if (e->initFlags & 1)
        return 0;
    rec = data_020dd0d0 + e->subKind * 8;
    if (rec[0] == 0xffff)
        rec = data_020dd068[rec[1]] + e->variant * 8;
    if (rec[0] != 0) {
        if (rec[0] & 0x8000) {
            e->animFlags = rec[0];
            e->flags.b6 = (u8)((rec[0] & 0x300) >> 8);
        } else if (F_02081088(e, rec[0]) != 0) {
            return 1;
        }
    }
    m = rec[1];
    if (m & 0x8000) {
        e->flags.b20 = m;
        e->flags.b16 = e->flags.b20;
    } else {
        e->flags.b20 = Msg_Select(m & 0xff);
        e->flags.b16 = e->flags.b20;
    }
    e->initFlags = 1;
    e->spriteBank = rec[2];
    e->flags3C = (u8)((rec[3] & 0x8000) >> 8) | 9;
    e->damage = rec[3];
    e->stunTimer = (rec[3] & 0x7f00) >> 8;
    e->knockback = (rec[4] & 0xff00) >> 8;
    if (e->health == 0x20) {
        rec += 5;
    } else {
        e->health = rec[4];
        rec += 5;
    }
    e->speed = rec[0];
    e->hitReaction = rec[1];
    e->stateFlags = rec[2];
    e->tileIndex = 0;
    L_0208ae78(e);
    return 0;
}

// rom: 0x0207c7c8 Cls_020dc918_vf00
extern "C" void Cls_020dc918_vf00(LeafActor* e)
{
    data_020dc9c4[L_02085294(e)](e);
}

// rom: 0x0207c7f0 func_0207c7f0
extern "C" void Leaf_RockDispatch(LeafActor* e)
{
    data_020dc970[e->state](e);
}

// rom: 0x0207c80c func_0207c80c
extern "C" void Leaf_RockHit(LeafActor* e)
{
    if (e->hitStatus == 0x80) {
        Ent_Free(e);
        return;
    }
    e->direction = e->hitDir;
    Leaf_RockShatter(e);
}

// rom: 0x0207c834 func_0207c834
extern "C" void Leaf_RockInit(LeafActor* e)
{
    u32 f = e->flagsWord;
    e->state++;
    e->pixelZ -= 2;
    e->hitGroup = 2;
    e->tileIndex = 0;
    e->flagsWord = ((f & ~3) | 1) & ~0x30 | 0x10;
    e->hitbox = (const void*)data_020dc968;
    Obj_SetTile(e, (u8)(e->direction >> 4));
}

// rom: 0x0207c898 func_0207c898
extern "C" void Leaf_RockSlide(LeafActor* e)
{
    u16 v;
    Obj_Commit(e);
    L_0208b668(e);
    v = e->collisionFlags;
    if (v != 0) {
        if (v == 0xffff) {
            Ent_Free(e);
            return;
        }
        L_02085a60(e);
        Leaf_RockShatter(e);
        L_0208af0c(e);
        return;
    }
    L_0208af0c(e);
}

// rom: 0x0207c8f8 func_0207c8f8
extern "C" void Leaf_RockBounce(LeafActor* e)
{
    func_0204fd40(e);
    Obj_Commit(e);
    if (L_020856cc(e, 0x1800) == 0)
        Ent_Free(e);
}

// rom: 0x0207c92c func_0207c92c
extern "C" void Leaf_RockShatter(LeafActor* e)
{
    e->state = 2;
    e->speed = 0x40;
    e->velZ = 0x14000;
    e->flags3C &= 0x7f;
    Obj_SetTile(e, (u8)((e->direction >> 4) + 2));
    Ent_PlaySfx(0x1d);
}

// rom: 0x0207c974 Cls_020dc918_vf10
extern "C" void Cls_020dc918_vf10(LeafActor* e)
{
    if (e->parent->health != 0) {
        data_020dc9ec[e->state](e);
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207c9a8 func_0207c9a8
extern "C" void Leaf_ChargeEffectInit(LeafActor* e)
{
    LeafActor* p;
    e->state = 1;
    e->flags.mode = 1;
    e->flags5E = (e->flags5E & ~3) | 3;
    p = e->parent;
    e->flags.b30 = p->flags.b30;
    e->flags.b14 = p->flags.b14;
    func_02050390(p, (int)e, 0, 1);
    Obj_SetTile(e, 0);
    Ent_PlaySfx(0x9c);
}

// rom: 0x0207ca34 func_0207ca34
extern "C" void Leaf_ChargeEffectTick(LeafActor* e)
{
    LeafActor* o;
    func_02050390(e->parent, (int)e, 0, 1);
    Obj_Commit(e);
    if ((e->animFrame & 1) && e->variant == 0) {
        e->animFrame = 0;
        if (e->param == 0) {
            o = func_0204bdb8(0xb);
            if (o != 0)
                Ent_RecalcBox(e, o);
        } else {
            o = func_0204bdb8(0x11);
            if (o != 0) {
                LeafActor* l;
                Ent_RecalcBox(e, o);
                o->parent = e->parent;
                o->pixelY -= 0x1a;
                o->variant = 1;
                o->param = 1;
                l = Layout_FindNext();
                o->direction = Ent_InheritDir(e, l);
                o->timer = l->variant;
                Ent_PlaySfx(0xb5);
            }
        }
    }
    if (e->animFrame & 0x80)
        Ent_Free(e);
}

// rom: 0x0207cb1c Cls_020dc918_vf11
extern "C" void Cls_020dc918_vf11(LeafActor* e)
{
    if (e->variant != 0) {
        data_020dca78[e->state](e);
        return;
    }
    data_020dca60[e->state](e);
}

// rom: 0x0207cb58 func_0207cb58
extern "C" void Leaf_MeteorInit(LeafActor* e)
{
    e->state = 1;
    e->flags.mode = 1;
    e->hitGroup = 2;
    e->fixedY++;
    e->pixelZ -= 0x1a;
    e->hitbox = (const void*)data_020dca68;
    e->flags5E = (e->flags5E & ~3) | 3;
    if (e->param != 0) {
        e->speed = 0x1c0;
    } else {
        e->direction = Ent_InheritDir(e, En_fxTable[Rand32() % LEAF_REC.playerCount].actor);
        e->speed = 0x180;
    }
    Obj_SetTile(e, 0);
    Ent_PlaySfx(0x9d);
}

// rom: 0x0207cc1c func_0207cc1c
extern "C" void Leaf_MeteorFall(LeafActor* e)
{
    LeafActor* o;
    func_0204fd40(e);
    Obj_Commit(e);
    e->pixelZ += 2;
    if (e->pixelZ < 0)
        return;
    e->pixelZ = 0;
    o = F_02076858(0xf, 6, 0);
    if (o != 0) {
        Ent_RecalcBox(e, o);
        if (e->param != 0) {
            o->param = 0x40;
            a5_sound(0xc4);
        }
    }
    if (e->param == 0) {
        u8 b = ((Rand32() & 3) << 1) + 1;
        u16 i;
        for (i = 0; i < 4; i++) {
            o = func_0204bdb8(0xb);
            if (o != 0) {
                o->variant = 1;
                o->direction = b + (i << 3);
                Ent_RecalcBox(e, o);
            }
        }
    }
    Ent_Free(e);
}

// rom: 0x0207ccfc func_0207ccfc
extern "C" void Leaf_SparkInit(LeafActor* e)
{
    e->state = 1;
    if (e->timer == 0)
        e->timer = 5;
    e->flagsWord = (e->flagsWord & ~3) | 1;
    e->hitbox = (const void*)data_020dca70;
    Thumb_020859e0(e, 1);
}

// rom: 0x0207cd40 func_0207cd40
extern "C" void Leaf_SparkMove(LeafActor* e)
{
    u16 v;
    Obj_Commit(e);
    L_0208b628(e);
    v = e->collisionFlags;
    if (v == 0)
        return;
    e->timer--;
    if (v == 0xffff || e->timer == 0) {
        f2076904(e);
        Ent_Free(e);
    }
}

// rom: 0x0207cd98 Cls_020dc918_vf12
extern "C" void Cls_020dc918_vf12(LeafActor* e)
{
    data_020dcabc[e->state](e);
}

// rom: 0x0207cdb4 func_0207cdb4
extern "C" void Leaf_SpawnerInit(LeafActor* e)
{
    e->state++;
    e->timer = 0x1e;
    e->flags.b16++;
    e->flags.b20 = e->flags.b16;
    e->flags.mode = 1;
    e->hitGroup = 4;
    e->pixelZ = -0x3c;
    e->hitbox = (const void*)data_020dcab4;
    e->roomFlags = 0x4000;
    e->animFlags = 0x80;
    Obj_SetTile(e, 7);
}

// rom: 0x0207ce40 func_0207ce40
extern "C" void Leaf_SpawnerWait(LeafActor* e)
{
    if (e->timer != 0) {
        e->timer--;
        return;
    }
    if (L_020856cc(e, 0x2000) != 0)
        return;
    if (e->variant != 0)
        e->variant++;
    else
        func_02076a20(e, 0xd, 0);
    Ent_Free(e);
}

// rom: 0x0207ce9c func_0207ce9c
extern "C" void Leaf_SpawnerFree(LeafActor* e)
{
    Ent_Free(e);
}

// rom: 0x0207cea8 Cls_020dc918_vf13
extern "C" void Cls_020dc918_vf13(LeafActor* e)
{
    LeafActor* o;
    if ((e->hitStatus & 0x80) && e->hitStatus >= 0x84) {
        u8 k = data_020dcad9[Rand32() & 0xf];
        if (k != 0xff) {
            o = F_02076858(0, k, 1);
            if (o != 0)
                Ent_RecalcBox(e, o);
        }
        o = F_02076858(0xf, 6, 0);
        if (o != 0)
            Ent_RecalcBox(e, o);
        Ent_Free(e);
        return;
    }
    data_020dcaec[e->state](e);
}

// rom: 0x0207cf44 func_0207cf44
extern "C" void Leaf_DebrisInit(LeafActor* e)
{
    e->state = 1;
    e->timer = 8;
    e->hitGroup = 3;
    e->flags.mode = 1;
    e->flags.b4 = 1;
    e->velZ = 0x30000;
    e->speed = data_020dcac8[Rand32() & 3];
    e->bits5E.lo = 3;
    e->hitbox = data_020dcad0;
    Obj_SetTile(e, 0xa);
}

// rom: 0x0207cfcc func_0207cfcc
extern "C" void Leaf_DebrisBounce1(LeafActor* e)
{
    if (--e->timer == 0)
        e->flags3C |= 0x80;
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) != 0)
        return;
    e->state = 2;
    e->velZ = 0x1c000;
    e->flags3C |= 0x10;
}

// rom: 0x0207d034 func_0207d034
extern "C" void Leaf_DebrisBounce2(LeafActor* e)
{
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) == 0) {
        e->state = 3;
        e->velZ = 0x12000;
    }
}

// rom: 0x0207d06c func_0207d06c
extern "C" void Leaf_DebrisBounce3(LeafActor* e)
{
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) != 0)
        return;
    e->state = 4;
    e->velZ = 0xe000;
    e->stateFlags = 0x21aa;
}

// rom: 0x0207d0b4 func_0207d0b4
extern "C" void Leaf_DebrisFade(LeafActor* e)
{
    e->flags.mode = g_entTick & 1;
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) == 0)
        Ent_Free(e);
}

// rom: 0x0207d10c Cls_020dc918_vf14
extern "C" void Cls_020dc918_vf14(LeafActor* e)
{
    if (e->state == 0) {
        e->state = 1;
        e->flagsWord = (e->flagsWord & ~3) | 1;
        e->hitbox = (const void*)data_020dcb08;
        Obj_SetTile(e, (u8)((e->direction >> 2) + 0xb));
    }
    if ((e->hitStatus & 0x80) && e->attacker->knockback > 6) {
        func_02076930(e);
        if (LEAF_REC.totalScore < LEAF_SCORE_CAP) {
            LeafActor* o = F_02076858(0, data_020dcb00[Rand32() & 7], 1);
            if (o != 0)
                Ent_RecalcBox(e, o);
        }
        Ent_Free(e);
        return;
    }
    L_0208b644(e);
    if (e->collisionFlags != 0)
        Ent_Free(e);
}

// rom: 0x0207d1f4 Cls_020dc918_vf15
// Updates a boss's projectile: runs its current state, then reacts to what hit it. Touching one shocks the player;
// homing shots and blast waves turn into an item when they're hit, and barrier nodes lose health.
extern "C" void Cls_020dc918_vf15(LeafActor* self)
{
    u8 type;
    gProjectileStateFns[self->state](self);
    type = self->param;
    if (type == PROJECTILE_ENERGY_BALL)
        return;
    if (!(self->hitStatus & PROJECTILE_HIT))
        return;
    switch (self->hitStatus & PROJECTILE_HIT_TYPE) {
    case HIT_TYPE_TOUCH:
        if (!(En_flags[self->attacker->variant].flags & PLAYER_SHOCKED)) {
            LeafActor* shock = Actor_SpawnObject(ENTITY_SHOCK_EFFECT, SHOCK_LIGHT, 0);
            if (shock != 0) {
                shock->target = self->attacker;
                En_flags[self->attacker->variant].flags |= PLAYER_SHOCKED;
            }
        }
        if (self->param == PROJECTILE_HOMING_SHOT)
            Ent_Free(self);
        return;
    case HIT_TYPE_1:
        switch (type) {
        case PROJECTILE_HOMING_SHOT:
            Leaf_SpawnSubItem(self, ITEM_RUPEE_20);
            Ent_Free(self);
            return;
        case PROJECTILE_BLAST_WAVE:
            Leaf_SpawnSubItem(self, ITEM_RUPEE_5);
            Ent_Free(self);
            return;
        }
        return;
    case HIT_TYPE_4:
    case HIT_TYPE_8:
    case HIT_TYPE_12:
        switch (type) {
        case PROJECTILE_BARRIER_NODE:
            if (self->parent->state == BARRIER_PARENT_VULNERABLE) {
                self->flashTimer = BARRIER_HIT_FLASH;
                if (self->bounceCount == 0 || self->health == 0) {
                    self->health = 0;
                    return;
                }
                a5_sound(SFX_BARRIER_HIT);
                self->health -= BARRIER_HIT_DAMAGE;
            }
            return;
        case PROJECTILE_HOMING_SHOT:
            Leaf_SpawnSubItem(self, ITEM_RUPEE_1);
            Ent_Free(self);
            return;
        case PROJECTILE_BLAST_WAVE:
            // One time in 16 it's seven hearts instead of one
            if (Rand32() & 0xf) Item_SpawnAt(self, ITEM_HEART); else Item_SpawnAt(self, ITEM_SEVEN_HEARTS);
            Ent_Free(self);
            return;
        }
        return;
    }
}

// rom: 0x0207d3cc func_0207d3cc
extern "C" void Leaf_ProjectileInit(LeafActor* e)
{
    switch (e->param) {
    case 0:
        e->flags.b16 = e->timer + 7;
        e->flags.b20 = e->flags.b16;
        e->speed = 0x100;
        e->direction = F_02086078(e, En_fxTable[e->timer].actor);
        e->subTimer = 3;
        e->bounceCount = e->parent->variant;
        e->orbitTicks = 0;
        if (LEAF_REC.stageRank == 1) {
            if (e->bounceCount == 4)
                e->bounceCount = 2;
        } else {
            if (e->bounceCount == 3)
                e->bounceCount = 4;
        }
        GetGlobalContext();
        if (_Z11Game_IsBusyv() != 0)
            e->bounceCount += LEAF_REC.playerCount;
        Ent_PlaySfx(0x9f);
        e->hitGroup = 3;
        e->bits5E.mid = 1;
        e->flags.b4 = 0;
        if ((Rand32() & 3) == 0 && e->parent != 0) {
            LeafU16x3 a = data_020dcb60;
            LeafU16x3 b = data_020dcb68;
            u16* pb = b.v;
            u16* pa = a.v;
            GetGlobalContext();
            func_02049f38(_Z11Game_IsBusyv() != 0 ? pa[e->parent->voiceCycle] : pb[e->parent->voiceCycle]);
            e->parent->voiceCycle = (e->parent->voiceCycle + 1) % 3;
        }
        break;
    case 1:
        e->direction = F_02086078(e, En_fxTable[e->timer].actor);
        e->subTimer = 0x14;
        e->bounceCount = 0x12c;
        e->speed = 0xc0;
        e->flags.b16 = 0xb;
        e->flags.b20 = e->flags.b16;
        Ent_PlaySfx(0xba);
        break;
    case 2:
        if (L_02083d28(e) == 0) {
            e->subTimer = 0x3c;
            e->flags.b16 = 0xb;
            e->flags.b20 = e->flags.b16;
            e->flags3C &= 0x7f;
        } else {
            Ent_Free(e);
            return;
        }
        break;
    case 3:
        e->flags.b16 = 0xb;
        e->flags.b20 = e->flags.b16;
        e->direction = Rand32() & 0x1f;
        e->speed = Rand32() & 0x1ff;
        e->velZ = (Rand32() & 0x3ffff) | 0x10000;
        e->hitGroup = 1;
        e->flags.b4 = 1;
        Ent_PlaySfx(0xbb);
        break;
    case 4:
        e->subTimer = 0x2d;
        e->speed = 0x100;
        e->hitGroup = 1;
        e->flags.b16 = 0xb;
        e->flags.b20 = e->flags.b16;
        e->flags.b4 = 1;
        e->flags3C &= 0x7f;
        break;
    }
    Obj_SetTile(e, data_020dcb1b[e->param]);
    e->state = e->param + 1;
    e->flags.mode = 1;
    e->hitboxRaw = data_02117b90[e->param];
    e->roomFlags = 0x4000;
    e->animFlags = 0x80;
    e->fixedZ = -1;
    e->flags.b30 = 1;
    e->flags.b14 = e->flags.b30;
}

// rom: 0x0207d794 func_0207d794
extern "C" void Leaf_EnergyBallTick(LeafActor* e)
{
    Obj_Commit(e);
    if (e->hitStatus & 0x80) {
        switch (e->hitStatus & 0x7f) {
        case 1:
            e->flashTimer = 0xf0;
            if (e->bounceCount != 0) {
                if (e->timer == e->attacker->variant) {
                    int r = F_02085608();
                    if (r == e->timer) {
                        r = (u8)(r + 1);
                        if (r == LEAF_REC.playerCount)
                            r = 0;
                    }
                    e->direction = F_02086078(e, En_fxTable[r].actor);
                } else {
                    e->direction = F_02086078(e, En_fxTable[e->timer].actor);
                }
            } else {
                int r = F_02085608();
                if (r == e->timer) {
                    r = (u8)(r + 1);
                    if (r == LEAF_REC.playerCount)
                        r = 0;
                }
                e->direction = F_02086078(e, En_fxTable[r].actor);
            }
            Ent_PlaySfx(0xb4);
            break;
        case 4:
        case 8:
        case 0xc:
            e->flashTimer = 0xf0;
            if (e->bounceCount != 0) {
                if (e->timer == e->attacker->variant) {
                    int r;
                    e->bounceCount = e->bounceCount - 1;
                    r = F_02085608();
                    if (r == e->timer) {
                        r = (u8)(r + 1);
                        if (r == LEAF_REC.playerCount)
                            r = 0;
                    }
                    e->timer = r;
                    e->flags.b16 = e->timer + 7;
                    e->flags.b20 = e->flags.b16;
                    if (e->bounceCount != 0)
                        e->direction = F_02086078(e, En_fxTable[r].actor);
                    else
                        e->direction = F_02086078(e, e->parent);
                }
            } else {
                e->direction = F_02086078(e, e->parent);
            }
            Ent_PlaySfx(0xb4);
            break;
        }
    }
    if (e->bounceCount == 0) {
        e->flags.b16++;
        if (e->flags.b16 > 10)
            e->flags.b16 = 7;
        e->flags.b20 = e->flags.b16;
        if (e->parent->pixelZ > -0x10 && L_02085a88(e, e->parent, 0x10, 0x10)) {
            e->parent->state = 4;
            e->parent->timer = 8;
            e->parent->subTimer = 0;
            e->parent->activeProjFlag = 0;
            Ent_Free(e);
            return;
        }
    }
    A6_Recompute(e);
    if (e->collisionFlags != 0) {
        e->parent->activeProjFlag = 0;
        Ent_Free(e);
    }
    if (--e->subTimer == 0) {
        LeafActor* o;
        e->subTimer = 3;
        o = F_02076858(0x60, 0, 1);
        if (o != 0) {
            o->spriteBank = 0xa0;
            o->tileIndex = 9;
            o->pixelX = e->pixelX;
            o->pixelY = e->pixelY;
            o->flags.b16 = e->flags.b16;
            o->flags.b14 = e->flags.b14;
            o->flags.b30 = e->flags.b30;
            o->flags.b6 = e->flags.b6;
            o->animFlags = e->animFlags;
            o->bits5E.lo = 0;
        }
    }
    if (++e->orbitTicks > 0x21c)
        e->orbitTicks = 0;
}

// rom: 0x0207db04 func_0207db04
extern "C" void Leaf_HomingShotTick(LeafActor* e)
{
    if (e->parent->state == 4) {
        Ent_Free(e);
        return;
    }
    if (e->lifeTimer-- != 0) {
        Obj_Commit(e);
        func_0204fd40(e);
        if (e->subTimer-- != 0)
            return;
        e->direction = F_02086078(e, En_fxTable[e->timer].actor);
        e->subTimer = 0x14;
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207db90 func_0207db90
extern "C" void Leaf_BlastWaveTick(LeafActor* e)
{
    u8 s;
    if (e->parent->state == 4) {
        Ent_Free(e);
        return;
    }
    Obj_Commit(e);
    s = e->tileIndex;
    if (s == 6) {
        if (e->animFrame & 0x80)
            Ent_Free(e);
        return;
    }
    if (e->subTimer-- != 0)
        return;
    if (s == 0xb) {
        e->flags3C |= 0x80;
        e->subTimer = 0x78;
        Obj_SetTile(e, 5);
        Ent_PlaySfx(0xb6);
        return;
    }
    e->flags3C &= 0x7f;
    Obj_SetTile(e, 6);
}

// rom: 0x0207dc3c func_0207dc3c
extern "C" void Leaf_BarrierNodeTick(LeafActor* e)
{
    u8 i;
    u8 k;
    e->subTimer = 0;
    Obj_Commit(e);
    if (L_020856cc(e, 0x2000) != 0) {
        A6_Recompute(e);
        return;
    }
    if (e->health != 0) {
        if (e->parent->state < 4) {
            e->flags3C = 0;
            e->health = 0;
            Obj_SetTile(e, 0xa);
            return;
        }
        for (i = 0; i < LEAF_REC.playerCount; i++) {
            LeafPlayerSlot* t = &En_table[i];
            if (t->active == 0)
                continue;
            if (A6_BoxOverlaps_bool(t->fxActor, e, 0xb, 0xa) == 0)
                continue;
            e->direction = (t->fxActor->facing & 6) << 2;
            e->speed = t->fxActor->speed;
            e->subTimer |= (u8)(1 << (t->fxActor->facing >> 1));
            A6_Recompute(e);
        }
        if (e->subTimer == 0)
            return;
        if ((e->subTimer & 0xa) == 0xa) {
            e->health = 0;
            k = L_02085620(data_020dcb13);
        } else if ((e->subTimer & 5) == 5) {
            e->health = 0;
            k = L_02085620(data_020dcb13);
        } else {
            for (i = 0; i < 4; i++) {
                if ((e->subTimer & (1 << i)) && (e->collisionFlags & data_020dcb28[i])) {
                    e->health = 0;
                    k = L_02085620(data_020dcb10);
                }
            }
        }
        if (e->health != 0)
            return;
        e->flags3C = 0;
        Leaf_SpawnSubItem(e, data_020dcb17[k]);
        Obj_SetTile(e, 0xa);
        Ent_PlaySfx(0xac);
        return;
    }
    if (e->tileIndex == 0xa) {
        if (e->animFrame & 0x80)
            Ent_Free(e);
        return;
    }
    e->flags3C = 0;
    Obj_SetTile(e, 0xa);
    Ent_PlaySfx(0xac);
}

// rom: 0x0207de68 func_0207de68
extern "C" void Leaf_OrbitFollowerTick(LeafActor* e)
{
    LeafActor* p;
    u8 s;
    Obj_Commit(e);
    s = e->subState;
    if (s != 0) {
        if (L_020856cc(e, 0x2000) == 0)
            Ent_Free(e);
        return;
    }
    if (e->subTimer-- != 0) {
        p = e->parent;
        if (e->pixelZ > p->pixelZ)
            e->pixelZ--;
        else if (p->parentPhase == 4 && *(u32*)REGW(0x021348c8, 0x021348a8, 0x02134988) != 0)
            e->subState = s + 1;
        p = e->parent;
        if (e->pixelX == p->pixelX && e->pixelY == p->pixelY + 8) {
            e->direction = func_0204fdfc(e, p, 0, 8);
            func_0204fd40(e);
        }
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207df44 func_0207df44
extern "C" void Leaf_SpawnSubItem(LeafActor* e, int n)
{
    LeafActor* o = func_020769d4(e, n);
    if (o != 0)
        o->param = 1;
}

// rom: 0x0207df5c Cls_020dc918_vf01
extern "C" void Cls_020dc918_vf01(LeafActor* e)
{
    if ((e->hitStatus & 0x80) && (e->hitStatus & 0x7f) <= 7) {
        Ent_Free(e);
        return;
    }
    data_020dcb88[e->state](e);
}

// rom: 0x0207df98 func_0207df98
extern "C" void Leaf_CritterInit(LeafActor* e)
{
    e->state++;
    e->timer = 8;
    e->flagsWord = (e->flagsWord & ~3) | 1;
    e->hitbox = (const void*)data_020dcb74;
    Obj_SetTile(e, 0);
}

// rom: 0x0207dfd8 func_0207dfd8
extern "C" void Leaf_CritterHop(LeafActor* e)
{
    if (--e->timer == 0)
        e->state++;
    Obj_Commit(e);
    if (e->animFrame & 1) {
        e->animFrame = 0;
        e->flags.b16 ^= 1;
    }
    func_0204fd40(e);
    L_0208af0c(e);
}

// rom: 0x0207e04c func_0207e04c
extern "C" void Leaf_CritterWalk(LeafActor* e)
{
    Obj_Commit(e);
    if (e->animFrame & 1) {
        e->animFrame = 0;
        e->flags.b16 ^= 1;
    }
    L_0208b668(e);
    L_0208af0c(e);
    if (e->collisionFlags != 0)
        Ent_Free(e);
}
