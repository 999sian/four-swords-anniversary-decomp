#pragma once
#include "window.h"
namespace ntmv { namespace m2d {
extern "C" void Cls_020deecc__vptr_user1(nns::CharCanvas*, unsigned short*, int, int, unsigned, const ClipRect*);
static inline void InitTextBoxCanvas(SurfaceEx* ctx, nns::CharCanvas* cc)
{
    Cls_020deecc__vptr_user1(cc, ctx->pixels, ctx->stride, ctx->height, 16, &ctx->clip);
}
}}
