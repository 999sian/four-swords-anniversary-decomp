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
// is "a5_alloc" in dsd (alias _s32_div_f): the C bodies reach it through `%`, the transcriptions by
// name.  Still ROM transcriptions: fillPlain, hitTest (func_020b9d58) and scrollStep.
#define EXTERN_C_DECL extern "C"

// nns_text.h declares the two text-canvas renderers with C++ linkage; their ROM symbols are C names
// and the transcriptions below call them by those.
#define func_020c6a2c nns_text_func_020c6a2c
#define func_020c6b50 nns_text_func_020c6b50
#include "itemspanel.h"
#include "../region.h"

extern "C" int swprintf(unsigned short* buf, unsigned n, const unsigned short* fmt, ...);
extern "C" void ObjTextCanvas(...);
#undef func_020c6a2c
#undef func_020c6b50

// Callees of the transcriptions, under their dsd symbol names.
extern "C" void func_020c6a2c(const NNSG2dTextCanvas* tc, int x, int y, int color, unsigned int flags, const void* text, NNSG2dTextDir dir);
extern "C" void func_020c6b50(const NNSG2dTextCanvas* tc, int x, int y, int width, int height, int color, unsigned int flags, const void* text, NNSG2dTextDir dir);
extern "C" void contains(...);
extern "C" void _ZN4ntmv3m2d9UIElement13updatePressedENS0_5PointE(...);
extern "C" void _ZN4ntmv3m2d12ManualButtonC2Ev(...);
extern "C" void _ZN4ntmv3m2d12ManualButton7setKindEh(...);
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
EXTERN_C_DECL void fillPlain(ItemsPanel* p, const ntmv::m2d::ItemRec* recs, int n, int start);
EXTERN_C_DECL int  func_020b9d58(ItemsPanel* p, Point* pt);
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
void ItemsPanel::init(Allocator* a, ObjManager* m, const TextEnv* e, const ItemsPanelDesc* d) {
    Point p; p.x = d->x; p.y = d->y; x = p.x; y = p.y; w = 256; h = 192;
    env = e;
    unsigned short r = d->rows;
    rows = r;
    count = d->extraChildren + (unsigned short)((unsigned short)(r + 1) + 4);
    children = func_020b80ec(a, (unsigned short)count);
    buttons = func_020b92d0(a, (unsigned short)(rows + 1));
    slotItem = _ZN4ntmv3m2d12m2d_newArrayIsEEPT_PNS0_9AllocatorEj(a, (unsigned short)(rows + 1));
    for (int i = 0; i < (unsigned short)count; i++) children[i] = 0;
    for (unsigned short i = 0; i < (unsigned short)(rows + 1); i++) {
        unsigned short itemId = d->firstItemId + i;
        buttons[i] = ManualButton_New(a);
        int extra = (d->extraId == 0xffff) ? -1 : ObjManager_AllocId(m, d->extraId);
        Point pos; Point size; size.x = d->itemW; size.y = 20; pos.x = d->itemX; pos.y = (short)(i * 23);
        func_020bba38(buttons[i], &pos, &size, ObjManager_AllocId(m, d->buttonId), extra, ObjManager_AllocId(m, itemId));
        children[i + 4] = buttons[i];
        slotItem[i] = -1;
    }
    for (unsigned short i = 0; i < 2; i++) {
        ObjButton* b = _ZN4ntmv3m2d12UIStatic_NewEPNS0_9AllocatorE(a);
        Point pos; Point size; size.x = 51; size.y = 20; pos.x = d->itemX; pos.y = data_020def10[i].y;
        b->init(&pos, &size, ObjManager_AllocId(m, data_020def10[i].id));
        children[i] = b;
    }
    for (unsigned short i = 0; i < 2; i++) {
        UIStatic* s = _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE(a);
        Point pos; Point size; size.x = 192; size.y = 32; pos.x = -27; pos.y = data_02126e64[i];
        s->init(&pos, &size, ObjManager_AllocId(m, 39));
        s->setVisible(0);
        children[i + 2] = s;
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
extern "C" int func_020b94ac(ItemsPanel* p, ntmv::m2d::InputResult* out, const ntmv::m2d::TouchInput* in)
{
    int result = 0;
    out->pageChanged = 0;
    out->selChanged = 0;
    out->selPressed = 0;
    out->touchUsed = 0;
    out->buttonHit = 0;
    if (p->flags.b.hidden || p->scrollPx != p->scrollTarget) return 0;
    if (in->touching) {
        if (in->first) {
            Point pt;
            pt.x = in->x;
            pt.y = in->y;
            int hit = func_020b9d58(p, &pt);
            if (hit != -1) {
                result = 1;
                if (!p->children[hit]->flags.b.disabled) {
                    p->pressed = hit;
                    out->buttonHit = 1;
                    out->touchUsed = 1;
                } else if (hit < 2 || hit >= 4) {
                    out->touchUsed = 1;
                }
            }
        }
        if (p->pressed != -1) {
            result = 1;
            p->children[p->pressed]->updatePressed(*(const Point*)in);
        }
    } else if (in->released) {
        short old = p->pressed;
        if (old != -1) {
            p->pressed = -1;
            UIElement* c = p->children[old];
            result = 1;
            if (((volatile UIElement*)c)->flags.b.pressed) {
                c->flags.b.pressed = 0;
                if (old < 2) {
                    short pg;
                    if (old == 0) pg = p->page - 1; else pg = p->page + 1;
                    out->pageChanged = p->scrollToPage(pg);
                } else if (old >= 4) {
                    int n = (unsigned short)(p->rows + 1);
                    short top = p->topIndex;
                    out->selPressed = 1;
                    out->selChanged = p->setSelected((short)(top + (old - 4 + n - top % n) % n));
                }
            }
        }
    }
    return result;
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
extern "C" void drawNumberedItem(ItemsPanel* p, const ntmv::m2d::ItemRec* rec, int index)
{
    int slot = index % (unsigned short)(p->rows + 1);
    short y = slot * 3;
    Point pos;
    Point size;
    size.x = 4;
    size.y = 4;
    pos.x = 0;
    pos.y = y;
    ntmv::m2d::ObjTextCanvas nc(0, &pos, &size, p->env->font, 0);
    unsigned short buf[10];
    swprintf(buf, 10, data_02126ef4, index + 1);
    NNSG2dTextDir d;
    signed char* dp = (signed char*)&d;
    dp[0] = 0;
    dp[1] = 0;
    switch (nc.text.font->info->glyph->rotate) {
    case 0: case 7: d.x = 1; break;
    case 1: case 2: d.y = 1; break;
    case 3: case 4: d.x = -1; break;
    case 5: case 6: d.y = -1; break;
    }
    func_020c6b50(&nc.text, 0, 0, 32, 32, 1, 0x480, buf, d);

    Point pos2;
    Point size2;
    size2.x = 20;
    size2.y = 4;
    pos2.x = 16;
    pos2.y = y;
    ntmv::m2d::ObjTextCanvas nc2(0, &pos2, &size2, p->env->font, 0);
    const unsigned short* txt = rec->text;
    NNSG2dTextDir d2;
    signed char* dp2 = (signed char*)&d2;
    dp2[0] = 0;
    dp2[1] = 0;
    switch (nc2.text.font->info->glyph->rotate) {
    case 0: case 7: d2.x = 1; break;
    case 1: case 2: d2.y = 1; break;
    case 3: case 4: d2.x = -1; break;
    case 5: case 6: d2.y = -1; break;
    }
    func_020c6a2c(&nc2.text, 0, 16, 1, 0x20a, txt, d2);
    p->buttons[slot]->setKind(rec->kind);
    p->buttons[slot]->setVisible(1);
    p->slotItem[slot] = index;
}

// rom: 0x020b9b58 fillPlain (ItemsPanel::fillPlain)
extern "C" asm void fillPlain(register ItemsPanel* p, register const ntmv::m2d::ItemRec* recs, register int n, register int start)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x44
    mov sb, r0
    ldrh r0, [sb, #0x24]
    mov r11, r2
    mov r8, r1
    str r3, [sp, #0xc]
    cmp r0, r11
    movls r11, r0
    ldrh r0, [sb, #0x24]
    mov r6, #0
    add r0, r0, #1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0
    addle sp, sp, #0x44
    ldmlefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mvn r4, #0
    mov r5, r6
_L20b9ba4:
    ldr r0, [sp, #0xc]
    ldrh r1, [sb, #0x24]
    add r0, r0, r6
    mov r0, r0, lsl #0x10
    add r1, r1, #1
    mov r10, r0, asr #0x10
    mov r1, r1, lsl #0x10
    mov r0, r10
    mov r1, r1, lsr #0x10
    bl a5_alloc
    mov r7, r1
    cmp r6, r11
    bge _L20b9cf4
    mov r0, #0x18
    strh r0, [sp, #0x12]
    mov r0, #4
    strh r0, [sp, #0x14]
    add r0, r7, r7, lsl #1
    add r0, r0, #0x12
    strh r0, [sp, #0x18]
    strh r5, [sp, #0x16]
    ldr r1, [sb, #0x1c]
    add r0, sp, #0x1c
    ldr r2, [r1, #4]
    mov r1, r5
    stmia sp, {r2, r5}
    add r2, sp, #0x16
    add r3, sp, #0x12
    bl ObjTextCanvas
    add r0, sp, #0x10
    ldr r1, [sp, #0x38]
    strb r5, [r0]
    ldr r1, [r1]
    strb r5, [r0, #1]
    ldr r1, [r1, #8]
    ldr r0, [r8, r6, lsl #3]
    ldrb r1, [r1, #7]
    cmp r1, #7
    addls pc, pc, r1, lsl #2
    b _L20b9c88
    b _L20b9c64
    b _L20b9c70
    b _L20b9c70
    b _L20b9c7c
    b _L20b9c7c
    b _L20b9c84
    b _L20b9c84
    b _L20b9c64
_L20b9c64:
    mov r1, #1
    strb r1, [sp, #0x10]
    b _L20b9c88
_L20b9c70:
    mov r1, #1
    strb r1, [sp, #0x11]
    b _L20b9c88
_L20b9c7c:
    strb r4, [sp, #0x10]
    b _L20b9c88
_L20b9c84:
    strb r4, [sp, #0x11]
_L20b9c88:
    ldr r1, [pc, #0x9c]
    ldrb r2, [sp, #0x10]
    str r1, [sp]
    str r0, [sp, #4]
    strb r2, [sp, #8]
    ldrb r1, [sp, #0x11]
    add r0, sp, #0x34
    mov r2, #0x10
    strb r1, [sp, #9]
    mov r1, #0
    mov r3, #1
    bl func_020c6a2c
    ldr r0, [sb, #0x30]
    add r1, r8, r6, lsl #3
    ldrb r1, [r1, #4]
    ldr r0, [r0, r7, lsl #2]
    bl _ZN4ntmv3m2d12ManualButton7setKindEh
    ldr r0, [sb, #0x30]
    mov r1, #1
    ldr r0, [r0, r7, lsl #2]
    ldr r2, [r0]
    ldr r2, [r2, #0x10]
    blx r2
    ldr r1, [sb, #0x34]
    mov r0, r7, lsl #1
    strh r10, [r1, r0]
    b _L20b9d0c
_L20b9cf4:
    ldr r0, [sb, #0x30]
    mov r1, #0
    ldr r0, [r0, r7, lsl #2]
    ldr r2, [r0]
    ldr r2, [r2, #0x10]
    blx r2
_L20b9d0c:
    add r6, r6, #1
    ldrh r0, [sb, #0x24]
    add r0, r0, #1
    mov r0, r0, lsl #0x10
    cmp r6, r0, lsr #16
    blt _L20b9ba4
    add sp, sp, #0x44
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd 0x20a
}

namespace ntmv { namespace m2d { namespace detail {

// rom: 0x020b9d30 _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE
void ItemsPanel::setExtraChild(int i, UIElement* e) {
    children[i + (unsigned short)((unsigned short)(rows + 1) + 4)] = e;
}

}}}

// rom: 0x020b9d58 func_020b9d58 (ItemsPanel::hitTest)
extern "C" asm int func_020b9d58(register ItemsPanel* p, register Point* pt)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    ldrh r0, [r7, #0x24]
    mov r6, r1
    mov r5, #0
    add r0, r0, #1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    add r0, r0, #4
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0
    ble _L20b9de8
    add r4, sp, #0
_L20b9d90:
    ldrsh r2, [r6]
    ldr r0, [r7, #0x14]
    mov r1, r4
    strh r2, [sp]
    ldrsh r2, [r6, #2]
    strh r2, [sp, #2]
    ldr r0, [r0, r5, lsl #2]
    bl contains
    cmp r0, #0
    movne r0, r5
    ldmnefd sp!, {r3, r4, r5, r6, r7, pc}
    ldrh r1, [r7, #0x24]
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    add r1, r1, #1
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    add r1, r1, #4
    mov r5, r0, asr #0x10
    mov r0, r1, lsl #0x10
    cmp r5, r0, lsr #16
    blt _L20b9d90
_L20b9de8:
    mvn r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x020b9df0 scrollStep (ItemsPanel::scrollStep)
extern "C" asm int scrollStep(register ItemsPanel* p, register ntmv::m2d::ItemGetter get, register const void* user)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r10, r0
    ldrsh r3, [r10, #0x3a]
    ldrsh r0, [r10, #0x38]
    mov r11, r1
    str r2, [sp]
    cmp r0, r3
    addeq sp, sp, #0x10
    moveq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    bge _L20b9e38
    add r0, r0, #0xc
    mov r0, r0, lsl #0x10
    cmp r3, r0, asr #16
    mov r0, r0, asr #0x10
    movge r3, r0
    b _L20b9e4c
_L20b9e38:
    sub r0, r0, #0xc
    mov r0, r0, lsl #0x10
    cmp r3, r0, asr #16
    mov r0, r0, asr #0x10
    movle r3, r0
_L20b9e4c:
    strh r3, [r10, #0x38]
    ldrsh r4, [r10, #0x38]
    ldr r2, [pc, #0x14c]
    ldrh r3, [r10, #0x24]
    smull r1, r5, r2, r4
    add r1, r3, #1
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    mov r0, r4, lsr #0x1f
    add r5, r4, r5
    cmp r1, #0
    add r5, r0, r5, asr #4
    mov r6, #0
    ble _L20b9f9c
    mvn r4, #0
_L20b9e88:
    ldrh r1, [r10, #0x20]
    add r0, r5, r6
    mov r0, r0, lsl #0x10
    cmp r1, r0, asr #16
    ldrh r1, [r10, #0x24]
    mov r7, r0, asr #0x10
    mov r8, #1
    add r1, r1, #1
    mov r1, r1, lsl #0x10
    mov r0, r7
    mov r1, r1, lsr #0x10
    movle r8, #0
    bl a5_alloc
    mov sb, r1
    ldr r0, [r10, #0x30]
    mov r1, r8
    ldr r0, [r0, sb, lsl #2]
    ldr r2, [r0]
    ldr r2, [r2, #0x10]
    blx r2
    cmp r8, #0
    beq _L20b9f84
    mov r1, #0x17
    ldr r0, [r10, #0x30]
    mul r8, r7, r1
    ldr r1, [r0, sb, lsl #2]
    ldrsh r3, [r10, #0x38]
    ldrsh r2, [r1, #4]
    add r1, sp, #0xc
    sub r3, r8, r3
    strh r2, [sp, #0xc]
    strh r3, [sp, #0xe]
    ldr r0, [r0, sb, lsl #2]
    ldr r2, [r0]
    ldr r2, [r2, #8]
    blx r2
    ldrsh r3, [r10, #0x2a]
    mov r2, #0
    mov r1, r2
    cmp r3, r4
    ldrneb r0, [r10, #0x3c]
    cmpne r0, #0
    movne r1, #1
    cmp r1, #0
    beq _L20b9f44
    cmp r7, r3
    moveq r2, #1
_L20b9f44:
    ldr r1, [r10, #0x30]
    mov r0, sb, lsl #1
    ldr r1, [r1, sb, lsl #2]
    strb r2, [r1, #0x29]
    ldr r1, [r10, #0x34]
    ldrsh r0, [r1, r0]
    cmp r7, r0
    beq _L20b9f84
    ldr r1, [sp]
    add r0, sp, #4
    mov r2, r7
    blx r11
    mov r2, r7
    mov r0, r10
    add r1, sp, #4
    bl drawNumberedItem
_L20b9f84:
    add r6, r6, #1
    ldrh r0, [r10, #0x24]
    add r0, r0, #1
    mov r0, r0, lsl #0x10
    cmp r6, r0, lsr #16
    blt _L20b9e88
_L20b9f9c:
    mov r0, #1
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd 0xb21642c9
}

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
