#include "../region.h"

#pragma cplusplus off

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef short s16;
typedef int BOOL;

typedef struct AttachActor {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  playerSlot;     // +0x0A: player slot index (0..3)
    /* 0x0B */ u8  pad0B;
    /* 0x0C */ u32 speed;          // +0x0C: movement speed (0x60 on detach)
    /* 0x10 */ u8  pad10[4];
    /* 0x14 */ u8  state;          // +0x14: primary state machine phase
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;          // +0x17: primary phase countdown timer
    /* 0x18 */ u8  subTimer;       // +0x18: secondary hop/re-target countdown (0x2D)
    /* 0x19 */ u8  pad19[0x10];
    /* 0x29 */ u8  animFlags;      // +0x29: low bits control offset/tile jitter
    /* 0x2A */ u8  tileIndex;      // +0x2A: current OAM tile index
    /* 0x2B */ u8  direction;      // +0x2B: 5-bit angle/direction (0..31)
    /* 0x2C */ u8  pad2C[0x0E];
    /* 0x3A */ s16 offsetZ;        // +0x3A: height/Z offset
    /* 0x3C */ u8  pad3C;
    /* 0x3D */ u8  velZ;           // +0x3D: vertical velocity impulse
    /* 0x3E */ u8  savedDir;       // +0x3E: randomized release direction
    /* 0x3F */ u8  pad3F[2];
    /* 0x41 */ u8  hitFlash;       // +0x41: parent hit-flash timer (0xA4)
    /* 0x42 */ u8  bounceTimer;    // +0x42: bounce duration (0x10)
    /* 0x43 */ u8  pad43[0x0D];
    /* 0x50 */ u16 colFlags;       // +0x50: collision mask flags (|= 0xC000)
    /* 0x52 */ u8  pad52[6];
    /* 0x58 */ struct AttachActor* parent; // +0x58: attached host/player actor
    /* 0x5C */ u16 detachMask;     // +0x5C: 0x21FF on detach
    /* 0x5E */ u8  pad5E[0x12];
    /* 0x70 */ u16 holdStrength;   // +0x70: remaining grip counter before shake-off
    /* 0x72 */ u16 damageTimer;    // +0x72: periodic damage countdown (0x78 = 120 frames)
} AttachActor;

struct EnRec {
    u8    pad[0x26];
    u8    f26;
    u8    pad27;
    void* ent;
    u8    pad2c[10];
    u16   f36;
    u8    pad38[4];
    u8    f3c;
    u8    pad3d[0x57];
};

extern struct EnRec En_table[];
extern u16 data_0212c58c[];

#define Attach_StepChase      func_0202fd78
#define Attach_StepWander     func_0202fdf0
#define Attach_StepLatched    func_0202fe98
#define Attach_ApplyMovement  func_020300b4
#define Attach_FollowParent   func_02050390
#define Player_ApplyDamage    func_02025d9c

void Attach_ApplyMovement(AttachActor* this_, u32 arg);
void* L_02084fd0(AttachActor* this_, void* target);
void L_02086200(AttachActor* this_, void* dir);
s32 L_020847f8(AttachActor* this_);
void Obj_Commit(AttachActor* this_);
s32 Rand32(void);
void Obj_SetTile(AttachActor* this_, u8 tile);
void Attach_FollowParent(void* parent, AttachActor* this_, s32 x, s32 y);
void GetGlobalContext(void);
s32 _Z11Game_IsBusyv(void);
u8* WmManager_instance(void);
void Player_ApplyDamage(void* p, s32 v);
void lbl_0208ae78(AttachActor* this_);
void L_02084a20(AttachActor* this_);

// rom: 0x202fd78 func_0202fd78
void Attach_StepChase(AttachActor* this_)
{
    u8 t = --this_->timer;
    if (t != 0) {
        if ((t & 7) == 0)
            L_02086200(this_, L_02084fd0(this_, this_->parent));
        Attach_ApplyMovement(this_, 2);
    } else {
        this_->state = 1;
    }
    if (L_020847f8(this_))
        Attach_ApplyMovement(this_, 2);
    Obj_Commit(this_);
}

// rom: 0x202fdf0 func_0202fdf0
void Attach_StepWander(AttachActor* this_)
{
    if (--this_->timer != 0) {
        if (--this_->subTimer == 0) {
            this_->subTimer = 0x2d;
            this_->direction = Rand32() & 0x1f;
            Attach_ApplyMovement(this_, 0);
        }
    } else {
        this_->state = 1;
    }
    if (L_020847f8(this_))
        Attach_ApplyMovement(this_, 0);
    Obj_Commit(this_);
    if ((this_->animFlags & 1) && (Rand32() & 3))
        Obj_SetTile(this_, this_->tileIndex);
}

// rom: 0x202fe98 func_0202fe98
void Attach_StepLatched(AttachActor* this_)
{
    s32 flag;
    u8 idx;
    Obj_Commit(this_);
    flag = 0;
    Attach_FollowParent(this_->parent, this_, 0, (s8)((this_->animFlags & 3) - 1) << 16);
    this_->offsetZ -= 4;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0) {
        if (this_->parent != En_table[*WmManager_instance()].ent)
            this_->holdStrength = flag;
    }
    idx = this_->parent->playerSlot;
    if (En_table[idx].f3c != 0) {
        L_02084a20(this_);
        return;
    }
    if (En_table[idx].f36 & 1)
        return;
    flag = 0;
    if (data_0212c58c[idx] != 0)
        this_->holdStrength--;
    if (this_->parent->state == 3 || this_->parent->state == 2 || En_table[this_->parent->playerSlot].f26 != 0
        || (En_table[this_->parent->playerSlot].f36 & 0xc80)) {
        this_->holdStrength = 0;
        flag = 1;
    }
    if (this_->holdStrength != 0) {
        this_->damageTimer--;
        if (this_->damageTimer != 0)
            return;
        this_->damageTimer = 0x78;
        Player_ApplyDamage(this_->parent, -4);
        this_->parent->velZ = 0x10;
        this_->parent->hitFlash = 0xa4;
        return;
    }
    this_->state = 3;
    this_->subTimer = 0x2d;
    this_->speed = 0x60;
    this_->detachMask = 0x21ff;
    this_->colFlags |= 0xc000;
    lbl_0208ae78(this_);
    this_->savedDir = (Rand32() & 0x1f) ^ 0x10;
    this_->direction = this_->savedDir;
    this_->tileIndex = this_->direction >> 4;
    if (flag) {
        Obj_SetTile(this_, this_->tileIndex);
        return;
    }
    this_->velZ = 0xf4;
    this_->bounceTimer = 0x10;
    Obj_SetTile(this_, (this_->direction >> 4) + 4);
}
