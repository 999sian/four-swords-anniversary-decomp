// ntmv::m2d -- layout-file (chunk stream) parser and the pane factories it drives.
// Owner: DecompM2d.M2dLayout (ROM 0x020b4f00..0x020b5524).
//
// rom: 0x020b4f00 m2d_LayoutParse_a
// rom: 0x020b51c8 func_020b51c8
// rom: 0x020b5214 m2d_pageUpdateRoot
// rom: 0x020b523c m2d_pageDraw
// rom: 0x020b5264 m2d_pageFillBg
// rom: 0x020b52f8 m2d_boundsFromHeader
// rom: 0x020b5318 m2d_LayoutParse_b
// rom: 0x020b5424 m2d_MakeWindow
// rom: 0x020b547c m2d_MakeTextBox
// rom: 0x020b54d0 m2d_MakePicture
// rom: 0x020b5524 m2d_MakePane
//
// The page resource is a "GPTN" container: a 16-byte header {u32 magic; u16 pad;
// u16 version (0x0200); u32 pad; u16 chunkOffset; u16 chunkCount} followed by
// chunkCount chunks of {u32 tag; u32 size; payload; next = +size}.  '1pan'/'1pxt'/
// '1lxt' carry the tables that the pane constructors resolve titles/textures
// through; '1gap' sets the page's own geometry; '1sap' makes the last pane the
// parent of the following subtrees and '1eap' closes it again.  Every other tag
// is one Pane/TextBox/Picture/Window subtree built by m2d_LayoutParse_b.
//
// The tag words are collected with a big-endian fold of the four file bytes, so
// the switch constants are spelled the way the tag prints (TAG4('1','s','a','p')
// is the 0x70617331 pool word at 0x020b51b4).  The switch cases are listed in
// the order the ROM lays the bodies out (pxt, lxt, gap, subtree, sap, eap);
// each factory takes the shared parse state by value, and the constructors it
// calls take a pointer to it (they belong to the Pane/Window slices).
#define EXTERN_C_DECL extern "C"

#include "pane.h"
#include "window.h"
#include "surface.h"

extern "C" void _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj(...);

extern "C" void _ZN4ntmv3m2d17m2d_LayoutParse_bEPNS0_4PageEPNS0_9AllocatorEiPKvPKNS0_11LayoutStateE(...);

extern "C" void _ZN4ntmv3m2d4Pane8addChildEPS1_(...);

extern "C" void _ZN4ntmv3m2d4Pane9allocKidsEPNS0_9AllocatorEt(...);
extern "C" void _ZN4ntmv3m2d7Surface3rowEs(...);

namespace ntmv { namespace m2d {

extern "C" int   func_020b7378(const void* data, unsigned int magic);   // 0x020b7378 container check
extern "C" void** func_020b51c8(Allocator* a, unsigned n);

// ---- tag words --------------------------------------------------------------
#define TAG4(a, b, c, d) ((unsigned int)(a) | ((unsigned int)(b) << 8) | \
                          ((unsigned int)(c) << 16) | ((unsigned int)(d) << 24))

enum {
    kTag1sap = (int)TAG4('1', 's', 'a', 'p'),   // 0x70617331
    kTag1eap = (int)TAG4('1', 'e', 'a', 'p'),   // 0x70616531
    kTag1gap = (int)TAG4('1', 'g', 'a', 'p'),   // 0x70616731
    kTag1pan = (int)TAG4('1', 'p', 'a', 'n'),   // 0x6e617031
    kTag1pxt = (int)TAG4('1', 'p', 'x', 't'),   // 0x74787031
    kTag1lxt = (int)TAG4('1', 'l', 'x', 't'),   // 0x74786c31
    kTag1nap = (int)TAG4('1', 'n', 'a', 'p'),   // 0x70616e31
    kTag1cip = (int)TAG4('1', 'c', 'i', 'p'),   // 0x70696331
    kTag1txt = (int)TAG4('1', 't', 'x', 't'),   // 0x74787431
    kTag1dnw = (int)TAG4('1', 'd', 'n', 'w'),   // 0x776e6431
    kTagFttn = (int)TAG4('f', 't', 't', 'n'),   // 0x6e747466 texture-resolve request
    kMagic   = (int)TAG4('G', 'P', 'T', 'N'),   // 0x4e545047 container magic
};

// ---- parse state threaded through the factories and into the constructors ----
// The constructors receive a pointer to this (their third parameter): res@+0
// is the resolver/draw context, pan@+4 and pxt@+8 the '1pan'/'1pxt' chunks
// whose +12 relative-offset tables resolve strings, and texCount@+12 points at
// Page::texCount so that the constructors can reach Page::texTable (+4).
struct LayoutRes {
    virtual void vf0();
    virtual void vf1();
    virtual void* resolve(unsigned int fourcc, const char* name);  // vtable +8
};

struct LayoutState {
    LayoutRes* res;            // +0
    const void* pan;           // +4
    const void* pxt;           // +8
    unsigned short* texCount;  // +12
};

// name of string `idx` inside a chunk's +12 relative-offset table
inline const char* chunkString(const void* chunk, unsigned int idx) {
    const char* tbl = (const char*)chunk + 12;
    return tbl + ((const int*)tbl)[idx];
}

// The tile buffer the page background is filled into (owned by the surface
// slice): a w*h short buffer plus the region to fill, +8..+14.
struct BgCtx {
    char pad00[8];             // +0,+4
    short x0, y0, x1, y1;      // +8,+10,+12,+14
    unsigned short* buf;       // +16
    short w;                   // +20
    short mask;                // +22  row mask, h-1 (h is a power of two)
};

extern "C" unsigned short* func_020b7508(const BgCtx* c, int y);   // 0x020b7508 row pointer

// Pane/TextBox take the parse state as a second constructor parameter in the ROM
// (the base body ignores it) but theirs headers do not declare it yet, so the
// state-taking entries are declared here.  Picture and Window already declare it.
struct PaneCtor : Pane { PaneCtor(const PaneDesc*, const void*); };
struct TextBoxCtor : TextBox { TextBoxCtor(const TextBoxDesc*, const void*); };

// ---- forward declarations (address order below is the ROM's) -----------------
void m2d_pageFillBg(Page* page, BgCtx* c);
Pane* m2d_LayoutParse_b(Page* page, Allocator* a, int tag, const void* chunk, const LayoutState* st);
Window* m2d_MakeWindow(Allocator* a, Allocator res, const WindowDesc* d, LayoutState st);
TextBox* m2d_MakeTextBox(Allocator* a, const TextBoxDesc* d, LayoutState st);
Picture* m2d_MakePicture(Allocator* a, const PaneDesc* d, LayoutState st);
Pane* m2d_MakePane(Allocator* a, const PaneDesc* d, LayoutState st);

// ---- 0x020b4f00 -- build the whole page from an unpacked layout resource -----
// rom: 0x020b4f00 Page_load
extern "C" asm bool Page_load(Page* page, Allocator* a, const char* data, LayoutRes* res)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x20
    str r1, [sp, #4]
    mov r10, r0
    ldr r1, =0x4e545047
    mov r0, r2
    str r2, [sp, #8]
    mov sb, r3
    bl _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj
    cmp r0, #0
    addeq sp, sp, #0x20
    moveq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [sp, #8]
    ldrh r1, [r0, #6]
    mov r0, r1, asr #8
    and r0, r0, #0xff
    and r1, r1, #0xff
    cmp r0, #2
    cmpeq r1, #0
    addne sp, sp, #0x20
    movne r0, #0
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r4, #0
    add r0, sp, #0x10
    str r4, [r0]
    str r4, [r0, #4]
    str r4, [r0, #8]
    str r4, [r0, #0xc]
    ldr r0, [sp, #8]
    str sb, [sp, #0x10]
    ldrh r1, [r0, #0xc]
    ldrh r0, [r0, #0xe]
    mov r8, r4
    str r4, [sp, #0xc]
    cmp r0, #0
    ldr r0, [sp, #8]
    add r5, r0, r1
    ble _L20b51a4
_L20b4f9c:
    ldrsb r0, [r5, #1]
    ldrsb r1, [r5]
    ldrsb r2, [r5, #2]
    mov r0, r0, lsl #0x10
    orr r0, r0, r1, lsl #24
    ldrsb r1, [r5, #3]
    orr r0, r0, r2, lsl #8
    ldr r3, =0x70617331
    orr r2, r1, r0
    cmp r2, r3
    bgt _L20b5010
    bge _L20b5160
    sub r0, r3, #0xe00
    cmp r2, r0
    bgt _L20b4fec
    bge _L20b5178
    ldr r0, =0x6e617031
    cmp r2, r0
    streq r5, [sp, #0x14]
    b _L20b5180
_L20b4fec:
    sub r0, r3, #0xc00
    cmp r2, r0
    bgt _L20b5000
    beq _L20b50ec
    b _L20b5180
_L20b5000:
    sub r0, r3, #0x500
    cmp r2, r0
    beq _L20b5120
    b _L20b5180
_L20b5010:
    ldr r1, =0x74787031
    cmp r2, r1
    bgt _L20b5044
    bge _L20b5068
    add r0, r3, #0x7f000
    cmp r2, r0
    bgt _L20b5034
    beq _L20b5120
    b _L20b5180
_L20b5034:
    sub r0, r1, #0x400
    cmp r2, r0
    beq _L20b5070
    b _L20b5180
_L20b5044:
    add r0, r1, #0x400
    cmp r2, r0
    bgt _L20b5058
    beq _L20b5120
    b _L20b5180
_L20b5058:
    ldr r0, =0x776e6431
    cmp r2, r0
    beq _L20b5120
    b _L20b5180
_L20b5068:
    str r5, [sp, #0x18]
    b _L20b5180
_L20b5070:
    ldrh r1, [r5, #8]
    ldr r0, [sp, #4]
    strh r1, [r10, #0x14]
    bl func_020b51c8
    ldrh r1, [r10, #0x14]
    str r0, [r10, #0x18]
    add r6, r5, #0xc
    cmp r1, #0
    mov r7, #0
    ble _L20b50e0
    ldr r11, =0x6e747466
_L20b509c:
    mov r1, r7, lsl #2
    ldr r2, [sp, #0x14]
    mov r0, sb
    add r2, r2, #0xc
    ldrh ip, [r6, r1]
    mov r1, r11
    ldr r3, [r0]
    ldr ip, [r2, ip, lsl #2]
    ldr r3, [r3, #8]
    add r2, r2, ip
    blx r3
    ldr r1, [r10, #0x18]
    str r0, [r1, r7, lsl #2]
    ldrh r0, [r10, #0x14]
    add r7, r7, #1
    cmp r7, r0
    blt _L20b509c
_L20b50e0:
    add r0, r10, #0x14
    str r0, [sp, #0x1c]
    b _L20b5180
_L20b50ec:
    ldrsh r0, [r5, #8]
    strh r0, [r10, #8]
    ldrsh r0, [r5, #0xa]
    strh r0, [r10, #0xa]
    ldrh r0, [r5, #0xc]
    strh r0, [r10, #0xc]
    ldr r1, [sp, #0x18]
    ldrh r0, [r5, #0xe]
    add r1, r1, #0xc
    ldr r0, [r1, r0, lsl #2]
    add r0, r1, r0
    str r0, [r10, #0x10]
    b _L20b5180
_L20b5120:
    add r6, sp, #0x10
    ldr r1, [sp, #4]
    mov r0, r10
    mov r3, r5
    str r6, [sp]
    bl _ZN4ntmv3m2d17m2d_LayoutParse_bEPNS0_4PageEPNS0_9AllocatorEiPKvPKNS0_11LayoutStateE
    ldr r1, [r10, #4]
    mov r8, r0
    cmp r1, #0
    streq r8, [r10, #4]
    cmp r4, #0
    beq _L20b5180
    mov r0, r4
    mov r1, r8
    bl _ZN4ntmv3m2d4Pane8addChildEPS1_
    b _L20b5180
_L20b5160:
    ldrh r2, [r5, #8]
    ldr r1, [sp, #4]
    mov r0, r8
    mov r4, r8
    bl _ZN4ntmv3m2d4Pane9allocKidsEPNS0_9AllocatorEt
    b _L20b5180
_L20b5178:
    mov r8, r4
    ldr r4, [r4, #4]
_L20b5180:
    ldr r0, [sp, #8]
    ldr r2, [r5, #4]
    ldrh r1, [r0, #0xe]
    ldr r0, [sp, #0xc]
    add r5, r5, r2
    add r0, r0, #1
    str r0, [sp, #0xc]
    cmp r0, r1
    blt _L20b4f9c
_L20b51a4:
    mov r0, #1
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020b51c8 func_020b51c8
extern "C" void** func_020b51c8(Allocator* a, unsigned n) {
    void** p = (void**)m2d_heapAlloc(a->heap, (n ? n : 1) * sizeof(void*));
    if (!p) return 0;
    typedef void* Element;
    for (unsigned i = 0; i < n; i++) new (&p[i]) Element(0);
    return p;
}

// ---- 0x020b5214 -- refresh the whole tree from the page origin ---------------
void m2d_pageUpdateRoot(Page* page, void* ctx) {
    if (!page->root) return;
    Point origin;
    origin.x = 0;
    origin.y = 0;
    page->root->updatePositions(ctx, &origin);
}

// ---- 0x020b523c -- clear the background band and redraw the tree -------------
void m2d_pageDraw(Page* page, void* ctx) {
    m2d_pageFillBg(page, (BgCtx*)ctx);
    if (!page->root) return;
    page->root->drawTree(ctx);
}

// ---- 0x020b5264 -- fill the page's colour into the visible band of the tile
// buffer `c` (a w*h short buffer with the band clipped to the page's own
// [y .. height] range) ---------------------------------------------------------
// rom: 0x020b5264 ntmv::m2d::m2d_pageFillBg
asm void m2d_pageFillBg(Page* page, BgCtx* c)
{
 stmfd sp!, {r3, r4, r5, r6, r7, lr}
 ldrh r3, [r0, #0xc]
 mov r7, r1
 ldrsh r6, [r0, #0x1c]
 ldrsh r2, [r0, #0xa]
 orr r0, r3, #0x8000
 mov r0, r0, lsl #0x10
 mov r5, r0, lsr #0x10
 cmp r2, r6
 ldrsh r0, [r7, #0xe]
 movge r6, r2
 ldrsh r4, [r7, #0xa]
 cmp r0, r6
 movle r6, r0
 cmp r4, r6
 ldmgefd sp!, {r3, r4, r5, r6, r7, pc}
_L20b52a4:
 mov r0, r7
 mov r1, r4
 bl _ZN4ntmv3m2d7Surface3rowEs
 ldrsh r3, [r7, #8]
 ldrsh r1, [r7, #0xc]
 cmp r3, r1
 bge _L20b52e0
_L20b52c0:
 ldrsh r2, [r7, #0xc]
 add r1, r3, #1
 mov r3, r3, lsl #1
 mov r1, r1, lsl #0x10
 strh r5, [r0, r3]
 cmp r2, r1, asr #16
 mov r3, r1, asr #0x10
 bgt _L20b52c0
_L20b52e0:
 add r0, r4, #1
 mov r0, r0, lsl #0x10
 cmp r6, r0, asr #16
 mov r4, r0, asr #0x10
 bgt _L20b52a4
 ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// ---- 0x020b52f8 -- bounding box { 0, 0, w, h } of a sized header -------------
// 16 bytes -> returned through the hidden result pointer in r0 (the four-argument
// constructor is what keeps the stores going straight through r0).
struct LayoutSized { char pad[8]; short w, h; };
struct LayoutRect {
    short x, y, w, h;
    LayoutRect(short ox, short oy, short ow, short oh) { x = ox; y = oy; w = ow; h = oh; }
};

LayoutRect m2d_boundsFromHeader(const LayoutSized* h) {
    return LayoutRect(0, 0, h->w, h->h);
}

// ---- 0x020b5318 -- one subtree chunk -> a constructed pane -------------------
Pane* m2d_LayoutParse_b(Page* page, Allocator* a, int tag, const void* chunk, const LayoutState* st) {
    switch (tag) {
    case kTag1nap: return (Pane*)m2d_MakePane(a, (const PaneDesc*)chunk, *st);
    case kTag1cip: return (Pane*)m2d_MakePicture(a, (const PaneDesc*)chunk, *st);
    case kTag1txt: return (Pane*)m2d_MakeTextBox(a, (const TextBoxDesc*)chunk, *st);
    case kTag1dnw: return (Pane*)m2d_MakeWindow(a, *a, (const WindowDesc*)chunk, *st);
    }
    return 0;
}

// ---- pane factories: allocate, then construct with the parse state -----------
// `p ? new (p) T(...) : 0` is what mwcc compiles into the ROM's
// allocate / `beq`-to-the-null-tail / construct sequence (compare ManualButton_New
// 0x020b9258); `if (!p) return 0; return new (p) T(...)` folds the null return
// into the construct block and comes out 16 bytes shorter.
Window* m2d_MakeWindow(Allocator* a, Allocator res, const WindowDesc* d, LayoutState st) {
    void* p = m2d_heapAlloc(a->heap, 0x28);
    return p ? new (p) Window(&res, d, &st) : 0;
}

TextBox* m2d_MakeTextBox(Allocator* a, const TextBoxDesc* d, LayoutState st) {
    void* p = m2d_heapAlloc(a->heap, 0x48);
    return p ? new (p) TextBoxCtor(d, &st) : 0;
}

Picture* m2d_MakePicture(Allocator* a, const PaneDesc* d, LayoutState st) {
    void* p = m2d_heapAlloc(a->heap, 0x28);
    return p ? new (p) Picture(d, &st) : 0;
}

Pane* m2d_MakePane(Allocator* a, const PaneDesc* d, LayoutState st) {
    void* p = m2d_heapAlloc(a->heap, 0x20);
    return p ? new (p) PaneCtor(d, &st) : 0;
}

}}
