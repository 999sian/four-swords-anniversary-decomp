// rom: 0x020b7f28 _ZN4ntmv3m2d8UIStaticC2Ev
// rom: 0x020b7f50 _ZN4ntmv3m2d8UIStaticC1Ev
// rom: 0x020b7f78 UIStatic4init
// rom: 0x020b7fa0 _ZN4ntmv3m2d8UIStatic4vf01EPNS0_10ObjContextENS0_5PointE
// rom: 0x020b7fec UIStatic8setFrame
// rom: 0x020b8004 UIStatic10resetScale
// rom: 0x020b8020 _ZN4ntmv3m2d7UIPanelC2Ev
// rom: 0x020b804c _ZN4ntmv3m2d7UIPanelC1Ev
// rom: 0x020b8078 UIPanel4init
// rom: 0x020b80ec func_020b80ec
// rom: 0x020b8138 _ZN4ntmv3m2d7UIPanel4vf00EPNS0_9AllocatorE
// rom: 0x020b8190 _ZN4ntmv3m2d13m2d_freeArrayIPNS0_9UIElementEEEvPNS0_9AllocatorEPT_
// rom: 0x020b81a8 _ZN4ntmv3m2d15m2d_freeElementINS0_9UIElementEEEvPNS0_9AllocatorEPT_
// rom: 0x020b81dc _ZN4ntmv3m2d7UIPanel4vf01EPNS0_10ObjContextENS0_5PointE
// rom: 0x020b826c _ZN4ntmv3m2d9ObjButtonC2Ev
// rom: 0x020b829c _ZN4ntmv3m2d9ObjButtonC1Ev
// rom: 0x020b82cc ObjButton4init
// rom: 0x020b82f4 _ZN4ntmv3m2d9ObjButton4vf01EPNS0_10ObjContextENS0_5PointE
// rom: 0x020b8384 ObjButton4tick
// rom: 0x020b8398 _ZN4ntmv3m2d11m2d_hitTestEPPNS0_9UIElementEiPNS0_5PointE
// rom: 0x020b8408 _ZN4ntmv3m2d12ScrollButtonC2Ev
// rom: 0x020b8440 ScrollButton4init
// rom: 0x020b8528 _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE
// rom: 0x020b8554 ScrollButton11handleInput
// rom: 0x020b86b8 ScrollButton16setArrowsPressed
// rom: 0x020b86f4 ScrollButton9setOffset
// rom: 0x020b8760 ScrollButton11tickButtons
// rom: 0x020b8784 _ZN4ntmv3m2d15ScrollIndicatorC2Ev
// rom: 0x020b87b4 ScrollIndicator4init
// rom: 0x020b88b0 _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE
// rom: 0x020b88dc ScrollIndicator6layout
// rom: 0x020b895c ScrollIndicator9setOffset
// rom: 0x020b8964 ScrollIndicator7refresh
// rom: 0x020b89e4 m2d_TocItem_ctor
// rom: 0x020b8a04 m2d_TocItem_free
// rom: 0x020b8a2c _ZN4ntmv3m2d13m2d_freeArrayIPKtEEvPNS0_9AllocatorEPT_
// rom: 0x020b8a44 _ZN4ntmv3m2d13m2d_freeArrayIPKcEEvPNS0_9AllocatorEPT_
// rom: 0x020b8a5c func_020b8a5c
// rom: 0x020b8b68 m2d_newArray
// rom: 0x020b8bb4 m2d_newArray
// rom: 0x020b8c00 m2d_TocData_ctor
// rom: 0x020b8c10 m2d_TocData_free
// rom: 0x020b8c2c m2d_TocItems_free
// rom: 0x020b8c78 m2d_TocData_load
// rom: 0x020b8cbc m2d_TocData_parse
// rom: 0x020b8e28 m2d_TocItems_New
// rom: 0x020b8e88 func_020b8e88
// rom: 0x020b8ef8 m2d_TocItemDefaultChild
//
// ntmv::m2d UI control widgets (owner: DecompM2d.M2dUictl).
//   * UIStatic / UIPanel / ObjButton / ScrollButton / ScrollIndicator -- the UIElement widgets
//     behind vtables 0x02126d40 / 0x02126d7c / 0x02126dbc / 0x02126e00 / 0x02126e28.
//   * The NTMC ("cmtn") table-of-contents loader used by the manual viewer: the chunk walker
//     (0x020b8cbc) resolves the mtc1 rows against the nap1 (ASCII page names) and txp1
//     (UTF-16 titles) string pools into a TocItem array (see tools/formats/ntmanual.py).
//
// Carved unit 0x020b7f28-0x020b8f0c (dsd/arm9/delinks.txt), defined in ROM order.  The five
// vtables are ROM data outside this unit, so this file must not emit them: every constructor
// and every virtual member is a C-linkage function under its Itanium name (no key function is
// ever defined, and only the constructor copies the ROM has are emitted), and the vtable address
// points are referenced by their dsd names.  Everything the rest of the image calls is exported
// under its dsd/arm9/symbols.txt name, including two that file mislabels: 0x020b8528 builds an
// ObjButton but is named UIStatic_New, 0x020b88b0 builds a UIStatic but is named ObjButton_New.
#define EXTERN_C_DECL extern "C"

#include "m2d.h"
#include "uielement.h"
#include "manualtoc.h"
#include "surface.h"   // placement operator new (throw()) + m2d_CheckHeader

extern "C" void _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj(...);

extern "C" void _ZN4ntmv3m2d16m2d_TocItems_NewEPNS0_9AllocatorEj(...);
extern "C" void _ZN4ntmv3m2d12m2d_newArrayIPKtEEPT_PNS0_9AllocatorEj(...);
extern "C" void _ZN4ntmv3m2d12m2d_newArrayIPKcEEPT_PNS0_9AllocatorEj(...);

using namespace ntmv::m2d;

// Same layout as detail::TouchInput: the pad/touch state ScrollButton::handleInput reads
// (touching = pointer down or moving, first = press edge, released = release edge).
namespace ntmv { namespace m2d {
struct ScrollInput { Point pos; unsigned char touching, first, released; };
// One 12 byte mtc1 record (tools/formats/ntmanual.py).
struct TocItemRec {
    unsigned short page, title, shortTitle, childCount, firstChildPage, firstChildTitle;
};
// {x offset of the arrow sprite, ObjManager id table index}
struct ScrollArrowDef { short x; unsigned short id; };
}}

// ---- ROM symbols outside this unit, under the names the image defines them by -----------------
extern "C" void* NNS_FndAllocFromAllocator(Heap* h, unsigned size);    // Heap_alloc
extern "C" void NNS_FndFreeToAllocator(Heap* h, void* p);              // Heap_free
extern "C" int func_020bc2d0(ObjManager* m, int id, int fx, int fy);   // ObjManager_SetPos
extern "C" bool contains(UIElement* e, Point p);                       // UIElement::contains
extern "C" UIElement* _ZN4ntmv3m2d9UIElementC2Ev(UIElement* e);        // UIElement::UIElement()
extern "C" void* data_02126d48[];                                      // UIStatic vtable address point
extern "C" void* data_02126d84[];                                      // UIPanel
extern "C" void* data_02126dc4[];                                      // ObjButton
extern "C" void* data_02126e08[];                                      // ScrollButton
extern "C" void* data_02126e30[];                                      // ScrollIndicator
extern "C" const ScrollArrowDef data_020deee0[2];                      // { { 25, 6 }, { -25, 5 } }

// ---- this unit's C-linkage functions, declared ahead of their ROM-order definitions ------------
extern "C" UIElement** func_020b80ec(Allocator* a, unsigned n);        // m2d_newArray<UIElement*>
extern "C" UIPanel* _ZN4ntmv3m2d7UIPanelC2Ev(UIPanel* p);
extern "C" ObjButton* _ZN4ntmv3m2d9ObjButtonC1Ev(ObjButton* b);
extern "C" UIStatic* _ZN4ntmv3m2d8UIStaticC1Ev(UIStatic* s);
extern "C" int _ZN4ntmv3m2d11m2d_hitTestEPPNS0_9UIElementEiPNS0_5PointE(UIElement** elems, int n, Point* p);
extern "C" ObjButton* _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE(Allocator* a);    // ObjButton_New
extern "C" UIStatic* _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(Allocator* a);    // UIStatic_New
extern "C" void func_020b8a5c(TocItem* t, const TocItemRec* rec, const char* nap, const char* txp,
                              Allocator* a);                           // m2d_TocItem_fill

namespace ntmv { namespace m2d {

// ---- generic helpers -------------------------------------------------------------------------
// (n ? n : 1) elements, zero filled -- instantiated for const char**, const u16* (0x020b8b68,
// 0x020b8bb4); the UIElement* copy is func_020b80ec below.  Same source shape as ItemsPanel's.
template <class T> T* m2d_newArray(Allocator* a, unsigned n) {
    T* p = (T*)NNS_FndAllocFromAllocator(a->heap, (n ? n : 1) * sizeof(T));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) new (&p[i]) T(0);
    return p;
}
template <class T> void m2d_freeArray(Allocator* a, T* p) {
    if (p) NNS_FndFreeToAllocator(a->heap, p);
}
// destroy one heap element: virtual vf00(destroy) then free
template <class T> void m2d_freeElement(Allocator* a, T* p) {
    if (!p) return;
    p->vf00(a);
    NNS_FndFreeToAllocator(a->heap, p);
}

}}

// ---- UIStatic --------------------------------------------------------------------------------
// UIStatic::UIStatic(): the ROM keeps both constructor copies.
extern "C" UIStatic* _ZN4ntmv3m2d8UIStaticC2Ev(UIStatic* s) {
    _ZN4ntmv3m2d9UIElementC2Ev(s);
    *(void***)s = data_02126d48;
    s->id = -1;
    return s;
}
extern "C" UIStatic* _ZN4ntmv3m2d8UIStaticC1Ev(UIStatic* s) {
    _ZN4ntmv3m2d9UIElementC2Ev(s);
    *(void***)s = data_02126d48;
    s->id = -1;
    return s;
}

namespace ntmv { namespace m2d {
void UIStatic::init(Point* pos, Point* size, int id) {
    x = pos->x; y = pos->y;
    w = size->x; h = size->y;
    this->id = id;
}
}}

// virtual void UIStatic::vf01(ObjContext*, Point org)
extern "C" void _ZN4ntmv3m2d8UIStatic4vf01EPNS0_10ObjContextENS0_5PointE(UIStatic* s, ObjContext* ctx, Point org) {
    if (!s->updateAbs(org)) return;
    func_020bc2d0(ctx->mgr, s->id, s->ax << 12, s->ay << 12);
}

namespace ntmv { namespace m2d {
void UIStatic::setFrame(ObjManager* m, int frame) { ObjManager_SetFrame(m, id, frame); }

void UIStatic::resetScale(ObjManager* m) { ObjManager_SetScale(m, id, 0x1000); }
}}

// ---- UIPanel ---------------------------------------------------------------------------------
// UIPanel::UIPanel(): the ROM keeps both constructor copies.
extern "C" UIPanel* _ZN4ntmv3m2d7UIPanelC2Ev(UIPanel* p) {
    _ZN4ntmv3m2d9UIElementC2Ev(p);
    *(void***)p = data_02126d84;
    p->children = 0;
    p->count = 0;
    return p;
}
extern "C" UIPanel* _ZN4ntmv3m2d7UIPanelC1Ev(UIPanel* p) {
    _ZN4ntmv3m2d9UIElementC2Ev(p);
    *(void***)p = data_02126d84;
    p->children = 0;
    p->count = 0;
    return p;
}

namespace ntmv { namespace m2d {
void UIPanel::init(Allocator* a, UIElement** kids, int n, const Point* pos, const Point* size) {
    children = func_020b80ec(a, n);
    count = n;
    for (int i = 0; i < n; i++) children[i] = kids[i];
    x = pos->x; y = pos->y;
    w = size->x; h = size->y;
}
}}

// m2d_newArray<UIElement*>
extern "C" UIElement** func_020b80ec(Allocator* a, unsigned n) {
    UIElement** p = (UIElement**)NNS_FndAllocFromAllocator(a->heap, (n ? n : 1) * sizeof(UIElement*));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) new (&p[i]) UIElement*(0);
    return p;
}

// virtual void UIPanel::vf00(Allocator*)
extern "C" void _ZN4ntmv3m2d7UIPanel4vf00EPNS0_9AllocatorE(UIPanel* p, Allocator* a) {
    for (int i = 0; i < (unsigned short)p->count; i++) m2d_freeElement(a, p->children[i]);
    m2d_freeArray(a, p->children);
    p->UIElement::vf00(a);
}

// virtual void UIPanel::vf01(ObjContext*, Point org)
extern "C" void _ZN4ntmv3m2d7UIPanel4vf01EPNS0_10ObjContextENS0_5PointE(UIPanel* panel, ObjContext* ctx, Point org) {
    if (panel->flags.b.hidden) return;
    // the ROM's schedule comes from staging both sums in a Point local before the stores
    Point p;
    p.x = org.x + panel->x;
    p.y = org.y + panel->y;
    panel->ax = p.x;
    panel->ay = p.y;
    // ax/ay are the panel's absolute position and sit next to each other (+12/+14), so the
    // children get that pair as a Point (the ROM copies it through Point's copy ctor).
    for (int i = 0; i < (unsigned short)panel->count; i++)
        panel->children[i]->vf01(ctx, *(Point*)&panel->ax);
}

// ---- ObjButton -------------------------------------------------------------------------------
// ObjButton::ObjButton(): the ROM keeps both constructor copies.
extern "C" ObjButton* _ZN4ntmv3m2d9ObjButtonC2Ev(ObjButton* b) {
    _ZN4ntmv3m2d9UIElementC2Ev(b);
    *(void***)b = data_02126dc4;
    b->id = -1;
    b->pressTimer = 0;
    return b;
}
extern "C" ObjButton* _ZN4ntmv3m2d9ObjButtonC1Ev(ObjButton* b) {
    _ZN4ntmv3m2d9UIElementC2Ev(b);
    *(void***)b = data_02126dc4;
    b->id = -1;
    b->pressTimer = 0;
    return b;
}

namespace ntmv { namespace m2d {
void ObjButton::init(Point* pos, Point* size, int id) {
    x = pos->x; y = pos->y;
    w = size->x; h = size->y;
    this->id = id;
}
}}

// virtual void ObjButton::vf01(ObjContext*, Point org)
extern "C" void _ZN4ntmv3m2d9ObjButton4vf01EPNS0_10ObjContextENS0_5PointE(ObjButton* b, ObjContext* ctx, Point org) {
    if (!b->updateAbs(org)) return;
    int frame = 0;
    if (b->pressTimer != 0) frame = 1;
    // the disabled arm is a trailing else on the inverted test: that is the shape the ROM's block
    // layout (branch to the `mov r2,#2` tail) comes from
    else if (!b->flags.b.disabled) {
        if (b->flags.b.pressed) frame = 1;
    } else frame = 2;
    ObjManager_SetFrame(ctx->mgr, b->id, frame);
    func_020bc2d0(ctx->mgr, b->id, b->ax << 12, b->ay << 12);
}

namespace ntmv { namespace m2d {
void ObjButton::tick() {
    if (pressTimer != 0) pressTimer--;
}
}}

// m2d_hitTest: index of the first element containing *p, or -1.  The ROM keeps two copies of
// this body (here and func_020b8e88 at the end of the unit).
extern "C" int _ZN4ntmv3m2d11m2d_hitTestEPPNS0_9UIElementEiPNS0_5PointE(UIElement** elems, int n, Point* p) {
    for (short i = 0; i < n; i++)
        if (contains(elems[i], *p)) return i;
    return -1;
}

// ---- ScrollButton ----------------------------------------------------------------------------
// ScrollButton::ScrollButton()
extern "C" ScrollButton* _ZN4ntmv3m2d12ScrollButtonC2Ev(ScrollButton* s) {
    _ZN4ntmv3m2d7UIPanelC2Ev(s);
    *(void***)s = data_02126e08;
    s->focused = -1;
    s->total = 0;
    s->visible = 0;
    s->offset = 0;
    return s;
}

namespace ntmv { namespace m2d {
void ScrollButton::init(Allocator* a, ObjManager* m, Point* pos, short visible) {
    ObjButton* arrows[2];
    for (int i = 0; i < 2; i++) {
        ObjButton* b = _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE(a);
        Point p;
        Point s;
        s.x = 51; s.y = 20;
        p.y = 0; p.x = data_020deee0[i].x;
        b->init(&p, &s, ObjManager_AllocId(m, data_020deee0[i].id));
        arrows[i] = b;
    }
    Point panelPos;
    Point panelSize;
    panelSize.x = 101; panelSize.y = 20;
    panelPos.x = pos->x; panelPos.y = pos->y;
    UIPanel::init(a, (UIElement**)arrows, 2, &panelPos, &panelSize);
    this->visible = visible;
}
}}

// ObjButton_New (dsd's symbols.txt names it UIStatic_New)
extern "C" ObjButton* _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE(Allocator* a) {
    void* p = NNS_FndAllocFromAllocator(a->heap, sizeof(ObjButton));
    return p ? new (p) ObjButton : 0;
}

namespace ntmv { namespace m2d {

int ScrollButton::handleInput(short* result, const ScrollInput* in) {
    int hit = 0;
    if (flags.b.hidden) return hit;
    *result = 0;
    if (in->touching) {
        if (in->first) {
            Point pt;
            pt = in->pos;
            int idx = _ZN4ntmv3m2d11m2d_hitTestEPPNS0_9UIElementEiPNS0_5PointE(children, (unsigned short)count, &pt);
            if (idx != -1) {
                hit = 1;
                if (!children[idx]->flags.b.disabled) focused = idx;
            }
        }
        if (focused != -1) {
            hit = 1;
            if (!children[focused]->flags.b.disabled) {
                Point pt;
                pt = in->pos;
                children[focused]->updatePressed(in->pos);
                if (children[focused]->flags.b.pressed) {
                    *result = 1;
                    ((unsigned char*)result)[2] = (focused == 1);
                    ((unsigned char*)result)[3] = (focused == 0);
                }
            }
        }
    } else if (in->released && focused != -1) {
        children[focused]->flags.b.pressed = 0;
        focused = -1;
        hit = 1;
    }
    return hit;
}

void ScrollButton::setArrowsPressed(bool a, bool b) {
    children[1]->flags.b.pressed = a;
    children[0]->flags.b.pressed = b;
}

void ScrollButton::setOffset(int offset) {
    this->offset = offset;
    children[1]->flags.b.disabled = (this->offset <= 0);
    children[0]->flags.b.disabled = (this->offset + visible >= total);
}

void ScrollButton::tickButtons() {
    ((ObjButton*)children[1])->tick();
    ((ObjButton*)children[0])->tick();
}

}}

// ---- ScrollIndicator -------------------------------------------------------------------------
// ScrollIndicator::ScrollIndicator()
extern "C" ScrollIndicator* _ZN4ntmv3m2d15ScrollIndicatorC2Ev(ScrollIndicator* s) {
    _ZN4ntmv3m2d7UIPanelC2Ev(s);
    *(void***)s = data_02126e30;
    s->total = 0;
    s->visible = 0;
    s->offset = 0;
    return s;
}

namespace ntmv { namespace m2d {
void ScrollIndicator::init(Allocator* a, ObjManager* m, Point* pos, short height, short visible,
                           const unsigned short* ids) {
    UIStatic* marks[2];
    for (int i = 0; i < 2; i++) {
        UIStatic* s = _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(a);
        Point p;
        Point size;
        size.x = 13; size.y = 8;
        p.x = 0; p.y = 0;
        s->init(&p, &size, ObjManager_AllocId(m, ids[i]));
        marks[i] = s;
    }
    Point panelPos;
    Point panelSize;
    panelSize.x = 13; panelSize.y = height;
    panelPos.x = pos->x; panelPos.y = pos->y;
    UIPanel::init(a, (UIElement**)marks, 2, &panelPos, &panelSize);
    layout(height);
    this->visible = visible;
    for (int i = 0; i < 2; i++) pad[i] = 8;
}
}}

// UIStatic_New (dsd's symbols.txt names it ObjButton_New)
extern "C" UIStatic* _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(Allocator* a) {
    void* p = NNS_FndAllocFromAllocator(a->heap, sizeof(UIStatic));
    return p ? new (p) UIStatic : 0;
}

namespace ntmv { namespace m2d {

void ScrollIndicator::layout(int height) {
    short offs[2];
    offs[0] = -height / 2 + 6;
    offs[1] = height - height / 2 - 6;
    for (int i = 0; i < 2; i++) {
        Point p;
        p.x = children[i]->x;
        p.y = offs[i];
        children[i]->setPos(p);
    }
}

void ScrollIndicator::setOffset(int offset) { this->offset = offset; }

void ScrollIndicator::refresh(ObjManager* m) {
    ((UIStatic*)children[0])->resetScale(m);
    ((UIStatic*)children[1])->resetScale(m);
    children[0]->setVisible(offset > 0);
    children[1]->setVisible(offset + visible < total);
}

// ---- NTMC table of contents (blocks: mtc1 rows + nap1 page names + txp1 titles) ---------------
void m2d_TocItem_ctor(TocItem* t) {
    t->page = 0;
    t->title = 0;
    t->shortTitle = 0;
    t->childPages = 0;
    t->childTitles = 0;
    t->childCount = 0;
}

void m2d_TocItem_free(TocItem* t, Allocator* a) {
    m2d_freeArray(a, t->childPages);
    m2d_freeArray(a, t->childTitles);
}

}}

// rom: 0x020b8a5c func_020b8a5c
// m2d_TocItem_fill: nap1/txp1 pools: u32 offset table at pool+12, offsets relative to pool+12.
// A pool entry: u32 offset table at pool+12, offsets relative to pool+12.
#define TOC_POOL(p, i) ((p) + 0xc + ((const unsigned*)((p) + 0xc))[i])
extern "C" void func_020b8a5c(TocItem* t, const TocItemRec* rec, const char* nap, const char* txp,
                              Allocator* a)
{
    if (rec->page != 0xffff) t->page = TOC_POOL(nap, rec->page); else t->page = 0;
    t->childCount = rec->childCount;
    t->title = (const unsigned short*)TOC_POOL(txp, rec->title);
    t->shortTitle = (const unsigned short*)TOC_POOL(txp, rec->shortTitle);
    t->childPages = (const char**)m2d_newArray<const unsigned short*>(a, t->childCount);
    t->childTitles = (const unsigned short**)m2d_newArray<const char*>(a, t->childCount);
    unsigned k = rec->firstChildPage;
    int i = 0;
    while (i < t->childCount) { t->childPages[i] = TOC_POOL(nap, k); i++; k++; }
    k = rec->firstChildTitle;
    i = 0;
    while (i < t->childCount) { t->childTitles[i] = (const unsigned short*)TOC_POOL(txp, k); i++; k++; }
}
#undef TOC_POOL

namespace ntmv { namespace m2d {

// The asm fill above calls these by mangled name; keep them instantiated (0x020b8b68, 0x020b8bb4).
template const char** m2d_newArray<const char*>(Allocator* a, unsigned n);
template const unsigned short** m2d_newArray<const unsigned short*>(Allocator* a, unsigned n);

void m2d_TocData_ctor(TocData* t) {
    t->items = 0;
    t->count = 0;
}

void m2d_TocItems_free(Allocator* a, TocItem* items, int n);

void m2d_TocData_free(TocData* t, Allocator* a) {
    m2d_TocItems_free(a, t->items, t->count);
}

void m2d_TocItems_free(Allocator* a, TocItem* items, int n) {
    if (!items) return;
    for (unsigned i = 0; i < (unsigned)n; i++) m2d_TocItem_free(&items[i], a);
    NNS_FndFreeToAllocator(a->heap, items);
}

int m2d_TocData_parse(TocData* t, const char* res, Allocator* a);

int m2d_TocData_load(TocData* t, const char* name, ResourceAccessor* acc, Allocator* a) {
    const void* res = ((ArcResourceAccessor*)acc)->findSub('ntmc', name);
    if (!res) return 0;
    return m2d_TocData_parse(t, (const char*)res, a);
}

TocItem* m2d_TocItems_New(Allocator* a, unsigned n);   // 0x020b8e28, defined below

// rom: 0x020b8cbc m2d_TocData_parse
int m2d_TocData_parse(TocData* t, const char* res, Allocator* a)
{
    if (!m2d_CheckHeader(res, 'NTMC')) return 0;
    unsigned short ver = *(const unsigned short*)(res + 6);
    int major = (ver >> 8) & 0xff;
    ver = ver & 0xff;   // minor, computed ahead of the major test
    if (major != 2 || ver != 0) return 0;
    const char* nap = 0;
    const char* txp = 0;
    const char* chunk = res + *(const unsigned short*)(res + 0xc);
    for (int i = 0; i < *(const unsigned short*)(res + 0xe); i++) {
        switch ((chunk[0] << 24) | (chunk[1] << 16) | (chunk[2] << 8) | chunk[3]) {
        case 'nap1':
            nap = chunk;
            break;
        case 'mtc1':
            t->count = *(const unsigned short*)(chunk + 8);
            t->items = m2d_TocItems_New(a, t->count);
            for (int j = 0; j < t->count; j++)
                func_020b8a5c(&t->items[j], (const TocItemRec*)(chunk + 0xc) + j, nap, txp, a);
            break;
        case 'txp1':
            txp = chunk;
            break;
        }
        chunk += *(const unsigned int*)(chunk + 4);
    }
    return 1;
}

TocItem* m2d_TocItems_New(Allocator* a, unsigned n) {
    unsigned c;
    if (n == 0) c = 1;
    else c = n;
    TocItem* p = (TocItem*)NNS_FndAllocFromAllocator(a->heap, c * sizeof(TocItem));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) {
        TocItem* t = p + i;
        if (t) m2d_TocItem_ctor(t);
    }
    return p;
}

}}

// The ROM's second m2d_hitTest copy (manualtoc calls this one).
extern "C" int func_020b8e88(UIElement** elems, int n, Point* p) {
    for (short i = 0; i < n; i++)
        if (contains(elems[i], *p)) return i;
    return -1;
}

namespace ntmv { namespace m2d {

int m2d_TocItemDefaultChild(const TocItem* item) {
    int v = 0;
    if (item->page) v = -1;
    return v;
}

}}  // namespace ntmv::m2d
