#ifndef FOUR_SWORDS_NNS_CHAR_CANVAS_H
#define FOUR_SWORDS_NNS_CHAR_CANVAS_H

struct NNSG2dFont;
struct NNSG2dCharWidths;
struct SDKCharCanvas;

struct SDKGlyphImage {
    const NNSG2dCharWidths* widths;
    const unsigned char* image;
};

struct SDKCharCanvasFunctions {
    void (*drawGlyph)(const SDKCharCanvas*, const NNSG2dFont*, int, int, int, const SDKGlyphImage*);
    void (*clear)(const SDKCharCanvas*, unsigned int);
    void (*clearArea)(const SDKCharCanvas*, unsigned int, int, int, int, int);
};

struct SDKCharCanvas {
    unsigned char* vram;
    unsigned int width, height;
    unsigned char format, reserved[3];
    unsigned int size;
    const SDKCharCanvasFunctions* funcs;
};

// NitroSystem: a canvas over the characters of a BG. (canvas, characters, tiles wide, tiles high, bits per pixel)
#define NNS_G2dCharCanvasInitForBG a5_20c5f1c

extern "C" {
int a5_20c5e00(const SDKCharCanvas*, NNSG2dFont*, int, int, int, unsigned int);
void a5_20c5f1c(SDKCharCanvas*, void*, unsigned int, unsigned int, unsigned int);
void NNS_G2dCharCanvasInitForOBJ1D(SDKCharCanvas*, void*, int, int, unsigned int);
void func_020c5fcc(SDKCharCanvas*, void*, unsigned int, unsigned int, unsigned int);
}

#endif
