#include "region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct LobbySlotState {
    s8 slotFlags[0x3B]; // +0x00: per-player status bytes (indices 0..3)
    s8 targetCount;     // +0x3B: expected active player count
};

struct LobbyManagerPtr {
    u32             pad00;
    LobbySlotState* state; // +0x04
};

extern "C" LobbyManagerPtr data_02181860;

// rom: 0x020b2560 func_020b2560
extern "C" BOOL func_020b2560(s32 i)
{
    return data_02181860.state->slotFlags[i] == 0;
}

// rom: 0x020b2580 func_020b2580
extern "C" BOOL func_020b2580(void)
{
    s32 n;
    u32 i;
    LobbySlotState* p;
    n = 1;
    p = data_02181860.state;
    for (i = 1; i < 4; i++) {
        if (p->slotFlags[i] != 0)
            n++;
    }
    return n == p->targetCount;
}
