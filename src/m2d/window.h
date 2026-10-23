// ntmv::m2d Window / TextBox and the NITRO-System g2d text glue they draw with.
// Owner: DecompM2d.M2dWindow (ROM 0x020b5ba4..0x020b70e4).
//
// Window  : frame around a rectangle, 1 texture (4 rotated corners) or 4 textures (edges), optional fill.
// TextBox : pre-laid-out text (line table lives in the layout file) drawn with an NNS_G2d text canvas.
// The RTTI-less "Cls_020deecc" of the symbol tables is NNSG2dCharCanvas (vtable-in-struct at +20, plain C
// style); the code around it (0x020b64fc..0x020b6b3c) is NNS_G2dCharCanvas / NNS_G2dTextCanvas inline code.
#pragma once
#include "m2d.h"
#include "pane.h"
#include "surface.h"
namespace ntmv { namespace m2d {

// ---- Surface as it is really passed to draw(): two more members after Surface (24 bytes) --------------
struct FontSet;
struct IconSet { unsigned char pad[24]; detail::Texture* const* icons; };   // +24: icon Texture* table
class SurfaceEx : public Surface {
public:
    struct Font* const* fonts;   // +24  font by size class (see TextBox::pickFont)
    IconSet* iconSet;            // +28  inline icons ([tag 1 n] in text)
};

// ---- helper rectangles ---------------------------------------------------------------------------------
// window frame thickness: horizontal pair then vertical pair. Non-trivial copy ctor (by-value = pointer).
struct Insets {
    short left, right, top, bottom;
    Insets() {}
    Insets(const Insets& o) { left = o.left; right = o.right; top = o.top; bottom = o.bottom; }
};

// Nine-slice region helpers of the Picture area (defined by M2dPane; declared here with the signatures Window calls).
void m2d_rgn5950(Point* a, Point* b, const Point* pos, const Point* size, const Insets* ins);          // 0x020b5950
Point m2d_rgn5984(const Point* b, const Point* size, const FlipEntry* e);                 // 0x020b5984
extern "C" {
void m2d_rgn5998(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5998
Point m2d_rgn59dc(const Point* b, const Point* size, const FlipEntry* e);                 // 0x020b59dc
void m2d_rgn5a34(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5a34
Point m2d_rgn5a70(const Point* b, const Point* size, const FlipEntry* e);                 // 0x020b5a70
void m2d_rgn5ae4(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5ae4
Point m2d_rgn5b30(const Point* b, const Point* size, const FlipEntry* e);                 // 0x020b5b30
}

// Pane keeps w/h at +20/+22, which is exactly a Point; the nine-slice calls pass its address.
inline const Point* paneSize(const Pane* p) { return (const Point*)&p->w; }

// fillRect from plain coordinates (builds the two Point temporaries).
inline void m2d_fillRect(Surface* s, int x, int y, int w, int h, unsigned short color) {
    Point pos; pos.x = x; pos.y = y;
    Point size; size.x = w; size.y = h;
    s->fillRect(pos, size, color);
}

// ---- NNS g2d text ---------------------------------------------------------------------------------------
namespace nns {

struct CharWidths { signed char left; unsigned char glyphWidth; signed char charWidth; };
struct GlyphInfo {                 // NNSG2dFontGlyph
    unsigned char cellWidth;       // +0
    unsigned char cellHeight;      // +1
    unsigned short cellSize;       // +2  bytes per glyph bitmap
    signed char baseline;          // +4
    unsigned char maxWidth;        // +5
    unsigned char bpp;             // +6
    unsigned char rotate;          // +7  NNSG2dFontRotateMode 0..7
    // +8: glyph bitmaps
};
struct FontInfo {                  // NNSG2dFontInformation
    unsigned char fontType;        // +0
    unsigned char linefeed;        // +1
    unsigned short alterIndex;     // +2
    CharWidths defaultWidth;       // +4
    unsigned char encoding;        // +7
    GlyphInfo* glyph;              // +8
    void* widths;                  // +12 chain of width blocks
    void* map;                     // +16 chain of code map blocks
};
struct Font {                      // NNSG2dFont
    FontInfo* info;                // +0
    unsigned int (*nextChar)(const void** cursor);   // +4  cbCharSpliter: reads a code, advances *cursor
};
struct GlyphData { const CharWidths* widths; const unsigned char* bitmap; };

struct CharCanvas;
struct CharCanvasVTable {          // NNSiG2dCharCanvasVTable
    void (*drawGlyph)(CharCanvas* cc, Font* font, int x, int y, unsigned short color, const GlyphData* g);
    void (*clear)(CharCanvas* cc);
    void (*clearArea)(CharCanvas* cc);
};
struct CharCanvas {                // NNSG2dCharCanvas, 24 bytes
    unsigned short* pixels;        // +0
    int width;                     // +4
    int height;                    // +8
    unsigned char bpp;             // +12   16
    const ClipRect* clip;          // +16
    const CharCanvasVTable* vt;    // +20
};
struct TextCanvas {                // NNSG2dTextCanvas, 16 bytes
    CharCanvas* cc;                // +0
    Font* font;                    // +4
    int hSpace;                    // +8
    int vSpace;                    // +12
};
struct TextState {                 // TextCanvas + cursor state used by the tag / draw loop, 40 bytes
    TextCanvas tc;                 // +0
    const void* cursor;            // +16 current text position
    int x;                         // +20
    int y;                         // +24
    unsigned int color;            // +28
    int pad32;                     // +32
    unsigned char spacePending;    // +36 (loop index while drawing a TextBox line)
};

extern "C" int m2d_divmod(int a, int b);                          // 0x0200d948 quotient
unsigned int NNS_G2dFontFindGlyphIndex(Font* f, unsigned int code);      // 0x020c4ee4
const CharWidths* NNS_G2dFontGetCharWidthsFromIndex(Font* f, unsigned int idx);  // 0x020c4f2c

void CharCanvasInit(CharCanvas* cc, unsigned short* pixels, int w, int h, unsigned char bpp,
                    const CharCanvasVTable* vt, const ClipRect* clip);            // 0x020b6870
void CharCanvasInit16(CharCanvas* cc, unsigned short* pixels, int w, int h, const ClipRect* clip);  // 0x020b6898 (bpp 16)
void CharCanvasDrawGlyph(CharCanvas* cc, Font* font, int x, int y, unsigned short color, const GlyphData* g);  // 0x020b64fc
void CharCanvasNop1(CharCanvas* cc);                                                                // 0x020b6868
void CharCanvasNop2(CharCanvas* cc);                                                                // 0x020b686c
int TextCanvasDrawChar(CharCanvas* cc, Font* font, int x, int y, int color, unsigned short code);   // 0x020b68c8 -> advance
void TextCanvasInit(TextCanvas* tc, CharCanvas* cc, Font* font, int hSpace, int vSpace);            // 0x020b69e4
void TextCanvasHandleTag(SurfaceEx* ctx, int code, TextState* s);                                   // 0x020b69f4
void TextCanvasDrawText(TextState* s, const void* end, SurfaceEx* ctx);                              // 0x020b6b3c
} // namespace nns

// ---- Window ---------------------------------------------------------------------------------------------
struct WindowPiece {               // 8 bytes: one frame texture
    detail::Texture* const* tex;   // +0  &resource.texTable[idx]
    unsigned char xf;              // +4  FlipEntry index
    WindowPiece() { tex = 0; xf = 0; }
    void release(Allocator* a);    // 0x020b5ba4 (empty)
};

struct WindowDesc {                // layout-file section: PaneDesc header (x,y,w,h at +8..+14) then
    unsigned char hdr[16];         // +0
    unsigned short fill;           // +16  ARGB1555 fill colour, bit 15 = fill the interior
    unsigned char count;           // +18  1 or 4 pieces
    unsigned char pad;             // +19
    struct { unsigned short tex; unsigned char xf; unsigned char pad; } piece[4];   // +20
};

class Window : public Pane {
public:
    Window(Allocator* a, const WindowDesc* d, const void* ctx);   // 0x020b5ba8
    virtual const char* getTypeName();                        // vf00 0x020b64f0
    virtual void destroy(Allocator* a);                       // vf01 0x020b5cd4
    virtual void draw(void* ctx);                             // vf03 0x020b5d48
    virtual void fillInterior(void* ctx, Point pos, Insets ins);          // vf04 0x020b5e48
    virtual void drawOnePiece(void* ctx, Point pos, WindowPiece* p, Insets ins);   // vf05 0x020b5ec4
    virtual void drawFourPieces(void* ctx, Point pos, WindowPiece* p, Insets ins); // vf06 0x020b6158

    void allocPieces(Allocator* a, unsigned n);               // 0x020b5c58
    Insets getInsets(int n, WindowPiece* p);                  // 0x020b6430 (this unused)

    unsigned short fill;           // +30
    WindowPiece* pieces;           // +32
    unsigned char npieces;         // +36
};

// NNS_G2dCharCanvasInitForBMP16-style wrapper: a 16 bpp direct-colour canvas over a surface (0x020b6898).
extern "C" void Cls_020deecc__vptr_user1(nns::CharCanvas* cc, unsigned short* pixels, int w, int h,
                                         unsigned bpp, const ClipRect* clip);
static inline void InitCanvasBmp16(nns::CharCanvas* cc, unsigned short* pixels, int w, int h, const ClipRect* clip)
{
    Cls_020deecc__vptr_user1(cc, pixels, w, h, 16, clip);
}

// ---- TextBox --------------------------------------------------------------------------------------------
struct TextLine {                  // 8 bytes, line table inside the layout section
    short width;                   // +0
    short height;                  // +2
    short x;                       // +4  offset from box origin (before alignment)
    unsigned short offset;         // +6  byte offset of the line's text from the text start
};

struct TextBoxDesc {               // layout-file section (PaneDesc header at +0..+15)
    unsigned char hdr[16];
    unsigned short textIdx;        // +16 index into the string table
    unsigned short nlines;         // +18
    short fontSize;                // +20 -> ctx font size class
    short s22;                     // +22
    short s24, s26;                // +24 -> hSpace, +26 -> line spacing
    unsigned short color;          // +28
    unsigned char align;           // +30
    unsigned char kind;            // +31 low 2 bits
    short s32, s34, s36, s38;
    TextLine lines[1];             // +40
};

class TextBox : public Pane {
public:
    TextBox(const TextBoxDesc* d, const void* ctx);         // 0x020b6bf8
    virtual const char* getTypeName();                       // vf00 0x020b7074
    virtual void calcAbsPos(void* ctx, const Point* origin); // vf02 0x020b6cc4
    virtual void draw(void* ctx);                            // vf03 0x020b6d74

    void beginText(nns::TextState* ts, nns::CharCanvas* cc, SurfaceEx* ctx);   // 0x020b6f4c
    int hAlign();                                            // 0x020b6fb8
    int vAlign();                                            // 0x020b6ff0
    int getKind();                                           // 0x020b7028
    static nns::Font* pickFont(SurfaceEx* ctx, unsigned size);   // 0x020b70c0

    const unsigned short* text;    // +32
    short maxWidth, totalHeight;   // +36,+38  (computed by calcAbsPos)
    unsigned short color;          // +40
    short s42, s44;           // +42 (desc +20), +44 (desc +22)
    short lineSpacing, hSpace;   // +46 (between lines), +48
    short s50; 
    TextLine* lines;               // +52
    unsigned short nlines;         // +56
    unsigned char align;           // +58
    unsigned char pad59;
    short s60, s62, s64, s66;      // +60..+66  margins
    unsigned char kind;       // +68  low 2 bits
};

}}
