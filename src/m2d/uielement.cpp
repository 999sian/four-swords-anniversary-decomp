// rom: 0x020b7c50 _ZN4ntmv3m2d9UIElementC2Ev
// rom: 0x020b7c80 _ZN4ntmv3m2d9UIElementC2ENS0_5PointES2_
// rom: 0x020b7cd0 _ZN4ntmv3m2d9UIElement4vf00EPNS0_9AllocatorE
// rom: 0x020b7cd4 _ZN4ntmv3m2d9UIElement4vf01EPNS0_10ObjContextENS0_5PointE
// rom: 0x020b7d08 _ZN4ntmv3m2d9UIElement10isOnScreenEv
// rom: 0x020b7d74 _ZN4ntmv3m2d9UIElement9updateAbsENS0_5PointE
// rom: 0x020b7db4 contains
// rom: 0x020b7e48 _ZN4ntmv3m2d9UIElement6setPosENS0_5PointE
// rom: 0x020b7e5c _ZN4ntmv3m2d9UIElement7setSizeENS0_5PointE
// rom: 0x020b7e70 _ZN4ntmv3m2d9UIElement10setVisibleEi
// rom: 0x020b7e94 _ZN4ntmv3m2d9UIElement13updatePressedENS0_5PointE
// rom: 0x020b7ef8 _ZNK4ntmv3m2d9UIElement9getOriginEv
//
// Carved unit 0x020b7c50-0x020b7f28 (dsd/arm9/delinks.txt), in ROM order.  The UIElement
// vtable is ROM data outside this unit (data_02126d08 is its address point), so this file must
// not emit one: the constructors and the five virtual members are written as C-linkage
// functions under their Itanium names, which keeps mwcc from seeing a key-function definition
// (and from emitting a C1 copy of each constructor).  contains is exported as plain `contains`,
// the name the rest of the image calls it by.
#define EXTERN_C_DECL extern "C"

#include "uielement.h"

using namespace ntmv::m2d;

extern "C" void* data_02126d08[];                   // UIElement vtable address point
extern "C" bool contains(UIElement* self, Point p);

// The ROM keeps the zero-fill stores even though the (pos,size) ctor immediately overwrites
// four of them, so the clear must live in its own inlined helper: mwcc does not run
// dead-store elimination across the inline boundary.
static inline void UIElement_clear(UIElement* e) {
    *(void***)e = data_02126d08;
    e->x = 0; e->y = 0; e->w = 0; e->h = 0; e->ax = 0; e->ay = 0;
    e->flags.all = 0;
}

// UIElement::UIElement()
extern "C" UIElement* _ZN4ntmv3m2d9UIElementC2Ev(UIElement* e) { UIElement_clear(e); return e; }

// UIElement::UIElement(Point pos, Point size)
// Point's copy constructor makes the C ABI pass pointers to caller-owned copies.
extern "C" UIElement* _ZN4ntmv3m2d9UIElementC2ENS0_5PointES2_(UIElement* e, Point* pos, Point* size) {
    UIElement_clear(e);
    e->x = pos->x; e->y = pos->y; e->w = size->x; e->h = size->y;
    return e;
}

// virtual void UIElement::vf00(Allocator*)
extern "C" void _ZN4ntmv3m2d9UIElement4vf00EPNS0_9AllocatorE(UIElement*, Allocator*) {}

// virtual void UIElement::vf01(ObjContext*, Point org)
extern "C" void _ZN4ntmv3m2d9UIElement4vf01EPNS0_10ObjContextENS0_5PointE(UIElement* e, ObjContext*, Point org) {
    if (e->flags.b.hidden) return;
    e->applyOrigin(org);
}

namespace ntmv { namespace m2d {

int UIElement::isOnScreen() {
    Point p = getOrigin();
    return p.x < 256 && p.y < 192 && p.x + w > 0 && p.y + h > 0;
}

int UIElement::updateAbs(Point org) {
    if (flags.b.hidden) return 0;
    applyOrigin(org);
    return isOnScreen();
}

}}

// Box hit test.  The by-value Point is what gives the ROM its stack copy read back through a
// pointer; `top` is passed separately while the left edge is re-read from the origin.
static inline bool m2d_inBox(const Point& o, short top, short right, short bottom, Point p)
{
    return o.x <= p.x && p.x <= right && top <= p.y && p.y <= bottom;
}

// rom: 0x020b7db4 contains
extern "C" bool contains(UIElement* self, Point p)
{
    if (self->flags.b.hidden) return false;
    short w = self->w, h = self->h;
    Point o = self->getOrigin();
    short top = o.y;
    short right = o.x + w;
    short bottom = top + h;
    return m2d_inBox(o, top, right, bottom, p);
}

// virtual void UIElement::setPos(Point)
extern "C" void _ZN4ntmv3m2d9UIElement6setPosENS0_5PointE(UIElement* e, Point p) { e->x = p.x; e->y = p.y; }
// virtual void UIElement::setSize(Point)
extern "C" void _ZN4ntmv3m2d9UIElement7setSizeENS0_5PointE(UIElement* e, Point p) { e->w = p.x; e->h = p.y; }
// virtual void UIElement::setVisible(int)
extern "C" void _ZN4ntmv3m2d9UIElement10setVisibleEi(UIElement* e, int visible) { e->flags.b.hidden = (visible == 0); }

namespace ntmv { namespace m2d {

void UIElement::updatePressed(Point p) {
    if (flags.b.hidden) return;
    if (flags.b.disabled) return;
    flags.b.pressed = ::contains(this, p);
}

Point UIElement::getOrigin() const {
    Point p;
    short yy = ay - h / 2;   // ay first, ax stored first: see applyOrigin in uielement.h
    short xx = ax - w / 2;
    p.x = xx;
    p.y = yy;
    return p;
}

}}
