// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/carve/g_0203a21c.cpp (ROM 0x0203A21C..0x0203A8FC)
// Leever / Paired Latching Enemy ("Ent3a") State Handlers
// Target compiler: Metrowerks CodeWarrior for Nintendo DS (dsi/1.2p1)
// ============================================================================

extern "C" void* state_handlers_020d1e2c[];

#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

// 32-bit OAM / render attribute bitfield at Ent3aActor+0x1C
struct EntFlags3a {
    u32 mode : 2; // +0x1C [1:0]   OAM render mode
    u32 b2   : 2; // +0x1C [3:2]   OAM mode extension
    u32 b4   : 2; // +0x1C [5:4]   Mosaic / blend flags
    u32 b6   : 2; // +0x1C [7:6]   Graphics bank high bits
    u32 b8   : 6; // +0x1C [13:8]  Affine / flip flags
    u32 b14  : 2; // +0x1C [15:14] BG/OBJ priority
    u32 b16  : 4; // +0x1C [19:16] Active 16-color palette bank
    u32 b20  : 4; // +0x1C [23:20] Base 16-color palette bank
    u32 b24  : 6; // +0x1C [29:24] Reserved attribute bits
    u32 b30  : 2; // +0x1C [31:30] OAM shape / layer order
};

// 3-byte local stack palette table copied by value in Ent3a_Init
struct Ent3aT3 {
    u8 v[3];
};

// Ent3aActor (size 0x80 bytes): paired enemy entity with child shadow/body and player latch state
typedef struct Ent3aActor Ent3aActor;
struct Ent3aActor {
    /* 0x00 */ u8          pad00[8];
    /* 0x08 */ u8          kind;           // Entity class ID (1 = player, 8 = player fx)
    /* 0x09 */ u8          pad09;
    /* 0x0A */ u8          variant;        // Subtype / player slot index
    /* 0x0B */ u8          subKind;        // Child role selector (1 = paired overlay)
    /* 0x0C */ u8          pad0C[8];
    /* 0x14 */ u8          state;          // Primary state-machine phase index
    /* 0x15 */ u8          pad15[2];
    /* 0x17 */ u8          timer;          // Primary frame countdown timer
    /* 0x18 */ u8          subTimer;       // Escape button-mash counter / cooldown timer
    /* 0x19 */ u8          pad19[2];
    /* 0x1B */ u8          spriteBank;     // Sprite graphics bank ID
    /* 0x1C */ EntFlags3a  flags;          // 32-bit OAM / render attribute bitfields
    /* 0x20 */ u8          animFlags;      // Animation control flags
    /* 0x21 */ u8          pad21[7];
    /* 0x28 */ u8          animSpeed;      // Randomized animation delay
    /* 0x29 */ u8          animFrame;      // Animation frame & completion flags (0x80 = finished)
    /* 0x2A */ u8          facing;         // Cardinal facing direction (0..3)
    /* 0x2B */ u8          direction;      // 32-step movement angle
    /* 0x2C */ u8          pad2C[2];
    /* 0x2E */ u8          hitGroup;       // Collision group / hurtbox state
    /* 0x2F */ u8          pad2F[3];
    /* 0x32 */ s16         pixelX;         // World X coordinate (pixels)
    /* 0x34 */ u8          pad34[2];
    /* 0x36 */ s16         pixelY;         // World Y coordinate (pixels)
    /* 0x38 */ u8          pad38[2];
    /* 0x3A */ s16         pixelZ;         // Height / Z offset (pixels)
    /* 0x3C */ u8          flags3C;        // Entity collision / visibility mask (0x80 = active)
    /* 0x3D */ u8          pad3D[2];
    /* 0x3F */ u8          hitReaction;    // Incoming hit reaction code (0x14 = knocked off)
    /* 0x40 */ u8          pad40[5];
    /* 0x45 */ u8          health;         // Current HP
    /* 0x46 */ u8          pad46[2];
    /* 0x48 */ const void* hitbox;         // Active hitbox descriptor pointer
    /* 0x4C */ Ent3aActor* attacker;       // Colliding / attacking actor pointer
    /* 0x50 */ u8          pad50[4];
    /* 0x54 */ Ent3aActor* partner;        // Paired child/parent entity pointer
    /* 0x58 */ Ent3aActor* target;         // Latched or pursued player entity pointer
    /* 0x5C */ u16         stateFlags;     // Per-target latch state flags
    /* 0x5E */ u8          pad5E[0x1A];
    /* 0x78 */ u8          savedHitGroup;  // Target's original hitGroup saved during latch
    /* 0x79 */ u8          pad79[3];
    /* 0x7C */ u8          shakeTimer;     // Damage interval timer while latched (45 frames)
    /* 0x7D */ u8          savedPalette;   // Original 4-bit palette index before spawn override
    /* 0x7E */ u16         savedAnimFlags; // Packed animFlags | (flags.b6 << 8)
};

// 0x94-byte stride per-player slot views into En_table (0x0212CEB0..0x0212CEE8)
struct PlayerFxSlot3a {
    Ent3aActor* actor;
    u8          pad04[0x90];
};

struct PlayerFlagSlot3a {
    u16 flags;
    u8  pad02[0x92];
};

struct PlayerStatusSlot3a {
    u8 status;
    u8 pad01[0x93];
};

// Stage configuration block at data_0212c7c8
struct StageConfig3a {
    u8 pad00[0x8E];
    u8 areaTheme; // +0x8E: stage theme (2 = alternate palette table)
};

// Wireless manager singleton header
struct WmManager3a {
    u8 activePlayer; // +0x00: local player slot index
};

enum Ent3aConstants {
    ENT3A_REACTION_DETACH = 0x14, // Hit reaction that detaches/destroys the enemy
    ENT3A_REACTION_FALL   = 0x13, // Transitioned reaction code when detaching
    ENT3A_LATCH_DURATION  = 0x2D, // 45-frame interval between latched HP drain ticks
    ENT3A_ESCAPE_MASH_MAX = 0x37, // Input mash threshold to shake off the latched enemy
    ENT3A_SFX_LATCH_DRAIN = 0x95, // Sound effect played when draining latched player HP
};

typedef void (*Ent3aFn)(Ent3aActor*);

extern "C" PlayerFxSlot3a En_fxTable[];
extern "C" PlayerFlagSlot3a En_flags[];
extern "C" StageConfig3a data_0212c7c8;
extern "C" PlayerStatusSlot3a data_0212ceca[];
extern "C" Ent3aFn const data_020d1da4[];
extern "C" u16 data_020d1db4[];
extern "C" u16 data_020d1dac[];
extern "C" u8 data_020d1d90[];
extern "C" struct Ent3aT3 data_020d1d8c;
extern "C" u8 data_020d1d9b[];
extern "C" u16 g_edgeNew[];
extern "C" s8 data_020d1d96[];
extern "C" const s8 data_020d1d93[];
extern "C" u32 data_0212c7d4[];

// Descriptive symbol aliases mapped to exact ROM symbol names
#define Ent3a_DispatchMain     func_0203a21c
#define Ent3a_HandleHitAndTarget func_0203a238
#define Ent3a_StepFree         func_0203a430
#define Ent3a_DispatchChild    func_0203a43c
#define Ent3a_Init             func_0203a4b0
#define Ent3a_StateIdle        func_0203a608
#define Ent3a_StatePreChase    func_0203a64c
#define Ent3a_StateChase       func_0203a6dc
#define Ent3a_StateLatched     func_0203a75c
#define Ent3a_StateCooldown    func_0203a8bc

#define Ent3a_SpawnChildActor  func_0204bd80
#define Ent3a_SyncPosition     func_02050390
#define Ent3a_TickCommon       func_0203aa40
#define Ent3a_ApplyLatchFreeze func_0208919c

extern "C" void* GetGlobalContext(void);
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" void Ent_CommitDir(Ent3aActor*);
extern "C" WmManager3a* WmManager_instance(void);
extern "C" Ent3aActor* Layout_FindNext(void);
extern "C" void _Z18Ent_push_anim_pairP5S4Ent(Ent3aActor*);
extern "C" void Ent3a_SyncPosition(Ent3aActor*, Ent3aActor*, int, int);
extern "C" void _Z14Ent_room_setupP5S4Ent(Ent3aActor*);
extern "C" Ent3aActor* Ent3a_SpawnChildActor(int);
extern "C" void Msg_ShakeHp(Ent3aActor*, int);
extern "C" u8 Ent_InheritDir(Ent3aActor*, Ent3aActor*);
extern "C" void Ent3a_TickCommon(Ent3aActor*);
extern "C" void a5_sound(int);
extern "C" void Obj_SetTile(Ent3aActor*, int);
extern "C" u32 Rand32(void);
extern "C" int L_02084fd0(Ent3aActor*, Ent3aActor*);
extern "C" void L_020847a0(Ent3aActor*);
extern "C" void Ent3a_ApplyLatchFreeze(Ent3aActor*);
extern "C" void Thumb_02084788(Ent3aActor*);
#pragma cplusplus off

// rom: 0x203a21c func_0203a21c
// Primary state-table dispatcher for the parent entity.
void Ent3a_DispatchMain(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_020d1e2c)[((Ent3aActor*)self)->state](self);
}

// rom: 0x203a238 func_0203a238
// Resolves hit reactions, detachment, and target player selection/latching.
void Ent3a_HandleHitAndTarget(Ent3aActor* self)
{
    Ent3aActor* t;
    u16 v;

    if (self->hitReaction == ENT3A_REACTION_DETACH) {
        self->hitReaction = ENT3A_REACTION_FALL;
        self->hitbox = data_020d1db4;
        self->flags3C &= 0x7f;
        self->animFlags = self->savedAnimFlags;
        self->flags.b20 = self->savedPalette;
        self->flags.b16 = self->flags.b20;
        self->flags.b6 = (self->savedAnimFlags & 0xff00) >> 8;
        self->spriteBank = 0x2c;
        self->state++;
        Obj_SetTile(self, 2);
        self->partner->flags.mode = 1;
        Obj_SetTile(self->partner, 5);
        Ent_CommitDir(self);
        t = self->attacker;
        if (t->kind == 8 || t->kind == 1)
            self->target = En_fxTable[t->variant].actor;
        else
            self->target = Layout_FindNext();
        return;
    }
    if (self->state == 4)
        _Z14Ent_room_setupP5S4Ent(self);
    t = self->attacker;
    if (t->kind == 1) {
        if ((En_flags[t->variant].flags & 2) == 0) {
            if (self->state == 2) {
                Obj_SetTile(self, 0);
                Obj_SetTile(self->partner, 3);
            }
            self->target = self->attacker;
            self->target->flags3C &= 0x7f;
            self->savedHitGroup = self->target->hitGroup;
            v = data_020d1dac[self->target->variant];
            self->state = 4;
            self->subTimer = 0;
            self->stateFlags = v;
            self->shakeTimer = ENT3A_LATCH_DURATION;
        } else {
            self->target = Layout_FindNext();
        }
    } else if (t->kind == 8) {
        self->target = En_fxTable[t->variant].actor;
    } else {
        self->target = Layout_FindNext();
    }
    self->direction = Ent_InheritDir(self, self->target);
}

// rom: 0x203a430 func_0203a430
// Forwards free-fall / detached cleanup to the shared Thumb helper.
void Ent3a_StepFree(Ent3aActor* e)
{
    Thumb_02084788(e);
}

// rom: 0x203a43c func_0203a43c
// Synchronizes the paired child overlay to the parent's coordinates and dispatches its state.
void Ent3a_DispatchChild(Ent3aActor* e)
{
    Ent3aActor* p = e->partner;
    e->pixelX = p->pixelX;
    e->pixelY = p->pixelY + 1;
    e->pixelZ = p->pixelZ - 1;
    e->flags.b30 = p->flags.b30;
    e->flags.b14 = p->flags.b14;
    data_020d1da4[e->state](e);
}

// rom: 0x203a4b0 func_0203a4b0
// State 0: spawns the paired child entity, selects stage palette, and enters idle state.
void Ent3a_Init(Ent3aActor* e)
{
    Ent3aActor* c = Ent3a_SpawnChildActor(9);
    u8 k;
    if (c == 0)
        return;
    e->partner = c;
    c->partner = e;
    c->variant = e->variant;
    c->subKind = 1;
    k = e->variant;
    {
        u8 old = e->flags.b16;
        e->flags.b20 = data_020d1d90[k];
        e->savedPalette = old;
        e->flags.b16 = e->flags.b20;
    }
    if (data_0212c7c8.areaTheme == 2) {
        struct Ent3aT3 t = data_020d1d8c;
        e->flags.b20 = t.v[k];
        e->flags.b16 = e->flags.b20;
    }
    e->flags.mode = 1;
    e->hitGroup = 2;
    e->flags3C |= 0x80;
    e->hitbox = data_020d1d9b;
    e->savedAnimFlags = e->animFlags | (e->flags.b6 << 8);
    e->animFlags = 0x28;
    e->flags.b6 = 3;
    e->state++;
    e->timer = 0x78;
    Obj_SetTile(e, 0);
}

// rom: 0x203a608 func_0203a608
// State 1: idles with randomized animation speed until the current cycle finishes.
void Ent3a_StateIdle(Ent3aActor* e)
{
    Ent3a_TickCommon(e);
    if (!(e->animFrame & 0x80))
        return;
    Obj_SetTile(e, 0);
    Obj_SetTile(e->partner, 3);
    e->animSpeed = (Rand32() & 0xf0) + 1;
}

// rom: 0x203a64c func_0203a64c
// State 2: prepares to chase the target player, orienting both parent and child sprites.
void Ent3a_StatePreChase(Ent3aActor* e)
{
    Ent3a_TickCommon(e);
    if (e->animFrame & 0x80) {
        int d;
        e->state++;
        e->timer = 8;
        e->facing = 0;
        d = L_02084fd0(e, e->target);
        e->direction = d;
        e->facing = (d & 0xff) >> 4;
        Obj_SetTile(e, e->facing);
        Obj_SetTile(e->partner, (u8)(e->facing + 3));
        return;
    }
    if (e->animFrame == 1) {
        e->animFrame = 0;
        e->flags3C |= 0x80;
    }
}

// rom: 0x203a6dc func_0203a6dc
// State 3: actively pursues the target player, updating direction every 8 frames.
void Ent3a_StateChase(Ent3aActor* e)
{
    if (--e->timer == 0) {
        e->timer = 8;
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0)
            e->target = En_fxTable[WmManager_instance()->activePlayer].actor;
        e->direction = L_02084fd0(e, e->target);
        _Z18Ent_push_anim_pairP5S4Ent(e);
    }
    L_020847a0(e);
    Ent3a_TickCommon(e);
}

// rom: 0x203a75c func_0203a75c
// State 4: latched onto a player; immobilizes target and drains HP periodically until shaken off.
void Ent3a_StateLatched(Ent3aActor* e)
{
    u32 fl;
    Ent3aActor* p;
    void* ctx;
    Ent3a_TickCommon(e);
    Ent3a_TickCommon(e);
    if (g_edgeNew[e->target->variant] != 0)
        e->subTimer++;
    ctx = GetGlobalContext();
    p = e->target;
    fl = data_0212c7d4[p->variant];
    if (_Z11Game_IsBusyv(ctx) == 0 && fl == 0) {
        u8 k = e->target->variant ^ 1;
        if (data_0212c7d4[k] != 0) {
            fl = data_0212c7d4[k];
            p = En_fxTable[k].actor;
        }
    }
    if (e->subTimer > ENT3A_ESCAPE_MASH_MAX || fl == 0 || e->target->health == 0) {
        _Z14Ent_room_setupP5S4Ent(e);
        return;
    }
    Ent3a_ApplyLatchFreeze(e->target);
    data_0212ceca[e->target->variant].status |= 0x80;
    Ent3a_SyncPosition(e, e->target, 0, 1);
    e->target->pixelZ = data_020d1d96[e->animFrame & 7];
    e->target->hitGroup = 0;
    if (--e->shakeTimer != 0)
        return;
    e->shakeTimer = ENT3A_LATCH_DURATION;
    Msg_ShakeHp(p, data_020d1d93[e->variant]);
    a5_sound(ENT3A_SFX_LATCH_DRAIN);
}

// rom: 0x203a8bc func_0203a8bc
// State 5: post-detach cooldown before returning two states earlier.
void Ent3a_StateCooldown(Ent3aActor* e)
{
    if (--e->subTimer == 0) {
        u8 s = e->state;
        e->timer = 1;
        e->state = s - 2;
    }
    Ent3a_TickCommon(e);
}
