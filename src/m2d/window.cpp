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
// rom: 0x020b6f4c _ZN4ntmv3m2d7TextBox9beginTextEPNS0_3nns9TextStateEPNS2_10CharCanvasEPKNS0_10AlphaStateE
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
#include "window_fill.h"
#include "glyph_rgb5.h"

extern "C" unsigned int NNS_G2dFontGetGlyphIndex(const ntmv::m2d::nns::Font* font, unsigned int code);

extern "C" void a5_alloc(...);
extern "C" const ntmv::m2d::nns::CharWidths* NNS_G2dFontGetCharWidthsFromIndex(const ntmv::m2d::nns::Font* font, unsigned int index);
extern "C" void blit(...);

extern "C" void data_02126b00(...);
extern "C" void _ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE(...);

extern "C" void _ZN4ntmv3m2d6Window11allocPiecesEPNS0_9AllocatorEj(...);
extern "C" void data_02126b48(...);


extern "C" void _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE(...);

extern "C" void _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t(...);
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
    virtual void drawFourPieces(void* ctx, Point pos, const WindowPiece* p, const WinInsets& ins);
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
    v->fillInterior(ctx, absPosition, ins);
    switch (npieces) {
    case 1: v->drawOnePiece(ctx, absPosition, pieces, ins); break;
    case 4: v->drawFourPieces(ctx, absPosition, pieces, ins); break;
    }
}

// 0x020b5e48 (vf04): fill the interior rectangle when the layout set the "fill" bit.
// rom: 0x020b5e48 _ZN4ntmv3m2d6Window12fillInteriorEPvNS0_5PointENS0_6InsetsE
void Window::fillInterior(void* ctx, const Point pos, const Insets ins)
{
 unsigned short color=fill;
 if(color&0x8000) {
  enum Extent { EmptyExtent=0, MaximumExtent=65535 };
  Extent height=(Extent)h;
  height=(Extent)(height-ins.top-ins.bottom);
  Extent width=(Extent)w;
  width=(Extent)(width-ins.left-ins.right);
  unsigned int y=pos.y+ins.top;
  unsigned int x=pos.x+ins.left;
  WindowFillRect(&((AlphaState*)ctx)->surface,width,height,x,y,color);
 }
}

// 0x020b5ec4 (vf05): draws the frame of a window that has a single corner texture. The texture fills the strip
// from each corner along one side (top, right, bottom, left), flipped to suit that corner.
// The volatile accesses keep the original's order of loads and stores.
void Window::drawOnePiece(void* ctx, const Point pos, WindowPiece* piece, Insets insets) {
    BlitCoordinates texSize; BlitCoordinates texStart; Point stripPos; Point stripSize; Point windowPos; Point windowSize;
    const FlipEntry* flip;
    const Texture* texture = *piece->tex;
    unsigned short texHeight = texture->h;
    unsigned short texWidth = texture->w;
    ((volatile BlitCoordinates&)texSize).v[0] = texWidth;
    ((volatile BlitCoordinates&)texStart).v[0] = 0; ((volatile BlitCoordinates&)texStart).v[1] = 0;
    ((volatile Point&)stripPos).x = 0; ((volatile Point&)stripPos).y = 0;
    ((volatile Point&)stripSize).x = 0; ((volatile Point&)stripSize).y = 0;
    ((volatile BlitCoordinates&)texSize).v[1] = texHeight;

    // Top
    short unusedHeight = this->h; short unusedWidth = this->w; short unusedX = pos.x; const short& posY = pos.y;
    ((volatile Point&)windowSize).x = this->w; ((volatile Point&)windowSize).y = this->h;
    ((volatile Point&)windowPos).x = pos.x; ((volatile Point&)windowPos).y = posY;
    _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E(&stripPos, &stripSize, &windowPos, &windowSize, &insets);
    flip = m2d_GetFlipEntry(FLIP_NONE);
    _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE(&texStart, &stripSize, texSize, flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &piece->tex, texStart, flip);

    // Right
    m2d_rgn5998(&stripPos, &stripSize, &pos, paneSize(this), &insets);
    flip = m2d_GetFlipEntry(FLIP_HORIZONTAL);
    m2d_rgn59dc(&texStart, &stripSize, texSize, flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &piece->tex, texStart, flip);

    // Bottom
    m2d_rgn5ae4(&stripPos, &stripSize, &pos, paneSize(this), &insets);
    flip = m2d_GetFlipEntry(FLIP_BOTH);
    m2d_rgn5b30(&texStart, &stripSize, texSize, flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &piece->tex, texStart, flip);

    // Left
    m2d_rgn5a34(&stripPos, &stripSize, &pos, paneSize(this), &insets);
    flip = m2d_GetFlipEntry(FLIP_VERTICAL);
    m2d_rgn5a70(&texStart, &stripSize, texSize, flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &piece->tex, texStart, flip);
}

// 0x020b6158 (vf06): draws the frame of a window that has a texture for each corner. Each texture fills the strip
// from its corner along one side (top, right, bottom, left), flipped or rotated as its piece says.
// rom: 0x020b6158 _ZN4ntmv3m2d6Window14drawFourPiecesEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE
extern "C" void _ZN4ntmv3m2d6Window14drawFourPiecesEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE(
    Window* self, void* ctx, const Point pos, const WindowPiece* pieces, Insets insets)
{
    BlitCoordinates texStart; Point stripPos; Point stripSize; Point windowPos; Point windowSize; const FlipEntry* flip;
    texStart.v[1] = texStart.v[0] = 0; stripPos.y = stripPos.x = 0; stripSize.y = stripSize.x = 0;

    // Top
    windowSize.x = self->w; windowSize.y = self->h; windowPos.x = pos.x; windowPos.y = pos.y;
    _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E(&stripPos, &stripSize, &windowPos, &windowSize, &insets);
    flip = m2d_GetFlipEntry(pieces[WINDOW_PIECE_TOP_LEFT].xf);
    _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE(&texStart, &stripSize, WindowPiece_TextureSize(&pieces[WINDOW_PIECE_TOP_LEFT]), flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &pieces[WINDOW_PIECE_TOP_LEFT].tex, texStart, flip);

    // Right
    m2d_rgn5998(&stripPos, &stripSize, &pos, paneSize(self), &insets);
    flip = m2d_GetFlipEntry(pieces[WINDOW_PIECE_TOP_RIGHT].xf);
    m2d_rgn59dc(&texStart, &stripSize, WindowPiece_TextureSize(&pieces[WINDOW_PIECE_TOP_RIGHT]), flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &pieces[WINDOW_PIECE_TOP_RIGHT].tex, texStart, flip);

    // Bottom
    m2d_rgn5ae4(&stripPos, &stripSize, &pos, paneSize(self), &insets);
    flip = m2d_GetFlipEntry(pieces[WINDOW_PIECE_BOTTOM_RIGHT].xf);
    m2d_rgn5b30(&texStart, &stripSize, WindowPiece_TextureSize(&pieces[WINDOW_PIECE_BOTTOM_RIGHT]), flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &pieces[WINDOW_PIECE_BOTTOM_RIGHT].tex, texStart, flip);

    // Left
    m2d_rgn5a34(&stripPos, &stripSize, &pos, paneSize(self), &insets);
    flip = m2d_GetFlipEntry(pieces[WINDOW_PIECE_BOTTOM_LEFT].xf);
    m2d_rgn5a70(&texStart, &stripSize, WindowPiece_TextureSize(&pieces[WINDOW_PIECE_BOTTOM_LEFT]), flip);
    blitTransformed(&((AlphaState*)ctx)->surface, stripPos, stripSize, &pieces[WINDOW_PIECE_BOTTOM_LEFT].tex, texStart, flip);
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

// Draws one font glyph at (x, y) on a 16-bit canvas, clipped to the canvas's clip rectangle. Each glyph
// pixel is a coverage level: full coverage writes the text colour, partial coverage blends it with the
// pixel already there, zero leaves the canvas alone. Rows wrap at the canvas height (a power of two).
extern "C" void CharCanvasDrawGlyph(nns::CharCanvas* __restrict canvas, nns::Font* font, int x, int y, int color, const nns::GlyphData* glyph)
{
    unsigned short* pixels;
    int glyphY;
    short width, height;
    unsigned long bpp, maxAlpha;
    unsigned short textColor;
    Point pos;
    pos.x = x;
    pos.y = y;
    Point size;
    size.x = glyph->widths->glyphWidth;
    size.y = GlyphFontCellHeight(font);
    ClipRect visible = m2d_Clip(pos, size, canvas->clip);
    if (GlyphClipWidth(&visible) == 0)
        return;
    textColor = color;
    GlyphColor textRgb(textColor);
    bpp = GlyphFontBpp(font);
    maxAlpha = (1 << bpp) - 1;
    GlyphColor shades[4];   // the text colour's share of a blend, by coverage level
    shades[0] = GlyphColor(0, 0, 0);
    shades[1] = GlyphColorFraction(textRgb, 1, 3);
    shades[2] = GlyphColorFraction(textRgb, 2, 3);
    shades[3] = textRgb;
    pixels = canvas->pixels;
    width = canvas->width;
    height = canvas->height;
    for (glyphY = visible.y0; glyphY < visible.y1; glyphY++) {
        int rowOffset = width * ((short)(y + glyphY) & (height - 1));
        int glyphX = visible.x0;
        if (glyphX < visible.x1) {
            do {
                int canvasX;
                int texel = glyphY * font->info->glyph->cellWidth + glyphX;
                int alpha = maxAlpha & (glyph->bitmap[texel >> bpp] >> (bpp * (maxAlpha - (texel & maxAlpha))));
                if (alpha == maxAlpha) {
                    canvasX = x + glyphX;
                    (pixels + rowOffset)[canvasX] = textColor | GLYPH_PIXEL_OPAQUE;
                } else if (alpha > 0) {
                    canvasX = x + glyphX;
                    GlyphColor background((pixels + rowOffset)[canvasX]);
                    GlyphColor blended = GlyphColorAdd(shades[alpha], GlyphColorScale(background, maxAlpha - alpha, maxAlpha));
                    (pixels + rowOffset)[canvasX] = blended.packed() | GLYPH_PIXEL_OPAQUE;
                }
                glyphX++;
            } while (glyphX < visible.x1);
        }
    }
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
extern "C" void TextCanvasInit(nns::TextCanvas* tc, nns::CharCanvas* cc, const nns::Font* font, int hSpace, int vSpace)
{
    tc->cc = cc;
    tc->font = font;
    tc->hSpace = hSpace;
    tc->vSpace = vSpace;
}

// rom: 0x020b69f4 TextCanvasHandleTag
extern "C" void TextCanvasHandleTag(AlphaState* ctx, int code, nns::TextState* s)
{
    switch (code) {
    case 1: {
        int height = s->tc.font->info->glyph->cellHeight;
        Page* icons = ctx->page;
        const unsigned short* tag = (const unsigned short*)s->cursor;
        s->cursor = (const char*)tag + tag[0];
        if (tag[0] != 4) return;
        unsigned int index = tag[1] - 1;
        detail::Texture* const* volatile texture = 0;
        texture = icons->texTable + index;
        if (s->spacePending) {
            s->spacePending = 0;
            s->x += s->tc.hSpace;
        }
        int iconHeight = (short)(*texture)->h;
        int y = s->y + height - iconHeight;
        Point pos;
        pos.x = s->x;
        pos.y = y;
        blit(&ctx->surface, pos, (detail::Texture* const* const*)&texture);
        s->x += (short)(*texture)->w;
        s->spacePending = 1;
        break;
    }
    case 2: {
        const unsigned short* tag = (const unsigned short*)s->cursor;
        s->cursor = (const char*)tag + tag[0];
        if (tag[0] == 4) s->color = tag[1];
        break;
    }
    case 3: {
        const unsigned short* tag = (const unsigned short*)s->cursor;
        s->cursor = (const char*)tag + tag[0];
        s->x += tag[1];
        s->spacePending = 0;
        break;
    }
    }
}

// rom: 0x020b6b3c TextCanvasDrawText
// The draw-char call passes the code as a full int (the callee narrows it), hence the cast.
typedef int (*nnsDrawCharFn)(const nns::CharCanvas*, const nns::Font*, int, int, int, int);
extern "C" void TextCanvasDrawText(nns::TextState* s, const void* end, AlphaState* ctx)
{
    unsigned int (*next)(const void**) = s->tc.font->nextChar;
    if (s->cursor >= end) return;
    do {
        int c = next(&s->cursor);
        if (c == 0 || c == '\n') return;
        if (c < 0x20) {
            ::TextCanvasHandleTag(ctx, c, s);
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
// Draws the text line by line. The block of lines is placed in the box, inside its margins, by hAlign and vAlign;
// each line is then aligned within the block. Lines the surface's clip rectangle hides completely are skipped.
void ntmv::m2d::TextBox::draw(void* ctx)
{
    nns::CharCanvas canvas;
    nns::TextState state;
    int i;
    short blockX;
    const void* lineEnd;
    short lineTop;
    int lineAlign;
    if (text == 0) return;
    beginText(&state, &canvas, (const AlphaState*)ctx);
    {
        short innerHeight = h - (marginTop + marginBottom);
        short innerWidth = w - (marginLeft + marginRight);
        // The alignments are 0, 1 or 2: none, half or all of the free space goes before the text
        lineTop = absPosition.y + marginTop + (innerHeight - totalHeight) * vAlign() / 2;
        blockX = absPosition.x + marginLeft + (innerWidth - maxWidth) * hAlign() / 2;
        lineAlign = getKind();

        state.cursor = text;
        state.color = color;
        for (i = 0; i < nlines; i++) {
            lineEnd = (const unsigned char*)state.cursor + lines[i].offset;
            Point pos;
            ClipRect visible;
            pos.x = blockX;
            pos.y = lineTop;
            // A line's width and height, read as a Point
            visible = m2d_Clip(pos, *(const Point*)&lines[i], &((AlphaState*)ctx)->surface.clip);

            if ((short)(visible.y1 - visible.y0) > 0) {
                state.x = blockX + ((lineAlign * (maxWidth - lines[i].width)) >> 1);
                state.y = lineTop + lines[i].textY;
                state.spacePending = 0;
                ::TextCanvasDrawText(&state, lineEnd, (AlphaState*)ctx);
            }
            state.cursor = lineEnd;
            lineTop += (short)(lineSpacing + lines[i].height);
        }
    }
}

// 0x020b6f4c: bind the text canvas to the surface clip and the box's colour / spacing.
// rom: 0x020b6f4c _ZN4ntmv3m2d7TextBox9beginTextEPNS0_3nns9TextStateEPNS2_10CharCanvasEPKNS0_10AlphaStateE
#pragma opt_propagation off
void ntmv::m2d::TextBox::beginText(nns::TextState* ts, nns::CharCanvas* cc, const AlphaState* ctx)
{
    int w = ctx->surface.stride;
    int h = ctx->surface.height;
    unsigned short* pixels = ctx->surface.pixels;
    Cls_020deecc__vptr_user1(cc, pixels, w, h, 16, &ctx->surface.clip);
    const nns::Font* font = m2d_AlphaStatePick(ctx, (unsigned short)s44);
    ::TextCanvasInit(&ts->tc, cc, font, hSpace, lineSpacing);
}
#pragma opt_propagation reset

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
