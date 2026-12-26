// rom: 0x020b7378 m2d_CheckHeader
// rom: 0x020b73b8 fillRect
// rom: 0x020b7488 m2d_Clip
// rom: 0x020b7508 Surface3row
// rom: 0x020b7528 CreateTexelPicker
// rom: 0x020b7570 TexelPicker4pick
// rom: 0x020b7578 DirectTexelPickerC1
// rom: 0x020b75d0 DirectTexelPicker4pick
// rom: 0x020b75f0 Palette256TexelPickerC1
// rom: 0x020b766c Palette256TexelPicker4pick
// rom: 0x020b76bc m2d_GetFlipEntry
// rom: 0x020b76d0 m2d_FlipStart
// rom: 0x020b771c blit (ntmv::m2d::Surface::blit)
// rom: 0x020b786c blitTransformed (ntmv::m2d::Surface::blitTransformed)
#define EXTERN_C_DECL extern "C"

#pragma RTTI on
#include "surface.h"

extern "C" void _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE(...);

extern "C" const ntmv::m2d::FlipEntry data_02126c4c[];

extern "C" void _ZN4ntmv3m2d7Surface3rowEs(...);
namespace ntmv { namespace m2d {

bool m2d_CheckHeader(const char* hdr, unsigned int magic) {
    return magic == (unsigned int)((hdr[0] << 24) | (hdr[1] << 16) | (hdr[2] << 8) | hdr[3])
        && *(const unsigned short*)(hdr + 4) == 0xFEFF;
}

// rom: 0x020b73b8 _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t
void Surface::fillRect(Point pos, Point size, unsigned short color) {
    ClipRect r = m2d_Clip(pos, size, &clip);
    if ((short)(r.x1 - r.x0) == 0)
        return;
    for (int y = r.y0; y < r.y1; y++) {
        unsigned short* p = row(pos.y + y);
        for (int x = r.x0; x < r.x1; x++)
            p[pos.x + x] = color;
    }
}

ClipRect m2d_Clip(Point pos, Point size, const ClipRect* bounds) {
    int px = pos.x;
    int d = bounds->x0 - px;
    ClipRect r;
    r.x0 = 0; r.y0 = 0; r.x1 = 0; r.y1 = 0;
    int x0 = 0;
    if (d >= 0) x0 = d;
    int x1 = size.x;
    int e = bounds->x1 - px;
    if (e <= x1) x1 = e;
    if (x0 < x1) {
        int py = pos.y;
        int y0 = bounds->y0 - py;
        if (y0 < 0) y0 = 0;
        int y1 = size.y;
        int f = bounds->y1 - py;
        if (f <= y1) y1 = f;
        if (y0 < y1) {
            r.x0 = x0; r.x1 = x1; r.y0 = y0; r.y1 = y1;
        }
    }
    return r;
}

// rom: 0x020b7508 _ZN4ntmv3m2d7Surface3rowEs
unsigned short* Surface::row(short y) {
    return pixels + stride * (y & (height - 1));
}

namespace detail {

// Both placement sites are guarded, so the standard-placement fast path is valid.
#pragma push
#pragma use_simple_stdpnew on
TexelPicker* CreateTexelPicker(void* storage, Texture* const* const* tex) {
    TexelPicker* result = static_cast<TexelPicker*>(storage);
    unsigned char f = (**tex)->format;
    if (f != 4) {
        if (f == 7 && storage) {
            new (storage) DirectTexelPicker(tex);
            result = static_cast<DirectTexelPicker*>(storage);
        }
    } else if (storage) {
        new (storage) Palette256TexelPicker(tex);
        result = static_cast<Palette256TexelPicker*>(storage);
    }
    return result;
}
#pragma pop

// rom: 0x020b7570 _ZN4ntmv3m2d6detail11TexelPicker4pickEPKNS0_5PointE
unsigned short TexelPicker::pick(const Point*) { return 0; }

// Emit only the used complete-object constructor, without inlining its body.
// rom: 0x020b7578 _ZN4ntmv3m2d6detail17DirectTexelPickerC1EPKPKPNS1_7TextureE
inline __declspec(noinline) DirectTexelPicker::DirectTexelPicker(Texture* const* const* tex) {
    DirectTexelPicker* self = this;
    Texture* const* slot = *tex;
    const Texture* image = *slot;
    unsigned short h = image->h, w = image->w;
    self->w = w; self->h = h;
    self->pixels = (const unsigned char*)**tex + sizeof(Texture);
    self->stride = self->w * 2;
}

// rom: 0x020b75d0 _ZN4ntmv3m2d6detail17DirectTexelPicker4pickEPKNS0_5PointE
unsigned short DirectTexelPicker::pick(const Point* p) {
    return *(const unsigned short*)(pixels + p->y * stride + p->x * 2);
}

// Same complete-object-only emission as DirectTexelPicker.
// rom: 0x020b75f0 _ZN4ntmv3m2d6detail21Palette256TexelPickerC1EPKPKPNS1_7TextureE
inline __declspec(noinline) Palette256TexelPicker::Palette256TexelPicker(Texture* const* const* tex) {
    Palette256TexelPicker* self = this;
    Texture* const* slot = *tex;
    const Texture* image = *slot;
    unsigned short h = image->h, w = image->w;
    self->w = w; self->h = h;
    Texture* texture = **tex;
    self->palette = (const unsigned short*)((const unsigned char*)texture + sizeof(Texture));
    self->pixels = (const unsigned char*)(self->palette + texture->ncolors);
    self->stride = self->w;
    self->transp0 = texture->transp0 != 0;
}

// rom: 0x020b766c _ZN4ntmv3m2d6detail21Palette256TexelPicker4pickEPKNS0_5PointE
unsigned short Palette256TexelPicker::pick(const Point* p) {
    unsigned int idx = *(pixels + p->y * stride + p->x);
    unsigned int alpha = 0x8000;
    if (idx == 0 && transp0)
        alpha = 0;
    return alpha | palette[idx];
}

} // namespace detail

// rom: 0x020b76bc ntmv::m2d::m2d_GetFlipEntry
const FlipEntry* m2d_GetFlipEntry(int idx) { return data_02126c4c + idx; }

extern "C" void _ZN4ntmv3m2d13m2d_FlipStartEPKNS0_5PointEPKNS0_9FlipEntryE(BlitCoordinates* out, const BlitCoordinates* size, const FlipEntry* e) {
    short* o = out->v;
    const short* s = size->v;
    int a = e->swap ? 1 : 0;
    int b = a ^ 1;
    o[a] = e->start[a] * (s[a] - 1);
    o[b] = e->start[b] * (s[b] - 1);
}

// By-value Point temporaries: the ROM builds the clip size and the pick() argument in place.
static inline unsigned short BlitPick(detail::TexelPicker* t, Point p) { return t->pick(&p); }

// rom: 0x020b771c blit (ntmv::m2d::Surface::blit)
extern "C" void blit(Surface* self, Point pos, detail::Texture* const* const* src)
{
    Point size;
    size.x = (**src)->w; size.y = (**src)->h;
    ClipRect r = m2d_Clip(pos, size, &self->clip);
    if ((short)(r.x1 - r.x0) == 0) return;
    detail::TexelPicker mem;
    detail::TexelPicker* picker = detail::CreateTexelPicker(&mem, src);
    for (short y = r.y0; y < r.y1; y++) {
        unsigned short* dst = self->row(pos.y + y);
        for (short x = r.x0; x < r.x1; x++) {
            unsigned short c = BlitPick(picker, BlitPoint(x, y));
            if (c & 0x8000) dst[pos.x + x] = c;
        }
    }
}

// Explicit component copies preserve the ROM's by-value argument-copy order.
static inline Point CopyPoint(const Point& in) {
    Point p;
    p.x = in.x;
    p.y = in.y;
    return p;
}

// rom: 0x020b786c blitTransformed (ntmv::m2d::Surface::blitTransformed)
// Draws a texture into a size.x * size.y rectangle at `pos`, clipped to the surface and flipped or rotated by
// `flip`, starting from the texel `start`. Coordinates past the texture's edge repeat its edge texels, so a
// small texture can fill a larger rectangle. Transparent texels leave the surface alone.
//
// The "column" axis is the texture axis that one step right on the surface follows (y when flip->swap is set);
// the "row" axis is the other one, followed by a step down.
extern "C" void blitTransformed(Surface* self, const Point pos, const Point size, detail::Texture* const* const* texture, BlitCoordinates start, const FlipEntry* flip)
{
    ClipRect visible = m2d_Clip(CopyPoint(pos), CopyPoint(size), &self->clip);
    if ((short)(visible.x1 - visible.x0) == 0) return;
    int firstColumn;
    short rowStep;
    short texRow;
    short y;
    short maxRow;
    int columnAxis = flip->swap ? 1 : 0;
    Point texSizePoint = BlitPoint((**texture)->w, (**texture)->h);
    short texSize[2];
    texSize[0] = texSizePoint.x;
    texSize[1] = texSizePoint.y;
    short maxColumn = texSize[columnAxis] - 1;
    int columnStep = flip->step[columnAxis];
    int rowAxis = columnAxis ^ 1;
    maxRow = texSize[rowAxis] - 1;
    rowStep = flip->step[rowAxis];

    // Skip the texels of the clipped left and top parts.
    const short* origin = start.v;
    short clippedColumn = visible.x0 * columnStep + origin[columnAxis];
    texRow = visible.y0;
    texRow *= rowStep;
    texRow += origin[rowAxis];

    short texel[2];
    texel[0] = 0;
    texel[1] = 0;
    detail::TexelPicker pickerStorage;
    detail::TexelPicker* picker = detail::CreateTexelPicker(&pickerStorage, texture);
    firstColumn = clippedColumn;
    for (y = visible.y0; y < visible.y1;) {
        unsigned short* dst = self->row(pos.y + y);
        int texColumn = firstColumn;
        short clampedRow;
        if (texRow > 0) clampedRow = texRow; else clampedRow = 0;
        if (clampedRow > maxRow) clampedRow = maxRow;
        texel[rowAxis] = clampedRow;
        int x = visible.x0;
        for (; x < visible.x1; x++) {
            int clampedColumn = texColumn;
            if (texColumn <= 0) clampedColumn = 0;
            if (clampedColumn > maxColumn) clampedColumn = maxColumn;
            texel[columnAxis] = clampedColumn;
            unsigned short color = BlitPick(picker, BlitPoint(texel[0], texel[1]));
            if (color & PIXEL_OPAQUE) dst[pos.x + x] = color;
            texColumn = (short)(texColumn + columnStep);
        }
        y++;
        texRow += rowStep;
    }
}

}}
