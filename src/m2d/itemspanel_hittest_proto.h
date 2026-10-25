#pragma once
#include "itemspanel.h"
// The original hit test takes Point by value through its hidden copy pointer.
#define func_020b9d58(...) func_020b9d58_legacy(ntmv::m2d::detail::ItemsPanel*, ntmv::m2d::Point*); extern "C" int func_020b9d58(ntmv::m2d::detail::ItemsPanel* p, ntmv::m2d::Point pt)
