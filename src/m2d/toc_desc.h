#pragma once
namespace ntmv { namespace m2d {
struct ButtonDesc { short x, y, w, h; unsigned short id, extraId, label; };
struct LabelDesc { unsigned short id; short x, y, w, h; };
static inline void TocInitTopChildren(UIPanel* panel, Allocator* allocator, UIElement** children, ManualTocPanel* self, UIStatic* bar, const Point* pos, const Point* size) {
    children[0] = self->buttons[0];
    children[1] = self->buttons[1];
    children[2] = self->buttons[2];
    children[3] = self->scrollBtn;
    children[4] = bar;
    enum Count { None = -1, Five = 5 };
    Count count = Five;
    panel->init(allocator, children, count, pos, size);
}
}}
