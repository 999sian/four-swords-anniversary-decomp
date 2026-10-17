#pragma once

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
struct NNSG2dTextCanvas {
    const void* canvas;
    NNSG2dFont* font;
    int hSpace;
    int vSpace;
};
// Two signed byte components, passed by value on the stack.
struct NNSG2dTextDir {
    signed char x;
    signed char y;
};

void func_020c6a2c(const NNSG2dTextCanvas* tc, int x, int y, int color, unsigned int flags,
                   const void* text, NNSG2dTextDir dir);
void func_020c6b50(const NNSG2dTextCanvas* tc, int x, int y, int width, int height,
                   int color, unsigned int flags, const void* text, NNSG2dTextDir dir);
