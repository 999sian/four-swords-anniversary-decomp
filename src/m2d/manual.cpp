// rom: 0x020bd00c _ZN4ntmv3m2d12ManualViewer12updateScrollEv
// rom: 0x020bd128 _ZN4ntmv3m2d12ManualViewer11applyScrollEs
// rom: 0x020bd2c0 m2d_LoadBGRowsThunk
// rom: 0x020bd2cc m2d_LoadBGRowsSubThunk
// rom: 0x020bd2d8 _ZN4ntmv3m2d12ManualViewer14handleTocInputEPKNS0_10TouchInputE
// rom: 0x020bd3b0 _ZN4ntmv3m2d12ManualViewer18handleScrollButtonEPKNS0_10TouchInputE
// rom: 0x020bd474 _ZN4ntmv3m2d12ManualViewer10handleDragEPKNS0_10TouchInputE
// rom: 0x020bd830 _ZN4ntmv3m2d12ManualViewer15handleDpadScrollEv
// rom: 0x020bd968 _ZN4ntmv3m2d12ManualViewer13handleButtonsEv
// rom: 0x020bda3c _ZN4ntmv3m2d12ManualViewer12openSelectedEi
// rom: 0x020bda70 _ZN4ntmv3m2d12ManualViewer11requestExitEv
// rom: 0x020bda90 _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv
// rom: 0x020bdabc _ZN4ntmv3m2d12ManualViewer16clearVideoMemoryEv
// rom: 0x020bdb34 _ZN4ntmv3m2d12ManualViewer9initVideoEv
// rom: 0x020bdd60 _ZN4ntmv3m2d12ManualViewer8showPageE
// rom: 0x020bdfc0 _ZN4ntmv3m2d12ManualViewer10unloadPageEv
// rom: 0x020be00c _ZN4ntmv3m2d12ManualViewer21loadManualForLanguageEt
// rom: 0x020be0c4 _ZN4ntmv3m2d12ManualViewer10loadManualEv
// rom: 0x020be128 m2d_NewTocData
// rom: 0x020be154 _ZN4ntmv3m2d12ManualViewer15showCurrentPageEv
// rom: 0x020be1f4 _ZN4ntmv3m2d12ManualViewer9showGuideEv
// ManualViewer: page/touch/pad handling, page transitions and manual loading of the DSi digital manual.
// Reconstructed from ROM 0x020bd00c..0x020be244; see docs/decomp/m2d_manual.md.
#define EXTERN_C_DECL extern "C"

#include "manual.h"
#include "manual_video.h"
namespace ntmv { namespace m2d { struct MtxFx22; } }
extern "C" void MTX_Identity22_(ntmv::m2d::MtxFx22*);

extern "C" void setWindowSlide(...);
extern "C" void showScrollIndicators(...);

extern "C" void setFade(...);

extern "C" void applyScroll(void*, short);

extern "C" void showCurrentPage(void* self);
extern "C" void showGuide(void* self);
extern "C" void resetDragHistory(...);

extern "C" const unsigned short* func_020be9e4(...);
extern "C" int handleTocInput(void*, const ntmv::m2d::TouchInput*);
extern "C" int handleScrollButton(void*, const ntmv::m2d::TouchInput*);
extern "C" int handleDrag(void*, const ntmv::m2d::TouchInput*);
extern "C" int handleDpadScroll(void*);
extern "C" int handleButtons(void*);
extern "C" void unloadPage(void*);
extern "C" void initVideo(void*);
extern "C" void showPage(void*, const char*, ntmv::m2d::ArcResourceAccessor*, int);
extern "C" void loadManualForLanguage(void*, unsigned short);
extern "C" void loadManual(void*);
extern "C" void m2d_SoundUpdate(void*);
extern "C" int func_020be66c(void*, unsigned char*);
extern "C" void func_020be798(void*);
extern "C" void DC_FlushRange(void*, unsigned int);
extern "C" void func_020bacb8(void*);
extern "C" void GXS_LoadBG3Scr(void);
extern "C" void GX_LoadBG3Scr(void);

extern "C" void func_02012eec(...);

extern "C" void func_02012f54(...);

extern "C" void func_020148f0(...);

extern "C" void GX_SetBankForSubBG(...);

extern "C" void func_02014af4(...);
extern "C" void _ZN4ntmv3m2d12ManualViewer12updateScrollEv(...);

extern "C" void _ZN4ntmv3m2d14m2d_SkinUpdateEPNS0_10ObjManagerE(...);
extern "C" void _ZN4ntmv3m2d16m2d_GetBlendSizeEv(...);
extern "C" void OS_WaitVBlankIntr(...);

extern "C" void func_020baef4(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel8stepPrevEv(...);
extern "C" void func_02014d1c(...);
extern "C" void _ZN4ntmv3m2d12ScrollButton9setOffsetEi(...);
extern "C" void func_020198e4(...);
namespace M2 = ntmv::m2d;

extern "C" void G2x_SetBGyAffine_(...);
extern "C" int stepNext(...);
extern "C" void func_02015120(...);
extern "C" void _ZN4ntmv3m2d15ScrollIndicator9setOffsetEi(...);
extern "C" void s_langCodeTable_u16x8(...);
extern "C" int func_020be128(int);

extern "C" void _ZN4ntmv3m2d19m2d_LoadBGRowsThunkEv(...);
extern "C" int _ZN4ntmv3m2d12ScrollButton11handleInputEPsPKNS0_11ScrollInputE(...);
extern "C" int func_020be8c0(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel11isScrollingEv(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel12handleToggleEPh(...);
extern "C" void func_02015210(...);
extern "C" void _ZN4ntmv3m2d11m2d_NewPageEPNS0_9AllocatorE(...);
extern "C" void data_02127178(...);
extern "C" void _ZN4ntmv3m2d16m2d_TocData_loadEPNS0_7TocDataEPKcPNS0_16ResourceAccessorEPNS0_9AllocatorE(...);

extern "C" void _ZN4ntmv3m2d14m2d_DeletePageEPNS0_9AllocatorEPNS0_4PageE(...);
extern "C" void func_020bc43c(...);
extern "C" int func_020ba9a4(...);
extern "C" int func_020be518(...);
extern "C" void _ZN4ntmv3m2d15m2d_TocBgOffsetEPKNS0_14ManualTocPanelE(...);
extern "C" void _ZN4ntmv3m2d12ScrollButton16setArrowsPressedEbb(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel12toggleArrowsEv(...);
extern "C" void GXx_SetMasterBrightness_(...);
extern "C" void _ZN4ntmv3m2d15m2d_SetBackdropEt(...);
extern "C" const char data_02127180[];
extern "C" void _ZN4ntmv3m2d14ManualTocPanel6setTocEPKNS0_7TocDataE(...);
extern "C" void _ZNK4ntmv3m2d14ManualTocPanel12selectedRowBEv(...);

extern "C" void func_020be4c4(...);
extern "C" void _ZN4ntmv3m2d22m2d_LoadBGRowsSubThunkEv(...);
extern "C" void _ZN4ntmv3m2d12ManualViewer12openSelectedEi(...);
extern "C" void func_020beda0(...);
extern "C" int contentHeight(...);
extern "C" void _ZN4ntmv3m2d12ManualViewer11requestExitEv(...);
extern "C" void _ZN4ntmv3m2d18m2d_SetBlendWindowEv(...);
extern "C" void _ZNK4ntmv3m2d14ManualTocPanel12selectedRowAEv(...);
extern "C" void _ZN4ntmv3m2d18m2d_HeaderSetTitleEPNS0_15PageHeaderPanelEPKtt(...);

namespace ntmv { namespace m2d {

// ---- SDK / library externals ----------------------------------------------------------------------
struct MtxFx22 { int m[4]; };
extern "C" void MTX_Identity22_(MtxFx22* m); // 0x02012ab8
void G2x_SetBGxAffine_(void* reg, const MtxFx22* m, int cx, int cy, int x, int y);   // 0x02013030
int  m2d_TocBgOffset(const ManualTocPanel* t);                                   // 0x020bc574

#define REG32(a) (*(volatile unsigned int*)(a))

// ======================================================================================================
// 0x020bd00c: per-frame scroll update: run the scroller, mirror the offset into the scroll widgets, redraw UI.
// rom: 0x020bd00c _ZN4ntmv3m2d12ManualViewer12updateScrollEv
void ManualViewer::updateScroll()
{
    unsigned char moved;
    ::m2d_SoundUpdate(&sound);
    moved = 0;
    if (::func_020be66c(&scroller, &moved)) {
        scrollBtn->setOffset(scroller.top);
        for (int i = 0; i < 2; i++)
            indicator[i]->setOffset(scroller.top);
    }
    if (moved)
        ::func_020beda0(&sound, 11, 128);
    ::func_020be798(&scroller);
    ::DC_FlushRange(bitmap, 0x40000);
    ObjContext ctxLow = { skinLow };
    ObjContext ctxUp = { skinUp };
    scrollBtn->tickButtons();
    indicator[0]->refresh(skinUp);
    indicator[1]->refresh(skinLow);
    ::func_020bacb8(toc);
    Point o1;
    o1.x = 0;
    o1.y = 0;
    panels[0]->vf01(&ctxUp, o1);
    Point o2;
    o2.x = 0;
    o2.y = 0;
    panels[1]->vf01(&ctxLow, o2);
}



}}



// rom: 0x20bd128 applyScroll (ntmv::m2d::ManualViewer::applyScroll)
struct ScrollRange { short a, b; };
extern "C" void applyScroll(void* self, short xOffset)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    M2::MtxFx22 m;
    int y;
    ScrollRange lo, up;
    _ZN4ntmv3m2d14m2d_SkinUpdateEPNS0_10ObjManagerE(v->skinLow);
    _ZN4ntmv3m2d14m2d_SkinUpdateEPNS0_10ObjManagerE(v->skinUp);
    func_020baef4(v->toc);
    MTX_Identity22_(&m);
    y = v->scroller.top - 0x12;
    G2x_SetBGyAffine_((void*)0x04001030, &m, 0, 0, xOffset, y);
    G2x_SetBGyAffine_((void*)0x04000030, &m, 0, 0, xOffset, y + 0xc0);
    if (xOffset == 0) {
        if ((REG32(0x04001000) & 0xe000) >> 13) {
            if (((unsigned char*)v->toc)[0xad] == 0) REG32(0x04000000) &= ~0xe000;
            REG32(0x04001000) &= ~0xe000;
        }
    } else {
        if (!((REG32(0x04001000) & 0xe000) >> 13)) {
            if (((unsigned char*)v->toc)[0xad] == 0) REG32(0x04000000) = (REG32(0x04000000) & ~0xe000) | 0x2000;
            REG32(0x04001000) = (REG32(0x04001000) & ~0xe000) | 0x2000;
        }
        setWindowSlide(v, xOffset);
    }
    lo.a = 0;
    lo.b = 0xae;
    func_020bc43c(&v->scroller, &lo, _ZN4ntmv3m2d19m2d_LoadBGRowsThunkEv);
    up.a = 0xae;
    up.b = 0xae + 0x94;
    func_020bc43c(&v->scroller, &up, _ZN4ntmv3m2d22m2d_LoadBGRowsSubThunkEv);
    v->scroller.blitTop = v->scroller.top;
    v->scroller.blitBottom = v->scroller.bottom;
}
namespace ntmv { namespace m2d {
// ---- small tail-thunks into the NNS g2d BG row loaders ---------------------------------------------

// 0x020bd2c0 / 0x020bd2cc: argument-less forwarders into NNS g2d BG row loaders.
void m2d_LoadBGRowsThunk() { ::GXS_LoadBG3Scr(); }
void m2d_LoadBGRowsSubThunk() { ::GX_LoadBG3Scr(); }
}}
// rom: 0x20bd2d8 handleTocInput (ntmv::m2d::ManualViewer::handleTocInput)
extern "C" int handleTocInput(void* self, const ntmv::m2d::TouchInput* in)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    M2::TocEvent ev;
    int r = func_020ba9a4(v->toc, &ev, in);
    if (r) {
        switch (ev.kind) {
        case 1:
            v->requestExit();
            break;
        case 2:
            showScrollIndicators(v, ev.arg == 1);
            break;
        case 3:
            v->openSelected(ev.arg == 1);
            break;
        case 4:
        case 5:
            showCurrentPage(v);
            break;
        }
        if (in->first)
            v->inputState = 2;
    }
    if (in->released) {
        v->inputState = 0;
        r = 1;
    }
    return r;
}

// rom: 0x20bd3b0 handleScrollButton (ntmv::m2d::ManualViewer::handleScrollButton)
extern "C" int handleScrollButton(void* self, const ntmv::m2d::TouchInput* in)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (v->scrollBtn == 0)
        return 0;
    M2::ScrollBtnEvent ev;
    int r = 0;
    if (_ZN4ntmv3m2d12ScrollButton11handleInputEPsPKNS0_11ScrollInputE(v->scrollBtn, &ev, in)) {
        r = 1;
        switch (ev.kind) {
        case 1:
            if (v->inputState != 1) {
                v->scroller.dirty = r;
                v->inputState = r;
            }
            func_020be518(&v->scroller, ev.up, ev.down);
            break;
        case 0:
            if (in->first)
                func_020beda0(&v->sound, 5, 0x80);
            break;
        }
        if (in->released)
            v->inputState = 0;
    }
    return r;
}

// rom: 0x20bd474 handleDrag (ntmv::m2d::ManualViewer::handleDrag)
// Scrolls the page with the stylus: it follows the drag, then keeps gliding and slows down after release.
// Does nothing when the whole page fits on screen (func_020be8c0 is PageScroller::canScroll).
// Returns 1 while the drag or the glide owns the input.
extern "C" int handleDrag(void* self, const ntmv::m2d::TouchInput* in)
{
    M2::ManualViewer* viewer = (M2::ManualViewer*)self;
    if (viewer->scroller.page == 0 || !func_020be8c0(&viewer->scroller))
        return 0;

    if (in->first) {
        viewer->dragArea = in->y < M2::m2d_TocBgOffset(viewer->toc);
        if (viewer->dragArea) {
            viewer->dragStartY = in->y;
            viewer->dragStartTop = viewer->scroller.top;
            viewer->dragLastY = viewer->dragStartY;
            viewer->dragDir = 0;
            viewer->dragAnchorY = viewer->dragStartY;
            resetDragHistory(viewer);
            viewer->inputState = M2::MANUAL_INPUT_DRAG;
            viewer->scroller.dirty = 1;
            return 1;
        }
    }

    if (viewer->inputState != M2::MANUAL_INPUT_DRAG)
        return 0;

    if (viewer->dragArea) {
        if (in->touching) {
            int touchY;
            viewer->dragDelta[2] = viewer->dragDelta[1];
            viewer->dragDelta[1] = viewer->dragDelta[0];
            touchY = in->y;
            viewer->dragDelta[0] = touchY - viewer->dragLastY;
            if (viewer->dragDelta[0] != 0) {
                short dir = viewer->dragDelta[0] < 0 ? -1 : 1;
                if (viewer->dragDir == 0) {
                    viewer->dragDir = dir;
                    viewer->dragAnchorY = touchY;
                } else if (viewer->dragDir != dir) {
                    int distance = touchY - viewer->dragAnchorY;
                    if (distance < 0)
                        distance = -distance;
                    if (distance <= M2::MANUAL_DRAG_SLOP) {
                        touchY = viewer->dragLastY;
                    } else {
                        viewer->dragDir = dir;
                        viewer->dragStartY = viewer->dragAnchorY
                            + (viewer->dragDelta[0] < 0 ? -M2::MANUAL_DRAG_SLOP : M2::MANUAL_DRAG_SLOP);
                        viewer->dragStartTop = viewer->scroller.top;
                        viewer->dragAnchorY = touchY;
                        viewer->scroller.dirty = 1;
                    }
                } else {
                    viewer->dragAnchorY = touchY;
                }
            }
            {
                int target = viewer->dragStartTop + viewer->dragStartY - touchY;
                int maxTop = contentHeight(&viewer->scroller) - M2::MANUAL_VIEW_HEIGHT;
                if (target < 0)
                    target = 0;
                viewer->scroller.target = target > maxTop ? maxTop : target;
            }
            viewer->dragLastY = in->y;
            return 1;
        }
        if (in->released) {
            if (viewer->dragDelta[0] != 0) {
                int i;
                int sum;
                int negative;
                int speed;
                sum = 0;
                for (i = 0; i < 3; i++)
                    sum += viewer->dragDelta[i];
                negative = sum < 0;
                if (sum < 0)
                    sum = -sum;
                speed = sum / 3;
                if (speed > M2::MANUAL_FLING_MAX_SPEED)
                    speed = M2::MANUAL_FLING_MAX_SPEED;
                viewer->flingVel = (negative ? -speed : speed) << 4;
            } else {
                viewer->flingVel = 0;
            }
        }
    }

    if (viewer->flingVel != 0) {
        int maxTop = contentHeight(&viewer->scroller) - M2::MANUAL_VIEW_HEIGHT;
        int target = viewer->scroller.top - viewer->flingVel / 16;
        short speed;
        int slowed;
        int negative;
        if (target < 0)
            target = 0;
        viewer->scroller.target = target > maxTop ? maxTop : target;
        speed = viewer->flingVel;
        negative = speed < 0;
        if (speed < 0)
            speed = -speed;
        slowed = speed - M2::MANUAL_FLING_FRICTION;
        if (slowed <= 0)
            slowed = 0;
        viewer->flingVel = negative ? -slowed : slowed;
        if (viewer->scroller.top == viewer->scroller.target)
            viewer->flingVel = 0;
    }
    if (viewer->flingVel == 0)
        viewer->inputState = M2::MANUAL_INPUT_IDLE;
    return 1;
}

// rom: 0x20bd830 handleDpadScroll (ntmv::m2d::ManualViewer::handleDpadScroll)
extern "C" int handleDpadScroll(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (v->toc->isScrolling())
        return 0;
    int up = 0;
    int down = 0;
    int res = 0;
    if (v->inputState == 0) {
        unsigned short t = v->padTrig;
        if (t & 0x40)
            up = 1;
        else if (t & 0x80)
            down = 1;
        if (up || down) {
            if (func_020be518(&v->scroller, up, down)) {
                v->inputState = 4;
                res = 1;
                _ZN4ntmv3m2d12ScrollButton16setArrowsPressedEbb(v->scrollBtn, up, down);
                v->scroller.dirty = 1;
            } else {
                func_020beda0(&v->sound, 5, 0x80);
            }
        }
    } else if (v->inputState == 4) {
        unsigned short h = v->padHeld;
        if (h & 0x40)
            up = 1;
        else if (h & 0x80)
            down = 1;
        if (up || down) {
            res = 1;
            func_020be518(&v->scroller, up, down);
        } else {
            v->inputState = 0;
            _ZN4ntmv3m2d12ScrollButton16setArrowsPressedEbb(v->scrollBtn, 0, 0);
        }
    }
    return res;
}

// rom: 0x20bd968 handleButtons (ntmv::m2d::ManualViewer::handleButtons)
extern "C" int handleButtons(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (v->toc->isScrolling())
        return 0;
    int r = 0;
    unsigned short t = v->padTrig;
    if (t & 0x20) {
        if (v->toc->stepPrev()) {
            showCurrentPage(v);
            r = 1;
        }
    } else if (t & 0x10) {
        if (stepNext(v->toc)) {
            showCurrentPage(v);
            r = 1;
        }
    } else if (t & 4) {
        unsigned char sel;
        r = v->toc->handleToggle(&sel);
        if (r)
            v->openSelected(sel);
    } else if (t & 1) {
        showScrollIndicators(v, v->toc->toggleArrows());
        r = 1;
    } else if (t & 8) {
        v->requestExit();
        r = 1;
    }
    return r;
}

namespace ntmv { namespace m2d {
// 0x020bda3c: open the current TOC selection, or the guide page when `guide` is set.
// rom: 0x020bda3c _ZN4ntmv3m2d12ManualViewer12openSelectedEi
void ManualViewer::openSelected(int guide) {
    if (guide) {
        ::showGuide(this);
        return;
    }
    if (toc->selectedRowA() == -1) return;
    ::showCurrentPage(this);
}

// 0x020bda70: close the TOC and raise the exit flag.
// rom: 0x020bda70 _ZN4ntmv3m2d12ManualViewer11requestExitEv
void ManualViewer::requestExit() {
    toc->playPageSound();
    exitRequested = true;
}

// 0x020bda90: copy the three font pointers and share the array with the scroller.
// The C-linkage name is the existing analyst-assigned label.
// rom: 0x020bda90 _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv
extern "C" void _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv(
    ManualViewer* self, NNSG2dFont* const* fonts) {
    for (int i = 0; i < 3; i++) self->textEnv.fonts[i] = fonts[i];
    self->scroller.fonts = self->textEnv.fonts;
}
}}
// rom: 0x020bdabc clearVideoMemory
#define F(T, p, o) (*(T *)((char *)(p) + (o)))
extern "C" int func_0201500c(...);
extern "C" int func_02015b10(...);
extern "C" int func_02015448(...);
extern "C" int clearVideoMemory(void)
{
    int r0, r1, r2, r4, r5, r6, r7;
    r0 = 511;
    r0 = func_0201500c(r0);
    r7 = 0;
    r0 = r7;
    r1 = 0x6800000;
    r2 = 0xA4000;
    r0 = func_02015b10(r0, r1, r2);
    r0 = func_02015448();
    r6 = 192;
    r5 = 1024;
    r0 = r6;
    r2 = r5;
    r1 = 0x7000000;
    r0 = func_02015b10(r0, r1, r2);
    r0 = r7;
    r4 = 0x5000000;
    r1 = r4;
    r2 = r5;
    r0 = func_02015b10(r0, r1, r2);
    r0 = r6;
    r1 = r5 - 0xF9000000;
    r2 = r5;
    r0 = func_02015b10(r0, r1, r2);
    r0 = r7;
    r1 = r4 + 1024;
    r2 = r5;
    r0 = func_02015b10(r0, r1, r2);
    return r0;
}

// rom: 0x20bdb34 initVideo (ntmv::m2d::ManualViewer::initVideo)
#define REG16(a) (*(volatile unsigned short*)(a))
// Sets both screens up for the manual: the main engine on the bottom screen, BG3 as a direct-colour bitmap
// for the page plus sprites for the UI, VRAM banks to match, and window 0 showing BG3 where the area outside
// it shows the other layers. The screens start out white.
extern "C" void initVideo(void* self)
{
    int objMapping;
    REG_POWCNT1 = (unsigned short)(REG_POWCNT1 & ~POWCNT_MAIN_ON_TOP_SCREEN);
    GX_SetGraphicsMode(DISPLAY_MODE_GRAPHICS, BG_MODE_BG3_EXTENDED, BG0_AS_2D);
    GXS_SetGraphicsMode(BG_MODE_BG3_EXTENDED);

    GX_SetBankForBG(VRAM_BANKS_AB);
    REG_DISPCNT = (REG_DISPCNT & ~DISPCNT_MAP_BASE_MASK) | DISPCNT_MAP_BASE_128K;
    REG_DISPCNT = (REG_DISPCNT & ~DISPCNT_TILE_BASE_MASK) | DISPCNT_TILE_BASE_192K;
    REG_BG0CNT = REG_BG0CNT & ~BGCNT_PRIORITY_MASK;
    REG_BG0CNT = REG_BG0CNT & BGCNT_NO_MOSAIC;
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP_MASK) | BGCNT_TEXT_512x512;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY_MASK) | 1;
    REG_BG1CNT = REG_BG1CNT & BGCNT_NO_MOSAIC;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP_MASK) | (BGCNT_TEXT_512x512 | BGCNT_MAP_8K);
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY_MASK) | 2;
    REG_BG2CNT = REG_BG2CNT & BGCNT_NO_MOSAIC;
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP_MASK) | (BGCNT_TEXT_256x512 | BGCNT_MAP_16K);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY_MASK) | 3;
    REG_BG3CNT = REG_BG3CNT & BGCNT_NO_MOSAIC;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP_MASK) | BGCNT_DIRECT_BITMAP_256x256;

    GX_SetBankForSubBG(VRAM_BANK_C);
    REG_BG3CNT_SUB = REG_BG3CNT_SUB & ~BGCNT_PRIORITY_MASK;
    REG_BG3CNT_SUB = REG_BG3CNT_SUB & BGCNT_NO_MOSAIC;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & BGCNT_KEEP_MASK) | BGCNT_DIRECT_BITMAP_256x256;

    GX_SetBankForOBJ(VRAM_BANK_E);
    objMapping = m2d_GetObjMapping();
    REG_DISPCNT = (REG_DISPCNT & DISPCNT_CLEAR_OBJ_MAPPING) | objMapping;
    GX_SetBankForOBJExtPltt(VRAM_BANK_F);
    GX_SetBankForSubOBJ(VRAM_BANK_D);
    objMapping = m2d_GetObjMapping();
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & DISPCNT_CLEAR_OBJ_MAPPING) | objMapping;
    GX_SetBankForSubOBJExtPltt(VRAM_BANK_I);

    REG_DISPCNT = (REG_DISPCNT & ~DISPCNT_LAYERS_MASK) | DISPCNT_LAYERS_BG3_OBJ;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~DISPCNT_LAYERS_MASK) | DISPCNT_LAYERS_BG3_OBJ;
    GXx_SetMasterBrightness_(MASTER_BRIGHT, MASTER_BRIGHTNESS_WHITE);
    GXx_SetMasterBrightness_(MASTER_BRIGHT_SUB, MASTER_BRIGHTNESS_WHITE);
    _ZN4ntmv3m2d18m2d_SetBlendWindowEv();
    REG_WININ = (REG_WININ & ~WINDOW_LAYERS_MASK) | WINDOW_BG3_BLEND;
    REG_WINOUT = (REG_WINOUT & ~WINDOW_LAYERS_MASK) | WINDOW_BG0_BG1_BG2_OBJ_BLEND;
    REG_WININ_SUB = (REG_WININ_SUB & ~WINDOW_LAYERS_MASK) | WINDOW_BG3_BLEND;
    REG_WINOUT_SUB = (REG_WINOUT_SUB & ~WINDOW_LAYERS_MASK) | WINDOW_BG0_BG1_BG2_OBJ_BLEND;
}
#undef REG16

// rom: 0x20bdd60 showPage (ntmv::m2d::ManualViewer::showPage)
// Goes to the page `name` of an archive: fades out the current page while it slides off, loads the new
// one, resets the scroll widgets to it and fades it in. `backward` slides the other way.
extern "C" void showPage(void* self, const char* name, ntmv::m2d::ArcResourceAccessor* resources, int backward)
{
    M2::ManualViewer* viewer = (M2::ManualViewer*)self;
    int i, fade, slideX;
    const void* pageFile;

    for (i = 0; i < M2::PAGE_FADE_STEPS + 1; i++) {
        fade = (i * M2::PAGE_FADE_MAX) / M2::PAGE_FADE_STEPS;
        viewer->updateScroll();
        OS_WaitVBlankIntr();
        setFade(viewer, fade);
        slideX = 0;
        if (fade > M2::PAGE_SLIDE_START)
            slideX = ((fade - M2::PAGE_SLIDE_START) << M2::PAGE_SLIDE_DISTANCE_SHIFT) / (M2::PAGE_FADE_MAX - M2::PAGE_SLIDE_START);
        if (backward) slideX = -slideX;
        applyScroll(viewer, slideX);
    }

    resetDragHistory(viewer);
    viewer->scrollBtn->total = 0;
    viewer->scrollBtn->setOffset(0);
    {
        int screen;
        for (screen = 0; screen < 2; screen++) {
            viewer->indicator[screen]->total = 0;
            viewer->indicator[screen]->setOffset(0);
        }
    }
    unloadPage(viewer);

    pageFile = resources->findSub(M2::MANUAL_RESOURCE_PAGE, name);
    if (pageFile) {
        M2::Allocator allocator;
        allocator.heap = (M2::Heap*)viewer;
        viewer->curPage = M2::m2d_NewPage(&allocator);
        ::Page_load(viewer->curPage, &allocator, pageFile, resources);
        viewer->curPage->y = M2::MANUAL_LOWER_VIEW_HEIGHT;
        PageScroller_SetPage(&viewer->scroller, viewer->curPage);
        viewer->scrollBtn->total = viewer->scroller.page->height;
        viewer->scrollBtn->setOffset(viewer->scroller.top);
        for (i = 0; i < 2; i++) {
            viewer->indicator[i]->total = viewer->scroller.page->height;
            viewer->indicator[i]->setOffset(viewer->scroller.top);
        }
    }

    OS_WaitVBlankIntr();
    M2::m2d_SetBackdrop(viewer->curPage->bgColor);
    i = M2::PAGE_FADE_STEPS + 1;
    while (i > 0) {
        i--;
        fade = (i * M2::PAGE_FADE_MAX) / M2::PAGE_FADE_STEPS;
        viewer->updateScroll();
        OS_WaitVBlankIntr();
        setFade(viewer, fade);
        slideX = 0;
        if (fade > M2::PAGE_SLIDE_START)
            slideX = -((fade - M2::PAGE_SLIDE_START) << M2::PAGE_SLIDE_DISTANCE_SHIFT) / (M2::PAGE_FADE_MAX - M2::PAGE_SLIDE_START);
        if (backward) slideX = -slideX;
        applyScroll(viewer, slideX);
    }

    if (viewer->toc->arrowsOff != 0) return;
    M2::m2d_SetBlendWindow();
}

// rom: 0x20bdfc0 unloadPage (ntmv::m2d::ManualViewer::unloadPage)
extern "C" void unloadPage(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (v->curPage == 0)
        return;
    M2::Allocator a;
    a.heap = (M2::Heap*)v;
    M2::m2d_DeletePage(&a, v->curPage);
    v->curPage = 0;
    func_020be4c4(&v->scroller, 0);
}
// rom: 0x20be00c loadManualForLanguage (ntmv::m2d::ManualViewer::loadManualForLanguage)
extern "C" void loadManualForLanguage(void* self, unsigned short lang)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (lang == 0) {
        unsigned char cfg[0x58];
        func_020198e4(cfg);
        lang = ((unsigned short*)s_langCodeTable_u16x8)[cfg[0]];
    }
    M2::ArcResourceAccessor* arc = &v->arc;
    if (!arc->exists(0x6e746d63, lang, (const char*)data_02127178)) {
        ManualLanguageList r;
        func_020bf09c(&r, data_02127180, &v->arc);
        lang = *r.langs;
    }
    M2::ArcResourceAccessor* a1 = &v->arc;
    a1->setSub(lang);
    M2::ArcResourceAccessor* a2 = &v->gpArc;
    a2->setSub(lang);
}

// rom: 0x20be0c4 loadManual (ntmv::m2d::ManualViewer::loadManual)
extern "C" void loadManual(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    M2::Allocator a;
    a.heap = (M2::Heap*)v;
    v->tocData = (M2::TocData*)func_020be128((int)&a);
    M2::m2d_TocData_load(v->tocData, (const char*)data_02127178, &v->arc, &a);
    v->toc->setToc(v->tocData);
    if (v->toc->selectedRowA() != -1)
        showCurrentPage(v);
    else
        showGuide(v);
}

// rom: 0x020be128 func_020be128
extern "C" int NNS_FndAllocFromAllocator(...);
extern "C" int _ZN4ntmv3m2d16m2d_TocData_ctorEPNS0_7TocDataE(...);
extern "C" int func_020be128(int r0)
{
    int r1;
    r0 = (F(int, r0, 0));
    r1 = 8;
    r0 = NNS_FndAllocFromAllocator(r0, r1);
    if ((r0) == 0) goto L_20be14c;
    if ((r0) == 0) {
        return r0;
    }
    r0 = _ZN4ntmv3m2d16m2d_TocData_ctorEPNS0_7TocDataE();
    return r0;
L_20be14c:;
    r0 = (0);
    return r0;
}

// rom: 0x20be154 showCurrentPage (ntmv::m2d::ManualViewer::showCurrentPage)
extern "C" void showCurrentPage(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    int a = v->toc->selectedRowA();
    int b = v->toc->selectedRowB();
    const M2::TocItem* it = &v->tocData->items[(short)a];
    const char* name;
    if (b == -1)
        name = it->page;
    else
    {
        const char** cp = it->childPages;
        name = cp[v->toc->selectedRowB()];
    }
    int key = ((a + 1) << 16) | (b + 1);
    showPage(v, name, &v->arc, v->lastPageKey > key);
    M2::m2d_HeaderSetTitle(v->header, it->shortTitle, (unsigned short)a);
    v->lastPageKey = key;
}
// rom: 0x020be1f4 showGuide
extern "C" unsigned int data_02127188;
extern "C" void showGuide(void* self)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    showPage(v, (const char*)&data_02127188, &v->gpArc, 1);
    M2::m2d_HeaderSetTitle(v->header, func_020be9e4(&v->scroller), 0xffff);
    v->lastPageKey = 0;
}
