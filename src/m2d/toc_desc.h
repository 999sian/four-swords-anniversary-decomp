#pragma once
namespace ntmv { namespace m2d {
struct ButtonDesc { short x, y, w, h; unsigned short id, extraId, label; };
struct LabelDesc { unsigned short id; short x, y, w, h; };
static inline void TocSetScrolls(ManualTocPanel* self, const short& left, const short& right, const short& bottom)
{
    self->bgScroll[1].x = right;
    self->bgScroll[0].x = left;
    self->bgScroll[0].y = 0;
    self->bgScroll[1].y = bottom;
}
}}
