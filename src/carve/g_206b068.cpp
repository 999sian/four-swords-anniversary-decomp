// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/carve/g_206b068.cpp (ROM 0x0206B068..0x0206BA80)
// Interactive Stage Objects (EntC / EntD / EntE State Machines)
// Target compiler: Metrowerks CodeWarrior for Nintendo DS (dsi/1.2p1)
// ============================================================================

extern "C" void* state_handlers_020da968[];
extern "C" void* state_handlers_02115d30[];
extern "C" void* state_handlers_02115d58[];
extern "C" void* state_handlers_02115d74[];
extern "C" void* state_handlers_02115d84[];
#include "region.h"
#include "rupee_prop.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef int s32;
typedef int BOOL;

// Bitfield view of the 32-bit OAM / render control word at EntCActor+0x1C
struct EntCCtlBits {
    u32 lo  : 14;
    u32 b   : 2;
    u32 mid : 14;
    u32 a   : 2;
};

// Secondary 2-bit render mode field at EntCActor+0x5E
struct EntCBits5e {
    u8 lo : 2;
    u8 hi : 6;
};

// Room viewport origin in g_0212c648
struct RoomOriginState {
    u8  pad00[0x18];
    u16 originX; // +0x18
    u16 originY; // +0x1A
};

// Actor structure shared by EntC, EntD, and EntE state machines (size >= 0x80 bytes)
struct EntCActor {
    /* 0x00 */ u8  pad00[8];
    /* 0x08 */ u8  category;        // Entity category (1 = player/weapon)
    /* 0x09 */ u8  pad09;
    /* 0x0A */ u8  variant;         // Sub-variant / tile state / player index
    /* 0x0B */ u8  param;           // Spawn parameter / active state flag
    /* 0x0C */ u8  pad0C[8];
    /* 0x14 */ u8  state;           // Primary state-machine index
    /* 0x15 */ u8  subState;        // Secondary state-machine index (func_0206ba64)
    /* 0x16 */ u8  pad16;
    /* 0x17 */ u8  timer;           // Frame countdown / shake timer
    /* 0x18 */ u8  secTimer;        // 60-frame second countdown timer
    /* 0x19 */ u8  pad19;
    /* 0x1A */ u8  animStep;        // Animation step counter
    /* 0x1B */ u8  pad1B;
    /* 0x1C */ union {
        u32         flags;          // Raw 32-bit OAM / collision layer flags
        EntCCtlBits ctl;            // Priority / shape bitfield slices synced from collider
    };
    /* 0x20 */ u8  pad20[8];
    /* 0x28 */ u8  animDelay;       // Frame delay before next animation tick
    /* 0x29 */ u8  animFlags;       // Animation completion bitmask (0x80 = finished)
    /* 0x2A */ u8  pad2A;
    /* 0x2B */ u8  moveDir;         // 32-step movement direction angle
    /* 0x2C */ u8  pad2C[2];
    /* 0x2E */ u8  activeFlag;      // Active interaction flag
    /* 0x2F */ u8  pad2F[3];
    /* 0x32 */ s16 posX;            // World X coordinate (pixels)
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ s16 posY;            // World Y coordinate (pixels)
    /* 0x38 */ u8  pad38[2];
    /* 0x3A */ s16 posZ;            // World Z / height offset (pixels)
    /* 0x3C */ u8  colFlags;        // Collision response flags (0x80 = solid/active)
    /* 0x3D */ u8  hitFlashTimer;   // Hit-flash / invulnerability timer
    /* 0x3E */ u8  recoilDir;       // Recoil direction angle
    /* 0x3F */ u8  hitMask;         // Hitbox interaction mask
    /* 0x40 */ u8  colType;         // Collision preset type
    /* 0x41 */ u8  hitStatus;       // Hit detection status (0x80 = struck this frame)
    /* 0x42 */ u8  pad42[4];
    /* 0x46 */ u8  recoilSpeed;     // Recoil impulse speed
    /* 0x47 */ u8  triggerPlayer;   // 1-based player index that triggered interaction
    /* 0x48 */ u8* hitboxData;      // Pointer to hitbox descriptor table
    /* 0x4C */ EntCActor* collider; // Actor that collided with this entity
    /* 0x50 */ u16 mapLayer;        // Tilemap layer index (0 or 1)
    /* 0x52 */ u8  roomGroup;       // Room switch group index
    /* 0x53 */ u8  pad53;
    /* 0x54 */ EntCActor* parent;   // Owner / parent entity pointer
    /* 0x58 */ EntCActor* child;    // Linked child / spawned companion entity pointer
    /* 0x5C */ s16 hitSfxId;        // Hit sound effect ID
    /* 0x5E */ EntCBits5e flags5e;  // Low 2-bit render mode field
    /* 0x5F */ u8  pad5F;
    /* 0x60 */ u32 homeX;           // Saved initial X position
    /* 0x64 */ u32 homeY;           // Saved initial Y position
    /* 0x68 */ u32 remainingSec;    // Remaining active seconds
    /* 0x6C */ union {
        u32        elapsedTicks;    // Elapsed active frame counter
        EntCActor* linkedObj;       // Linked object pointer on player slot entry
    };
    /* 0x70 */ u8  pad70[8];
    /* 0x78 */ u8  spawnChain;      // Burst spawn chain counter
    /* 0x79 */ u8  pad79;
    /* 0x7A */ u8  bonusSpawns;     // Number of bonus chain extensions triggered
    /* 0x7B */ u8  pad7B;
    /* 0x7C */ union {
        u32 slotMask;               // Bitmask for room switch slot (`g_entSlots[variant & 0x1F]`)
        struct {
            u16 tileCellIndex;      // 64x64 tilemap cell index
            u16 burstTimer;         // Countdown timer between burst spawns
        };
    };
};

// Per-player 0x94-byte slot entry in En_fxTable
struct PlayerSlot {
    EntCActor* actor;
    u8         pad04[0x90];
};

enum EntCConstants {
    ENTC_PLAYER_STRIDE  = 0x94,   // Byte stride of per-player state tables
    ENTC_SHAKE_FRAMES   = 30,     // Shake duration after being struck
    ENTC_TICKS_PER_SEC  = 60,     // Frame reload for 1-second countdown
    ENTC_TILE_CLEAR     = 0x4000, // Cleared tile value written to map layer
    ENTC_TILE_TRIGGER   = 0x4008, // Triggered tile value checked on map layer
};

typedef void (*StateHandler)(void*);

// Descriptive aliases mapped to exact ROM symbol names
#define EntC_Dispatch        func_0206b068
#define EntC_DispatchSpawner func_0206b34c
#define EntD_Dispatch        func_0206b5b8
#define EntD_TickCollect     func_0206b730
#define EntE_Dispatch        func_0206b7d4
#define EntE_DispatchSub     func_0206ba64
#define Actor_IsValidLink    func_0202a728
#define Player_ApplyEffect   func_02025d9c
#define Ent_PlaceRelative    func_02050390
#define EntE_ActivateSwitch  func_02085fd0

extern "C" void EntC_Dispatch(void* self);
extern "C" void EntC_Enter(EntCActor* this_);
extern "C" void EntC_Tick(EntCActor* this_);
extern "C" void EntC_DispatchSpawner(void* self);
extern "C" void EntC_Enter2(EntCActor* this_);
extern "C" void EntC_Check(EntCActor* this_);
extern "C" void EntC_Tick2(EntCActor* this_);
extern "C" void EntC_Spawn(EntCActor* this_);

extern RoomOriginState g_0212c648;
extern u8 En_dirtyByte[];
extern u8 En_slotA[];
extern u8 data_0212cebb[];
extern "C" u8 data_02115d28[];
extern const s8 data_02115d44[];
extern "C" u8 data_02115d4c[];
extern s8 data_020da958[];
extern s8 data_020da960[];
extern u8 data_020da9cc[];
extern u16 g_entTick[];
extern "C" void EntD_Dispatch(void* self);
extern "C" void EntD_Enter(EntCActor* this_);
extern "C" void EntD_Tick(EntCActor* this_);
extern "C" void EntD_TickCollect(EntCActor* this_);
extern "C" void EntD_Sync(EntCActor* this_);
extern "C" void EntE_Dispatch(void* self);
extern "C" void EntE_Load(EntCActor* this_);
extern "C" void EntE_Tick(EntCActor* this_);
extern "C" void EntE_DispatchSub(void* self);

extern "C" void Actor_IsValidLink(...);
extern "C" void GetGlobalContext(...);
extern "C" void L_02085fd0(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" u32 MapTileAt2(u16 a, u16 b);
extern "C" void L_02089524(...);
extern "C" EntCActor* F_02076858(u32 a, u32 b, u32 c);
extern "C" void A6_TileStore16(u32 v, u16 a, u16 b);
extern "C" void Obj_Commit(EntCActor* e);
extern "C" void Player_ApplyEffect(EntCActor* p, u32 v);
extern "C" void L_02085fac(...);
extern "C" void Obj_SetTile(EntCActor* e, u32 t);
extern "C" void Ent_PlaySfx(u32 s);
extern "C" void Ent_PlaceRelative(EntCActor* e, EntCActor* n, s32 x, s32 y);
extern "C" void Msg_AddHp(u8 who, u32 n);
extern "C" void Ent_Free(EntCActor* e);
extern "C" void Ent_RecalcBox(EntCActor* p, EntCActor* e);
extern "C" u32 Rand32(void);

// rom: 0x206b068 func_0206b068
#define EXTERN_C_DECL extern "C"

// Dispatches the primary state handler for EntC interactive objects.
extern "C" void EntC_Dispatch(void* self)
{
    EntCActor* this_ = (EntCActor*)self;
    ((StateHandler*)state_handlers_02115d30)[this_->state](self);
}

// rom: 0x206b084 EntC_Enter
// Initializes the EntC interactive prop hitbox, home coordinates, and duration.
extern "C" void EntC_Enter(EntCActor* this_)
{
    this_->state++;
    this_->flags = (this_->flags & ~3u) | 1;
    this_->activeFlag = 0;
    this_->hitboxData = data_02115d28;
    this_->colType = 0x38;
    this_->hitMask = 0x1f;
    this_->colFlags = 0xc9;
    this_->hitSfxId = 0x55;
    this_->recoilSpeed = -0x10 - (Rand32() & 7);
    this_->homeX = this_->posX;
    this_->homeY = this_->posY;
    this_->remainingSec = this_->param * 5 + 10;
    this_->param = 0;
    Obj_SetTile(this_, this_->variant);
}

// rom: 0x206b124 EntC_Tick
extern "C" u16 data_0212c584[];
extern "C" u8 data_0212cebf[];
extern "C" s8 data_02115d38[];
extern "C" u8 data_0212c4f4[];

// Every hit shakes the object, knocks the attacker back and, while it's full, drops a rupee: worth more the
// longer it has been since the first hit. Its time counts down from that hit on, and then it's empty.
extern "C" void EntC_Tick(EntCActor* self)
{
    if (self->hitStatus & HIT_STATUS_HIT) {
        EntCActor* hitter;
        GetGlobalContext();
        // outside a wireless game, a player who is reading a message doesn't count
        if (((s32 (*)(void))_Z11Game_IsBusyv)() != 0 || (hitter = self->collider)->category != ENT_KIND_PLAYER
            || !(gPlayerStatus[hitter->variant] & PLAYER_READING) || data_0212cebf[hitter->variant * ENTC_PLAYER_STRIDE] != 0) {
            self->timer = ENTC_SHAKE_FRAMES;
            EntCActor* attacker = self->collider;
            attacker->recoilDir = (attacker->recoilDir + gRecoilDirOffsets[Rand32() & 7]) & MOVE_DIR_MASK;
            self->recoilSpeed = -16 - (Rand32() & 7);
            self->hitFlashTimer = RUPEE_PROP_FLASH;
            if (!(gPlayerStatus[self->collider->variant] & PLAYER_READING) && self->variant == RUPEE_PROP_FULL
                && gPrimaryEntCount[0] < RUPEE_PROP_MAX_ENTITIES) {
                u32 ticks = self->elapsedTicks;
                s32 item;
                self->param = 1;    // starts its time
                if (ticks < RUPEE_PROP_5_TICKS)
                    item = ITEM_RUPEE_1;
                else if (ticks < RUPEE_PROP_20_TICKS)
                    item = ITEM_RUPEE_5;
                else {
                    item = ITEM_RUPEE_20;
                    if (ticks >= RUPEE_PROP_100_TICKS)
                        item = ITEM_RUPEE_100;
                }
                EntCActor* rupee = Actor_SpawnObject(OBJECT_PICKUP, (u8)item, 1);
                if (rupee) {
                    Ent_CopyPosition(self, rupee);
                    rupee->moveDir = (Rand32() & MOVE_DIR_MASK) | MOVE_DIR_LAUNCH;
                }
            }
            Ent_PlaySfx(SFX_RUPEE_PROP_HIT);
        }
    }
    if (self->variant == RUPEE_PROP_FULL && self->param != 0) {
        if (--self->secTimer == 0) {
            self->secTimer = ENTC_TICKS_PER_SEC;
            self->remainingSec--;
        }
        self->elapsedTicks++;
        if (self->remainingSec == 0) {
            self->variant = RUPEE_PROP_EMPTY;
            Obj_SetTile(self, RUPEE_PROP_EMPTY);
        }
    }
    if (self->timer) {
        self->timer--;
        if (g_entTick[0] & 3)
            return;
        self->posX = self->homeX + (Rand32() & 3) - 2;
        self->posY = self->homeY + (Rand32() & 3) - 2;
    } else {
        self->posX = self->homeX;
        self->posY = self->homeY;
    }
}

// rom: 0x206b34c func_0206b34c
// Dispatches the state handler for the tile-triggered spawner variant of EntC.
extern "C" void EntC_DispatchSpawner(void* self)
{
    EntCActor* this_ = (EntCActor*)self;
    ((StateHandler*)state_handlers_020da968)[this_->state](self);
}

// rom: 0x206b368 EntC_Enter2
// Snaps the spawner to the 16x16 tile grid and clears its map trigger cell.
extern "C" void EntC_Enter2(EntCActor* this_)
{
    this_->state = 1;
    this_->flags = (this_->flags & ~3u) | 1;
    this_->flags5e.lo = 0;
    this_->posX = (this_->posX & 0x3f0) + 8;
    this_->posY = (this_->posY & 0x3f0) + 8;
    this_->tileCellIndex = (((this_->posY - g_0212c648.originY) >> 4) * 64) | ((this_->posX - g_0212c648.originX) >> 4);
    A6_TileStore16(ENTC_TILE_CLEAR, this_->tileCellIndex, this_->mapLayer);
    Obj_SetTile(this_, this_->variant);
}

// rom: 0x206b404 EntC_Check
// Polls the map tile cell for the 0x4008 trigger value to start a spawn burst.
extern "C" void EntC_Check(EntCActor* this_)
{
    if (MapTileAt2(this_->tileCellIndex, this_->mapLayer) != ENTC_TILE_TRIGGER)
        return;
    A6_TileStore16(ENTC_TILE_CLEAR, this_->tileCellIndex, this_->mapLayer);
    this_->state = 2;
    this_->spawnChain = 0;
    this_->bonusSpawns = 0;
    this_->burstTimer = 0x3c;
    Ent_PlaySfx(0x98);
}

// rom: 0x206b460 EntC_Tick2
// Drives the periodic item spawn burst and chain extensions.
extern "C" void EntC_Tick2(EntCActor* this_)
{
    u8 n;
    if (this_->burstTimer != 0) {
        this_->burstTimer -= 1;
        if ((this_->burstTimer & 7) == 0)
            EntC_Spawn(this_);
        Obj_Commit(this_);
        return;
    }
    n = this_->spawnChain;
    if (n > 0) {
        this_->spawnChain = n - 1;
        this_->burstTimer = 0x20;
        return;
    }
    if (n != 0) {
        this_->spawnChain = 4;
        this_->burstTimer = 0x20;
        return;
    }
    this_->state = 1;
    Obj_SetTile(this_, this_->variant);
}

// rom: 0x206b4dc EntC_Spawn
// Spawns one random drop from the burst table and launches it outward.
extern "C" void EntC_Spawn(EntCActor* this_)
{
    u8 v;
    EntCActor* n;
    if (this_->spawnChain != 0)
        v = data_020da9cc[Rand32() & 0xf];
    else
        v = data_020da9cc[Rand32() & 0x1f];
    if (v == 0xff) {
        if (this_->bonusSpawns >= 3)
            return;
        this_->bonusSpawns++;
        this_->spawnChain = (this_->spawnChain << 1) | 1;
        return;
    }
    n = F_02076858(0, v, 1);
    if (n == 0)
        return;
    Ent_PlaceRelative(this_, n, data_020da958[this_->variant * 2] << 16,
                      data_020da958[this_->variant * 2 + 1] << 16);
    n->moveDir = ((data_020da960[Rand32() & 7] + ((this_->variant ^ 2) << 3)) & 0x1f) | 0x80;
}

// rom: 0x206b5b8 func_0206b5b8
// Dispatches the state handler for the EntD collectible heart/item entity.
extern "C" void EntD_Dispatch(void* self)
{
    EntCActor* this_ = (EntCActor*)self;
    ((StateHandler*)state_handlers_02115d58)[this_->state](self);
}

// rom: 0x206b5d4 EntD_Enter
// Initializes the floating EntD collectible hitbox and vertical bobbing offset.
extern "C" void EntD_Enter(EntCActor* this_)
{
    this_->state++;
    this_->activeFlag = 1;
    this_->flags = (((this_->flags & ~3u) | 1) & ~0x30u) | 0x10;
    this_->hitboxData = data_02115d4c;
    this_->colType = 0x38;
    this_->hitMask = 0x1f;
    this_->colFlags = 0xd9;
    this_->hitSfxId = 0x55;
    this_->posY -= 4;
    this_->posZ = -4;
}

// rom: 0x206b648 EntD_Tick
// const on data_02115d44 lets the table load move above the +0x17 store, as in the ROM.
extern "C" void EntD_Tick(EntCActor* this_)
{
    if ((g_entTick[0] & 7) == 0) {
        this_->timer++;
        this_->posZ = data_02115d44[this_->timer & 7] - 8;
    }
    if ((this_->hitStatus & 0x80) == 0)
        return;
    En_dirtyByte[this_->collider->variant * ENTC_PLAYER_STRIDE] = 8;
    En_slotA[this_->collider->variant * ENTC_PLAYER_STRIDE] = 1;
    data_0212cebb[this_->collider->variant * ENTC_PLAYER_STRIDE] &= 0x7f;
    this_->timer = 0x3c;
    this_->state++;
    EntD_Sync(this_);
    this_->activeFlag = 0;
    this_->colFlags &= 0x7f;
    Msg_AddHp(this_->collider->variant, 1);
}

// rom: 0x206b730 func_0206b730
// Holds the collected item above the player for 60 frames before freeing it.
extern "C" void EntD_TickCollect(EntCActor* this_)
{
    EntD_Sync(this_);
    if (--this_->timer != 0)
        return;
    Player_ApplyEffect(this_->collider, 0xa0);
    Ent_Free(this_);
}

// rom: 0x206b768 EntD_Sync
// Synchronizes position and render priority with the collecting player actor.
extern "C" void EntD_Sync(EntCActor* this_)
{
    Ent_RecalcBox(this_->collider, this_);
    this_->ctl.a = this_->collider->ctl.a;
    this_->ctl.b = this_->collider->ctl.b;
    this_->flags5e.lo = 3;
    this_->posZ -= 0x10;
}

// rom: 0x206b7d4 func_0206b7d4
// Dispatches the state handler for the EntE pedestal/switch entity.
extern "C" void EntE_Dispatch(void* self)
{
    EntCActor* this_ = (EntCActor*)self;
    ((StateHandler*)state_handlers_02115d74)[this_->state](self);
}

extern "C" EntCActor* data_02134920;
extern "C" u32 data_02134954[];
extern "C" const u32 g_entSlots[];
extern "C" u8 data_02115d6a[];

// rom: 0x206b7f0 EntE_Load
// Initializes the EntE switch or spawns its linked 0x38 companion object.
extern "C" void EntE_Load(EntCActor* this_)
{
    if (this_->variant & 0x80) {
        EntCActor* n = F_02076858(0x38, 0, 1);
        if (n != 0) {
            Ent_RecalcBox(this_, n);
            data_02134920 = n;
            this_->child = n;
            n->parent = this_;
        } else {
            Ent_Free(this_);
            return;
        }
        data_02134954[this_->roomGroup] |= g_entSlots[this_->variant & 0x1f];
    } else if (this_->param == 0) {
        L_02085fac(this_);
    }
    this_->slotMask = g_entSlots[this_->variant & 0x1f];
    this_->variant = this_->param != 0;
    if (this_->variant == 0) {
        this_->hitboxData = data_02115d6a;
    } else {
        this_->flags = (this_->flags & ~3u) | 1;
        this_->timer = 0xf;
        this_->animStep = 0;
        Obj_SetTile(this_, 1);
    }
    this_->state++;
}

// rom: 0x206b900 EntE_Tick
extern "C" PlayerSlot En_fxTable[];
extern "C" void EntE_ActivateSwitch(EntCActor* e);

// Updates the room switch bitmask and links the carried companion object when placed.
extern "C" void EntE_Tick(EntCActor* this_)
{
    if (this_->variant == 0) {
        if (data_02134920 != 0 && this_->child == data_02134920) {
            data_02134954[this_->roomGroup] |= this_->slotMask;
            return;
        }
        data_02134954[this_->roomGroup] &= ~this_->slotMask;
        if (this_->triggerPlayer == 0)
            return;
        EntCActor* p = En_fxTable[this_->triggerPlayer - 1].actor;
        if (((s32 (*)(EntCActor*))Actor_IsValidLink)(p->linkedObj) && p->linkedObj->child == data_02134920) {
            data_02134920->state = 3;
            data_02134920->timer = 2;
            this_->child = data_02134920;
            data_02134920->parent = this_;
            EntE_ActivateSwitch(this_);
        }
        data_0212cebb[(this_->triggerPlayer - 1) * ENTC_PLAYER_STRIDE] &= 0x7f;
        this_->triggerPlayer = 0;
        return;
    }
    if (this_->timer)
        this_->timer--;
    else
        L_02089524(this_);
    Obj_Commit(this_);
    if (!(this_->animFlags & 0x80))
        return;
    Obj_SetTile(this_, 1);
    this_->animDelay = (Rand32() & 0xf0) + 1;
}

// rom: 0x206ba64 func_0206ba64
// Dispatches the secondary sub-state handler for EntE.
extern "C" void EntE_DispatchSub(void* self)
{
    EntCActor* this_ = (EntCActor*)self;
    ((StateHandler*)state_handlers_02115d84)[this_->subState](self);
}
