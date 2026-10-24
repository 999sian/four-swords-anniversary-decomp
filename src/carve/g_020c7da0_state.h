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

struct ManualBgShadow {
    unsigned short control;
    unsigned char pad02[6];
    unsigned short tile0, h0, v0;
    unsigned char pad0e[6];
    unsigned short tile1, h1, v1;
};
struct ManualTileSource {
    unsigned char pad00[0x24];
    unsigned short tile0;
    unsigned char pad26[4];
    unsigned short tile1;
};
struct ManualPageState {
    unsigned char pad00[8];
    void* canvas;
    unsigned char pad0c[0x30];
    void* context;
};
extern "C" unsigned short data_021355a0;
extern "C" unsigned char data_0212c508;
extern "C" ManualBgShadow g_0212C75C;
static inline void Manual_SetPhaseTimerRef(volatile unsigned char& phase, volatile unsigned short& timer, const unsigned& p, const unsigned& t)
{
    phase = p;
    timer = t;
}
static inline void Manual_SetTimerPhaseRef(volatile unsigned short& timer, volatile unsigned char& phase, const unsigned& t, const unsigned& p)
{
    timer = t;
    phase = p;
}
#endif
