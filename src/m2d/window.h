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
#include "nns_text.h"
namespace ntmv { namespace m2d {

// ---- helper rectangles ---------------------------------------------------------------------------------
// window frame thickness: horizontal pair then vertical pair. Non-trivial copy ctor (by-value = pointer).
struct Insets {
    short left, right, top, bottom;
    Insets() {}
    Insets(const Insets& o) { left = o.left; right = o.right; top = o.top; bottom = o.bottom; }
};

// Nine-slice region helpers of the Picture area (defined by M2dPane; declared here with the signatures Window calls).
// A frame is four strips laid like a pinwheel: each starts in its own corner and stops short of the next one's.
//   strip                                  screen rectangle   first texel
//   top,    from the top left corner       m2d_rgn5950        m2d_rgn5984
//   right,  from the top right corner      m2d_rgn5998        m2d_rgn59dc
//   bottom, up to the bottom right corner  m2d_rgn5ae4        m2d_rgn5b30
//   left,   down to the bottom left corner m2d_rgn5a34        m2d_rgn5a70
extern "C" void _ZN4ntmv3m2d11m2d_rgn5950EPNS0_5PointES2_PKS1_S4_PKNS0_7Insets4E(Point* a, Point* b, const Point* pos, const Point* size, const void* ins); // 0x020b5950
extern "C" void _ZN4ntmv3m2d11m2d_rgn5984EPKNS0_5PointES3_PKNS0_9FlipEntryE(BlitCoordinates* out, const Point* b, const BlitCoordinates& size, const FlipEntry* e); // 0x020b5984
extern "C" {
void m2d_rgn5998(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5998
void m2d_rgn59dc(BlitCoordinates* out, const Point* b, const BlitCoordinates& size, const FlipEntry* e);          // 0x020b59dc
void m2d_rgn5a34(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5a34
void m2d_rgn5a70(BlitCoordinates* out, const Point* b, const BlitCoordinates& size, const FlipEntry* e);          // 0x020b5a70
void m2d_rgn5ae4(Point* d1, Point* d2, const Point* p, const Point* s, const Insets* ins); // 0x020b5ae4
void m2d_rgn5b30(BlitCoordinates* out, const Point* b, const BlitCoordinates& size, const FlipEntry* e);          // 0x020b5b30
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

typedef NNSG2dCharWidths CharWidths;
typedef NNSG2dFontGlyph GlyphInfo;
typedef NNSG2dFontInformation FontInfo;
typedef NNSG2dFont Font;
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
    const Font* font;              // +4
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
void CharCanvasDrawGlyph(CharCanvas* cc, Font* font, int x, int y, unsigned short color, const GlyphData* g);  // 0x020b64fc
void CharCanvasNop1(CharCanvas* cc);                                                                // 0x020b6868
void CharCanvasNop2(CharCanvas* cc);                                                                // 0x020b686c
int TextCanvasDrawChar(CharCanvas* cc, Font* font, int x, int y, int color, unsigned short code);   // 0x020b68c8 -> advance
} // namespace nns

// ---- Window ---------------------------------------------------------------------------------------------
struct WindowPiece {               // 8 bytes: one frame texture
    detail::Texture* const* tex;   // +0  &resource.texTable[idx]
    unsigned char xf;              // +4  FlipEntry index
    WindowPiece() { tex = 0; xf = 0; }
    void release(Allocator* a);    // 0x020b5ba4 (empty)
};

// Order of a four-texture frame's pieces
enum {
    WINDOW_PIECE_TOP_LEFT,         // drawn along the top
    WINDOW_PIECE_TOP_RIGHT,        // drawn along the right
    WINDOW_PIECE_BOTTOM_LEFT,      // drawn along the left
    WINDOW_PIECE_BOTTOM_RIGHT      // drawn along the bottom
};

static inline BlitCoordinates WindowPiece_TextureSize(const WindowPiece* p) {
    detail::Texture* t = *p->tex;
    short h = t->h, w = t->w;
    BlitCoordinates s; s.v[0] = w; s.v[1] = h;
    return s;
}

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

    void allocPieces(Allocator* a, unsigned n);               // 0x020b5c58
    Insets getInsets(int n, WindowPiece* p);                  // 0x020b6430 (this unused)

    unsigned short fill;           // +30
    WindowPiece* pieces;           // +32
    unsigned char npieces;         // +36
};

extern "C" void _ZN4ntmv3m2d6Window14drawFourPiecesEPvNS0_5PointEPNS0_11WindowPieceENS0_6InsetsE(Window* self, void* ctx, Point pos, const WindowPiece* p, Insets ins);

// ---- TextBox --------------------------------------------------------------------------------------------
struct TextLine {                  // 8 bytes, line table inside the layout section
    short width;                   // +0
    short height;                  // +2
    union { short x; short textY; };   // +4  where in the line the text is drawn, from its top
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

    void beginText(nns::TextState* ts, nns::CharCanvas* cc, const AlphaState* ctx);   // 0x020b6f4c
    int hAlign();                                            // 0x020b6fb8
    int vAlign();                                            // 0x020b6ff0
    int getKind();                                           // 0x020b7028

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
    // +60..+66  space kept free inside the box
    union { short s60; short marginLeft; };
    union { short s62; short marginRight; };
    union { short s64; short marginTop; };
    union { short s66; short marginBottom; };
    unsigned char kind;       // +68  low 2 bits
};

}}
