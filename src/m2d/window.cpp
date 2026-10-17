// rom: 0x020b5ba4 _ZN4ntmv3m2d11WindowPiece7releaseEPNS0_9AllocatorE
// rom: 0x020b5ba8 _ZN4ntmv3m2d6WindowC1EPNS0_9AllocatorEPKNS0_10WindowDescEPKv
// rom: 0x020b5c58 _ZN4ntmv3m2d6Window11allocPiecesEPNS0_9AllocatorEj
// rom: 0x020b5c84 m2d_newPieces
// rom: 0x020b5cd4 _ZN4ntmv3m2d6Window7destroyEPNS0_9AllocatorE
// rom: 0x020b5d00 m2d_deletePieces
// rom: 0x020b5d48 _ZN4ntmv3m2d6Window4drawEPv
// rom: 0x020b5e48 _ZN4ntmv3m2d6Window12fillInteriorEPvNS0_5PointENS0_6InsetsE
// rom: 0x020b5ec4 _ZN4ntmv3m2d6Window12drawOnePieceEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE
// rom: 0x020b6158 _ZN4ntmv3m2d6Window14drawFourPiecesEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE
// rom: 0x020b6430 _ZN4ntmv3m2d6Window9getInsetsEiPNS0_11WindowPieceE
// rom: 0x020b64f0 _ZN4ntmv3m2d6Window11getTypeNameEv
// rom: 0x020b64fc CharCanvasDrawGlyph
// rom: 0x020b6868 CharCanvasNop1
// rom: 0x020b686c CharCanvasNop2
// rom: 0x020b6870 func_020b6870
// rom: 0x020b6898 Cls_020deecc__vptr_user1
// rom: 0x020b68c8 func_020b68c8
// rom: 0x020b69e4 TextCanvasInit
// rom: 0x020b69f4 TextCanvasHandleTag
// rom: 0x020b6b3c TextCanvasDrawText
// rom: 0x020b6bf8 _ZN4ntmv3m2d7TextBoxC1EPKNS0_11TextBoxDescEPKv
// rom: 0x020b6cc4 _ZN4ntmv3m2d7TextBox10calcAbsPosEPvPKNS0_5PointE
// rom: 0x020b6d74 _ZN4ntmv3m2d7TextBox4drawEPv
// rom: 0x020b6f4c _ZN4ntmv3m2d7TextBox9beginTextEPNS0_3nns9TextStateEPNS2_10CharCanvasEPNS0_9SurfaceExE
// rom: 0x020b6fb8 _ZN4ntmv3m2d7TextBox6hAlignEv
// rom: 0x020b6ff0 _ZN4ntmv3m2d7TextBox6vAlignEv
// rom: 0x020b7028 _ZN4ntmv3m2d7TextBox7getKindEv
// rom: 0x020b7074 _ZN4ntmv3m2d7TextBox11getTypeNameEv
//
// Carved unit 0x020b5ba4..0x020b7080 (dsd/arm9/delinks.txt), in ROM order: Window, the NNS g2d
// CharCanvas/TextCanvas C code it shares the unit with, then TextBox.  The Window/TextBox vtables
// (data_02126b00 / data_02126b48) and type descriptors are ROM data outside this unit, so neither
// class's key function (getTypeName, vf00) is defined as a member here.
#define EXTERN_C_DECL extern "C"

#include "window.h"

extern "C" unsigned int NNS_G2dFontGetGlyphIndex(const ntmv::m2d::nns::Font* font, unsigned int code);

extern "C" void a5_alloc(...);
extern "C" const ntmv::m2d::nns::CharWidths* NNS_G2dFontGetCharWidthsFromIndex(const ntmv::m2d::nns::Font* font, unsigned int index);
extern "C" void blit(...);
extern "C" void _ZN4ntmv3m2d18m2d_AlphaStatePickEPKNS0_10AlphaStateEj(...);

extern "C" void data_02126b00(...);
extern "C" void _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(...);

extern "C" void _ZN4ntmv3m2d6Window11allocPiecesEPNS0_9AllocatorEj(...);
extern "C" void data_02126b48(...);

extern "C" void _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E(...);

extern "C" void _ZN4ntmv3m2d16m2d_GetFlipEntryEi(...);

extern "C" void _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE(...);
extern "C" void _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE(...);

extern "C" void _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t(...);
extern "C" void blitTransformed(...);
extern "C" void ntmv_m2d_Pane_vf02(...);
extern "C" const char data_02126ad4[];   // Window type descriptor
extern "C" const char data_02126b1c[];   // TextBox type descriptor

using namespace ntmv::m2d;

extern "C" const nns::CharCanvasVTable data_020deed4;   // direct-colour CharCanvas vtable (Cls_020deecc + 8)

namespace ntmv { namespace m2d {

using detail::Texture;

// Resource context every m2d draw path is handed (same shape Picture::Picture unpacks).
struct ResCtx { char pad[12]; void* res; };

// Frame insets as the ROM handles them: a plain struct (bitwise copies), returned by getInsets and
// handed to the frame virtuals by address.  The by-value, copy-constructed Insets of the class
// declarations would copy it once per call instead.
struct WinInsets { short left, right, top, bottom; };
extern "C" WinInsets _ZN4ntmv3m2d6Window9getInsetsEiPNS0_11WindowPieceE(Window* self, int n, WindowPiece* p);
struct WindowFrameV : Pane {   // Window's vf04..vf06 as the ROM calls them
    virtual void fillInterior(void* ctx, Point pos, const WinInsets& ins);
    virtual void drawOnePiece(void* ctx, Point pos, WindowPiece* p, const WinInsets& ins);
    virtual void drawFourPieces(void* ctx, Point pos, WindowPiece* p, const WinInsets& ins);
};

static WindowPiece* m2d_newPieces(Allocator* a, unsigned n);
static void m2d_deletePieces(Allocator* a, WindowPiece* p, unsigned n);

// rom: 0x020b5ba4 _ZN4ntmv3m2d11WindowPiece7releaseEPNS0_9AllocatorE
void WindowPiece::release(Allocator* a) {}

// Window::Window: a member ctor would also emit C2 and need the vtable symbol, so the
// complete-object ctor is defined under its Itanium name with C linkage.
struct WinPieceDesc { unsigned short tex; unsigned char xf; unsigned char pad; };   // WindowDesc::piece[i]
// rom: 0x020b5ba8 _ZN4ntmv3m2d6WindowC1EPNS0_9AllocatorEPKNS0_10WindowDescEPKv
extern "C" Window* _ZN4ntmv3m2d6WindowC1EPNS0_9AllocatorEPKNS0_10WindowDescEPKv(Window* w, Allocator* a, const WindowDesc* d, const ResCtx* ctx)
{
    _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(w, d, ctx);
    *(void**)w = (void*)data_02126b00;
    w->fill = d->fill;
    w->npieces = 0;
    w->pieces = 0;
    if (d->count != 0) {
        w->allocPieces(a, d->count);
        for (int i = 0; i < w->npieces; i++) {
            const WinPieceDesc* pc = (const WinPieceDesc*)d->piece + i;
            w->pieces[i].tex = (Texture* const*)((Texture**)((void**)ctx->res)[1] + pc->tex);
            w->pieces[i].xf = pc->xf;
        }
    }
    return w;
}

// rom: 0x020b5c58 _ZN4ntmv3m2d6Window11allocPiecesEPNS0_9AllocatorEj
void Window::allocPieces(Allocator* a, unsigned n) {
    npieces = 0;
    pieces = m2d_newPieces(a, n);
    npieces = n;
}

// Pointer/short arrays are allocated by the same generic template as itemspanel's
// m2d_newArray<T>; here it is instantiated for the 8-byte WindowPiece table.
static WindowPiece* m2d_newPieces(Allocator* a, unsigned n) {
    WindowPiece* p = (WindowPiece*)m2d_heapAlloc(a->heap, (n ? n : 1) * sizeof(WindowPiece));
    if (!p) return 0;
    for (unsigned i = 0; i < n; i++) new (&p[i]) WindowPiece;
    return p;
}

// rom: 0x020b5cd4 _ZN4ntmv3m2d6Window7destroyEPNS0_9AllocatorE
void Window::destroy(Allocator* a) {
    m2d_deletePieces(a, pieces, npieces);
    Pane::destroy(a);
}

static void m2d_deletePieces(Allocator* a, WindowPiece* p, unsigned n) {
    if (!p) return;
    for (unsigned i = 0; i < n; i++) p[i].release(a);
    m2d_heapFree(a->heap, p);
}

// 0x020b5d48 (vf03)
// rom: 0x020b5d48 ntmv::m2d::Window::draw
void Window::draw(void* ctx)
{
    WinInsets ins = _ZN4ntmv3m2d6Window9getInsetsEiPNS0_11WindowPieceE(this, npieces, pieces);
    WindowFrameV* v = (WindowFrameV*)this;
    v->fillInterior(ctx, *(Point*)&ax, ins);
    switch (npieces) {
    case 1: v->drawOnePiece(ctx, *(Point*)&ax, pieces, ins); break;
    case 4: v->drawFourPieces(ctx, *(Point*)&ax, pieces, ins); break;
    }
}

// 0x020b5e48 (vf04): fill the interior rectangle when the layout set the "fill" bit.
// rom: 0x020b5e48 _ZN4ntmv3m2d6Window12fillInteriorEPvNS0_5PointENS0_6InsetsE
asm void Window::fillInterior(void* ctx, Point pos, Insets ins)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #8
    ldrh r6, [r0, #0x1e]
    tst r6, #0x8000
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    ldrsh r7, [r2, #2]
    ldrsh r4, [r3, #4]
    ldrsh r5, [r0, #0x16]
    ldrsh lr, [r0, #0x14]
    mov r0, r1
    add r8, r7, r4
    ldrsh ip, [r3]
    ldrsh r2, [r2]
    ldrsh sb, [r3, #6]
    ldrsh r1, [r3, #2]
    add r7, r2, ip
    sub r3, r5, r4
    sub r5, r3, sb
    sub r2, lr, ip
    sub r4, r2, r1
    add r1, sp, #4
    add r2, sp, #0
    mov r3, r6
    strh r4, [sp]
    strh r5, [sp, #2]
    strh r7, [sp, #4]
    strh r8, [sp, #6]
    bl _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// 0x020b5ec4 (vf05): one texture drawn as four rotated corners.  Each corner rectangle comes out
// of a nine-slice helper; the literal index picks which corner of the texture it starts from.
// rom: 0x020b5ec4 _ZN4ntmv3m2d6Window12drawOnePieceEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE
asm void Window::drawOnePiece(void* ctx, Point pos, WindowPiece* p, Insets ins)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x50
    mov r6, r3
    ldr r3, [r6]
    mov r7, r2
    ldr r2, [r3]
    mov sb, r0
    ldrh r3, [r2, #2]
    ldrh r2, [r2]
    mov r10, #0
    ldrsh r0, [r7, #2]
    strh r2, [sp, #0x4c]
    strh r10, [sp, #0x48]
    strh r10, [sp, #0x4a]
    strh r10, [sp, #0x44]
    strh r10, [sp, #0x46]
    strh r10, [sp, #0x40]
    strh r10, [sp, #0x42]
    strh r3, [sp, #0x4e]
    ldrsh r3, [sb, #0x14]
    ldrsh r2, [r7]
    add r4, sp, #0x44
    strh r3, [sp, #0x38]
    ldrsh r3, [sb, #0x16]
    add r11, sp, #0x40
    mov r8, r1
    strh r3, [sp, #0x3a]
    strh r2, [sp, #0x3c]
    strh r0, [sp, #0x3e]
    ldr r5, [sp, #0x78]
    add r2, sp, #0x3c
    add r3, sp, #0x38
    mov r0, r4
    mov r1, r11
    str r5, [sp]
    bl _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E
    mov r0, r10
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    mov r1, r11
    add r0, sp, #0x48
    mov r3, r10
    add r2, sp, #0x4c
    bl _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE
    ldrsh r2, [sp, #0x48]
    ldrsh r1, [sp, #0x4a]
    ldrsh r0, [sp, #0x40]
    strh r2, [sp, #0x2c]
    strh r1, [sp, #0x2e]
    strh r0, [sp, #0x30]
    ldrsh r2, [sp, #0x42]
    ldrsh r1, [sp, #0x44]
    ldrsh r0, [sp, #0x46]
    strh r2, [sp, #0x32]
    strh r1, [sp, #0x34]
    strh r0, [sp, #0x36]
    add r1, sp, #0x2c
    stmia sp, {r1, r10}
    mov r0, r8
    add r1, sp, #0x34
    add r2, sp, #0x30
    mov r3, r6
    bl blitTransformed
    mov r0, r4
    mov r1, r11
    mov r2, r7
    add r3, sb, #0x14
    str r5, [sp]
    bl m2d_rgn5998
    mov r0, #1
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    add r0, sp, #0x48
    mov r1, r11
    add r2, sp, #0x4c
    mov r3, r10
    bl m2d_rgn59dc
    ldrsh r2, [sp, #0x48]
    ldrsh r1, [sp, #0x4a]
    ldrsh r0, [sp, #0x40]
    ldrsh r3, [sp, #0x42]
    strh r2, [sp, #0x20]
    ldrsh r2, [sp, #0x44]
    strh r1, [sp, #0x22]
    ldrsh r1, [sp, #0x46]
    strh r0, [sp, #0x24]
    strh r3, [sp, #0x26]
    strh r2, [sp, #0x28]
    strh r1, [sp, #0x2a]
    add r0, sp, #0x20
    str r0, [sp]
    add r1, sp, #0x28
    add r2, sp, #0x24
    mov r0, r8
    mov r3, r6
    str r10, [sp, #4]
    bl blitTransformed
    mov r0, r4
    mov r1, r11
    mov r2, r7
    add r3, sb, #0x14
    str r5, [sp]
    bl m2d_rgn5ae4
    mov r0, #4
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    add r0, sp, #0x48
    mov r1, r11
    add r2, sp, #0x4c
    mov r3, r10
    bl m2d_rgn5b30
    ldrsh r2, [sp, #0x48]
    ldrsh r1, [sp, #0x4a]
    ldrsh r0, [sp, #0x40]
    strh r2, [sp, #0x14]
    strh r1, [sp, #0x16]
    strh r0, [sp, #0x18]
    ldrsh r2, [sp, #0x42]
    ldrsh r1, [sp, #0x44]
    ldrsh r0, [sp, #0x46]
    strh r2, [sp, #0x1a]
    strh r1, [sp, #0x1c]
    strh r0, [sp, #0x1e]
    add r1, sp, #0x14
    stmia sp, {r1, r10}
    mov r0, r8
    add r1, sp, #0x1c
    add r2, sp, #0x18
    mov r3, r6
    bl blitTransformed
    mov r0, r4
    mov r2, r7
    add r3, sb, #0x14
    mov r1, r11
    str r5, [sp]
    bl m2d_rgn5a34
    mov r0, #2
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r4, r0
    mov r1, r11
    add r2, sp, #0x4c
    add r0, sp, #0x48
    mov r3, r4
    bl m2d_rgn5a70
    ldrsh r5, [sp, #0x48]
    ldrsh r2, [sp, #0x4a]
    ldrsh r1, [sp, #0x40]
    strh r5, [sp, #8]
    strh r2, [sp, #0xa]
    strh r1, [sp, #0xc]
    ldrsh r5, [sp, #0x42]
    ldrsh r2, [sp, #0x44]
    ldrsh r1, [sp, #0x46]
    strh r5, [sp, #0xe]
    strh r2, [sp, #0x10]
    strh r1, [sp, #0x12]
    add r2, sp, #8
    stmia sp, {r2, r4}
    mov r0, r8
    mov r3, r6
    add r1, sp, #0x10
    add r2, sp, #0xc
    bl blitTransformed
    add sp, sp, #0x50
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// 0x020b6158 (vf06): four textures, one per edge/corner; each piece carries its own flip index.
// rom: 0x020b6158 _ZN4ntmv3m2d6Window14drawFourPiecesEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE
asm void Window::drawFourPieces(void* ctx, Point pos, WindowPiece* p, Insets ins)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x5c
    mov r5, #0
    mov sb, r0
    mov r7, r2
    strh r5, [sp, #0x58]
    strh r5, [sp, #0x5a]
    mov r6, r3
    strh r5, [sp, #0x54]
    strh r5, [sp, #0x56]
    strh r5, [sp, #0x50]
    strh r5, [sp, #0x52]
    ldrsh r2, [sb, #0x14]
    ldrsh r3, [r7]
    ldrsh r0, [r7, #2]
    strh r2, [sp, #0x48]
    ldrsh r2, [sb, #0x16]
    add r4, sp, #0x54
    add r11, sp, #0x50
    mov r8, r1
    strh r2, [sp, #0x4a]
    strh r3, [sp, #0x4c]
    strh r0, [sp, #0x4e]
    ldr r5, [sp, #0x80]
    add r2, sp, #0x4c
    add r3, sp, #0x48
    mov r0, r4
    mov r1, r11
    str r5, [sp]
    bl _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E
    ldrb r0, [r6, #4]
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    ldr r0, [r6]
    add r2, sp, #0x44
    ldr r1, [r0]
    add r0, sp, #0x58
    ldrh ip, [r1, #2]
    ldrh r3, [r1]
    mov r1, r11
    strh r3, [sp, #0x44]
    mov r3, r10
    strh ip, [sp, #0x46]
    bl _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE
    ldrsh r2, [sp, #0x58]
    ldrsh r1, [sp, #0x5a]
    ldrsh r0, [sp, #0x50]
    strh r2, [sp, #0x38]
    strh r1, [sp, #0x3a]
    strh r0, [sp, #0x3c]
    ldrsh r2, [sp, #0x52]
    ldrsh r1, [sp, #0x54]
    ldrsh r0, [sp, #0x56]
    strh r2, [sp, #0x3e]
    strh r1, [sp, #0x40]
    strh r0, [sp, #0x42]
    add r1, sp, #0x38
    stmia sp, {r1, r10}
    mov r0, r8
    add r1, sp, #0x40
    add r2, sp, #0x3c
    mov r3, r6
    bl blitTransformed
    mov r0, r4
    mov r1, r11
    mov r2, r7
    add r3, sb, #0x14
    str r5, [sp]
    bl m2d_rgn5998
    ldrb r0, [r6, #0xc]
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    ldr r1, [r6, #8]
    add r0, sp, #0x58
    ldr r2, [r1]
    mov r1, r11
    ldrh lr, [r2, #2]
    ldrh ip, [r2]
    add r2, sp, #0x34
    mov r3, r10
    strh ip, [sp, #0x34]
    strh lr, [sp, #0x36]
    bl m2d_rgn59dc
    ldrsh r2, [sp, #0x58]
    ldrsh r1, [sp, #0x5a]
    ldrsh r0, [sp, #0x50]
    strh r2, [sp, #0x28]
    strh r1, [sp, #0x2a]
    strh r0, [sp, #0x2c]
    ldrsh r2, [sp, #0x52]
    ldrsh r1, [sp, #0x54]
    ldrsh r0, [sp, #0x56]
    strh r2, [sp, #0x2e]
    strh r1, [sp, #0x30]
    strh r0, [sp, #0x32]
    add r1, sp, #0x28
    stmia sp, {r1, r10}
    mov r0, r8
    add r1, sp, #0x30
    add r2, sp, #0x2c
    add r3, r6, #8
    bl blitTransformed
    mov r0, r4
    mov r1, r11
    mov r2, r7
    add r3, sb, #0x14
    str r5, [sp]
    bl m2d_rgn5ae4
    ldrb r0, [r6, #0x1c]
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    mov r10, r0
    ldr r1, [r6, #0x18]
    add r0, sp, #0x58
    ldr r2, [r1]
    mov r1, r11
    ldrh lr, [r2, #2]
    ldrh ip, [r2]
    add r2, sp, #0x24
    mov r3, r10
    strh ip, [sp, #0x24]
    strh lr, [sp, #0x26]
    bl m2d_rgn5b30
    ldrsh r2, [sp, #0x58]
    ldrsh r1, [sp, #0x5a]
    ldrsh r0, [sp, #0x50]
    strh r2, [sp, #0x18]
    strh r1, [sp, #0x1a]
    strh r0, [sp, #0x1c]
    ldrsh r2, [sp, #0x52]
    ldrsh r1, [sp, #0x54]
    ldrsh r0, [sp, #0x56]
    strh r2, [sp, #0x1e]
    strh r1, [sp, #0x20]
    strh r0, [sp, #0x22]
    add r1, sp, #0x18
    stmia sp, {r1, r10}
    mov r0, r8
    add r1, sp, #0x20
    add r2, sp, #0x1c
    add r3, r6, #0x18
    bl blitTransformed
    mov r0, r4
    mov r2, r7
    add r3, sb, #0x14
    mov r1, r11
    str r5, [sp]
    bl m2d_rgn5a34
    ldrb r0, [r6, #0x14]
    bl _ZN4ntmv3m2d16m2d_GetFlipEntryEi
    ldr r3, [r6, #0x10]
    mov r4, r0
    ldr r5, [r3]
    mov r1, r11
    ldrh r7, [r5, #2]
    ldrh r5, [r5]
    add r0, sp, #0x58
    add r2, sp, #0x14
    mov r3, r4
    strh r5, [sp, #0x14]
    strh r7, [sp, #0x16]
    bl m2d_rgn5a70
    ldrsh r5, [sp, #0x58]
    ldrsh r2, [sp, #0x5a]
    ldrsh r1, [sp, #0x50]
    strh r5, [sp, #8]
    strh r2, [sp, #0xa]
    strh r1, [sp, #0xc]
    ldrsh r5, [sp, #0x52]
    ldrsh r2, [sp, #0x54]
    ldrsh r1, [sp, #0x56]
    strh r5, [sp, #0xe]
    strh r2, [sp, #0x10]
    strh r1, [sp, #0x12]
    add r2, sp, #8
    stmia sp, {r2, r4}
    mov r0, r8
    add r3, r6, #0x10
    add r1, sp, #0x10
    add r2, sp, #0xc
    bl blitTransformed
    add sp, sp, #0x5c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// Frame thickness of the whole window.  A single texture contributes its own w/h twice; the
// four-texture form takes each edge from the piece that carries it (pieces are TL, TR, BL, BR).
// rom: 0x020b6430 _ZN4ntmv3m2d6Window9getInsetsEiPNS0_11WindowPieceE
extern "C" WinInsets _ZN4ntmv3m2d6Window9getInsetsEiPNS0_11WindowPieceE(Window* self, int n, WindowPiece* p)
{
    WinInsets r = {0, 0, 0, 0};
    switch (n) {
    case 1: {
        Texture* t = *p[0].tex;
        short th = t->h, tw = t->w;
        r.top = th; r.left = tw; r.right = tw; r.bottom = th;
        break;
    }
    case 4:
        r.top = (*p[0].tex)->h; r.right = (*p[1].tex)->w; r.bottom = (*p[3].tex)->h; r.left = (*p[2].tex)->w;
        break;
    }
    return r;
}

}}

// Window::getTypeName() (vf00) returns the class's type descriptor (ROM data).  It is the key
// function of the ROM-resident vtable, so it is not defined as a member here.
extern "C" const char* _ZN4ntmv3m2d6Window11getTypeNameEv(Window*) { return data_02126ad4; }

// 0x020b64fc: NNS_G2dCharCanvas glyph renderer for 16-bit direct-colour canvases.
// rom: 0x020b64fc CharCanvasDrawGlyph
extern "C" asm void CharCanvasDrawGlyph(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x58
    str r1, [sp]
    ldr r1, [sp, #0x84]
    mov r10, r2
    str r1, [sp, #0x84]
    ldr r1, [sp]
    str r3, [sp, #4]
    ldr r4, [r1]
    ldr r1, [sp, #0x84]
    ldr r5, [r4, #8]
    ldr r1, [r1]
    mov r4, r0
    ldrb r2, [r1, #1]
    ldrb r5, [r5, #1]
    ldr r3, [r4, #0x10]
    add r0, sp, #0x42
    strh r5, [sp, #0x36]
    ldr r5, [sp, #4]
    strh r2, [sp, #0x34]
    add r1, sp, #0x38
    add r2, sp, #0x34
    strh r10, [sp, #0x38]
    strh r5, [sp, #0x3a]
    bl _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE
    ldrsh r1, [sp, #0x46]
    ldrsh r0, [sp, #0x42]
    sub r0, r1, r0
    mov r0, r0, lsl #0x10
    movs r0, r0, asr #0x10
    addeq sp, sp, #0x58
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [sp, #0x80]
    mov r1, #0
    mov r0, r0, lsl #0x10
    mov ip, r0, lsr #0x10
    mov r0, ip, asr #5
    and sb, r0, #0x1f
    mov r0, ip, asr #0xa
    and r7, r0, #0x1f
    ldr r0, [sp]
    and r11, ip, #0x1f
    ldr r0, [r0]
    mov r6, #1
    ldr r0, [r0, #8]
    strb r11, [sp, #0x3f]
    ldrb r5, [r0, #6]
    ldr r0, =0x55555556
    strb r11, [sp, #0x53]
    mov r6, r6, lsl r5
    sub r8, r6, #1
    smull lr, r6, r0, r11
    add r6, r6, r11, lsr #31
    mov r3, r11, lsl #1
    strb r11, [sp, #0x31]
    strb r11, [sp, #0x2e]
    strb r6, [sp, #0x4d]
    smull r6, r11, r0, sb
    add r11, r11, sb, lsr #31
    strb sb, [sp, #0x40]
    strb sb, [sp, #0x54]
    mov r2, sb, lsl #1
    strb sb, [sp, #0x32]
    strb sb, [sp, #0x2f]
    smull r6, sb, r0, r7
    add sb, sb, r7, lsr #31
    strb r7, [sp, #0x41]
    strb r7, [sp, #0x55]
    strb r1, [sp, #0x4a]
    strb r1, [sp, #0x4b]
    strb r1, [sp, #0x4c]
    mov r1, r7, lsl #1
    strb r7, [sp, #0x33]
    strb r7, [sp, #0x30]
    smull r6, r7, r0, r3
    add r7, r7, r3, lsr #31
    smull r3, r6, r0, r2
    add r6, r6, r2, lsr #31
    smull r2, r3, r0, r1
    ldr r0, [r4]
    add r3, r3, r1, lsr #31
    str r0, [sp, #0x20]
    ldmib r4, {r0, r1}
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    str r0, [sp, #0x14]
    mov r0, r1, lsl #0x10
    mov r2, r0, asr #0x10
    ldrsh r0, [sp, #0x44]
    ldrsh r1, [sp, #0x48]
    strb r11, [sp, #0x4e]
    strb sb, [sp, #0x4f]
    strb r7, [sp, #0x50]
    strb r6, [sp, #0x51]
    strb r3, [sp, #0x52]
    str r0, [sp, #0x1c]
    cmp r0, r1
    addge sp, sp, #0x58
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    sub r0, r2, #1
    str r0, [sp, #0x18]
    orr r0, ip, #0x8000
    str r0, [sp, #0x10]
_L20b6698:
    ldr r1, [sp, #4]
    ldr r0, [sp, #0x1c]
    ldrsh r6, [sp, #0x42]
    add r0, r1, r0
    mov r1, r0, lsl #0x10
    ldr r0, [sp, #0x18]
    and r1, r0, r1, asr #16
    ldr r0, [sp, #0x14]
    mul r2, r0, r1
    ldrsh r0, [sp, #0x46]
    cmp r6, r0
    bge _L20b6844
    ldr r0, [sp, #0x10]
    mov r1, r0, lsl #0x10
    ldr r0, [sp, #0x20]
    add r4, r0, r2, lsl #1
    mov r0, r1, lsr #0x10
    str r0, [sp, #0x24]
_L20b66e0:
    ldr r0, [sp]
    ldr r2, [r0]
    ldr r0, [sp, #0x84]
    ldr r1, [r0, #4]
    ldr r0, [r2, #8]
    ldrb r2, [r0]
    ldr r0, [sp, #0x1c]
    mla r2, r0, r2, r6
    mov r0, r2, asr r5
    ldrb r1, [r1, r0]
    and r0, r8, r2
    sub r0, r8, r0
    mul r0, r5, r0
    and r7, r8, r1, asr r0
    cmp r7, r8
    addeq r0, r10, r6
    moveq r1, r0, lsl #1
    ldreq r0, [sp, #0x24]
    streqh r0, [r1, r4]
    beq _L20b6834
    cmp r7, #0
    ble _L20b6834
    add r0, r10, r6
    str r0, [sp, #0xc]
    mov r0, r0, lsl #1
    ldrh r11, [r0, r4]
    sub sb, r8, r7
    mov r1, r8
    and r2, r11, #0x1f
    mul r0, r2, sb
    strb r2, [sp, #0x3c]
    strb r2, [sp, #0x2b]
    mov r2, r11, asr #5
    and r3, r2, #0x1f
    mov r2, r11, asr #0xa
    and r2, r2, #0x1f
    strb r3, [sp, #0x2c]
    strb r3, [sp, #0x3d]
    strb r2, [sp, #0x3e]
    strb r2, [sp, #0x2d]
    bl a5_alloc
    and r0, r0, #0xff
    ldrb r2, [sp, #0x2c]
    str r0, [sp, #8]
    mov r1, r8
    mul r0, r2, sb
    bl a5_alloc
    ldrb r2, [sp, #0x2d]
    and r11, r0, #0xff
    mov r1, r8
    mul r0, r2, sb
    bl a5_alloc
    add r2, r7, r7, lsl #1
    add r1, sp, #0x4a
    ldrb r3, [r1, r2]
    add r7, r1, r2
    ldrb r1, [r7, #2]
    ldrb r2, [r7, #1]
    strb r3, [sp, #0x28]
    strb r1, [sp, #0x2a]
    ldr r1, [sp, #8]
    strb r2, [sp, #0x29]
    add r1, r1, r3
    cmp r1, #0x1f
    movge r1, #0x1f
    and r2, r1, #0xff
    ldrb r1, [sp, #0x29]
    and r0, r0, #0xff
    add r1, r11, r1
    cmp r1, #0x1f
    movge r1, #0x1f
    and r3, r1, #0xff
    ldrb r1, [sp, #0x2a]
    add r1, r0, r1
    cmp r1, #0x1f
    movge r1, #0x1f
    orr r0, r2, r3, lsl #5
    and r1, r1, #0xff
    orr r0, r0, r1, lsl #10
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    orr r1, r0, #0x8000
    ldr r0, [sp, #0xc]
    mov r0, r0, lsl #1
    strh r1, [r0, r4]
_L20b6834:
    add r6, r6, #1
    ldrsh r0, [sp, #0x46]
    cmp r6, r0
    blt _L20b66e0
_L20b6844:
    ldr r0, [sp, #0x1c]
    ldrsh r1, [sp, #0x48]
    add r0, r0, #1
    str r0, [sp, #0x1c]
    cmp r0, r1
    blt _L20b6698
    add sp, sp, #0x58
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

namespace ntmv { namespace m2d {

// 0x020b6868 / 0x020b686c: the two empty NNS_G2dCharCanvas vtable slots (clear / clearArea).
// rom: 0x020b6868 _ZN4ntmv3m2d3nns14CharCanvasNop1EPNS1_10CharCanvasE
void nns::CharCanvasNop1(nns::CharCanvas* cc) {}
// rom: 0x020b686c _ZN4ntmv3m2d3nns14CharCanvasNop2EPNS1_10CharCanvasE
void nns::CharCanvasNop2(nns::CharCanvas* cc) {}

}}

// 0x020b6870: NNS_G2dCharCanvas init.
// rom: 0x020b6870 func_020b6870
extern "C" void func_020b6870(nns::CharCanvas* cc, unsigned short* pixels, int w, int h, unsigned bpp,
                              const nns::CharCanvasVTable* vt, const ClipRect* clip)
{
    cc->height = h;
    cc->bpp = bpp;
    cc->pixels = pixels;
    cc->width = w;
    cc->vt = vt;
    cc->clip = clip;
}

// 0x020b6898: NNS_G2dCharCanvas init with the direct-colour glyph vtable (data_020deed4).
// rom: 0x020b6898 Cls_020deecc__vptr_user1
extern "C" void Cls_020deecc__vptr_user1(nns::CharCanvas* cc, unsigned short* pixels, int w, int h,
                                         unsigned bpp, const ClipRect* clip)
{
    func_020b6870(cc, pixels, w, h, bpp, &data_020deed4, clip);
}

// 0x020b68c8: look up a glyph (falling back to the font's alterIndex), offset x/y according to the
// glyph's rotate mode (0..7: left bearing, glyph width, cell width/height), draw it through the
// canvas vtable's drawGlyph (the colour word is passed on untouched) and return its charWidth.
typedef void (*DrawGlyphFn)(const nns::CharCanvas*, const nns::Font*, int, int, int, const nns::GlyphData*);

// rom: 0x020b68c8 func_020b68c8
extern "C" int func_020b68c8(const nns::CharCanvas* cc, const nns::Font* font, int x, int y, int color, unsigned short code)
{
    unsigned int index = NNS_G2dFontGetGlyphIndex(font, code);
    if (index == 0xffff)
        index = font->info->alterIndex;
    nns::GlyphData glyph;
    glyph.widths = NNS_G2dFontGetCharWidthsFromIndex(font, index);
    glyph.bitmap = (const unsigned char*)font->info->glyph + 8 + index * font->info->glyph->cellSize;
    switch (font->info->glyph->rotate) {
    case 0:
    case 7:
        x += glyph.widths->left;
        break;
    case 1:
    case 2:
        x -= font->info->glyph->cellWidth;
        y += glyph.widths->left;
        break;
    case 3:
    case 4:
        x -= glyph.widths->left + glyph.widths->glyphWidth;
        y -= font->info->glyph->cellHeight;
        break;
    case 5:
    case 6:
        y -= glyph.widths->left + font->info->glyph->cellHeight;
        break;
    }
    ((DrawGlyphFn)cc->vt->drawGlyph)(cc, font, x, y, color, &glyph);
    return glyph.widths->charWidth;
}

// 0x020b69e4: NNS_G2dTextCanvas init.
// rom: 0x020b69e4 TextCanvasInit
extern "C" void TextCanvasInit(nns::TextCanvas* tc, nns::CharCanvas* cc, nns::Font* font, int hSpace, int vSpace)
{
    tc->cc = cc;
    tc->font = font;
    tc->hSpace = hSpace;
    tc->vSpace = vSpace;
}

// rom: 0x020b69f4 TextCanvasHandleTag
extern "C" asm void TextCanvasHandleTag(void)
{
    stmfd sp!, {r4, lr}
    sub sp, sp, #8
    mov r4, r2
    cmp r1, #1
    beq _L20b6a20
    cmp r1, #2
    beq _L20b6ae4
    cmp r1, #3
    beq _L20b6b0c
    add sp, sp, #8
    ldmia sp!, {r4, pc}
_L20b6a20:
    ldr r1, [r4, #4]
    ldr r3, [r4, #0x10]
    ldr r1, [r1]
    ldrh r2, [r3]
    ldr r1, [r1, #8]
    ldr lr, [r0, #0x1c]
    ldrb r1, [r1, #1]
    add r2, r3, r2
    str r2, [r4, #0x10]
    ldrh r2, [r3]
    cmp r2, #4
    addne sp, sp, #8
    ldmnefd sp!, {r4, pc}
    ldrh r3, [r3, #2]
    mov ip, #0
    str ip, [sp, #4]
    ldr r2, [lr, #0x18]
    sub r3, r3, #1
    add r2, r2, r3, lsl #2
    str r2, [sp, #4]
    ldrb r2, [r4, #0x24]
    cmp r2, #0
    ldrne r3, [r4, #0x14]
    ldrne r2, [r4, #8]
    strneb ip, [r4, #0x24]
    addne r2, r3, r2
    strne r2, [r4, #0x14]
    ldr r3, [sp, #4]
    ldr r2, [r4, #0x18]
    ldr r3, [r3]
    add r2, r2, r1
    ldrsh ip, [r3, #2]
    ldr r3, [r4, #0x14]
    add r1, sp, #0
    sub ip, r2, ip
    add r2, sp, #4
    strh r3, [sp]
    strh ip, [sp, #2]
    bl blit
    ldr r0, [sp, #4]
    ldr r2, [r4, #0x14]
    ldr r1, [r0]
    mov r0, #1
    ldrsh r1, [r1]
    add sp, sp, #8
    add r1, r2, r1
    str r1, [r4, #0x14]
    strb r0, [r4, #0x24]
    ldmia sp!, {r4, pc}
_L20b6ae4:
    ldr r1, [r4, #0x10]
    add sp, sp, #8
    ldrh r0, [r1]
    add r0, r1, r0
    str r0, [r4, #0x10]
    ldrh r0, [r1]
    cmp r0, #4
    ldreqh r0, [r1, #2]
    streq r0, [r4, #0x1c]
    ldmia sp!, {r4, pc}
_L20b6b0c:
    ldr r3, [r4, #0x10]
    ldr r2, [r4, #0x14]
    ldrh r1, [r3]
    mov r0, #0
    add r1, r3, r1
    str r1, [r4, #0x10]
    ldrh r1, [r3, #2]
    add r1, r2, r1
    str r1, [r4, #0x14]
    strb r0, [r4, #0x24]
    add sp, sp, #8
    ldmia sp!, {r4, pc}
}

// rom: 0x020b6b3c TextCanvasDrawText
// The draw-char call passes the code as a full int (the callee narrows it), hence the cast.
typedef int (*nnsDrawCharFn)(const nns::CharCanvas*, const nns::Font*, int, int, int, int);
extern "C" void TextCanvasDrawText(nns::TextState* s, const void* end, SurfaceEx* ctx)
{
    unsigned int (*next)(const void**) = s->tc.font->nextChar;
    if (s->cursor >= end) return;
    do {
        int c = next(&s->cursor);
        if (c == 0 || c == '\n') return;
        if (c < 0x20) {
            ((void (*)(SurfaceEx*, int, nns::TextState*))TextCanvasHandleTag)(ctx, c, s);
        } else {
            if (s->spacePending) {
                s->spacePending = 0;
                s->x += s->tc.hSpace;
            }
            s->x += ((nnsDrawCharFn)func_020b68c8)(s->tc.cc, s->tc.font, s->x, s->y, s->color, c);
            s->spacePending = 1;
        }
    } while (s->cursor < end);
}

// 0x020b6bf8: the desc opens with the pane geometry (PaneDesc header) and then the box's own
// fields; `ctx` resolves the string table that textIdx indexes into.
// TextBox::TextBox: C linkage under its Itanium name (see Window::Window); a real C++ ctor would
// also emit a separate C2 body and needs the vtable symbol, which lives outside this unit.
// rom: 0x020b6bf8 _ZN4ntmv3m2d7TextBoxC1EPKNS0_11TextBoxDescEPKv
struct TextBoxKind { unsigned char k : 2; unsigned char rest : 6; };
extern "C" TextBox* _ZN4ntmv3m2d7TextBoxC1EPKNS0_11TextBoxDescEPKv(TextBox* t, const TextBoxDesc* d, const void* ctx)
{
    _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(t, d, ctx);
    *(void**)t = (void*)data_02126b48;
    t->maxWidth = 0;
    t->totalHeight = 0;
    t->s42 = 0;
    t->s44 = 0;
    t->kind = 0;
    {
        const char* tbl = *(const char**)((const char*)ctx + 8) + 0xc;
        t->text = (const unsigned short*)(tbl + ((const int*)tbl)[d->textIdx]);
    }
    t->nlines = d->nlines;
    t->color = d->color;
    t->s42 = d->fontSize;
    t->lines = (TextLine*)d->lines;
    t->s44 = d->s22;
    t->align = d->align;
    ((TextBoxKind*)&t->kind)->k = d->kind;
    t->hSpace = d->s24;
    t->lineSpacing = d->s26;
    t->s60 = d->s32;
    t->s62 = d->s34;
    t->s64 = d->s36;
    t->s66 = d->s38;
    return t;
}

namespace ntmv { namespace m2d {

// 0x020b6cc4 (vf02): measure the laid-out lines.  Without text there is nothing to measure.
// The origin is copied for the base call (Pane::calcAbsPos takes it by value); the volatile
// views keep the ROM's load/store/load/store copy order (same idiom as Pane::updatePositions).
// rom: 0x020b6cc4 ntmv::m2d::TextBox::calcAbsPos
void TextBox::calcAbsPos(void* ctx, const Point* origin)
{
    if (text == 0) return;
    Point base;
    volatile Point* copied = &base;
    const volatile Point* source = origin;
    copied->x = source->x;
    copied->y = source->y;
    ((void (*)(TextBox*, void*, const Point*))ntmv_m2d_Pane_vf02)(this, ctx, &base);
    maxWidth = 0;
    totalHeight = 0;
    for (int i = 0; i < nlines; i++) {
        maxWidth = (maxWidth < lines[i].width) ? lines[i].width : maxWidth;
        if (i > 0) totalHeight += lineSpacing;
        totalHeight += lines[i].height;
    }
}

}}

// rom: 0x20b6d74 ntmv::m2d::TextBox::draw
void ntmv::m2d::TextBox::draw(void* ctx)
{
    nns::CharCanvas cc;
    nns::TextState ts;
    int i;
    short x;
    const void* end;
    short y;
    int k;
    if (text == 0) return;
    beginText(&ts, &cc, (SurfaceEx*)ctx);
    {
        short availH = h - (s64 + s66);
        short availW = w - (s60 + s62);
        y = ay + s64 + (availH - totalHeight) * vAlign() / 2;
        x = ax + s60 + (availW - maxWidth) * hAlign() / 2;
        k = getKind();

        ts.cursor = text;
        ts.color = color;
        for (i = 0; i < nlines; i++) {
            end = (const unsigned char*)ts.cursor + lines[i].offset;
            Point pos;
            ClipRect r;
            pos.x = x;
            pos.y = y;
            r = m2d_Clip(pos, *(const Point*)&lines[i], &((SurfaceEx*)ctx)->clip);

            if ((short)(r.y1 - r.y0) > 0) {
                ts.x = x + ((k * (maxWidth - lines[i].width)) >> 1);
                ts.y = y + lines[i].x;
                ts.spacePending = 0;
                ::TextCanvasDrawText(&ts, end, (SurfaceEx*)ctx);
            }
            ts.cursor = end;
            y += (short)(lineSpacing + lines[i].height);
        }
    }
}

// 0x020b6f4c: bind the text canvas to the surface clip and the box's colour / spacing.
// rom: 0x020b6f4c _ZN4ntmv3m2d7TextBox9beginTextEPNS0_3nns9TextStateEPNS2_10CharCanvasEPNS0_9SurfaceExE
asm void ntmv::m2d::TextBox::beginText(nns::TextState* ts, nns::CharCanvas* cc, SurfaceEx* ctx)
{
 stmfd sp!, {r3, r4, r5, r6, r7, lr}
 sub sp, sp, #8
 mov r4, r3
 mov r5, r2
 mov ip, #0x10
 mov r6, r1
 mov r7, r0
 ldrsh r2, [r4, #0x14]
 ldrsh r3, [r4, #0x16]
 str ip, [sp]
 add ip, r4, #8
 ldr r1, [r4, #0x10]
 mov r0, r5
 str ip, [sp, #4]
 bl Cls_020deecc__vptr_user1
 ldrh r1, [r7, #0x2c]
 mov r0, r4
 bl _ZN4ntmv3m2d18m2d_AlphaStatePickEPKNS0_10AlphaStateEj
 mov r1, r5
 mov r2, r0
 mov r0, r6
 ldrsh r3, [r7, #0x2e]
 str r3, [sp]
 ldrsh r3, [r7, #0x30]
 bl TextCanvasInit
 add sp, sp, #8
 ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// 0x020b6fb8 / 0x020b6ff0: horizontal / vertical alignment, the low / high nibble of `align`
// (0 left/top, 1 centre, 2 right/bottom).  Two things are load-bearing, both measured against the
// ROM: the gotos to shared labels defeat mwcc's if-conversion of the early returns (each arm keeps
// its own `mov r0,#K ; bx lr`), and the nibble is bound to a second local with an explicit `& 0xff`
// (the ROM keeps that mask as its own instruction).
// rom: 0x020b6fb8 _ZN4ntmv3m2d7TextBox6hAlignEv
int ntmv::m2d::TextBox::hAlign()
{
    unsigned v = align & 0xf;
    unsigned w = v & 0xff;
    if (w == 0)
        goto r0;
    if (w == 1)
        goto r1;
    if (w == 2)
        goto r2;
r0:
    return 0;
r1:
    return 1;
r2:
    return 2;
}

// rom: 0x020b6ff0 _ZN4ntmv3m2d7TextBox6vAlignEv
int ntmv::m2d::TextBox::vAlign()
{
    int v = align >> 4;
    unsigned w = v & 0xff;
    if (w == 0)
        goto r0;
    if (w == 1)
        goto r1;
    if (w == 2)
        goto r2;
r0:
    return 0;
r1:
    return 1;
r2:
    return 2;
}

// 0x020b7028: the line-alignment factor by kind (0 = follow hAlign, 1..3 = 0/1/2).
// rom: 0x020b7028 _ZN4ntmv3m2d7TextBox7getKindEv
int ntmv::m2d::TextBox::getKind() {
    struct KindBits { unsigned char value : 2; };
    switch (((const KindBits*)&kind)->value) {
    default: case 0: return hAlign();
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    }
}

// TextBox::getTypeName() (vf00): type descriptor, ROM data; key function of the ROM vtable.
extern "C" const char* _ZN4ntmv3m2d7TextBox11getTypeNameEv(TextBox*) { return data_02126b1c; }
