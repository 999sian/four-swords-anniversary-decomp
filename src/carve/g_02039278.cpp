extern "C" void* state_handlers_020d1b84[];
extern "C" void* state_handlers_020d1c7c[];

#include "../region.h"

extern "C" int func_02045a8c(...);
extern "C" int Rand32(...);
extern "C" int L_020856cc(...);
extern "C" int Ent_IsBusy(...);
extern "C" int Ent_GetExitState(...);
extern "C" void Obj_SetTile(...);
extern "C" void Obj_Commit(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void Ent_BeginExit(...);
extern "C" void F_02084700(...);
extern "C" void L_0208ae30(...);
extern "C" void L_020847f8(...);
extern "C" void L_020849f4(...);
extern "C" void L_02084a7c(...);

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct ShakeEnemyActor {
    /* 0x00 */ u8  pad00[0x0C];
    /* 0x0C */ u32 moveSpeed;     // +0x0C: movement speed (0x80)
    /* 0x10 */ u8  pad10[4];
    /* 0x14 */ u8  state;         // +0x14: primary state machine index
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;         // +0x17: primary countdown timer
    /* 0x18 */ u8  subTimer;      // +0x18: secondary timer (0x10)
    /* 0x19 */ u8  pad19[3];
    /* 0x1C */ u32 oamFlags;      // +0x1C: 32-bit OAM mode/priority/shape flags
    /* 0x20 */ u8  pad20[9];
    /* 0x29 */ u8  animPhase;     // +0x29: animation status/frame (bit 7 = finished)
    /* 0x2A */ u8  tileIndex;     // +0x2A: current sprite tile index
    /* 0x2B */ u8  direction;     // +0x2B: randomized 5-bit direction
    /* 0x2C */ u8  pad2C[2];
    /* 0x2E */ u8  animCounter;   // +0x2E: animation tick counter
    /* 0x2F */ u8  pad2F[3];
    /* 0x32 */ s16 pixelX;        // +0x32: world X coordinate
    /* 0x34 */ u8  pad34[6];
    /* 0x3A */ s16 offsetZ;       // +0x3A: vertical Z offset from LUT
    /* 0x3C */ u8  statusFlags;   // +0x3C: |= 0x80 while emerging
    /* 0x3D */ u8  pad3D[2];
    /* 0x3F */ u8  hitboxType;    // +0x3F: collision hitbox preset (0x44, 6)
    /* 0x40 */ u8  pad40[3];
    /* 0x43 */ u8  invulnTimer;   // +0x43: cleared on emerge start
    /* 0x44 */ u8  pad44;
    /* 0x45 */ u8  health;        // +0x45: restored from baseHealth (+0x7D)
    /* 0x46 */ u8  pad46[2];
    /* 0x48 */ void* animTablePtr; // +0x48: pointer to regional animation table
    /* 0x4C */ u8  pad4C[0x2C];
    /* 0x78 */ u8  emergeSubState;// +0x78: emerge sub-state (0 = wait, 1 = shake, 2 = pop)
    /* 0x79 */ u8  pad79[4];
    /* 0x7D */ u8  baseHealth;    // +0x7D: saved health value
    /* 0x7E */ u16 shakeTimer;    // +0x7E: 480-frame shake countdown (0x1E0)
} ShakeEnemyActor;

typedef struct StageModeHeader {
    u16 pad00;
    u16 phase; // +0x02
} StageModeHeader;

typedef void (*ObjFn)(ShakeEnemyActor*);
extern "C" ObjFn data_020d1b94[];
extern "C" ObjFn data_020d1a64[];
extern "C" u8 data_020d1b8c[];
extern "C" u8 data_020d1c20[];
extern "C" StageModeHeader data_0212c540;
extern "C" s8 data_020d1b7c[];
extern "C" s8 data_020d1998[];

#pragma cplusplus off

// rom: 0x2039278 func_02039278
void func_02039278(ShakeEnemyActor* this_)
{
    int t;
    this_->direction = Rand32() & 0x1f;
    t = func_02045a8c();
    if (t != 0xff && t != this_->tileIndex) {
        this_->tileIndex = t;
        Obj_SetTile(this_, t);
    }
}

// rom: 0x20392b4 func_020392b4
void func_020392b4(ShakeEnemyActor* this_)
{
    u16 t;
    switch (this_->emergeSubState) {
    case 0:
        if (L_020856cc(this_, 0x20000) != 0)
            return;
        this_->invulnTimer = 0;
        this_->emergeSubState++;
        this_->shakeTimer = 0x1e0;
        this_->statusFlags |= 0x80;
        this_->hitboxType = 0x44;
        Obj_SetTile(this_, 2);
        Ent_PlaySfx(0x16);
        return;
    case 1:
        Obj_Commit(this_);
        this_->shakeTimer--;
        t = this_->shakeTimer;
        if (t == 0) {
            this_->emergeSubState++;
            Obj_SetTile(this_, 3);
            return;
        }
        if (t < 0x3c)
            this_->pixelX += data_020d1998[t & 3];
        return;
    case 2:
        Obj_Commit(this_);
        if (!(this_->animPhase & 0x80))
            return;
        this_->emergeSubState = 0;
        this_->state = 1;
        this_->timer = 1;
        this_->subTimer = 0x10;
        this_->moveSpeed = 0x80;
        this_->tileIndex = 0;
        this_->hitboxType = 6;
        this_->health = this_->baseHealth;
        Obj_SetTile(this_, 0);
        return;
    }
}

// rom: 0x20393e8 func_020393e8
void func_020393e8(ShakeEnemyActor* this_)
{
    int b;
    if (data_0212c540.phase > 1)
        F_02084700(this_);
    b = Ent_IsBusy(this_);
    if (b != 0) {
        Ent_BeginExit(this_, b);
        return;
    }
    data_020d1a64[Ent_GetExitState(this_)](this_);
}

// rom: 0x2039444 func_02039444
void func_02039444(ShakeEnemyActor* this_)
{
    F_02084700(this_);
    data_020d1b94[Ent_GetExitState(this_)](this_);
    L_0208ae30(this_);
    this_->oamFlags = (((this_->oamFlags & ~0xc0000000) | 0x40000000) & ~0xc000) | 0x4000;
}

// rom: 0x2039494 func_02039494
void func_02039494(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_020d1b84)[((ShakeEnemyActor*)self)->state](self);
}

// rom: 0x20394b0 func_020394b0
void func_020394b0(ShakeEnemyActor* this_)
{
    L_020849f4(this_, data_020d1b94);
}

// rom: 0x20394c4 func_020394c4
void func_020394c4(ShakeEnemyActor* this_)
{
    this_->oamFlags = (this_->oamFlags & ~3) | 1;
    this_->animCounter = 0;
    this_->animTablePtr = data_020d1b8c;
    this_->state++;
    this_->direction = Rand32() & 0x1f;
    Obj_SetTile(this_, 0);
}

// rom: 0x2039518 func_02039518
void func_02039518(ShakeEnemyActor* this_)
{
    Obj_Commit(this_);
    if (this_->animPhase & 0x80) {
        this_->direction = Rand32() & 0x1f;
        Obj_SetTile(this_, 0);
    } else {
        L_020847f8(this_);
    }
    this_->offsetZ = data_020d1b7c[this_->animPhase];
}

// rom: 0x203956c func_0203956c
void func_0203956c(ShakeEnemyActor* this_)
{
    L_02084a7c(this_, data_020d1c20);
}

// rom: 0x2039580 func_02039580
void func_02039580(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_020d1c7c)[((ShakeEnemyActor*)self)->state](self);
}
