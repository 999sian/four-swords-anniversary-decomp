#pragma once

static inline void ScreenGuardedLayer_Init(ScreenGuardedLayer* layer, void* vtable, void* subVtable)
{
    layer->vtable = vtable;
    layer->subVtable = subVtable;
}

static inline void ScreenGuardedNode_Init(ScreenNode* node, void* vtable)
{
    *(void**)node = vtable;
}
extern "C" unsigned int g_0217e2d4[];
extern "C" unsigned char data_021250e0[], data_02125108[];
extern "C" ScreenNode data_0217e384;

static inline ScreenNode* Screen_GetTertiaryChild()
{
    unsigned int guard = g_0217e2d4[6];
    if (!(guard & 1)) {
        ScreenGuardedLayer* layer = (ScreenGuardedLayer*)&data_0217e384;
        layer->vtable = data_021250e0;
        layer->subVtable = data_02125108;
        g_0217e2d4[6] = guard | 1;
    }
    return &data_0217e384;
}
