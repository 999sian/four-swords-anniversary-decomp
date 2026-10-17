// Slice R7D: NNS_G2d font layer + CharCanvas tile arithmetic, 0x020c4dc8-0x020c5bec.
//
// Two layers live here.  The font layer (0x020c4dc8-0x020c50ec) is a four-word NNSG2dFont
// (info pointer + a per-encoding character splitter) over an NFTR image: a width-block chain, a
// CMAP chain, and a table of five splitter functions at 0x020df104 indexed by `info->encoding`.
// The canvas layer (0x020c5180-0x020c5bec) is the CharCanvas blitter: a tile-offset walker, a
// rect fill, and the per-format glyph blitters dispatched through the tables at 0x020df120 /
// 0x020df138.
//
// Layouts, all read off the ROM rather than assumed:
//
//   NNSG2dFont            +0 info, +4 nextChar (splitter: takes &cursor, returns a code, 0 at
//                             end of string; '\n' is 0x0a and terminates a line)
//   NNSG2dFontInformation +0 fontType, +1 linefeed (s8), +2 alterIndex, +4 defaultWidth (3 B),
//                         +7 encoding, +8 glyph, +0x0c width-block chain, +0x10 CMAP chain
//   NNSG2dCharWidths       3 B: left (s8), glyphWidth, charWidth (s8)
//
//   CMAP block           +0 firstCode, +2 lastCode, +4 mappingType, +8 next, +0x0c numCodes,
//                        +0x0e the mapping payload.  mappingType 0 adds numCodes to the code
//                        delta, 1 indexes a u16[3] stride table at +0x0c, 2 binary-searches
//                        numCodes four-byte {u16 code, u16 index} pairs.  Anything else is 0xffff.
//
//   width block          +0 first, +2 last, +4 next, +8 the CharWidths array (3 B stride).
//                        A miss returns `&info->defaultWidth`, never null.
//
//   0x020df164           16 u16 masks, 4 rows of 4, indexed [height*4 + width] by the glyph
//                        draw-func selector; 0x020df144 is a byte-pair table (shift amounts for
//                        the tile walker) and 0x020df120 / 0x020df138 are the glyph blitter
//                        dispatch tables.
#pragma once
#include "nns_text.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;


struct NNSG2dCMapInfo {
    u16 firstCode;                     // +0
    u16 lastCode;                      // +2
    u16 mappingType;                   // +4
    u16 pad2;                          // +6
    NNSG2dCMapInfo* next;              // +8
    u16 numCodes;                      // +0x0c
    // +0x0e: mapping payload
};

struct NNSG2dCharWidthsPosInfo {
    u16 firstPos;                      // +0
    u16 lastPos;                       // +2
    struct NNSG2dCharWidthsPosInfo* next;  // +4
    // +8: NNSG2dCharWidths[numPos - firstPos]
};

// The five per-encoding splitters (NFTR encodings 0..3; slot 4 is the 0xffffffff poison entry).
extern u32 (*g_NNS_G2dFontCharSplitters[])(const void** cursor);  // 0x020df104

// Glyph blitter dispatch tables.
extern void (*g_NNS_G2dGlyphDraw2D[])(void);    // 0x020df120
extern void (*g_NNS_G2dGlyphDraw1D[])(void);    // 0x020df138
extern const u8 g_NNS_G2dTileShift[32];         // 0x020df144
extern const u32 g_NNS_G2dGlyphMasks[4][4];     // 0x020df164, [height][width]

// 0x020c6c30 -- NFTR unpack, outside this band.
extern void NNSi_G2dFontUnpack(const void* src, NNSG2dFont* font);
