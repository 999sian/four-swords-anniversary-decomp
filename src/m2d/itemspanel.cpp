// detail::ItemsPanel: scrolling list ManualButton rows, ROM 0x020B8F0C..0x020BA004. 
//
// Every function is defined under its dsd/arm9/symbols.txt name, in ROM order, so the object can
// replace the delinked one.  Plain members keep their Itanium names.  The constructor, vf00 and the
// five members dsd lists under C names (handleInput = func_020b94ac, drawNumberedItem, fillPlain,
// hitTest = func_020b9d58, scrollStep) are C-linkage functions taking the panel as their first
// argument: the vtable (slots at data_02126EC0) and the constant tables (data_020DEF10,
// data_02126E64, data_02126EF4, data_02126EFC) belong to other units, so this one must neither
// define the class's key function (vf00) nor emit any data.  The m2d_newArray / m2d_freeArray
// template instances are spelled out so they keep their ROM positions and names; the UIElement*
// instance is the ROM's single copy at 0x020B80EC (func_020b80ec).  0x0200D948, the signed divide,
// is "a5_alloc" in dsd (alias _s32_div_f): C bodies reach it through `%` or by name.
#define EXTERN_C_DECL extern "C"

#include "itemspanel.h"
#include "../region.h"

extern "C" int swprintf(unsigned short* buf, unsigned n, const unsigned short* fmt, ...);

// External callees, under their dsd symbol names.
extern "C" bool contains(ntmv::m2d::UIElement*, ntmv::m2d::Point);
extern "C" void _ZN4ntmv3m2d9UIElement13updatePressedENS0_5PointE(...);
extern "C" void _ZN4ntmv3m2d12ManualButtonC2Ev(...);
extern "C" void _ZN4ntmv3m2d6detail10ItemsPanel11setSelectedEi(...);
extern "C" void _ZN4ntmv3m2d6detail10ItemsPanel12scrollToPageEi(...);

inline void* operator new(unsigned long, void* p) { return p; }

using ntmv::m2d::Allocator;
using ntmv::m2d::ManualButton;
using ntmv::m2d::ObjButton;
using ntmv::m2d::Point;
using ntmv::m2d::UIElement;
using ntmv::m2d::UIStatic;
using ntmv::m2d::detail::ItemsPanel;

// ---- callees and data outside this unit, under their dsd symbol names ----
EXTERN_C_DECL void* NNS_FndAllocFromAllocator(ntmv::m2d::Heap* heap, unsigned size);  // 0x020c2c34
EXTERN_C_DECL void  NNS_FndFreeToAllocator(ntmv::m2d::Heap* heap, void* p);          // 0x020c2c48
EXTERN_C_DECL unsigned long long a5_alloc(int n, int d);   // 0x0200d948 _s32_div_f: quotient r0, remainder r1
EXTERN_C_DECL UIElement** func_020b80ec(Allocator* a, unsigned n);   // 0x020b80ec m2d_newArray<UIElement*>
EXTERN_C_DECL void func_020bba38(ManualButton* b, const Point* pos, const Point* size,
                                 int id, int extra, int item);       // 0x020bba38 ManualButton::init
// dsd names these two the other way round from what they construct.
EXTERN_C_DECL ObjButton* _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE(Allocator* a);  // 0x020b8528: scroll ObjButton
EXTERN_C_DECL UIStatic* _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(Allocator* a);  // 0x020b88b0: shade UIStatic
EXTERN_C_DECL void _ZN4ntmv3m2d7UIPanelC2Ev(UIElement* p);   // 0x020b8020 UIPanel::UIPanel()

struct ScrollBtnDef { unsigned short id; short y; };
EXTERN_C_DECL const ScrollBtnDef data_020def10[2];      // { {33, -23}, {32, 115} }: scroll buttons
EXTERN_C_DECL const short data_02126e64[2];             // { -29, 121 }: shade y
EXTERN_C_DECL const unsigned short data_02126efc[];     // L"(---)": empty TOC entry
EXTERN_C_DECL const unsigned short data_02126ef4[];
EXTERN_C_DECL void* data_02126ec0[];                    // ItemsPanel vtable slots

static inline int sdiv(int n, int d) { return (int)a5_alloc(n, d); }
static inline int smod(int n, int d) { return (int)(a5_alloc(n, d) >> 32); }

// ---- this unit's C-linkage functions ----
EXTERN_C_DECL ItemsPanel* _ZN4ntmv3m2d6detail10ItemsPanelC2Ev(ItemsPanel* p);
EXTERN_C_DECL ManualButton** func_020b92d0(Allocator* a, unsigned n);
EXTERN_C_DECL short* _ZN4ntmv3m2d12m2d_newArrayIsEEPT_PNS0_9AllocatorEj(Allocator* a, unsigned n);
EXTERN_C_DECL void _ZN4ntmv3m2d13m2d_freeArrayIsEEvPNS0_9AllocatorEPT_(Allocator* a, void* p);
EXTERN_C_DECL void _ZN4ntmv3m2d13m2d_freeArrayIPNS0_12ManualButtonEEEvPNS0_9AllocatorEPT_(Allocator* a, void* p);
EXTERN_C_DECL int  func_020b94ac(ItemsPanel* p, ntmv::m2d::InputResult* out, const ntmv::m2d::TouchInput* in);
EXTERN_C_DECL void drawNumberedItem(ItemsPanel* p, const ntmv::m2d::ItemRec* rec, int index);
EXTERN_C_DECL void fillPlain(ItemsPanel* p, const ntmv::m2d::ItemRec* recs, int n, short start);
EXTERN_C_DECL int  func_020b9d58(const ItemsPanel* p, Point* pt);
EXTERN_C_DECL int  scrollStep(ItemsPanel* p, ntmv::m2d::ItemGetter get, const void* user);
namespace ntmv { namespace m2d { ManualButton* ManualButton_New(Allocator* a); }}

// rom: 0x020b8f0c _ZN4ntmv3m2d6detail10ItemsPanelC2Ev (ItemsPanel::ItemsPanel)
EXTERN_C_DECL ItemsPanel* _ZN4ntmv3m2d6detail10ItemsPanelC2Ev(ItemsPanel* p) {
    _ZN4ntmv3m2d7UIPanelC2Ev(p);
    *(void***)p = data_02126ec0;
    p->env = 0;
    p->itemCount = 0; p->topIndex = 0; p->rows = 0; p->page = 0; p->pageCount = 0;
    p->selected = -1; p->pressed = -1;
    p->buttons = 0;
    p->scrollPx = 0; p->scrollTarget = 0;
    p->selValid = 1;
    return p;
}

namespace ntmv { namespace m2d {

// ItemsPanel::rows (+36), re-read at every use: the ROM's compiler keeps no
// loaded copy alive here, so go through a volatile lvalue to force one load per use.
#define M2D_ROWS(p) (*(volatile unsigned short*)((char*)(p) + 36))

namespace detail {

// rom: 0x020b8f68 _ZN4ntmv3m2d6detail10ItemsPanel4initEPNS0_9AllocatorEPNS0_10ObjManagerEPKNS0_7TextEnvEPKNS0_14ItemsPanelDescE
// Builds the panel described by desc: one button per visible row plus a spare for scrolling, the
// two scroll buttons and their (initially hidden) shades. Extra child slots are left empty.
void ItemsPanel::init(Allocator* allocator, ObjManager* objMgr, const TextEnv* textEnv, const ItemsPanelDesc* desc) {
    Point origin; origin.x = desc->x; origin.y = desc->y; x = origin.x; y = origin.y; w = 256; h = 192;
    env = textEnv;
    unsigned short visibleRows = desc->rows;
    rows = visibleRows;
    count = desc->extraChildren + (unsigned short)((unsigned short)(visibleRows + 1) + ITEMS_CHILD_ROWS);
    children = m2d_newUIElementArray(allocator, (unsigned short)count);
    buttons = m2d_newManualButtonArray(allocator, (unsigned short)(rows + 1));
    slotItem = m2d_newShortArray(allocator, (unsigned short)(rows + 1));
    for (int i = 0; i < (unsigned short)count; i++) children[i] = 0;
    for (unsigned short i = 0; i < (unsigned short)(rows + 1); i++) {
        unsigned short itemId = desc->firstItemId + i;
        buttons[i] = ManualButton_New(allocator);
        int extra = (desc->extraId == ITEMS_NO_EXTRA_ID) ? -1 : ObjManager_AllocId(objMgr, desc->extraId);
        Point pos; Point size; size.x = desc->itemW; size.y = ITEMS_ROW_HEIGHT; pos.x = desc->itemX; pos.y = (short)(i * ITEMS_ROW_PITCH);
        ManualButton_Init(buttons[i], &pos, &size, ObjManager_AllocId(objMgr, desc->buttonId), extra, ObjManager_AllocId(objMgr, itemId));
        children[i + ITEMS_CHILD_ROWS] = buttons[i];
        slotItem[i] = -1;
    }
    for (unsigned short i = 0; i < ITEMS_SCROLL_BUTTON_COUNT; i++) {
        ObjButton* button = ScrollButton_New(allocator);
        Point pos; Point size; size.x = 51; size.y = 20; pos.x = desc->itemX; pos.y = gItemsPanelScrollButtons[i].y;
        button->init(&pos, &size, ObjManager_AllocId(objMgr, gItemsPanelScrollButtons[i].id));
        children[i] = button;
    }
    for (unsigned short i = 0; i < ITEMS_SHADE_COUNT; i++) {
        UIStatic* shade = Shade_New(allocator);
        Point pos; Point size; size.x = 192; size.y = 32; pos.x = -27; pos.y = gItemsPanelShadeY[i];
        shade->init(&pos, &size, ObjManager_AllocId(objMgr, ITEMS_SHADE_OBJ_ID));
        shade->setVisible(0);
        children[i + ITEMS_CHILD_SHADES] = shade;
    }
}

}  // namespace detail

// rom: 0x020b9258 ManualButton_New
// Placement construction through the C2 constructor; the inner null test is the one a
// new-expression emits for the constructed pointer.
ManualButton* ManualButton_New(Allocator* a)
{
    void* m = NNS_FndAllocFromAllocator(a->heap, sizeof(ManualButton));
    if (m != 0) {
        if (m == 0) return (ManualButton*)m;
        return ((ManualButton* (*)(void*))_ZN4ntmv3m2d12ManualButtonC2Ev)(m);
    }
    return 0;
}

}}

// m2d_newArray<short>: allocate n halfwords (at least one) and zero them.
// rom: 0x020b9284 _ZN4ntmv3m2d12m2d_newArrayIsEEPT_PNS0_9AllocatorEj
EXTERN_C_DECL short* _ZN4ntmv3m2d12m2d_newArrayIsEEPT_PNS0_9AllocatorEj(Allocator* a, unsigned n) {
    short* p = (short*)NNS_FndAllocFromAllocator(a->heap, (n ? n : 1) * sizeof(short));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) new (&p[i]) short(0);
    return p;
}

// m2d_newArray<ManualButton*> (dsd func_020b92d0; dsd gives the template name to 0x020b56dc).
// rom: 0x020b92d0 func_020b92d0
EXTERN_C_DECL ManualButton** func_020b92d0(Allocator* a, unsigned n) {
    ManualButton** p = (ManualButton**)NNS_FndAllocFromAllocator(a->heap, (n ? n : 1) * sizeof(ManualButton*));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) new (&p[i]) ManualButton*(0);
    return p;
}

// rom: 0x020b931c _ZN4ntmv3m2d6detail10ItemsPanel4vf00EPNS0_9AllocatorE (ItemsPanel::vf00, destroy)
EXTERN_C_DECL void _ZN4ntmv3m2d6detail10ItemsPanel4vf00EPNS0_9AllocatorE(ItemsPanel* p, Allocator* a) {
    _ZN4ntmv3m2d13m2d_freeArrayIPNS0_12ManualButtonEEEvPNS0_9AllocatorEPT_(a, p->slotItem);   // 0x020b9368
    _ZN4ntmv3m2d13m2d_freeArrayIsEEvPNS0_9AllocatorEPT_(a, p->buttons);    // 0x020b9350
    p->UIPanel::vf00(a);
}

// The two m2d_freeArray instances have identical bodies.  dsd names the first one <short> and the
// second <ManualButton*>, although vf00 frees slotItem (short*) through the second.
// rom: 0x020b9350 _ZN4ntmv3m2d13m2d_freeArrayIsEEvPNS0_9AllocatorEPT_
EXTERN_C_DECL void _ZN4ntmv3m2d13m2d_freeArrayIsEEvPNS0_9AllocatorEPT_(Allocator* a, void* p) {
    if (p) NNS_FndFreeToAllocator(a->heap, p);
}

// rom: 0x020b9368 _ZN4ntmv3m2d13m2d_freeArrayIPNS0_12ManualButtonEEEvPNS0_9AllocatorEPT_
EXTERN_C_DECL void _ZN4ntmv3m2d13m2d_freeArrayIPNS0_12ManualButtonEEEvPNS0_9AllocatorEPT_(Allocator* a, void* p) {
    if (p) NNS_FndFreeToAllocator(a->heap, p);
}

namespace ntmv { namespace m2d { namespace detail {

// rom: 0x020b9380 _ZN4ntmv3m2d6detail10ItemsPanel12setItemCountEi
void ItemsPanel::setItemCount(int n) {
    itemCount = n;
    pageCount = sdiv(itemCount + rows - 1, rows);
    updatePagerVisibility();
    setPage(0);
    selected = -1;
    pressed = -1;
    for (int i = 0; i < (unsigned short)(rows + 1); i++) {
        buttons[i]->highlighted = 0;
        buttons[i]->setVisible(0);
    }
}

// rom: 0x020b9424 _ZN4ntmv3m2d6detail10ItemsPanel11setSelectedEi
int ItemsPanel::setSelected(int index) {
    if (selected == index && selValid) return 0;
    selValid = 1;
    setSelectedHighlight(0);
    selected = index;
    setSelectedHighlight(1);
    return 1;
}

// rom: 0x020b9478 _ZN4ntmv3m2d6detail10ItemsPanel16scrollToSelectedEv
int ItemsPanel::scrollToSelected() {
    if (selected == -1) return 0;
    return scrollToPage((short)sdiv(selected, rows));
}

}}}

// rom: 0x020b94ac func_020b94ac (ItemsPanel::handleInput)
// Handles the stylus: a touch presses the button under it, and lifting the stylus while the button is still
// pressed scrolls by a page or selects the row's item. Ignored while the list is scrolling. Returns 1 if the
// touch belongs to the panel; `out` says what happened.
extern "C" int func_020b94ac(ItemsPanel* panel, ntmv::m2d::InputResult* out, const ntmv::m2d::TouchInput* in)
{
    using namespace ntmv::m2d;
    int handled = 0;
    out->pageChanged = 0;
    out->selChanged = 0;
    out->selPressed = 0;
    out->touchUsed = 0;
    out->buttonHit = 0;
    if (panel->flags.b.hidden || panel->scrollPx != panel->scrollTarget) return 0;
    if (in->touching) {
        if (in->first) {
            Point touch;
            touch.x = in->x;
            touch.y = in->y;
            int hit = ItemsPanel_HitTest(panel, &touch);
            if (hit != -1) {
                handled = 1;
                if (!panel->children[hit]->flags.b.disabled) {
                    panel->pressed = hit;
                    out->buttonHit = 1;
                    out->touchUsed = 1;
                } else if (hit < ITEMS_CHILD_SHADES || hit >= ITEMS_CHILD_ROWS) {
                    out->touchUsed = 1;     // a disabled button, not a shade
                }
            }
        }
        if (panel->pressed != -1) {
            handled = 1;
            panel->children[panel->pressed]->updatePressed(*(const Point*)in);
        }
    } else if (in->released) {
        short released = panel->pressed;
        if (released != -1) {
            panel->pressed = -1;
            UIElement* button = panel->children[released];
            handled = 1;
            if (((volatile UIElement*)button)->flags.b.pressed) {
                button->flags.b.pressed = 0;
                if (released < ITEMS_CHILD_SHADES) {
                    short newPage;
                    if (released == ITEMS_CHILD_SCROLL_BUTTONS) newPage = panel->page - 1; else newPage = panel->page + 1;
                    out->pageChanged = panel->scrollToPage(newPage);
                } else if (released >= ITEMS_CHILD_ROWS) {
                    // Item i is shown by slot i % slotCount, so count the slots from the top item's to this one.
                    int slotCount = (unsigned short)(panel->rows + 1);
                    short top = panel->topIndex;
                    out->selPressed = 1;
                    out->selChanged = panel->setSelected(
                        (short)(top + (released - ITEMS_CHILD_ROWS + slotCount - top % slotCount) % slotCount));
                }
            }
        }
    }
    return handled;
}

namespace ntmv { namespace m2d { namespace detail {

// rom: 0x020b9688 _ZN4ntmv3m2d6detail10ItemsPanel21updatePagerVisibilityEv
void ItemsPanel::updatePagerVisibility() {
    unsigned short i = 0;
    int vis = pageCount >= 2;
    for (; i < 2; i++) children[i]->setVisible(vis);
    for (i = 0; i < 2; i++) {
        children[i + 2]->setVisible(vis);
        children[i + 2]->flags.b.disabled = 1;
    }
}

// rom: 0x020b9720 _ZN4ntmv3m2d6detail10ItemsPanel7setPageEi
void ItemsPanel::setPage(int p) {
    page = p;
    topIndex = page * rows;
    updateScrollButtons();
}

// rom: 0x020b9740 _ZN4ntmv3m2d6detail10ItemsPanel12scrollToPageEi
int ItemsPanel::scrollToPage(int p) {
    if (page == p) return 0;
    setPage(p);
    scrollTarget = topIndex * 23;
    return 1;
}

// rom: 0x020b9774 _ZN4ntmv3m2d6detail10ItemsPanel20setSelectedHighlightEi
void ItemsPanel::setSelectedHighlight(int on) {
    if (selected != -1 && selValid) {
        if (selected >= topIndex && selected < topIndex + rows) {
            int slot = smod(selected, (unsigned short)(M2D_ROWS(this) + 1));
            buttons[slot]->highlighted = on;
        }
    }
}

// rom: 0x020b97d4 _ZN4ntmv3m2d6detail10ItemsPanel19updateScrollButtonsEv
void ItemsPanel::updateScrollButtons() {
    if (pageCount <= 1) return;
    children[0]->flags.b.disabled = page <= 0;
    children[1]->flags.b.disabled = page + 1 >= pageCount;
}

}}}

namespace ntmv { namespace m2d { namespace detail {
// rom: 0x020b9844 _ZN4ntmv3m2d6detail10ItemsPanel12fillNumberedEPKNS0_7ItemRecEii (ItemsPanel::fillNumbered)
void ItemsPanel::fillNumbered(const ItemRec* recs, int n, int start) {
    if (rows <= (unsigned)n) n = rows;
    for (int i = 0; i < (unsigned short)(M2D_ROWS(this) + 1); i++) {
        short idx = start + i;
        int slot = idx % (unsigned short)(M2D_ROWS(this) + 1);
        if (i < n) ::drawNumberedItem(this, &recs[i], idx);
        else buttons[slot]->setVisible(0);
    }
}
}}}

// rom: 0x020b98f8 drawNumberedItem (ItemsPanel::drawNumberedItem)
// Shows item `index` in its row: prints its number (from 1) and its text into the row's sprite tiles
// and makes the row's button visible. The rows are reused in turn while the list scrolls.
extern "C" void drawNumberedItem(ItemsPanel* panel, const ntmv::m2d::ItemRec* item, int index)
{
    using namespace ntmv::m2d;
    int slot = index % (unsigned short)(panel->rows + 1);
    short tileY = slot * ITEMS_TEXT_ROW_PITCH;

    Point numberPos;
    Point numberSize;
    numberSize.x = ITEMS_NUMBER_WIDTH;
    numberSize.y = ITEMS_TEXT_HEIGHT;
    numberPos.x = 0;
    numberPos.y = tileY;
    ObjTextCanvas numberCanvas;
    ObjTextCanvas_Init(&numberCanvas, 0, numberPos, numberSize, panel->env->fonts[FONT_ROW_TEXT], 0);
    unsigned short number[10];
    swprintf(number, 10, gItemNumberFormat, index + 1);
    // The direction the text runs in, from how the font's glyphs are rotated
    NNSG2dTextDir numberDir;
    signed char* numberDirBytes = (signed char*)&numberDir;
    numberDirBytes[0] = 0;
    numberDirBytes[1] = 0;
    switch (numberCanvas.text.font->info->glyph->rotate) {
    case 0: case 7: numberDir.x = 1; break;
    case 1: case 2: numberDir.y = 1; break;
    case 3: case 4: numberDir.x = -1; break;
    case 5: case 6: numberDir.y = -1; break;
    }
    NNSi_G2dTextCanvasDrawTextRect(&numberCanvas.text, 0, 0, ITEMS_NUMBER_WIDTH * 8, ITEMS_TEXT_HEIGHT * 8, TEXT_COLOR_NORMAL,
                                   NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, number, numberDir);

    Point titlePos;
    Point titleSize;
    titleSize.x = ITEMS_TITLE_WIDTH;
    titleSize.y = ITEMS_TEXT_HEIGHT;
    titlePos.x = ITEMS_TITLE_X;
    titlePos.y = tileY;
    ObjTextCanvas titleCanvas;
    ObjTextCanvas_Init(&titleCanvas, 0, titlePos, titleSize, panel->env->fonts[FONT_ROW_TEXT], 0);
    const unsigned short* title = item->text;
    NNSG2dTextDir titleDir;
    signed char* titleDirBytes = (signed char*)&titleDir;
    titleDirBytes[0] = 0;
    titleDirBytes[1] = 0;
    switch (titleCanvas.text.font->info->glyph->rotate) {
    case 0: case 7: titleDir.x = 1; break;
    case 1: case 2: titleDir.y = 1; break;
    case 3: case 4: titleDir.x = -1; break;
    case 5: case 6: titleDir.y = -1; break;
    }
    NNSi_G2dTextCanvasDrawText(&titleCanvas.text, 0, ITEMS_TEXT_HEIGHT * 8 / 2, TEXT_COLOR_NORMAL,
                               NNS_G2D_HORIZONTALALIGN_LEFT | NNS_G2D_HORIZONTALORIGIN_LEFT | NNS_G2D_VERTICALORIGIN_MIDDLE,
                               title, titleDir);

    panel->buttons[slot]->setKind(item->kind);
    panel->buttons[slot]->setVisible(1);
    panel->slotItem[slot] = index;
}

// rom: 0x020b9b58 fillPlain (ItemsPanel::fillPlain)
// Shows `count` items, the first of them item `start`, in the panel's rows without numbering them: prints each
// one's text into its row's sprite tiles and makes the row's button visible. The rows left over are hidden.
extern "C" void fillPlain(ItemsPanel* panel, const ntmv::m2d::ItemRec* items, int count, short start) {
    using namespace ntmv::m2d;
    if (panel->rows <= (unsigned)count)
        count = panel->rows;
    const ItemsPanel* view = panel;
    for (int i = 0; i < (unsigned short)(view->rows + 1); ++i) {
        short index = (short)(start + i);
        int slot = index % (unsigned short)(view->rows + 1);
        if (i < count) {
            Point pos;
            Point size;
            size.x = ITEMS_PLAIN_WIDTH;
            size.y = ITEMS_TEXT_HEIGHT;
            pos.x = 0;
            pos.y = slot * ITEMS_TEXT_ROW_PITCH + ITEMS_PLAIN_FIRST_Y;
            ObjTextCanvas canvas;
            ObjTextCanvas_Init(&canvas, 0, pos, size, panel->env->fonts[FONT_ROW_TEXT], 0);
            const unsigned short* text = items[i].text;
            // The direction the text runs in, from how the font's glyphs are rotated
            NNSG2dTextDir dir;
            signed char* dirBytes = (signed char*)&dir;
            dirBytes[0] = 0;
            dirBytes[1] = 0;
            switch (canvas.text.font->info->glyph->rotate) {
            case 0: case 7: dir.x = 1; break;
            case 1: case 2: dir.y = 1; break;
            case 3: case 4: dir.x = -1; break;
            case 5: case 6: dir.y = -1; break;
            }
            NNSi_G2dTextCanvasDrawText(&canvas.text, 0, ITEMS_TEXT_HEIGHT * 8 / 2, TEXT_COLOR_NORMAL,
                                       NNS_G2D_HORIZONTALALIGN_LEFT | NNS_G2D_HORIZONTALORIGIN_LEFT | NNS_G2D_VERTICALORIGIN_MIDDLE,
                                       text, dir);
            panel->buttons[slot]->setKind(items[i].kind);
            panel->buttons[slot]->setVisible(1);
            panel->slotItem[slot] = index;
        } else {
            panel->buttons[slot]->setVisible(0);
        }
    }
}

namespace ntmv { namespace m2d { namespace detail {

// rom: 0x020b9d30 _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE
void ItemsPanel::setExtraChild(int i, UIElement* e) {
    children[i + (unsigned short)((unsigned short)(rows + 1) + 4)] = e;
}

}}}

// rom: 0x020b9d58 func_020b9d58 (ItemsPanel::hitTest)
extern "C" int func_020b9d58(const ItemsPanel* p, Point* pt)
{
    for (short i = 0; i < (unsigned short)((unsigned short)(p->rows + 1) + 4); i++) {
        if (::contains(p->children[i], *pt)) return i;
    }
    return -1;
}

// rom: 0x020b9df0 scrollStep (ItemsPanel::scrollStep)
#pragma push
#pragma opt_propagation off
// One frame of the list's scrolling towards scrollTarget: moves the rows, highlights the selected item's, and
// draws the items that come into view into the rows that left it. `getItem` looks an item up in `items`.
// Returns 0 if the list wasn't scrolling.
extern "C" int scrollStep(ItemsPanel* panel, ntmv::m2d::ItemGetter getItem, const void* items)
{
    if (panel->scrollPx == panel->scrollTarget) return 0;
    if (panel->scrollPx < panel->scrollTarget) {
        short next = panel->scrollPx + ntmv::m2d::ITEMS_SCROLL_STEP;
        panel->scrollPx = panel->scrollTarget < next ? panel->scrollTarget : next;
    } else {
        short next = panel->scrollPx - ntmv::m2d::ITEMS_SCROLL_STEP;
        panel->scrollPx = panel->scrollTarget > next ? panel->scrollTarget : next;
    }
    int scroll = panel->scrollPx;
    int slotCount;
    int firstItem = scroll / ntmv::m2d::ITEMS_ROW_PITCH;
    int row = 0;
    if ((slotCount = panel->slotCount()) > 0) {
        do {
            short index = firstItem + row;
            int exists = index < panel->itemCount;
            int slot = index % ntmv::m2d::detail::ItemsPanel_SlotCount(panel);
            int shown = exists;
            panel->buttons[slot]->setVisible(exists);
            if (shown) {
                ManualButton** buttons = panel->buttons;
                ManualButton* button = buttons[slot];
                int itemY = index * ntmv::m2d::ITEMS_ROW_PITCH;
                Point pos;
                pos.y = itemY - panel->scrollPx;
                pos.x = button->x;
                panel->buttons[slot]->setPos(pos);
                int highlighted = 0;
                int hasSelection = panel->selected != -1 && panel->selValid != 0;
                if (hasSelection) {
                    if (index == panel->selected) highlighted = 1;
                }
                panel->buttons[slot]->highlighted = highlighted;
                if (index != panel->slotItem[slot]) {
                    drawNumberedItem(panel, &(const ntmv::m2d::ItemRec&)getItem(items, index), index);
                }
            }
            row++;
        } while (row < ntmv::m2d::detail::ItemsPanel_SlotCount(panel));
    }
    return 1;
}
#pragma pop
namespace ntmv { namespace m2d {

// rom: 0x020b9fac _ZN4ntmv3m2d17m2d_TocItemGetterEPKNS0_8TocTableEs
ItemRec m2d_TocItemGetter(const TocTable* t, short index) {
    const TocEntry* e = &t->entries[index];
    ItemRec r;
    r.text = e->text;
    if (*r.text == 0) r.text = data_02126efc;
    r.kind = e->flag != 0;
    return r;
}

}}
