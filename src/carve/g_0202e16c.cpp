#include "../region.h"
#pragma cplusplus off

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct DashTriggerActor {
    /* 0x00 */ u8  pad00[0x0C];
    /* 0x0C */ u32 moveSpeed;  // +0x0C: set to 0xC0 when timer expires
    /* 0x10 */ u8  pad10[4];
    /* 0x14 */ u8  state;      // +0x14: set to 8 when timer expires
    /* 0x15 */ u8  pad15[2];
    /* 0x17 */ u8  timer;      // +0x17: countdown timer
    /* 0x18 */ u8  pad18[0x5E];
    /* 0x76 */ u8  actionTag;  // +0x76: low nibble preserved, bit 4 set ((x & 0xF) + 0x10)
} DashTriggerActor;

void Thumb_02085980(DashTriggerActor* this_);

// rom: 0x202e16c func_0202e16c
void func_0202e16c(DashTriggerActor* this_)
{
    if (--this_->timer == 0) {
        this_->state = 8;
        this_->moveSpeed = 0xc0;
        this_->actionTag = (this_->actionTag & 0xf) + 0x10;
    }
    Thumb_02085980(this_);
}
