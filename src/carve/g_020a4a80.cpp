#pragma RTTI off
#include "../regions/s15_list.h"

struct OamEntry {
 unsigned int first;
 union { unsigned int second; struct { unsigned int lower:10, priority:2, palette:4, upper:16; } bits; };
};
struct WidgetMessageInput { unsigned char pad00[0x30]; void* messages; unsigned char pad34[12]; unsigned int messageBytes; };
struct WidgetSelectionState { unsigned char prefix[4]; unsigned char index; };
extern "C" WidgetSelectionState g_02171df8;
// Carved unit 0x020a4a80..0x020a5f14: list/row widget helpers and Cls_021249a4 vf00..vf04.
// Virtual methods use the shared native ListWidget model; helper ABI entries retain C linkage.
#include "region.h"
#include "r2_ent.h"
#include "bg_control.h"
#include "obj_control.h"

typedef char oam_entry_size[(sizeof(OamEntry) == 8) ? 1 : -1];
typedef char oam_second_offset[((unsigned int)&(((OamEntry*)0)->second) == 4) ? 1 : -1];

// Typed ABI views for the message-buffer lifecycle and 104-byte list-item records.
typedef char widget_pointer_width[(sizeof(void*) == 4) ? 1 : -1];
typedef char char_canvas_size[(sizeof(SDKCharCanvas) == 0x18) ? 1 : -1];
typedef char char_canvas_funcs_offset[((unsigned int)&(((SDKCharCanvas*)0)->funcs) == 0x14) ? 1 : -1];
typedef char list_item_size[(sizeof(ListItemFields) == 0x68) ? 1 : -1];
typedef char check_ListItemFields_canvas[((unsigned int)&(((ListItemFields*)0)->canvas) == 4) ? 1 : -1];
typedef char check_ListItemFields_configured[((unsigned int)&(((ListItemFields*)0)->configured) == 0x1c) ? 1 : -1];
typedef char check_ListItemFields_f28[((unsigned int)&(((ListItemFields*)0)->f28) == 0x28) ? 1 : -1];
typedef char check_ListItemFields_f48[((unsigned int)&(((ListItemFields*)0)->f48) == 0x48) ? 1 : -1];
typedef char check_ListItemFields_origin[((unsigned int)&(((ListItemFields*)0)->f5c) == 0x5c) ? 1 : -1];
typedef char check_ListItemFields_colours[((unsigned int)&(((ListItemFields*)0)->colours) == 0x60) ? 1 : -1];
typedef char check_ListWidget_active[((unsigned int)&(((ListWidget*)0)->active) == 0x8) ? 1 : -1];
typedef char check_ListWidget_interpreter[((unsigned int)&(((ListWidget*)0)->interpreter) == 0xc) ? 1 : -1];
typedef char check_ListWidget_buffer[((unsigned int)&(((ListWidget*)0)->buffer) == 0x48) ? 1 : -1];
typedef char check_ListWidget_bufferSize[((unsigned int)&(((ListWidget*)0)->bufferSize) == 0x4c) ? 1 : -1];
typedef char check_ListWidget_slots[((unsigned int)&(((ListWidget*)0)->slots) == 0x50) ? 1 : -1];
typedef char check_ListWidget_rowOptions[((unsigned int)&(((ListWidget*)0)->rowOptions) == 0x6c) ? 1 : -1];
typedef char check_ListWidget_commands[((unsigned int)&(((ListWidget*)0)->commands) == 0x8c) ? 1 : -1];
typedef char check_ListWidget_suppressed[((unsigned int)&(((ListWidget*)0)->suppressed) == 0x94) ? 1 : -1];
typedef char check_ListWidget_advance[((unsigned int)&(((ListWidget*)0)->advance) == 0xa8) ? 1 : -1];
typedef char check_WidgetMessageInput_messages[((unsigned int)&(((WidgetMessageInput*)0)->messages) == 0x30) ? 1 : -1];
typedef char check_WidgetMessageInput_messageBytes[((unsigned int)&(((WidgetMessageInput*)0)->messageBytes) == 0x40) ? 1 : -1];



extern "C" void Cls_0212497c__ct(void* self);
extern "C" int ListItem_Configure(ListItemFields*, void*, int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, const ListColour*);
extern "C" int func_020a4cc4(ListItemFields*, void*, void*, int, u32, u32, u32, u32, u32, u32, u32, int, u32, const ListColour*);
extern "C" void func_020a4e8c(ListItemFields*);
extern "C" void func_020a4f30(void* self, unsigned int first, unsigned int second);
extern "C" void func_020a4f3c(void* self, unsigned int value);
extern "C" int func_020a4ff0(ListWidget*, unsigned int);
extern "C" void func_020a507c(void* self);
extern "C" void func_020a510c(void* self, unsigned int value);
extern "C" void func_020a5114(void* self, unsigned int value);
extern "C" int List_FillFromItems(u8*, const void*, MsgCmd**, int);
extern "C" int func_020a5340(const ListWidget* self);
extern "C" MsgCmd* func_020a5354(const ListWidget* self, int index);
extern "C" void func_020a536c(void* self);
extern "C" void func_020a5384(u8*);
extern "C" void func_020a5410(u8*, int);
extern "C" int func_020a54bc(ListWidget*, const Cursor*);
extern "C" int func_020a5570(ListWidget* self, int index);
extern "C" int func_020a55d0(u8*, const ListItemFields*);
extern "C" int func_020a5740(void*, const ListItemFields*);
extern "C" int func_020a58ac(u8*, const ListItemFields*);
extern "C" void func_020a58b4(u8*, unsigned int);
extern "C" u32 func_020a58d0(int main);
extern "C" char* func_020a590c(u8*, int, int, int, int, int);
extern "C" char* func_020a59ac(u8*, int, int);
extern "C" u32 func_020a5a44(int, int);
extern "C" int func_020a5a58(int, int);

extern "C" char data_02124984[];
extern "C" char data_020de6f8[];
extern "C" char data_020de6fc[];
extern "C" char g_stageSlots[];
extern "C" char Slot50_table[];
extern "C" char* func_020133a8(void);
extern "C" char* func_020133fc(void);
extern "C" char* func_02013450(void);
extern "C" char* func_020134e0(void);
extern "C" char* func_020133dc(void);
extern "C" char* func_02013430(void);
extern "C" char* func_020134a0(void);
extern "C" char* func_02013538(void);
extern "C" char* func_02013110(void);
extern "C" char* func_02013164(void);
extern "C" char* func_020131b8(void);
extern "C" char* func_020132b0(void);
extern "C" char* func_02013144(void);
extern "C" char* func_02013198(void);
extern "C" char* func_0201323c(void);
extern "C" char* func_02013334(void);
extern "C" void func_020c6008(u16* dst, s32 w, s32 h, s32 x, s32 y, s32 scrW, s32 chr, u32 pal);
extern "C" void func_020c60b8(u8* dst, s32 w, s32 h, s32 stride, s32 chr);
extern "C" void func_020c6198(u16* dst, s32 w, s32 h, s32 stride, s32 chr, u32 pal);
extern "C" int func_020c6250(OamEntry*, int, int, int, int, int, int, int);
extern "C" int func_020c6550(OamEntry*, int, int, int, int, int, int);
extern "C" int func_020a49c4(u32, int, int, int, u32);
extern "C" int func_020922d0(void*);
extern "C" void* _Z15Main_AllocAlignji(unsigned int, int);
extern "C" void _Z9Main_FreePv(...);
extern "C" void MI_CpuFill8(...);
extern "C" void* GetGlobalContext(void);
extern "C" void* GetWirelessSession(void);
extern "C" int Game_MgrCheck(void*);
extern "C" int _Z11Game_IsBusyv(void);
extern "C" int _Z16getUtf16Encodingv(void);
extern "C" unsigned int wcslen(const unsigned short*);
extern "C" void* _ZN11GameContext7getFontEv(void*);
extern "C" int _ZN6Cursor4nextEPi(Cursor*, int*);
extern "C" u16 NNS_G2dFontGetGlyphIndex(void*, u16);
extern "C" signed char* NNS_G2dFontGetCharWidthsFromIndex(void*, u16);
extern "C" int _ZN10KmsgInterp4openEPvjS0_j(void*, void*, unsigned int, void*, unsigned int);
extern "C" void _ZN10KmsgInterp5clearEv(...);
extern "C" void* _ZN10KmsgInterpD1Ev(void* self);
extern "C" void _ZdaPv(void* self);

// rom: 0x020a4a80 func_020a4a80
// R2a_FirstFreeBit.
// First clear bit of the 128-bit table at +0x1f8, -1 when every bit is set.  Two ROM-shape facts are
// load-bearing: bits[i] is read twice (compared with a hoisted -1, then re-read for the `~`), and the
// count is the literal `32 - clz(~t & (t - 1))` of t = ~bits[i] (trailing zeros of t).  One local read
// with `v & (t - 1)` compiles to 68 bytes, not the ROM's 88.
extern "C" s32 func_020a4a80(R2Owner* o)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (o->r2a_bits[i] != 0xFFFFFFFF) {
            u32 t = ~o->r2a_bits[i];
            return 32 - r2_clz(~t & (t - 1)) + i * 32;
        }
    }
    return -1;
}

// rom: 0x020a4ad8 Cls_0212497c__ct
extern "C" void Cls_0212497c__ct(void* self)
{
    *(void**)self = data_02124984;
    ((unsigned char*)self)[0x1c] = 0;
}

// Sets up `self` to draw text into the characters of background `layer` (0-3) of the main or sub screen:
// at `characterPixels`, or if that is null at character `characterTileIndex` of the layer. Position and size
// are in tiles. ListItem_ConfigureObj does the same for sprites. Always returns 1.
extern "C" int ListItem_Configure(ListItemFields* self, void* characterPixels, int isMain, unsigned int layer, unsigned int characterTileIndex, unsigned int x, unsigned int y, unsigned int tilesWide, unsigned int tilesHigh, unsigned int paletteBank, const ListColour* colours)
{
    char* characters = 0;
    int color256;
    ListItem_Reset(self);
    self->displayKind = layer;
    if (!isMain) self->displayKind = layer + BG_SUB_SCREEN;
    switch (self->displayKind) {
    case 0: characters = G2_GetBG0CharPtr(); color256 = (REG_BG0CNT & BG_COLOR_256) != 0; break;
    case 1: characters = G2_GetBG1CharPtr(); color256 = (REG_BG1CNT & BG_COLOR_256) != 0; break;
    case 2: characters = G2_GetBG2CharPtr(); color256 = (REG_BG2CNT & BG_COLOR_256) != 0; break;
    case 3: characters = G2_GetBG3CharPtr(); color256 = (REG_BG3CNT & BG_COLOR_256) != 0; break;
    case BG_SUB_SCREEN + 0: characters = G2S_GetBG0CharPtr(); color256 = (REG_SUB_BG0CNT & BG_COLOR_256) != 0; break;
    case BG_SUB_SCREEN + 1: characters = G2S_GetBG1CharPtr(); color256 = (REG_SUB_BG1CNT & BG_COLOR_256) != 0; break;
    case BG_SUB_SCREEN + 2: characters = G2S_GetBG2CharPtr(); color256 = (REG_SUB_BG2CNT & BG_COLOR_256) != 0; break;
    case BG_SUB_SCREEN + 3: characters = G2S_GetBG3CharPtr(); color256 = (REG_SUB_BG3CNT & BG_COLOR_256) != 0; break;
    default: break;
    }
    characters += characterTileIndex * (color256 ? 64 : 32);
    if (characterPixels) characters = (char*)characterPixels;
    NNS_G2dCharCanvasInitForBG(&self->canvas, characters, tilesWide, tilesHigh, color256 ? 8 : 4);
    self->characterPixels = (unsigned int)characters;
    self->oamEntries = 0;
    self->characterTileIndex = characterTileIndex;
    self->x = x;
    self->y = y;
    self->tilesWide = tilesWide;
    self->tilesHigh = tilesHigh;
    self->priority = 0;
    self->oamEntryBase = 0;
    self->color256 = 0;
    self->paletteBank = paletteBank;
    self->colours = *(const ListColours*)colours;
    self->iconOffsetX = 0;
    self->iconOffsetY = 0;
    self->iconPriority = 0;
    self->configured = 1;
    return 1;
}
// ListItem_ConfigureObj: sets up `self` to draw text into the characters of sprites on the main or sub screen:
// at `characterPixels`, or if that is null at character `characterTileIndex` of the screen's sprite VRAM. The
// sprites go to `oamEntries`, or straight to the screen's OAM if that is null. The position is in pixels, the
// size in tiles. ListItem_Configure does the same for backgrounds. Always returns 1.
// rom: 0x20a4cc4 func_020a4cc4
extern "C" int func_020a4cc4(ListItemFields* self, void* characterPixels, void* oamEntries, int isMain, u32 characterTileIndex, u32 x, u32 y, u32 tilesWide, u32 tilesHigh, u32 priority, u32 oamEntryBase, int color256, u32 paletteBank, const ListColour* colours)
{
    char* objVram;
    int mapping;
    u32 characterBytes;
    char* characters;
    ListItem_Reset(self);
    self->displayKind = isMain ? DISPLAY_KIND_OBJ : BG_SUB_SCREEN + DISPLAY_KIND_OBJ;
    if (isMain) {
        mapping = REG_DISPCNT & OBJ_MAPPING_MASK;
        objVram = (char*)OBJ_VRAM_MAIN;
    } else {
        mapping = REG_DISPCNT_SUB & OBJ_MAPPING_MASK;
        objVram = (char*)OBJ_VRAM_SUB;
    }
    switch (mapping) {
    case OBJ_MAPPING_2D: characterBytes = 32; break;
    case OBJ_MAPPING_1D_32K: characterBytes = 32; break;
    case OBJ_MAPPING_1D_64K: characterBytes = 64; break;
    case OBJ_MAPPING_1D_128K: characterBytes = 128; break;
    case OBJ_MAPPING_1D_256K: characterBytes = 256; break;
    }
    if (color256) characterBytes <<= 1;
    characters = objVram + characterTileIndex * characterBytes;
    if (characterPixels) characters = (char*)characterPixels;
    if (mapping != OBJ_MAPPING_2D) NNS_G2dCharCanvasInitForOBJ1D(&self->canvas, characters, tilesWide, tilesHigh, color256 ? 8 : 4);
    else NNS_G2dCharCanvasInitForOBJ2DRect(&self->canvas, characters, tilesWide, tilesHigh, color256 ? 8 : 4);
    if (oamEntries == 0) {
        oamEntries = (void*)(isMain ? OAM_MAIN : OAM_SUB);
    }
    self->characterPixels = (u32)characters;
    self->oamEntries = (u32)oamEntries;
    self->characterTileIndex = characterTileIndex;
    self->x = x;
    self->y = y;
    self->tilesWide = tilesWide;
    self->tilesHigh = tilesHigh;
    self->priority = priority;
    self->oamEntryBase = oamEntryBase;
    self->color256 = color256;
    self->paletteBank = paletteBank;
    self->colours = *(const ListColours*)colours;
    self->iconOffsetX = x;
    self->iconOffsetY = y;
    self->iconPriority = priority;
    self->configured = 1;
    return 1;
}

// rom: 0x020a4e8c func_020a4e8c
extern "C" void func_020a4e8c(ListItemFields* self)
{
    if (!self->configured) return;
    self->f20=0; self->f24=0; self->f28=0; self->f2c=0; self->f30=0;
    self->f34=0; self->f38=0; self->f3c=0; self->f40=0; self->f44=0;
    self->f48=0; self->f4c=0; self->f50=0; self->f54=0; self->f58=0;
    self->configured=0;
}

extern "C" s32 func_020c61f4(s32, s32);
extern "C" void func_02019dd4(void);
// rom: 0x020a4ee0 func_020a4ee0
extern "C" s32 func_020a4ee0(u8* self) {
    if (*(s32*)(self + 0x28) % 10 == 4) return func_020c61f4(*(s32*)(self + 0x38), *(s32*)(self + 0x3c));
    func_02019dd4();
    return 0;
}

// rom: 0x020a4f30 func_020a4f30
extern "C" void func_020a4f30(void* self, unsigned int first, unsigned int second)
{ *(unsigned int*)((char*)self + 80) = first; *(unsigned int*)((char*)self + 84) = second; }

// rom: 0x020a4f3c func_020a4f3c
extern "C" void func_020a4f3c(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 88) = value; }

// Preserve the matched C implementations of the three lifetime ABI entries.
// Native out-of-line definitions also emit C2 and D2 copies absent from the ROM.
extern "C" void* _ZTV10ListWidget[];
extern "C" void _ZN10KmsgInterpC2Ev(void*);
// rom: 0x020a4f44 ListWidget constructor entry
extern "C" ListWidget* _ZN10ListWidgetC1Ev(ListWidget* self)
{
    *(void**)self = _ZTV10ListWidget + 2;
    *(void**)((char*)self + 4) = _ZTV10ListWidget + 26;
    _ZN10KmsgInterpC2Ev(&self->interpreter);
    self->buffer = 0;
    self->active = 0;
    return self;
}
// rom: 0x020a4f80 ListWidget complete destructor entry
extern "C" ListWidget* _ZN10ListWidgetD1Ev(ListWidget* self)
{
    *(void**)self = _ZTV10ListWidget + 2;
    *(void**)((char*)self + 4) = _ZTV10ListWidget + 26;
    func_020a507c(self);
    _ZN10KmsgInterpD1Ev(&self->interpreter);
    return self;
}
// rom: 0x020a4fb4 ListWidget deleting destructor entry
extern "C" ListWidget* _ZN10ListWidgetD0Ev(ListWidget* self)
{
    *(void**)self = _ZTV10ListWidget + 2;
    *(void**)((char*)self + 4) = _ZTV10ListWidget + 26;
    func_020a507c(self);
    _ZN10KmsgInterpD1Ev(&self->interpreter);
    _ZdaPv(self);
    return self;
}

// rom: 0x20a4ff0 func_020a4ff0
extern "C" int func_020a4ff0(ListWidget* self, unsigned int bytes)
{
    func_020a507c(self);
    bytes &= ~31u;
    if (bytes < 32) return 0;
    self->buffer = _Z15Main_AllocAlignji(bytes, 32);
    if (!self->buffer) {
        func_020a507c(self);
        return 0;
    }
    self->bufferSize = bytes;
    WidgetMessageInput* input = (WidgetMessageInput*)GetGlobalContext();
    if (_ZN10KmsgInterp4openEPvjS0_j(&self->interpreter, input->messages, input->messageBytes, self->buffer, self->bufferSize)) {
        self->active = 1;
        return 1;
    }
    func_020a507c(self);
    return 0;
}
// rom: 0x20a507c func_020a507c
extern "C" void func_020a507c(void* opaque)
{
    ListWidget* self = (ListWidget*)opaque;
    _ZN10KmsgInterp5clearEv(&self->interpreter);
    if (self->buffer) {
        _Z9Main_FreePv(self->buffer);
        self->buffer = 0;
    }
    self->bufferSize = 0;
    MI_CpuFill8(self->slots, 0, 16);
    MI_CpuFill8(self->rowOptions, 0, 32);
    self->row = 0;
    self->tiles[0] = 0;
    self->tiles[1] = 0;
    self->spacing = 0;
    self->lineSpacing = 0;
    self->commands = 0;
    self->commandCount = 0;
    self->suppressed = 0;
    self->measureOnly = 0;
    self->passes = 0;
    self->advance = 0;
    self->maxAdvance = 0;
    func_020a536c(self);
    self->active = 0;
}

// rom: 0x020a510c func_020a510c
extern "C" void func_020a510c(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 100) = value; }

// rom: 0x020a5114 func_020a5114
extern "C" void func_020a5114(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 104) = value; }

// rom: 0x020a511c func_020a511c
extern "C" void func_020a511c(u8* self, u32 value, int primary, int index) {
    ((u32*)(self + 0x6c))[index + (primary ? 0 : 4)] = value;
}
extern "C" int _ZN10KmsgInterp3runEjiP6MsgCtx(void*, u32, int, void*);
extern "C" int func_020a5220(u8*, const void*);
// rom: 0x020a5138 func_020a5138
extern "C" int func_020a5138(u8* self, const void* row, u32 key, int lang) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (_ZN10KmsgInterp3runEjiP6MsgCtx(self + 0xc, key, lang, self)) result = func_020a5220(self, row);
    return result;
}
extern "C" int buildFromWstr(void*, const u16*);
extern "C" int buildFromText(void*, const void*);
// rom: 0x020a5184 List_SetRowText
extern "C" int List_SetRowText(u8* self, const void* row, const u16* text) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (buildFromWstr(self + 0xc, text)) result = func_020a5220(self, row);
    return result;
}
// rom: 0x020a51c8 func_020a51c8
extern "C" int func_020a51c8(u8* self, const void* row, const void* text) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (buildFromText(self + 0xc, text)) result = func_020a5220(self, row);
    return result;
}

// rom: 0x020a520c List_FillFromItems
extern "C" int List_FillFromItems(u8* self, const void* row, MsgCmd** commands, int count)
{
    *(MsgCmd***)(self + 0x8c) = commands;
    *(int*)(self + 0x90) = count;
    return func_020a5220(self, row);
}

#pragma opt_propagation off
// rom: 0x20a5220 func_020a5220
extern "C" int func_020a5220(u8* arg, const void* rowArg)
{
    ListWidget* self = (ListWidget*)arg;
    const ListItemFields* row = (const ListItemFields*)rowArg;
    long last = -1;
    long count;
    long i;
    self->row = row;
    func_020a58b4((u8*)self, 0);
    func_020a5384((u8*)self);
    count = func_020a5340(self);
    func_020a536c(self);
    int ox = row->f5c;
    int oy = row->f5e;
    self->originX = ox;
    self->originY = oy;
    self->maxAdvance = 0;
    for (i = 0; i < count; i++) {
        MsgCmd* cmd;
        if (last != self->lineBreak) {
            last = self->lineBreak;
            func_020a5410((u8*)self, i);
        }
        cmd = func_020a5354(self, i);
        cmd->exec(static_cast<Visitor*>(self), 0);
    }
    const ListItemFields* noRow = 0;
    int mode = row->f28;
    self->row = noRow;
    switch (mode) {
    case 4: case 14: return func_020a5740(self, row);
    case 5: case 15: return func_020a58ac((u8*)self, row);
    default: return func_020a55d0((u8*)self, row);
    }
}
#pragma opt_propagation reset

#pragma opt_propagation reset

// rom: 0x020a5340 func_020a5340
extern "C" int func_020a5340(const ListWidget* self)
{
    if (self->commands) return self->commandCount;
    return self->interpreter.cmdCount;
}

// rom: 0x020a5354 func_020a5354
extern "C" MsgCmd* func_020a5354(const ListWidget* self, int index)
{
    if (self->commands) return self->commands[index];
    return self->interpreter.cmds[index];
}

// rom: 0x020a536c func_020a536c
extern "C" void func_020a536c(void* self)
{ *(unsigned int*)((char*)self + 164) = 0; *(unsigned int*)((char*)self + 180) = 0; *(unsigned int*)((char*)self + 176) = 0; *(unsigned int*)((char*)self + 184) = 0; }

// rom: 0x20a5384 func_020a5384
extern "C" void func_020a5384(u8* self)
{
    int count = func_020a5340((const ListWidget*)self);
    int i;
    func_020a536c(self);
    *(int*)(self + 0xa0) = 0;
    *(int*)(self + 0xa8) = 0;
    *(int*)(self + 0xac) = 0;
    self[0x94] = 1;
    self[0x95] = 0;
    for (i = 0; i < count; i++) {
        MsgCmd* cmd = func_020a5354((const ListWidget*)self, i);
        cmd->exec(static_cast<Visitor*>((ListWidget*)self), 0);
    }
    *(int*)(self + 0xa0) += 1;
    self[0x94] = 0;
}

// rom: 0x20a5410 func_020a5410
extern "C" void func_020a5410(u8* self, int start)
{
    int count = func_020a5340((const ListWidget*)self);
    *(int*)(self + 0xa8) = *(int*)(self + 0xb0);
    self[0x94] = 0;
    self[0x95] = 1;
    for (; start < count; start++) {
        MsgCmd* cmd = func_020a5354((const ListWidget*)self, start);
        cmd->exec(static_cast<Visitor*>((ListWidget*)self), 0);
        if (self[0x95] == 0) break;
    }
    if ((*(int*)(self + 0xa8) -= *(int*)(self + 0x98)) < 0) *(int*)(self + 0xa8) = 0;
    if (*(int*)(self + 0xac) < *(int*)(self + 0xa8)) *(int*)(self + 0xac) = *(int*)(self + 0xa8);
    self[0x95] = 0;
}

// rom: 0x20a54bc func_020a54bc
extern "C" int func_020a54bc(ListWidget* self, const Cursor* input)
{
    void* font = _ZN11GameContext7getFontEv(GetGlobalContext());
    Cursor cursor = {input->enc, input->ptr, input->len};
    int width = 0;
    int code;
    for (code = cursor.next(0); code; code = cursor.next(0)) {
        u16 glyph = NNS_G2dFontGetGlyphIndex(font, (u16)code);
        if (glyph == 0xffff) glyph = (*(u16**)font)[1];
        width += NNS_G2dFontGetCharWidthsFromIndex(font, glyph)[2];
        width += self->spacing;
    }
    return width;
}

// rom: 0x20a5570 func_020a5570
// Draw entry `index` of the OAM list selected by the row's layer (tiles[layer / 5]) at the row
// origin plus the list origin; -1 when that list is not set.
extern "C" int func_020a5570(ListWidget* self, int index)
{
    const ListItemFields* row = self->row;
    u32 list = self->tiles[(int)row->f28 / 5];
    if (list != 0)
        return func_020a49c4(list, index, row->f50 + self->originX, row->f54 + self->originY, row->f58);
    return -1;
}

// rom: 0x20a55d0 func_020a55d0
extern "C" int func_020a55d0(u8* self, const ListItemFields* __restrict item)
{
    int value = item->f28;
    int main = value < 10;
    int x = item->f30;
    int y = item->f34;
    int layer = value % 10;
    int screen = func_020a58d0(main);
    int kind = func_020a5a44(layer, screen);
    const int width = func_020a5a58(main, layer);
    char* base = func_020a59ac(self, main, layer);
    char* dst = func_020a590c(self, main, layer, screen, x, y);
    if (kind == 0) {
        const s32 stride = width / 8;
        u32 pal = item->f4c;
        func_020c6008((u16*)base, item->f38, item->f3c, item->f30, item->f34, stride, item->f2c, pal);
        return 1;
    }
    if (kind == 1) {
        const s32 stride = width / 8;
        s32 chr = item->f2c;
        func_020c60b8((u8*)dst, item->f38, item->f3c, stride, chr);
        return 1;
    }
    if (kind == 2) {
        const s32 stride = width / 8;
        u32 pal = item->f4c;
        func_020c6198((u16*)dst, item->f38, item->f3c, stride, item->f2c, pal);
        return 1;
    }
    func_02019dd4();
    return 0;
}
// rom: 0x20a5740 func_020a5740
// Build OBJ entries with the selected mapping boundary, then set palette and priority.
extern "C" int func_020a5740(void* unused, const ListItemFields* config)
{
    OamEntry* entries = (OamEntry*)config->f24;
    int mapping;
    if ((int)config->f28 < 10)
        mapping = *(volatile unsigned int*)0x04000000 & 0x300010;
    else
        mapping = *(volatile unsigned int*)0x04001000 & 0x300010;
    int wide = 0;
    if (config->f48) wide = 1;
    int count;
    if (mapping == 0) {
        count = func_020c6550(entries + config->f44, config->f38, config->f3c, config->f30, config->f34, wide, config->f2c);
    } else {
        int boundary;
        switch (mapping) {
        case 0x10: boundary = 0; break;
        case 0x100010: boundary = 1; break;
        case 0x200010: boundary = 2; break;
        case 0x300010: boundary = 3; break;
        default: boundary = 0; break;
        }
        count = func_020c6250(entries + config->f44, config->f38, config->f3c, config->f30, config->f34, wide, config->f2c, boundary);
    }
    for (int i = 0; i < count; ++i) {
        entries[config->f44 + i].bits.palette = config->f4c;
        entries[config->f44 + i].bits.priority = config->f40;
    }
    return 1;
}

// rom: 0x020a58ac func_020a58ac
extern "C" int func_020a58ac(u8*, const ListItemFields*)
{ return 0; }

// rom: 0x020a58b4 func_020a58b4
extern "C" void func_020a58b4(u8* self, unsigned int arg)
{
    const ListItemFields* row = ((const ListWidget*)self)->row;
    row->canvas.funcs->clear(&row->canvas, arg);
}

struct DispCntMode { u32 bgMode : 3; u32 rest : 29; };

// rom: 0x020a58d0 func_020a58d0
extern "C" u32 func_020a58d0(int main) {
    if (main) {
        volatile DispCntMode v = *(volatile DispCntMode*)0x04000000;
        return v.bgMode;
    } else {
        volatile DispCntMode v = *(volatile DispCntMode*)0x04001000;
        return v.bgMode;
    }
}

// rom: 0x020a590c func_020a590c
extern "C" char* func_020a590c(u8* self, int main, int layer, int screen, int x, int y)
{
    u32 kind = func_020a5a44(layer, screen);
    char* base = func_020a59ac(self, main, layer);
    int width = func_020a5a58(main, layer);
    switch (kind) {
    case 0: return base + (width * y + x) * 2;
    case 1: return base + (width * y + x);
    case 2: return base + (width * y + x) * 2;
    }
    return 0;
}

// rom: 0x20a59ac func_020a59ac
extern "C" char* func_020a59ac(u8* self, int main, int layer)
{
    int idx = layer + (main ? 0 : 4);
    char* p = ((char**)(self + 0x6c))[idx];
    if (p) return p;
    switch (idx) {
    case 0: return func_02013110();
    case 1: return func_02013164();
    case 2: return func_020131b8();
    case 3: return func_020132b0();
    case 4: return func_02013144();
    case 5: return func_02013198();
    case 6: return func_0201323c();
    case 7: return func_02013334();
    }
    return 0;
}

// rom: 0x020a5a44 func_020a5a44
extern "C" u32 func_020a5a44(int column, int row)
{
    return ((u32 (*)[4])data_020de6fc)[row][column];
}

// rom: 0x20a5a58 func_020a5a58
// Returns the width in pixels of a background layer (0-3) of the main or sub screen, as its control register
// has it. Layers 2 and 3 are text layers in BG mode 0 and are taken as affine ones in every other mode.
extern "C" int func_020a5a58(int main, int layer)
{
    unsigned int bgMode = func_020a58d0(main);
    switch ((main ? 0 : BG_SUB_SCREEN) + layer) {
    case 0:
        return (REG_BG0CNT & BG_TEXT_WIDE) ? 512 : 256;

    case 1:
        return (REG_BG1CNT & BG_TEXT_WIDE) ? 512 : 256;

    case 2:
        if (!bgMode) return (REG_BG2CNT & BG_TEXT_WIDE) ? 512 : 256;
        switch (REG_BG2CNT & BG_AFFINE_SIZE_MASK) {
        case BG_AFFINE_128: return 128;
        case BG_AFFINE_256: return 256;
        case BG_AFFINE_512: return 512;
        case BG_AFFINE_1024: return 1024;
        }
        break;

    case 3:
        if (!bgMode) return (REG_BG3CNT & BG_TEXT_WIDE) ? 512 : 256;
        switch (REG_BG3CNT & BG_AFFINE_SIZE_MASK) {
        case BG_AFFINE_128: return 128;
        case BG_AFFINE_256: return 256;
        case BG_AFFINE_512: return 512;
        case BG_AFFINE_1024: return 1024;
        }
        break;

    case BG_SUB_SCREEN + 0:
        return (REG_SUB_BG0CNT & BG_TEXT_WIDE) ? 512 : 256;

    case BG_SUB_SCREEN + 1:
        return (REG_SUB_BG1CNT & BG_TEXT_WIDE) ? 512 : 256;

    case BG_SUB_SCREEN + 2:
        if (!bgMode) return (REG_SUB_BG2CNT & BG_TEXT_WIDE) ? 512 : 256;
        switch (REG_SUB_BG2CNT & BG_AFFINE_SIZE_MASK) {
        case BG_AFFINE_128: return 128;
        case BG_AFFINE_256: return 256;
        case BG_AFFINE_512: return 512;
        case BG_AFFINE_1024: return 1024;
        }
        break;

    case BG_SUB_SCREEN + 3:
        if (!bgMode) return (REG_SUB_BG3CNT & BG_TEXT_WIDE) ? 512 : 256;
        switch (REG_SUB_BG3CNT & BG_AFFINE_SIZE_MASK) {
        case BG_AFFINE_128: return 128;
        case BG_AFFINE_256: return 256;
        case BG_AFFINE_512: return 512;
        case BG_AFFINE_1024: return 1024;
        }
        break;
    }
    func_02019dd4(); // no such layer: stops the game
    return 0;
}

// rom: 0x020a5d38 Cls_021249a4_vf00
unsigned int ListWidget::vf00(unsigned int index) const
{ return slots[index]; }

// rom: 0x20a5d44 Cls_021249a4_vf01
void ListWidget::vf01(int index, Cursor* out)
{
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        void* session = GetWirelessSession();
        int mode = Game_MgrCheck(session);
        int count = 0;
        if (mode == 8 || mode == 11) count = func_020922d0(session);
        if (index < count) {
            const unsigned short* name = (const unsigned short*)(g_stageSlots + index * 52 + 20);
            out->enc = (Encoding*)_Z16getUtf16Encodingv();
            out->ptr = (const char*)name;
            out->len = wcslen(name) * 2;
            return;
        }
    } else if (index == 0) {
        const unsigned short* name = (const unsigned short*)(Slot50_table + g_02171df8.index * 80 + 8);
        out->enc = (Encoding*)_Z16getUtf16Encodingv();
        out->ptr = (const char*)name;
        out->len = wcslen(name) * 2;
        return;
    }
    out->enc = (Encoding*)_Z16getUtf16Encodingv();
    out->ptr = data_020de6f8;
    out->len = 0;
}

// rom: 0x20a5e28 Cls_021249a4_vf04
void ListWidget::v0(const Cursor* input)
{
    if (suppressed) return;
    if (measureOnly) {
        advance += func_020a54bc(this, input);
        return;
    }
    NNSG2dFont* font = (NNSG2dFont*)_ZN11GameContext7getFontEv(GetGlobalContext());
    Cursor cursor = {input->enc, input->ptr, input->len};
    for (int code = cursor.next(0); code; code = cursor.next(0)) {
        int width = a5_20c5e00(&row->canvas, font, originX, originY, ((const unsigned char*)&row->colours)[style], (unsigned short)code);
        originX += width + spacing;
    }
}
