// ntmv::m2d software 16-bit surface (ARGB1555, bit 15 = opaque) that panes draw into. Owner: M2dRes.
// Methods live in texelpicker.cpp (clip / row / fill / texture blits over detail::TexelPicker).
#pragma once
#include "m2d.h"
#include "resource.h"
inline void* operator new(unsigned long, void* p) throw() { return p; }   // placement new (mwcc null-checks it)
namespace ntmv { namespace m2d {

// half-open [x0,x1) x [y0,y1). Non-trivial copy ctor: returned via hidden pointer like Point.
struct ClipRect {
    short x0, y0, x1, y1;
    ClipRect() {}
    ClipRect(const ClipRect& o) { x0 = o.x0; y0 = o.y0; x1 = o.x1; y1 = o.y1; }
};

// 5-byte entry of the flip/rotate table at 0x02126c4c (6 entries: identity, hflip, vflip, ...).
struct FlipEntry {
    signed char start[2];   // 1 = start at the far edge of that axis (times size-1)
    signed char step[2];    // +1 / -1 per output pixel along the axis
    unsigned char swap;     // 1 = output x walks the source y axis
};

bool m2d_CheckHeader(const char* hdr, unsigned int magic);       // 0x020b7378  magic + BOM 0xFEFF
ClipRect m2d_Clip(Point pos, Point size, const ClipRect* bounds); // 0x020b7488
const FlipEntry* m2d_GetFlipEntry(int idx);                       // 0x020b76bc
Point m2d_FlipStart(const Point* size, const FlipEntry* e);              // 0x020b76d0

class Surface {
public:
    int unk0, unk4;             // +0
    ClipRect clip;              // +8
    unsigned short* pixels;     // +0x10
    short stride;               // +0x14 pixels per row
    short height;               // +0x16 power of two: rows wrap (y & (height-1))
    void fillRect(Point pos, Point size, unsigned short color);                // 0x020b73b8
    unsigned short* row(short y);                                              // 0x020b7508
};

extern "C" void blit(Surface* self, Point pos, detail::Texture* const* const* tex);
extern "C" void blitTransformed(Surface* self, Point pos, Point size, detail::Texture* const* const* tex, Point start, const FlipEntry* xf);

}}
