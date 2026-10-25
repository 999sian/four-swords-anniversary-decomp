#pragma once
#include "itemspanel.h"
extern "C" void contains(...);
static inline bool ItemsPanel_HitPoint(const ntmv::m2d::Point& pt, ntmv::m2d::UIElement** kids, short i)
{
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(kids[i], pt);
}
inline int ntmv::m2d::detail::ItemsPanel::hitTest(ntmv::m2d::Point pt)
{
    for (short i = 0; i < (unsigned short)(slotCount() + 4); i++) {
        ntmv::m2d::UIElement** kids = children;
        if (((bool(*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))::contains)(kids[i], pt)) return i;
    }
    return -1;
}
