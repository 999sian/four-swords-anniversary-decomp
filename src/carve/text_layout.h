#pragma once
// A screen's text layout (g_020a2380.cpp): the texts a TextDisplayDescriptor lists, each drawn into a
// ListItem by one shared ListWidget. Only one layout is open at a time.
#include "../data/text_display_descriptor.h"

enum { TEXT_LAYOUT_BGS = 4, TEXT_LAYOUT_VALUES = 4 };
enum { OAM_ENTRY_SIZE = 8 };

struct OamBases { unsigned int main, sub; };

// The open layout's texts
struct TextLayoutWork {
    int              itemCount;
    struct Prov*     provider;      // supplies the texts with message ids 9000-9999, can be null
    int              language;      // -1 when no layout is open
    struct ListItem* items;
};
#define gTextLayoutWork             ((TextLayoutWork*)&g_0217d56c)

// Names for what the game's symbols only know by address.
#define TextLayout_Close            func_020a2d30
#define TextLayout_DrawItem         func_020a2f1c    // (index, item, descriptor, language)
#define gTextWidget                 g_0217d594       // the ListWidget that draws the texts
#define gMainIconOam                g_0217d650       // OamListStorage: the icons inside the texts
#define gSubIconOam                 g_0217d858
#define gOpenTextLayout             data_02124970    // the open layout's descriptor, or null
#define gOamBases                   data_02124974    // main and sub engine OAM

#define ListWidget_Open             func_020a4ff0    // (widget, bufferSize)
#define ListWidget_SetMainIcons     func_020a510c    // (widget, icon OAM list)
#define ListWidget_SetSubIcons      func_020a5114
#define ListWidget_SetScreenBase    func_020a511c    // (widget, screen base, is main engine, bg)
#define ListItem_Construct          Cls_0212497c__ct

// One text of a layout: TextDisplayDescriptor::displayRecords, 52 bytes each. The files in src/data
// describe the same record for BG texts (NameEntryDisplayRecord) and sprites (ProviderObjTextDisplayRecord).
struct TextLayoutRecord {
    int   textId;               // message, or a provider's text (TextLayout_IsProviderText)
    int   displayKind;          // BG number, or TEXT_KIND_OBJ; + TEXT_KIND_SUB on the sub engine
    int   characterPixels;      // where to draw the characters, 0 = in VRAM at characterTileIndex
    int   characterTileIndex;
    int   x, y;                 // in tiles on a BG, in pixels for sprites
    int   tilesWide, tilesHigh;
    int   paletteBank;
    short textOffsetX, textOffsetY;     // pixels
    union {
        struct { int iconOffsetX, iconOffsetY, iconPriority; } bg;
        struct { int priority, oamEntryBase, color256; } obj;
    };
};
enum { TEXT_KIND_OBJ = 4, TEXT_KIND_SUB = 10 };

#define TextLayout_IsProviderText   func_020a3134    // is it 9000-9999?
#define ListItem_ConfigureObj       func_020a4cc4    // ListItem_Configure for sprites
#define ListItem_SetIconOffset      func_020a4f30    // (item, x, y)
#define ListItem_SetIconPriority    func_020a4f3c
#define ListWidget_DrawText         func_020a51c8    // (widget, item, text)
#define ListWidget_DrawMessage      func_020a5138    // (widget, item, message id, language)

#define IconOam_SetEntries          func_020a48e4    // (list, first OAM entry, count)
#define IconOam_SetStyles           func_020a4904    // (list, TextDisplayIconStyle[41])
#define IconOam_HideAll             func_020a4928
