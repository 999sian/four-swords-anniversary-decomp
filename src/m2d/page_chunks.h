// The page file (magic "NTPG", version 2.0): a header, then chunks of {tag, size, payload}. The tags are
// layout.cpp's kTag* by meaning; the comments have their bytes in the file's order.
#pragma once

enum PageChunkTag {
    kChunkNamePool    = 0x6e617031,   // "nap1": texture names
    kChunkTextPool    = 0x74787031,   // "txp1": the page's strings
    kChunkTextureList = 0x74786c31,   // "txl1"
    kChunkPage        = 0x70616731,   // "pag1"
    kChunkPane        = 0x70616e31,   // "pan1"
    kChunkPicture     = 0x70696331,   // "pic1"
    kChunkTextBox     = 0x74787431,   // "txt1"
    kChunkWindow      = 0x776e6431,   // "wnd1"
    kChunkPaneStart   = 0x70617331,   // "pas1": the last pane's children follow
    kChunkPaneEnd     = 0x70616531    // "pae1"
};

enum {
    kResourceTexture  = 0x6e747466,   // "nttf", for ResourceAccessor::find
    kPageMagic        = 0x4e545047    // "NTPG"
};

struct PageFileHeader {
    unsigned int   magic;
    unsigned short pad4;
    unsigned short version;           // major in the high byte
    unsigned int   pad8;
    unsigned short chunkOffset;
    unsigned short chunkCount;
};
struct PageChunkHeader { int tag; unsigned int size; char payload[1]; };   // size includes the header

// Payloads.
struct TextureListChunk { unsigned short count; unsigned short pad; };      // then TextureRef[count]
struct TextureRef { unsigned short nameIndex; unsigned short pad; };
struct PageChunk { short x; short height; unsigned short bgColor; unsigned short titleIndex; };
struct PaneStartChunk { unsigned short childCount; };
