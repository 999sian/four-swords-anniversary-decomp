#pragma once
#include "window.h"
namespace ntmv { namespace m2d {
static inline Point WindowPiece_TextureSize(const WindowPiece* p) {
    unsigned short height = (*p->tex)->h;
    unsigned short width = (*p->tex)->w;
    Point size;
    size.x = width;
    size.y = height;
    return size;
}
}}
