// ntmv::m2d Page / Pane / Picture + layout parsers. Owner: DecompM2d.M2dPane.
// Carved extent: 0x020b5578..0x020b5ba4
#define EXTERN_C_DECL extern "C"

#include "window.h"
#include "surface.h"
#include "../region.h"

extern "C" void _ZN4ntmv3m2d16m2d_GetFlipEntryEi(...);
extern "C" void _ZN4ntmv3m2d13m2d_FlipStartEPKNS0_5PointEPKNS0_9FlipEntryE(
    ntmv::m2d::Point*, const ntmv::m2d::Point*, const ntmv::m2d::FlipEntry*);
extern "C" void blitTransformed(
    ntmv::m2d::Surface*, const ntmv::m2d::Point*, const ntmv::m2d::Point*,
    ntmv::m2d::detail::Texture* const* const*, const ntmv::m2d::Point*,
    const ntmv::m2d::FlipEntry*);
extern "C" void _ZN4ntmv3m2d4Pane13resetChildrenEv(...);
extern "C" ntmv::m2d::Pane* _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(ntmv::m2d::Pane*, const ntmv::m2d::PaneDesc*);
extern "C" void _ZN4ntmv3m2d11destroyPaneEPNS0_9AllocatorEPNS0_4PaneE(...);

extern "C" const char data_02126a60[];
extern "C" const char data_02126a98[];
extern "C" void* data_02126a88[];
extern "C" void* data_02126ac4[];
namespace ntmv { namespace m2d {
// Geometry and picture settings in a layout-file pane section.
struct PaneDesc {
    unsigned char header[8];
    short x, y, w, h;
    unsigned short texture;
    unsigned char flip;
};
struct PictureTextureTable { unsigned count; void* entries; };
struct PictureResourceContext { unsigned char header[12]; PictureTextureTable* textures; };
static inline void Pane_clear(Pane* p) {
    *(void***)p = data_02126a88;
    p->x = 0; p->y = 0; p->ax = 0; p->ay = 0; p->w = 0; p->h = 0;
}
}}

namespace ntmv { namespace m2d {

// Forward declarations
void* m2d_allocKidsArray(Allocator* a, unsigned count);
void  freeKids(Allocator* a, void** p);
void  destroyPane(Allocator* a, Pane* p);

// 1. rom: 0x020b5578 _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE
extern "C" Pane* _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(Pane* self, const PaneDesc* desc) {
    Pane_clear(self);
    _ZN4ntmv3m2d4Pane13resetChildrenEv(self);
    self->x = desc->x; self->y = desc->y; self->w = desc->w; self->h = desc->h;
    return self;
}

// 2. rom: 0x020b55d8 _ZN4ntmv3m2d4PaneC1EPKNS0_8PaneDescE
extern "C" Pane* _ZN4ntmv3m2d4PaneC1EPKNS0_8PaneDescE(Pane* self, const PaneDesc* desc) {
    Pane_clear(self);
    _ZN4ntmv3m2d4Pane13resetChildrenEv(self);
    self->x = desc->x; self->y = desc->y; self->w = desc->w; self->h = desc->h;
    return self;
}

// 3. rom: 0x020b5638 _ZN4ntmv3m2d4Pane13resetChildrenEv
void Pane::resetChildren() {
    flag = 0;
    parent = 0;
    kids = 0;
    nkids = 0;
    cap = 0;
}

// 4. rom: 0x020b5654 _ZN4ntmv3m2d4Pane7destroyEPNS0_9AllocatorE
void Pane::destroy(Allocator* a) {
    for (int i = 0; i < nkids; i++)
        destroyPane(a, kids[i]);
    freeKids(a, (void**)kids);
}

// 5. rom: 0x020b56a0 _ZN4ntmv3m2d8freeKidsEPNS0_9AllocatorEPPv
void freeKids(Allocator* a, void** p) {
    if (p) m2d_heapFree(a->heap, p);
}

// 6. rom: 0x020b56b8 _ZN4ntmv3m2d4Pane9allocKidsEPNS0_9AllocatorEt
void Pane::allocKids(Allocator* a, unsigned short n) {
    kids = (Pane**)m2d_allocKidsArray(a, n);
    cap = n;
}

// 7. rom: 0x020b56dc _ZN4ntmv3m2d18m2d_allocKidsArrayEPNS0_9AllocatorEj
void* m2d_allocKidsArray(Allocator* a, unsigned count) {
    unsigned long n = count ? count : 1;
    void** p = (void**)m2d_heapAlloc(a->heap, n * 4);
    if (!p) return 0;
    typedef void* Element;
    for (unsigned int i = 0; i < count; i++) new (&p[i]) Element(0);
    return p;
}

// 8. rom: 0x020b5728 _ZN4ntmv3m2d4Pane8addChildEPS1_
void Pane::addChild(Pane* c) {
    kids[nkids++] = c;
    c->parent = this;
}

// 9. rom: 0x020b5744 _ZN4ntmv3m2d4Pane15updatePositionsEPvPKNS0_5PointE
void Pane::updatePositions(void* ctx, const Point* origin) {
    Point initial;
    volatile Point* copied = &initial;
    const volatile Point* source = origin;
    copied->x = source->x;
    copied->y = source->y;
    calcAbsPos(ctx, &initial);
    for (int i = 0; i < nkids; ++i) {
        Point childOrigin;
        childOrigin.x = ax; childOrigin.y = ay;
        kids[i]->updatePositions(ctx, &childOrigin);
    }
}

// 10. rom: 0x020b57c8 ntmv_m2d_Pane_vf02
extern "C" void ntmv_m2d_Pane_vf02(Pane* self, void* ctx, const Point* origin) {
    int x = self->x, y = self->y;
    volatile short& ax = self->ax;
    volatile short& ay = self->ay;
    ax = (short)x; ay = (short)y;
    const volatile Point* p = origin;
    int oy = p->y, ox = p->x;
    ax = (short)(x + ox); ay = (short)(y + oy);
}

// 11. rom: 0x020b57f4 _ZN4ntmv3m2d4Pane8drawTreeEPv
void Pane::drawTree(void* ctx) {
    draw(ctx);
    for (int i = 0; i < nkids; i++)
        kids[i]->drawTree(ctx);
}

// 12. rom: 0x020b5840 _ZN4ntmv3m2d4Pane4drawEPv
extern "C" void _ZN4ntmv3m2d4Pane4drawEPv(Pane*, void*) {}

// 13. rom: 0x020b5844 _ZN4ntmv3m2d4Pane11getTypeNameEv
extern "C" const char* _ZN4ntmv3m2d4Pane11getTypeNameEv(Pane*) { return data_02126a60; }

// 14. rom: 0x020b5850 _ZN4ntmv3m2d7PictureC2EPKNS0_8PaneDescEPKv
extern "C" Picture* _ZN4ntmv3m2d7PictureC2EPKNS0_8PaneDescEPKv(Picture* self, const PaneDesc* desc, const PictureResourceContext* ctx) {
    _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(self, desc);
    *(void***)self = data_02126ac4;
    self->tex = 0;
    self->tex = (char*)ctx->textures->entries + desc->texture * 4;
    self->pal = desc->flip;
    return self;
}

// 15. rom: 0x020b589c ntmv_m2d_Picture_vf03
extern "C" void ntmv_m2d_Picture_vf03(Picture* self, void* ctx) {
    Point size;
    detail::Texture* texture = *(detail::Texture**)self->tex;
    short h = texture->h, w = texture->w;
    size.x = w; size.y = h;
    const FlipEntry* entry = m2d_GetFlipEntry(self->pal);
    Point start;
    start.x = 0; start.y = 0;
    _ZN4ntmv3m2d13m2d_FlipStartEPKNS0_5PointEPKNS0_9FlipEntryE(&start, &size, entry);

    // Point values are passed as caller-owned copies in this C++ ABI.
    Point pos, copiedSize, copiedStart;
    Point* dstart = &copiedStart;
    const Point* sstart = &start;
    int sx = sstart->x, sy = sstart->y;
    dstart->x = sx; dstart->y = sy;
    Point* dsize = &copiedSize;
    const Point* ssize = &size;
    int sw = ssize->x, sh = ssize->y;
    dsize->x = sw; dsize->y = sh;
    pos.x = self->ax; pos.y = self->ay;
    ::blitTransformed((Surface*)ctx, &pos, &copiedSize,
                      (detail::Texture* const* const*)&self->tex, &copiedStart, entry);
}

// 16. rom: 0x020b5944 _ZN4ntmv3m2d7Picture11getTypeNameEv
extern "C" const char* _ZN4ntmv3m2d7Picture11getTypeNameEv(Picture*) { return data_02126a98; }

// 17. rom: 0x020b5950 _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E
extern "C" void _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E(Point* a, Point* b, const Point* pos, const Point* size, const void* ins) {
    const Insets* in = (const Insets*)ins;
    a->x = pos->x;
    a->y = pos->y;
    b->x = (short)(size->x - in->right);
    b->y = in->top;
}

// 18. rom: 0x020b5984 _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE
Point m2d_rgn5984(const Point* b, const Point* size, const FlipEntry* e) {
    (void)b;
    return m2d_FlipStart(size, e);
}

// 19. rom: 0x020b5998 m2d_rgn5998
extern "C" void m2d_rgn5998(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins)
{
    int px = p->x, sx = s->x, right = ins->right, py = p->y;
    d1->x = (short)(px + sx - right); d1->y = (short)py;
    d2->x = ins->right; d2->y = (short)(s->y - ins->bottom);
}

// 20. rom: 0x020b59dc m2d_rgn59dc
extern "C" Point m2d_rgn59dc(const Point* b, const Point* size, const FlipEntry* e) {
    Point out;
    short* o = &out.x;
    const short* s = &size->x;
    int k = e->swap ? 1 : 0;
    int j = (k + 1) % 2;
    o[k] = (short)(e->start[k] * (s[k] - 1));
    o[j] = (short)(e->start[j] * (s[j] - 1));
    return out;
}

// 21. rom: 0x020b5a34 m2d_rgn5a34
extern "C" void m2d_rgn5a34(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins) {
    int py = p->y, top = ins->top, px = p->x, sy = s->y;
    d1->x = (short)px; d1->y = (short)(py + top);
    d2->x = ins->left; d2->y = (short)(s->y - ins->top);
}

// 22. rom: 0x020b5a70 m2d_rgn5a70
extern "C" Point m2d_rgn5a70(const Point* b, const Point* size, const FlipEntry* e) {
    Point out;
    short* o = &out.x;
    int originStep;
    const short* s = &size->x;
    int k = e->swap ? 1 : 0;
    int j = (k + 1) % 2;
    o[k] = (short)(e->start[k] * (s[k] - 1));
    originStep = e->start[j] + e->step[j];
    o[j] = originStep * (s[j] - 1) - (b->y - 1) * e->step[j];
    return out;
}

// 23. rom: 0x020b5ae4 m2d_rgn5ae4
extern "C" void m2d_rgn5ae4(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins) {
    int py = p->y, sy = s->y, bottom = ins->bottom, px = p->x, left = ins->left;
    int sum = py + sy;
    int y = sum - bottom;
    int x = px + left;
    d1->x = (short)x; d1->y = (short)y;
    d2->x = (short)(s->x - ins->left); d2->y = ins->bottom;
}

// 24. rom: 0x020b5b30 m2d_rgn5b30
extern "C" Point m2d_rgn5b30(const Point* b, const Point* size, const FlipEntry* e) {
    Point out;
    short* o = &out.x;
    const short* s = &size->x;
    int k = e->swap ? 1 : 0, j = (k + 1) % 2;
    int step = e->step[k], start = e->start[k];
    o[k] = (short)((start + step) * (s[k] - 1) - (b->x - 1) * step);
    o[j] = (short)(e->start[j] * (s[j] - 1));
    return out;
}

}}
