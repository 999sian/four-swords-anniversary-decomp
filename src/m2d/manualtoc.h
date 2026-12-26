// ntmv::m2d::ManualTocPanel -- table-of-contents screen of the digital manual (owner: M2dToc).
// Layout from ctor 0x020ba004 / init 0x020ba0d0 / methods 0x020ba71c..0x020bb980. Class size 0xb0.
// manualtoc.cpp implements all of ROM 0x020ba004..0x020bba00. init, handleInput, update, applyToHw,
// rebuildChildList, updatePager, stepNext and showBanner are ROM transcriptions exported under their
// dsd names (func_020ba0d0, func_020ba9a4, func_020bacb8, func_020baef4, and the bare C names), so
// those members are declared here for the layout and never defined.
#pragma once
#include "m2d.h"
#include "uielement.h"
#include "itemspanel.h"
#include "manualbutton.h"
namespace ntmv { namespace m2d {

// One row of the parsed NTMC file (see tools/formats/ntmanual.py, loader 0x020b8a5c). 24 bytes.
struct TocItem {
    const char* page;                    // +0   page name (nap1 string) or NULL: section without a page of its own
    const unsigned short* title;         // +4   UTF-16 title
    const unsigned short* shortTitle;    // +8
    const char** childPages;             // +12  [childCount]
    const unsigned short** childTitles;  // +16  [childCount]
    unsigned short childCount;           // +20
};
// Parsed NTMC (loader 0x020b8cbc): array of TocItem + count.
struct TocData {
    TocItem* items;          // +0
    unsigned short count;    // +4
};

// 0x020b8ef8: -1 if the item has its own page, else 0 (initial selection of the child list)
int m2d_TocItemDefaultChild(const TocItem* item);
// 0x020beda0: play a UI sound effect (id, volume 0..127)
void m2d_PlaySound(void* sound, int id, int volume);
UIStatic* UIStatic_New(Allocator* a);                      // 0x020b88b0
ManualButton* ManualButton_New(Allocator* a);              // 0x020b9258

// What a touch on the panel asks the viewer to do: the x of handleInput's outPos (y is its argument)
enum TocEventKind {
    TOC_EVENT_NONE = 0,
    TOC_EVENT_EXIT = 1,
    TOC_EVENT_ARROWS = 2,           // the pager arrows were toggled; argument: arrowsOff
    TOC_EVENT_OPEN = 3,             // buttons[0] was toggled; argument: flag172
    TOC_EVENT_SECTION_PAGE = 4,     // show the page of the section just selected
    TOC_EVENT_CHILD_PAGE = 5        // the same for one of its child pages
};

// Sound ids for func_020beda0
enum ManualSound {
    MANUAL_SOUND_PRESS = 0,
    MANUAL_SOUND_ALREADY_SELECTED = 1,
    MANUAL_SOUND_SELECT = 2,
    MANUAL_SOUND_SLIDE = 3,         // a list turns its page, or the lists slide
    MANUAL_SOUND_DISABLED = 5
};
#define MANUAL_SOUND_PAN 0x80

// ManualTocPanel::lists
enum { TOC_LIST_SECTIONS = 0, TOC_LIST_CHILDREN = 1, TOC_LISTS = 2 };

// What handleTouch can hit: `buttons` and the four elements that follow it in the panel, as one array
enum TocTouchTarget {
    TOC_TOUCH_NONE = -1,
    TOC_BUTTON_OPEN = 0,
    TOC_BUTTON_EXIT = 1,
    TOC_BUTTON_ARROWS = 2,
    TOC_BUTTON_PREV = 3,
    TOC_BUTTON_NEXT = 4,
    TOC_BUTTONS = 5,
    TOC_BAR_A = 5,
    TOC_BAR_B = 6,
    TOC_FRAME_SECTIONS = 7,         // frameA, over the list of sections while the child list is in view
    TOC_FRAME_CHILDREN = 8,         // frameB, over the child list while the list of sections is in view
    TOC_TOUCH_TARGETS = 9
};

// ManualTocPanel::mode
enum TocMode {
    TOC_MODE_SECTIONS = 0,          // the list of sections is in view, the child list beside it
    TOC_MODE_CHILDREN = 1,          // the child list slid into view
    TOC_MODE_SECTIONS_ONLY = 2      // the selected section has no child pages, or isn't on screen
};

// Name for the ROM symbol of the hit test: the index of the element under the point, or -1
#define UIElement_FindAt func_020b8e88

// Positions the update slides things between, in pixels
enum TocPanelMetrics {
    TOC_SLIDE_STEP = 32,            // at most, per frame
    TOC_PANEL_OPEN_Y = 0,           // panelA::y with the lists over the page
    TOC_PANEL_CLOSED_Y = 150,       // the same with only its top bar left, at the bottom of the screen
    TOC_PAGER_BAR_Y = 236,          // panelB::y + panelA::y: the pager's bar leaves as the panel opens
    TOC_CHILD_LIST_X = 137          // lists[1]::x beside the list of sections; 0 when it's the one in view
};

// Name for the ROM symbol of the per-frame update
#define ManualTocPanel_Update func_020bacb8

class ManualTocPanel : public UIElement {
public:
    ManualTocPanel();                                                 // 0x020ba004
    // ctx: allocator, objMgr: sprite id manager, env: text environment (font at +4), variant > 64 selects the
    // second button table, labels: 3 UTF-16 button captions, sound: sound player
    void init(Allocator* ctx, ObjManager* objMgr, const TextEnv* env, short variant,
              const unsigned short* const* labels, void* sound);      // 0x020ba0d0
    virtual void vf00(Allocator* a);                                  // 0x020ba80c destroy panels
    virtual void vf01(ObjContext* ctx, Point org);                    // 0x020ba84c layout + sprite positions
    void setToc(const TocData* toc);                                  // 0x020ba948
    int  handleInput(Point* outPos, const TouchInput* in);            // 0x020ba9a4
    int  selectedRowA() const;                                        // 0x020bac20 list[0] selection
    void confirmA(int row);                                           // 0x020bac2c
    int  selectedRowB() const;                                        // 0x020bac58 list[1] selection
    void confirmB(int row);                                           // 0x020bac64
    void setArrowsEnabled(bool v);                           // 0x020bac98 arrowsOff = v; buttons[2]->setKind(v == 0)
    void update();                                                    // 0x020bacb8 per-frame scroll animation
    void applyToHw() const;                                           // 0x020baef4 DISPCNT/BGxHOFS/VOFS
    void refreshRowsA();                                              // 0x020bafb4
    void refreshRowsB();                                              // 0x020bb080
    // ---- M2dButtons slice (0x020bb148..0x020bb9f0)
    void rebuildChildList();                                          // 0x020bb148
    void setPagerDisabled(int a, int b);                              // 0x020bb1bc
    void updatePager();                                               // 0x020bb208
    int  handleTouch(Point* out, const TouchInput* in);               // 0x020bb290
    int  stepPrev();                                                  // 0x020bb450
    int  stepNext();                                                  // 0x020bb56c
    int  toggleFlag172();                                             // 0x020bb660
    int  handleToggle(unsigned char* out);                            // 0x020bb698
    int  toggleArrows();                                              // 0x020bb6c8
    void playPageSound();                                             // 0x020bb70c
    int  isScrolling();                                               // 0x020bb730
    void setMode(int mode);                                           // 0x020bb788
    void updateScrollTarget();                                        // 0x020bb85c
    void showBanner(int flag);                                        // 0x020bb898
    void setFlag172(unsigned char v);                                           // 0x020bb980

    const TocData* toc;                    // +20
    ObjManager* objMgr;                    // +24
    void* sound;                           // +28  played through m2d_PlaySound(sound, id, 0x80)
    UIPanel panelA;                        // +32 (0x20) children {panelTop, panelLists}
    UIPanel panelB;                        // +60 (0x3c) children {buttons[3], buttons[4], barB}
    UIPanel* panelLists;                   // +88  children {lists[0], lists[1]}
    detail::ItemsPanel* lists[2];          // +92, +96
    ManualButton* buttons[5];              // +100..+116 (3/4 = pager arrows: disabled bit set by setPagerDisabled)
    UIStatic* barA;                        // +120
    UIStatic* barB;                        // +124
    UIElement* frameA;                     // +128 (== elemA)
    UIElement* frameB;                     // +132 (== elemB)
    UIStatic* banner;                      // +136
    UIElement* elemA;                      // +140
    UIElement* elemB;                      // +144
    ScrollButton* scrollBtn;               // +148
    short curIndex;                        // +152 (-1)
    short scrollX;                         // +154 (137)
    short mode;                            // +156 (2)
    short scrollTarget;                    // +158 (-48)
    Point bgScroll[3];                     // +160..+171  x/y for BG0..BG2 (written to BGxHOFS/VOFS by applyToHw)
    unsigned char flag172, arrowsOff, bannerOn;   // +172, +173, +174
};

extern "C" void func_020ba0d0(ManualTocPanel*, Allocator*, ObjManager*, const TextEnv*,
                              short, const unsigned short* const*, void*);

}}
