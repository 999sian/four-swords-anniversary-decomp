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

// nns_text.h declares the two text-canvas renderers with C++ linkage; their ROM symbols are C names.
#define func_020c6a2c nns_text_func_020c6a2c
#define func_020c6b50 nns_text_func_020c6b50
#include "manualbutton.h"
#include "itemspanel.h"
#include "manual.h"
#undef func_020c6a2c
#undef func_020c6b50

using namespace ntmv::m2d;

// ---- ROM symbols outside this unit, under the names the image defines them by ----
extern "C" {
void func_020c6a2c(const NNSG2dTextCanvas* tc, int x, int y, int color, unsigned int flags,
                   const void* text, NNSG2dTextDir dir);                  // 0x020c6a2c
void func_020c6b50(const NNSG2dTextCanvas* tc, int x, int y, int width, int height,
                   int color, unsigned int flags, const void* text, NNSG2dTextDir dir);   // 0x020c6b50
int  swprintf(unsigned short* buf, unsigned n, const unsigned short* fmt, ...);   // 0x0200a324
const void* FS_ImageFromPath(const char* path);                   // 0x020c2b38
int  NNS_G2dGetUnpackedCellBank(void* raw, void* out);            // 0x020c2e44 'KBEC' cell bank
int  parse_NANR(void* raw, void* out);                            // 0x020c2cb4 -> NNS_G2dGetUnpackedAnimBank
int  NNS_G2dGetUnpackedBGCharacterData(void* raw, void* out);     // 0x020c2f44 'RAHC' character bank
int  NNS_G2dGetUnpackedPaletteData(void* raw, void* out);         // 0x020c2fdc 'TTLP' palette
void NNS_G2dCharCanvasInitForOBJ1D(...); // 0x020c5f48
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
void PageHeaderPanel::init(void* canvas, void* accessor) {
    Point pos;
    Point size;
    size.x = 0x100;
    size.y = 0x12;
    pos.x = 0x80;
    pos.y = 9;
    int id = ObjManager_AllocId((ObjManager*)canvas, 0);
    UIStatic::init(&pos, &size, id);
    textEnv = (TextEnv*)accessor;
}

// 0x020bbbfc: print "page+1" in the header's left cell and the title next to it.  A page of 0xffff has
// no number (cover/guide pages), the title then starts at x = 0 instead of 22.
void m2d_HeaderSetTitle(PageHeaderPanel* h, const unsigned short* title, unsigned short page) {
    h->title = title;       // +32 holds the UTF-16 title string
    Point pos;
    pos.x = 0;
    pos.y = 0;
    Point size;
    size.x = 0x20;
    size.y = 2;
    ObjTextCanvas nc(1, &pos, &size, h->textEnv->font, 0);

    unsigned short buf[10];
    int x = 0;
    if (page != 0xffff) {
        swprintf(buf, 10, data_02126f94, page + 1);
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
        func_020c6b50(&nc.text, 0, 0, 18, 16, 1, 0x480, buf, d);
        x = 22;
    }

    const unsigned short* txt = h->title;
    NNSG2dTextDir d2;
    signed char* dp2 = (signed char*)&d2;
    dp2[0] = 0;
    dp2[1] = 0;
    switch (nc.text.font->info->glyph->rotate) {
    case 0: case 7: d2.x = 1; break;
    case 1: case 2: d2.y = 1; break;
    case 3: case 4: d2.x = -1; break;
    case 5: case 6: d2.y = -1; break;
    }
    func_020c6a2c(&nc.text, x, 8, 1, 0x20a, txt, d2);
}

}}

// Build the image char canvas (24 bytes of canvas + the 16-byte NNS text canvas); `sub` picks
// the VRAM bank (0 = sub screen). Constructors ICE as `asm`, so this is the C1 symbol spelled
// directly; no C2 body is emitted.
// rom: 0x020bbdd8 _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts
extern "C" asm void _ZN4ntmv3m2d13ObjTextCanvasC1EiPKNS0_5PointES4_P10NNSG2dFonts(register void* self, int sub, const Point* pos, const Point* size)
{
 stmfd sp!, {r3, r4, lr}
 sub sp, sp, #4
 mov r4, r0
 mov r0, #4
 str r0, [sp]
 cmp r1, #0
 mov ip, #0x6600000
 ldrsh r0, [r2, #2]
 ldrsh r1, [r2]
 moveq ip, #0x6400000
 add ip, ip, r0, lsl #10
 ldrsh r2, [r3]
 ldrsh r3, [r3, #2]
 mov r0, r4
 add r1, ip, r1, lsl #5
 bl NNS_G2dCharCanvasInitForOBJ1D
 ldrsh r2, [sp, #0x14]
 ldr r3, [sp, #0x10]
 mov r1, #0
 ldr r0, [r4, #0x14]
 str r4, [r4, #0x18]
 str r3, [r4, #0x1c]
 str r1, [r4, #0x24]
 str r2, [r4, #0x20]
 ldr r2, [r0, #4]
 mov r0, r4
 blx r2
 mov r0, r4
 add sp, sp, #4
 ldmia sp!, {r3, r4, pc}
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
