#ifndef FOUR_SWORDS_NNS_TEXT_H
#define FOUR_SWORDS_NNS_TEXT_H

#ifndef __cplusplus
typedef struct NNSG2dCharWidths NNSG2dCharWidths;
typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG2dFontInformation NNSG2dFontInformation;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct SDKCharCanvas SDKCharCanvas;
typedef struct NNSG2dTextCanvas NNSG2dTextCanvas;
typedef struct NNSG2dTextDir NNSG2dTextDir;
#endif

// NFTR font layouts and the shared canvas API (ROM 0x020c6a2c / 0x020c6b50).
struct NNSG2dCharWidths {
    signed char left;
    unsigned char glyphWidth;
    signed char charWidth;
};
struct NNSG2dFontGlyph {
    unsigned char cellWidth;
    unsigned char cellHeight;
    unsigned short cellSize;
    signed char baseline;
    unsigned char maxWidth;
    unsigned char bpp;
    unsigned char rotate;
};
struct NNSG2dFontInformation {
    unsigned char fontType;
    signed char linefeed;
    unsigned short alterIndex;
    NNSG2dCharWidths defaultWidth;
    unsigned char encoding;
    NNSG2dFontGlyph* glyph;
    void* widths;
    void* map;
};
struct NNSG2dFont {
    NNSG2dFontInformation* info;
    unsigned int (*nextChar)(const void** cursor);
};
struct SDKCharCanvas;
struct NNSG2dTextCanvas {
    const SDKCharCanvas* canvas;
    NNSG2dFont* font;
    int hSpace;
    int vSpace;
};
// Two signed byte components, passed by value on the stack.
struct NNSG2dTextDir {
    signed char x;
    signed char y;
};

// Where a text goes, for the two functions below. ORIGIN: which point of the text block x and y are;
// ALIGN: how the lines are placed in the block (and, vertically, the block in its rectangle).
enum {
    NNS_G2D_VERTICALORIGIN_TOP = 0x1,
    NNS_G2D_VERTICALORIGIN_MIDDLE = 0x2,
    NNS_G2D_VERTICALORIGIN_BOTTOM = 0x4,
    NNS_G2D_HORIZONTALORIGIN_LEFT = 0x8,
    NNS_G2D_HORIZONTALORIGIN_CENTER = 0x10,
    NNS_G2D_HORIZONTALORIGIN_RIGHT = 0x20,
    NNS_G2D_VERTICALALIGN_TOP = 0x40,
    NNS_G2D_VERTICALALIGN_MIDDLE = 0x80,
    NNS_G2D_VERTICALALIGN_BOTTOM = 0x100,
    NNS_G2D_HORIZONTALALIGN_LEFT = 0x200,
    NNS_G2D_HORIZONTALALIGN_CENTER = 0x400,
    NNS_G2D_HORIZONTALALIGN_RIGHT = 0x800
};
#define NNSi_G2dTextCanvasDrawText     func_020c6a2c
#define NNSi_G2dTextCanvasDrawTextRect func_020c6b50

#ifdef __cplusplus
extern "C" {
#endif
void func_020c6a2c(const NNSG2dTextCanvas* tc, int x, int y, int color, unsigned int flags,
                  const void* text, NNSG2dTextDir dir);
void func_020c6b50(const NNSG2dTextCanvas* tc, int x, int y, int width, int height,
                  int color, unsigned int flags, const void* text, NNSG2dTextDir dir);
#ifdef __cplusplus
}
#endif

#endif
