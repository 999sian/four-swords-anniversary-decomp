#pragma once
#include "../data/list_visitor.h"
#include "../data/s5_Cursor.h"
#include "../data/s3_Kmsg.h"
#include "nns_char_canvas.h"
#include "region.h"
struct ListColour { unsigned char first, second; };
struct ListColours { ListColour entries[4]; };
struct ListItemFields {
 unsigned char prefix[4]; SDKCharCanvas canvas; unsigned char configured; unsigned char pad1d[3];
 // The fNN names are the offsets, for the functions that still use them.
 union { unsigned int f20, characterPixels; };    // address the characters are drawn at
 union { unsigned int f24, oamEntries; };         // address of the OAM entries, 0 on a BG
 union { unsigned int f28, displayKind; };        // BG number, or 4 for sprites; + 10 on the sub engine
 union { unsigned int f2c, characterTileIndex; };
 union { unsigned int f30, x; };                  // in tiles on a BG, in pixels for sprites
 union { unsigned int f34, y; };
 union { unsigned int f38, tilesWide; };
 union { unsigned int f3c, tilesHigh; };
 union { unsigned int f40, priority; };           // sprites only
 union { unsigned int f44, oamEntryBase; };       // sprites only: first OAM entry to use
 union { unsigned char f48, color256; };          // sprites only
 unsigned char pad49[3];
 union { unsigned int f4c, paletteBank; };
 union { unsigned int f50, iconOffsetX; };        // the icons inside the text
 union { unsigned int f54, iconOffsetY; };
 union { unsigned int f58, iconPriority; };
 union { short f5c, textOffsetX; };               // where the text starts in the item, in pixels
 union { short f5e, textOffsetY; };
 ListColours colours;
};

#define ListItem_Reset func_020a4e8c    // (item): clears a configured item

struct ListHead {
    virtual unsigned int vf00(unsigned int) const;
    virtual void vf01(int, Cursor*);
};
class ListWidget : public ListHead, public Visitor {
public:
    ListWidget();
    unsigned int vf00(unsigned int) const;
    void vf01(int, Cursor*);
    virtual ~ListWidget();
    void v0(const Cursor*); void v1(); void v2(int); void v3(int); void v4();
    void v5(int); void v6(); void v7(int); void v8(int); void v9(int);
    void v10(int); void v11(); void v12(); void v13(int); void v14(int);
    void v15(Cursor*); void v16(); void v17();
    unsigned char active, pad09[3];
    KmsgInterp interpreter;
    void* buffer;
    unsigned int bufferSize, slots[4];
    const ListItemFields* row;
    unsigned int tiles[2], rowOptions[8];
    MsgCmd** commands;
    int commandCount;
    unsigned char suppressed, measureOnly, pad96[2];
    int spacing, lineSpacing, passes, lineBreak, advance, maxAdvance, originX, originY, style;
};
typedef char list_widget_extent[(sizeof(ListWidget)==0xbc)?1:-1];
typedef char list_widget_interpreter[((unsigned int)&(((ListWidget*)0)->interpreter)==0x0c)?1:-1];
typedef char list_widget_row[((unsigned int)&(((ListWidget*)0)->row)==0x60)?1:-1];
typedef char list_widget_origin[((unsigned int)&(((ListWidget*)0)->originY)==0xb4)?1:-1];
