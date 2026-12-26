#pragma once
// Colour blending and font accessors for CharCanvasDrawGlyph.
extern "C" void a5_alloc(...);
#pragma auto_inline on

// A 15-bit colour split into its 5-bit channels, so glyph shades can be blended.
struct GlyphColor {
    unsigned char r, g, b;
    GlyphColor() {}
    GlyphColor(int red, int green, int blue) : r(red), g(green), b(blue) {}
    GlyphColor(unsigned short rgb555) : r(rgb555 & 31), g((rgb555 >> 5) & 31), b((rgb555 >> 10) & 31) {}
    unsigned short packed() const { return r | (g << 5) | (b << 10); }
};
enum { GLYPH_PIXEL_OPAQUE = 0x8000 };   // alpha bit of an ARGB1555 pixel

// The project's symbol for the runtime's signed divide (_s32_div_f) is a5_alloc.
#define GlyphDivide ((int (*)(int, int))a5_alloc)

// color * num / den, for a constant fraction (the compiler turns the divide into a multiply).
static GlyphColor GlyphColorFraction(GlyphColor color, int num, int den) {
    return GlyphColor(color.r * num / den, color.g * num / den, color.b * num / den);
}
// color * num / den, for a fraction only known at run time.
static GlyphColor GlyphColorScale(GlyphColor color, int num, int den) {
    GlyphColor scaled;
    scaled.r = GlyphDivide(color.r * num, den);
    scaled.g = GlyphDivide(color.g * num, den);
    scaled.b = GlyphDivide(color.b * num, den);
    return scaled;
}
// Channel-wise sum, each channel capped at 31.
static GlyphColor GlyphColorAdd(GlyphColor color, const GlyphColor& other) {
    GlyphColor sum;
    int channel;
    channel = other.r + color.r; sum.r = channel < 31 ? channel : 31;
    channel = other.g + color.g; sum.g = channel < 31 ? channel : 31;
    channel = other.b + color.b; sum.b = channel < 31 ? channel : 31;
    return sum;
}
#pragma auto_inline reset
// NNS_G2dFontGetCellHeight / GetCellWidth / GetBpp style accessors.
#include "window.h"
static inline unsigned char GlyphFontCellHeight(const NNSG2dFont* f) { return f->info->glyph->cellHeight; }
static inline unsigned char GlyphFontCellWidth(const NNSG2dFont* f) { return f->info->glyph->cellWidth; }
static inline unsigned char GlyphFontBpp(const NNSG2dFont* f) { return f->info->glyph->bpp; }
static inline short GlyphClipWidth(const ntmv::m2d::ClipRect* r) { return r->x1 - r->x0; }

