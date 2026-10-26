#pragma once
#include "scene_canvas.h"
static inline void SceneInitVolatileChildVtables(volatile SceneChildVtables* const child)
{
    child->primary = (void*)data_02124b88;
    child->secondary = (void*)data_02124bb0;
}
