// detail::ItemsPanel: scrolling list of ManualButton rows (owner: DecompM2d.M2dItems, ROM 0x020b8f0c..0x020ba004).
// Layout from the ctor (0x020b8f0c) and users; allocated size is 0x40 (ManualTocPanel::ctor 0x020ba7e0).
#pragma once
#include "m2d.h"
#include "uielement.h"
#include "manualbutton.h"
#include "nns_text.h"
#include "nns_char_canvas.h"
namespace ntmv { namespace m2d {

// Three font objects selected by text size; UI captions use the 16-pixel font.
struct TextEnv { NNSG2dFont* fonts[3]; };
struct ObjTextCanvas {                               // 40 bytes: CharCanvas (24) + TextCanvas (16)
    SDKCharCanvas charCanvas;
    NNSG2dTextCanvas text;
};
int m2d_swprintf(unsigned short* buf, unsigned n, const unsigned short* fmt, ...);   // 0x0200a324

struct ItemRec {                                     // 8 bytes, returned via hidden pointer
    const unsigned short* text;                      // +0
    unsigned char kind;                              // +4
};
typedef ItemRec (*ItemGetter)(const void* user, short index);

struct ItemsPanelDesc {                              // 18 bytes, ROM tables at 0x020def36
    short x, y;                                      // +0,+2   panel position
    unsigned short buttonId;                         // +4      id lookup for ManualButton::init id
    unsigned short extraId;                          // +6      0xffff = none (ManualButton f32)
    unsigned short firstItemId;                      // +8      + row: ManualButton f36
    short itemX;                                     // +10     item x and scroll-button x
    short itemW;                                     // +12     item width
    unsigned short rows;                             // +14     visible rows (rows+1 buttons)
    unsigned short extraChildren;                    // +16     extra children slots after the fixed ones
};

// Order of ItemsPanel's children: scroll up/down, the shades behind them, then the item rows.
enum ItemsPanelChild {
    ITEMS_CHILD_SCROLL_BUTTONS = 0,
    ITEMS_CHILD_SHADES = 2,
    ITEMS_CHILD_ROWS = 4
};
enum ItemsPanelMetrics {
    ITEMS_SCROLL_BUTTON_COUNT = 2,
    ITEMS_SHADE_COUNT = 2,
    ITEMS_ROW_HEIGHT = 20,
    ITEMS_ROW_PITCH = 23,                            // row height plus the gap to the next row
    ITEMS_SHADE_OBJ_ID = 39,
    ITEMS_SCROLL_STEP = 12                           // at most, in pixels per frame
};
// Where a row's texts are drawn in the sprite tiles, in tiles of 8 pixels: the number, then the title.
enum ItemsPanelTextTiles {
    ITEMS_TEXT_ROW_PITCH = 3,
    ITEMS_TEXT_HEIGHT = 4,
    ITEMS_NUMBER_WIDTH = 4,
    ITEMS_TITLE_X = 16,
    ITEMS_TITLE_WIDTH = 20,
    ITEMS_PLAIN_FIRST_Y = 18,                        // rows without a number: below the numbered list's
    ITEMS_PLAIN_WIDTH = 24
};
enum { FONT_ROW_TEXT = 1, TEXT_COLOR_NORMAL = 1 };   // index into TextEnv::fonts; palette color
enum { ITEMS_NO_EXTRA_ID = 0xffff };                 // ItemsPanelDesc::extraId when a row has none

// Readable names for the ROM symbols ItemsPanel::init uses.
#define gItemsPanelScrollButtons data_020def10       // object id and y of each scroll button
#define gItemsPanelShadeY data_02126e64
#define gItemNumberFormat data_02126ef4             // L"%u"
#define ObjTextCanvas_Init _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts
#define m2d_newUIElementArray func_020b80ec
#define m2d_newManualButtonArray func_020b92d0
#define m2d_newShortArray _ZN4ntmv3m2d12m2d_newArrayIsEEPT_PNS0_9AllocatorEj
#define ManualButton_Init func_020bba38
#define ItemsPanel_HitTest func_020b9d58             // (panel, point): child index or -1
// dsd names these two the other way round from what they construct.
#define ScrollButton_New _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE
#define Shade_New _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE

struct InputResult { unsigned char pageChanged, selChanged, selPressed, touchUsed, buttonHit; };  // 5 bytes
struct TouchInput  { short x, y; unsigned char touching, first, released; };

namespace detail {

class ItemsPanel : public UIPanel {
public:
    ItemsPanel();                                    // 0x020b8f0c
    virtual void vf00(Allocator* a);                 // 0x020b931c destroy
    void init(Allocator* a, ObjManager* m, const TextEnv* env, const ItemsPanelDesc* d);   // 0x020b8f68
    void setItemCount(int n);                        // 0x020b9380
    unsigned short slotCount() { return rows + 1; }
    int setSelected(int index);                      // 0x020b9424 -> changed
    int scrollToSelected();                          // 0x020b9478
    int handleInput(InputResult* out, const TouchInput* in);   // 0x020b94ac
    void updatePagerVisibility();                    // 0x020b9688
    void setPage(int page);                          // 0x020b9720
    int scrollToPage(int page);                      // 0x020b9740 -> changed
    void setSelectedHighlight(int on);               // 0x020b9774
    void updateScrollButtons();                      // 0x020b97d4
    void fillNumbered(const ItemRec* recs, int n, int start);   // 0x020b9844
    void drawNumberedItem(const ItemRec* rec, int index);       // 0x020b98f8
    void fillPlain(const ItemRec* recs, int n, short start);    // 0x020b9b58
    void setExtraChild(int i, UIElement* e);         // 0x020b9d30
    int hitTest(Point p);                            // 0x020b9d58 -> child index or -1
    int scrollStep(ItemGetter get, const void* user);      // 0x020b9df0

    const TextEnv* env;         // +28
    unsigned short itemCount;   // +32
    short topIndex;             // +34 first item on the current page (page*rows)
    unsigned short rows;        // +36 visible rows per page
    short page;                 // +38
    unsigned short pageCount;   // +40
    short selected;             // +42 (-1)
    short pressed;              // +44 (-1)  child index being pressed
    ManualButton** buttons;     // +48 rows+1 item buttons (item i lives in slot i % (rows+1))
    short* slotItem;            // +52 rows+1 entries: item index shown by each slot (-1 none)
    short scrollPx;             // +56 current scroll offset in pixels
    short scrollTarget;         // +58 target scroll offset (page*rows*23)
    unsigned char selValid;     // +60 (=1)
};

static inline int ItemsPanel_SlotCount(const ItemsPanel* p) {
    return (unsigned short)(*(volatile unsigned short*)&p->rows + 1);
}

}  // namespace detail

struct TocEntry {                                    // 24 bytes
    int f0;
    const unsigned short* text;                      // +4  (empty -> "(---)")
    int f8, f12, f16;
    unsigned short flag;                             // +20 -> ItemRec::kind
    unsigned short pad22;
};
struct TocTable { TocEntry* entries; };
// 0x020b9fac: ItemGetter over a table of TocEntry
ItemRec m2d_TocItemGetter(const TocTable* t, short index);

}}

// The linker label is provisional; this is a C initializer with by-value Point arguments.
extern "C" ntmv::m2d::ObjTextCanvas*
_ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts(
    ntmv::m2d::ObjTextCanvas*, int, ntmv::m2d::Point, ntmv::m2d::Point, NNSG2dFont*, short);