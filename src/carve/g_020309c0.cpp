#include "../region.h"

#pragma cplusplus off

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct IdleWakeActor {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 state;       // +0x14: state machine index (transitions to 1)
    /* 0x15 */ u8 pad15[2];
    /* 0x17 */ u8 timer;       // +0x17: randomized wait timer ((Rand32() + 0x1E) & 0x3C)
    /* 0x18 */ u8 pad18[0x11];
    /* 0x29 */ u8 animPhase;   // +0x29: animation phase (0 = idle, 1 = flag, >1 = advance)
    /* 0x2A */ u8 pad2A[0x12];
    /* 0x3C */ u8 statusFlags; // +0x3C: |= 0x80 on phase 1
} IdleWakeActor;

void L_02085980();             /* Obj_Commit (Thumb) */
void L_020859e0();             /* Obj_SetTile (Thumb) */
u32  L_0208455c(void);         /* Rand32 (Thumb) */

// rom: 0x20309c0 func_020309c0
void func_020309c0(IdleWakeActor* this_)
{
    L_02085980(this_);
    if (this_->animPhase == 0)
        return;
    if (this_->animPhase == 1) {
        this_->statusFlags |= 0x80;
        return;
    }
    this_->state = 1;
    this_->timer = (L_0208455c() + 0x1e) & 0x3c;
    L_020859e0(this_, 0);
}
