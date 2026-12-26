// ntmv::m2d software 16-bit surface (ARGB1555, bit 15 = opaque) that panes draw into. Owner: M2dRes.
// Methods live in texelpicker.cpp (clip / row / fill / texture blits over detail::TexelPicker).
#pragma once
#include "m2d.h"
#include "resource.h"
#include "draw_context.h"
inline void* operator new(unsigned long, void* p) throw() { return p; }   // placement new (mwcc null-checks it)
namespace ntmv { namespace m2d {

// 5-byte entry of the flip/rotate table at 0x02126c4c (6 entries: identity, hflip, vflip, ...).
struct FlipEntry {
    signed char start[2];   // 1 = start at the far edge of that axis (times size-1)
    signed char step[2];    // +1 / -1 per output pixel along the axis
    unsigned char swap;     // 1 = output x walks the source y axis
};

// Entries of the flip/rotate table (m2d_GetFlipEntry)
enum {
    FLIP_NONE,
    FLIP_HORIZONTAL,
    FLIP_VERTICAL,
    FLIP_ROTATE_CW,         // 90 degrees clockwise
    FLIP_BOTH,              // 180 degrees
    FLIP_ROTATE_CCW         // 90 degrees counterclockwise
};

// Indexed by transformed texture axis; copies ordinary Point values at the call boundary.
struct BlitCoordinates {
    short v[2];
    BlitCoordinates() {}
    BlitCoordinates(const Point& p) { v[0] = p.x; v[1] = p.y; }
    BlitCoordinates(const BlitCoordinates& p) { v[0] = p.v[0]; v[1] = p.v[1]; }
};

enum { PIXEL_OPAQUE = 0x8000 };   // alpha bit of an ARGB1555 pixel

bool m2d_CheckHeader(const char* hdr, unsigned int magic);       // 0x020b7378  magic + BOM 0xFEFF
ClipRect m2d_Clip(Point pos, Point size, const ClipRect* bounds); // 0x020b7488
const FlipEntry* m2d_GetFlipEntry(int idx);                       // 0x020b76bc
extern "C" void _ZN4ntmv3m2d13m2d_FlipStartEPKNS0_5PointEPKNS0_9FlipEntryE(BlitCoordinates* out, const BlitCoordinates* size, const FlipEntry* e); // 0x020b76d0

extern "C" void blit(Surface* self, Point pos, detail::Texture* const* const* tex);
extern "C" void blitTransformed(Surface*, Point, Point, detail::Texture* const* const*, BlitCoordinates, const FlipEntry*);

}}
