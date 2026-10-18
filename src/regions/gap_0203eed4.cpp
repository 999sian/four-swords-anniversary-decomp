#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct PeriodicEmitterActor {
    /* 0x00 */ u8 pad00[0x70];
    /* 0x70 */ u8 emitTimer; // +0x70: spawns sub-entity every 8 frames ((--emitTimer & 7) == 0)
};

extern "C" {

extern "C" void* F_02076858(int, int, int);
extern "C" void func_02050390(PeriodicEmitterActor*, void*, int, int);

// rom: 0x203eed4 func_0203eed4
void func_0203eed4(PeriodicEmitterActor* this_)
{
    void* q;
    if ((--this_->emitTimer & 7) != 0)
        return;
    q = F_02076858(0xf, 0x11, 0);
    if (q == 0)
        return;
    func_02050390(this_, q, 0, 0x10000);
}
}
