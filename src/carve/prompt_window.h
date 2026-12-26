#pragma once
// The window that opens over a screen with a message and, if it has any, choices below it (func_020a1a30,
// which sets one up, to func_020a22cc in g_020a0dac.cpp). func_020a1d20 returns what was picked.

struct PromptWindow {
    struct Menu {                       // reset by func_020a1838, run by func_020a18c4
        unsigned char state;
        unsigned char pad01;
        unsigned char timer;
        unsigned char count;            // +0x03  how many choices there are
        signed char   cursor;
        unsigned char pad05;
        unsigned char result;           // +0x06
        unsigned char sounds;           // +0x07  not 0: moving the cursor and picking make a sound
        unsigned int  cells[8];         // +0x08  x and y of the choices on the map
    } menu;
    // The layout, copied from the caller's
    unsigned short* map;                // +0x28
    unsigned char*  tiles;              // +0x2c  where the text goes; the frame's tiles are put before it
    unsigned char   pad30[8];
    unsigned short  baseTile;           // +0x38
    unsigned char   frame;              // +0x3a  PROMPT_FRAME_*, and the palette in the top four bits
    unsigned char   align;              // +0x3b  1: centred horizontally, 0x10: vertically
    unsigned char   width;              // +0x3c  in pixels, 0: as wide as the text
    unsigned char   pad3D;
    unsigned char   blankLineHeight;    // +0x3e  in tiles
    unsigned char   backColor;          // +0x3f  index into the palette
    unsigned char   pad40[3];
    unsigned char   maxWidth;           // +0x43  in pixels
    unsigned char   height;             // +0x44  in tiles
    unsigned char   pad45[0x17];
    unsigned int    messages;           // +0x5c  the message file

    unsigned short* choiceMap;          // +0x60
    unsigned short  message;            // +0x64
    signed char     hasSounds;          // +0x66
    unsigned char   state;              // +0x67  PROMPT_OPENING...
    unsigned char   firstChoice;        // +0x68  where the cursor starts
    unsigned char   smallTileSet;       // +0x69  the frame has only 8 tiles before the text
    unsigned char   cursorPalette;      // +0x6a
    unsigned char   pad6B;
    unsigned short  unk6C;
    unsigned short  row;                // +0x6e  map row of the top edge, if it isn't centred
    unsigned short  tilesWide;          // +0x70
    unsigned short  tilesHigh;          // +0x72
    unsigned short  scale;              // +0x74  PROMPT_FULL_SIZE once it's open
    unsigned short  scaleSpeed;         // +0x76
    unsigned int    backPixels;         // +0x78  eight pixels of backColor
};
typedef char PromptWindow_size_check[sizeof(PromptWindow) == 0x7c ? 1 : -1];

// PromptWindow::state
enum {
    PROMPT_CLOSED = 0,
    PROMPT_OPENING = 2,
    PROMPT_DRAW_TEXT = 3,
    PROMPT_CHOOSING = 4,
    PROMPT_CLOSING = 5,
    PROMPT_DONE = 6
};
enum {
    PROMPT_FRAME_SHOWN = 1,
    PROMPT_FRAME_STYLE = 0xe,           // mask
    PROMPT_FULL_SIZE = 0x1000,
    PROMPT_SCALE_SPEED = 0x200,         // open after 8 frames
    PROMPT_FRAME_GRAPHICS = 0x1b6,      // for getDataSize
    SFX_PROMPT_OPEN = 0x43
};
// The frame's tiles, in bytes from PromptWindow::tiles. One tile of backColor follows them, then the text's tiles.
enum {
    TILE_BYTES = 0x20,
    PROMPT_SMALL_FRAME_BYTES = 7 * TILE_BYTES,
    PROMPT_SMALL_TEXT_TILES = 8 * TILE_BYTES,
    PROMPT_FRAME_SOURCE = 0x300,
    PROMPT_FRAME_BYTES = 0x100,
    PROMPT_FRAME_TILES = 0x1100,
    PROMPT_BACK_TILE = 0x12e0,
    PROMPT_TEXT_TILES = 0x1300
};

// The state of the message on screen; 0 when there's none (main() and the actors wait for that)
#define gMessageState           (*(u8*)REGW(0x217d384, 0x217d364, 0x217d444))
enum { MESSAGE_PROMPT = 3 };

#define gSolidPixels            data_020de634   // by colour: eight 4-bit pixels of it
#define PromptMenu_Reset        func_020a1838
// (message, withLines, messages): the width in pixels, | lines with text << 16 | blank lines << 24
#define Msg_Measure             func_0204c2e0
