#pragma once
struct NNSG2dFont;
namespace ntmv { namespace m2d {
struct Point;
struct Page;
// half-open [x0,x1) x [y0,y1). Non-trivial copy ctor: returned via hidden pointer like Point.
struct ClipRect {
    short x0, y0, x1, y1;
    ClipRect() {}
    ClipRect(short a, short b, short c, short d) { x0=a; y0=b; x1=c; y1=d; }
    ClipRect(const ClipRect& o) { x0 = o.x0; y0 = o.y0; x1 = o.x1; y1 = o.y1; }
};

struct SurfaceBounds {
    short x, y, w, h;
    SurfaceBounds() {}
    SurfaceBounds(short ox, short oy, short ow, short oh) { x = ox; y = oy; w = ow; h = oh; }
};
class Surface {
public:
    SurfaceBounds bounds;       // +0
    ClipRect clip;              // +8
    unsigned short* pixels;     // +0x10
    short stride;               // +0x14 pixels per row
    short height;               // +0x16 power of two: rows wrap (y & (height-1))
    void fillRect(Point pos, Point size, unsigned short color);                // 0x020b73b8
    unsigned short* row(short y);                                              // 0x020b7508
};

struct AlphaState {
    Surface surface;                    // +0x00..0x17
    NNSG2dFont* const* fonts;          // +0x18, size-selected fonts
    Page* page;                         // +0x1c
    unsigned char flag;                 // +0x20
};
void m2d_AlphaStateInit(AlphaState*);
NNSG2dFont* m2d_AlphaStatePick(const AlphaState*, unsigned int);
} }
