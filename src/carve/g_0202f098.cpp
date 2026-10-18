extern "C" void* state_handlers_020d0338[];
extern "C" void* state_handlers_020d0440[];

#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct LinkedTriadActor {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  variant;                  // +0x0A: dispatch index into state_handlers_020d0440
    /* 0x0B */ u8  pad0B[9];
    /* 0x14 */ u8  state;                    // +0x14: dispatch index into state_handlers_020d0338
    /* 0x15 */ u8  pad15[0x1D];
    /* 0x32 */ s16 pixelX;                   // +0x32: current X coordinate
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ s16 pixelY;                   // +0x36: current Y coordinate
    /* 0x38 */ u8  pad38[5];
    /* 0x3D */ u8  syncParam;                // +0x3D: propagated to linked child actors
    /* 0x3E */ u8  pad3E[0x1A];
    /* 0x58 */ struct LinkedTriadActor* childA; // +0x58: first linked sub-actor
    /* 0x5C */ u8  pad5C[0x14];
    /* 0x70 */ s16 savedX;                   // +0x70: latched X coordinate
    /* 0x72 */ s16 savedY;                   // +0x72: latched Y coordinate
    /* 0x74 */ struct LinkedTriadActor* childB; // +0x74: second linked sub-actor
    /* 0x78 */ struct LinkedTriadActor* childC; // +0x78: third linked sub-actor
} LinkedTriadActor;

extern "C" void _Z14EntF_WriteBackP6Ent26F(...);
extern "C" void L_02084a7c(void*, void*);
extern "C" void L_020849f4(void*, void*);
extern "C" u8 data_020d0450[];
#pragma cplusplus off

// rom: 0x202f098 func_0202f098
void func_0202f098(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_020d0440)[((LinkedTriadActor*)self)->variant](self);
}

// rom: 0x202f0b4 func_0202f0b4
void func_0202f0b4(LinkedTriadActor* this_)
{
    this_->savedX = this_->pixelX;
    this_->savedY = this_->pixelY;
    L_02084a7c(this_, data_020d0450);
    _Z14EntF_WriteBackP6Ent26F(this_);
}

// rom: 0x202f0e4 func_0202f0e4
void func_0202f0e4(void* self)
{
    typedef void (*StateHandler)(void*);
    ((StateHandler*)state_handlers_020d0338)[((LinkedTriadActor*)self)->state](self);
}

// rom: 0x202f100 func_0202f100
void func_0202f100(LinkedTriadActor* this_)
{
    this_->childA->syncParam = this_->syncParam;
    this_->childB->syncParam = this_->syncParam;
    this_->childC->syncParam = this_->syncParam;
    L_020849f4(this_, data_020d0450);
}
