#pragma once
#include "w3_b2020_d.h"

struct StageBgState { u16 f00; u8 pad02[6]; u16 f08; u8 pad0a[0x5e]; u16 f68; };
struct StageTickState { u16 elapsed; u16 remaining; };
static inline u16 StageTick_Step(volatile StageTickState* t) { t->elapsed++; t->remaining--; return t->remaining; }
struct StageTimer { volatile u16 elapsed; volatile u16 remaining; };
extern "C" u16 g_entTick[2];
static inline volatile StageTickState* StageTick_Get(void) { return (volatile StageTickState*)g_entTick; }
extern u16 g_0212c58c[4];
extern u16 g_0212c584[2];
static inline void StageKeys_Clear(void) { u8 i; for (i = 0; i < 4; i++) { g_0212c58c[i] = 0; g_0212c584[i] = g_0212c58c[i]; } }
static inline void StageTick_Advance(volatile StageTickState* t) { t->elapsed++; t->remaining--; }
static inline bool StageTick_ClearInputs(u16* key0, u16* key1, u8* player,
                                        volatile StageTickState* tick)
{
    tick->elapsed++;
    tick->remaining--;
    *key0 = 0;
    *key1 = 0;
    g_02134cb0[*player][g_0212c538 & 15] = 0;
    return tick->remaining == 0;
}
struct StageCountState {
    u8 pad0[0x1c];
    u32 frame;
    u8 pad20[0x4d];
    u8 flags;
};
