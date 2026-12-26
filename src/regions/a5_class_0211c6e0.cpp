// Cls_0211c6e0 / Cls_0211c6f0 (vtable 0x0211c6e0) and the font blitter Cls_0211ed28 (0x0211ed28).
// ARM9 block 0x0209e0c4..0x020a0dac.  Layout: a5_class_0211c6e0.h; notes in
// docs/decomp/a5_class_0211c6e0.md.
#define EXTERN_C_DECL extern "C"

#include "a5_class_0211c6e0.h"
#include "../region.h"
#include "w3_b20c0_font.h"
#include "a5_display.h"
#include "a5_obj.h"
#include "a5_item_tables.h"

extern "C" void data_020ddd5c(...);

extern "C" void data_020ddd74(...);
extern "C" const u16 data_020ddd8c[][16];   // per-language entity ids, 0-terminated
extern "C" const s8 data_020ddcd8[];   // per-window {y, x} OAM offsets, paired with data_020ddcd9
extern "C" s32 _ZN11GameContext11getLanguageEv(...);
extern "C" void _ZN6Cursor4peekEPi(...);
struct A5Codes31 { u16 v[31]; };
extern "C" const A5Codes31 data_020de58c;   // vf08 glyph codes
struct A5Codes14 { u16 v[14]; };
extern "C" const A5Codes14 data_020de570;   // vf09 glyph codes

extern "C" int _Z11Game_IsBusyv(...);
extern "C" const Vec3 data_020ddd2c;
extern "C" const Vec3 data_020ddcfc;
extern "C" const Vec3 data_020ddd14;
extern "C" const s32 data_020ddecc[][16][3]; // row table: {id, ., .}, 0-terminated
extern "C" void Cls_0211c6e0_drawSub1(...);
extern "C" const u8 data_020ddca4[];   // per-window palette
extern "C" const s8 data_020ddcd9[];
extern "C" u32 data_020ddc94[4];
extern "C" const s32 data_020ddc8c[];
extern "C" NNSG2dFont* _ZN11GameContext7getFontEv(...);
extern "C" void* GetGlobalContext(...);

struct Vec3Pair { Vec3 a, b; };
extern "C" const Vec3Pair data_020ddd44;   // rest positions of sub[0] / sub[1]
extern "C" void Cls_0211c6e0_setMode(...);
extern "C" const Vec3 data_020ddd38;
extern "C" const Vec3 data_020ddd08;
extern "C" const Vec3 data_020ddd20;
extern "C" const s32 data_020de1dc[][16];   // per-language scroll offsets
// 0x94-byte entity slot table at 0x0212ceb0; +0x28 points at the slot's actor.
struct EnSlot { u8 pad00[8]; u16 kind; u8 pad0a[5]; u8 flags0f; u8 pad10[0x18]; u8* actor; u8 pad2c[0x94 - 0x2c]; };
extern "C" EnSlot En_table[];
extern "C" void Cls_0211c6e0_drawSub0(...);
extern "C" s8 data_020ddc84[5];
extern "C" u8 g_entTick[];
extern "C" u8* _ZN11GameContext7getDataEj(...);
extern "C" void data_0211ed0c(...);
struct A5BlitP;
extern "C" void _ZN12Cls_0211ed285blit4Ev(A5BlitP* state);
extern "C" void func_020c6008(u16*, s32, s32, s32, s32, s32, s32, u32);
extern "C" u8 g_0217D350[];
extern "C" void data_020de480(...);

extern "C" void func_02015b10(...);
extern "C" void L_020845b0(void* dst, const void* src, u32 n);   // Thumb chunk copy, LCF alias

// 12.4 fixed-point interpolation with round-to-nearest.
s32  lerpScalar(const s32* to, const s32* from, s32 t);
// Takes 7 arguments but keeps the 5-argument C++ name dsd carved.
extern "C" void _Z10blitPixelsPviiji(void* dst, s32 x, s32 y, s32 w, s32 h, u32 val, s32 bpp);
Vec3 pickVec(const Vec3* a, const Vec3* b, s32 t);
Vec3 lerpVec(const Vec3* a, const Vec3* b, s32 t);
Vec3 lerpVecRev(const Vec3* a, const Vec3* b, s32 t);
Vec3 lerpScrollY(const Vec3* ref, const Vec3* from, s32 t);
// The lerp callbacks return Vec3 by value; Sub::fn spells out the hidden result pointer.
typedef void (*LerpFn)(Vec3* out, const Vec3* a, const Vec3* b, s32 t);
extern "C" u32 _Z7repByteii(const SDKCharCanvas* g, s32 v);
u32  a5_bits(void* st, s32 want);
extern "C" void* _Z7a5_addrPiS_P3Gfxiiii(s32* ox, s32* oy, const SDKCharCanvas* g, s32 x, s32 y, s32 w, s32 h);
void  a5_expand(u32 skip, s32 skipY, const u8* src, u8* dst, s32 pitch);

extern "C" void _ZdaPv(void* p);   // operator delete[] 0x0200c748

// .data 0x0211c700..0x0211c748.  dsd's cut starts inside Cls_0211c6f0's vtable: words 0 and 1 are
// its slots 2 3 (REGW-selected pointer); words 2..17 window-rect pointers
// drawSub0/drawSub1 index.
extern "C" u8 data_0211c6a4[], data_0211c6a8[], data_0211c6ac[], data_0211c6b0[], data_0211c6b4[],
    data_0211c6b8[], data_0211c6bc[], data_0211c6c0[], data_0211c6c4[], data_0211c6c8[],
    data_0211c6cc[], data_0211c6d0[], data_0211c6d4[], data_0211c6d8[], data_0211c6dc[];
extern "C" void* data_0211c700[18] = {
    (void*)REGW(0x0217d34c, 0x0217d32c, 0x0217d40c), (void*)REGW(0x0217d34c, 0x0217d32c, 0x0217d40c),
    data_0211c6c0, data_0211c6d4, data_0211c6a4, data_0211c6d0,
    data_0211c6dc, data_0211c6bc, data_0211c6b4, data_0211c6a8,
    data_0211c6cc, data_0211c6d8, data_0211c6c4, data_0211c6b8,
    data_0211c6ac, data_0211c6b0, data_0211c6c8, data_0211c6cc,
};

// Sub record helpers (inlined into every caller in the ROM).
static inline void Sub_eval(Sub* s)
{
    if (s->fn) {
        Vec3 r;
        s->fn(&r, &s->a, &s->b, s->t);
        s->out = r;
    } else if (s->t >= 0x1000) {
        s->out = s->b;
    } else {
        s->out = s->a;
    }
}

static inline bool Sub_running(const Sub* s)
{
    return s->t < 0x1000;
}

static inline void Sub_advance(Sub* s, s32 dt)
{
    s32 t = s->t + dt;
    if (t < 0)
        t = 0;
    else if (t > 0x1000)
        t = 0x1000;
    s->t = t;
    Sub_eval(s);
}

// ============================================================================
// Cls_0211c6e0
// ============================================================================

// rom: 0x0209e0c4 12Cls_0211c6e05reset
// Puts everything back to its start: both item windows empty, unselected and at rest, no upgrade popups and no
// scrolling entries. setup() draws nothing until flag04 is set again.
void Cls_0211c6e0::reset()
{
    Vec3Pair rest = data_020ddd44;
    m08 = WINDOW_UNSET;
    sub[0].a.x = rest.a.x; sub[0].a.y = rest.a.y; sub[0].a.z = rest.a.z;
    sub[0].b.x = rest.a.x; sub[0].b.y = rest.a.y; sub[0].b.z = rest.a.z;
    sub[0].t = LERP_DONE;
    Sub_eval(&sub[0]);
    sub[1].a.x = rest.b.x; sub[1].a.y = rest.b.y; sub[1].a.z = rest.b.z;
    sub[1].b.x = rest.b.x; sub[1].b.y = rest.b.y; sub[1].b.z = rest.b.z;
    sub[1].t = LERP_DONE;
    Sub_eval(&sub[1]);

    m6c = WINDOW_STEP_SELECT;
    for (s32 player = 0; player < 4; player++) {
        m70[player] = WINDOW_ITEM_NONE;
        item[player].state = ITEM_POPUP_NONE;
        item[player].frame = 0;
        m160[player] = FRAME_NOT_TAKEN;
    }
    m170 = HUD_MODE_WINDOWS;
    for (s32 i = 0; i < 16; i++) {
        ent[i].row = ENT_ROW_NONE;
        ent[i].offset = 0;
        ent[i].accum = 0;
        ent[i].period = 0;
        ent[i].timer = 0;
    }
    flag04 = 0;
}

// rom: 0x0209e26c 12Cls_0211c6e05setup
void Cls_0211c6e0::setup(s32 layer)
{
    s32 i;
    if (!flag04) return;
    for (i = 0; i < 24; i++) {
        u8* w = (u8*)a5_0212dd90 + layer * 0x400 + i * 8;
        *(u32*)w = 0x010002f0;
        *(u16*)(w + 4) = 0;
    }
    if (m170 == 0) {
        if (a5_0212c618) {
            updateSubs(layer);
            updateItems(layer);
            drawItems(layer);
        }
    } else if (m170 == 2 || m170 == 3) {
        runEnts(layer);
    }
}

// rom: 0x0209e31c 12Cls_0211c6e06config
// Start a lerp record from a to b at t = 0.
static inline void Sub_start(Sub* s, LerpFn fn, const Vec3* a, const Vec3* b)
{
    s->fn = fn;
    s->a.x = a->x; s->a.y = a->y; s->a.z = a->z;
    s->b.x = b->x; s->b.y = b->y; s->b.z = b->z;
    s->t = 0;
    Sub_eval(s);
}

// Start a lerp record that holds v (a == b).  The first record's b.x re-reads v->x; that re-read
// is what the ROM does for sub[0] (it keeps y/z in registers but loads x again), sub[1] keeps all
// three in registers.
static inline void Sub_hold(Sub* s, LerpFn fn, const Vec3* v)
{
    s->fn = fn;
    s32 x = v->x;
    s->a.x = x;
    s32 y = v->y;
    s->a.y = y;
    s32 z = v->z;
    s->a.z = z;
    s->b.x = v->x; s->b.y = y; s->b.z = z;
    s->t = 0;
    Sub_eval(s);
}

static inline void Sub_hold2(Sub* s, LerpFn fn, const Vec3* v)
{
    s->fn = fn;
    s32 x = v->x;
    s->a.x = x;
    s32 y = v->y;
    s->a.y = y;
    s32 z = v->z;
    s->a.z = z;
    s->b.x = x; s->b.y = y; s->b.z = z;
    s->t = 0;
    Sub_eval(s);
}

// Selects one of the two windows (any negative value: neither) and starts the matching movement.
// The windows sit apart while one is selected and slide together when none is; changing from one to
// the other bobs the newly selected window for 0, the second one otherwise.
void Cls_0211c6e0::config(s32 window)
{
    s32 previous = m08;
    if (window < 0)
        window = WINDOW_NONE;
    if (previous == window)
        return;
    Vec3Pair apart = *(const Vec3Pair*)data_020ddd5c;
    Vec3Pair together = *(const Vec3Pair*)data_020ddd74;
    m08 = window;
    if (_Z11Game_IsBusyv(GetGlobalContext())) {
        setMode(0);
        return;
    }
    if (m08 < 0) {
        Sub_start(&sub[0], (LerpFn)lerpVec, &apart.a, &together.a);
        Sub_start(&sub[1], (LerpFn)lerpVec, &apart.b, &together.b);
        m6c = WINDOW_STEP_SLIDE;
        setMode(1);
        return;
    }
    if (previous < 0 && m08 >= 0) {
        Sub_start(&sub[0], (LerpFn)lerpVec, &together.a, &apart.a);
        Sub_start(&sub[1], (LerpFn)lerpVec, &together.b, &apart.b);
        m6c = WINDOW_STEP_SLIDE;
        if (m08 < 2)
            setMode(1 - m08);
        return;
    }
    LerpFn move0, move1;
    if (m08 == 0) {
        move0 = (LerpFn)lerpScrollY;
        move1 = (LerpFn)pickVec;
    } else {
        move0 = (LerpFn)pickVec;
        move1 = (LerpFn)lerpScrollY;
    }
    Sub_hold(&sub[0], move0, &apart.a);
    Sub_hold2(&sub[1], move1, &apart.b);
    m6c = WINDOW_STEP_SELECT;
    if (m08 < 2)
        setMode(1 - m08);
}

// rom: 0x0209e788 func_0209e788
extern "C" void func_0209e788(void* self, unsigned int index, unsigned int value)
{ ((unsigned int*)((char*)self + 112))[index] = value; }

// rom: 0x0209e794 12Cls_0211c6e09itemInit1
void Cls_0211c6e0::itemInit1(s32 i)
{
    item[i].state = 1;
    item[i].frame = 0;
    Vec3 a = data_020ddd2c;
    Vec3 b = data_020ddd38;
    item[i].tail.fn = (LerpFn)lerpVecRev;
    item[i].tail.a = a;
    item[i].tail.b = b;
    item[i].tail.t = 0;
    Sub_eval(&item[i].tail);
}

// rom: 0x0209e8cc 12Cls_0211c6e09itemInit2
void Cls_0211c6e0::itemInit2(s32 i)
{
    item[i].state = 2;
    item[i].frame = 0;
    Vec3 a = data_020ddcfc;
    Vec3 b = data_020ddd08;
    item[i].tail.fn = (LerpFn)lerpVecRev;
    item[i].tail.a = a;
    item[i].tail.b = b;
    item[i].tail.t = 0;
    Sub_eval(&item[i].tail);
}

// rom: 0x0209ea04 12Cls_0211c6e09itemInit3
void Cls_0211c6e0::itemInit3(s32 i)
{
    item[i].state = 3;
    item[i].frame = 0;
    Vec3 a = data_020ddd14;
    Vec3 b = data_020ddd20;
    item[i].tail.fn = (LerpFn)lerpVecRev;
    item[i].tail.a = a;
    item[i].tail.b = b;
    item[i].tail.t = 0;
    Sub_eval(&item[i].tail);
}

// rom: 0x0209eb3c 12Cls_0211c6e09takeFrame
bool Cls_0211c6e0::takeFrame(s32 i)
{
    if (m160[i] < 0) { m160[i] = 0; return true; }
    return false;
}

// rom: 0x0209eb58 func_0209eb58
extern "C" int func_0209eb58(const char* self, int index)
{
    return *(const int*)(self + 0x160 + index * 4) == 1;
}

// rom: 0x0209eb70 func_0209eb70
extern "C" void func_0209eb70(void* self)
{ *(unsigned int*)((char*)self + 368) = 1; }

// rom: 0x0209eb7c 12Cls_0211c6e09buildEnts
void Cls_0211c6e0::buildEnts()
{
    s32 lang = _ZN11GameContext11getLanguageEv(GetGlobalContext());
    s32 tbl = sizeValid(lang);
    const u16* ids = data_020ddd8c[lang];
    s32 n = 0;
    while (ids[n] != 0) {
        s32 row = -1;
        for (s32 j = 0; data_020ddecc[tbl][j][0] != 0; j++) {
            if (ids[n] == data_020ddecc[tbl][j][0]) {
                row = j;
                break;
            }
        }
        ent[n].row = row;
        ent[n].offset = data_020de1dc[lang][n] << 12;
        ent[n].accum = -0x50000;
        ent[n].period = 0;
        ent[n].timer = 0;
        n++;
    }
    ent[n].row = -1;
    for (s32 i = 0; i < n; i++)
        ent[i].timer = a5_alloc(i * 0x78, n);
    m170 = 2;
}

// rom: 0x0209ecbc func_0209ecbc
extern "C" void func_0209ecbc(void* self)
{ *(unsigned int*)((char*)self + 368) = 3; }

// rom: 0x0209ecc8 func_0209ecc8
extern "C" void func_0209ecc8(void* self)
{ *(unsigned int*)((char*)self + 368) = 0; }

// rom: 0x0209ecd4 func_0209ecd4
extern "C" int func_0209ecd4(const void* self)
{ return *(const unsigned int*)((const char*)self + 368) != 0; }

// rom: 0x0209ece8 12Cls_0211c6e06rowPos
extern "C" s16* data_02158fa0;   // camera origin: [1] x, [2] y

void Cls_0211c6e0::rowPos(s32 i, Vec3* out)
{
    u8* e = (u8*)En_table + i * 0x94;
    s16* cam = data_02158fa0;
    s32 cx = cam[1];
    s32 cy = cam[2];
    out->x = (*(s16*)(*(u8**)(e + 0x28) + 0x32) - cx) << 12;
    out->y = (*(s16*)(*(u8**)(e + 0x28) + 0x36) + *(s16*)(*(u8**)(e + 0x28) + 0x3a) - cy) << 12;
    out->z = 0;
}

// rom: 0x0209ed4c a5_ed4c
extern "C" s32 a5_ed4c(const void* self, s32 i)
{
    return (*(u8**)((u8*)En_table + i * 0x94 + 0x28))[0x2a] >> 1;
}

// rom: 0x0209ed6c func_0209ed6c
extern "C" unsigned int func_0209ed6c(unsigned int unused, unsigned int value)
{ return value + 7; }

// rom: 0x0209ed74 sizeValid
// The three-way range fold is defeated by making ONE test unsigned, so the analysis cannot
// merge them: the ROM's `cmp #5 / cmpne #6 / cmpne #7 / moveq / movne` comes back.  Measured
// two of the three positions for `u` (middle and last work, first does not).
// mwcc range-folds n==5||n==6||n==7 into 'sub r0,#5 / cmp r0,#2'.  Mixing one comparison's
// signedness defeats the range analysis and restores the ROM's three separate cmp/cmpne.  It is a
// member because the ROM reads the argument from r1, i.e. r0 holds `this`.
bool Cls_0211c6e0::sizeValid(s32 n)
{
    u32 u = (u32)n;
    return (n == 5) || (u == 6) || (n == 7);
}

// rom: 0x0209ed8c 12Cls_0211c6e07setMode
void Cls_0211c6e0::setMode(s32 mode)
{
    s32 panel, off;
    u8 setting;
    panel = a5_panelGet(mode);
    setting = a5_0212c7c8[0x8e];
    off = 0x78;
    if (setting == 1 || setting == 4) off = 0x7c;
    else if (setting == 2) off = 0x80;
    a5_2029c60(a5_getData(a5_getGlobal(), off + panel), 0x14, 1);
}

// rom: 0x0209ede0 12Cls_0211c6e010updateSubs
void Cls_0211c6e0::updateSubs(s32 layer)
{
    if (_Z11Game_IsBusyv(GetGlobalContext()))
        drawSub1(layer);
    else
        drawSub0(layer);
    for (s32 i = 0; i < 2; i++) {
        if (Sub_running(&sub[i]))
            Sub_advance(&sub[i], m6c);
    }
}

// rom: 0x0209eef4 12Cls_0211c6e08drawSub0
#pragma opt_propagation reset
// Draws the two item windows into the OBJs of `layer`: each one's item icon and frame, and a mark above the
// selected window (the first one when neither is selected). A window without an item isn't drawn.
void Cls_0211c6e0::drawSub0(s32 layer)
{
    if (m08 >= 2) return;
    GXOamAttr* oam = (GXOamAttr*)((u8*)a5_0212dd90 + layer * OAM_LAYER_SIZE);
    GXOamAttr* iconObjs[2] = {oam,oam+4};
    GXOamAttr* frameLeftObjs[2] = {oam+2,oam+5};
    GXOamAttr* frameRightObjs[2] = {oam+3,oam+6};
    for (s32 window = 0; window < 2; window++) {
        s32 itemId = m70[window];
        if (itemId >= WINDOW_ITEM_NONE) continue;
        s32 selected = m08 == window || (m08 < 0 && window == 0);
        Vec3 pos = sub[window].out;
        s32 centerX = pos.x / 0x1000;
        s32 centerY = pos.y / 0x1000 + 4;

        // Copy the item's icon to the window's tiles
        s32 useAltIcons = 1;
        u8 mode = ((const A5DisplayState*)REGW(0x212c7c8,0x212c7a8,0x212c888))->getMode();
        if (mode != 1 && mode != 4) useAltIcons = 0;
        u8* icons;
        if (useAltIcons) icons = _ZN11GameContext7getDataEj(GetGlobalContext(), DATA_ITEM_ICONS_ALT);
        else icons = _ZN11GameContext7getDataEj(GetGlobalContext(), DATA_ITEM_ICONS);
        L_020845b0((void*)((window << 7) + WINDOW_ICON_VRAM), icons + *(s32*)data_0211c700[itemId], WINDOW_ICON_SIZE);

        s32 iconOffsetX = data_020ddcd8[itemId * 2];
        s32 iconOffsetY = data_020ddcd8[itemId * 2 + 1];
        u32 framePalette = WINDOW_FRAME_PALETTE_UNSELECTED;
        if (selected) framePalette = func_0209ed6c((u32)this, window);
        u32 iconPalette = data_020ddca4[itemId];
        // Item 7 has other colors while the player's item flag is set
        if (itemId == 7 && (En_table[window].flags0f & 2)) iconPalette = 1;
        u32 frameAttr2 = WINDOW_FRAME_ATTR2 | OBJ_PALETTE(framePalette);

        GXOamAttr* obj = iconObjs[window];
        s32 iconX = centerX - 8;
        obj->attr01 = (((u32)(iconX + iconOffsetX) << 23) >> 7) | (((centerY - 9 + iconOffsetY + selected) & 0xff) | OBJ_16x16);
        obj->attr2 = ((window * 4 + WINDOW_ICON_TILE) | OBJ_PRIORITY_1) | OBJ_PALETTE(iconPalette);

        obj = frameLeftObjs[window];
        u32 frameAttr0 = ((centerY - 0x10) & 0xff) | OBJ_16x32;
        obj->attr01 = (((u32)(centerX - 0x10) << 23) >> 7) | frameAttr0;
        obj->attr2 = frameAttr2;
        obj = frameRightObjs[window];
        obj->attr01 = ((((u32)centerX << 23) >> 7) | frameAttr0) | OBJ_FLIP_H;
        obj->attr2 = frameAttr2;

        if (selected) {
            oam[1].attr01 = (((u32)iconX << 23) >> 7) | (((centerY - 0x14) & 0xff) | OBJ_16x16);
            oam[1].attr2 = WINDOW_MARK_ATTR2;
        }
    }
}
// OBJ attribute 0/1 word: y in bits 0-7, x in bits 16-24, plus shape/size flags.
static inline u32 objAttr01(s32 y, s32 x, u32 flags)
{
    return (y & 0xff) | flags | (((u32)x << 23) >> 7);
}

// rom: 0x0209f174 12Cls_0211c6e08drawSub1
void Cls_0211c6e0::drawSub1(s32 layer)
{
    u8* oam = (u8*)a5_0212dd90 + layer * 0x400;
    u8 tile = *(u8*)REGW(0x212c504, 0x212c4e4, 0x212c5c4);
    s32 pattern = m70[0];
    if (pattern >= 0xff)
        return;

    u8 mode = a5_0212c7c8[0x8e];
    s32 alt = 1;
    if (mode != 1 && mode != 4)
        alt = 0;
    u8* data;
    if (alt)
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x287);
    else
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0xa1);
    L_020845b0((void*)0x6405d00, data + *(s32*)data_0211c700[pattern], 0x80);

    s32 ox = data_020ddcd8[pattern * 2];
    s32 oy = data_020ddcd9[pattern * 2];
    u32 pal = data_020ddca4[pattern];
    if (pattern == 7 && ((*(u8**)REGW(0x212c53c, 0x212c51c, 0x212c5fc))[0xf] & 2))
        pal = 1;

    *(u32*)oam = objAttr01(oy + 0xe, ox + 0xe4, 0x40000000);
    *(u16*)(oam + 4) = 0x6e8 | (pal << 12);
    u32 v = func_0209ed6c((u32)this, tile);
    *(u32*)(oam + 0x10) = 0x80dc8006;
    *(u16*)(oam + 0x14) = (0x6e8 + 0x29) | (v << 12);
    v = func_0209ed6c((u32)this, tile);
    *(u32*)(oam + 0x18) = 0x90ec8006;
    *(u16*)(oam + 0x1c) = (0x6e8 + 0x29) | (v << 12);
    *(u32*)(oam + 8) = 0x40e40002;
    *(u16*)(oam + 0xc) = 0x47f6;
    m08 = 0;
}

static inline void drawItemSprite(Item* it, s32 i, GXOamAttr* o0, GXOamAttr* o1, s32 tile, const Vec3* pos)
{
    u32 hide;
    s32 x = pos->x / 0x1000;
    s32 y = pos->y / 0x1000;
    hide = 0;
    if (x < -0x10 || x >= 0x100 || y < -0x10 || y >= 0xf0)
        hide = 0x200;
    u16 id = En_table[i].kind;
    if (x < 0)
        x = 0;
    if (x >= 0xf0)
        x = 0xf0;
    if (y < 0)
        y = 0;
    if (y >= 0xe8)
        y = 0xe8;
    if (id == 0xa9 || g_entTick[0x14] != 0 || g_entTick[0x11] != 0)
        hide = 0x200;
    u32 pal = data_020ddc94[it->state];
    setObj(o0, hide, y, x, (tile | 0x400) | (pal << 12));
    s32 f = it->frame;
    setObj(o1, hide, y + data_020ddc84[(f / 4) % 5], x + 8, 0x77d8);
    if (++it->frame > 0xb4) {
        it->state = 0;
        it->frame = 0;
    }
}
#pragma push
#pragma opt_dead_assignments off
#pragma opt_common_subs off
// rom: 0x0209f2e8 12Cls_0211c6e011updateItems
// Draws the upgrade popup over each player who has one showing (two OBJs of `layer`: the upgrade's picture and
// a mark bobbing beside it), then moves it on by a frame.
void Cls_0211c6e0::updateItems(s32 layer)
{
    for (s32 player = 0; player < 4; player++) {
        Item* popup = &item[player];
        if (popup->state == ITEM_POPUP_NONE)
            continue;

        // The windows' OBJs come first: 4 while Game_IsBusy (drawSub1), 7 otherwise (drawSub0)
        GXOamAttr* oam = (GXOamAttr*)((u8*)a5_0212dd90 + layer * OAM_LAYER_SIZE);
        GXOamAttr* pictureObj;
        GXOamAttr* markObj;
        s32 busy = _Z11Game_IsBusyv(GetGlobalContext());
        s32 firstObj = player * 2;
        if (busy) {
            pictureObj = oam + (firstObj + 4); markObj = oam + (firstObj + 5);
        } else {
            pictureObj = oam + (firstObj + 7); markObj = oam + (firstObj + 8);
        }

        s32 tile = popup->state + ITEM_POPUP_TILE;
        Vec3 playerPos;
        Vec3 pos;
        rowPos(player, &playerPos);
        Vec3 offset = popup->tail.out;
        a5_memcpy_((const s32*)&playerPos, (const s32*)&offset, (s32*)&pos);   // not a copy: pos = playerPos + offset
        drawItemSprite(popup, player, pictureObj, markObj, tile, &pos);

        // Next position
        s32 progress = (popup->frame << 12) / ITEM_POPUP_RISE_FRAMES;
        if (progress < 0)
            progress = 0;
        else if (progress > LERP_DONE)
            progress = LERP_DONE;
        popup->tail.t = progress;
        Sub_eval(&popup->tail);

        // This console's own player has had a popup
        if (*(u8*)REGW(0x212c504, 0x212c4e4, 0x212c5c4) == player)
            a5_0212c7c8[0x6d] |= 4;
    }
}

#define OBJ_X_BITS(x) (((u32)(x) & 0x1ff) << 16)

static inline void setItemObj(GXOamAttr* obj, s32 y, u32 xBits, u32 flags, u32 tile, u32 shape)
{
    obj->attr01 = flags | (shape | (u8)y | xBits);
    obj->attr2 = tile | OBJ_PRIORITY_1 | OBJ_PALETTE(7);
}

// rom: 0x0209f5c0 12Cls_0211c6e09drawItems
// Draw a 24-frame indicator for each player who called takeFrame(). At a screen edge,
// point outwards instead of following the player's facing and hide the fixed piece.
void Cls_0211c6e0::drawItems(s32 layer)
{
    GXOamAttr *fixed, *first, *second;
    s32 x, y;
    GXOamAttr* oam = (GXOamAttr*)((u8*)a5_0212dd90 + layer * OAM_LAYER_SIZE);
    for (s32 player = 0; player < 4; ++player) {
        if (m160[player] < 0) continue;
        if (!_Z11Game_IsBusyv(GetGlobalContext())) {
            fixed = oam + 11;
            first = oam + 12;
            second = oam + 13;
        } else {
            fixed = oam + (player * 3 + 12);
            first = oam + (player * 3 + 13);
            second = oam + (player * 3 + 14);
        }
        Vec3 pos;
        rowPos(player, &pos);
        x = pos.x / 0x1000;
        y = pos.y / 0x1000;
        s32 direction = a5_ed4c(this, player);
        s32 clamped = 0;
        if (x < 4) { direction = 1; clamped = 1; x = 4; }
        if (y < 4) { clamped = 1; y = 4; direction = 2; }
        if (x >= 252) { clamped = 1; x = 252; direction = 3; }
        if (y >= 188) { clamped = 1; y = 188; direction = 0; }
        s32 frame = (m160[player] / 6) % 2;
        u32 flags;
        if (clamped) {
            x -= 4;
            flags = 0x200;
            y -= 4;
        } else {
            flags = a5tbl::data_020de04c[direction].piece[0].flags;
            x += a5tbl::data_020ddcb8[direction].x;
            y += a5tbl::data_020ddcb8[direction].y;
        }
        if (!g_entTick[0x14] && !g_entTick[0x11]) {
            const A5ItemPiece* p = a5tbl::data_020de04c[direction].piece;
            setItemObj(fixed, y + p[0].y, OBJ_X_BITS(x + p[0].x), flags, p[0].tile, p[0].attr);
            p += frame * 2;
            setItemObj(first, y + p[1].y, OBJ_X_BITS(x + p[1].x), p[1].flags, p[1].tile, p[1].attr);
            u32 tile = p[2].tile;
            setItemObj(second, y + p[2].y, OBJ_X_BITS(x + p[2].x), p[2].flags, tile, p[2].attr);
        }
        if (++m160[player] >= 24) m160[player] = FRAME_NOT_TAKEN;
    }
}

#pragma pop

// rom: 0x0209f834 12Cls_0211c6e07runEnts
// Bounce the localized GAME OVER glyphs into place, or animate the three-piece banner.
#pragma push
#pragma opt_dead_assignments off
void Cls_0211c6e0::runEnts(s32 layer)
{
    if (m170 == 2) {
        bool bank = sizeValid(_ZN11GameContext11getLanguageEv(GetGlobalContext()));
        s32 i = 0;
        if (ent[0].row >= 0) {
            GXOamAttr* oam = (GXOamAttr*)((u8*)a5_0212dd90 + layer * OAM_LAYER_SIZE);
            do {
                GXOamAttr* slot = oam + i;
                const s32* row = data_020ddecc[bank][ent[i].row];
                u32 flags = row[2];
                s32 offset = ent[i].offset;
                slot->attr01 = (flags | (u8)(ent[i].accum / 0x1000 + 32)) | OBJ_X_BITS(offset / 0x1000);
                slot->attr2 = (row[1] + 0x180) | OBJ_PRIORITY_1;

                if (ent[i].timer > 0) {
                    --ent[i].timer;
                } else {
                    ent[i].accum += ent[i].period;
                    ent[i].period += 0x19a;
                    if (ent[i].accum > 0) {
                        ent[i].accum = -ent[i].accum;
                        s32 velocity = (s32)(((s64)ent[i].period * -0xa66 + 0x800) >> 12);
                        ent[i].period = velocity;
                        if ((velocity < 0 ? -velocity : velocity) < 0x1000) {
                            ent[i].accum = 0;
                            ent[i].period = 0;
                        }
                    }
                }
                ++i;
            } while (ent[i].row >= 0);
        }
    } else if (m170 == 3) {
        s32 frame = m174;
        GXOamAttr* oam = (GXOamAttr*)((u8*)a5_0212dd90 + layer * OAM_LAYER_SIZE);
        u32 y = (u8)(data_020ddc8c[frame / 15] + 0x94);
        oam[16].attr01 = 0x40e00094;
        oam[16].attr2 = 0x5600;
        oam[17].attr01 = y | 0x80df4000;
        oam[17].attr2 = 0x5604;
        oam[18].attr01 = 0x40df40b3;
        oam[18].attr2 = 0x560c;
        m174 = (frame + 1) % 30;
    }
    a5_2029c60(a5_getData(a5_getGlobal(), 0x36), 0x10, 1);
    a5_2029c60(a5_getData(a5_getGlobal(), 0x5f), 0x15, 1);
}
#pragma pop
#undef OBJ_X_BITS

// ============================================================================
// lerp callbacks and pixel helpers
// ============================================================================

// 12.4 fixed-point multiply with round-to-nearest.
static inline s32 a5_fxmul(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

// rom: 0x0209fa70 lerpScrollY
Vec3 lerpScrollY(const Vec3* ref, const Vec3* from, s32 t)
{
    Vec3 v;
    s32 base = ref->y - 0x4000;
    v.y = lerpScalar(&ref->y, &base, t * 2);
    v.x = ref->x + a5_fxmul(from->x - ref->x, t);
    v.z = 0;
    return v;
}

// rom: 0x0209faec Cls_0211c6f0_vf01
extern "C" void* Cls_0211c6f0_vf01(void* self)
{
    _ZdaPv(self);
    return self;
}

s32 lerpScalar(const s32* to, const s32* from, s32 t)
{
    int base = *from;
    int delta = *to - base;
    int factor = t - 0x1000;
    int step = (int)(((long long)delta * factor + 0x800) >> 12);
    return base + (int)(((long long)step * factor + 0x800) >> 12);
}

// rom: 0x0209fb40 pickVec
Vec3 pickVec(const Vec3* a, const Vec3* b, s32 t)
{
    if (t >= 0x1000) return *b;
    return *a;
}

// rom: 0x0209fb58 lerpVec
Vec3 lerpVec(const Vec3* a, const Vec3* b, s32 t)
{
    Vec3 v;
    v.x = a->x + a5_fxmul(b->x - a->x, t);
    v.y = a->y + a5_fxmul(b->y - a->y, t);
    v.z = a->z + a5_fxmul(b->z - a->z, t);
    return v;
}

// rom: 0x0209fbec lerpVecRev
Vec3 lerpVecRev(const Vec3* a, const Vec3* b, s32 t)
{
    Vec3 v;
    s32 f = t - 0x1000;
    v.x = b->x + a5_fxmul(a5_fxmul(a->x - b->x, f), f);
    v.y = b->y + a5_fxmul(a5_fxmul(a->y - b->y, f), f);
    v.z = b->z + a5_fxmul(a5_fxmul(a->z - b->z, f), f);
    return v;
}

// rom: 0x0209fcc4 func_0209fcc4
// CharCanvas_TileSize: the bytes one 8x8 tile of the canvas takes.
extern "C" int func_0209fcc4(const SDKCharCanvas* canvas)
{
    int bits = canvas->format << 6;
    return bits / 8;
}

// rom: 0x0209fcdc _Z7repByteii
// CharCanvas_RepeatPixel: a word with every pixel set to `color`, 8 pixels on a 4-bit canvas and 4 on
// an 8-bit one.
extern "C" u32 _Z7repByteii(const SDKCharCanvas* canvas, s32 color)
{
    if (canvas->format == 4) {
        color = color | (color << 4);
        color = color | (color << 8);
        color = color | (color << 16);
    } else {
        color = color | (color << 8);
        color = color | (color << 16);
    }
    return color;
}

// Tile_FillRect: fills a rectangle inside one 8x8 tile. `fill` is a word of repeated pixels
// (CharCanvas_RepeatPixel). A row is one word at 4 bits per pixel and two at 8, so the same masks
// pick the rectangle's columns in every row.
extern "C" void _Z10blitPixelsPviiji(void* tile, s32 x, s32 y, s32 w, s32 h, u32 fill, s32 bpp)
{
    if (w == 8 && h == 8) {
        func_02015b10(fill, tile, bpp << 3);
        return;
    }
    if (bpp == 4) {
        u32 left = x * 4;
        u32 right = 32 - (left + w * 4);
        u32 mask = ~0u >> left << (right + x * 4) >> right;
        u32 pixels = fill & mask;
        mask = ~mask;
        u32* row = (u32*)tile + y;
        u32* end = row + h;
        while (row < end) { *row = (*row & mask) | pixels; row++; }
    } else {
        u32 mask0, mask1;
        // From here on x and w are the bits to the left and right of the rectangle
        x *= 8;
        w = 64 - (x + w * 8);
        u32 left = x, right = w;
        mask0 = ~0u >> left;
        if (right >= 32) { u32 over = right - 32; mask0 = mask0 << (left + over) >> over; } else mask0 <<= left;
        mask1 = ~0u << right;
        if (left >= 32) { u32 over = left - 32; mask1 = mask1 >> (over + right) << over; } else mask1 >>= right;
        u32 pixels0 = fill & mask0;
        u32 pixels1 = fill & mask1;
        u32* row = (u32*)((u8*)tile + y * 8);
        u32* end = (u32*)((u8*)row + h * 8);
        mask0 = ~mask0; mask1 = ~mask1;
        for (; row < end; row += 2) { row[0] = (row[0] & mask0) | pixels0; row[1] = (row[1] & mask1) | pixels1; }
    }
}

// ============================================================================
// Cls_0211ed28 -- the font / tile blitter
// ============================================================================

// rom: 0x0209fe2c 12Cls_0211ed288blitRect
// The canvas's clearArea callback (SDKCharCanvasFunctions): fills a rectangle, given in pixels, with one
// color, tile by tile. Tiles on its edges are filled in part.
extern "C" void _ZN12Cls_0211ed288blitRectEPiP4Vec3iiii(const SDKCharCanvas* canvas, u32 color, s32 x, s32 y, s32 w, s32 h)
{
    s32 tileX;
    s32 bottom;
    s32 fillH;
    u32 fill;
    s32 tileY;
    s32 endX;
    s32 endY;
    s32 tileSize;
    u8 bpp;
    u8* row;
    s32 rowSize;
    s32 fillY;
    s32 fillBottom;
    s32 right;
    u8* tile;
    s32 startX;
    s32 fillX;
    s32 fillRight;
    right = x + w;
    bottom = y + h;
    fill = CharCanvas_RepeatPixel(canvas, color);
    tileY = y & ~7;
    startX = x & ~7;
    endX = (right + 7) & ~7;
    endY = (bottom + 7) & ~7;
    tileSize = CharCanvas_TileSize(canvas);
    rowSize = canvas->size * tileSize;
    bpp = canvas->format;
    row = canvas->vram + tileSize * ((tileY / 8) * canvas->size + startX / 8);
    for (; tileY < endY; tileY += 8) {
        fillY = tileY < y ? y - tileY : 0;
        fillBottom = bottom - tileY;
        if (fillBottom > 8)
            fillBottom = 8;
        fillH = fillBottom - fillY;
        tile = row;
        for (tileX = startX; tileX < endX; tileX += 8) {
            fillX = tileX < x ? x - tileX : 0;
            fillRight = right - tileX;
            if (fillRight > 8)
                fillRight = 8;
            Tile_FillRect(tile, fillX, fillY, fillRight - fillX, fillH, fill, bpp);
            tile += tileSize;
        }
        row += rowSize;
    }
}

// The canvas's clear callback (SDKCharCanvasFunctions): fills the whole canvas with one color.
extern "C" void _ZN12Cls_0211ed287fillSrcEv(const SDKCharCanvas* canvas, u32 color)
{
    u32 fill = CharCanvas_RepeatPixel(canvas, color);
    func_02015b10(fill, canvas->vram, canvas->width * canvas->height * CharCanvas_TileSize(canvas));
}

// The bit reader 0x0209ffec works on is a three-field state the callers keep on their own
// stack, not a member of the class.
// rom: 0x0209ffec a5_bits
struct A5Bits { u8* p; s8 left; u8 cur; };

// Reads the next `count` bits (at most 8) of a packed bitmap, highest bit first. When the current
// byte runs out, takes what is left of it and reads the rest from the next one.
u32 a5_bits(void* state, s32 count)
{
    BitReader* reader = (BitReader*)state;
    s32 left = reader->bits;
    u32 cur = reader->cur;
    u32 value;
    if (left < count) {
        s32 rest = count - left;
        reader->cur = *reader->src++;
        reader->bits = 8;
        value = a5_bits(reader, rest) | (cur << rest);
    } else {
        reader->bits = left - count;
        value = cur >> (left - count);
    }
    return value & (0xff >> (8 - count));
}

extern "C" asm void _ZN12Cls_0211ed285blit4Ev(A5BlitP*)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    ldr r5, [r0, #8]
    ldr r4, [r0, #0xc]
    cmp r5, #0
    strge r5, [sp]
    movlt r1, #0
    strlt r1, [sp]
    ldr r1, [r0, #0x10]
    mov r2, r4
    add r10, r5, r1
    ldr r1, [r0, #0x14]
    cmp r4, #0
    movlt r2, #0
    cmp r10, #8
    add r3, r4, r1
    movge r10, #8
    cmp r3, #8
    movge r3, #8
    cmp r4, #0
    movgt r4, #0
    cmp r5, #0
    ldr r7, [r0, #0x20]
    movgt r5, #0
    rsb r1, r4, #0
    mul r6, r10, r7
    ldr r8, [r0, #0x1c]
    rsb r4, r5, #0
    mul sb, r8, r4
    ldr r4, [r0, #0x18]
    mov r10, r6
    str r4, [sp, #4]
    ldr r4, [sp]
    cmp r7, #4
    mul r5, r4, r7
    ldr r4, [sp, #4]
    str r5, [sp]
    mla r4, r1, r4, sb
    ldr r1, [r0, #4]
    str r1, [sp, #0x14]
    ldr r1, [r0]
    bne _L20a01d0
    ldr r7, [r0, #0x24]
    add r0, r1, r2, lsl #2
    str r0, [sp, #0x10]
    add r0, r1, r3, lsl #2
    ldr r1, [sp, #0x10]
    str r0, [sp, #0xc]
    cmp r1, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r11, #0xf
    add r5, sp, #0x20
_L20a0120:
    ldr r0, [sp, #0x10]
    mov r1, r4, lsr #0x1f
    ldr sb, [r0]
    ldr r0, [sp, #0x14]
    rsb r2, r1, r4, lsl #29
    add r0, r0, r4, lsr #3
    str r0, [sp, #0x20]
    mov r0, #0
    strb r0, [sp, #0x24]
    strb r0, [sp, #0x25]
    mov r0, r5
    add r1, r1, r2, ror #29
    bl a5_bits
    ldr r0, [sp]
    cmp r0, r10
    mov r6, r0
    bhs _L20a01a8
_L20a0164:
    mov r0, r5
    mov r1, r8
    bl a5_bits
    cmp r0, #0
    beq _L20a019c
    ldr r1, =REGW(0x217d350, 0x217d330, 0x217d410)
    mvn r0, r11, lsl r6
    ldr r2, [r1, #4]
    ldr r1, =data_0211ed0c
    and r0, sb, r0
    ldr r1, [r1, r2, lsl #2]
    ldrb r1, [r1, #4]
    add r1, r7, r1
    orr sb, r0, r1, lsl r6
_L20a019c:
    add r6, r6, #4
    cmp r6, r10
    blo _L20a0164
_L20a01a8:
    ldr r1, [sp, #0x10]
    ldr r0, [sp, #0xc]
    str sb, [r1], #4
    cmp r1, r0
    ldr r0, [sp, #4]
    str r1, [sp, #0x10]
    add r4, r4, r0
    blo _L20a0120
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a01d0:
    ldr r5, [r0, #0x24]
    add r0, r1, r3, lsl #3
    add r11, r1, r2, lsl #3
    str r0, [sp, #8]
    cmp r11, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a01ec:
    mov r1, r4, lsr #0x1f
    rsb r0, r1, r4, lsl #29
    add r1, r1, r0, ror #29
    ldmia r11, {r6, r7}
    mov r0, #0
    strb r0, [sp, #0x1c]
    strb r0, [sp, #0x1d]
    ldr r0, [sp, #0x14]
    add r0, r0, r4, lsr #3
    str r0, [sp, #0x18]
    add r0, sp, #0x18
    bl a5_bits
    ldr sb, [sp]
    mov r0, sb
    cmp r0, r10
    bhs _L20a0274
_L20a022c:
    add r0, sp, #0x18
    mov r1, r8
    bl a5_bits
    cmp r0, #0
    beq _L20a0268
    add r1, r5, r0
    cmp sb, #0x20
    mov r0, #0xff
    mvnlo r0, r0, lsl sb
    andlo r0, r6, r0
    subhs r2, sb, #0x20
    orrlo r6, r0, r1, lsl sb
    mvnhs r0, r0, lsl r2
    andhs r0, r7, r0
    orrhs r7, r0, r1, lsl r2
_L20a0268:
    add sb, sb, #8
    cmp sb, r10
    blo _L20a022c
_L20a0274:
    ldr r0, [sp, #8]
    str r7, [r11, #4]
    str r6, [r11], #8
    cmp r11, r0
    ldr r0, [sp, #4]
    add r4, r4, r0
    blo _L20a01ec
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020a02a0 a5_addr
// Finds the canvas tile where a w x h picture at pixel (x, y) starts, or 0 when the picture is empty or
// off the canvas. *outX and *outY get the picture's position inside that tile, still negative when it
// starts left of or above the canvas.
extern "C" void* _Z7a5_addrPiS_P3Gfxiiii(s32* outX, s32* outY, const SDKCharCanvas* canvas, s32 x, s32 y, s32 w, s32 h)
{
    s32 tileSize = CharCanvas_TileSize(canvas);
    u8 width = w;
    u8 height = h;
    s32 canvasW = canvas->width;
    s32 canvasH = canvas->height;
    u8* vram = canvas->vram;
    s32 left, top, tilesX, tilesY;
    u32 right, bottom;
    if (width == 0) return 0;
    if (x + width < 0 || y + height < 0) return 0;
    left = x <= 0 ? 0 : (u32)x >> 3;
    top = y <= 0 ? 0 : (u32)y >> 3;
    right = (u32)(x + width + 7) >> 3;
    if (canvasW <= right) right = canvasW;
    bottom = (u32)(y + height + 7) >> 3;
    if (canvasH <= bottom) bottom = canvasH;
    tilesY = bottom - top;
    tilesX = right - left;
    if (tilesX < 0 || tilesY < 0) return 0;
    s32 offset = tileSize * (canvas->size * top + left);
    if (x >= 0) x &= 7;
    *outX = x;
    if (y >= 0) y &= 7;
    *outY = y;
    return vram + offset;
}

struct A5BlitP {
    u8* dst; const u8* src; s32 x; s32 y; s32 w; s32 h; s32 rowBits; s32 srcBpp; s32 dstBpp; s32 pal;
};

// rom: 0x020a0378 Cls_0211ed28::blit
// The canvas's drawGlyph callback (SDKCharCanvasFunctions): draws a glyph with its top left corner at
// pixel (x, y), one canvas tile at a time. `color` is the color of the glyph's pixels of value 1.
extern "C" void _ZN12Cls_0211ed284blitEPiiiS0_iii(const SDKCharCanvas* canvas, const NNSG2dFont* font, s32 x, s32 y, s32 color, const SDKGlyphImage* glyph)
{
    A5BlitP part;
    s32 tilesX;
    s32 partX;
    s32 endX;
    u8* tile;
    s32 tileSize = CharCanvas_TileSize(canvas);
    u32 canvasW = canvas->width;
    u32 glyphW = glyph->widths->glyphWidth;
    u32 canvasH = canvas->height;
    u8* vram = canvas->vram;
    u32 glyphH = font->info->glyph->cellHeight;
    if (glyphW == 0)
        return;
    s32 glyphRight = x + glyphW;
    if (glyphRight < 0)
        return;
    s32 glyphBottom = y + glyphH;
    if (glyphBottom < 0)
        return;
    // The tiles it covers, clipped to the canvas
    u32 left = 0;
    if (x > 0)
        left = (u32)x >> 3;
    u32 top = 0;
    if (y > 0)
        top = (u32)y >> 3;
    u32 right = (u32)(glyphRight + 7) >> 3;
    if (canvasW <= right)
        right = canvasW;
    u32 bottom = (u32)(glyphBottom + 7) >> 3;
    if (canvasH <= bottom)
        bottom = canvasH;
    tilesX = right - left;
    s32 tilesY = bottom - top;
    if (tilesX < 0)
        return;
    if (tilesY < 0)
        return;
    s32 rowTiles = canvas->size;
    tile = vram + tileSize * (rowTiles * top + left);
    s32 nextRow = tileSize * (rowTiles - tilesX);
    // From here on x and y are the glyph's position in the tile being drawn
    if (x >= 0)
        x &= 7;
    if (y >= 0) y &= 7;
    s32 endY = y - tilesY * 8;
    part.src = glyph->image;
    part.pal = color - 1;
    NNSG2dFontInformation* info = font->info;
    part.w = glyphW;
    part.h = glyphH;
    u8 bpp = info->glyph->bpp;
    part.srcBpp = bpp;
    part.dstBpp = canvas->format;
    endX = x - tilesX * 8;
    part.rowBits = (s16)bpp * (s16)info->glyph->cellWidth;
    for (; y > endY; y -= 8) {
        part.y = y;
        for (partX = x; partX > endX; partX -= 8) {
            part.dst = tile;
            part.x = partX;
            _ZN12Cls_0211ed285blit4Ev(&part);
            tile += tileSize;
        }
        tile += nextRow;
    }
}

// rom: 0x020a0508 fill
extern "C" void _ZN12Cls_0211ed284fillEiiii(ObjV108* self, s32 row, s32 n, s32 color, s32)
{
    u32 val = _Z7repByteii(&self->gfx, color);
    u8* dst = self->gfx.vram + row * self->gfx.width * func_0209fcc4(&self->gfx);
    s32 size = self->gfx.width * n * func_0209fcc4(&self->gfx);
    func_02015b10(val, dst, size);
}

// rom: 0x020a0564 func_020a0564
extern "C" void func_020a0564(void* self, unsigned int value)
{ *(unsigned char*)((char*)self + 53) = value; }

// rom: 0x020a056c func_020a056c
extern "C" void func_020a056c(void* self, unsigned int value)
{ *(unsigned char*)((char*)self + 52) = value; }

extern "C" void _ZN12Cls_0211ed285allocEiiiiiiii(ObjV108* self, void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g)
{
    a5_20c5f1c(&self->gfx, a, (u32)f >> 3, (u32)g >> 3, 4);
    self->text.font = _ZN11GameContext7getFontEv(GetGlobalContext());
    self->text.canvas = &self->gfx;
    self->text.hSpace = 1;
    self->text.vSpace = 1;
    func_020c6008(static_cast<u16*>(b), (u32)f >> 3, (u32)g >> 3, (u32)d >> 3, (u32)e >> 3, 0x20, c & 0x3ff, 0);
    self->m08 = b;
    self->x04 = 0;
    self->x06 = 0;
}

// rom: 0x020a0624 func_020a0624
extern "C" void func_020a0624(void* self)
{ *(unsigned char*)((char*)self + 54) = 0; }

// rom: 0x020a0630 func_020a0630
extern "C" unsigned int func_020a0630(const void* self)
{ return *(const unsigned char*)((const char*)self + 54); }

// rom: 0x020a0638 func_020a0638
extern "C" void func_020a0638(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 56) = value; }

// rom: 0x020a0640 Cls_0211ed28::vf00
extern "C" void _ZN12Cls_0211ed284vf00EP4Vec3i(ObjV108* self, Vec3* v, s32 flags)
{
 s32 x = *(volatile s32*)&v->x;
 s32 y = *(volatile s32*)&v->y;
 s32 z = *(volatile s32*)&v->z;
 Vec3 pos;
 *(volatile s32*)&pos.x = x;
 *(volatile s32*)&pos.y = y;
 *(volatile s32*)&pos.z = z;
 if (self->H()[0xd8] & 0x80) {
  a5_palSet(self->H(), self->H()[0xd8] & 0x3f);
  self->H()[0xd8] = 0;
 }
 s32 n = ((s32 (*)(void*, s32))_ZN6Cursor4peekEPi)(&pos, 0);
 NNSG2dFont* font = _ZN11GameContext7getFontEv(GetGlobalContext());
 self->gfx.funcs = &a5_020de464;
((u32*)g_0217D350)[1] = self->H()[0x2b];
 s32 w = a5_20c5e00(&self->gfx, font, self->x04, self->x06 + self->x35, 1, (u16)n);
 self->x36 = 1;
 self->x04 = self->x04 + (s16)w;
 u8* host = self->H();
 if (host[0x25] == 2) {
  host[0xdc] = 0x78;
  self->H()[0xac] = 0x5e;
  self->H()[0xad] = 0x73;
 } else if (n != 0x120 && host[0xd] != 0 && ((s8*)host)[0xde] == 0) {
  host[0xde] = 4;
a5_sound(((u32*)(void*)data_020de480)[self->H()[0xd]]);
 }
 self->H()[0xd9] = 1;
}

extern "C" void _ZN12Cls_0211ed284vf01Ev(ObjV108* self)
{
    u8* host = self->H();
    if (host[0x25] != 2)
        host[0xd2] = 2;
    else
        host[0xdf] = 3;
    host = self->H();
    switch (host[0xdf]) {
    case 0:
        host[0xe0] = 1;
        break;
    case 2:
        host[0xd1] = 5;
        break;
    default:
        host[0xd1] = 4;
        break;
    }
    host = self->H();
    host[0xdf] = (host[0xdf] ^ 1) | 2;
    self->H()[0xd9] = 0;
    host = self->H();
    if (host[0xe7] != 0)
        host[0xd2] = 1;
}

// rom: 0x020a0814 Cls_0211ed28_vf02
extern "C" void Cls_0211ed28_vf02(ObjV108* self, u32 v)
{
    if (v == 0xff)
        self->H()[0xd6] = 1;
    else
        self->H()[0xdd] = v;
}

// rom: 0x020a082c func_020a082c
extern "C" void func_020a082c(void* self, unsigned int first, unsigned int second)
{ *(unsigned short*)((char*)self + 4) = first; *(unsigned short*)((char*)self + 6) = second; }

// rom: 0x020a0838 Cls_0211ed28_vf03
extern "C" void Cls_0211ed28_vf03(ObjV108* self, unsigned value)
{
    self->H()[0xdc] = (u8)value;
}

extern "C" u8 g_0217D350[];      // font host state: [0] mode, [8] dirty
extern "C" u32 data_0217d350[];  // the same words, cleared as a block
extern "C" u32 g_0217D358[];

extern "C" void _ZN12Cls_0211ed284vf04Ev(ObjV108* self)
{
    self->H()[0xd6] = 1;
    u8* host = self->H();
    if (host[0x25] != 2 && g_0217D350[0] == 1) {
        host[0xd1] = 6;
        g_0217D350[8] = g_0217D350[0] = 2;
        return;
    }
    host[0xd1] = 2;
}

// rom: 0x020a0898 Cls_0211ed28_vf05
extern "C" void Cls_0211ed28_vf05(void)
{ }

extern "C" void _ZN12Cls_0211ed284vf06Ev(ObjV108* self)
{
    if (g_0217D350[0] == 1)
        return;
    func_02015b10(0, data_0217d350, 4);
    func_02015b10(0, g_0217D358, 0x14);
    g_0217D350[8] = g_0217D350[0] = 1;
}

// rom: 0x020a08f0 Cls_0211ed28::vf07
extern "C" void _ZN12Cls_0211ed284vf07Ei(ObjV108* self, s32 v)
{
    switch (v) {
    case 0: case 1: case 2: case 3:
        // The ROM host pointer is at +0x38; use its measured byte layout.
        self->H()[13] = (u8)v;
    }
}

// rom: 0x020a0918 a5_expand
// Copy nonzero 4-bit pixels into the destination tile, spilling into the next tile at +0x20.
// The original ignores skipY and pitch; each 8-pixel row occupies four bytes.
void a5_expand(u32 skip, s32 /* skipY */, const u8* src, u8* dst, s32 /* pitch */)
{
    u32 split = 8 - skip;
    u8* nextTile;
    struct { u32 srcX; u32 dstX; } position;
    u8 leadingWidth = 8 - skip;
    u32 row, nextRow, srcX, dstX;
    for (row = 0; row < 8; row++) {
        for (position.srcX = 0, position.dstX = skip; position.srcX < leadingWidth;
             position.srcX++, position.dstX++) {
            s32 packed = src[row * sizeof(u32) + (position.srcX >> 1)];
            u8 previous = dst[row * sizeof(u32) + (position.dstX >> 1)];
            u32 color = (position.srcX & 1) ? (packed >> 4) & 15 : packed & 15;
            if (color) {
                if (position.dstX & 1) previous = (previous & 15) | (color << 4);
                else previous = (previous & 0xf0) | color;
                dst[row * sizeof(u32) + (position.dstX >> 1)] = previous;
            }
        }
    }
    if (!skip) return;
    nextTile = dst + 32;
    for (nextRow = 0; nextRow < 8; nextRow++) {
        for (srcX = (u8)split, dstX = 0; srcX < 8; srcX++, dstX++) {
            s32 packed = src[nextRow * sizeof(u32) + (srcX >> 1)];
            u8 previous = nextTile[nextRow * sizeof(u32) + (dstX >> 1)];
            u32 color = (srcX & 1) ? (packed >> 4) & 15 : packed & 15;
            if (color) {
                if (dstX & 1) previous = (previous & 15) | (color << 4);
                else previous = (previous & 0xf0) | color;
                nextTile[nextRow * sizeof(u32) + (dstX >> 1)] = previous;
            }
        }
    }
}

// rom: 0x020a0a18 blitPattern
// Four 8x8 quadrants: (dx,dy),(dx,dy+8) -> +0x00/+0x40, then the same pair -> +0x20/+0x60.
extern "C" void blitPattern(const u8* dst, const SDKCharCanvas* g, s32 x, s32 y)
{
    s32 ox, oy;
    u8* a;
    a = (u8*)_Z7a5_addrPiS_P3Gfxiiii(&ox, &oy, g, x, y, 8, 16);
    if (a) a5_expand(ox, oy, dst, a, 0x20);
    a = (u8*)_Z7a5_addrPiS_P3Gfxiiii(&ox, &oy, g, x + 8, y, 8, 16);
    if (a) a5_expand(ox, oy, dst + 0x40, a, 0x20);
    a = (u8*)_Z7a5_addrPiS_P3Gfxiiii(&ox, &oy, g, x, y + 8, 8, 16);
    if (a) a5_expand(ox, oy, dst + 0x20, a, 0x20);
    a = (u8*)_Z7a5_addrPiS_P3Gfxiiii(&ox, &oy, g, x + 8, y + 8, 8, 16);
    if (a) a5_expand(ox, oy, dst + 0x60, a, 0x20);
}

// rom: 0x020a0b64 Cls_0211ed28::vf08
extern "C" void _ZN12Cls_0211ed284vf08Ei(ObjV108* self, s32 idx)
{
    A5Codes31 codes = data_020de58c;
    u16 c = codes.v[idx];
    if (idx == 0x1c) {
        a5_winHide(self->host, 0);
        return;
    }
    u16 code = ((c & 0xc0) << 6) | 0x400 | (c & 0x3f);
    u8* host = self->H();
    host[0xd8] = host[0xd7] | 0x80;
    a5_palSet(self->host, (u8)(((code & 0xf000) >> 8) | 0x81));
    self->H()[0xd9] = 0;
    u8 setting = a5_0212c7c8[0x8e];
    s32 alt = 1;
    if (setting != 1 && setting != 4) alt = 0;
    u8* data;
    if (alt)
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x286);
    else
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1be);
    blitPattern(data + ((u32)(code << 24) >> 17), &self->gfx, self->x04, self->x06 + self->x35);
    self->x04 += 0x10;
}

// rom: 0x020a0c90 Cls_0211ed28::vf09
extern "C" void _ZN12Cls_0211ed284vf09Ei(ObjV108* self, s32 idx)
{
    A5Codes14 codes = data_020de570;
    u16 c = codes.v[idx];
    u16 code = ((c & 0xc0) << 6) | 0x400 | (c & 0x3f);
    u8* host = self->H();
    host[0xd8] = host[0xd7] | 0x80;
    a5_palSet(self->host, (u8)(((code & 0xf000) >> 8) | 0x81));
    self->H()[0xd9] = 0;
    u8 setting = a5_0212c7c8[0x8e];
    s32 alt = 1;
    if (setting != 1 && setting != 4) alt = 0;
    u8* data;
    if (alt)
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x286);
    else
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1be);
    if (idx == 3) code = 0x21;
    if (idx == 4) code = 0x22;
    blitPattern(data + ((u32)(code << 24) >> 17), &self->gfx, self->x04, self->x06 + self->x35);
    self->x04 += 0x10;
}
