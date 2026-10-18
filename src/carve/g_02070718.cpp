extern "C" void* state_handlers_0211646c[];
#include "region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct OneShotEffectActor {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 state;     // +0x14: state handler index
    /* 0x15 */ u8 pad15[0x14];
    /* 0x29 */ u8 animPhase; // +0x29: bit 7 set when animation completes
};

extern "C" void Ent_Free(...);
extern "C" void Obj_Commit(...);

// rom: 0x02070718 func_02070718
extern "C" void func_02070718(OneShotEffectActor* this_)
{
    Obj_Commit(this_);
    if (this_->animPhase & 0x80)
        Ent_Free(this_);
}

// rom: 0x0207073c func_0207073c
extern "C" void func_0207073c(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_0211646c)[((OneShotEffectActor*)self)->state](self);
}
