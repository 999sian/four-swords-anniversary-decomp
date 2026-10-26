#pragma once
#include "window.h"
extern "C" void Cls_020deecc__vptr_user1(ntmv::m2d::nns::CharCanvas*, unsigned short*, int, int, unsigned, const ntmv::m2d::ClipRect*);
static inline void TextBox_InitCharCanvas(ntmv::m2d::nns::CharCanvas* cc, const ntmv::m2d::Surface* ctx)
{
    Cls_020deecc__vptr_user1(cc, ctx->pixels, ctx->stride, ctx->height, 16, &ctx->clip);
}
