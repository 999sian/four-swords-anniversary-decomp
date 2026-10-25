#pragma once
#include "itemspanel.h"
extern "C" void contains(...);
static inline bool ItemsPanel_HitPoint(const ntmv::m2d::Point& pt, ntmv::m2d::UIElement** kids, short i)
{
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(kids[i], pt);
}
