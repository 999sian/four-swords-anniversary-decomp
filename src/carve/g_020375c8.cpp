#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct SlotSpeedActor {
    /* 0x00 */ u8  pad00[0x0C];
    /* 0x0C */ u32 moveSpeed; // +0x0C: selected speed from data_020d142c
    /* 0x10 */ u8  pad10[0x19];
    /* 0x29 */ u8  animFlags; // +0x29: bit 0 triggers slot pick
} SlotSpeedActor;

extern "C" int func_0203808c(SlotSpeedActor*);
extern "C" void _Z21Ent_pick_from_table71P5S4Ent(SlotSpeedActor*);
extern "C" int Ent_slot_pick(SlotSpeedActor*);
extern "C" void Obj_Commit(SlotSpeedActor*);
extern "C" u16 data_020d142c[];

#pragma cplusplus off

// rom: 0x20375c8 func_020375c8
void func_020375c8(SlotSpeedActor* this_)
{
    if (this_->animFlags & 1) {
        if (func_0203808c(this_) == 0)
            return;
        _Z21Ent_pick_from_table71P5S4Ent(this_);
        this_->moveSpeed = data_020d142c[Ent_slot_pick(this_)];
        Obj_Commit(this_);
    } else {
        Obj_Commit(this_);
    }
}
