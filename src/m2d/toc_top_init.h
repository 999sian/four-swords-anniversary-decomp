#pragma once
#include "manualtoc.h"
namespace ntmv { namespace m2d {
static inline void TocPanel_Init(UIPanel* const& panel, Allocator* const& allocator,
                                UIElement** const& children, long count,
                                const Point* pos, const Point* size)
{
    panel->init(allocator, children, count, pos, size);
}
}}
