#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct ScatterNodeActor {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 state;        // +0x14: state handler index into data_020d0068
    /* 0x15 */ u8 pad15[0x6A];
    /* 0x7F */ u8 scatterFlag;  // +0x7F: non-zero triggers Node_Scatter
} ScatterNodeActor;

extern "C" void _Z12Node_ScatterP6Ent26D(...);
#pragma cplusplus off

extern int L_02085294(void* p);
extern void (*data_020d0038[])(void*);
extern void (*data_020d0068[])(void*);

// rom: 0x202dad8 func_0202dad8
void func_0202dad8(void* p)
{
    data_020d0038[L_02085294(p)](p);
}

// rom: 0x202db00 func_0202db00
void func_0202db00(ScatterNodeActor* this_)
{
    if (this_->scatterFlag != 0) {
        _Z12Node_ScatterP6Ent26D(this_);
        return;
    }
    data_020d0068[this_->state](this_);
}
