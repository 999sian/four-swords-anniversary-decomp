// ManualViewer: the top-level object of the DSi digital manual (ROM 0x020bc99c init, 0x020bd00c..0x020be3e0 methods).
// Owner: DecompM2d.M2dManual.  It owns the two archive mounts (M2M:/arc, M2U:/gpArc accessors), the skins, the
// UI tree (header + table of contents + scroll widgets) and the 256x512 direct-colour page bitmap that a
// PageScroller blits to BG3 of both screens.  Offsets below are verified against the ROM.
#pragma once
#include "m2d.h"
#include "uielement.h"
#include "pane.h"
#include "resource.h"
#include "manualtoc.h"
#include "manualbutton.h"
namespace ntmv { namespace m2d {

// ---- touch / pad input handed down by the app loop (fields as read by the handlers) -------------------
// event returned by ScrollButton::handleInput (0x020b8554): kind 0 = blocked arrow, 1 = scroll request
struct ScrollBtnEvent { unsigned short kind; unsigned char up, down; };
// event returned by ManualTocPanel::handleInput (0x020ba9a4)
struct TocEvent { unsigned short kind; unsigned short arg; };

// ---- sound player (ROM 0x020bec80..0x020bef68, next TU); embedded at ManualViewer+0xfc, size 0x244 -----
struct SoundPlayer { unsigned char raw[0x244]; };
void m2d_SoundInit(SoundPlayer* sp, const void* sdat);   // 0x020bec80
void m2d_SoundUpdate(SoundPlayer* sp);                   // 0x020bed14

// ---- PageScroller (ROM 0x020be434..0x020be9e4): vertical window over the page's layout ----------------
// Renders the current Page into the shared bitmap and tracks the visible rows [top, bottom).
struct PageScroller {
    PageScroller();                           // 0x020be470 (zeroes)
    void setOwner(void* owner);               // 0x020be4bc
    void setPage(Page* page);                 // 0x020be4c4 (page==0 just clears)
    void resetPosition();                     // 0x020be4e8
    int  scrollByKey(int up, int down);       // 0x020be518 -> moved (starts a 4px/frame slide)
    int  scrollBy(int dy);                    // 0x020be5a4
    int  update(unsigned char* moved);        // 0x020be66c -> changed rows, *moved set if a jump was made
    void render();                            // 0x020be798 (redraw dirty rows)
    int  contentHeight();                     // 0x020be860
    int  canScroll();                         // 0x020be8c0 contentHeight() > viewH
    void setWallpaper(const void* w);         // 0x020be8e0
    const unsigned short* pageTitle();        // 0x020be9e4 curPage->title

    void* owner;                              // +0
    Page* page;                               // +4
    const void* const* palettes;              // +8  (set by ManualViewer::setPalettes)
    short viewW, viewH;                       // +12,+14  (0x100, 0x142)
    unsigned short* bitmap;                   // +16
    short bitmapW, bitmapH;                   // +20,+22  (0x100, 0x200)
    const void* wallpaper;                    // +24
    short top, bottom;                        // +28,+30  visible rows
    short blitTop, blitBottom;                // +32,+34  rows already sent to VRAM
    short target;                             // +36
    short pad38;                              // +38
    unsigned char dirty;                      // +40
};

// ---- ROM externals used by ManualViewer (implemented in other slices/TUs) --------------------------------
void m2d_LoadBGRows(const void* src, unsigned offset, unsigned size);      // 0x020bd2c0 -> 0x02013d28
void m2d_LoadBGRowsSub(const void* src, unsigned offset, unsigned size);   // 0x020bd2cc -> 0x02013c6c
typedef void (*BlitFn)(const void*, unsigned, unsigned);
void m2d_ScrollerBlit(PageScroller* s, const Point* range, BlitFn fn);     // 0x020bc43c (M2dSkin)
void m2d_ScrollerFlush(void* buf, unsigned size);                          // 0x020184b8 DC_FlushRange
void m2d_WaitVBlank();                                                     // 0x020197b8
void m2d_SkinUpdate(ObjManager* s);                                           // 0x020bc36c
void m2d_SetBackdrop(unsigned short color);                                // 0x020bc3fc
void m2d_SetBlendWindow();                                                 // 0x020bc3d4
Page* m2d_NewPage(Allocator* ctx);                                            // 0x020bcd60
void m2d_DeletePage(Allocator* ctx, Page* p);                                 // 0x020bc7b8
void Page_load(Page* p, Allocator* ctx, const void* res, ResourceAccessor* acc);   // 0x020b4f00
void m2d_TocData_ctor(TocData* t);                                         // 0x020b8c00
int  m2d_TocData_load(TocData* t, const char* name, ResourceAccessor* acc, Allocator* ctx);   // 0x020b8c78
void m2d_HeaderSetTitle(PageHeaderPanel* h, const unsigned short* title, unsigned short page);   // 0x020bbbfc

class ManualViewer {
public:
    // ---- 0x020bc99c init (M2dSkin) ---------------------------------------------------------------
    // ---- this slice ------------------------------------------------------------------------------
    void updateScroll();                                  // 0x020bd00c
    void applyScroll(short xOffset);                      // 0x020bd128
    int  handleTocInput(const TouchInput* in);            // 0x020bd2d8
    int  handleScrollButton(const TouchInput* in);        // 0x020bd3b0
    int  handleDrag(const TouchInput* in);                // 0x020bd474
    int  handleDpadScroll();                              // 0x020bd830
    int  handleButtons();                                 // 0x020bd968
    void openSelected(int guide);                         // 0x020bda3c
    void requestExit();                                   // 0x020bda70
    void setPalettes(const void* const src[3]);           // 0x020bda90
    void clearVideoMemory();                              // 0x020bdabc
    void initVideo();                                     // 0x020bdb34
    void showPage(const char* name, ArcResourceAccessor* acc, int backward);   // 0x020bdd60
    void unloadPage();                                    // 0x020bdfc0
    void loadManualForLanguage(unsigned short lang);      // 0x020be00c
    void loadManual();                                    // 0x020be0c4
    void showCurrentPage();                               // 0x020be154
    void showGuide();                                     // 0x020be1f4
    // ---- following functions (0x020be244..0x020be3e0) ---------------------------------------------
    void shutdown();                                      // 0x020be244
    void resetDragHistory();                              // 0x020be2f8
    void setFade(int level);                              // 0x020be32c
    void setWindowSlide(int x);                           // 0x020be370
    void showScrollIndicators(int tall);                  // 0x020be3e0

    unsigned char heap[0x18];                             // +0x00  Heap object handed out as Allocator.heap
    unsigned char narcM2M[0x68];                          // +0x18  mount "M2M" (m2dres/manual NARC)
    bool m2mMounted;                                      // +0x80
    unsigned char pad81[3];
    unsigned char narcM2U[0x68];                          // +0x84  mount "M2U"
    bool m2uMounted;                                      // +0xec
    unsigned char padED[3];
    const void* palettes[3];                              // +0xf0
    SoundPlayer sound;                                    // +0xfc .. 0x340
    ObjManager* skinLow;                                     // +0x340 (nlv_skin.*)
    ObjManager* skinUp;                                      // +0x344 (nlv_skin_up_obj.*)
    TocData* tocData;                                     // +0x348
    UIPanel* panelUp;                                     // +0x34c {header, indicator[0]}
    UIPanel* panelLow;                                    // +0x350 {toc, indicator[1]}
    PageHeaderPanel* header;                              // +0x354
    ManualTocPanel* toc;                                  // +0x358
    Page* uiTextPage;                                     // +0x35c "000uitext"
    ScrollButton* scrollBtn;                              // +0x360
    ScrollIndicator* indicator[2];                        // +0x364,+0x368
    unsigned char pad36C[4];
    unsigned short bitmap[0x20000];                       // +0x370 256x512 direct colour page bitmap
    PageScroller scroller;                                // +0x40370 (size 0x2c)
    Page* curPage;                                        // +0x4039c
    unsigned short padTrig;                               // +0x403a0 keys pressed this frame
    unsigned short pad403A2;
    unsigned short padHeld;                               // +0x403a4
    unsigned char pad403A6[0x52];
    ArcResourceAccessor gpArc;                            // +0x403f8 (M2M:/gpArc)
    ArcResourceAccessor arc;                              // +0x40500 (M2M:/arc)
    int lastPageKey;                                      // +0x40608 (chapter+1)<<16 | (sub+1)
    short dragStartY;                                     // +0x4060c
    short dragLastY;                                      // +0x4060e
    short dragDir;                                        // +0x40610
    short dragStartTop;                                   // +0x40612
    short dragAnchorY;                                    // +0x40614
    short dragDelta[3];                                   // +0x40616
    short flingVel;                                       // +0x4061c
    short inputState;                                     // +0x4061e 0 idle,1 scroll button,2 toc,3 drag,4 dpad
    bool dragArea;                                        // +0x40620
    bool exitRequested;                                   // +0x40621
    bool f622, f623, f624;                                // +0x40622.. (see shutdown)
};

}}
