#pragma once
namespace ntmv { namespace m2d {
struct ButtonDesc { short x, y, w, h; unsigned short id, extraId, label; };
struct LabelDesc { unsigned short id; short x, y, w, h; };
static inline void TocInitTopPanel(UIPanel* panel, Allocator* allocator,
                                  UIElement** children, const Point* pos, const Point* size)
{
    enum ChildCount { NoChild = -1, Children = 5 };
    ChildCount count = Children;
    panel->init(allocator, children, count, pos, size);
}
}}
