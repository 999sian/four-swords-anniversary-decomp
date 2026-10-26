#pragma once
namespace ntmv { namespace m2d {
enum TocTopChildCount { TocNoChild=-1, TocFiveChildren=5 };
static inline void Toc_InitTop(UIPanel* top, Allocator* allocator, ManualTocPanel* self,
                               UIElement* (&children)[5], UIStatic* bar, Point* pos, Point* size, TocTopChildCount count)
{
    self->barA=bar;
    children[0]=self->buttons[0];
    children[1]=self->buttons[1];
    children[2]=self->buttons[2];
    children[3]=self->scrollBtn;
    children[4]=bar;
    size->x=256;
    size->y=23;
    pos->x=0;
    pos->y=-87;
    top->init(allocator,children,count,pos,size);
}
}}
