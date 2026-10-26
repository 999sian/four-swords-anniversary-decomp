#pragma once
#include "scene_canvas.h"
static inline void SceneInitChildOnce(SceneChildVtables* child, unsigned int* guard)
{
    unsigned int flags = *guard;
    if (!(flags & 1)) {
        child->primary = (void*)data_02124b88;
        child->secondary = (void*)data_02124bb0;
        *guard = flags | 1;
    }
}
