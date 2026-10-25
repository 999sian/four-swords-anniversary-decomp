#pragma once
#include "itemspanel.h"
// Upgrade the legacy variadic contains declaration to its actual Point ABI.
#define contains(...) contains_legacy(__VA_ARGS__); extern "C" bool contains(ntmv::m2d::UIElement*, ntmv::m2d::Point)
#define contains(...) contains_legacy(__VA_ARGS__); extern "C" bool contains(ntmv::m2d::UIElement*, ntmv::m2d::Point)
