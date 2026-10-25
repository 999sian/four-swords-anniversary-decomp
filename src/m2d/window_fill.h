#pragma once
#include "window.h"

extern "C" void _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t(...);

static inline void WindowFillRect(void* ctx, short width, short height, short x, short y, unsigned short color)
{
    ntmv::m2d::Point size;
    ntmv::m2d::Point origin;
    size.x = width;
    size.y = height;
    origin.x = x;
    origin.y = y;
    ((void (*)(void*, const ntmv::m2d::Point*, const ntmv::m2d::Point*, unsigned short))_ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t)(ctx, &origin, &size, color);
}
