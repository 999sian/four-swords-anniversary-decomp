// Slice 16b2: 0x020AE318..0x020AFB4C -- the name-plate (Cls_021250d8) helper family:
// the packed group-word accessors, five virtual slots of the 0x021250D8 vtable (vf00/01/03/04/07),
// the two big plate state machines, and the glyph/string-encoding table walks.
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"

// The shared data region moves by -0x20 in USA and +0xc0 in JPN.
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))


extern "C" void func_020a2d30(...);

extern "C" void func_0202a2a0(...);

extern "C" void func_020ae968(...);

extern "C" void func_020af1f4(...);

extern "C" void func_020af978(...);

extern "C" void a5_sound(...);

extern "C" void func_020af0b0(...);

extern "C" const s32 data_020de85c[];
extern "C" void func_020af380(...);
extern "C" void func_020ae7a8(...);
extern "C" void func_020aea40(...);

extern "C" void MI_CpuFill8(...);
extern "C" const s32 data_020de838[];
extern "C" int Vram_LayerFree(void* layer);
extern "C" void func_020af104(...);
extern "C" void func_020af424(...);

extern "C" void func_020ae318(...);
extern "C" void _ZN11GameContext11getLanguageEv(...);
extern "C" void data_020debac(...);
extern "C" const s32 data_020de840[];
extern "C" void func_020af344(...);
extern "C" void func_020af4a0(...);

extern "C" void func_020ae338(...);
extern "C" void data_0212510c(...);
extern "C" void data_02125570(...);
extern "C" const s32 data_020de84c[];
extern "C" void _Z15Scene7_AddEntryP9SceneWorki(...);
extern "C" const s32 data_020de864[];

extern "C" void func_020ae4a4(...);
extern "C" void func_020ae830(...);
extern "C" void data_02125574(...);
extern "C" const s32 data_020de83c[];
extern "C" void func_020ae8c0(...);
extern "C" void Vram_Blit(void* p, int a, int b, u32 tex, int mode);
extern "C" u8 data_0217fe14[], data_0217fe6c[], data_0217f36c[], data_0217f314[];
extern "C" void DC_FlushRange(...);
extern "C" void MIi_CpuCopyFast(...);

EXTERN_C_DECL void func_020ae908(...);
EXTERN_C_DECL void L_020af140(void* self);


EXTERN_C_DECL const u32 data_02125560[4]; // 0x02125560
EXTERN_C_DECL u8 Slot50_table[]; // 0x021350b0

EXTERN_C_DECL void Node_Reset(void* self); // 0x020acd98
EXTERN_C_DECL void Node_Scroll(s32 x, s32 y, s32 dx, s32 dy); // 0x020ac038
EXTERN_C_DECL u8* NNS_G2dFontGetCharWidthsFromIndex(void* font, u32 idx); // 0x020c4f2c
EXTERN_C_DECL u32 NNS_G2dFontGetGlyphIndex(void* font, u32 code); // 0x020c4ee4
EXTERN_C_DECL void* _ZN11GameContext7getFontEv(void); // 0x0208dfc0

// --- external helpers -----------------------------------------------------------------
extern "C" s32 func_02015528(u32 a);
extern "C" void func_02019dd4(void);
extern "C" void func_02076fe0(s32 a);
extern "C" void func_020ad964(void* a, s32 b);
extern "C" s32 func_020acd74(void* a);
extern "C" void func_020ace40(void* a);
extern "C" void func_020ac038(s32 a, s32 b, s32 c, s32 d);
extern "C" void func_020ac308(void);
extern "C" void func_020a7480(s32 a);
extern "C" void func_020a72b0(s32 a);
extern "C" void func_020a2df4(s32 a, s32 b);
extern "C" u8* func_020a2efc(s32 a);
extern "C" void func_020a2b14(void* a, s32 b, void* c);
extern "C" void func_020184b8(void* a, u32 b);
extern "C" void func_02015b5c(void* a, void* b, u32 c);
extern "C" void func_02015b10(s32 a, void* b, s32 c);
extern "C" void func_02015b94(void* a, s32 b, s32 c);
extern "C" s32 func_02012b30(s32 a);
extern "C" void func_0209b508(void* a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void func_0209b3d8(void* a, s32 b, s32 c, s32 d, u32 e);
extern "C" s32 func_020c4ee4(void* font, u32 code);
extern "C" u8* func_020c4f2c(void* font, u32 idx);
extern "C" void* func_020208da4c(void);
extern "C" s32 func_0208dfa4(void);
extern "C" void* func_0208dfc0(void* ctx);
extern "C" void* func_0208fc6c(void* p);
extern "C" void func_02053258(u32 a);
extern "C" void Vram_LoadScr(int bank, const void* src, u32 off, u32 n);
extern "C" void Vram_LoadChr(int bank, const void* src, u32 off, u32 n);
extern "C" void func_020acca0(void* a, u32 b, u32 c, u32 d, u32 e);
extern "C" void func_020acd98(void* self);   // LayerNode::vf00, 0x020ACD98
extern "C" void* func_020ae540(void* self, s32 a);
extern "C" u16 func_020ae954(void* self);
extern "C" void func_020ae72c(void* self);
extern "C" void func_020af17c(void* self);
extern "C" s32 func_020af050(void* self, s32 a, s32 b);
extern "C" s32 func_020afb4c(void* self, u32 code);
extern "C" s32 func_020afb94(void* self, u32 code);
extern "C" s32 func_020afc0c(void* self, u32 code);

// Field extractions are written as literal shift pairs, not as masks: a W-bit field at bit
// offset B lowers to `lsl #(32-W-B)` + `lsr #(32-W)`, and mwcc folds the closing shift into
// the consuming `orr` as a shifted register operand.  So bits 0..3 are `(*p << 28) >> 28`,
// bits 4..6 are `(*p << 25) >> 29` and bit 7 is `(*p << 24) >> 31` (unsigned).  Written as
// `*p & 0xf` and friends mwcc emits a plain `and` and the words do not match.

// --- the plate ------------------------------------------------------------------------
// +0x34 is a seven-entry u16 glyph buffer; +0x42..+0x4E is the cursor/editing state the
// two state machines below drive; +0x4A/0x4C/0x4D are a 6x6 glyph-grid coordinate.
struct Cls_021250d8 {
    u8   pad00[4];
    s32  kind;                  // +0x04
    u8   pad08[0x28];
    u8*  src;                   // +0x30
    u16  slot[7];               // +0x34
    s8   f42;                   // +0x42  glyph count
    u8   f43;                   // +0x43  anim counter
    u8   f44;                   // +0x44  scroll state
    u8   f45;                   // +0x45  frame tick
    s8   f46;                   // +0x46  cursor row
    s8   f47;                   // +0x47  sub-cursor
    s8   f48;                   // +0x48  held-frame counter
    u8   f49;                   // +0x49  plate state
    s16  f4a;                   // +0x4A  grid index
    s8   f4c;                   // +0x4C  grid col
    s8   f4d;                   // +0x4D  grid row
    s8   f4e;                   // +0x4E  wait timer (ROM loads it ldrsb)
};

// Offsets are load-bearing (every displacement in this file comes from them) and a name that
// restates an offset is a claim, not a check.  src/regions/s05_obj.h is the cautionary case:
// every offset self-consistent, every label off by one.
//
// The ARRAY-BOUND form is the only one that works on mwccarm dsi/1.2p1, and the choice is
// load-bearing.  Measured on this compiler:
//     char q[1/(OFF == n)];                      REJECTED  <- array bounds are always evaluated
//     enum { chk = 1/(OFF == n); };  + referenced REJECTED
//     int  sum = 1/(OFF == n);                   ACCEPTED  <- variable initialisers are not
//     int  x    = 1/(OFF == n);  (in a function)  ACCEPTED
// A variable-initialiser sum -- the form several of us have reported as "probe-verified" --
// compiles clean whatever the offsets are, and a negative control (one offset deliberately
// wrong) leaves the gate byte-identical.  It proves nothing.  Do not rewrite this as one.
// The checks are typedefs: the bound is still evaluated (a wrong offset fails with "illegal
// constant expression") but no one-byte .bss object lands outside the carved .text extent.
#define B2_OFF(f) ((int)(long)&((Cls_021250d8*)0)->f)
typedef char b2_off_kind[1 / (B2_OFF(kind) == 0x04)];
typedef char b2_off_src [1 / (B2_OFF(src)  == 0x30)];
typedef char b2_off_slot[1 / (B2_OFF(slot) == 0x34)];
typedef char b2_off_f42 [1 / (B2_OFF(f42)  == 0x42)];
typedef char b2_off_f43 [1 / (B2_OFF(f43)  == 0x43)];
typedef char b2_off_f44 [1 / (B2_OFF(f44)  == 0x44)];
typedef char b2_off_f45 [1 / (B2_OFF(f45)  == 0x45)];
typedef char b2_off_f46 [1 / (B2_OFF(f46)  == 0x46)];
typedef char b2_off_f47 [1 / (B2_OFF(f47)  == 0x47)];
typedef char b2_off_f48 [1 / (B2_OFF(f48)  == 0x48)];
typedef char b2_off_f49 [1 / (B2_OFF(f49)  == 0x49)];
typedef char b2_off_f4a [1 / (B2_OFF(f4a)  == 0x4a)];
typedef char b2_off_f4c [1 / (B2_OFF(f4c)  == 0x4c)];
typedef char b2_off_f4d [1 / (B2_OFF(f4d)  == 0x4d)];
typedef char b2_off_f4e [1 / (B2_OFF(f4e)  == 0x4e)];
#undef B2_OFF

// 8-byte dimension pairs.
struct V2 { s32 a, b; };
// 8-byte size pair returned through a pointer.
struct Pair { s32 a, b; };
static inline Pair Pair_Make(s32 a, s32 b) { Pair p = {a, b}; return p; }
extern "C" u8 data_020dec1c[];
extern "C" u8 data_020deca0[];
extern "C" V2 data_020deba8[];
extern "C" V2 g_dim1;               // 0x020DE84C
extern "C" V2 g_dim2;               // 0x020DE85C
extern "C" V2 g_dim3;               // 0x020DE864
extern "C" V2 g_w8[3];              // 0x020DEBA8
extern "C" s32 g_grpA[0x40];        // 0x020DEAC8  8 groups of 16 bytes
extern "C" s32 g_grpB[0x20];        // 0x020DEB28
extern "C" s32 g_slotW[0x10];       // 0x020DEAB8
extern "C" u16 g_w3[3];             // 0x020DEB88
extern "C" const u16 g_codeA[];     // 0x020DEBC8  0-terminated code table (ROM rodata)
extern "C" const u16 g_codeB[];     // 0x020DEB90
extern "C" u32 g_map838;            // 0x020DE838
extern "C" u32 g_map83c;            // 0x020DE83C
extern "C" u32 g_map840;            // 0x020DE840
extern "C" u8  g_rows[];            // 0x02125560  0x34-byte font rows
extern "C" u32 g_namebase[0x2000];   // 0x021806F0
extern "C" u8  g_nameRows[];        // 0x021350B0  0x50-byte rows
extern "C" s8  g_nameRows2[];       // 0x021350F7
extern "C" u32* g_sub7;             // 0x0217E6F0
extern "C" u32* g_0212510c;        // 0x0212510C
extern "C" u32* g_plateG;           // 0x0217F6F0
extern "C" u8 g_plateA[];            // 0x0217F314
extern "C" u8 g_plateB[];            // 0x0217F36C
extern "C" u8 g_plateC[];            // 0x0217F3C4
extern "C" u8 g_plateD[];            // 0x0217F83C
extern "C" u8 g_plateE[];            // 0x0217FE14
extern "C" u8 g_plateF[];            // 0x0217FE6C
extern "C" u8* g_vramPool;          // 0x02180DA4
extern "C" u16* g_input;            // 0x0212C510

// g_dlCtx points at the display-list staging block; +0x14 holds its buffer base.
struct DlCtx { u32 pad00[5]; u32 data; u8 pad18[0x1e8]; };
#define g_dlCtx (*(DlCtx*)REGW_DATA(0x2180cbc))   // no dsd symbol at this address

// --- forward refs ---------------------------------------------------------------------
s32 GrpA_Get(s32 i, u32* p);
s32 GrpB_Get(s32 i, u32* p);
u32 Plate_GroupOf(s32 n, s32* t);
u16 Plate_Glyph(Cls_021250d8* self, s32 i);
void Cls_021250d8_PlateSize(Pair* out, Cls_021250d8* self);
void Cls_021250d8_SlotSize(Pair* out, Cls_021250d8* self);
void Plate_BlitAll(Cls_021250d8* self);
void Plate_Measure(Cls_021250d8* self, s32 idx, s32 want);
void Plate_Full(Cls_021250d8* self);
void Plate_Pop(Cls_021250d8* self);
void Plate_Clamp(Cls_021250d8* self, u8* p);
void Plate_Flush(Cls_021250d8* self);
void Plate_Anim(Cls_021250d8* self);
void Plate_Push(Cls_021250d8* self);
s32 Plate_AllSpace(Cls_021250d8* self);
s32 Plate_Backspace(Cls_021250d8* self, u32 code);
s32 Plate_CodeOK(void* self, u32 code);
void Cls_021250d8_vf01(Cls_021250d8* self);
void Plate_VramTiles(Cls_021250d8* self, s32 a);
void func_020af8c8(void);

// rom: 0x020ae318 GrpA_Get
s32 GrpA_Get(s32 i, u32* p) {
    return *(s32*)((u8*)g_grpA + ((*p << 25) >> 29) * 16 + i * 4);
}

// rom: 0x020ae338 GrpB_Get
s32 GrpB_Get(s32 i, u32* p) {
    return *(s32*)((u8*)g_grpB + ((*p << 25) >> 29) * 16 + i * 4);
}

// rom: 0x020ae358 Plate_SetLowNibble
struct PlateNibble { u32 lo : 4; u32 b4 : 3; u32 rest : 25; };
void Plate_SetLowNibble(u32 a, u32* p)
{
    PlateNibble* b = (PlateNibble*)p;
    if (a == 0) {
        b->lo = 1;
        b->b4 = 0;
        return;
    }
    func_02015528(b->lo);
    b->lo |= 1 << a;
}

// rom: 0x020ae3b0 Plate_PickGlyph
struct PlateGlyphBits { u32 lo : 4; u32 b4 : 3; u32 b7 : 1; u32 rest : 24; };
void Plate_PickGlyph(u32 a, u32* p)
{
    PlateGlyphBits* b = (PlateGlyphBits*)p;
    s32 n;
    s32 k;
    s32 arr[4];
    s32 i;
    if (a == 0) {
        b->lo = 0;
        b->b4 = 0;
        return;
    }
    n = func_02015528(b->lo);
    k = GrpA_Get(a, p);
    b->lo &= ~(1 << a);
    if (!b->b7)
        return;
    for (i = 0; i < 4; i++)
        arr[i] = GrpB_Get(i, p);
    for (; k < n - 1; k++) {
        s32 t = arr[k];
        arr[k] = arr[k + 1];
        arr[k + 1] = t;
    }
    b->b4 = Plate_GroupOf(n - 1, arr);
}

// rom: 0x020ae4a4 Plate_GroupOf
u32 Plate_GroupOf(s32 n, s32* t) {
    if (n <= 0) {
        return 0;
    }
    if (n == 1) {
        return 0;
    }
    if (n == 2) {
        return g_slotW[t[1]];
    }
    switch (t[1]) {
    case 1:
        switch (t[2]) {
        case 2: return 0;
        default: return 1;
        }
    case 2: return t[2] == 1 ? 2 : 4;
    case 3: return t[2] == 1 ? 3 : 5;
    }
    func_02019dd4();
    return 0;
}

#if defined(REGION_JPN)
// rom: 0x020ae4dc func_020ae540
// JPN has a third language table; data_020ded48 is the JPN-only symbol for it.
extern "C" u8 data_020ded48[];
extern "C" void* func_020ae540(void* self, s32 a)
{
    void* p;
    if (a == 0)
        return data_020dec1c;
    p = data_020deca0;
    if (a != 1)
        p = data_020ded48;
    return p;
}
#else
// rom: 0x020ae540 func_020ae540
extern "C" void* func_020ae540(void* self, s32 a)
{
    void* p = data_020dec1c;
    if (a != 0) p = data_020deca0;
    return p;
}
#endif

// rom: 0x020ae558 Cls_021250d8_vf07
s32 Cls_021250d8_vf07(Cls_021250d8* self, void** out, s32 code) {
    s32 d = code - 0x2328;
    void* enc;
    void* str;
    if (d >= 0 && d < 6) {
        enc = func_0208fc6c(self);
        str = (u8*)self + 0x34 + d * 2;
    } else {
        str = func_020ae540(self, self->f47);
        enc = func_0208fc6c(str);
        str = (u8*)str + (d - 6) * 2;
    }
    out[0] = enc;
    out[1] = str;
    out[2] = (void*)2;
    return 1;
}

// rom: 0x020ae5bc Cls_021250d8_vf00
void Cls_021250d8_vf00(Cls_021250d8* self)
{
    u32 t;
    u32 i;
    u32 base;
    Node_Reset(self);
    self->kind = 5;
    self->f49 = 0;
    self->f4a = 0;
    self->f47 = 0;
    self->f46 = 0;
    base = g_namebase[0x6b4 / 4];
    for (t = 0, i = 0; i < 0x47; i++, t += 4) {
        u8* e = (u8*)data_02125560 + i * 0x34;
        *(u32*)(e + 0xc) = t + 0x240;
        *(u32*)(e + 0x18) = 2;
        *(u32*)(e + 0x1c) = 2;
        *(u32*)(e + 8) = base + (t + 0x240) * 32;
    }
}

// rom: 0x020ae634 Cls_021250d8_vf03
asm void Cls_021250d8_vf03(Cls_021250d8* self)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x10
    mov r7, r0
    mov r5, #0
    mov r1, r5
    add r0, r7, #0x34
    mov r2, #0xe
    strb r5, [r7, #0x49]
    strb r5, [r7, #0x42]
    strh r5, [r7, #0x4a]
    strb r5, [r7, #0x46]
    strb r5, [r7, #0x44]
    strb r5, [r7, #0x45]
    strb r5, [r7, #0x48]
    bl MI_CpuFill8
    bl GetGlobalContext
    bl _ZN11GameContext11getLanguageEv
    ldr r4, =REGW_DATA(0x21806f0)
    mov r6, r0
    ldr r1, [r4, #0x6b4]
    mov r0, r5
    mov r2, #0x8000
    bl func_02015b10
    ldr r1, [r4, #0x6ac]
    ldr r0, =data_0212510c
    mov r2, r7
    str r1, [r0, #0x38]
    cmp r7, #0
    ldr r0, =data_0212510c
    addne r2, r7, #0x30
    mov r1, r6
    bl func_020a2b14
    add r0, sp, #0
    mov r1, r7
    bl func_020ae830
    ldr r4, [sp]
    ldr r3, [sp, #4]
    ldr r1, =REGW_DATA(0x217e6f0)
    mov r0, #0
    str r0, [r1, #0xcfc]
    mov r0, r4, lsl #0xc
    str r0, [r1, #0xd04]
    mov r0, r3, lsl #0xc
    str r0, [r1, #0xd08]
    mov r2, #2
    strb r2, [r1, #0xcd5]
    ldr r0, =REGW_DATA(0x217f6f0)
    ldr r1, =0x4001000
    strb r2, [r0, #0xf5]
    ldr r0, [r1]
    str r4, [sp, #8]
    bic r0, r0, #0x1f00
    orr r0, r0, #0x1900
    str r3, [sp, #0xc]
    str r0, [r1]
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x020ae72c func_020ae72c
extern "C" void func_020ae72c(void* self)
{
    u32 i;
    for (i = 6; i < 0x47; i++)
        Plate_Measure((Cls_021250d8*)self, i, 0xe);
    for (i = 0; i < 0x47; i++)
        func_020a2df4(i, 0);
    DC_FlushRange(*(void**)REGW_DATA(0x2180d9c), 0x800);
    Vram_LoadScr(1, *(void**)REGW_DATA(0x2180d9c), 0, 0x800);
}

// NNSG2dCharWidths: left bearing, glyph width, advance.
struct CharW { s8 left; u8 glyphWidth; s8 charWidth; };
// rom: 0x020ae7a8 Plate_Measure
void Plate_Measure(Cls_021250d8* self, s32 idx, s32 want)
{
    u32 code = Plate_Glyph(self, idx);
    u8* p = func_020a2efc(idx);
    void* font;
    GetGlobalContext();
    font = _ZN11GameContext7getFontEv();
    u32 gi = NNS_G2dFontGetGlyphIndex(font, code);
    if (gi == 0xffff)
        gi = *(u16*)(*(u8**)font + 2);
    CharW* w = (CharW*)NNS_G2dFontGetCharWidthsFromIndex(font, gi);
    s16 y = *(s16*)(p + 0x5e);   // the ROM re-stores +0x5E after centring +0x5C
    int x = -w->left;
    x += (want - w->glyphWidth) / 2;
    *(s16*)(p + 0x5c) = x;
    *(s16*)(p + 0x5e) = y;
}

// rom: 0x020ae824 Cls_021250d8_vf04
extern "C" void Cls_021250d8_vf04(void* self)
{
    func_020a2d30(self);
}

#if defined(REGION_JPN)
// rom: 0x020ae7dc Cls_021250d8_PlateSize
extern "C" Pair _Z22Cls_021250d8_PlateSizeP4PairP12Cls_021250d8(Cls_021250d8* self)
{
    Pair t;
    if (self->f46 != 0) {
        t.a = ((V2*)data_020deba8)[self->f46 - 1].a + 0x10;
        t.b = ((V2*)data_020debac)[self->f46 - 1].a + 8;
    } else {
        s32 o = (self->f4a + 6) * 0x34;
        t.a = *(s32*)((u8*)data_02125570 + o) * 8 + 6;
        t.b = *(s32*)((u8*)data_02125574 + o) * 8 + 6;
    }
    return t;
}
#else
// rom: 0x020ae830 Cls_021250d8_PlateSize
extern "C" Pair _Z22Cls_021250d8_PlateSizeP4PairP12Cls_021250d8(Cls_021250d8* self)
{
    Pair t;
    if (self->f46 != 0) {
        t.a = ((V2*)data_020deba8)[self->f46 - 1].a + 0x14;
        t.b = ((V2*)data_020debac)[self->f46 - 1].a + 8;
    } else {
        s32 o = (self->f4a + 6) * 0x34;
        t.a = *(s32*)((u8*)data_02125570 + o) * 8 + 6;
        t.b = *(s32*)((u8*)data_02125574 + o) * 8 + 6;
    }
    return t;
}
#endif

// rom: 0x020ae8c0 Cls_021250d8_SlotSize
extern "C" Pair _Z21Cls_021250d8_SlotSizeP4PairP12Cls_021250d8(Cls_021250d8* self)
{
    const u8* r = (const u8*)data_02125560 + self->f42 * 0x34;
    Pair t;
    t.a = *(s32*)(r + 0x10) * 8 + 8;
    t.b = *(s32*)(r + 0x14) * 8 + 8;
    return t;
}

// rom: 0x020ae908 Plate_Glyph
u16 Plate_Glyph(Cls_021250d8* self, s32 i) {
    s32 b = *(s32*)((u8*)g_rows + (u32)i * 0x34) - 0x2328;
    if (i < 6) {
        return *(u16*)((u8*)self + 0x34 + i * 2);
    }
    return *(u16*)((u8*)func_020ae540(self, self->f47) + (b - 6) * 2);
}

// rom: 0x020ae954 func_020ae954
extern "C" u16 func_020ae954(void* self)
{
    return Plate_Glyph((Cls_021250d8*)self, ((Cls_021250d8*)self)->f4a + 6);
}

// rom: 0x020ae968 Plate_BlitAll
extern "C" void _Z13Plate_BlitAllP12Cls_021250d8(Cls_021250d8* self)
{
    Vram_Blit(data_0217fe14, (data_020de85c[0] - 0x100) << 12, data_020de85c[1] << 12, data_020de838[0], 1);
    Vram_Blit(data_0217fe6c, (data_020de85c[0] - 0x100) << 12, data_020de85c[1] << 12, data_020de838[0], 1);
    Vram_Blit(data_0217f36c, data_020de864[0] << 12, (data_020de864[1] - 0x20) << 12, data_020de838[0], 1);
    Vram_Blit(data_0217f314, data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, data_020de83c[0], 1);
}

// g_scene holds 0x58-byte sprite layers from +0xC24 (data_0217f314 is layer 0): the cursor uses layer 2
// (0x0217F3C4) and layer 15 (0x0217F83C), the plate frame layer 14.  Their +0x28/+0x30/+0x34 words
// are written directly through g_scene; the ROM reaches layers 14/15 via the g_scene+0x1000 literal.
extern "C" u8 data_0217f3c4[], data_0217f83c[];
extern "C" u8 g_scene[];
// JPN has three character sets (f46 modes 1..3, f47 page 0..2); the other regions have two.
#if defined(REGION_JPN)
#define PLATE_SETS 3
#else
#define PLATE_SETS 2
#endif
// rom: 0x020aea40 Plate_Input
void Plate_Input(Cls_021250d8* self)
{
    s8 oldMode;
    s8 oldCol;
    s8 oldRow;

    self->f4c = self->f4a % 5;
    self->f4d = self->f4a / 5;
    oldMode = self->f46;
    func_0202a2a0();
    oldCol = self->f4c;
    oldRow = self->f4d;
    if (self->f44 == 0) {
        switch (g_keyInput) {
        case 8:
            Plate_Full(self);
            break;
        case 2:
            if (self->f42 == 0) {
                Plate_BlitAll(self);
                self->f49 = 3;
                ((u8*)g_namebase)[0x53d] = 0;
                a5_sound(0x44);
                return;
            }
            Plate_Pop(self);
            self->f48 = 8;
            Plate_VramTiles(self, 1);
            break;
        case 1:
            Plate_Push(self);
            break;
        case 0x200:
            self->f47--;
            if (self->f47 < 0)
                self->f47 = PLATE_SETS - 1;
            if (self->f46 >= 1 && self->f46 <= PLATE_SETS) {
                self->f46--;
                if (self->f46 == 0)
                    self->f46 = PLATE_SETS;
            }
            ((void (*)(void*))func_020af8c8)(self);
            func_020ae72c(self);
            a5_sound(0x3e);
            break;
        case 0x100:
            self->f47++;
            if (self->f47 > PLATE_SETS - 1)
                self->f47 = 0;
            if (self->f46 >= 1 && self->f46 <= PLATE_SETS) {
                self->f46++;
                if (self->f46 > PLATE_SETS)
                    self->f46 = 1;
            }
            ((void (*)(void*))func_020af8c8)(self);
            func_020ae72c(self);
            a5_sound(0x3e);
            break;
        case 0x40:
            if (self->f46 != 0) {
                Plate_Clamp(self, (u8*)&self->f4d);
                self->f46 = 0;
                a5_sound(0x3d);
            } else {
                self->f4c = oldCol - 1;
            }
            break;
        case 0x80:
            if (self->f46 == 0) {
                self->f4c = oldCol + 1;
                break;
            }
            Plate_Clamp(self, (u8*)&self->f4d);
            break;
        case 0x10:
            if (self->f46 != 0) {
                self->f46++;
                if (self->f46 >= PLATE_SETS + 3)
                    self->f46 = PLATE_SETS + 2;
                else
                    a5_sound(0x3d);
            } else {
                self->f4d = oldRow + 1;
            }
            break;
        case 0x20:
            if (self->f46 != 0) {
                self->f46--;
                if (self->f46 == 0)
                    self->f46 = 1;
                else
                    a5_sound(0x3d);
            } else {
                self->f4d = oldRow - 1;
            }
            break;
        }
        if (self->f46 == 0) {
            if (self->f4d > 12)
                self->f4d = 12;
            if (self->f4d < 0)
                self->f4d = 0;
            if (self->f4c > 5)
                self->f4c = 5;
            if (self->f4c < 0)
                self->f4c = 0;
            if (oldCol != self->f4c)
                a5_sound(0x3d);
            if (oldRow != self->f4d)
                a5_sound(0x3d);
            self->f46 = func_020af050(self, self->f4c, self->f4d);
            if (self->f46 != 0)
                self->f4c = 4;
        }
        if (Vram_LayerFree(data_0217f314) == 0x1000) {
            if (self->f42 == 0)
                Vram_Blit(data_0217f314, data_020de84c[0] << 12, data_020de84c[1] << 12, data_020de83c[0], 2);
            else
                Vram_Blit(data_0217f314, data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, data_020de83c[0], 1);
        }
    }
#if defined(REGION_JPN)
    L_020af140(self);
#else
    func_020af17c(self);
#endif
    self->f4a = self->f4d * 5 + self->f4c;
    Pair pos = _Z22Cls_021250d8_PlateSizeP4PairP12Cls_021250d8(self);
    if (self->f48 > 0) {
        self->f48--;
        if (self->f48 == 0)
            Plate_VramTiles(self, 1);
    }
    if (self->f44 == 2 && Vram_LayerFree(data_0217f3c4) == 0x1000) {
        self->f44 = 0;
        Plate_VramTiles(self, 1);
    }
    if (self->f44 != 2) {
        if (self->f44 != 0) {
            Pair cur = *(Pair*)(g_scene + 0xd04);
            s32 dx = (cur.a >> 12) - pos.a;
            s32 dy = (cur.b >> 12) - pos.b;
            s32 dist = func_02012b30(dx * dx + dy * dy) / 768;
            Vram_Blit(data_0217f3c4, pos.a << 12, pos.b << 12, dist, 2);
            Vram_Blit(data_0217f83c, pos.a << 12, pos.b << 12, dist, 2);
            self->f44 = 2;
        } else {
            *(s32*)(g_scene + 0xcfc) = 0;
            *(s32*)(g_scene + 0xd04) = pos.a << 12;
            *(s32*)(g_scene + 0xd08) = pos.b << 12;
            *(s32*)(g_scene + 0x1174) = 0;
            *(s32*)(g_scene + 0x117c) = pos.a << 12;
            *(s32*)(g_scene + 0x1180) = pos.b << 12;
        }
    }
    if (oldMode != self->f46 && Vram_LayerFree(data_0217f3c4) == 0x1000)
        Plate_VramTiles(self, 1);
    if (self->f46 != 0) {
        if (self->f44 == 2)
            _Z15Scene7_AddEntryP9SceneWorki(g_scene, 0x19);
        else
            _Z15Scene7_AddEntryP9SceneWorki(g_scene, 0x26);
    } else {
        _Z15Scene7_AddEntryP9SceneWorki(g_scene, 0x19);
    }
    if (self->f42 == 6)
        return;
    pos = _Z21Cls_021250d8_SlotSizeP4PairP12Cls_021250d8(self);
    *(s32*)(g_scene + 0x111c) = 0;
    *(s32*)(g_scene + 0x1124) = pos.a << 12;
    *(s32*)(g_scene + 0x1128) = pos.b << 12;
    if (self->f45 < 0x1e)
        _Z15Scene7_AddEntryP9SceneWorki(g_scene, 0x25);
    if (++self->f45 > 0x3c)
        self->f45 = 0;
}

#if defined(REGION_JPN)
// rom: 0x020aeffc func_020af050
extern "C" s32 func_020af050(void* self, s32 a, s32 b)
{
    if (a == 5) {
        if (b >= 0 && b <= 2) return 1;
        if (b >= 3 && b <= 4) return 2;
        if (b >= 5 && b <= 7) return 3;
        if (b >= 8 && b <= 9) return 4;
        if (b >= 10 && b <= 12) return 5;
    }
    return ((Cls_021250d8*)self)->f46;
}
#else
// rom: 0x020af050 func_020af050
extern "C" s32 func_020af050(void* self, s32 a, s32 b)
{
    if (a == 5) {
        if (b >= 0 && b <= 2) return 1;
        if (b >= 3 && b <= 6) return 2;
        if (b >= 7 && b <= 9) return 3;
        if (b >= 10 && b <= 12) return 4;
    }
    return ((Cls_021250d8*)self)->f46;
}
#endif

#if defined(REGION_JPN)
// rom: 0x020af070 Plate_Full
void Plate_Full(Cls_021250d8* self)
{
    if (self->f46 == 5)
        return;
    self->f4d = self->f4a / 5;
    self->f4c = 4;
    self->f4a = self->f4d * 5 + self->f4c;
    self->f44 = 1;
    self->f46 = 5;
}
#else
// rom: 0x020af0b0 Plate_Full
void Plate_Full(Cls_021250d8* self)
{
    if (self->f46 == 4)
        return;
    self->f4d = self->f4a / 5;
    self->f4c = 4;
    self->f4a = self->f4d * 5 + self->f4c;
    self->f44 = 1;
    self->f46 = 4;
}
#endif

// rom: 0x020af104 Plate_Pop
void Plate_Pop(Cls_021250d8* self) {
    u32 i;
    if (self->f42 == 0) {
        return;
    }
    self->f42 = self->f42 - 1;
    if (self->f42 < 0) {
        self->f42 = 0;
    }
    self->slot[self->f42] = 0;
    for (i = 0; i < (u32)(self->f42 + 1); i++) {
        func_020a2df4(i, 0);
    }
    func_02076fe0(0x94);
}
#if defined(REGION_JPN)
// JPN: func_020af17c's dsd entry (0x020af148) is 8 bytes into this body, whose prologue is the
// label L_020af140; JPN adds a third mode.
// rom: 0x020af140 L_020af140
EXTERN_C_DECL void L_020af140(void* self)
{
    Cls_021250d8* c = (Cls_021250d8*)self;
    switch (c->f46) {
    case 1:
        if (c->f47 == 0)
            return;
        c->f47 = 0;
        ((void (*)(void*))func_020af8c8)(c);
        func_020ae72c(c);
        a5_sound(0x3e);
        return;
    case 2:
        if (c->f47 == 1)
            return;
        c->f47 = 1;
        ((void (*)(void*))func_020af8c8)(c);
        func_020ae72c(c);
        a5_sound(0x3e);
        return;
    case 3:
        if (c->f47 == 2)
            return;
        c->f47 = 2;
        ((void (*)(void*))func_020af8c8)(c);
        func_020ae72c(c);
        a5_sound(0x3e);
        return;
    }
}
#else
// rom: 0x020af17c func_020af17c
extern "C" void func_020af17c(void* self)
{
    Cls_021250d8* c = (Cls_021250d8*)self;
    switch (c->f46) {
    case 1:
        if (c->f47 == 0)
            return;
        c->f47 = 0;
        ((void (*)(void*))func_020af8c8)(c);
        func_020ae72c(c);
        a5_sound(0x3e);
        return;
    case 2:
        if (c->f47 == 1)
            return;
        c->f47 = 1;
        ((void (*)(void*))func_020af8c8)(c);
        func_020ae72c(c);
        a5_sound(0x3e);
        return;
    }
}
#endif

// rom: 0x020af1f4 Plate_Push
void Plate_Push(Cls_021250d8* self)
{
    switch (self->f46) {
    case 0: {
        s32 c = Plate_Backspace(self, func_020ae954(self));
        u32 i;
        if (c == 0) {
            a5_sound(0x40);
            return;
        }
        self->slot[self->f42++] = c;
        if (self->f42 >= 6) {
            self->f42 = 6;
            Plate_Full(self);
        }
        for (i = 0; i < (u32)self->f42; i++) {
            Plate_Measure(self, i, 15);
            func_020a2df4(i, 0);
        }
        a5_sound(0x93);
        return;
    }
#if defined(REGION_JPN)
    case 4:
#else
    case 3:
#endif
        Plate_Pop(self);
        return;
#if defined(REGION_JPN)
    case 5:
#else
    case 4:
#endif
        if (self->f42 > 0 && Plate_AllSpace(self)) {
            Vram_Blit(data_0217f36c, data_020de864[0] << 12, (data_020de864[1] - 0x20) << 12, data_020de83c[0], 1);
            self->f49 = 4;
            return;
        }
        if (self->f42 == 6) self->f42--;
        a5_sound(0x40);
        return;
    }
}

// JPN plates pad with the full-width space U+3000.
// rom: 0x020af344 Plate_AllSpace
s32 Plate_AllSpace(Cls_021250d8* self) {
    u32 i;
    // the bound is re-read from the object on every iteration, which is what puts the
    // `ldrsb` inside the ROM's back edge rather than in a hoisted register
    for (i = 0; i < (u32)*(volatile s8*)&self->f42; i++) {
        if (self->slot[i] != REGW(0x20, 0x20, 0x3000)) {
            return 1;
        }
    }
    return 0;
}

// JPN has five modes (USA/PAL four) with different ranges.
// rom: 0x020af380 Plate_Clamp
void Plate_Clamp(Cls_021250d8* self, u8* p) {
    s32 v;
    switch (self->f46) {
    case 1:
        v = (s8)*p;
        if (v < 0 || v > 2) {
            *p = 0;
        }
        break;
    case 2:
        v = (s8)*p;
        if (v < 3 || v > REGW(6, 6, 4)) {
            *p = 3;
        }
        break;
    case 3:
        v = (s8)*p;
        if (v < REGW(7, 7, 5) || v > REGW(9, 9, 7)) {
            *p = REGW(7, 7, 5);
        }
        break;
    case 4:
        v = (s8)*p;
        if (v < REGW(10, 10, 8) || v > REGW(12, 12, 9)) {
            *p = REGW(10, 10, 8);
        }
        break;
#if defined(REGION_JPN)
    case 5:
        v = (s8)*p;
        if (v < 10 || v > 12) {
            *p = 10;
        }
        break;
#endif
    }
}

// rom: 0x020af424 Plate_Flush
void Plate_Flush(Cls_021250d8* self)
{
    u32 i;
    u8 idx = ((u8*)g_namebase)[0x53d];
    for (i = 0; i < (u32)self->f42; i++)
        *(u16*)(Slot50_table + idx * 0x50 + 8 + i * 2) = self->slot[i];
    Node_Scroll(8, 0, 0, 0);
    self->f49 = 5;
    self->f43 = 0x1e;
}

// rom: 0x020af4a0 Plate_Anim
void Plate_Anim(Cls_021250d8* self) {
    u8 idx = ((u8*)g_namebase)[0x53d];
    if (self->f43 == 15) {
        func_020a7480(idx);
    }
    u8 t = self->f43;
    self->f43 = t - 1;
    if (t != 0) {
        return;
    }
    func_020ac308();
    if (g_nameRows2[idx * 0x50] != 0) {
        func_020a72b0(idx);
        func_020ac038(6, 0, 0, 0);
        self->f49 = 6;
        self->f4e = 120;
        return;
    }
    self->f49 = 7;
    Plate_BlitAll(self);
    func_02076fe0(0x44);
}

// rom: 0x020af548 Cls_021250d8_vf01
asm void Cls_021250d8_vf01(Cls_021250d8* self)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r8, r0
    ldrb r1, [r8, #0x49]
    cmp r1, #7
    addls pc, pc, r1, lsl #2
    b _L20af758
    b _L20af580
    b _L20af5a0
    b _L20af6a4
    b _L20af6d4
    b _L20af6f0
    b _L20af6f8
    b _L20af700
    b _L20af734
_L20af580:
    bl func_020af8c8
    mov r0, r8
    bl func_020ae72c
    ldr r0, =0x839
    bl func_02053258
    mov r0, #1
_L20af598:
    strb r0, [r8, #0x49]
    b _L20af758
_L20af5a0:
    ldr r5, =REGW_DATA(0x217f6f0)
    mov r6, #0
    ldr r1, =data_020de85c
    str r6, [r5, #0x74c]
    ldr r3, [r1]
    ldr r0, =data_020de838
    sub r2, r3, #0x100
    mov r2, r2, lsl #0xc
    str r2, [r5, #0x754]
    ldr r1, [r1, #4]
    ldr r7, [r0]
    mov r4, r1, lsl #0xc
    str r4, [r5, #0x758]
    str r6, [r5, #0x7a4]
    str r2, [r5, #0x7ac]
    mov sb, r3, lsl #0xc
    ldr r0, =REGW_DATA(0x217fe14)
    mov r1, sb
    mov r2, r4
    mov r3, r7
    str r4, [r5, #0x7b0]
    mov r5, #2
    str r5, [sp]
    bl Vram_Blit
    ldr r0, =REGW_DATA(0x217fe6c)
    mov r1, sb
    mov r2, r4
    mov r3, r7
    str r5, [sp]
    bl Vram_Blit
    ldr r0, =data_020de864
    ldr r4, =REGW_DATA(0x217e6f0)
    ldr r2, [r0, #4]
    ldr r0, [r0]
    str r6, [r4, #0xca4]
    mov r1, r0, lsl #0xc
    str r1, [r4, #0xcac]
    sub r0, r2, #0x20
    mov r0, r0, lsl #0xc
    str r0, [r4, #0xcb0]
    mov r2, r2, lsl #0xc
    str r5, [sp]
    ldr r3, =data_020de83c
    ldr r0, =REGW_DATA(0x217f36c)
    ldr r7, [r3]
    mov r3, r7
    bl Vram_Blit
    str r6, [r4, #0xc4c]
    mov r3, r7
    ldr r1, =data_020de84c
    ldr r0, =data_020de840
    ldr r6, [r1]
    ldr r2, [r1, #4]
    mov r1, r6, lsl #0xc
    ldr r0, [r0]
    str r1, [r4, #0xc54]
    add r0, r2, r0
    mov r0, r0, lsl #0xc
    str r0, [r4, #0xc58]
    mov r2, r2, lsl #0xc
    str r5, [sp]
    ldr r0, =REGW_DATA(0x217f314)
    bl Vram_Blit
    strb r5, [r8, #0x49]
    b _L20af758
_L20af6a4:
    ldr r2, =0x4001000
    ldr r0, =REGW_DATA(0x217fe6c)
    ldr r1, [r2]
    bic r1, r1, #0x1f00
    orr r1, r1, #0x1f00
    str r1, [r2]
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20af758
    mov r0, r8
    bl func_020aea40
    b _L20af758
_L20af6d4:
    ldr r0, =REGW_DATA(0x217f36c)
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20af758
    ldr r0, =REGW_DATA(0x217e6f0)
    bl func_020ace40
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L20af6f0:
    bl func_020af424
    b _L20af758
_L20af6f8:
    bl func_020af4a0
    b _L20af758
_L20af700:
    ldrsb r0, [r8, #0x4e]
    cmp r0, #0
    bne _L20af728
    ldr r0, =REGW_DATA(0x212c510)
    ldrh r0, [r0]
    tst r0, #1
    beq _L20af758
    bl func_020ac308
    mov r0, #2
    b _L20af598
_L20af728:
    sub r0, r0, #1
    strb r0, [r8, #0x4e]
    b _L20af758
_L20af734:
    ldr r0, =REGW_DATA(0x217f36c)
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20af758
    ldr r1, =REGW_DATA(0x21806f0)
    mov r2, #0
    ldr r0, =REGW_DATA(0x217e6f0)
    strb r2, [r1, #0x53d]
    bl func_020ace40
_L20af758:
    ldr r4, =REGW_DATA(0x217e6f0)
    mov r1, #0x18
    mov r0, r4
    bl _Z15Scene7_AddEntryP9SceneWorki
    mov r0, r4
    mov r1, #0x17
    bl _Z15Scene7_AddEntryP9SceneWorki
    ldr r5, =REGW_DATA(0x2180da4)
    mov r4, #0x2800
    ldr r0, [r5]
    mov r1, r4
    add r0, r0, #0x4800
    bl DC_FlushRange
    ldr r0, [r5]
    mov r3, r4
    add r1, r0, #0x4800
    mov r0, #1
    mov r2, #0x4800
    bl Vram_LoadChr
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

#if defined(REGION_JPN)
// rom: 0x020af808 Plate_VramTiles
asm void Plate_VramTiles(Cls_021250d8* self, s32 a)
{
 stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
 sub sp, sp, #0xc
 mov r6, #1
 mov r5, #2
 ldr r8, [pc, #0xbc]
 ldr r4, [pc, #0xbc]
 mov r10, r0
 str r1, [sp, #8]
 mov sb, #0
 mov r11, r6
 mov r7, r5
_L20af834:
 ldrsb r0, [r10, #0x46]
 mov r1, r7
 sub r0, r0, #1
 cmp r0, sb
 ldrnesb r0, [r10, #0x47]
 cmpne r0, sb
 moveq r1, r6
 cmp sb, #3
 bne _L20af864
 ldrsb r0, [r10, #0x48]
 cmp r0, #0
 movne r1, r11
_L20af864:
 add r2, r4, sb, lsl #3
 str r5, [sp]
 ldmia r2, {r0, r3}
 str r1, [sp, #4]
 mov r1, r0, asr #2
 add r1, r0, r1, lsr #29
 mov r2, r3, asr #2
 add r2, r3, r2, lsr #29
 ldr r0, [r8, #0x14]
 mov r3, #4
 add r0, r0, #0xc
 mov r1, r1, asr #3
 mov r2, r2, asr #3
 bl func_0209b508
 add sb, sb, #1
 cmp sb, #5
 blo _L20af834
 ldr r0, [sp, #8]
 cmp r0, #0
 addeq sp, sp, #0xc
 ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
 ldr r1, [r8, #0x14]
 mov r0, #1
 add r1, r1, #0xc
 add r1, r1, #0x480
 mov r2, #0x480
 mov r3, #0x80
 bl Vram_LoadScr
 add sp, sp, #0xc
 ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
 dcd 0x2180d7c
 dcd 0x20debc4
}
#else
// rom: 0x020af7ec Plate_VramTiles
asm void Plate_VramTiles(Cls_021250d8* self, s32 a)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xc
    mov r6, #1
    mov r5, #2
    ldr r8, =REGW_DATA(0x2180cbc)
    ldr r4, =data_020deba8
    mov r10, r0
    str r1, [sp, #8]
    mov sb, #0
    mov r11, r6
    mov r7, r5
_L20af818:
    ldrsb r0, [r10, #0x46]
    mov r1, r7
    sub r0, r0, #1
    cmp r0, sb
    ldrnesb r0, [r10, #0x47]
    cmpne r0, sb
    moveq r1, r6
    cmp sb, #2
    bne _L20af848
    ldrsb r0, [r10, #0x48]
    cmp r0, #0
    movne r1, r11
_L20af848:
    add r2, r4, sb, lsl #3
    str r5, [sp]
    ldmia r2, {r0, r3}
    str r1, [sp, #4]
    mov r1, r0, asr #2
    add r1, r0, r1, lsr #29
    mov r2, r3, asr #2
    add r2, r3, r2, lsr #29
    ldr r0, [r8, #0x14]
    mov r3, #5
    add r0, r0, #0xc
    mov r1, r1, asr #3
    mov r2, r2, asr #3
    bl func_0209b508
    add sb, sb, #1
    cmp sb, #4
    blo _L20af818
    ldr r0, [sp, #8]
    cmp r0, #0
    addeq sp, sp, #0xc
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r1, [r8, #0x14]
    mov r0, #1
    add r1, r1, #0xc
    add r1, r1, #0x480
    mov r2, #0x480
    mov r3, #0x80
    bl Vram_LoadScr
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
#endif


// Palette per name slot (0x020deb88), copied to the stack before indexing.
struct PalTriple { u16 v[3]; };
extern "C" const PalTriple data_020deb88;

// The callers see `void func_020af8c8(void)` (dsd name _Z13func_020af8c8v) but pass the plate in
// r0, so the body is defined with C linkage under that mangled name.
#pragma opt_propagation off
// rom: 0x20af8c8 func_020af8c8
extern "C" void _Z13func_020af8c8v(Cls_021250d8* self)
{
    u32* nb = g_namebase;
    PalTriple pal = data_020deb88;
    DlCtx* ctx = &g_dlCtx;
    u8* p;

    func_0209b3d8((u8*)ctx->data + 0xc, 2, 2, 4, pal.v[((u8*)nb)[0x53d]]);
    Plate_VramTiles(self, 0);
    p = (u8*)ctx->data;
    MIi_CpuCopyFast(p + 0xc, nb[0x6ac / 4], *(u32*)(p + 8));
    p = (u8*)nb[0x600 / 4];
    Vram_LoadScr(2, p + 0xc, 0, *(u32*)(p + 8));
}
#pragma opt_propagation reset

// rom: 0x020af978 Plate_Backspace
s32 Plate_Backspace(Cls_021250d8* self, u32 code) {
    u16 ch;
    s32 r;
    if (code != 0x309b && code != 0x309c) {
        return code;
    }
    if (self->f42 == 0) {
        return 0;
    }
    ch = self->slot[self->f42 - 1];
    if (code == 0x309c) {
        if (!func_020afb4c(self, ch)) {
            return 0;
        }
        r = func_020afc0c(self, ch);
    } else {
        if (!Plate_CodeOK(self, ch)) {
            return 0;
        }
        r = func_020afb94(self, ch);
    }
    self->f42 = self->f42 - 1;
    return r;
}

// rom: 0x020afa1c Plate_InCodeA
// The tables live in ROM rodata outside this carve; the original compile saw their initialisers
// and folded entry 0 into a literal (`ldr r2, =0x304c`), so the first compare spells it out.
s32 Plate_InCodeA(void* self, u32 code) {
    const u16* p = g_codeA;
    u32 c = 0x304c;     // g_codeA[0]
    do {
        if (c == code) {
            return 1;
        }
        c = *++p;
    } while (c != 0);
    return 0;
}

// rom: 0x020afa4c Plate_InCodeB
s32 Plate_InCodeB(void* self, u32 code) {
    const u16* p = g_codeB;
    u32 c = 0x3071;     // g_codeB[0]
    do {
        if (c == code) {
            return 1;
        }
        c = *++p;
    } while (c != 0);
    return 0;
}

// rom: 0x020afa7c Plate_CodeOK
s32 Plate_CodeOK(void* self, u32 code) {
    u32 hi;
    if (code >= 0x304b && code <= 0x304b + 23) goto hit;
    if (code >= 0x30ab && code <= 0x30ab + 23) goto hit;
    if (code >= 0x3064 && code <= 0x3064 + 5) goto hit;
    if (code >= 0x30c4 && code <= 0x30c4 + 5) goto hit;
    if (code >= 0x306f && code <= 0x306f + 14) goto hit;
    if (code >= 0x30cf && code <= 0x30cf + 14) goto hit;
    hi = 0x30a6;
    if (code != hi) {
        hi = 0x30a6 + 78;
        if (code != hi) {
            goto miss;
        }
    }
hit:
    return 1;
miss:
    return 0;
}
