// rom: 0x020ba004 ManualTocPanelC1Ev
// rom: 0x020ba71c m2d_newScrollButton
// rom: 0x020ba748 m2d_newPanel
// rom: 0x020ba774 m2d_newElement
// rom: 0x020ba7e0 m2d_newItemsPanel
// rom: 0x020ba80c ManualTocPanel4vf00
// rom: 0x020ba84c ManualTocPanel4vf01
// rom: 0x020ba948 setToc
// rom: 0x020bac20 selectedRowA
// rom: 0x020bac2c confirmA
// rom: 0x020bac58 selectedRowB
// rom: 0x020bac64 confirmB
// rom: 0x020bac98 setArrowsEnabled
// rom: 0x020ba9a4 handleInput
// rom: 0x020bacb8 update
// rom: 0x020baef4 applyToHw
// rom: 0x020bafb4 refreshRowsA
// rom: 0x020bb080 refreshRowsB
// ManualTocPanel: table-of-contents screen of the digital manual (see manualtoc.h, docs/decomp/m2d_toc.md).
// 0x020ba0d0 builds the five navigation buttons from the 14-byte descriptor tables below, the two
// detail::ItemsPanel lists from the 18-byte ItemsPanelDesc table, the banner and the two bars, and
// lays panelLists / panelA / panelB out; ManualButton_New (0x020b9258) and UIStatic_New (0x020b88b0)
// supply the widgets.  `variant > 64` selects the second 70-byte half of kTocButtons.
#define EXTERN_C_DECL extern "C"

#include "manualtoc.h"
extern "C" void* NNS_FndAllocFromAllocator(ntmv::m2d::Heap*, unsigned);
extern "C" ntmv::m2d::ScrollButton* _ZN4ntmv3m2d12ScrollButtonC2Ev(ntmv::m2d::ScrollButton*);
extern "C" ntmv::m2d::detail::ItemsPanel* _ZN4ntmv3m2d6detail10ItemsPanelC2Ev(ntmv::m2d::detail::ItemsPanel*);
extern "C" ntmv::m2d::UIElement* _ZN4ntmv3m2d9UIElementC2ENS0_5PointES2_(ntmv::m2d::UIElement*, ntmv::m2d::Point*, ntmv::m2d::Point*);
extern "C" void _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi(...);
extern "C" void _ZN4ntmv3m2d16ManualButton_NewEPNS0_9AllocatorE(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel16setArrowsEnabledEb(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel8confirmBEi(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel16setPagerDisabledEii(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel7setModeEi(...);
extern "C" void _ZN4ntmv3m2d12ScrollButton4initEPNS0_9AllocatorEPNS0_10ObjManagerEPNS0_5PointEs(...);
extern "C" void _ZN4ntmv3m2d6detail10ItemsPanel12setItemCountEi(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel8confirmAEi(...);
extern "C" void _ZN4ntmv3m2d8UIStatic8setFrameEPNS0_10ObjManagerEi(...);
extern "C" ntmv::m2d::ScrollButton* _ZN4ntmv3m2d19m2d_newScrollButtonEPNS0_9AllocatorE(ntmv::m2d::Allocator*);
extern "C" void _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_(...);
extern "C" ntmv::m2d::UIPanel* _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(ntmv::m2d::Allocator*);
namespace ntmv { namespace m2d { UIElement* m2d_newElement(Allocator*, Point, Point); }}
extern "C" void _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE(...);
extern "C" void _ZN4ntmv3m2d8UIStatic4initEPNS0_5PointES3_i(...);
extern "C" ntmv::m2d::UIStatic* _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(ntmv::m2d::Allocator*);   // 0x020b88b0 builds a UIStatic
extern "C" void _ZN4ntmv3m2d6detail10ItemsPanel4initEPNS0_9AllocatorEPNS0_10ObjManagerEPKNS0_7TextEnvEPKNS0_14ItemsPanelDescE(...);
extern "C" ntmv::m2d::detail::ItemsPanel* _ZN4ntmv3m2d17m2d_newItemsPanelEPNS0_9AllocatorE(ntmv::m2d::Allocator*);
extern "C" unsigned char data_020def18[];
extern "C" unsigned char data_020def5c[];
extern "C" unsigned char data_020def36[];
extern "C" void func_020bba38(ntmv::m2d::ManualButton* b, const ntmv::m2d::Point* pos, const ntmv::m2d::Point* size, int id, int extra, int item);   // ManualButton::init

extern "C" int _ZN4ntmv3m2d14ManualTocPanel11isScrollingEv(...);

extern "C" int _ZN4ntmv3m2d14ManualTocPanel11handleTouchEPNS0_5PointEPKNS0_10TouchInputE(...);

extern "C" int func_020b94ac(...);

extern "C" void func_020beda0(...);

extern "C" void _ZN4ntmv3m2d14ManualTocPanel12refreshRowsBEv(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel18updateScrollTargetEv(...);

extern "C" ntmv::m2d::UIElement* _ZN4ntmv3m2d9UIElementC2Ev(ntmv::m2d::UIElement*);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel10setFlag172Eh(...);
extern "C" void _ZN4ntmv3m2d17m2d_TocItemGetterEPKNS0_8TocTableEs(...);

extern "C" void _ZN4ntmv3m2d14ManualTocPanel4vf00EPNS0_9AllocatorE(...);
extern "C" void ntmv_m2d_ManualTocPanel_vf01(...);
extern "C" void _ZN4ntmv3m2d9UIElement4vf00EPNS0_9AllocatorE(...);
extern "C" void _ZN4ntmv3m2d9UIElement6setPosENS0_5PointE(...);
extern "C" void _ZN4ntmv3m2d9UIElement7setSizeENS0_5PointE(...);
extern "C" void _ZN4ntmv3m2d9UIElement10setVisibleEi(...);
extern "C" void* data_02126e88[5] = {
    (void*)_ZN4ntmv3m2d14ManualTocPanel4vf00EPNS0_9AllocatorE,
    (void*)ntmv_m2d_ManualTocPanel_vf01,
    (void*)_ZN4ntmv3m2d9UIElement6setPosENS0_5PointE,
    (void*)_ZN4ntmv3m2d9UIElement7setSizeENS0_5PointE,
    (void*)_ZN4ntmv3m2d9UIElement10setVisibleEi
};
extern "C" int _ZN4ntmv3m2d23m2d_TocItemDefaultChildEPKNS0_7TocItemE(...);
extern "C" int scrollStep(...);

extern "C" void _ZN4ntmv3m2d7UIPanelC1Ev(...);
extern "C" bool contains(...);
extern "C" void _ZN4ntmv3m2d9ObjButton4tickEv(...);
inline void* operator new(unsigned long, void* p) { return p; }   // placement new (mwcc null-checks it)
namespace ntmv { namespace m2d {

extern "C" void rebuildChildList(ManualTocPanel*);
extern "C" void updatePager(ManualTocPanel*);
extern "C" int stepNext(ManualTocPanel*);
extern "C" void showBanner(ManualTocPanel*, int);
extern "C" void fillPlain(detail::ItemsPanel*, const ItemRec*, int, short);
extern "C" int func_020b8e88(UIElement** elems, int n, Point* p);   // ROM's own hit-test copy

#define REG_DISPCNT (*(volatile unsigned int*)0x04000000)
#define REG_BGOFS(n) (*(volatile unsigned int*)(0x04000010 + 4 * (n)))   // HOFS | VOFS << 16

extern "C" const unsigned short data_02126efc[];   // L"(---)", shown for empty titles

}}

// ManualTocPanel::ManualTocPanel() under its dsd symbol `ManualTocPanel` (at global scope: inside
// ntmv::m2d the class owns that identifier). mwcc ICEs on an asm constructor.
// rom: 0x020ba004 ManualTocPanel
extern "C" ntmv::m2d::ManualTocPanel* ManualTocPanel(ntmv::m2d::ManualTocPanel* self)
{
    _ZN4ntmv3m2d9UIElementC2Ev(self);
    *(void***)self = data_02126e88;
    self->toc = 0;
    self->objMgr = 0;
    self->sound = 0;
    _ZN4ntmv3m2d7UIPanelC1Ev(&self->panelA);
    _ZN4ntmv3m2d7UIPanelC1Ev(&self->panelB);
    self->panelLists = 0;
    self->banner = 0;
    self->elemA = 0;
    self->elemB = 0;
    self->scrollBtn = 0;
    self->curIndex = -1;
    self->scrollX = 0x89;
    self->mode = 2;
    self->scrollTarget = -0x30;
    ntmv::m2d::Point* p = self->bgScroll;
    do {
        p->y = 0;
        (p++)->x = 0;
    } while (p < self->bgScroll + 3);
    self->flag172 = 0;
    self->arrowsOff = 0;
    self->bannerOn = 0;
    for (int i = 0; i < 2; i++) self->lists[i] = 0;
    for (int i = 0; i < 9; i++) ((void**)self->buttons)[i] = 0;
    return self;
}
namespace ntmv { namespace m2d {
// rom: 0x20ba0d0 func_020ba0d0
struct TocButtonDesc { short x, y, w, h; unsigned short id, extra, label; };
struct TocLabelDesc { unsigned short id; short x, y, w, h; };
extern "C" void func_020ba0d0(ManualTocPanel* self, Allocator* ctx, ObjManager* objMgr, const TextEnv* env,
                              short variant, const unsigned short* const* labels, void* sound)
{
    const TocButtonDesc* tab;
    int i;
    int half;
    UIElement* kids[2];
    UIElement* kids2[2];

    self->sound = sound;
    self->objMgr = objMgr;
    self->x = 0x80;
    self->y = 0x60;
    self->w = 0x100;
    self->h = 0xc0;
    half = 0;
    if (variant > 64)
        half = 1;
    tab = (const TocButtonDesc*)(data_020def5c + half * 70);
    for (i = 0; i < 5; i++) {
        ManualButton* b = ManualButton_New(ctx);
        const TocButtonDesc* d = &tab[i];
        const TocLabelDesc* l;
        int labelId;
        int extraId;
        if (d->label == 0xffff)
            l = 0;
        else
            l = (const TocLabelDesc*)data_020def18 + d->label;
        if (l == 0)
            labelId = -1;
        else
            labelId = ObjManager_AllocId(objMgr, l->id);
        if (d->extra == 0xffff)
            extraId = -1;
        else
            extraId = ObjManager_AllocId(objMgr, d->extra);
        Point pos;
        Point size;
        size.y = d->h;
        size.x = d->w;
        pos.y = d->y;
        pos.x = d->x;
        func_020bba38(b, &pos, &size, ObjManager_AllocId(objMgr, d->id), extraId, labelId);
        self->buttons[i] = b;
        if (l != 0) {
            struct ObjTextCanvas nc;
            _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts(
                &nc, 0, BlitPoint(l->x, l->y), BlitPoint(l->w, l->h), env->fonts[1], 0);
            {
            int w = l->w * 8;
            int h = l->h * 8;
            const unsigned short* text = labels[d->label];
            NNSG2dTextDir dir;
            signed char* dp = (signed char*)&dir;
            dp[0] = 0;
            dp[1] = 0;
            switch (nc.text.font->info->glyph->rotate) {
            case 0: case 7: dir.x = 1; break;
            case 1: case 2: dir.y = 1; break;
            case 3: case 4: dir.x = -1; break;
            case 5: case 6: dir.y = -1; break;
            }
            ::func_020c6b50(&nc.text, 0, 0, w, h, 1, 0x480, text, dir);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        self->lists[i] = _ZN4ntmv3m2d17m2d_newItemsPanelEPNS0_9AllocatorE(ctx);
        self->lists[i]->init(ctx, objMgr, env, (const ItemsPanelDesc*)data_020def36 + i);
    }
    {
        self->banner = _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(ctx);
        // The returned Points are non-const temporaries, valid until each init call returns.
        self->banner->init(
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(-0xa7, 0))),
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0xc0, 0x1a))),
            ObjManager_AllocId(objMgr, 0x26));
        self->banner->setFrame(objMgr, 1);
        self->banner->setVisible(0);
        self->lists[1]->setExtraChild(0, self->banner);
    }
    {
        self->elemA = m2d_newElement(ctx, BlitPoint(-0x1e, 0x24), BlitPoint(0xba, 0xc0));
        self->lists[0]->setExtraChild(0, self->elemA);
        self->frameA = self->elemA;
    }
    {
        self->elemB = m2d_newElement(ctx, BlitPoint(0x1f, 0x3b), BlitPoint(0xba, 0xc0));
        self->lists[1]->setExtraChild(1, self->elemB);
        self->frameB = self->elemB;
    }
    UIPanel* pb;
    {
        kids[0] = self->lists[0];
        kids[1] = self->lists[1];
        self->panelLists = _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(ctx);
        self->panelLists->init(ctx, kids, 2,
            &static_cast<const Point&>(BlitPoint(0, 0)),
            &static_cast<const Point&>(BlitPoint(0x189, 0xc0)));
    }
    pb = _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(ctx);
    {
        self->scrollBtn = _ZN4ntmv3m2d19m2d_newScrollButtonEPNS0_9AllocatorE(ctx);
        self->scrollBtn->init(ctx, objMgr,
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0x4b, 0))), 0xae);
    }
    {
        UIElement* barBase = _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(ctx);
        UIElement* kids5[5];
        UIStatic* bar = static_cast<UIStatic*>(barBase);
        bar->init(
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0, 0))),
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0x100, 0x17))),
            ObjManager_AllocId(objMgr, 0x23));
        bar->flags.b.disabled = 1;
        self->barA = bar;
        kids5[0] = self->buttons[0];
        kids5[1] = self->buttons[1];
        kids5[2] = self->buttons[2];
        kids5[3] = self->scrollBtn;
        kids5[4] = bar;
        pb->init(ctx, kids5, 5,
            &static_cast<const Point&>(BlitPoint(0, -0x57)),
            &static_cast<const Point&>(BlitPoint(0x100, 0x17)));
    }
    {
        kids2[0] = pb;
        kids2[1] = self->panelLists;
        self->panelA.init(ctx, kids2, 2,
            &static_cast<const Point&>(BlitPoint(0, 0x96)),
            &static_cast<const Point&>(BlitPoint(0x100, 0xab)));
    }
    {
        UIStatic* bar = _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(ctx);
        UIElement* kids3[3];
        bar->init(
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0, 0))),
            const_cast<Point*>(&static_cast<const Point&>(BlitPoint(0x100, 0x15))),
            ObjManager_AllocId(objMgr, 0x24));
        bar->flags.b.disabled = 1;
        self->barB = bar;
        kids3[0] = self->buttons[3];
        kids3[1] = self->buttons[4];
        kids3[2] = bar;
        self->panelB.init(ctx, kids3, 3,
            &static_cast<const Point&>(BlitPoint(0, 0x56)),
            &static_cast<const Point&>(BlitPoint(0x100, 0x15)));
    }
    self->setPagerDisabled(0, 0);
    self->setMode(2);
    self->bgScroll[0].x = -0x30;
    self->bgScroll[0].y = 0;
    self->bgScroll[1].x = 0x89;
    self->bgScroll[1].y = 0x3b;
    self->setArrowsEnabled(1);
}
// Object factories: allocate from ctx->heap (0x020c2c34), construct in place.
// rom: 0x020ba71c _ZN4ntmv3m2d19m2d_newScrollButtonEPNS0_9AllocatorE
ScrollButton* m2d_newScrollButton(Allocator* ctx)
{
    ScrollButton* mem = (ScrollButton*)::NNS_FndAllocFromAllocator(ctx->heap, sizeof(ScrollButton));
    if (mem) {
        // Retain the placement-constructor null guard emitted by mwcc.
        if (!mem) return mem;
        return ::_ZN4ntmv3m2d12ScrollButtonC2Ev(mem);
    }
    return 0;
}
UIPanel* m2d_newPanel(Allocator* ctx)                  // 0x020ba748
{
    void* mem = ::NNS_FndAllocFromAllocator(ctx->heap, sizeof(UIPanel));
    return mem ? new (mem) UIPanel : 0;
}
// rom: 0x020ba774 _ZN4ntmv3m2d14m2d_newElementEPNS0_9AllocatorENS0_5PointES3_
UIElement* m2d_newElement(Allocator* ctx, Point pos, Point size)
{
    UIElement* mem = (UIElement*)::NNS_FndAllocFromAllocator(ctx->heap, sizeof(UIElement));
    if (mem) {
        // Retain the placement-constructor null guard emitted by mwcc.
        if (!mem) return mem;
        Point copiedSize, copiedPos;
        copiedSize.x = size.x;
        copiedSize.y = size.y;
        copiedPos.x = pos.x;
        copiedPos.y = pos.y;
        // Point has a nontrivial copy constructor; its ABI passes these buffers.
        return ::_ZN4ntmv3m2d9UIElementC2ENS0_5PointES2_(mem, &copiedPos, &copiedSize);
    }
    return 0;
}
// rom: 0x020ba7e0 _ZN4ntmv3m2d17m2d_newItemsPanelEPNS0_9AllocatorE
detail::ItemsPanel* m2d_newItemsPanel(Allocator* ctx)
{
    detail::ItemsPanel* mem = (detail::ItemsPanel*)::NNS_FndAllocFromAllocator(ctx->heap, sizeof(detail::ItemsPanel));
    if (mem) {
        // Retain the placement-constructor null guard emitted by mwcc.
        if (!mem) return mem;
        return ::_ZN4ntmv3m2d6detail10ItemsPanelC2Ev(mem);
    }
    return 0;
}



extern "C" void _ZN4ntmv3m2d14ManualTocPanel4vf00EPNS0_9AllocatorE(ManualTocPanel* self, Allocator* a)
{
    UIPanel* b = &self->panelB;
    UIPanel* p = &self->panelA;
    b->vf00(a);
    p->vf00(a);
    self->UIElement::vf00(a);
}

// rom: 0x020ba84c ntmv::m2d::ManualTocPanel::vf01
extern "C" void ntmv_m2d_ManualTocPanel_vf01(ManualTocPanel* self, ObjContext* ctx, Point org)
{
    if (self->flags.b.hidden) return;
    Point p;
    p.x = org.x + self->x;
    p.y = org.y + self->y;
    self->ax = p.x;
    self->ay = p.y;
    UIPanel* a = &self->panelA;
    a->vf01(ctx, *(Point*)&self->ax);
    UIPanel* b = &self->panelB;
    b->vf01(ctx, *(Point*)&self->ax);
    short d = self->panelA.ay - self->ay;
    self->bgScroll[0].y = d;
    self->bgScroll[2].y = d;
    detail::ItemsPanel* l = self->lists[0];
    short ny = l->ay - self->ay;
    short nx = l->ax - self->ax;
    if ((unsigned short)self->mode == 2) {
        self->bgScroll[1].x = 0x40;
        self->bgScroll[1].y = ny + 0x24;
    } else {
        self->bgScroll[1].x = nx;
        self->bgScroll[1].y = ny + 0x24;
    }
}

// rom: 0x020ba948 _ZN4ntmv3m2d14ManualTocPanel6setTocEPKNS0_7TocDataE
void ManualTocPanel::setToc(const TocData* t)
{
    toc = t;
    lists[0]->setItemCount(t->count);
    refreshRowsA();
    if (toc->count != 0) {
        confirmA(0);
        ::ntmv::m2d::showBanner(this, 1);
    } else {
        ::ntmv::m2d::rebuildChildList(this);
    }
    ::ntmv::m2d::updatePager(this);
}
// rom: 0x020ba9a4 func_020ba9a4
// Touch handling for the table of contents (ManualTocPanel::handleInput): the buttons first, then the list of
// sections and the list of the selected section's child pages. Updates the lists, the banner and the pager, plays
// the sounds, and stores in `event` what the viewer has to do: x is a TocEventKind, y its argument.
// Returns 1 if the touch was on the panel.
extern "C" int func_020ba9a4(ManualTocPanel* self, Point* event, const TouchInput* in)
{
    event->x = TOC_EVENT_NONE;
    event->y = 0;
    if (self->flags.b.hidden || self->isScrolling()) return 0;
    InputResult results[TOC_LISTS];
    Point buttonEvent;
    results[TOC_LIST_SECTIONS].pageChanged = 0;
    results[TOC_LIST_SECTIONS].selChanged = 0;
    results[TOC_LIST_SECTIONS].selPressed = 0;
    results[TOC_LIST_CHILDREN].pageChanged = 0;
    results[TOC_LIST_CHILDREN].selChanged = 0;
    results[TOC_LIST_CHILDREN].selPressed = 0;
    int used = self->handleTouch(&buttonEvent, in);
    if (used) {
        // raw halfword copy (ldrh/strh), not Point's sign-extending member copy
        ((unsigned short*)event)[0] = ((unsigned short*)&buttonEvent)[0];
        ((unsigned short*)event)[1] = ((unsigned short*)&buttonEvent)[1];
    } else {
        for (int i = 0; i < TOC_LISTS; i++) {
            InputResult* result = &results[i];
            if (func_020b94ac(self->lists[i], result, in)) {
                used = 1;
                if (result->touchUsed) func_020beda0(self->sound, result->buttonHit ? MANUAL_SOUND_PRESS : MANUAL_SOUND_DISABLED, MANUAL_SOUND_PAN);
            }
        }
        if (used) {
            if (results[TOC_LIST_SECTIONS].pageChanged) {
                showBanner(self, 1);
                func_020beda0(self->sound, MANUAL_SOUND_SLIDE, MANUAL_SOUND_PAN);
            } else if (results[TOC_LIST_CHILDREN].pageChanged) {
                self->refreshRowsB();
                func_020beda0(self->sound, MANUAL_SOUND_SLIDE, MANUAL_SOUND_PAN);
            } else if (results[TOC_LIST_SECTIONS].selChanged) {
                self->setFlag172(0);
                showBanner(self, 0);
                rebuildChildList(self);
                updatePager(self);
                event->x = TOC_EVENT_SECTION_PAGE;
                func_020beda0(self->sound, MANUAL_SOUND_SELECT, MANUAL_SOUND_PAN);
            } else if (results[TOC_LIST_CHILDREN].selChanged) {
                self->setFlag172(0);
                updatePager(self);
                event->x = TOC_EVENT_CHILD_PAGE;
                func_020beda0(self->sound, MANUAL_SOUND_SELECT, MANUAL_SOUND_PAN);
            } else if (results[TOC_LIST_SECTIONS].selPressed) {
                // The section that was selected already: go back from its child page to where it starts
                self->setFlag172(0);
                const TocItem* section = &self->toc->items[self->lists[TOC_LIST_SECTIONS]->selected];
                if (section->childCount != 0) {
                    showBanner(self, 0);
                    int firstChild = m2d_TocItemDefaultChild(section);
                    if (firstChild != self->lists[TOC_LIST_CHILDREN]->selected) {
                        rebuildChildList(self);
                        updatePager(self);
                        event->x = TOC_EVENT_SECTION_PAGE;
                        func_020beda0(self->sound, MANUAL_SOUND_SELECT, MANUAL_SOUND_PAN);
                    }
                } else {
                    func_020beda0(self->sound, MANUAL_SOUND_ALREADY_SELECTED, MANUAL_SOUND_PAN);
                }
            } else if (results[TOC_LIST_CHILDREN].selPressed) {
                func_020beda0(self->sound, MANUAL_SOUND_ALREADY_SELECTED, MANUAL_SOUND_PAN);
            }
        } else if (in->first || in->released) {
            // Nothing there to press, but the page behind the panel mustn't get the touch
            Point touch;
            touch.x = in->x;
            touch.y = in->y;
            if (contains(&self->panelA, &touch)) used = 1;
        }
    }
    return used;
}

// rom: 0x020bac20 _ZNK4ntmv3m2d14ManualTocPanel12selectedRowAEv
int ManualTocPanel::selectedRowA() const { return lists[0]->selected; }

// rom: 0x020bac2c _ZN4ntmv3m2d14ManualTocPanel8confirmAEi
void ManualTocPanel::confirmA(int row)
{
    if (lists[0]->setSelected(row)) {
        lists[0]->scrollToSelected();
        ::ntmv::m2d::rebuildChildList(this);
    }
}

// rom: 0x020bac58 _ZNK4ntmv3m2d14ManualTocPanel12selectedRowBEv
int ManualTocPanel::selectedRowB() const { return lists[1]->selected; }

// rom: 0x020bac64 _ZN4ntmv3m2d14ManualTocPanel8confirmBEi
void ManualTocPanel::confirmB(int row)
{
    if (lists[1]->setSelected(row)) {
        if (lists[1]->scrollToSelected()) refreshRowsB();
    }
}

// rom: 0x020bac98 _ZN4ntmv3m2d14ManualTocPanel16setArrowsEnabledEb
void ManualTocPanel::setArrowsEnabled(bool v)
{
    arrowsOff = v;
    buttons[2]->setKind(arrowsOff == 0);
}


// rom: 0x020bacb8 func_020bacb8
// Per-frame scroll animation: panelA slides 32 px/frame, lists[1] and the BG0 scroll approach
// their targets by at most 32 px, and the banner follows the list's scroll state.
static inline short TocStep(short cur, short target)
{
    int down = cur > target;
    short d = (target - cur < 0 ? -(target - cur) : target - cur);
    if (d > 32) d = 32;
    if (down) d = -d;
    return d;
}
// ManualTocPanel::update, once per frame: moves the panel, its lists and BG0 one step towards where they should
// be, scrolls the list of sections and shows the banner and the child list once that has stopped.
extern "C" void func_020bacb8(ManualTocPanel* self)
{
    // The panel opens (up) while the arrows are off and closes (down) while they're on
    short panelX = self->panelA.x;
    short panelY = self->panelA.y;
    if (self->arrowsOff) {
        if (panelY > TOC_PANEL_OPEN_Y) {
            panelY = panelY - TOC_SLIDE_STEP < TOC_PANEL_OPEN_Y ? TOC_PANEL_OPEN_Y : panelY - TOC_SLIDE_STEP;
            Point pos;
            pos.x = panelX;
            pos.y = panelY;
            ((UIElement*)&self->panelA)->setPos(pos);
        }
    } else if (panelY < TOC_PANEL_CLOSED_Y) {
        panelY += TOC_SLIDE_STEP;
        if (panelY > TOC_PANEL_CLOSED_Y) panelY = TOC_PANEL_CLOSED_Y;
        Point pos;
        pos.x = panelX;
        pos.y = panelY;
        ((UIElement*)&self->panelA)->setPos(pos);
    }
    {
        Point pos;
        pos.x = self->panelB.x;
        pos.y = TOC_PAGER_BAR_Y - panelY;
        ((UIElement*)&self->panelB)->setPos(pos);
    }

    // The child list slides sideways and pushes the list of sections out to the left
    short childX = self->lists[TOC_LIST_CHILDREN]->x;
    short childY = self->lists[TOC_LIST_CHILDREN]->y;
    if (childX != self->scrollX) {
        childX += TocStep(childX, self->scrollX);
        Point childPos;
        childPos.x = childX;
        childPos.y = childY;
        self->lists[TOC_LIST_CHILDREN]->setPos(childPos);
        Point sectionPos;
        sectionPos.y = self->lists[TOC_LIST_SECTIONS]->y;
        sectionPos.x = childX - TOC_CHILD_LIST_X > 0 ? 0 : childX - TOC_CHILD_LIST_X;
        self->lists[TOC_LIST_SECTIONS]->setPos(sectionPos);
        if (childX == self->scrollX) self->updateScrollTarget();
    }
    if (self->scrollTarget != self->bgScroll[0].x)
        self->bgScroll[0].x += TocStep(self->bgScroll[0].x, self->scrollTarget);

    if (scrollStep(self->lists[TOC_LIST_SECTIONS], _ZN4ntmv3m2d17m2d_TocItemGetterEPKNS0_8TocTableEs, self->toc) && self->bannerOn) {
        int stopped = 1;
        if (self->lists[TOC_LIST_SECTIONS]->scrollPx != self->lists[TOC_LIST_SECTIONS]->scrollTarget) stopped = 0;
        self->banner->setVisible(stopped);
        self->lists[TOC_LIST_CHILDREN]->setVisible(stopped);
    }

    _ZN4ntmv3m2d9ObjButton4tickEv(self->buttons[1]);
    _ZN4ntmv3m2d9ObjButton4tickEv(self->buttons[2]);
    _ZN4ntmv3m2d9ObjButton4tickEv(self->buttons[3]);
    _ZN4ntmv3m2d9ObjButton4tickEv(self->buttons[4]);
}

// rom: 0x020baef4 func_020baef4
// DISPCNT BG0-2 enable follows the panel's hidden bit; BG0/BG1/BG2 offsets come from bgScroll.
extern "C" void func_020baef4(ManualTocPanel* panel)
{
    unsigned int planes = (REG_DISPCNT & 0x1f00) >> 8;
    if (!panel->flags.b.hidden)
        planes |= 7;
    else
        planes &= ~7;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
    REG_BGOFS(0) = ((0x200 - panel->bgScroll[0].x) & 0x1ff) | ((((0x200 - panel->bgScroll[0].y) & 0x1ff) << 16) & 0x1ff0000);
    REG_BGOFS(1) = ((0x200 - panel->bgScroll[1].x) & 0x1ff) | ((((0x200 - panel->bgScroll[1].y) & 0x1ff) << 16) & 0x1ff0000);
    REG_BGOFS(2) = ((0x100 - panel->bgScroll[2].x) & 0xff) | ((((0x200 - panel->bgScroll[2].y) & 0x1ff) << 16) & 0x1ff0000);
}

// rom: 0x020bafb4 _ZN4ntmv3m2d14ManualTocPanel12refreshRowsAEv
void ManualTocPanel::refreshRowsA()
{
    int n = 0;
    int base = 0;
    if (toc->count != 0) {
        base = lists[0]->topIndex;
        unsigned short cap = lists[0]->rows + 1;
        unsigned short left = toc->count - base;
        n = cap;
        if (left <= cap) n = left;
    }
    ItemRec recs[7];
    for (int i = 0; i < n; i++) {
        const TocItem* item = &toc->items[base + i];
        const unsigned short* title = item->title;
        recs[i].text = title;
        if (*title == 0) recs[i].text = data_02126efc;
        recs[i].kind = item->childCount != 0;
    }
    lists[0]->fillNumbered(recs, n, base);
}

// rom: 0x020bb080 _ZN4ntmv3m2d14ManualTocPanel12refreshRowsBEv
void ManualTocPanel::refreshRowsB()
{
    short sel = lists[0]->selected;
    int n = 0;
    short base = 0;
    const TocItem* item = 0;
    if (sel != -1) {
        item = &toc->items[sel];
        base = lists[1]->topIndex;
        unsigned short cap = lists[1]->rows + 1;
        unsigned short left = item->childCount - base;
        n = cap;
        if (left <= cap) n = left;
    }
    ItemRec recs[7];
    for (int i = 0; i < n; i++) {
        const unsigned short* title = (item->childTitles + base)[i];
        recs[i].text = title;
        if (*title == 0) recs[i].text = data_02126efc;
        recs[i].kind = 0;
    }
    ::ntmv::m2d::fillPlain(lists[1], recs, n, base);
}
// 0x020bb148: (re)build lists[1] from the selected row's children; a section without a page of its
// own (page == 0, children present) resets the child selection to row 0.
extern "C" void rebuildChildList(ManualTocPanel* self)
{
    int n = 0;
    int reset = 0;
    short sel = self->lists[0]->selected;
    if (sel != -1) {
        const TocItem* item = &self->toc->items[sel];
        n = item->childCount;
        if (n != 0 && item->page == 0) reset = 1;
    }
    self->lists[1]->setItemCount(n);
    self->refreshRowsB();
    if (reset) self->confirmB(0);
}

// 0x020bb1bc: enable state of the two pager arrows; a == 0 (no previous page) disables buttons[3].
// rom: 0x020bb1bc _ZN4ntmv3m2d14ManualTocPanel16setPagerDisabledEii
void ManualTocPanel::setPagerDisabled(int a, int b) {
    buttons[3]->flags.b.disabled = (a == 0);
    buttons[4]->flags.b.disabled = (b == 0);
}

// 0x020bb208: refresh the two pager arrows from the current list positions.
extern "C" void updatePager(ManualTocPanel* self)
{
    int prev = 0;
    int next = 0;
    int sel = self->lists[0]->selected;
    if (sel >= 0) {
        const TocItem* item = &self->toc->items[sel];
        int child = self->lists[1]->selected;
        next = sel + 1 < self->toc->count || child + 1 < item->childCount;
        prev = sel > 0 || child > m2d_TocItemDefaultChild(item);
    }
    self->setPagerDisabled(prev, next);
}

// Touch handling for the panel's buttons and for the lists' frames, which bring the list under them into view.
// A button acts when the stylus is lifted while still on it. Stores in `event` what the viewer has to do: x is a
// TocEventKind, y its argument. Returns 1 if the touch was on one of them.
int ManualTocPanel::handleTouch(Point* event, const TouchInput* in) {
    int used = 0;
    event->x = TOC_EVENT_NONE;
    event->y = 0;
    if (in->touching) {
        if (in->first) {
            Point touch;
            touch.x = in->x;
            touch.y = in->y;
            int target = UIElement_FindAt((UIElement**)buttons, TOC_TOUCH_TARGETS, &touch);
            if (target != TOC_TOUCH_NONE) {
                used = 1;
                if (!buttons[target]->flags.b.disabled) {
                    curIndex = target;
                    ::func_020beda0(sound, MANUAL_SOUND_PRESS, MANUAL_SOUND_PAN);
                } else if (target < TOC_BUTTONS) {
                    ::func_020beda0(sound, MANUAL_SOUND_DISABLED, MANUAL_SOUND_PAN);
                }
            }
        }
        if (curIndex != TOC_TOUCH_NONE) {
            used = 1;
            buttons[curIndex]->updatePressed(*(const Point*)&in->x);
        }
    } else if (in->released && curIndex != TOC_TOUCH_NONE) {
        short released = curIndex;
        curIndex = TOC_TOUCH_NONE;
        used = 1;
        if (buttons[released]->flags.b.pressed) {
            ((volatile UIElement*)buttons[released])->flags.b.pressed = 0;
            switch (released) {
            case TOC_BUTTON_OPEN:
                event->x = TOC_EVENT_OPEN;
                event->y = toggleFlag172() != 0;
                break;
            case TOC_BUTTON_EXIT:
                event->x = TOC_EVENT_EXIT;
                playPageSound();
                break;
            case TOC_BUTTON_ARROWS:
                event->x = TOC_EVENT_ARROWS;
                event->y = toggleArrows() != 0;
                break;
            case TOC_BUTTON_PREV:
                event->x = stepPrev();
                break;
            case TOC_BUTTON_NEXT:
                event->x = ::ntmv::m2d::stepNext(this);
                break;
            case TOC_FRAME_SECTIONS:
                setMode(TOC_MODE_SECTIONS);
                break;
            case TOC_FRAME_CHILDREN:
                setMode(TOC_MODE_CHILDREN);
                break;
            }
        }
    }
    return used;
}

// 0x020bb450: move the selection to the previous row (or to the previous child when the current
// row has children).  Returns 5 when the selection moved, 0 otherwise; both cases play a cue.
// rom: 0x020bb450 _ZN4ntmv3m2d14ManualTocPanel8stepPrevEv
int ManualTocPanel::stepPrev() {
    int moved = 0;
    if (arrowsOff)
        return 0;
    int sel = lists[0]->selected;
    if (sel >= 0) {
        const TocItem* item = &toc->items[sel];
        int childSel = lists[1]->selected;
        if (item->childCount == 0 || childSel == m2d_TocItemDefaultChild(item)) {
            if (sel > 0) {
                short prev = sel - 1;
                confirmA(prev);
                const TocItem* prevItem = &toc->items[prev];
                if (prevItem->childCount != 0)
                    confirmB((short)(prevItem->childCount - 1));
                ::ntmv::m2d::showBanner(this, 0);
                moved = 5;
            }
        } else {
            confirmB((short)(childSel - 1));
            moved = 5;
        }
    }
    if (moved != 0) {
        setFlag172(0);
        ::ntmv::m2d::updatePager(this);
        buttons[3]->pressTimer = 10;
        ::func_020beda0(sound, 2, 0x80);
    } else {
        ::func_020beda0(sound, 5, 0x80);
    }
    return moved;
}

// 0x020bb56c: mirror of stepPrev(): next row / next child, buttons[4] blinks.
extern "C" int stepNext(ManualTocPanel* self)
{
    int moved = 0;
    if (self->arrowsOff)
        return 0;
    int sel = self->lists[0]->selected;
    const TocItem* item;
    int child;
    if (sel == -1 || (item = &self->toc->items[sel])->childCount == 0
        || (child = self->lists[1]->selected + 1) >= item->childCount) {
        short next = sel + 1;
        if (next < self->toc->count) {
            self->confirmA(next);
            ::ntmv::m2d::showBanner(self, 0);
            moved = 4;
        }
    } else {
        self->confirmB((short)child);
        moved = 5;
    }
    if (moved != 0) {
        self->setFlag172(0);
        ::ntmv::m2d::updatePager(self);
        self->buttons[4]->pressTimer = 10;
        ::func_020beda0(self->sound, 2, 0x80);
    } else {
        ::func_020beda0(self->sound, 5, 0x80);
    }
    return moved;
}

// 0x020bb660: flip flag172 (list "grab" mode) and return the new value.
// rom: 0x020bb660 _ZN4ntmv3m2d14ManualTocPanel13toggleFlag172Ev
int ManualTocPanel::toggleFlag172() {
    setFlag172(flag172 == 0);
    ::func_020beda0(sound, 2, 0x80);
    return flag172;
}

// 0x020bb698: pad tap on the toggle button.
// rom: 0x020bb698 _ZN4ntmv3m2d14ManualTocPanel12handleToggleEPh
int ManualTocPanel::handleToggle(unsigned char* out) {
    if (isScrolling())
        return 0;
    *out = toggleFlag172();
    return 1;
}

// 0x020bb6c8: show/hide the pager arrows (pad "+"), returns the new arrowsOff state.
// rom: 0x020bb6c8 _ZN4ntmv3m2d14ManualTocPanel12toggleArrowsEv
int ManualTocPanel::toggleArrows() {
    setArrowsEnabled(arrowsOff == 0);
    buttons[2]->pressTimer = 10;
    ::func_020beda0(sound, 8, 0x80);
    return arrowsOff;
}

// 0x020bb70c: page-flip cue, blinking buttons[1].
// rom: 0x020bb70c _ZN4ntmv3m2d14ManualTocPanel13playPageSoundEv
void ManualTocPanel::playPageSound() {
    buttons[1]->pressTimer = 10;
    ::func_020beda0(sound, 4, 0x80);
}

// 0x020bb730: 1 while the panel is off screen, scrolled or the child list is animating.
// rom: 0x020bb730 _ZN4ntmv3m2d14ManualTocPanel11isScrollingEv
int ManualTocPanel::isScrolling() {
    return (panelA.y > 0 && panelA.y < 150)
        || scrollX != lists[1]->x
        || lists[0]->scrollPx != lists[0]->scrollTarget;
}

// 0x020bb788: slide the panel into a layout mode and re-target the scroll animation.
// rom: 0x020bb788 _ZN4ntmv3m2d14ManualTocPanel7setModeEi
void ManualTocPanel::setMode(int m) {
    mode = m;
    switch (m) {
    case 0:
        scrollX = 137;
        elemA->setVisible(0);
        elemB->setVisible(1);
        break;
    case 2:
        scrollX = 137;
        elemA->setVisible(0);
        elemB->setVisible(0);
        break;
    case 1:
        scrollX = 0;
        elemA->setVisible(1);
        elemB->setVisible(0);
        break;
    }
    if (scrollX != lists[1]->x)
        ::func_020beda0(sound, 3, 0x80);
    else
        updateScrollTarget();
}

// 0x020bb85c: horizontal scroll target for the current mode (the panel slides to -96/0/-48).
// rom: 0x020bb85c _ZN4ntmv3m2d14ManualTocPanel18updateScrollTargetEv
void ManualTocPanel::updateScrollTarget() {
    switch ((unsigned short)mode) {
    case 0:
        scrollTarget = -96;
        break;
    case 1:
        scrollTarget = 0;
        break;
    case 2:
        scrollTarget = -48;
        break;
    }
}

// 0x020bb898: show/hide the title strip for the selected row (hidden when the row has no page).
// `flag` is the pad direction that triggered the change; the panel then switches to mode 0/1.
extern "C" void showBanner(ManualTocPanel* self, int flag)
{
    unsigned short mode = 2;
    int on = 0;
    detail::ItemsPanel* list = self->lists[0];
    int sel = list->selected;
    self->bannerOn = 0;
    if (sel >= 0) {
        int row = sel - list->topIndex;
        if (row >= 0 && row < list->rows && self->toc->items[sel].childCount != 0) {
            Point p;
            p.x = self->banner->x;
            p.y = (row + 1) * 23;
            self->banner->setPos(p);
            self->banner->setFrame(self->objMgr, 0);
            self->bannerOn = 1;
            if (flag == 0) on = 1;
            mode = on;
        }
    }
    self->banner->setVisible(self->bannerOn);
    self->lists[1]->setVisible(self->bannerOn);
    self->setMode(mode);
}

// 0x020bb980: set the list "grab" flag; buttons[0] highlights with it and both lists switch
// between row selection and free scrolling.
// rom: 0x020bb980 _ZN4ntmv3m2d14ManualTocPanel10setFlag172Eh
void ManualTocPanel::setFlag172(unsigned char v) {
    flag172 = v;
    buttons[0]->highlighted = v;
    if (flag172 != 0) {
        lists[0]->setSelectedHighlight(0);
        lists[0]->selValid = 0;
        lists[1]->setSelectedHighlight(0);
        lists[1]->selValid = 0;
    } else {
        lists[0]->selValid = 1;
        lists[0]->setSelectedHighlight(1);
        lists[1]->selValid = 1;
        lists[1]->setSelectedHighlight(1);
    }
}

}}
