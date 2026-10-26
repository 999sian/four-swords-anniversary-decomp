#pragma once
#include "itemspanel.h"
namespace ntmv { namespace m2d { namespace detail {
extern "C" int func_020b9d58(ItemsPanel* p, Point pt);
}}}
extern "C" void contains(...);
static inline bool ItemsPanelContains(ntmv::m2d::Point pt, ntmv::m2d::UIElement** kids, short index) {
    return ((bool (*)(ntmv::m2d::UIElement*, ntmv::m2d::Point))contains)(kids[index], pt);
}
