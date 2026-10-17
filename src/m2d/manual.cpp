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
namespace ntmv { namespace m2d { struct MtxFx22; } }
extern "C" void MTX_Identity22_(ntmv::m2d::MtxFx22*);

extern "C" void setWindowSlide(...);
extern "C" void showScrollIndicators(...);

extern "C" void setFade(...);

extern "C" void applyScroll(void*, short);

extern "C" void showCurrentPage(void* self);
extern "C" void showGuide(void* self);
extern "C" void Page_load(...);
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
extern "C" void data_02127180(...);
extern "C" void _ZN4ntmv3m2d14ManualTocPanel6setTocEPKNS0_7TocDataE(...);
extern "C" void _ZNK4ntmv3m2d14ManualTocPanel12selectedRowBEv(...);

extern "C" void func_020be4c4(...);
extern "C" void _ZN4ntmv3m2d22m2d_LoadBGRowsSubThunkEv(...);
extern "C" void _ZN4ntmv3m2d12ManualViewer12openSelectedEi(...);
extern "C" void func_020beda0(...);
extern "C" int contentHeight(...);
extern "C" void _ZN4ntmv3m2d12ManualViewer11requestExitEv(...);
extern "C" void _ZN4ntmv3m2d18m2d_SetBlendWindowEv(...);
extern "C" void func_020bf09c(...);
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
    panelUp->vf01(&ctxUp, o1);
    Point o2;
    o2.x = 0;
    o2.y = 0;
    panelLow->vf01(&ctxLow, o2);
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
extern "C" int handleDrag(void* self, const ntmv::m2d::TouchInput* in)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    if (v->scroller.page == 0 || !func_020be8c0(&v->scroller))
        return 0;

    if (in->first) {
        v->dragArea = in->y < M2::m2d_TocBgOffset(v->toc);
        if (v->dragArea) {
            v->dragStartY = in->y;
            v->dragStartTop = v->scroller.top;
            v->dragLastY = v->dragStartY;
            v->dragDir = 0;
            v->dragAnchorY = v->dragStartY;
            resetDragHistory(v);
            v->inputState = 3;
            v->scroller.dirty = 1;
            return 1;
        }
    }

    if (v->inputState != 3)
        return 0;

    if (v->dragArea) {
        if (in->touching) {
            int cur;
            v->dragDelta[2] = v->dragDelta[1];
            v->dragDelta[1] = v->dragDelta[0];
            cur = in->y;
            v->dragDelta[0] = cur - v->dragLastY;
            if (v->dragDelta[0] != 0) {
                short dir = v->dragDelta[0] < 0 ? -1 : 1;
                if (v->dragDir == 0) {
                    v->dragDir = dir;
                    v->dragAnchorY = cur;
                } else if (v->dragDir != dir) {
                    int d = cur - v->dragAnchorY;
                    if (d < 0)
                        d = -d;
                    if (d <= 3) {
                        cur = v->dragLastY;
                    } else {
                        v->dragDir = dir;
                        v->dragStartY = v->dragAnchorY + (v->dragDelta[0] < 0 ? -3 : 3);
                        v->dragStartTop = v->scroller.top;
                        v->dragAnchorY = cur;
                        v->scroller.dirty = 1;
                    }
                } else {
                    v->dragAnchorY = cur;
                }
            }
            {
                int target = v->dragStartTop + v->dragStartY - cur;
                int max = contentHeight(&v->scroller) - 322;
                if (target < 0)
                    target = 0;
                v->scroller.target = target > max ? max : target;
            }
            v->dragLastY = in->y;
            return 1;
        }
        if (in->released) {
            if (v->dragDelta[0] != 0) {
                int i;
                int sum;
                int neg;
                int q;
                sum = 0;
                for (i = 0; i < 3; i++)
                    sum += v->dragDelta[i];
                neg = sum < 0;
                if (sum < 0)
                    sum = -sum;
                q = sum / 3;
                if (q > 10)
                    q = 10;
                v->flingVel = (neg ? -q : q) << 4;
            } else {
                v->flingVel = 0;
            }
        }
    }

    if (v->flingVel != 0) {
        int max = contentHeight(&v->scroller) - 322;
        int target = v->scroller.top - v->flingVel / 16;
        short speed;
        int m;
        int neg;
        if (target < 0)
            target = 0;
        v->scroller.target = target > max ? max : target;
        speed = v->flingVel;
        neg = speed < 0;
        if (speed < 0)
            speed = -speed;
        m = speed - 7;
        if (m <= 0)
            m = 0;
        v->flingVel = neg ? -m : m;
        if (v->scroller.top == v->scroller.target)
            v->flingVel = 0;
    }
    if (v->flingVel == 0)
        v->inputState = 0;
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

// 0x020bda90: publish three palette pointers and hand their address to the page scroller.
// rom: 0x020bda90 _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv
void ManualViewer::setPalettes(const void* const src[3]) {
    for (int i = 0; i < 3; i++) palettes[i] = src[i];
    *(const void**)((char*)this + 0x40378) = (const void*)palettes;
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
extern "C" void initVideo(void* self)
{
    int blend;
    REG16(0x04000304) = (unsigned short)(REG16(0x04000304) & ~0x8000);
    func_02012eec(1, 3, 0);
    func_02012f54(3);
    func_020148f0(3);
    REG32(0x04000000) = (REG32(0x04000000) & ~0x38000000) | 0x10000000;
    REG32(0x04000000) = (REG32(0x04000000) & ~0x07000000) | 0x03000000;
    REG16(0x04000008) = REG16(0x04000008) & ~3;
    REG16(0x04000008) = REG16(0x04000008) & 0xffbf;
    REG16(0x04000008) = (REG16(0x04000008) & 0x43) | 0xc000;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 1;
    REG16(0x0400000a) = REG16(0x0400000a) & 0xffbf;
    REG16(0x0400000a) = (REG16(0x0400000a) & 0x43) | 0xc400;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 2;
    REG16(0x0400000c) = REG16(0x0400000c) & 0xffbf;
    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0x8800;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
    REG16(0x0400000e) = REG16(0x0400000e) & 0xffbf;
    REG16(0x0400000e) = (REG16(0x0400000e) & 0x43) | 0x6084;
    GX_SetBankForSubBG(4);
    REG16(0x0400100e) = REG16(0x0400100e) & ~3;
    REG16(0x0400100e) = REG16(0x0400100e) & 0xffbf;
    REG16(0x0400100e) = (REG16(0x0400100e) & 0x43) | 0x6084;
    func_02014af4(0x10);
    blend = ((int (*)(void))_ZN4ntmv3m2d16m2d_GetBlendSizeEv)();
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | blend;
    func_02014d1c(0x20);
    func_02015120(8);
    blend = ((int (*)(void))_ZN4ntmv3m2d16m2d_GetBlendSizeEv)();
    REG32(0x04001000) = (REG32(0x04001000) & 0xffcfffef) | blend;
    func_02015210(0x100);
    REG32(0x04000000) = (REG32(0x04000000) & ~0x1f00) | 0x1800;
    REG32(0x04001000) = (REG32(0x04001000) & ~0x1f00) | 0x1800;
    GXx_SetMasterBrightness_((void*)0x0400006c, 0x10);
    GXx_SetMasterBrightness_((void*)0x0400106c, 0x10);
    _ZN4ntmv3m2d18m2d_SetBlendWindowEv();
    REG16(0x04000048) = (REG16(0x04000048) & ~0x3f) | 0x28;
    REG16(0x0400004a) = (REG16(0x0400004a) & ~0x3f) | 0x37;
    REG16(0x04001048) = (REG16(0x04001048) & ~0x3f) | 0x28;
    REG16(0x0400104a) = (REG16(0x0400104a) & ~0x3f) | 0x37;
}
#undef REG16

// rom: 0x20bdd60 showPage (ntmv::m2d::ManualViewer::showPage)
extern "C" void showPage(void* self, const char* name, ntmv::m2d::ArcResourceAccessor* acc, int backward)
{
    M2::ManualViewer* v = (M2::ManualViewer*)self;
    int i, fade, x;
    const void* res;
    for (i = 0; i < 13; i++) {
        fade = (i * 16) / 12;
        _ZN4ntmv3m2d12ManualViewer12updateScrollEv(v);
        OS_WaitVBlankIntr();
        setFade(v, fade);
        x = 0;
        if (fade > 6) x = ((fade - 6) << 6) / 10;
        if (backward) x = -x;
        applyScroll(v, x);
    }
    resetDragHistory(v);
    v->scrollBtn->total = 0;
    _ZN4ntmv3m2d12ScrollButton9setOffsetEi(v->scrollBtn, 0);
    { int j;
    for (j = 0; j < 2; j++) {
        v->indicator[j]->total = 0;
        _ZN4ntmv3m2d15ScrollIndicator9setOffsetEi(v->indicator[j], 0);
    } }
    unloadPage(v);
    res = acc->findSub(0x6e747067, name);
    if (res) {
        M2::Allocator a;
        a.heap = (M2::Heap*)v;
        v->curPage = ((M2::Page* (*)(M2::Allocator*))_ZN4ntmv3m2d11m2d_NewPageEPNS0_9AllocatorE)(&a);
        ::Page_load(v->curPage, &a, res, acc);
        v->curPage->y = 0xae;
        func_020be4c4(&v->scroller, v->curPage);
        v->scrollBtn->total = v->scroller.page->height;
        _ZN4ntmv3m2d12ScrollButton9setOffsetEi(v->scrollBtn, v->scroller.top);
        for (i = 0; i < 2; i++) {
            v->indicator[i]->total = v->scroller.page->height;
            _ZN4ntmv3m2d15ScrollIndicator9setOffsetEi(v->indicator[i], v->scroller.top);
        }
    }
    OS_WaitVBlankIntr();
    _ZN4ntmv3m2d15m2d_SetBackdropEt(v->curPage->bgColor);
    i = 13;
    while (i > 0) {
        i--;
        fade = (i * 16) / 12;
        _ZN4ntmv3m2d12ManualViewer12updateScrollEv(v);
        OS_WaitVBlankIntr();
        setFade(v, fade);
        x = 0;
        if (fade > 6) x = -((fade - 6) << 6) / 10;
        if (backward) x = -x;
        applyScroll(v, x);
    }
    if (((unsigned char*)v->toc)[0xad] != 0) return;
    _ZN4ntmv3m2d18m2d_SetBlendWindowEv();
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
        struct { int a; unsigned short* b; } r;
        func_020bf09c(&r, data_02127180, &v->arc);
        lang = *r.b;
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
