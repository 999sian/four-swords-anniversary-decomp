#pragma once
#include "itemspanel.h"
extern "C" void contains(...);
static inline bool ItemsPanelContains(ntmv::m2d::UIElement** children, short i, ntmv::m2d::Point* point)
{
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(children[i], *point);
}
