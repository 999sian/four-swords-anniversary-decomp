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
extern "C" ntmv::m2d::UIElement* _ZN4ntmv3m2d14m2d_newElementEPNS0_9AllocatorENS0_5PointES3_(ntmv::m2d::Allocator*, ntmv::m2d::Point*, ntmv::m2d::Point*);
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
extern "C" void ObjTextCanvas(...);
extern "C" void func_020c6b50(const NNSG2dTextCanvas* tc, int x, int y, int width, int height, int color, unsigned int flags, const void* text, NNSG2dTextDir dir);

extern "C" void rebuildChildList(ManualTocPanel*);
extern "C" void updatePager(ManualTocPanel*);
extern "C" int stepNext(ManualTocPanel*);
extern "C" void showBanner(ManualTocPanel*, int);
extern "C" void fillPlain(detail::ItemsPanel*, const ItemRec*, int, int);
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
extern "C" asm void func_020ba0d0(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xe4
    add r4, sp, #0x108
    ldrsh r5, [r4]
    mov sb, r0
    mov r7, r2
    mov r0, #0xc0
    mov r2, #0x100
    strh r0, [sb, #0xa]
    ldr r0, [sp, #0x10c]
    mov r8, r1
    strh r2, [sb, #8]
    str r0, [sp, #0x10c]
    ldr r4, [sp, #0x110]
    mov r10, #0x80
    str r4, [sb, #0x1c]
    mov r6, #0x60
    strh r10, [sb, #4]
    mov r2, #0
    cmp r5, #0x40
    ldr r1, =data_020def5c
    movgt r2, #1
    mov r0, #0x46
    mla r0, r2, r0, r1
    mvn r4, #0
    str r0, [sp, #0x20]
    add r0, r4, #0x10000
    str r3, [sp, #0x14]
    str r7, [sb, #0x18]
    strh r6, [sb, #6]
    mov r10, #0
    str r0, [sp, #0x28]
    str r0, [sp, #0x24]
_L20ba154:
    mov r0, r8
    bl _ZN4ntmv3m2d16ManualButton_NewEPNS0_9AllocatorE
    mov r11, r0
    ldr r0, [sp, #0x20]
    mov r1, #0xe
    mla r5, r10, r1, r0
    ldrh r2, [r5, #0xc]
    ldr r0, [sp, #0x24]
    cmp r2, r0
    ldrne r0, =data_020def18
    moveq r6, #0
    movne r1, #0xa
    mlane r6, r2, r1, r0
    cmp r6, #0
    streq r4, [sp, #0x1c]
    beq _L20ba1a4
    ldrh r1, [r6]
    mov r0, r7
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    str r0, [sp, #0x1c]
_L20ba1a4:
    ldrh r1, [r5, #0xa]
    ldr r0, [sp, #0x28]
    cmp r1, r0
    streq r4, [sp, #0x18]
    beq _L20ba1c4
    mov r0, r7
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    str r0, [sp, #0x18]
_L20ba1c4:
    ldrsh r2, [r5, #6]
    ldrsh r1, [r5, #4]
    ldrsh r0, [r5, #2]
    strh r2, [sp, #0x84]
    strh r1, [sp, #0x82]
    ldrsh r2, [r5]
    strh r0, [sp, #0x88]
    ldrh r1, [r5, #8]
    mov r0, r7
    strh r2, [sp, #0x86]
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    ldr r1, [sp, #0x18]
    mov r3, r0
    str r1, [sp]
    ldr r1, [sp, #0x1c]
    mov r0, r11
    str r1, [sp, #4]
    add r1, sp, #0x86
    add r2, sp, #0x82
    bl func_020bba38
    add r0, sb, r10, lsl #2
    cmp r6, #0
    str r11, [r0, #0x64]
    beq _L20ba330
    ldrsh r2, [r6, #8]
    ldrsh r1, [r6, #6]
    ldr r0, [sp, #0x14]
    strh r1, [sp, #0x7a]
    strh r2, [sp, #0x7c]
    ldr ip, [r0, #4]
    ldrsh r11, [r6, #4]
    ldrsh r3, [r6, #2]
    mov r1, #0
    add r0, sp, #0xbc
    strh r3, [sp, #0x7e]
    strh r11, [sp, #0x80]
    str ip, [sp]
    mov r3, r1
    str r3, [sp, #4]
    add r2, sp, #0x7e
    add r3, sp, #0x7a
    bl ObjTextCanvas
    ldrsh r3, [r6, #6]
    ldrh r2, [r5, #0xc]
    mov r1, #0
    add r0, sp, #0x2c
    strb r1, [r0]
    strb r1, [r0, #1]
    ldr r0, [sp, #0x10c]
    mov r3, r3, lsl #3
    ldr r1, [r0, r2, lsl #2]
    ldr r2, [sp, #0xd8]
    ldrsh r0, [r6, #8]
    ldr r2, [r2]
    ldr r2, [r2, #8]
    mov r0, r0, lsl #3
    ldrb r2, [r2, #7]
    cmp r2, #7
    addls pc, pc, r2, lsl #2
    b _L20ba2f8
    b _L20ba2d4
    b _L20ba2e0
    b _L20ba2e0
    b _L20ba2ec
    b _L20ba2ec
    b _L20ba2f4
    b _L20ba2f4
    b _L20ba2d4
_L20ba2d4:
    mov r2, #1
    strb r2, [sp, #0x2c]
    b _L20ba2f8
_L20ba2e0:
    mov r2, #1
    strb r2, [sp, #0x2d]
    b _L20ba2f8
_L20ba2ec:
    strb r4, [sp, #0x2c]
    b _L20ba2f8
_L20ba2f4:
    strb r4, [sp, #0x2d]
_L20ba2f8:
    str r0, [sp]
    mov r0, #1
    str r0, [sp, #4]
    mov r0, #0x480
    str r0, [sp, #8]
    str r1, [sp, #0xc]
    ldrb r2, [sp, #0x2c]
    ldrb r1, [sp, #0x2d]
    add r0, sp, #0xd4
    strb r2, [sp, #0x10]
    strb r1, [sp, #0x11]
    mov r1, #0
    mov r2, r1
    bl func_020c6b50
_L20ba330:
    add r10, r10, #1
    cmp r10, #5
    blt _L20ba154
    ldr r6, =data_020def36
    mov r4, #0
    mov r5, #0x12
_L20ba348:
    mov r0, r8
    bl _ZN4ntmv3m2d17m2d_newItemsPanelEPNS0_9AllocatorE
    mla r1, r4, r5, r6
    add r2, sb, r4, lsl #2
    str r0, [r2, #0x5c]
    str r1, [sp]
    ldr r0, [r2, #0x5c]
    ldr r3, [sp, #0x14]
    mov r1, r8
    mov r2, r7
    bl _ZN4ntmv3m2d6detail10ItemsPanel4initEPNS0_9AllocatorEPNS0_10ObjManagerEPKNS0_7TextEnvEPKNS0_14ItemsPanelDescE
    add r4, r4, #1
    cmp r4, #2
    blt _L20ba348
    mov r0, r8
    bl _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE
    mov r2, #0x1a
    str r0, [sb, #0x88]
    sub r1, r2, #0xc1
    mov r5, #0xc0
    mov r10, #0
    strh r1, [sp, #0x76]
    mov r0, r7
    strh r5, [sp, #0x72]
    strh r2, [sp, #0x74]
    strh r10, [sp, #0x78]
    mov r1, #0x26
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    mov r3, r0
    ldr r0, [sb, #0x88]
    add r1, sp, #0x76
    add r2, sp, #0x72
    bl _ZN4ntmv3m2d8UIStatic4initEPNS0_5PointES3_i
    ldr r0, [sb, #0x88]
    mov r1, r7
    mov r2, #1
    bl _ZN4ntmv3m2d8UIStatic8setFrameEPNS0_10ObjManagerEi
    ldr r0, [sb, #0x88]
    mov r1, r10
    ldr r2, [r0]
    ldr r2, [r2, #0x10]
    blx r2
    ldr r0, [sb, #0x60]
    ldr r2, [sb, #0x88]
    mov r1, r10
    bl _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE
    mov r4, #0xba
    sub r0, r4, #0xd8
    strh r0, [sp, #0x6e]
    mov r0, #0x24
    strh r0, [sp, #0x70]
    strh r5, [sp, #0x6c]
    strh r4, [sp, #0x6a]
    mov r0, r8
    add r1, sp, #0x6e
    add r2, sp, #0x6a
    bl _ZN4ntmv3m2d14m2d_newElementEPNS0_9AllocatorENS0_5PointES3_
    mov r2, r0
    ldr r0, [sb, #0x5c]
    str r2, [sb, #0x8c]
    mov r1, r10
    bl _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE
    ldr r1, [sb, #0x8c]
    mov r0, #0x1f
    str r1, [sb, #0x80]
    strh r0, [sp, #0x66]
    mov r0, #0x3b
    strh r0, [sp, #0x68]
    strh r4, [sp, #0x62]
    strh r5, [sp, #0x64]
    mov r0, r8
    add r1, sp, #0x66
    add r2, sp, #0x62
    bl _ZN4ntmv3m2d14m2d_newElementEPNS0_9AllocatorENS0_5PointES3_
    mov r2, r0
    ldr r0, [sb, #0x60]
    str r2, [sb, #0x90]
    mov r1, #1
    bl _ZN4ntmv3m2d6detail10ItemsPanel13setExtraChildEiPNS0_9UIElementE
    ldr r1, [sb, #0x90]
    ldr r0, [sb, #0x5c]
    str r1, [sb, #0x84]
    str r0, [sp, #0x94]
    ldr r1, [sb, #0x60]
    mov r0, r8
    str r1, [sp, #0x98]
    bl _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE
    str r0, [sb, #0x58]
    mov r0, #0x3b
    rsb r0, r0, #0x1c4
    strh r0, [sp, #0x5a]
    strh r5, [sp, #0x5c]
    strh r10, [sp, #0x5e]
    strh r10, [sp, #0x60]
    add r1, sp, #0x5e
    str r1, [sp]
    add r0, sp, #0x5a
    str r0, [sp, #4]
    ldr r0, [sb, #0x58]
    mov r1, r8
    add r2, sp, #0x94
    mov r3, #2
    bl _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_
    mov r0, r8
    bl _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE
    mov r6, r0
    mov r0, r8
    bl _ZN4ntmv3m2d19m2d_newScrollButtonEPNS0_9AllocatorE
    str r0, [sb, #0x94]
    mov r0, #0x4b
    strh r0, [sp, #0x56]
    strh r10, [sp, #0x58]
    mov r0, #0xae
    str r0, [sp]
    ldr r0, [sb, #0x94]
    mov r1, r8
    mov r2, r7
    add r3, sp, #0x56
    bl _ZN4ntmv3m2d12ScrollButton4initEPNS0_9AllocatorEPNS0_10ObjManagerEPNS0_5PointEs
    mov r0, r8
    bl _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE
    mov r5, r0
    mov r0, #0x17
    mov r11, #0x23
    mov r4, #0x100
    strh r0, [sp, #0x50]
    mov r0, r7
    mov r1, r11
    strh r10, [sp, #0x52]
    strh r10, [sp, #0x54]
    strh r4, [sp, #0x4e]
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    mov r3, r0
    mov r0, r5
    add r1, sp, #0x52
    add r2, sp, #0x4e
    bl _ZN4ntmv3m2d8UIStatic4initEPNS0_5PointES3_i
    ldrb r0, [r5, #0x10]
    sub r11, r11, #0x7a
    add lr, sp, #0x4a
    orr r0, r0, #2
    strb r0, [r5, #0x10]
    ldr r1, [sb, #0x64]
    str r5, [sb, #0x78]
    str r1, [sp, #0xa8]
    ldr r2, [sb, #0x68]
    mov r0, r6
    str r2, [sp, #0xac]
    ldr r3, [sb, #0x6c]
    mov r1, r8
    str r3, [sp, #0xb0]
    ldr ip, [sb, #0x94]
    add r2, sp, #0xa8
    str r5, [sp, #0xb8]
    mov r5, #0x17
    strh r5, [sp, #0x48]
    str ip, [sp, #0xb4]
    strh r11, [sp, #0x4c]
    strh r4, [sp, #0x46]
    strh r10, [sp, #0x4a]
    str lr, [sp]
    add r5, sp, #0x46
    mov r3, #5
    str r5, [sp, #4]
    bl _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_
    str r6, [sp, #0x8c]
    ldr r1, [sb, #0x58]
    mov r0, #0xab
    strh r0, [sp, #0x40]
    mov r0, #0x96
    str r1, [sp, #0x90]
    strh r0, [sp, #0x44]
    strh r4, [sp, #0x3e]
    strh r10, [sp, #0x42]
    add r1, sp, #0x42
    str r1, [sp]
    add r0, sp, #0x3e
    str r0, [sp, #4]
    add r0, sb, #0x20
    mov r1, r8
    add r2, sp, #0x8c
    mov r3, #2
    bl _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_
    mov r0, r8
    bl _ZN4ntmv3m2d13ObjButton_NewEPNS0_9AllocatorE
    mov r6, r0
    mov r5, #0x15
    mov r1, #0x24
    mov r0, r7
    strh r4, [sp, #0x36]
    strh r10, [sp, #0x3a]
    strh r10, [sp, #0x3c]
    strh r5, [sp, #0x38]
    bl _ZN4ntmv3m2d18ObjManager_AllocIdEPNS0_10ObjManagerEi
    mov r3, r0
    mov r0, r6
    add r1, sp, #0x3a
    add r2, sp, #0x36
    bl _ZN4ntmv3m2d8UIStatic4initEPNS0_5PointES3_i
    ldrb r0, [r6, #0x10]
    mov r1, r8
    mov r7, #0x56
    orr r0, r0, #2
    strb r0, [r6, #0x10]
    ldr r0, [sb, #0x70]
    str r6, [sb, #0x7c]
    str r0, [sp, #0x9c]
    ldr r8, [sb, #0x74]
    add r3, sp, #0x32
    strh r4, [sp, #0x2e]
    str r8, [sp, #0xa0]
    str r6, [sp, #0xa4]
    strh r5, [sp, #0x30]
    strh r7, [sp, #0x34]
    strh r10, [sp, #0x32]
    add r2, sp, #0x2e
    str r3, [sp]
    mov r4, #3
    str r2, [sp, #4]
    add r0, sb, #0x3c
    add r2, sp, #0x9c
    mov r3, r4
    bl _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_
    mov r0, sb
    mov r1, r10
    mov r2, r10
    bl _ZN4ntmv3m2d14ManualTocPanel16setPagerDisabledEii
    mov r1, #2
    mov r0, sb
    bl _ZN4ntmv3m2d14ManualTocPanel7setModeEi
    mov r2, #0x89
    sub r3, r4, #0x33
    strh r2, [sb, #0xa4]
    mov r2, #0x3b
    mov r0, sb
    mov r1, #1
    strh r3, [sb, #0xa0]
    strh r10, [sb, #0xa2]
    strh r2, [sb, #0xa6]
    bl _ZN4ntmv3m2d14ManualTocPanel16setArrowsEnabledEb
    add sp, sp, #0xe4
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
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
// Touch handling for the TOC screen: buttons first, then both lists; list results drive the
// banner/pager and the UI sounds.  Returns 1 if the touch was consumed.
extern "C" int func_020ba9a4(ManualTocPanel* self, Point* outPos, const TouchInput* in)
{
    outPos->x = 0;
    outPos->y = 0;
    if (self->flags.b.hidden || self->isScrolling()) return 0;
    InputResult res[2];
    Point tp;
    res[0].pageChanged = 0;
    res[0].selChanged = 0;
    res[0].selPressed = 0;
    res[1].pageChanged = 0;
    res[1].selChanged = 0;
    res[1].selPressed = 0;
    int used = self->handleTouch(&tp, in);
    if (used) {
        // raw halfword copy (ldrh/strh), not Point's sign-extending member copy
        ((unsigned short*)outPos)[0] = ((unsigned short*)&tp)[0];
        ((unsigned short*)outPos)[1] = ((unsigned short*)&tp)[1];
    } else {
        for (int i = 0; i < 2; i++) {
            InputResult* r = &res[i];
            if (func_020b94ac(self->lists[i], r, in)) {
                used = 1;
                if (r->touchUsed) func_020beda0(self->sound, r->buttonHit ? 0 : 5, 0x80);
            }
        }
        if (used) {
            if (res[0].pageChanged) {
                showBanner(self, 1);
                func_020beda0(self->sound, 3, 0x80);
            } else if (res[1].pageChanged) {
                self->refreshRowsB();
                func_020beda0(self->sound, 3, 0x80);
            } else if (res[0].selChanged) {
                self->setFlag172(0);
                showBanner(self, 0);
                rebuildChildList(self);
                updatePager(self);
                outPos->x = 4;
                func_020beda0(self->sound, 2, 0x80);
            } else if (res[1].selChanged) {
                self->setFlag172(0);
                updatePager(self);
                outPos->x = 5;
                func_020beda0(self->sound, 2, 0x80);
            } else if (res[0].selPressed) {
                self->setFlag172(0);
                const TocItem* item = &self->toc->items[self->lists[0]->selected];
                if (item->childCount != 0) {
                    showBanner(self, 0);
                    int child = m2d_TocItemDefaultChild(item);
                    if (child != self->lists[1]->selected) {
                        rebuildChildList(self);
                        updatePager(self);
                        outPos->x = 4;
                        func_020beda0(self->sound, 2, 0x80);
                    }
                } else {
                    func_020beda0(self->sound, 1, 0x80);
                }
            } else if (res[1].selPressed) {
                func_020beda0(self->sound, 1, 0x80);
            }
        } else if (in->first || in->released) {
            Point p;
            p.x = in->x;
            p.y = in->y;
            if (contains(&self->panelA, &p)) used = 1;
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
extern "C" void func_020bacb8(ManualTocPanel* self)
{
    short x = self->panelA.x;
    short y = self->panelA.y;
    if (self->arrowsOff) {
        if (y > 0) {
            y = y - 32 < 0 ? 0 : y - 32;
            Point p;
            p.x = x;
            p.y = y;
            ((UIElement*)&self->panelA)->setPos(p);
        }
    } else if (y < 150) {
        y += 32;
        if (y > 150) y = 150;
        Point p;
        p.x = x;
        p.y = y;
        ((UIElement*)&self->panelA)->setPos(p);
    }
    {
        Point p;
        p.x = self->panelB.x;
        p.y = 236 - y;
        ((UIElement*)&self->panelB)->setPos(p);
    }
    short cur = self->lists[1]->x;
    short cy = self->lists[1]->y;
    if (cur != self->scrollX) {
        cur += TocStep(cur, self->scrollX);
        Point p;
        p.x = cur;
        p.y = cy;
        self->lists[1]->setPos(p);
        Point q;
        q.y = self->lists[0]->y;
        q.x = cur - 137 > 0 ? 0 : cur - 137;
        self->lists[0]->setPos(q);
        if (cur == self->scrollX) self->updateScrollTarget();
    }
    if (self->scrollTarget != self->bgScroll[0].x)
        self->bgScroll[0].x += TocStep(self->bgScroll[0].x, self->scrollTarget);
    if (scrollStep(self->lists[0], _ZN4ntmv3m2d17m2d_TocItemGetterEPKNS0_8TocTableEs, self->toc) && self->bannerOn) {
        int on = 1;
        if (self->lists[0]->scrollPx != self->lists[0]->scrollTarget) on = 0;
        self->banner->setVisible(on);
        self->lists[1]->setVisible(on);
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
    int base = 0;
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

// 0x020bb290: dispatch a touch frame.  `out` receives (kind, arg): kind 1..4 = the pressed list
// button, 0 = nothing; arg is the button's result where it has one.  Returns 1 if the touch was
// consumed by this panel.
// rom: 0x020bb290 _ZN4ntmv3m2d14ManualTocPanel11handleTouchEPNS0_5PointEPKNS0_10TouchInputE
int ManualTocPanel::handleTouch(Point* out, const TouchInput* in) {
    int used = 0;
    out->x = 0;
    out->y = 0;
    if (in->touching) {
        if (in->first) {
            Point p;
            p.x = in->x;
            p.y = in->y;
            int i = func_020b8e88((UIElement**)buttons, 9, &p);
            if (i != -1) {
                used = 1;
                if (!buttons[i]->flags.b.disabled) {
                    curIndex = i;
                    ::func_020beda0(sound, 0, 0x80);
                } else if (i < 5) {
                    ::func_020beda0(sound, 5, 0x80);
                }
            }
        }
        if (curIndex != -1) {
            used = 1;
            buttons[curIndex]->updatePressed(*(const Point*)&in->x);
        }
    } else if (in->released && curIndex != -1) {
        short pressed = curIndex;
        curIndex = -1;
        used = 1;
        if (buttons[pressed]->flags.b.pressed) {
            ((volatile UIElement*)buttons[pressed])->flags.b.pressed = 0;
            switch (pressed) {
            case 0:
                out->x = 3;
                out->y = toggleFlag172() != 0;
                break;
            case 1:
                out->x = 1;
                playPageSound();
                break;
            case 2:
                out->x = 2;
                out->y = toggleArrows() != 0;
                break;
            case 3:
                out->x = stepPrev();
                break;
            case 4:
                out->x = ::ntmv::m2d::stepNext(this);
                break;
            case 7:
                setMode(0);
                break;
            case 8:
                setMode(1);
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
