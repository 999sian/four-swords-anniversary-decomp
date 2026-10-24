#pragma once
#include "w3_b2020_d.h"

struct StageTickState { u16 elapsed; u16 remaining; };
struct StageTimer { volatile u16 elapsed; volatile u16 remaining; };
struct StageCountState {
    u8 pad0[0x1c];
    u32 frame;
    u8 pad20[0x4d];
    u8 flags;
};
