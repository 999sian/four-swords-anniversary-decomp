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
