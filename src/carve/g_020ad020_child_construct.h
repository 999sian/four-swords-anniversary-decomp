#pragma once
#include "scene_canvas.h"
#include "placement_new_nocheck.h"
struct SceneConstructedChild : SceneChildVtables {
    SceneConstructedChild() {
        primary = (void*)data_02124b88;
        secondary = (void*)data_02124bb0;
    }
};
