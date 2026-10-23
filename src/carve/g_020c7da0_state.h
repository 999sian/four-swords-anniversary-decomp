#ifndef G_020C7DA0_STATE_H
#define G_020C7DA0_STATE_H

// Manual screen state: phase byte and countdown timer (g_021349c0 + 4).
extern "C" unsigned char g_0212c4dc;
struct GState49c0;
extern "C" GState49c0 g_021349c0;

#pragma push
#pragma opt_propagation off
static inline void Manual_SetPhaseTimer(unsigned char phase, unsigned short t)
{
    g_0212c4dc = phase;
    *(unsigned short*)((unsigned char*)&g_021349c0 + 4) = t;
}
static inline void Manual_SetTimerPhase(unsigned short t, unsigned char phase)
{
    *(unsigned short*)((unsigned char*)&g_021349c0 + 4) = t;
    g_0212c4dc = phase;
}
#pragma pop

#endif
