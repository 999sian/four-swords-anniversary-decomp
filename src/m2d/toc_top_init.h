#pragma once
#include "manualtoc.h"
namespace ntmv { namespace m2d {
static inline void TocPanel_Init(UIPanel* panel, Allocator* allocator,
                                UIElement** children, const int& count,
                                const Point* pos, const Point* size)
{
    panel->init(allocator, children, count, pos, size);
}
}}
