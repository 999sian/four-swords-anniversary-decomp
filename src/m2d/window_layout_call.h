#ifndef M2D_WINDOW_LAYOUT_CALL_H
#define M2D_WINDOW_LAYOUT_CALL_H
#include "window.h"
namespace ntmv { namespace m2d {
typedef int (*WindowLayoutFn)(Point*, Point*, const Point*, const Point*, const Insets*);
static inline int Window_LayoutCorner(WindowLayoutFn fn, const Insets* insets,
                                     Point* position, Point* size,
                                     const Point* origin, const Point* extent)
{
    return fn(position, size, origin, extent, insets);
}
} }
#endif
