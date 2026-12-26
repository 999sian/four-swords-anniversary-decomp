#pragma once
#include "mm5.h"
struct DPhaseCursorObject { unsigned char pad00[0x32]; short x; unsigned char pad34[2]; short y; };
struct DPhaseCursorState { DPhaseCursorObject* object; unsigned char pad04[0x1c]; volatile short cursor, smooth; };
struct DPhaseWidgetState { unsigned char pad00[0x20]; unsigned int object; unsigned char pad24[2]; unsigned short origin; };
struct DPhaseTickState { unsigned char pad00[0x18]; int tick; };
struct DPhaseDeltas { unsigned short values[10]; };

// Writes the vertical scroll and fans the latched value out to the other two layers.
static inline void DPhase_SetScrollY(u16 v)
{
    *(vu16*)((u8*)&g_0212C75C + 0x30) = v;
    u16 y = *(vu16*)((u8*)&g_0212C75C + 0x30);
    *(vu16*)((u8*)&g_0212C75C + 0x24) = y;
    *(vu16*)((u8*)&g_0212C75C + 0x18) = y;
}

// Consumes one tick of the scroll bounce: steps the counter down and adds that tick's delta.
static inline void DPhase_StepScrollY(DPhaseTickState* ts, int tick, u16 delta)
{
    ts->tick = tick - 1;
    DPhase_SetScrollY(*(vu16*)((u8*)&g_0212C75C + 0x30) + delta);
}
