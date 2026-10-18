#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct AnimHitboxActor {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 state;      // +0x14: state machine index (transitions to 7 on anim end)
    /* 0x15 */ u8 pad15[0x14];
    /* 0x29 */ u8 animPhase;  // +0x29: animation status (bit 7 = finished, >0 = active)
    /* 0x2A */ u8 tileIndex;  // +0x2A: next OAM tile index
    /* 0x2B */ u8 pad2B[0x14];
    /* 0x3F */ u8 hitboxType; // +0x3F: 0x3C when animating, 0x3B when idle
};

extern "C" {

extern "C" void Obj_Commit(...);
extern "C" void Obj_SetTile(...);

// rom: 0x2041344 func_02041344
void func_02041344(AnimHitboxActor* this_)
{
    Obj_Commit(this_);
    if (this_->animPhase & 0x80) {
        this_->state = 7;
        Obj_SetTile(this_, this_->tileIndex);
        return;
    }
    if (this_->animPhase) {
        this_->hitboxType = 0x3c;
    } else {
        this_->hitboxType = 0x3b;
    }
}
}
