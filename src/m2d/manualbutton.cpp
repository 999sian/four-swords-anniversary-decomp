// rom: 0x020bba00 _ZN4ntmv3m2d12ManualButtonC2Ev
// rom: 0x020bba38 _ZN4ntmv3m2d12ManualButton4init
// rom: 0x020bba88 _ZN4ntmv3m2d12ManualButton4vf01
// rom: 0x020bbb70 _ZN4ntmv3m2d12ManualButton7setKindEh
// rom: 0x020bbb78 _ZN4ntmv3m2d15PageHeaderPanelC2Ev
// rom: 0x020bbba0 _ZN4ntmv3m2d15PageHeaderPanel4init
// rom: 0x020bbbfc m2d_HeaderSetTitle
// rom: 0x020bbdd8 _ZN4ntmv3m2d13ObjTextCanvasC1E
// rom: 0x020bbe50 LoadNCER
// rom: 0x020bbe84 LoadNANR
// rom: 0x020bbeb8 LoadNCGR
// rom: 0x020bbeec LoadNCLR
// ManualButton / PageHeaderPanel plus the text-canvas and resource-loader helpers that share
// their allocation cluster.  Carved unit 0x020bba00..0x020bbf20 (dsd/arm9/delinks.txt), in ROM
// order; LoadNSCR (0x020bbf20) opens loader.cpp.  The ManualButton / PageHeaderPanel vtables
// (data_02126f38 / data_02126f60) and the "%u" format are ROM data outside this unit, so the
// constructors are C-linkage functions under their Itanium names (no vtable, no C1 copies).
// See manualbutton.h, itemspanel.h.
#define EXTERN_C_DECL extern "C"

#include "manualbutton.h"
#include "itemspanel.h"
#include "manual.h"

using namespace ntmv::m2d;

// ---- ROM symbols outside this unit, under the names the image defines them by ----
extern "C" {
int  swprintf(unsigned short* buf, unsigned n, const unsigned short* fmt, ...);   // 0x0200a324
const void* FS_ImageFromPath(const char* path);                   // 0x020c2b38
int  NNS_G2dGetUnpackedCellBank(void* raw, void* out);            // 0x020c2e44 'KBEC' cell bank
int  parse_NANR(void* raw, void* out);                            // 0x020c2cb4 -> NNS_G2dGetUnpackedAnimBank
int  NNS_G2dGetUnpackedBGCharacterData(void* raw, void* out);     // 0x020c2f44 'RAHC' character bank
int  NNS_G2dGetUnpackedPaletteData(void* raw, void* out);         // 0x020c2fdc 'TTLP' palette
void _ZN4ntmv3m2d9ObjButton4initEPNS0_5PointES3_i(...);           // ObjButton::init
ObjButton* _ZN4ntmv3m2d9ObjButtonC2Ev(ObjButton* b);              // ObjButton::ObjButton()
UIStatic*  _ZN4ntmv3m2d8UIStaticC2Ev(UIStatic* s);                // UIStatic::UIStatic()
extern void* data_02126f38[];                  // ManualButton vtable address point
extern void* data_02126f60[];                  // PageHeaderPanel vtable address point
extern const unsigned short data_02126f94[];   // L"%u" (page number format)
}

// ManualButton::ManualButton()
extern "C" ManualButton* _ZN4ntmv3m2d12ManualButtonC2Ev(ManualButton* b) {
    _ZN4ntmv3m2d9ObjButtonC2Ev(b);
    *(void***)b = data_02126f38;
    b->f32 = -1;
    b->f36 = -1;
    b->kind = 0;
    b->highlighted = 0;
    return b;
}

namespace ntmv { namespace m2d {

// Place the button (`pos` is the centre, `size` the box) and remember the two cell ids.
// rom: 0x020bba38 _ZN4ntmv3m2d12ManualButton4initEPKNS0_5PointES4_iii
void ManualButton::init(const Point* pos, const Point* size, int id, int a32, int b36) {
    Point copiedPos, copiedSize;
    volatile Point* ds = &copiedSize;
    const volatile Point* ss = size;
    ds->x = ss->x; ds->y = ss->y;
    volatile Point* dp = &copiedPos;
    const volatile Point* sp = pos;
    dp->x = sp->x; dp->y = sp->y;
    ObjButton::init(&copiedPos, &copiedSize, id);
    f32 = a32; f36 = b36;
}

}}

// virtual void ManualButton::vf01(ObjContext*, Point): a member definition would make this unit
// emit the ManualButton vtable (vf01 is its key function).
extern "C" void _ZN4ntmv3m2d12ManualButton4vf01EPNS0_10ObjContextENS0_5PointE(ManualButton* b, ObjContext* ctx, Point org) {
    if (!b->updateAbs(org))
        return;

    // The frame is picked with the disabled case spelled as the trailing `else` of the
    // "still enabled" test: that is what keeps `state = 2` out of line, as in the ROM.
    int state = 0;
    if (b->pressTimer) state = 1;
    else if (!b->flags.b.disabled) {
        if (b->flags.b.pressed) state = 1;
        else if (b->highlighted) state = 3;
    } else
        state = 2;

    // A page-turn button carries a second cell id (f36); the primary one is either the
    // sprite id inherited from ObjButton or the pair's own id, picked by `kind`.
    int cell = b->kind ? b->f32 : b->id;
    if (b->f36 != -1) {
        ObjManager_SetFrame(ctx->mgr, b->f36, state);
        ObjManager_SetPos(ctx->mgr, b->f36, b->ax << 12, b->ay << 12);
    }
    ObjManager_SetFrame(ctx->mgr, cell, state);
    ObjManager_SetPos(ctx->mgr, cell, b->ax << 12, b->ay << 12);
}

namespace ntmv { namespace m2d {

// rom: 0x020bbb70 _ZN4ntmv3m2d12ManualButton7setKindEh
void ManualButton::setKind(unsigned char k) {
    kind = k;
}

}}

// PageHeaderPanel::PageHeaderPanel()
extern "C" PageHeaderPanel* _ZN4ntmv3m2d15PageHeaderPanelC2Ev(PageHeaderPanel* h) {
    _ZN4ntmv3m2d8UIStaticC2Ev(h);
    *(void***)h = data_02126f60;
    h->title = 0;
    return h;
}

namespace ntmv { namespace m2d {

// 0x020bbba0: allocate the header sprite (a 256x18 strip at the top of the 256x192 screen) and keep the
// text environment the header draws with.  `textEnv` (+28) holds the TextEnv*; `title` (+32) holds the
// UTF-16 title; +36 is never touched by any PageHeaderPanel method.
// rom: 0x020bbba0 _ZN4ntmv3m2d15PageHeaderPanel4initEPvS2_
extern "C" void _ZN4ntmv3m2d15PageHeaderPanel4initEPvS2_(
    PageHeaderPanel* self, ObjManager* manager, const TextEnv* env) {
    Point pos;
    Point size;
    size.x = 0x100;
    size.y = 0x12;
    pos.x = 0x80;
    pos.y = 9;
    int id = ObjManager_AllocId(manager, 0);
    self->UIStatic::init(&pos, &size, id);
    self->textEnv = env;
}

// 0x020bbbfc: draws the header's text: the page number, counted from 1, and the title next to it. With
// HEADER_NO_PAGE_NUMBER (cover and guide pages) the title starts at the left edge.
void m2d_HeaderSetTitle(PageHeaderPanel* header, const unsigned short* title, unsigned short page) {
    header->title = title;
    Point pos;
    pos.x = 0;
    pos.y = 0;
    Point size;
    size.x = HEADER_TEXT_TILES_X;
    size.y = HEADER_TEXT_TILES_Y;
    ObjTextCanvas canvas;
    ObjTextCanvas_Init(&canvas, 1, pos, size, header->textEnv->fonts[FONT_ROW_TEXT], 0);

    unsigned short number[10];
    int titleX = 0;
    if (page != HEADER_NO_PAGE_NUMBER) {
        swprintf(number, 10, gPageNumberFormat, page + 1);
        // The direction the text runs in, from how the font's glyphs are rotated
        NNSG2dTextDir numberDir;
        signed char* numberDirBytes = (signed char*)&numberDir;
        numberDirBytes[0] = 0;
        numberDirBytes[1] = 0;
        switch (canvas.text.font->info->glyph->rotate) {
        case 0: case 7: numberDir.x = 1; break;
        case 1: case 2: numberDir.y = 1; break;
        case 3: case 4: numberDir.x = -1; break;
        case 5: case 6: numberDir.y = -1; break;
        }
        NNSi_G2dTextCanvasDrawTextRect(&canvas.text, 0, 0, HEADER_NUMBER_WIDTH, HEADER_TEXT_TILES_Y * 8, TEXT_COLOR_NORMAL,
                                       NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, number, numberDir);
        titleX = HEADER_TITLE_X;
    }

    const unsigned short* text = header->title;
    NNSG2dTextDir titleDir;
    signed char* titleDirBytes = (signed char*)&titleDir;
    titleDirBytes[0] = 0;
    titleDirBytes[1] = 0;
    switch (canvas.text.font->info->glyph->rotate) {
    case 0: case 7: titleDir.x = 1; break;
    case 1: case 2: titleDir.y = 1; break;
    case 3: case 4: titleDir.x = -1; break;
    case 5: case 6: titleDir.y = -1; break;
    }
    NNSi_G2dTextCanvasDrawText(&canvas.text, titleX, HEADER_TEXT_TILES_Y * 8 / 2, TEXT_COLOR_NORMAL,
                               NNS_G2D_HORIZONTALALIGN_LEFT | NNS_G2D_HORIZONTALORIGIN_LEFT | NNS_G2D_VERTICALORIGIN_MIDDLE,
                               text, titleDir);
}

}}

// Build the 24-byte image canvas and 16-byte text canvas; sub == 0 selects main-screen VRAM.
// The existing C1-shaped linker label is analyst-assigned, not recovered C++ symbol evidence.
// rom: 0x020bbdd8 _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts
extern "C" ntmv::m2d::ObjTextCanvas* _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts(
    ntmv::m2d::ObjTextCanvas* self, int sub, Point pos, Point size, NNSG2dFont* font, short hSpace)
{
    NNS_G2dCharCanvasInitForOBJ1D(&self->charCanvas, ((unsigned char*)(sub ? 0x06600000 : 0x06400000) + pos.y * 1024 + pos.x * 32), size.x, size.y, 4);
    self->text.canvas = &self->charCanvas;
    self->text.font = font;
    self->text.vSpace = 0;
    self->text.hSpace = hSpace;
    self->charCanvas.funcs->clear(&self->charCanvas, 0);
    return self;
}

namespace ntmv { namespace m2d {

// ---- "M2U:/<dir>/<name>" -> FS_ImageFromPath + the matching NNS decoder ---------------------------
// Every loader returns the raw file (kept alive by the caller's archive) and stores the decoded
// structure through `out`, or returns 0 when the file is missing / not of the expected type.

void* LoadNCER(void** out, const char* name) {           // 0x020bbe50
    void* raw = (void*)FS_ImageFromPath(name);
    if (raw && NNS_G2dGetUnpackedCellBank(raw, out))
        return raw;
    return 0;
}

void* LoadNANR(void** out, const char* name) {           // 0x020bbe84
    void* raw = (void*)FS_ImageFromPath(name);
    if (raw && parse_NANR(raw, out))
        return raw;
    return 0;
}

void* LoadNCGR(void** out, const char* name) {           // 0x020bbeb8
    void* raw = (void*)FS_ImageFromPath(name);
    if (raw && NNS_G2dGetUnpackedBGCharacterData(raw, out))
        return raw;
    return 0;
}

void* LoadNCLR(void** out, const char* name) {           // 0x020bbeec
    void* raw = (void*)FS_ImageFromPath(name);
    if (raw && NNS_G2dGetUnpackedPaletteData(raw, out))
        return raw;
    return 0;
}

}}
