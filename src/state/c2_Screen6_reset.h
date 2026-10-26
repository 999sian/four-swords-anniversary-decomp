#pragma once
#include "state.h"
extern "C" void MI_CpuFill8(...);
static inline Screen6Area* Screen6_ResetWork(int zero)
{
    Screen6Area* base = &((Screen6Work*)g_work)->s6;
    g_work->phase = zero;
    MI_CpuFill8(&((Screen6Work*)g_work)->s6.id, zero, 0x68);
    base->life[3] = -1;
    base->life[2] = -1;
    base->life[1] = -1;
    base->life[0] = -1;
    return base;
}
static inline void Screen6_ResetWork(int zero, Screen6Area*& base)
{
    base = &((Screen6Work*)g_work)->s6;
    g_work->phase = zero;
    MI_CpuFill8(&((Screen6Work*)g_work)->s6.id, zero, 0x68);
    base->life[3] = -1;
    base->life[2] = -1;
    base->life[1] = -1;
    base->life[0] = -1;
}
