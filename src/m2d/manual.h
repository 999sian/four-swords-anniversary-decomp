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
#include "page_scroller.h"
#include "manual_asset.h"
struct SDKSoundSequencePlayer;
namespace ntmv { namespace m2d {

// ---- touch / pad input handed down by the app loop (fields as read by the handlers) -------------------
// event returned by ScrollButton::handleInput (0x020b8554): kind 0 = blocked arrow, 1 = scroll request
struct ScrollBtnEvent { unsigned short kind; unsigned char up, down; };
// event returned by ManualTocPanel::handleInput (0x020ba9a4)
struct TocEvent { unsigned short kind; unsigned short arg; };

// ---- sound player (ROM 0x020bec80..0x020bef68, next TU); embedded at ManualViewer+0xfc, size 0x244 -----
struct ManualSoundEntry {
    SDKSoundSequencePlayer* handle;
    unsigned int id, active, touched;
    unsigned char reserved[8];
};
struct SoundPlayer {
    SoundPlayer();
    unsigned int initialized, unk04;
    int count;
    unsigned int unk0c;
    unsigned char archive[0xb4 - 0x10];
    ManualSoundEntry entries[16];
    SDKSoundSequencePlayer* extraHandle;
    unsigned int extraId, extraActive;
    int cursor;
};
void m2d_SoundInit(SoundPlayer* sp, const void* sdat);   // 0x020bec80
void m2d_SoundUpdate(SoundPlayer* sp);                   // 0x020bed14
struct ManualTouchSample { unsigned short x, y, touch, validity; };
struct ManualTouchFilter {
    ManualTouchSample samples[9];
    unsigned char downCount, upCount, held;
    unsigned short x, y;
    ManualTouchFilter();
};

#pragma define_section manual_sound_ctor ".manual_sound_ctor" pcrel32 RX
#pragma section manual_sound_ctor begin
inline __declspec(noinline) SoundPlayer::SoundPlayer() : initialized(0), unk04(0) {}
#pragma section manual_sound_ctor end

#pragma define_section manual_touch_ctor ".manual_touch_ctor" pcrel32 RX
#pragma section manual_touch_ctor begin
inline __declspec(noinline) ManualTouchFilter::ManualTouchFilter()
    : downCount(0), upCount(0), held(0), x(0), y(0)
{
    for (int i = 0; i < 9; i++) {
        samples[i].touch = 0;
        samples[i].validity = 0;
        samples[i].x = 0;
        samples[i].y = 0;
    }
}
#pragma section manual_touch_ctor end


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
void m2d_TocData_ctor(TocData* t);                                         // 0x020b8c00
int  m2d_TocData_load(TocData* t, const char* name, ResourceAccessor* acc, Allocator* ctx);   // 0x020b8c78
void m2d_HeaderSetTitle(PageHeaderPanel* h, const unsigned short* title, unsigned short page);   // 0x020bbbfc

// ManualViewer::inputState: which control owns the current touch or key press
enum ManualInputState {
    MANUAL_INPUT_IDLE = 0,
    MANUAL_INPUT_SCROLL_BUTTON = 1,
    MANUAL_INPUT_TOC = 2,
    MANUAL_INPUT_DRAG = 3,
    MANUAL_INPUT_DPAD = 4
};

enum {
    MANUAL_VIEW_HEIGHT = 322,    // page rows visible over both screens (174 + 148)
    MANUAL_DRAG_SLOP = 3,        // pixels the stylus may move back before a drag reverses
    MANUAL_FLING_MAX_SPEED = 10, // pixels per frame
    MANUAL_FLING_FRICTION = 7    // taken off flingVel every frame (1/16 pixel)
};

enum {
    MANUAL_RESOURCE_PAGE = 0x6e747067,  // "ntpg", for ResourceAccessor::findSub
    MANUAL_LOWER_VIEW_HEIGHT = 174      // page rows visible on the first screen; the page starts below them
};
// showPage's transition: the old page fades out and starts to slide off half way, then the new one
// comes in the same way.
enum {
    PAGE_FADE_STEPS = 12,               // frames each way, plus one
    PAGE_FADE_MAX = 16,
    PAGE_SLIDE_START = 6,               // the fade level it starts to slide at
    PAGE_SLIDE_DISTANCE_SHIFT = 6       // 64 pixels
};
#define PageScroller_SetPage func_020be4c4

class ManualViewer {
public:
    ManualViewer();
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

    SDKAllocator heap;                                    // +0x00
    void* archiveM2MData;                                 // +0x10
    void* archiveM2UData;                                 // +0x14
    unsigned char narcM2M[0x68];                          // +0x18  mount "M2M" (m2dres/manual NARC)
    bool m2mMounted;                                      // +0x80
    unsigned char pad81[3];
    unsigned char narcM2U[0x68];                          // +0x84  mount "M2U"
    bool m2uMounted;                                      // +0xec
    unsigned char padED[3];
    TextEnv textEnv;                                      // +0xf0, three font pointers
    SoundPlayer sound;                                    // +0xfc .. 0x340
    ObjManager* skinLow;                                     // +0x340 (nlv_skin.*)
    ObjManager* skinUp;                                      // +0x344 (nlv_skin_up_obj.*)
    TocData* tocData;                                     // +0x348
    UIPanel* panels[2];                                   // +0x34c,+0x350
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
    ManualTouchFilter touch;                              // +0x403a6
    ArcResourceAccessor gpArc;                            // +0x403f8 (M2M:/gpArc)
    ArcResourceAccessor arc;                              // +0x40500 (M2M:/arc)
    int lastPageKey;                                      // +0x40608 (chapter+1)<<16 | (sub+1)
    short dragStartY;                                     // +0x4060c stylus y where the drag (or its last reversal) began
    short dragLastY;                                      // +0x4060e stylus y last frame
    short dragDir;                                        // +0x40610 -1 up, 1 down, 0 not moved yet
    short dragStartTop;                                   // +0x40612 scroller.top at dragStartY
    short dragAnchorY;                                    // +0x40614 furthest stylus y in the current direction
    short dragDelta[3];                                   // +0x40616 last three stylus movements, newest first
    short flingVel;                                       // +0x4061c speed after release, 1/16 pixel per frame
    short inputState;                                     // +0x4061e ManualInputState
    bool dragArea;                                        // +0x40620 the drag began on the page, not on the TOC
    bool exitRequested;                                   // +0x40621
    bool f622, f623, f624;                                // +0x40622.. (see shutdown)
};

#pragma define_section manual_viewer_ctor ".manual_viewer_ctor" pcrel32 RX
#pragma section manual_viewer_ctor begin
inline __declspec(noinline) ManualViewer::ManualViewer()
    : archiveM2MData(0), archiveM2UData(0), m2mMounted(false), m2uMounted(false),
      skinLow(0), skinUp(0), tocData(0), header(0), toc(0), uiTextPage(0), scrollBtn(0),
      curPage(0), padTrig(0), pad403A2(0), padHeld(0), lastPageKey(0),
      dragStartY(0), dragLastY(0), dragDir(0), dragStartTop(0), dragAnchorY(0),
      flingVel(0), inputState(0), dragArea(false), exitRequested(false),
      f622(false), f623(false), f624(false)
{
    for (int i = 0; i < 3; i++) textEnv.fonts[i] = 0;
    for (int i = 0; i < 2; i++) panels[i] = 0;
    for (int i = 0; i < 2; i++) indicator[i] = 0;
}
#pragma section manual_viewer_ctor end

extern "C" void _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv(
    ManualViewer* self, NNSG2dFont* const* fonts);

}}
