#pragma once
#include "itemspanel.h"
extern "C" void contains(...);
namespace ItemsPanelHitTest {
extern "C" bool contains(ntmv::m2d::UIElement* element, ntmv::m2d::Point point);
}
static inline bool ItemsPanel_Contains(ntmv::m2d::UIElement** children, short index, const ntmv::m2d::Point* point)
{
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(children[index], *point);
}
