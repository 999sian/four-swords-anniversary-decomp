#pragma once
#include "itemspanel.h"
extern "C" void contains(...);
enum ItemsPanelHitIndex { ItemsPanelHitNone = -1, ItemsPanelHitFirst = 0 };
static inline bool ItemsPanelContains(ntmv::m2d::UIElement** children, ItemsPanelHitIndex i, const ntmv::m2d::Point* point)
{
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(children[i], *point);
}
