struct PathTileRow { unsigned short cells[32]; };
struct PathIconTable { unsigned short values[14]; };
struct PathPatternTable { unsigned short values[31]; };
struct PathPatternMode { unsigned char prefix[0x8e]; unsigned char mode; };
extern "C" PathPatternMode g_stageInfo;
struct HistogramCursor { int encoding; const unsigned short* data; int byteLength; };
#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "../regions/w5_r2.h"
#include "../regions/a5_text_surfaces.h"
#include "../data/s3_Context.h"
#include "prompt_window.h"


extern "C" void func_020c6008(...);
extern "C" void func_020a11fc(ObjV80* p);
extern "C" void func_020a1614(u8* self, int count, const u16* src);
extern "C" void* Cls_0211edd8__ct(u8* self);
extern "C" int func_020a1644(int r0, int r1);

extern "C" void data_020de634(...);

extern "C" int _ZN6Cursor4peekEPi(HistogramCursor*, int*);
extern "C" const PathPatternTable data_020de5f4;
extern "C" void getDataSize(...);

extern "C" void strlen(...);
extern "C" NNSG2dFont* _ZN11GameContext7getFontEv(void*);
extern "C" unsigned char* _ZN11GameContext7getDataEj(void*, unsigned int);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void MIi_CpuCopyFast(...);
extern "C" void func_02015d0c(...);

extern "C" void mbstowcs(...);
extern "C" const SDKCharCanvasFunctions data_020de5cc;
extern "C" void blitPattern(const u8*, const SDKCharCanvas*, int, int);
extern "C" unsigned short NNS_G2dFontGetGlyphIndex(NNSG2dFont*, unsigned int);
extern "C" void WmManager_instance(...);
extern "C" void func_0204c2e0(...);

extern "C" const PathIconTable data_020de5d8;
extern "C" const NNSG2dCharWidths* NNS_G2dFontGetCharWidthsFromIndex(NNSG2dFont*, unsigned short);
extern "C" void Node_Sync2(...);
extern "C" void func_02015af8(...);
extern "C" void a5_sound(...);
extern "C" void func_0204ad38(...);
extern "C" void WinBar(...);
extern "C" void showMessage(...);
extern "C" void* GetGlobalContext(void);
extern "C" void func_02015c28(...);

#define F(T, p, o) (*(T *)((char *)(p) + (o)))
extern "C" void func_020a0dfc(int, int, int, int);
extern "C" void func_020a1ebc(int, int);
extern "C" int MI_CpuFill8(void*, int, int);
extern "C" char data_020de45c[];
extern "C" char data_020de470[];
extern "C" u8 g_0217D350[];
extern "C" u8 g_poolScratch[];
extern "C" u8 g_0217D384[];
// rom: 0x020a0dac Cls_0211ed28_vf10
extern "C"
int Cls_0211ed28_vf10(int r0, int r1)
{
    int r2;
    r2 = F(s16, r0, 4);
    r1 = r1 << 16;
    r1 = r2 + ((s32)r1 >> 16);
    F(u16, r0, 4) = r1;
    return r0;
}
// rom: 0x020a0dc0 Cls_0211ed28_vf11
extern "C" void Cls_0211ed28_vf11(void) {}
// rom: 0x020a0dc4 Cls_0211ed28_vf12
extern "C" void Cls_0211ed28_vf12(void) {}
// rom: 0x020a0dc8 Cls_0211ed28_vf13
extern "C" void Cls_0211ed28_vf13(void) {}
// rom: 0x020a0dcc Cls_0211ed28_vf14
extern "C"
void Cls_0211ed28_vf14(int r0, int r1)
{
    int r2, r3, r12;
    r3 = ((int)data_020de45c);
    r2 = ((int)data_020de470);
    r1 = F(u8, r3, r1);
    r3 = (F(int, r0, 56));
    r12 = 0;
    r1 = F(u8, r2, r1);
    F(u8, r3, 216) = r12;
    func_020a0dfc(r0, r1, r2, r3);
}
// Updates the attribute bits of the object at self+0x38 from `value` and stamps the 0x30 bits over the
// rest of the current row (row table at +0x34 inside the object).
// opt_loop_invariants off: the ROM keeps `value & 0x30` in a fresh register, hoisted without a copy.
#pragma opt_loop_invariants off
// rom: 0x20a0dfc func_020a0dfc
extern "C" void func_020a0dfc(int self, int value, int, int)
{
    if ((F(u8*, self, 0x38)[0xd7] & 0x30) != (value & 0x70)) {
        F(u8*, self, 0x38)[0xd7] = value & 0x3f;
        if (F(s16, self, 4) - F(u8*, self, 0x38)[0xd9] > 0)
            F(s16, self, 4) = (F(s16, self, 4) + 7) & 0xf8;
    } else {
        F(u8*, self, 0x38)[0xd7] = value & 0x3f;
    }
    F(u8*, self, 0x38)[0x2b] = value & 0xf;
    {
        u8* o;
        u8 line;
        line = F(s16, self, 4) / 8;
        o = F(u8*, self, 0x38);
        u8* row;
        s16 count;
        count = 30 - line;
        if (o[0x25] == 2)
            row = o + 0x34;
        else
            row = ((u8 (*)[30])(o + 0x34))[o[0xe1] * 2];
        u8* p = row + line;
        if (count < 0)
            count = 0;
        while (count--) {
            p[30] = value & 0x30;
            *p = p[30];
            p++;
        }
    }
}
#pragma opt_loop_invariants reset
// rom: 0x020a0ed4 Cls_0211ed28_vf15
extern "C" void Cls_0211ed28_vf15(void) {}
// rom: 0x020a0ed8 Cls_0211ed28_vf16
extern "C" void Cls_0211ed28_vf16(void) {}
// rom: 0x20a0edc Cls_0211ed28_vf17
extern "C" u8 data_0217d350[];
extern "C" void Cls_0211ed28_vf17(u8* self)
{
    u8* o = *(u8**)(self + 0x38);
    if (o[0x25] != 2 && data_0217d350[0] == 1) {
        o[0xd1] = 6;
        data_0217d350[8] = data_0217d350[0] = 2;
        return;
    }
    o[0xd1] = 2;
}

struct PathSurfaceConfig {
    unsigned short* screen;
    void* characters;
    unsigned char pad08[8];
    unsigned short tileAttributes;
    unsigned char pad12[3];
    unsigned char mode;
    unsigned char pad16[2];
    unsigned char colour, centered, pad1a, width, height;
    unsigned char pad1d[0x17];
    void* messages;
};
struct PathMessage {
    unsigned char prefix[10];
    short count;
    unsigned short text[34];
};
typedef char path_config_message_offset[((unsigned int)&(((PathSurfaceConfig*)0)->messages)==0x34)?1:-1];
typedef char path_message_size[(sizeof(PathMessage)==0x50)?1:-1];
// rom: 0x20a0f24 func_020a0f24
extern "C"
asm void func_020a0f24(ObjV80*, const void*)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x10
    mov r8, r1
    ldrb r1, [r8, #0x1b]
    ldrb r6, [r8, #0x1c]
    mov sb, r0
    mov r4, #0
    mov r7, r1, lsr #3
    ldrb ip, [r8, #0x18]
    ldrb r0, [r8, #0x19]
    ldr r5, [r8]
    mov lr, #0x10
    str r5, [sb, #0x2c]
    strb r0, [sb, #0x82]
    ldr r1, [r8, #4]
    mov r2, r7
    mov r3, r6
    strb lr, [sb, #0x76]
    strb r4, [sb, #0x77]
    strb ip, [sb, #0x78]
    strb r4, [sb, #0x79]
    mov r5, #4
    str r5, [sp]
    add r0, sb, #4
    ldrh r5, [r8, #0x10]
    bl a5_20c5f1c
    bl GetGlobalContext
    bl _ZN11GameContext7getFontEv
    add r3, sb, #4
    str r3, [sb, #0x1c]
    mov r3, #1
    str r0, [sb, #0x20]
    str r3, [sb, #0x24]
    str r3, [sb, #0x28]
    rsb r3, r3, #0x400
    mov r2, r6
    and r6, r5, r3
    str r4, [sp]
    mov r3, r4
    mov r4, #0x20
    ldr r0, [r8]
    stmib sp, {r4, r6}
    mov r5, r5, asr #0xc
    mov r1, r7
    str r5, [sp, #0xc]
    bl func_020c6008
    mov r0, sb
    bl func_020a11fc
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}
// rom: 0x020a0fec func_020a0fec
extern "C" void func_020a0fec(ObjV80* self, const void* configuration, u32 id)
{
    const PathSurfaceConfig* config = (const PathSurfaceConfig*)configuration;
    unsigned short attributes = config->tileAttributes;
    unsigned int palette = attributes >> 12;
    unsigned int tile = attributes & 0x3ff;
    self->f78 = config->colour;
    self->screen = config->screen;
    self->f79 = 0;
    if (config->mode) func_020a1644((int)self, 1);
    else func_020a1644((int)self, 0);
    self->log[8] = config->centered;
    PathMessage message;
    Cls_0211edd8__ct((u8*)&message);
    ((void (*)(void*, u32, void*, PathMessage*, int))showMessage)(GetGlobalContext(), id, config->messages, &message, 0);
    func_020a1614((u8*)self, message.count, message.text);
    unsigned int width = (unsigned int)config->width >> 3;
    unsigned int height = config->height;
    a5_20c5f1c(&self->canvas, config->characters, width, height, 4);
    NNSG2dFont* font = _ZN11GameContext7getFontEv(GetGlobalContext());
    self->text.canvas = &self->canvas;
    self->text.font = font;
    self->text.hSpace = 1;
    self->text.vSpace = 1;
    ((void (*)(unsigned short*, int, int, int, int, int, int, unsigned int))func_020c6008)(config->screen, width, height, 0, 0, 32, tile, palette);
    func_020a11fc(self);
}
// rom: 0x020a1100 func_020a1100
extern "C" ObjV80* func_020a1100(ObjV80* self, u32 value)
{
    self->f77 = value;
    return self;
}
// rom: 0x020a1108 func_020a1108
extern "C" ObjV80* func_020a1108(ObjV80* self, u32 value)
{
    self->f76 = value;
    return self;
}
// rom: 0x20a1110 func_020a1110
extern "C" void func_020a1110(ObjV80* self, const char* str, u32)
{
    u16 buf[0x100];
    func_02015c28(buf, 0, 0x200);
    mbstowcs(buf, str, ((u32 (*)(const char*))strlen)(str));
    NNSG2dTextDir off = { 0, 0 };

    switch (self->text.font->info->glyph->rotate) {
    case 0:
    case 7:
        off.x = 1;
        break;
    case 1:
    case 2:
        off.y = 1;
        break;
    case 3:
    case 4:
        off.x = -1;
        break;
    case 5:
    case 6:
        off.y = -1;
        break;
    }
    func_020c6a2c(&self->text, 0, 0, 1, 0x209, buf, off);
}
// The ROM's signed `/ 2` is add-lsr/asr; f32 receives a sign-extended byte.
// rom: 0x020a11fc func_020a11fc
extern "C" void func_020a11fc(ObjV80* p)
{
    p->f34 = 0;
    p->glyphDrawn = 0;
    if (p->centered == 0) {
        p->f30 = 0;
    } else {
        p->f30 = (u16)((((s32)p->canvas.width << 3) - p->table[p->f34]) / 2);
    }
    p->f32 = (u16)p->f77;
}

// rom: 0x20a1244 Cls_0211ed88_vf00
extern "C" void Cls_0211ed88_vf00(ObjV80* self, HistogramCursor* src)
{
    HistogramCursor c;
    int ch;
    NNSG2dFont* font;
    {
        int e = src->encoding;
        const unsigned short* d = src->data;
        int l = src->byteLength;
        c.byteLength = l;
        c.encoding = e;
        c.data = d;
    }
    ch = _ZN6Cursor4peekEPi(&c, 0);
    font = _ZN11GameContext7getFontEv(GetGlobalContext());
    self->canvas.funcs = &data_020de5cc;
    *(u32*)REGW(0x217d354, 0x217d334, 0x217d414) = self->f78;
    self->f30 += (s16)a5_20c5e00(&self->canvas, font, self->f30, self->f32, 1, (u16)ch);
    self->glyphDrawn = 1;
}
// rom: 0x020a12e0 Cls_0211ed88_vf01
extern "C"
void Cls_0211ed88_vf01(ObjV80* p)
{
    ++p->f34;
    if (p->centered) p->f30 = ((s32)p->canvas.width * 8 - p->table[p->f34]) / 2;
    else p->f30 = 0;
    p->f32 += p->f76;
}
// rom: 0x020a1330 Cls_0211ed88_vf02
extern "C" void Cls_0211ed88_vf02(void) {}
// rom: 0x020a1334 Cls_0211ed88_vf03
extern "C" void Cls_0211ed88_vf03(void) {}
// rom: 0x020a1338 Cls_0211ed88_vf04
extern "C" void Cls_0211ed88_vf04(void) {}
// rom: 0x020a133c Cls_0211ed88_vf05
extern "C" void Cls_0211ed88_vf05(void) {}
// rom: 0x020a1340 Cls_0211ed88_vf06
extern "C" void Cls_0211ed88_vf06(ObjV80* p) {
    p->log[p->f79 * 2] = p->f30 / 8;
    p->log[p->f79 * 2 + 1] = p->f32 / 8;
    p->f79 = p->f79 + 1;
}
// rom: 0x020a1390 Cls_0211ed88_vf07
extern "C" void Cls_0211ed88_vf07(void) {}
// rom: 0x20a1394 Cls_0211ed88_vf08
extern "C"
void Cls_0211ed88_vf08(ObjV80* self, unsigned int index)
{
    PathPatternTable table = data_020de5f4;
    unsigned short packed = table.values[index];
    unsigned short encoded = ((packed & 0xc0) << 6) | 0x400 | (packed & 0x3f);
    int selected = g_stageInfo.mode == 1 || g_stageInfo.mode == 4;
    unsigned char* data;
    if (selected) data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x286);
    else data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1be);
    blitPattern(data + (((unsigned int)encoded << 24) >> 17), &self->canvas, self->f30, self->f32 + self->f77);
    self->f30 += 16;
}
// rom: 0x20a1470 Cls_0211ed88_vf09
extern "C"
void Cls_0211ed88_vf09(ObjV80* self, unsigned int index)
{
    PathIconTable table = data_020de5d8;
    unsigned short packed = table.values[index];
    unsigned short encoded = ((packed & 0xc0) << 6) | 0x400 | (packed & 0x3f);
    int selected = g_stageInfo.mode == 1 || g_stageInfo.mode == 4;
    unsigned char* data;
    if (selected) data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x286);
    else data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1be);
    if (index == 3) encoded = 0x21;
    if (index == 4) encoded = 0x22;
    blitPattern(data + (((unsigned int)encoded << 24) >> 17), &self->canvas, self->f30, self->f32 + self->f77);
    if (self->f30 > 0) self->f30 = (self->f30 + 7) & 0xf8;
    PathTileRow* rows = (PathTileRow*)(self->screen + ((self->f32 / 8) * 32 + self->f30 / 8));
    for (int row = 0; row < 2; ++row) {
        rows[row].cells[0] = (rows[row].cells[0] & 0xfff) | (self->log[8] << 12);
        rows[row].cells[1] = (rows[row].cells[1] & 0xfff) | (self->log[8] << 12);
    }
    self->f30 += 16;
}
// rom: 0x020a15e0 Cls_0211ed88_vf10
extern "C"
int Cls_0211ed88_vf10(int r0, int r1)
{
    int r2;
    r2 = F(s16, r0, 48);
    r1 = r1 << 16;
    r1 = r2 + ((s32)r1 >> 16);
    F(u16, r0, 48) = r1;
    return r0;
}
// rom: 0x020a15f4 Cls_0211ed88_vf11
extern "C"
int Cls_0211ed88_vf11(int r0)
{
    int r1;
    r1 = 1;
    F(u8, r0, 131) = r1;
    return r0;
}
// rom: 0x020a1600 Cls_0211ed88_vf12
extern "C" void Cls_0211ed88_vf12(void) {}
// rom: 0x020a1604 Cls_0211ed88_vf13
extern "C" void Cls_0211ed88_vf13(void) {}
// rom: 0x020a1608 Cls_0211ed88_vf14
extern "C" void Cls_0211ed88_vf14(void) {}
// rom: 0x020a160c Cls_0211ed88_vf15
extern "C" void Cls_0211ed88_vf15(void) {}
// rom: 0x020a1610 Cls_0211ed88_vf16
extern "C" void Cls_0211ed88_vf16(void) {}
// rom: 0x020a1614 func_020a1614
extern "C" void func_020a1614(u8* self, int count, const u16* src) {
    for (int i = 0; i < count; i++) ((u16*)(self + 0x36))[i] = src[i];
}
// rom: 0x020a1644 func_020a1644
extern "C" int func_020a1644(int r0, int r1)
{
    F(u8, r0, 131) = r1;
    return r0;
}
// rom: 0x020a164c func_020a164c
extern "C" void func_020a164c(ObjV80* self, int value)
{
    self->canvas.funcs->clear(&self->canvas, value & 15);
}
struct Fa_Pick { void* vptr; struct Fa_PickSub* sub; s32 f08; };
struct Fa_PickSub { u8 pad[0x14]; s32 f14, f18, f1c, f20; };

// rom: 0x020a1668 Cls_0211ed78_vf00
extern "C" s32 Cls_0211ed78_vf00(Fa_Pick* o, u32 which) {
    s32 r = 0;
    Fa_PickSub* s = o->sub;
    if (s != 0) {
        switch (which) {
        case 0: r = s->f14; break;
        case 1: r = s->f18; break;
        case 2: r = s->f1c; break;
        case 3: r = s->f20; break;
        }
    } else
        r = o->f08;
    return r;
}
// rom: 0x020a16c0 Cls_0211ed78_vf01
extern "C" void Cls_0211ed78_vf01(void) {}
extern "C" char data_0211ede0[]; // 0x0211ede0

// rom: 0x020a16c4 Cls_0211edd8__ct
extern "C" void* Cls_0211edd8__ct(u8* self) {
    *(void**)self = data_0211ede0;
    *(u16*)(self + 4) = 0;
    for (int i = 0; i < 0x20; i++) ((u16*)(self + 0xc))[i] = 0;
    *(u16*)(self + 6) = 0;
    *(u16*)(self + 8) = 0;
    *(u16*)(self + 0xa) = 0;
    *(u16*)(self + 0x4c) = 0;
    return self;
}
// rom: 0x020a1704 Cls_0211edd8_vf17
extern "C"
int Cls_0211edd8_vf17(int r0)
{
    int r1, r2;
    r2 = (F(s16, r0, 10));
    r1 = F(s16, r0, 4);
    r2 = ((r0) + ((r2) << 1));
    r2 = (F(u16, r2, 12));
    if ((r2) > r1) {
        F(u16, r0, 4) = (r2);
    }
    r1 = (r0) + 12;
    if (r1 != 0) {
        r1 = F(s16, r0, 6);
        r1 = r1 + 1;
        F(u16, r0, 6) = r1;
    } else {
        r1 = F(s16, r0, 8);
        r1 = r1 + 1;
        F(u16, r0, 8) = r1;
    }
    r1 = F(s16, r0, 10);
    r1 = r1 + 1;
    F(u16, r0, 10) = r1;
    return r0;
}
// Cls_0211edd8: histogram of a 32-entry u16 series.
struct Fa_Hist {
    void* vptr;       // +0x00
    s16 f04;          // +0x04 maximum so far
    s16 f06;          // +0x06 count of non-zero samples
    s16 f08;          // +0x08 count of zero samples
    s16 f0a;          // +0x0a read index
    u16 table[0x20];  // +0x0c
    u16 f4c;          // +0x4c
};

// rom: 0x20a1748 Cls_0211edd8_vf00
extern "C"
void Cls_0211edd8_vf00(Fa_Hist* self, const HistogramCursor* input)
{
    HistogramCursor cursor = {input->encoding, input->data, input->byteLength};
    int code = _ZN6Cursor4peekEPi(&cursor, 0);
    NNSG2dFont* font = _ZN11GameContext7getFontEv(GetGlobalContext());
    unsigned short glyph = NNS_G2dFontGetGlyphIndex(font, (unsigned short)code);
    if (glyph == 0xffff) glyph = font->info->alterIndex;
    const NNSG2dCharWidths* widths = NNS_G2dFontGetCharWidthsFromIndex(font, glyph);
    self->table[self->f0a] += (unsigned short)widths->charWidth;
    ++self->f4c;
}
// rom: 0x020a17e8 Cls_0211edd8_vf01
extern "C" void Cls_0211edd8_vf01(Fa_Hist* h) {
    u16 v = h->table[h->f0a];
    if (v > h->f04) h->f04 = v;
    if (h->table[h->f0a] != 0) h->f06 = h->f06 + 1;
    else h->f08 = h->f08 + 1;
    h->f0a = h->f0a + 1;
}
struct R2b_Ctl {
    u8 r2b_pad[0x28];
    u8 r2b_init[0x38];
    u8 r2b_f060[4];
    u16 r2b_f064;
    u8 r2b_f066;
    u8 r2b_f067;
    u8 r2b_f068;
    u8 r2b_f069;
    u8 r2b_f06a;
    u8 r2b_f06b[5];
    u16 r2b_f070;
    u16 r2b_f072;
    s16 r2b_f074;
    s16 r2b_f076;
    u32 r2b_f078;
};
// --- 0x020a1838 (44 B): zero seven bytes, set byte +7 to 1 -------------------------
// rom: 0x020a1838 func_020a1838
extern "C" void func_020a1838(void* p)
{
    u8* b = (u8*)p;
    b[0] = 0;
    b[3] = 0;
    b[5] = 0;
    b[1] = 0;
    b[4] = 0;
    b[6] = 0;
    b[2] = 0;
    b[7] = 1;
}
// rom: 0x20a1864 func_020a1864
extern "C" void func_020a1864(u8* o, u8 n, const u8* pairs, u8 x)
{
    u32 i;
    o[0] = 1;
    o[3] = n;
    o[5] = x;
    o[2] = 10;
    o[1] = 0;
    o[4] = 0;
    o[6] = 0;
    for (i = 0; i < o[3]; i++) {
        *(u32*)(o + 8 + i * 8) = pairs[i * 2];
        *(u32*)(o + 0xc + i * 8) = pairs[i * 2 + 1];
    }
}
// rom: 0x20a18c4 func_020a18c4
extern "C" u16 data_0212c510[];
extern "C" u16 data_0212c58c[];
extern "C" u8 g_0212c504[];
struct MenuSel { u8 state; u8 pad1; u8 timer; u8 count; s8 cursor; u8 pad5; u8 result; s8 sound; };
extern "C"
void func_020a18c4(MenuSel* s)
{
    u16 keys;
    u8 old;
    void* ctx = GetGlobalContext();
    keys = data_0212c510[0];
    if (((int (*)(void*))_Z11Game_IsBusyv)(ctx))
        keys = data_0212c58c[g_0212c504[0]];
    else
        WmManager_instance();
    switch (s->state) {
    case 0:
        return;
    case 1:
        if (--s->timer == 0) s->state = 2;
        break;
    case 2:
    case 3:
        break;
    }
    if (s->count == 0) {
        s->state = 3;
        return;
    }
    if (s->state < 2) return;
    old = s->cursor;
    if (keys & 0x40) s->cursor--;
    if (keys & 0x80) {
        s->cursor++;
    } else if (keys & 1) {
        s->state = 3;
        s->result = 1;
        if (s->sound != 0) a5_sound(0x3e);
    } else if ((keys & 8) || (keys & 2)) {
        s->state = 3;
        s->result = 2;
    }
    Node_Sync2(&s->cursor, 0, (s8)(s->count - 1));
    if (old != s->cursor && s->sound != 0) a5_sound(0x3d);
}
// rom: 0x020a1a1c func_020a1a1c
extern "C" int func_020a1a1c(int r0)
{
    int r1, r2;
    r1 = 0;
    r2 = 124;
    return MI_CpuFill8((void*)r0, r1, r2);
}
// --- 0x020a1a30 (88 B): constructor for the 0x0b4-stride record -------------------
// rom: 0x020a1a30 func_020a1a30
extern "C" void func_020a1a30(u8* self, void* dst)
{
    F(u16, self, 0x64) = 0;
    F(u8, self, 0x67) = 2;
    F(u16, self, 0x70) = 1;
    F(u16, self, 0x72) = 1;
    F(u16, self, 0x74) = 0;
    F(u16, self, 0x76) = 0x200;
    F(u32, self, 0x78) = 0;
    F(u8, self, 0x68) = 0;
    F(u8, self, 0x6a) = 0;
    ((void (*)(void*, void*))func_020a1838)(self, dst);
    func_02015af8(dst, self + 0x28, 0x38);
}
// rom: 0x20a1a88 func_020a1a88
// Opens a prompt window that func_020a1a30 has set up: puts the frame's tiles in front of the text's, makes the
// window as large as `message` needs, and starts its opening animation.
extern "C"
void func_020a1a88(u8* self, u32 message, u16 row, u8 firstChoice, u8 smallTileSet)
{
    struct SolidPixels { u32 byColor[16]; };
    PromptWindow* window = (PromptWindow*)self;
    u32 size;
    SolidPixels solid;
    solid = *(const SolidPixels*)(u32)gSolidPixels;

    window->firstChoice = firstChoice;
    window->state = PROMPT_OPENING;
    window->scale = 0;
    window->unk6C = 0x10;
    window->smallTileSet = smallTileSet;
    window->row = row;
    window->message = message;
    window->scaleSpeed = PROMPT_SCALE_SPEED;

    if (window->frame & PROMPT_FRAME_SHOWN) {
        u8* graphics = ((u8* (*)(...))getDataSize)(GetGlobalContext(), &size, PROMPT_FRAME_GRAPHICS);
        window->backPixels = solid.byColor[window->backColor];
        if (window->smallTileSet) {
            MIi_CpuCopyFast(graphics + (((window->frame & PROMPT_FRAME_STYLE) * size) >> 1), window->tiles, PROMPT_SMALL_FRAME_BYTES);
            MI_CpuFill8(window->tiles + PROMPT_SMALL_FRAME_BYTES, (u8)window->backPixels, TILE_BYTES);
            window->tiles += PROMPT_SMALL_TEXT_TILES;
        } else {
            MIi_CpuCopyFast(graphics + PROMPT_FRAME_SOURCE, window->tiles + PROMPT_FRAME_TILES, PROMPT_FRAME_BYTES);
            MI_CpuFill8(window->tiles + PROMPT_BACK_TILE, (u8)window->backPixels, TILE_BYTES);
            window->tiles += PROMPT_TEXT_TILES;
        }

        s32 measured = ((s32 (*)(u32, u32, u32))Msg_Measure)(message, 1, window->messages);
        s32 width = window->width;
        s32 height = (measured >> 24) * window->blankLineHeight + (u8)(measured >> 16) * 2;
        if (width == 0)
            width = (u16)measured;
        if (window->maxWidth < width)
            width = window->maxWidth;
        window->tilesWide = (width + 7) / 8;
        window->height = height;
        window->tilesHigh = height;
    }

    PromptMenu_Reset(window);
    window->menu.sounds = window->hasSounds != 0;
    if (window->hasSounds != 0)
        a5_sound(SFX_PROMPT_OPEN);
    gMessageState = MESSAGE_PROMPT;
}
// rom: 0x20a1c60 func_020a1c60
extern "C" void func_020a1c60(u8* o, s32* a, s32* b, s32* c, s32* d)
{
    s16 w = (*(s16*)(o + 0x70) * *(s16*)(o + 0x74)) >> 12;
    s16 h = (*(s16*)(o + 0x72) * *(s16*)(o + 0x74)) >> 12;

    if (w < 3) w = 2;
    if (h < 3) h = 2;
    if (o[0x3b] & 0x10)
        *b = 0xc - (h / 2 + 1);
    else
        *b = *(s16*)(o + 0x6e) + (*(s16*)(o + 0x72) - h) / 2;
    if (o[0x3b] & 1)
        *a = 0x10 - ((s16)((w + 1) & 0xfe) / 2 + 1);
    *d = h + 2;
    *c = h + 2;

}
// rom: 0x20a1d08 func_020a1d08
extern "C" int func_020a1d08(u8* p)
{
    s8 v = F(s8, p, 0x67);
    if (v == 0 || v == 6)
        return 0;
    return 1;
}
// rom: 0x020a1d20 func_020a1d20
extern "C"
int func_020a1d20(int r0)
{
    int r1;
    r1 = F(s8, r0, 103);
    if (r1 != 6) {
        r0 = (0);
    } else {
        r0 = (F(u8, r0, 6));
    }
    return r0;
}
// --- 0x020a1d34 (68 B): accumulate two halfwords, clamp at 0x1000 -----------------
extern "C" void func_020a1d78(R2b_Ctl* c);

// rom: 0x020a1d34 func_020a1d34
extern "C" s32 func_020a1d34(R2b_Ctl* c)
{
    c->r2b_f074 = (u16)(c->r2b_f074 + c->r2b_f076);
    if ((s16)c->r2b_f074 >= 0x1000)
        c->r2b_f074 = 0x1000;
    func_020a1d78(c);
    return (s16)c->r2b_f074 == 0x1000;
}
// rom: 0x20a1d78 func_020a1d78
extern "C"
void func_020a1d78(R2b_Ctl* c)
{
    u16* p;
    s16 sc = F(s16, c, 0x74);
    s16 w0 = F(s16, c, 0x70);
    s16 h0 = F(s16, c, 0x72);
    s16 w = (w0 * sc) >> 12;
    s16 h = (h0 * sc) >> 12;
    u8 fl;
    if (w < 3) w = 2;
    if (h < 3) h = 2;
    fl = F(u8, c, 0x3b);
    p = F(u16*, c, 0x28);
    if (fl & 0x10) p += (12 - (h / 2 + 1)) * 32; else p += ((h0 - h) / 2) * 32;
    if (fl & 1) {
        w = (w + 1) & 0xfe;
        p += 16 - (w / 2 + 1);
    }
    {
        u16 t;
        if (F(u8, c, 0x69) == 0) t = (F(u16, c, 0x38) & 0x3ff) - 8; else t = F(u16, c, 0x38) & 0x3ff;
        func_0204ad38(p, w, h, (u16)(((F(u8, c, 0x3a) & 0xf0) << 8) | t));
    }
    {
        u16 fill = F(u16, c, 0x38) + 7;
        p++;
        while (h-- > 0) {
            u16* q;
            p += 32;
            q = p;
            { int n = w; while (n-- > 0) *q++ = fill; }
        }
    }
}
// rom: 0x20a1ebc func_020a1ebc
extern "C"
void func_020a1ebc(int r0, int r1)
{
    u16* p;
    s16 sc = F(s16, r0, 0x74);
    s16 w0 = F(s16, r0, 0x70);
    s16 h0 = F(s16, r0, 0x72);
    s16 w = (w0 * sc) >> 12;
    s16 h = (h0 * sc) >> 12;
    u8 fl;
    if (w < 3) w = 2;
    if (h < 3) h = 2;
    fl = F(u8, r0, 0x3b);
    p = F(u16*, r0, 0x28);
    if (fl & 0x10) p += (12 - (h / 2 + 1)) * 32; else p += ((h0 - h) / 2) * 32;
    if (fl & 1) {
        w = (w + 1) & 0xfe;
        p += 16 - (w / 2 + 1);
    }
    WinBar(p, w, h, 0);
    p++;
    while (h-- > 0) {
        u16* q;
        p += 32;
        q = p;
        { int n = w; while (n-- > 0) *q++ = 0; }
    }
}
// rom: 0x20a1fbc func_020a1fbc
struct WinDesc { u16* p; u8 pad04[0xc]; u16 h10; u8 pad12; u8 flags; u8 pad14[7]; u8 b1b; u8 pad1c[0x18]; u32 f34; };
extern "C"
void func_020a1fbc(u8* self)
{
    WinDesc d;
    GameContext* ctx;
    func_02015d0c(self + 0x28, &d, 0x38);
    if (d.flags & 0x10)
        d.p += (12 - (F(s16, self, 0x72) / 2 + 1)) * 32;
    d.p += 32;
    d.h10 += 8;
    if (d.flags & 1) {
        func_0204c2e0(F(u16, self, 0x64), 0, d.f34);
        d.p += 16 - F(s16, self, 0x70) / 2;
        d.b1b = F(s16, self, 0x70) << 3;
    }
    ctx = static_cast<GameContext*>(GetGlobalContext());
    func_020a1100(&ctx->v80, 2);
    func_020a1108(&ctx->v80, 0x10);
    func_020a0fec(&ctx->v80, &d, F(u16, self, 0x64));
    func_020a164c(&ctx->v80, F(int, self, 0x78));
    showMessage(GetGlobalContext(), F(u16, self, 0x64), d.f34, &ctx->v80, 0);
    F(u32, self, 0x60) = (u32)ctx->v80.screen;
    func_020a1864(self, ctx->v80.f79, ctx->v80.log, 1);
    self[4] = self[0x68];
}
// rom: 0x020a20e0 func_020a20e0
extern "C"
int func_020a20e0(int r0)
{
    int r1, r4;
    r4 = (r0);
    r1 = F(s8, r4, 103);
    if (r1 == 0) {
        return r0;
    }
    func_020a1ebc(r0, r1);
    r0 = 0;
    F(u8, r4, 103) = r0;
    F(u16, r4, 116) = r0;
    return r0;
}
// rom: 0x20a2108 func_020a2108
extern "C" void func_020a2108(u8* p)
{
    if (func_020a1d08(p) != 0) {
        F(u8, p, 0x67) = 5;
        if (F(s8, p, 0x66) != 0)
            a5_sound(0x44);
    }
}
// rom: 0x020a2138 func_020a2138
extern "C"
int func_020a2138(int r0, int r1)
{
    F(u8, r0, 102) = r1;
    r1 = F(s8, r0, 102);
    if (r1 != 0) {
        r1 = 1;
    } else {
        r1 = 0;
    }
    F(u8, r0, 7) = r1;
    return r0;
}
// rom: 0x20a2154 func_020a2154
struct SelCell { s32 x; s32 y; };
struct SelGrid { u8 mode; u8 pad1[2]; u8 count; s8 sel; u8 pad5[3]; SelCell cells[1]; };
extern "C"
int func_020a2154(u8* o)
{
    SelGrid* g = (SelGrid*)o;
    u16* map;
    u16 saved;
    u16 v;
    u32 i;
    GetGlobalContext();
    map = F(u16*, o, 0x60);
    for (i = 0; i < *(volatile u8*)&g->count; i++) {
        if (i != g->sel) {
            saved = map[g->cells[i].x + g->cells[i].y * 32];
            break;
        }
    }
    ((void (*)(u8*))func_020a18c4)(o);
    if (g->mode != 3) {
        u8 f = o[0x69];
        u16 x = F(u16, o, 0x38);
        u8 hi = o[0x6a];
        v = (f == 0 ? (x & 0x3ff) - 8 : (x & 0x3ff)) | (hi << 12);
        v += 5;
        for (i = 0; i < g->count; i++) {
            s32 idx = g->cells[i].x + g->cells[i].y * 32;
            if (i == g->sel) {
                map[idx] = v;
                map[idx + 0x20] = v + 1;
            } else {
                map[idx] = saved;
                map[idx + 0x20] = saved;
            }
        }
        return 0;
    }
    return 1;
}
// rom: 0x20a2268 func_020a2268
extern "C" int func_020a2268(u8* self)
{
    func_02015c28(g_poolScratch, 0, 0x800);
    F(s16, self, 0x74) -= F(s16, self, 0x76);
    if (F(s16, self, 0x74) <= 0) {
        ((int (*)(u8*))func_020a1ebc)(self);
        F(s16, self, 0x74) = 0;
    } else {
        func_020a1d78((R2b_Ctl*)self);
    }
    return F(s16, self, 0x74) == 0;
}
// rom: 0x20a22cc func_020a22cc
extern "C" int func_020a22cc(u8* self)
{
    int ret = 0;
    switch (F(s8, self, 0x67)) {
    case 2:
        if (func_020a1d34((R2b_Ctl*)self) != 0)
            F(u8, self, 0x67) = 3;
        break;
    case 3:
        ((void (*)(u8*))func_020a1fbc)(self);
        F(u8, self, 0x67) = 4;
        break;
    case 4:
        if (((int (*)(u8*))func_020a2154)(self) != 0) {
            F(u8, self, 0x67) = 5;
            if (F(s8, self, 0x66) != 0)
                a5_sound(0x44);
        }
        break;
    case 5:
        if (func_020a2268(self) != 0)
            F(u8, self, 0x67) = 6;
        break;
    case 6:
        F(u8, self, 0x67) = 0;
        g_0217D384[0] = 0;
        ret = 1;
        break;
    }
    return ret;
}
// rom: 0x020a237c Cls_0211ed88_vf17
extern "C" void Cls_0211ed88_vf17(void) {}
