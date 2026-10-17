struct OamEntry {
 unsigned int first;
 union { unsigned int second; struct { unsigned int lower:10, priority:2, palette:4, upper:16; } bits; };
};
struct WidgetLifeState {
 unsigned char prefix[8]; unsigned char active; unsigned char pad09[3];
 unsigned char interpreter[0x3c]; void* buffer; unsigned int bufferSize;
 unsigned int slots[4]; void* canvas; unsigned int firstContext, secondContext;
 unsigned int rowOptions[8]; void* commands; unsigned int commandCount;
 unsigned char suppressed, measureOnly, pad96[2];
 unsigned int spacing, config9c, lineHeight, pada4, advance, fieldac;
};
struct WidgetMessageInput { unsigned char pad00[0x30]; void* messages; unsigned char pad34[12]; unsigned int messageBytes; };
struct ListColour { unsigned char first, second; };
struct ListColours { ListColour entries[4]; };
struct ListItemFields {
 unsigned char prefix[0x1c]; unsigned char configured; unsigned char pad1d[3];
 unsigned int f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44;
 unsigned char f48,pad49[3]; unsigned int f4c,f50,f54,f58; short f5c, f5e; ListColours colours;
};
struct WidgetRenderState {
 unsigned char prefix[0x60]; unsigned char* canvas;
 unsigned char pad64[0x30]; unsigned char suppressed, measureOnly;
 unsigned char pad96[2]; int spacing; unsigned char pad9c[12];
 int advance; int padac; int x, y, style;
};
struct WidgetTextCursor { int encoding; const unsigned short* data; int byteLength; };
struct WidgetSelectionState { unsigned char prefix[4]; unsigned char index; };
extern "C" WidgetSelectionState g_02171df8;
// Carved unit 0x020a4a80..0x020a5f14: list/row widget helpers and Cls_021249a4 vf00..vf04.
// Every body is defined under its dsd symbol (C linkage) so the delinked neighbours resolve it.
#include "region.h"
#include "r2_ent.h"

typedef char oam_entry_size[(sizeof(OamEntry) == 8) ? 1 : -1];
typedef char oam_second_offset[((unsigned int)&(((OamEntry*)0)->second) == 4) ? 1 : -1];

// Typed ABI views for the message-buffer lifecycle and 104-byte list-item records.
typedef char widget_pointer_width[(sizeof(void*) == 4) ? 1 : -1];
typedef char list_item_size[(sizeof(ListItemFields) == 0x68) ? 1 : -1];
typedef char check_ListItemFields_configured[((unsigned int)&(((ListItemFields*)0)->configured) == 0x1c) ? 1 : -1];
typedef char check_ListItemFields_f28[((unsigned int)&(((ListItemFields*)0)->f28) == 0x28) ? 1 : -1];
typedef char check_ListItemFields_f48[((unsigned int)&(((ListItemFields*)0)->f48) == 0x48) ? 1 : -1];
typedef char check_ListItemFields_colours[((unsigned int)&(((ListItemFields*)0)->colours) == 0x60) ? 1 : -1];
typedef char check_WidgetLifeState_active[((unsigned int)&(((WidgetLifeState*)0)->active) == 0x8) ? 1 : -1];
typedef char check_WidgetLifeState_interpreter[((unsigned int)&(((WidgetLifeState*)0)->interpreter) == 0xc) ? 1 : -1];
typedef char check_WidgetLifeState_buffer[((unsigned int)&(((WidgetLifeState*)0)->buffer) == 0x48) ? 1 : -1];
typedef char check_WidgetLifeState_bufferSize[((unsigned int)&(((WidgetLifeState*)0)->bufferSize) == 0x4c) ? 1 : -1];
typedef char check_WidgetLifeState_slots[((unsigned int)&(((WidgetLifeState*)0)->slots) == 0x50) ? 1 : -1];
typedef char check_WidgetLifeState_rowOptions[((unsigned int)&(((WidgetLifeState*)0)->rowOptions) == 0x6c) ? 1 : -1];
typedef char check_WidgetLifeState_commands[((unsigned int)&(((WidgetLifeState*)0)->commands) == 0x8c) ? 1 : -1];
typedef char check_WidgetLifeState_suppressed[((unsigned int)&(((WidgetLifeState*)0)->suppressed) == 0x94) ? 1 : -1];
typedef char check_WidgetLifeState_advance[((unsigned int)&(((WidgetLifeState*)0)->advance) == 0xa8) ? 1 : -1];
typedef char check_WidgetMessageInput_messages[((unsigned int)&(((WidgetMessageInput*)0)->messages) == 0x30) ? 1 : -1];
typedef char check_WidgetMessageInput_messageBytes[((unsigned int)&(((WidgetMessageInput*)0)->messageBytes) == 0x40) ? 1 : -1];

struct MsgCmd;
struct WidgetCommands {
 unsigned char pad00[0x2c]; MsgCmd** commands; int commandCount;
 unsigned char pad34[0x58]; MsgCmd** overrideCommands; int overrideCount;
};

extern "C" void Cls_0212497c__ct(void* self);
extern "C" int ListItem_Configure(ListItemFields*, void*, int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, const ListColour*);
extern "C" int func_020a4cc4(ListItemFields*, void*, void*, int, u32, u32, u32, u32, u32, u32, u32, int, u32, const ListColour*);
extern "C" void func_020a4e8c(ListItemFields*);
extern "C" void func_020a4f30(void* self, unsigned int first, unsigned int second);
extern "C" void func_020a4f3c(void* self, unsigned int value);
extern "C" void* Cls_021249a4__dt1(unsigned char* self);
extern "C" void* Cls_021249a4__dt2(unsigned char* self);
extern "C" int func_020a4ff0(WidgetLifeState*, unsigned int);
extern "C" void func_020a507c(void* self);
extern "C" void func_020a510c(void* self, unsigned int value);
extern "C" void func_020a5114(void* self, unsigned int value);
extern "C" int List_FillFromItems(u8*, int, MsgCmd**, int);
extern "C" int func_020a5340(const WidgetCommands* self);
extern "C" MsgCmd* func_020a5354(const WidgetCommands* self, int index);
extern "C" void func_020a536c(void* self);
struct ListHead { u32 head; };
struct ListMsgCtx { u32 ctx; };
struct ListOwner : ListHead, ListMsgCtx {
 unsigned char pad08[0x58]; ListItemFields* row; u32 tiles[2]; u32 rowOptions[8];
 MsgCmd** commands; int commandCount; unsigned char suppressed, measureOnly, pad96[2];
 int spacing, pad9c, passes, lineBreak, advance, maxAdvance, originX, originY;
};
typedef char list_owner_row[((unsigned int)&(((ListOwner*)0)->row) == 0x60) ? 1 : -1];
typedef char list_owner_originY[((unsigned int)&(((ListOwner*)0)->originY) == 0xb4) ? 1 : -1];
typedef void (*MsgCmdFn)(MsgCmd*, ListMsgCtx*, int);
extern "C" void func_020a5384(u8*);
extern "C" void func_020a5410(u8*, int);
extern "C" int func_020a54bc(WidgetRenderState*, const WidgetTextCursor*);
extern "C" int func_020a5570(ListOwner* self, int index);
extern "C" int func_020a55d0(u8*, ListItemFields*);
extern "C" int func_020a5740(void*, const ListItemFields*);
extern "C" int func_020a58ac(u8*, ListItemFields*);
extern "C" void func_020a58b4(u8*, int);
extern "C" u32 func_020a58d0(int main);
extern "C" char* func_020a590c(u8*, int, int, int, int, int);
extern "C" char* func_020a59ac(u8*, int, int);
extern "C" u32 func_020a5a44(int, int);
extern "C" int func_020a5a58(int, int);
extern "C" unsigned int Cls_021249a4_vf00(const void* self, unsigned int index);
extern "C" void Cls_021249a4_vf01(void*, int, WidgetTextCursor*);
extern "C" void Cls_021249a4_vf04(WidgetRenderState*, const WidgetTextCursor*);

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
extern "C" void a5_20c5f1c(...);
extern "C" int a5_20c5e00(void*, void*, int, int, unsigned int, unsigned short);
extern "C" void NNS_G2dCharCanvasInitForOBJ1D(...);
extern "C" void func_020c5fcc(...);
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
extern "C" int _ZN6Cursor4nextEPi(WidgetTextCursor*, int*);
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

// rom: 0x20a4af0 ListItem_Configure
extern "C" int ListItem_Configure(ListItemFields* self, void* overrideTiles, int main, unsigned int layer, unsigned int tileIndex, unsigned int f30, unsigned int f34, unsigned int width, unsigned int height, unsigned int f4c, const ListColour* colours)
{
    char* tiles = 0;
    int wide;
    func_020a4e8c(self);
    self->f28 = layer;
    if (!main) self->f28 = layer + 10;
    switch (self->f28) {
    case 0: tiles = func_020133a8(); wide = (*(volatile unsigned short*)0x04000008 & 0x80) != 0; break;
    case 1: tiles = func_020133fc(); wide = (*(volatile unsigned short*)0x0400000a & 0x80) != 0; break;
    case 2: tiles = func_02013450(); wide = (*(volatile unsigned short*)0x0400000c & 0x80) != 0; break;
    case 3: tiles = func_020134e0(); wide = (*(volatile unsigned short*)0x0400000e & 0x80) != 0; break;
    case 10: tiles = func_020133dc(); wide = (*(volatile unsigned short*)0x04001008 & 0x80) != 0; break;
    case 11: tiles = func_02013430(); wide = (*(volatile unsigned short*)0x0400100a & 0x80) != 0; break;
    case 12: tiles = func_020134a0(); wide = (*(volatile unsigned short*)0x0400100c & 0x80) != 0; break;
    case 13: tiles = func_02013538(); wide = (*(volatile unsigned short*)0x0400100e & 0x80) != 0; break;
    default: break;
    }
    tiles += tileIndex * (wide ? 64 : 32);
    if (overrideTiles) tiles = (char*)overrideTiles;
    a5_20c5f1c((char*)self + 4, tiles, width, height, wide ? 8 : 4);
    self->f20 = (unsigned int)tiles;
    self->f24 = 0;
    self->f2c = tileIndex;
    self->f30 = f30;
    self->f34 = f34;
    self->f38 = width;
    self->f3c = height;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4c = f4c;
    self->colours = *(const ListColours*)colours;
    self->f50 = 0; self->f54 = 0; self->f58 = 0;
    self->configured = 1;
    return 1;
}
// rom: 0x20a4cc4 func_020a4cc4
extern "C" int func_020a4cc4(ListItemFields* self, void* overrideTiles, void* scr, int main, u32 tileIndex, u32 f30, u32 f34, u32 width, u32 height, u32 f40, u32 f44, int wide, u32 f4c, const ListColour* colours)
{
    u32 cnt;
    char* base;
    int mode;
    u32 size;
    char* tiles;
    func_020a4e8c(self);
    self->f28 = main ? 4 : 14;
    if (main) {
        mode = *(volatile u32*)0x04000000 & 0x300010;
        base = (char*)0x06400000;
    } else {
        mode = *(volatile u32*)0x04001000 & 0x300010;
        base = (char*)0x06600000;
    }
    switch (mode) {
    case 0: size = 0x20; break;
    case 0x10: size = 0x20; break;
    case 0x100010: size = 0x40; break;
    case 0x200010: size = 0x80; break;
    case 0x300010: size = 0x100; break;
    }
    if (wide) size <<= 1;
    tiles = base + tileIndex * size;
    if (overrideTiles) tiles = (char*)overrideTiles;
    if (mode != 0) NNS_G2dCharCanvasInitForOBJ1D((char*)self + 4, tiles, width, height, wide ? 8 : 4);
    else func_020c5fcc((char*)self + 4, tiles, width, height, wide ? 8 : 4);
    if (scr == 0) {
        scr = (void*)(main ? 0x07000000 : 0x07000400);
    }
    self->f20 = (u32)tiles;
    self->f24 = (u32)scr;
    self->f2c = tileIndex;
    self->f30 = f30;
    self->f34 = f34;
    self->f38 = width;
    self->f3c = height;
    self->f40 = f40;
    self->f44 = f44;
    self->f48 = wide;
    self->f4c = f4c;
    self->colours = *(const ListColours*)colours;
    self->f50 = f30;
    self->f54 = f34;
    self->f58 = f40;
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

extern "C" char data_021249ac[];
extern "C" char data_02124a0c[];
extern "C" void _ZN10KmsgInterpC2Ev(void*);
// rom: 0x020a4f44 Cls_021249a4__ct
extern "C" void* Cls_021249a4__ct(u8* self) {
    *(void**)self = data_021249ac;
    *(void**)(self + 4) = data_02124a0c;
    _ZN10KmsgInterpC2Ev(self + 0xc);
    *(u32*)(self + 0x48) = 0;
    *(u8*)(self + 8) = 0;
    return self;
}

// rom: 0x020a4f80 Cls_021249a4__dt1
extern "C" void* Cls_021249a4__dt1(unsigned char* self)
{
    *(void**)self = data_021249ac;
    *(void**)(self + 4) = data_02124a0c;
    func_020a507c(self);
    _ZN10KmsgInterpD1Ev(self + 0xc);
    return self;
}

// rom: 0x020a4fb4 Cls_021249a4__dt2
extern "C" void* Cls_021249a4__dt2(unsigned char* self)
{
    *(void**)self = data_021249ac;
    *(void**)(self + 4) = data_02124a0c;
    func_020a507c(self);
    _ZN10KmsgInterpD1Ev(self + 0xc);
    _ZdaPv(self);
    return self;
}

// rom: 0x20a4ff0 func_020a4ff0
extern "C" int func_020a4ff0(WidgetLifeState* self, unsigned int bytes)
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
    if (_ZN10KmsgInterp4openEPvjS0_j(self->interpreter, input->messages, input->messageBytes, self->buffer, self->bufferSize)) {
        self->active = 1;
        return 1;
    }
    func_020a507c(self);
    return 0;
}
// rom: 0x20a507c func_020a507c
extern "C" void func_020a507c(void* opaque)
{
    WidgetLifeState* self = (WidgetLifeState*)opaque;
    _ZN10KmsgInterp5clearEv(self->interpreter);
    if (self->buffer) {
        _Z9Main_FreePv(self->buffer);
        self->buffer = 0;
    }
    self->bufferSize = 0;
    MI_CpuFill8(self->slots, 0, 16);
    MI_CpuFill8(self->rowOptions, 0, 32);
    self->canvas = 0;
    self->firstContext = 0;
    self->secondContext = 0;
    self->spacing = 0;
    self->config9c = 0;
    self->commands = 0;
    self->commandCount = 0;
    self->suppressed = 0;
    self->measureOnly = 0;
    self->lineHeight = 0;
    self->advance = 0;
    self->fieldac = 0;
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
extern "C" int func_020a5220(u8*, int);
// rom: 0x020a5138 func_020a5138
extern "C" int func_020a5138(u8* self, int row, u32 key, int lang) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (_ZN10KmsgInterp3runEjiP6MsgCtx(self + 0xc, key, lang, self)) result = func_020a5220(self, row);
    return result;
}
extern "C" int buildFromWstr(void*, const u16*);
extern "C" int buildFromText(void*, const void*);
// rom: 0x020a5184 List_SetRowText
extern "C" int List_SetRowText(u8* self, int row, const u16* text) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (buildFromWstr(self + 0xc, text)) result = func_020a5220(self, row);
    return result;
}
// rom: 0x020a51c8 func_020a51c8
extern "C" int func_020a51c8(u8* self, int row, const void* text) {
    int result = 0;
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    if (buildFromText(self + 0xc, text)) result = func_020a5220(self, row);
    return result;
}

// rom: 0x020a520c List_FillFromItems
extern "C" int List_FillFromItems(u8* self, int row, MsgCmd** commands, int count)
{
    *(MsgCmd***)(self + 0x8c) = commands;
    *(int*)(self + 0x90) = count;
    return func_020a5220(self, row);
}

// rom: 0x20a5220 func_020a5220
extern "C" asm int func_020a5220(u8* self, int row)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r6, #0
    mov r7, r1
    mov r8, r0
    mov r1, r6
    str r7, [r8, #0x60]
    mvn r4, #0
    bl func_020a58b4
    mov r0, r8
    bl func_020a5384
    mov r0, r8
    bl func_020a5340
    mov r5, r0
    mov r0, r8
    bl func_020a536c
    ldrsh r1, [r7, #0x5c]
    ldrsh r0, [r7, #0x5e]
    str r6, [r8, #0xac]
    str r1, [r8, #0xb0]
    str r0, [r8, #0xb4]
    cmp r5, #0
    ble _L20a52cc
    mov sb, r6
_L20a527c:
    ldr r2, [r8, #0xa4]
    cmp r4, r2
    beq _L20a5298
    mov r0, r8
    mov r1, r6
    mov r4, r2
    bl func_020a5410
_L20a5298:
    mov r0, r8
    mov r1, r6
    bl func_020a5354
    ldr r3, [r0]
    mov r1, r8
    cmp r8, #0
    ldr r3, [r3, #0x14]
    addne r1, r8, #4
    mov r2, sb
    blx r3
    add r6, r6, #1
    cmp r6, r5
    blt _L20a527c
_L20a52cc:
    ldr r0, [r7, #0x28]
    mov r1, #0
    str r1, [r8, #0x60]
    cmp r0, #0xe
    bgt _L20a5304
    bge _L20a5310
    cmp r0, #5
    bgt _L20a5330
    cmp r0, #4
    blt _L20a5330
    beq _L20a5310
    cmp r0, #5
    beq _L20a5320
    b _L20a5330
_L20a5304:
    cmp r0, #0xf
    beq _L20a5320
    b _L20a5330
_L20a5310:
    mov r0, r8
    mov r1, r7
    bl func_020a5740
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L20a5320:
    mov r0, r8
    mov r1, r7
    bl func_020a58ac
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L20a5330:
    mov r0, r8
    mov r1, r7
    bl func_020a55d0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x020a5340 func_020a5340
extern "C" int func_020a5340(const WidgetCommands* self)
{
    if (self->overrideCommands) return self->overrideCount;
    return self->commandCount;
}

// rom: 0x020a5354 func_020a5354
extern "C" MsgCmd* func_020a5354(const WidgetCommands* self, int index)
{
    if (self->overrideCommands) return self->overrideCommands[index];
    return self->commands[index];
}

// rom: 0x020a536c func_020a536c
extern "C" void func_020a536c(void* self)
{ *(unsigned int*)((char*)self + 164) = 0; *(unsigned int*)((char*)self + 180) = 0; *(unsigned int*)((char*)self + 176) = 0; *(unsigned int*)((char*)self + 184) = 0; }

// rom: 0x20a5384 func_020a5384
extern "C" void func_020a5384(u8* self)
{
    int count = func_020a5340((const WidgetCommands*)self);
    int i;
    func_020a536c(self);
    *(int*)(self + 0xa0) = 0;
    *(int*)(self + 0xa8) = 0;
    *(int*)(self + 0xac) = 0;
    self[0x94] = 1;
    self[0x95] = 0;
    for (i = 0; i < count; i++) {
        MsgCmd* cmd = func_020a5354((const WidgetCommands*)self, i);
        (*(MsgCmdFn*)(*(u8**)cmd + 0x14))(cmd, (ListOwner*)self, 0);
    }
    *(int*)(self + 0xa0) += 1;
    self[0x94] = 0;
}

// rom: 0x20a5410 func_020a5410
extern "C" void func_020a5410(u8* self, int start)
{
    int count = func_020a5340((const WidgetCommands*)self);
    *(int*)(self + 0xa8) = *(int*)(self + 0xb0);
    self[0x94] = 0;
    self[0x95] = 1;
    for (; start < count; start++) {
        MsgCmd* cmd = func_020a5354((const WidgetCommands*)self, start);
        (*(MsgCmdFn*)(*(u8**)cmd + 0x14))(cmd, (ListOwner*)self, 0);
        if (self[0x95] == 0) break;
    }
    if ((*(int*)(self + 0xa8) -= *(int*)(self + 0x98)) < 0) *(int*)(self + 0xa8) = 0;
    if (*(int*)(self + 0xac) < *(int*)(self + 0xa8)) *(int*)(self + 0xac) = *(int*)(self + 0xa8);
    self[0x95] = 0;
}

// rom: 0x20a54bc func_020a54bc
extern "C" int func_020a54bc(WidgetRenderState* self, const WidgetTextCursor* input)
{
    void* font = _ZN11GameContext7getFontEv(GetGlobalContext());
    WidgetTextCursor cursor = {input->encoding, input->data, input->byteLength};
    int width = 0;
    int code;
    for (code = _ZN6Cursor4nextEPi(&cursor, 0); code; code = _ZN6Cursor4nextEPi(&cursor, 0)) {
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
extern "C" int func_020a5570(ListOwner* self, int index)
{
    ListItemFields* row = self->row;
    u32 list = self->tiles[(int)row->f28 / 5];
    if (list != 0)
        return func_020a49c4(list, index, row->f50 + self->originX, row->f54 + self->originY, row->f58);
    return -1;
}

// rom: 0x20a55d0 func_020a55d0
extern "C" asm int func_020a55d0(u8*, ListItemFields*)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x14
    mov r10, r1
    ldr r3, [r10, #0x28]
    ldr r2, =0x66666667
    mov r11, r0
    smull r1, r8, r2, r3
    mov r0, r3, lsr #0x1f
    add r8, r0, r8, asr #2
    mov r2, #0xa
    smull r1, r0, r2, r8
    mov sb, #1
    cmp r3, #0xa
    movge sb, #0
    mov r0, sb
    sub r8, r3, r1
    ldr r6, [r10, #0x30]
    ldr r7, [r10, #0x34]
    bl func_020a58d0
    str r0, [sp, #0x10]
    ldr r1, [sp, #0x10]
    mov r0, r8
    bl func_020a5a44
    mov r5, r0
    mov r0, sb
    mov r1, r8
    bl func_020a5a58
    mov r4, r0
    mov r0, r11
    mov r1, sb
    mov r2, r8
    bl func_020a59ac
    stmia sp, {r6, r7}
    mov r6, r0
    ldr r3, [sp, #0x10]
    mov r1, sb
    mov r2, r8
    mov r0, r11
    bl func_020a590c
    cmp r5, #0
    bne _L20a56bc
    mov r0, r4, asr #2
    mov r1, r7
    add r0, r4, r0, lsr #29
    str r1, [sp]
    mov r1, r0, asr #3
    str r1, [sp, #4]
    ldr r0, [r10, #0x2c]
    ldr r4, [r10, #0x4c]
    str r0, [sp, #8]
    ldr r1, [r10, #0x38]
    ldr r2, [r10, #0x3c]
    ldr r3, [r10, #0x30]
    mov r0, r6
    str r4, [sp, #0xc]
    bl func_020c6008
    add sp, sp, #0x14
    mov r0, #1
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a56bc:
    cmp r5, #1
    bne _L20a56f0
    mov r1, r4, asr #2
    add r3, r4, r1, lsr #29
    ldr r4, [r10, #0x2c]
    ldr r1, [r10, #0x38]
    ldr r2, [r10, #0x3c]
    mov r3, r3, asr #3
    str r4, [sp]
    bl func_020c60b8
    add sp, sp, #0x14
    mov r0, #1
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a56f0:
    cmp r5, #2
    bne _L20a572c
    ldr r2, [r10, #0x2c]
    mov r1, r4, asr #2
    add r3, r4, r1, lsr #29
    str r2, [sp]
    ldr r4, [r10, #0x4c]
    ldr r1, [r10, #0x38]
    ldr r2, [r10, #0x3c]
    mov r3, r3, asr #3
    str r4, [sp, #4]
    bl func_020c6198
    add sp, sp, #0x14
    mov r0, #1
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a572c:
    bl func_02019dd4
    mov r0, #0
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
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
extern "C" int func_020a58ac(u8*, ListItemFields*)
{ return 0; }

// rom: 0x020a58b4 func_020a58b4
extern "C" void func_020a58b4(u8* self, int arg)
{
    u8* row = *(u8**)(self + 0x60);
    (*(void (**)(u8*, int))(*(u8**)(row + 0x18) + 4))(row + 4, arg);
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
// Read BG width from the main/sub control register and current BG display mode.
extern "C" int func_020a5a58(int main, int layer)
{
    unsigned int mode = func_020a58d0(main);
    switch ((main ? 0 : 10) + layer) {
    case 0:
        return (*(volatile unsigned short*)0x04000008 & 0x4000) ? 512 : 256;

    case 1:
        return (*(volatile unsigned short*)0x0400000a & 0x4000) ? 512 : 256;

    case 2:
        if (!mode) return (*(volatile unsigned short*)0x0400000c & 0x4000) ? 512 : 256;
        switch (*(volatile unsigned short*)0x0400000c & 0xc000) {
        case 0: return 128;
        case 0x4000: return 256;
        case 0x8000: return 512;
        case 0xc000: return 1024;
        }
        break;

    case 3:
        if (!mode) return (*(volatile unsigned short*)0x0400000e & 0x4000) ? 512 : 256;
        switch (*(volatile unsigned short*)0x0400000e & 0xc000) {
        case 0: return 128;
        case 0x4000: return 256;
        case 0x8000: return 512;
        case 0xc000: return 1024;
        }
        break;

    case 10:
        return (*(volatile unsigned short*)0x04001008 & 0x4000) ? 512 : 256;

    case 11:
        return (*(volatile unsigned short*)0x0400100a & 0x4000) ? 512 : 256;

    case 12:
        if (!mode) return (*(volatile unsigned short*)0x0400100c & 0x4000) ? 512 : 256;
        switch (*(volatile unsigned short*)0x0400100c & 0xc000) {
        case 0: return 128;
        case 0x4000: return 256;
        case 0x8000: return 512;
        case 0xc000: return 1024;
        }
        break;

    case 13:
        if (!mode) return (*(volatile unsigned short*)0x0400100e & 0x4000) ? 512 : 256;
        switch (*(volatile unsigned short*)0x0400100e & 0xc000) {
        case 0: return 128;
        case 0x4000: return 256;
        case 0x8000: return 512;
        case 0xc000: return 1024;
        }
        break;
    }
    func_02019dd4();
    return 0;
}

// rom: 0x020a5d38 Cls_021249a4_vf00
extern "C" unsigned int Cls_021249a4_vf00(const void* self, unsigned int index)
{ return ((const unsigned int*)((const char*)self + 80))[index]; }

// rom: 0x20a5d44 Cls_021249a4_vf01
extern "C" void Cls_021249a4_vf01(void* unused, int index, WidgetTextCursor* out)
{
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        void* session = GetWirelessSession();
        int mode = Game_MgrCheck(session);
        int count = 0;
        if (mode == 8 || mode == 11) count = func_020922d0(session);
        if (index < count) {
            const unsigned short* name = (const unsigned short*)(g_stageSlots + index * 52 + 20);
            out->encoding = _Z16getUtf16Encodingv();
            out->data = name;
            out->byteLength = wcslen(name) * 2;
            return;
        }
    } else if (index == 0) {
        const unsigned short* name = (const unsigned short*)(Slot50_table + g_02171df8.index * 80 + 8);
        out->encoding = _Z16getUtf16Encodingv();
        out->data = name;
        out->byteLength = wcslen(name) * 2;
        return;
    }
    out->encoding = _Z16getUtf16Encodingv();
    out->data = (const unsigned short*)data_020de6f8;
    out->byteLength = 0;
}

// rom: 0x20a5e28 Cls_021249a4_vf04
extern "C" void Cls_021249a4_vf04(WidgetRenderState* self, const WidgetTextCursor* input)
{
    if (self->suppressed) return;
    if (self->measureOnly) {
        self->advance += func_020a54bc(self, input);
        return;
    }
    void* font = _ZN11GameContext7getFontEv(GetGlobalContext());
    WidgetTextCursor cursor = {input->encoding, input->data, input->byteLength};
    for (int code = _ZN6Cursor4nextEPi(&cursor, 0); code; code = _ZN6Cursor4nextEPi(&cursor, 0)) {
        int width = a5_20c5e00(self->canvas + 4, font, self->x, self->y, self->canvas[self->style + 0x60], (unsigned short)code);
        self->x += width + self->spacing;
    }
}
