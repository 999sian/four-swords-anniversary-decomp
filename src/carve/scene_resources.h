#pragma once
#include "../data/s7_Subtask.h"

static inline SubState* SceneResources(void) { return &g_sub; }
// Preserve the legacy declaration while callers use the shared resource layout.
#define g_sub g_sub_untyped
