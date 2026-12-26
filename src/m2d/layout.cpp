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
#include "page_chunks.h"

extern "C" void _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj(...);

extern "C" void _ZN4ntmv3m2d17m2d_LayoutParse_bEPNS0_4PageEPNS0_9AllocatorEiPKvPKNS0_11LayoutStateE(...);

extern "C" void _ZN4ntmv3m2d4Pane8addChildEPS1_(...);

extern "C" void _ZN4ntmv3m2d4Pane9allocKidsEPNS0_9AllocatorEt(...);
extern "C" void _ZN4ntmv3m2d7Surface3rowEs(...);

namespace ntmv { namespace m2d {

extern "C" int   func_020b7378(const void* data, unsigned int magic);   // 0x020b7378 container check
extern "C" detail::Texture** func_020b51c8(Allocator* a, unsigned n);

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

struct LayoutState {
    ResourceAccessor* res;     // +0
    const void* pan;           // +4
    const void* pxt;           // +8
    unsigned short* texCount;  // +12
};

// name of string `idx` inside a chunk's +12 relative-offset table
inline const char* chunkString(const void* chunk, unsigned int idx) {
    const char* tbl = (const char*)chunk + 12;
    return tbl + ((const int*)tbl)[idx];
}

// Pane/TextBox take the parse state as a second constructor parameter in the ROM
// (the base body ignores it) but theirs headers do not declare it yet, so the
// state-taking entries are declared here.  Picture and Window already declare it.
struct PaneCtor : Pane { PaneCtor(const PaneDesc*, const void*); };
struct TextBoxCtor : TextBox { TextBoxCtor(const TextBoxDesc*, const void*); };

// ---- forward declarations (address order below is the ROM's) -----------------
void m2d_pageFillBg(Page* page, AlphaState* c);
Pane* m2d_LayoutParse_b(Page* page, Allocator* a, int tag, const void* chunk, const LayoutState* st);
Window* m2d_MakeWindow(Allocator* a, Allocator res, const WindowDesc* d, LayoutState st);
TextBox* m2d_MakeTextBox(Allocator* a, const TextBoxDesc* d, LayoutState st);
Picture* m2d_MakePicture(Allocator* a, const PaneDesc* d, LayoutState st);
Pane* m2d_MakePane(Allocator* a, const PaneDesc* d, LayoutState st);

// ---- 0x020b4f00 -- build the whole page from an unpacked layout resource -----
// Walks the file's chunks: the pools and the texture list come first, then the page's own data and its panes,
// which PaneStart/PaneEnd nest into a tree. False if it isn't a version 2.0 page file.
// rom: 0x020b4f00 Page_load
extern "C" bool Page_load(Page* page, Allocator* allocator, const void* source, ResourceAccessor* resources)
{
    const char* data = (const char*)source;
    if (!m2d_CheckHeader(data, kPageMagic)) return false;
    unsigned short minor = ((const PageFileHeader*)data)->version;
    int major = (minor >> 8) & 0xff;
    minor = minor & 0xff;
    if (major != 2 || minor != 0) return false;
    LayoutState state = {}; state.res = resources;
    Pane* parent = 0;
    const PageChunkHeader* chunk = (const PageChunkHeader*)(data + ((const PageFileHeader*)data)->chunkOffset);
    const TextureRef* textures;
    int j;
    Pane* current = 0;
    int i;
    for (i = 0; i < ((const PageFileHeader*)data)->chunkCount; i++) {
        const char* tagBytes = (const char*)chunk;
        int tag = (tagBytes[0] << 24) | (tagBytes[1] << 16) | (tagBytes[2] << 8) | tagBytes[3];
        switch (tag) {
        case kChunkTextPool: state.pxt = chunk; break;
        case kChunkTextureList:
            page->texCount = ((const TextureListChunk*)chunk->payload)->count;
            page->texTable = func_020b51c8(allocator, page->texCount);
            textures = (const TextureRef*)(chunk->payload + sizeof(TextureListChunk));
            for (j = 0; j < page->texCount; j++)
                page->texTable[j] = (detail::Texture*)resources->find(kResourceTexture, chunkString(state.pan, textures[j].nameIndex));
            state.texCount = &page->texCount; break;
        case kChunkPage:
            page->x = ((const PageChunk*)chunk->payload)->x;
            page->height = ((const PageChunk*)chunk->payload)->height;
            page->bgColor = ((const PageChunk*)chunk->payload)->bgColor;
            page->title = (const unsigned short*)chunkString(state.pxt, ((const PageChunk*)chunk->payload)->titleIndex);
            break;
        case kChunkPane: case kChunkPicture: case kChunkTextBox: case kChunkWindow:
            current = m2d_LayoutParse_b(page, allocator, tag, chunk, &state);
            if (!page->root) page->root = current;
            if (parent) parent->addChild(current);
            break;
        case kChunkPaneStart: parent = current; current->allocKids(allocator, ((const PaneStartChunk*)chunk->payload)->childCount); break;
        case kChunkPaneEnd: current = parent; parent = parent->parent; break;
        case kChunkNamePool: state.pan = chunk; break;
        }
        chunk = (const PageChunkHeader*)((const char*)chunk + chunk->size);
    }
    return true;
}

// rom: 0x020b51c8 func_020b51c8
extern "C" detail::Texture** func_020b51c8(Allocator* a, unsigned n) {
    detail::Texture** p = (detail::Texture**)m2d_heapAlloc(a->heap, (n ? n : 1) * sizeof(detail::Texture*));
    if (!p) return 0;
    typedef detail::Texture* Element;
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
    m2d_pageFillBg(page, (AlphaState*)ctx);
    if (!page->root) return;
    page->root->drawTree(ctx);
}

// ---- 0x020b5264 -- fill the page's colour into the visible band of the tile
// buffer `c` (a w*h short buffer with the band clipped to the page's own
// [y .. height] range) ---------------------------------------------------------
// rom: 0x020b5264 ntmv::m2d::m2d_pageFillBg
void m2d_pageFillBg(Page* page, AlphaState* c)
{
    short y;
    unsigned short color = page->bgColor | 0x8000;
    short end = page->y;
    if (page->height >= end) end = page->height;
    if (c->surface.clip.y1 <= end) end = c->surface.clip.y1;
    for (y = c->surface.clip.y0; y < end; y++) {
        unsigned short* dst = c->surface.row(y);
        short x = c->surface.clip.x0;
        if (x < c->surface.clip.x1) {
            short lim;
            do {
                unsigned short* p = &dst[x];
                lim = c->surface.clip.x1;
                x++;
                *p = color;
            } while (lim > x);
        }
    }
}

// ---- 0x020b52f8 -- bounding box { 0, 0, w, h } of a sized header -------------
// 8 bytes -> returned through the hidden result pointer in r0 (the four-argument
// constructor is what keeps the stores going straight through r0).
struct LayoutSized { char pad[8]; short w, h; };
SurfaceBounds m2d_boundsFromHeader(const LayoutSized* h) {
    return SurfaceBounds(0, 0, h->w, h->h);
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
