// Cls_0211c6e0 / Cls_0211c6f0 (vtable 0x0211c6e0) and the font blitter Cls_0211ed28 (0x0211ed28).
// ARM9 block 0x0209e0c4..0x020a0dac.  Layout: a5_class_0211c6e0.h; notes in
// docs/decomp/a5_class_0211c6e0.md.
#define EXTERN_C_DECL extern "C"

#include "a5_class_0211c6e0.h"
#include "../region.h"

extern "C" void data_020ddd5c(...);

extern "C" void data_020ddd74(...);
extern "C" const u16 data_020ddd8c[][16];   // per-language entity ids, 0-terminated
extern "C" const s8 data_020ddcd8[];   // per-window {y, x} OAM offsets, paired with data_020ddcd9
extern "C" void Cls_0211c6e0_rowPos(...);
extern "C" void data_020de04c(...);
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
extern "C" void data_020ddc94(...);
extern "C" void data_020ddcb8(...);
extern "C" void data_020ddc8c(...);
extern "C" void* _ZN11GameContext7getFontEv(...);
extern "C" void* GetGlobalContext(...);

struct Vec3Pair { Vec3 a, b; };
extern "C" const Vec3Pair data_020ddd44;   // rest positions of sub[0] / sub[1]
extern "C" void Cls_0211c6e0_setMode(...);
extern "C" const Vec3 data_020ddd38;
extern "C" const Vec3 data_020ddd08;
extern "C" const Vec3 data_020ddd20;
extern "C" const s32 data_020de1dc[][16];   // per-language scroll offsets
// 0x94-byte entity slot table at 0x0212ceb0; +0x28 points at the slot's actor.
struct EnSlot { u8 pad00[0x28]; u8* actor; u8 pad2c[0x94 - 0x2c]; };
extern "C" EnSlot En_table[];
extern "C" void Cls_0211c6e0_drawSub0(...);
extern "C" void data_020ddc84(...);
extern "C" void g_entTick(...);
extern "C" u8* _ZN11GameContext7getDataEj(...);
extern "C" void data_0211ed0c(...);
extern "C" void Cls_0211ed28_blit4(...);
extern "C" void func_020c6008(...);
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
u32  repByte(s32 g, s32 v);
u32  a5_bits(void* st, s32 want);
void* a5_addr(s32* ox, s32* oy, Gfx* g, s32 x, s32 y, s32 w, s32 h);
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
void Cls_0211c6e0::reset()
{
    Vec3Pair start = data_020ddd44;
    m08 = 0xff;
    sub[0].a.x = start.a.x; sub[0].a.y = start.a.y; sub[0].a.z = start.a.z;
    sub[0].b.x = start.a.x; sub[0].b.y = start.a.y; sub[0].b.z = start.a.z;
    sub[0].t = 0x1000;
    Sub_eval(&sub[0]);
    sub[1].a.x = start.b.x; sub[1].a.y = start.b.y; sub[1].a.z = start.b.z;
    sub[1].b.x = start.b.x; sub[1].b.y = start.b.y; sub[1].b.z = start.b.z;
    sub[1].t = 0x1000;
    Sub_eval(&sub[1]);

    m6c = 0x199;
    for (s32 i = 0; i < 4; i++) {
        m70[i] = 0xff;
        item[i].state = 0;
        item[i].frame = 0;
        m160[i] = -1;
    }
    m170 = 0;
    for (s32 i = 0; i < 16; i++) {
        ent[i].row = -1;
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

void Cls_0211c6e0::config(s32 layer)
{
    s32 old = m08;
    if (layer < 0)
        layer = -1;
    if (old == layer)
        return;
    Vec3Pair shown = *(const Vec3Pair*)data_020ddd5c;
    Vec3Pair hidden = *(const Vec3Pair*)data_020ddd74;
    m08 = layer;
    if (_Z11Game_IsBusyv(GetGlobalContext())) {
        setMode(0);
        return;
    }
    if (m08 < 0) {
        Sub_start(&sub[0], (LerpFn)lerpVec, &shown.a, &hidden.a);
        Sub_start(&sub[1], (LerpFn)lerpVec, &shown.b, &hidden.b);
        m6c = 0x400;
        setMode(1);
        return;
    }
    if (old < 0 && m08 >= 0) {
        Sub_start(&sub[0], (LerpFn)lerpVec, &hidden.a, &shown.a);
        Sub_start(&sub[1], (LerpFn)lerpVec, &hidden.b, &shown.b);
        m6c = 0x400;
        if (m08 < 2)
            setMode(1 - m08);
        return;
    }
    LerpFn f0, f1;
    if (m08 == 0) {
        f0 = (LerpFn)lerpScrollY;
        f1 = (LerpFn)pickVec;
    } else {
        f0 = (LerpFn)pickVec;
        f1 = (LerpFn)lerpScrollY;
    }
    Sub_hold(&sub[0], f0, &shown.a);
    Sub_hold2(&sub[1], f1, &shown.b);
    m6c = 0x199;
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
asm void Cls_0211c6e0::drawSub0(s32 layer)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    mov r10, r0
    ldr r0, [r10, #8]
    cmp r0, #2
    addge sp, sp, #0x28
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    mov sb, #0
    add r4, r0, r1, lsl #10
    add r5, r4, #0x20
    add r3, r4, #0x10
    add r2, r4, #0x28
    add r1, r4, #0x18
    add r0, r4, #0x30
    str r4, [sp, #0x14]
    str r5, [sp, #0x18]
    str r3, [sp, #0xc]
    str r2, [sp, #0x10]
    str r1, [sp, #4]
    str r0, [sp, #8]
_L209ef48:
    add r0, r10, sb, lsl #2
    ldr r8, [r0, #0x70]
    cmp r8, #0xff
    bge _L209f13c
    ldr r0, [r10, #8]
    mov r7, #1
    cmp r0, sb
    beq _L209ef7c
    cmp r0, #0
    bge _L209ef78
    cmp sb, #0
    beq _L209ef7c
_L209ef78:
    mov r7, #0
_L209ef7c:
    mov r0, #0x30
    mla r0, sb, r0, r10
    add r0, r0, #0x28
    add r5, sp, #0x1c
    ldmia r0, {r0, r1, r2}
    stmia r5, {r0, r1, r2}
    ldr r2, [sp, #0x1c]
    ldr r1, [sp, #0x20]
    mov r0, r2, asr #0xb
    add r0, r2, r0, lsr #20
    mov r5, r0, asr #0xc
    mov r0, r1, asr #0xb
    add r0, r1, r0, lsr #20
    mov r0, r0, asr #0xc
    add r6, r0, #4
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    mov r3, #1
    ldrb r0, [r0, #0x8e]
    cmp r0, #1
    cmpne r0, #4
    movne r3, #0
    cmp r3, #0
    beq _L209efe4
    bl GetGlobalContext
    ldr r1, =0x287
    b _L209efec
_L209efe4:
    bl GetGlobalContext
    mov r1, #0xa1
_L209efec:
    bl _ZN11GameContext7getDataEj
    ldr r2, =data_0211c700
    mov r1, r0
    ldr r3, [r2, r8, lsl #2]
    mov r0, sb, lsl #7
    ldr r3, [r3]
    add r0, r0, #0x5d00
    add r0, r0, #0x6400000
    mov r2, #0x80
    add r1, r1, r3
    dcd 0xfaff9565 // blx L_020845b0
    ldr r0, =data_020ddcd8
    mov r1, r8, lsl #1
    ldrsb r0, [r0, r1]
    cmp r7, #0
    str r0, [sp]
    ldr r0, =data_020ddcd8
    add r0, r0, r8, lsl #1
    ldrsb r11, [r0, #1]
    mov r0, #4
    beq _L209f04c
    mov r0, r10
    mov r1, sb
    bl func_0209ed6c
_L209f04c:
    ldr r1, =data_020ddca4
    cmp r8, #7
    ldrb r8, [r1, r8]
    bne _L209f074
    ldr r1, =En_table
    mov r2, #0x94
    mla r1, sb, r2, r1
    ldrb r1, [r1, #0xf]
    tst r1, #2
    movne r8, #1
_L209f074:
    ldr r1, =0x711
    sub ip, r6, #9
    orr r0, r1, r0, lsl #12
    add r1, sp, #0x14
    ldr r3, [r1, sb, lsl #2]
    ldr r1, [sp]
    sub r2, r5, #8
    add r1, r2, r1
    add r11, ip, r11
    cmp r7, #0
    add r7, r7, r11
    and r7, r7, #0xff
    mov r1, r1, lsl #0x17
    orr r7, r7, #0x40000000
    orr r1, r7, r1, lsr #7
    str r1, [r3]
    mov r1, sb, lsl #2
    add r1, r1, #0x2e8
    orr r1, r1, #0x400
    orr r1, r1, r8, lsl #12
    strh r1, [r3, #4]
    sub r3, r6, #0x10
    and r7, r3, #0xff
    add r1, sp, #0xc
    orr r7, r7, #0x8000
    sub r3, r5, #0x10
    mov r0, r0, lsl #0x10
    ldr r1, [r1, sb, lsl #2]
    orr r7, r7, #0x80000000
    mov r3, r3, lsl #0x17
    orr r3, r7, r3, lsr #7
    mov r0, r0, lsr #0x10
    str r3, [r1]
    strh r0, [r1, #4]
    mov r1, r5, lsl #0x17
    orr r1, r7, r1, lsr #7
    orr r3, r1, #0x10000000
    add r1, sp, #4
    ldr r1, [r1, sb, lsl #2]
    str r3, [r1]
    strh r0, [r1, #4]
    beq _L209f13c
    sub r0, r6, #0x14
    and r0, r0, #0xff
    mov r1, r2, lsl #0x17
    orr r0, r0, #0x40000000
    orr r0, r0, r1, lsr #7
    str r0, [r4, #8]
    ldr r0, =0x47f6
    strh r0, [r4, #0xc]
_L209f13c:
    add sb, sb, #1
    cmp sb, #2
    blt _L209ef48
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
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

// rom: 0x0209f2e8 12Cls_0211c6e011updateItems
asm void Cls_0211c6e0::updateItems(s32 layer)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x3c
    ldr r2, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    str r0, [sp, #8]
    add r0, r0, #0x80
    add r4, r2, r1, lsl #10
    mov r5, #0
    str r0, [sp]
    mvn r11, #0xf
_L209f30c:
    mov r0, #0x38
    mul r1, r5, r0
    ldr r0, [sp]
    add r6, r0, r1
    ldr r0, [r0, r1]
    cmp r0, #0
    beq _L209f588
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    mov r1, r5, lsl #1
    cmp r0, #0
    addne r0, r1, #4
    addne r7, r4, r0, lsl #3
    addne r0, r1, #5
    addeq r0, r1, #7
    addeq r7, r4, r0, lsl #3
    addeq r0, r1, #8
    ldr r1, [r6]
    add r8, r4, r0, lsl #3
    add sb, r1, #0x3d8
    ldr r0, [sp, #8]
    mov r1, r5
    add r2, sp, #0x30
    bl Cls_0211c6e0_rowPos
    add r0, r6, #0x24
    add r3, sp, #0x18
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    add r0, sp, #0x30
    mov r1, r3
    add r2, sp, #0x24
    bl a5_memcpy_
    ldr r2, [sp, #0x24]
    ldr r1, [sp, #0x28]
    mov r0, r2, asr #0xb
    add r0, r2, r0, lsr #20
    cmp r11, r0, asr #12
    mov r3, r0, asr #0xc
    mov r0, r1, asr #0xb
    add r0, r1, r0, lsr #20
    mov r0, r0, asr #0xc
    mov r1, #0
    cmple r3, #0x100
    bge _L209f3cc
    cmp r0, r11
    blt _L209f3cc
    cmp r0, #0xf0
    blt _L209f3d0
_L209f3cc:
    mov r1, #0x200
_L209f3d0:
    ldr r2, =En_table
    mov r10, #0x94
    mla r2, r5, r10, r2
    ldrh r2, [r2, #8]
    cmp r3, #0
    movlt r3, #0
    cmp r3, #0xf0
    movge r3, #0xf0
    cmp r0, #0
    movlt r0, #0
    cmp r0, #0xe8
    movge r0, #0xe8
    cmp r2, #0xa9
    beq _L209f424
    ldr r2, =g_entTick
    ldrb r2, [r2, #0x14]
    cmp r2, #0
    ldreq r2, =g_entTick
    ldreqb r2, [r2, #0x11]
    cmpeq r2, #0
    beq _L209f428
_L209f424:
    mov r1, #0x200
_L209f428:
    orr r10, sb, #0x400
    mov r2, r3, lsl #0x17
    ldr ip, [r6]
    ldr sb, =data_020ddc94
    add r3, r3, #8
    ldr sb, [sb, ip, lsl #2]
    mov ip, r3, lsl #0x17
    and r3, r0, #0xff
    orr r2, r3, r2, lsr #7
    orr r2, r1, r2
    orr sb, r10, sb, lsl #12
    str r2, [r7]
    strh sb, [r7, #4]
    ldr r3, [r6, #4]
    mov r2, r3, asr #1
    add r7, r3, r2, lsr #30
    add sb, r3, #1
    ldr r3, =0x66666667
    mov lr, r7, asr #2
    smull r2, r10, r3, lr
    str r2, [sp, #4]
    mov r2, lr, lsr #0x1f
    add r10, r2, r10, asr #1
    mov r2, #5
    smull r3, r10, r2, r10
    ldr r2, =data_020ddc84
    rsb r10, r3, r7, asr #2
    ldrsb r2, [r2, r10]
    cmp sb, #0xb4
    add r0, r0, r2
    and r0, r0, #0xff
    orr r0, r0, ip, lsr #7
    orr r0, r1, r0
    str r0, [r8]
    ldr r0, =0x77d8
    strh r0, [r8, #4]
    str sb, [r6, #4]
    movgt r0, #0
    strgt r0, [r6]
    strgt r0, [r6, #4]
    ldr r0, [r6, #4]
    mov r2, r0, lsl #0xc
    ldr r0, =0x66666667
    smull r1, r3, r0, r2
    mov r0, r2, lsr #0x1f
    adds r3, r0, r3, asr #2
    movmi r3, #0
    bmi _L209f4f0
    cmp r3, #0x1000
    movgt r3, #0x1000
_L209f4f0:
    str r3, [r6, #0x30]
    ldr r7, [r6, #0x34]
    cmp r7, #0
    beq _L209f52c
    ldr r3, [r6, #0x30]
    add r0, sp, #0xc
    add r1, r6, #0xc
    add r2, r6, #0x18
    blx r7
    ldr r0, [sp, #0xc]
    str r0, [r6, #0x24]
    ldr r0, [sp, #0x10]
    str r0, [r6, #0x28]
    ldr r0, [sp, #0x14]
    b _L209f564
_L209f52c:
    ldr r0, [r6, #0x30]
    cmp r0, #0x1000
    blt _L209f550
    ldr r0, [r6, #0x18]
    str r0, [r6, #0x24]
    ldr r0, [r6, #0x1c]
    str r0, [r6, #0x28]
    ldr r0, [r6, #0x20]
    b _L209f564
_L209f550:
    ldr r0, [r6, #0xc]
    str r0, [r6, #0x24]
    ldr r0, [r6, #0x10]
    str r0, [r6, #0x28]
    ldr r0, [r6, #0x14]
_L209f564:
    str r0, [r6, #0x2c]
    ldr r0, =REGW(0x212c504, 0x212c4e4, 0x212c5c4)
    ldrb r0, [r0]
    cmp r0, r5
    ldreq r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldreqb r0, [r0, #0x6d]
    orreq r1, r0, #4
    ldreq r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    streqb r1, [r0, #0x6d]
_L209f588:
    add r5, r5, #1
    cmp r5, #4
    blt _L209f30c
    add sp, sp, #0x3c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0209f5c0 12Cls_0211c6e09drawItems
asm void Cls_0211c6e0::drawItems(s32 layer)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    ldr r2, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    mov r10, r0
    mvn r0, #0
    add r8, r2, r1, lsl #10
    mov sb, #0
    str r0, [sp]
_L209f5e0:
    add r0, r10, sb, lsl #2
    ldr r0, [r0, #0x160]
    cmp r0, #0
    blt _L209f80c
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    addeq r11, r8, #0x58
    addeq r4, r8, #0x60
    addeq r5, r8, #0x68
    beq _L209f628
    add r1, sb, sb, lsl #1
    add r0, r1, #0xc
    add r11, r8, r0, lsl #3
    add r0, r1, #0xd
    add r4, r8, r0, lsl #3
    add r0, r1, #0xe
    add r5, r8, r0, lsl #3
_L209f628:
    mov r0, r10
    mov r1, sb
    add r2, sp, #4
    bl Cls_0211c6e0_rowPos
    ldr r2, [sp, #4]
    ldr r1, [sp, #8]
    mov r0, r2, asr #0xb
    add r0, r2, r0, lsr #20
    mov r6, r0, asr #0xc
    mov r0, r1, asr #0xb
    add r0, r1, r0, lsr #20
    mov r7, r0, asr #0xc
    mov r0, r10
    mov r1, sb
    bl a5_ed4c
    cmp r6, #4
    mov r1, #0
    movlt r0, #1
    movlt r1, r0
    movlt r6, #4
    cmp r7, #4
    movlt r1, #1
    movlt r7, #4
    movlt r0, #2
    cmp r6, #0xfc
    movge r1, #1
    movge r6, #0xfc
    movge r0, #3
    cmp r7, #0xbc
    movge r1, #1
    movge r7, #0xbc
    movge r0, #0
    cmp r1, #0
    add r1, r10, sb, lsl #2
    ldr ip, [r1, #0x160]
    ldr r2, =0x2aaaaaab
    subne r6, r6, #4
    smull r3, r1, r2, ip
    add r1, r1, ip, lsr #31
    mov r2, r1, lsr #0x1f
    rsb r1, r2, r1, lsl #31
    add r3, r2, r1, ror #31
    movne r1, #0x200
    subne r7, r7, #4
    bne _L209f708
    ldr r1, =data_020de04c
    mov r2, #0x64
    mla r1, r0, r2, r1
    ldr r2, =data_020ddcb8
    ldr ip, =data_020ddcb8
    ldr r2, [r2, r0, lsl #3]
    add ip, ip, r0, lsl #3
    add r6, r6, r2
    ldr r2, [ip, #4]
    ldr r1, [r1, #0x10]
    add r7, r7, r2
_L209f708:
    ldr r2, =g_entTick
    ldrb r2, [r2, #0x14]
    cmp r2, #0
    ldreq r2, =g_entTick
    ldreqb r2, [r2, #0x11]
    cmpeq r2, #0
    bne _L209f7f0
    mov r2, #0x64
    mul r2, r0, r2
    mov r0, r3, lsl #1
    ldr r3, =data_020de04c
    add ip, r3, r2
    ldr r3, [r3, r2]
    mov r2, #0x14
    mla r2, r0, r2, ip
    add r0, r6, r3
    mov lr, r0, lsl #0x17
    ldr r3, [ip, #8]
    ldr r0, [ip, #0xc]
    ldr ip, [ip, #4]
    orr r3, r3, #0x7400
    add ip, r7, ip
    and ip, ip, #0xff
    orr r0, r0, ip
    orr r0, r0, lr, lsr #7
    orr r0, r1, r0
    str r0, [r11]
    ldr ip, [r2, #0x18]
    strh r3, [r11, #4]
    ldr r0, [r2, #0x1c]
    add ip, r7, ip
    orr r11, r0, #0x7400
    ldr r0, [r2, #0x14]
    ldr r3, [r2, #0x20]
    add r0, r6, r0
    and ip, ip, #0xff
    ldr r1, [r2, #0x24]
    mov r0, r0, lsl #0x17
    orr r3, r3, ip
    orr r0, r3, r0, lsr #7
    orr r0, r1, r0
    str r0, [r4]
    ldr r0, [r2, #0x30]
    strh r11, [r4, #4]
    orr r3, r0, #0x7400
    ldr r4, [r2, #0x28]
    ldr r1, [r2, #0x34]
    ldr r0, [r2, #0x38]
    ldr r2, [r2, #0x2c]
    add r4, r6, r4
    add r2, r7, r2
    and r2, r2, #0xff
    mov r4, r4, lsl #0x17
    orr r1, r1, r2
    orr r1, r1, r4, lsr #7
    orr r0, r0, r1
    str r0, [r5]
    strh r3, [r5, #4]
_L209f7f0:
    add r1, r10, sb, lsl #2
    ldr r0, [r1, #0x160]
    add r0, r0, #1
    str r0, [r1, #0x160]
    cmp r0, #0x18
    ldrge r0, [sp]
    strge r0, [r1, #0x160]
_L209f80c:
    add sb, sb, #1
    cmp sb, #4
    blt _L209f5e0
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0209f834 12Cls_0211c6e07runEnts
asm void Cls_0211c6e0::runEnts(s32 layer)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r4, r0
    ldr r0, [r4, #0x170]
    mov r5, r1
    cmp r0, #2
    bne _L209f988
    bl GetGlobalContext
    bl _ZN11GameContext11getLanguageEv
    mov r1, r0
    mov r0, r4
    bl sizeValid
    ldr r1, [r4, #0x178]
    mov r7, #0
    cmp r1, #0
    blt _L209fa18
    ldr r2, =data_020ddecc
    mov r1, #0xc0
    mla sb, r0, r1, r2
    ldr r0, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    mov r11, r7
    add r8, r0, r5, lsl #10
    ldr r0, =0xfffff59a
    mvn r1, #0
_L209f890:
    mov r2, #0x14
    mla r10, r7, r2, r4
    ldr r3, [r10, #0x178]
    mov r2, #0xc
    mla r2, r3, r2, sb
    ldr ip, [r10, #0x180]
    ldr r5, [r2, #8]
    mov r3, ip, asr #0xb
    add r3, ip, r3, lsr #20
    mov r3, r3, asr #0xc
    add r3, r3, #0x20
    and r3, r3, #0xff
    ldr r2, [r2, #4]
    orr lr, r5, r3
    add r2, r2, #0x180
    ldr r5, [r10, #0x17c]
    orr r3, r2, #0x400
    mov r2, r5, asr #0xb
    add r2, r5, r2, lsr #20
    mov r2, r2, asr #0xc
    mov r2, r2, lsl #0x17
    orr r2, lr, r2, lsr #7
    add r6, r8, r7, lsl #3
    str r2, [r8, r7, lsl #3]
    strh r3, [r6, #4]
    ldr r2, [r10, #0x188]
    cmp r2, #0
    subgt r2, r2, #1
    strgt r2, [r10, #0x188]
    bgt _L209f96c
    ldr r2, [r10, #0x184]
    add r3, ip, r2
    str r3, [r10, #0x180]
    ldr r2, [r10, #0x184]
    cmp r3, #0
    add r2, r2, #0x9a
    add r2, r2, #0x100
    str r2, [r10, #0x184]
    ble _L209f96c
    rsb r2, r3, #0
    str r2, [r10, #0x180]
    ldr r3, [r10, #0x184]
    umull r2, r5, r3, r0
    adds r2, r2, #0x800
    mov r6, r2, lsr #0xc
    mla r5, r3, r1, r5
    mov r2, r3, asr #0x1f
    mla r5, r2, r0, r5
    adc r2, r5, #0
    orrs r6, r6, r2, lsl #20
    str r6, [r10, #0x184]
    rsbmi r6, r6, #0
    cmp r6, #0x1000
    strlt r11, [r10, #0x180]
    strlt r11, [r10, #0x184]
_L209f96c:
    add r7, r7, #1
    mov r2, #0x14
    mla r2, r7, r2, r4
    ldr r2, [r2, #0x178]
    cmp r2, #0
    bge _L209f890
    b _L209fa18
_L209f988:
    cmp r0, #3
    bne _L209fa18
    ldr r7, [r4, #0x174]
    ldr r3, =0x88888889
    add r0, r7, #1
    smull r1, r8, r3, r7
    mov r1, #0x5600
    smull r2, r6, r3, r0
    ldr r2, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    add r8, r7, r8
    mov r3, r7, lsr #0x1f
    ldr r7, =data_020ddc8c
    add r8, r3, r8, asr #3
    ldr r7, [r7, r8, lsl #2]
    add r6, r0, r6
    mov r3, r0, lsr #0x1f
    add r8, r7, #0x94
    add r6, r3, r6, asr #4
    mov r7, #0x1e
    smull r3, r6, r7, r6
    ldr r6, =0x40e00094
    add r7, r2, r5, lsl #10
    str r6, [r7, #0x80]
    ldr r2, =0x80df4000
    and r5, r8, #0xff
    strh r1, [r7, #0x84]
    orr r2, r5, r2
    str r2, [r7, #0x88]
    add r5, r1, #4
    ldr r2, =0x40df40b3
    strh r5, [r7, #0x8c]
    str r2, [r7, #0x90]
    add r1, r1, #0xc
    strh r1, [r7, #0x94]
    sub r6, r0, r3
    str r6, [r4, #0x174]
_L209fa18:
    bl GetGlobalContext
    mov r1, #0x36
    bl _ZN11GameContext7getDataEj
    mov r4, #1
    mov r2, r4
    mov r1, #0x10
    bl a5_2029c60
    bl GetGlobalContext
    mov r1, #0x5f
    bl _ZN11GameContext7getDataEj
    mov r2, r4
    mov r1, #0x15
    bl a5_2029c60
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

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
extern "C" int func_0209fcc4(const void* self)
{
    int width = *(const unsigned char*)((const char*)self + 12) << 6;
    return width / 8;
}

// rom: 0x0209fcdc _Z7repByteii
// Replicate a pixel value across a word: 4bpp surfaces spread the nibble first.
u32 repByte(s32 g, s32 v)
{
    if (*(u8*)(g + 12) == 4) {
        v = v | (v << 4);
        v = v | (v << 8);
        v = v | (v << 16);
    } else {
        v = v | (v << 8);
        v = v | (v << 16);
    }
    return v;
}

// Stencil `val` into `count` pixels at `dst`, starting at pixel `n` of an 8-pixel group.
extern "C" void _Z10blitPixelsPviiji(void* dst, s32 x, s32 y, s32 w, s32 h, u32 val, s32 bpp)
{
    if (w == 8 && h == 8) {
        func_02015b10(val, dst, bpp << 3);
        return;
    }
    if (bpp == 4) {
        u32 l = x * 4;
        u32 r = 32 - (l + w * 4);
        u32 m = ~0u >> l << (r + x * 4) >> r;
        u32 v = val & m;
        m = ~m;
        u32* p = (u32*)dst + y;
        u32* end = p + h;
        while (p < end) { *p = (*p & m) | v; p++; }
    } else {
        u32 m0, m1;
        x *= 8;
        w = 64 - (x + w * 8);
        u32 l = x, r = w;
        m0 = ~0u >> l;
        if (r >= 32) { u32 t = r - 32; m0 = m0 << (l + t) >> t; } else m0 <<= l;
        m1 = ~0u << r;
        if (l >= 32) { u32 t = l - 32; m1 = m1 >> (t + r) << t; } else m1 >>= r;
        u32 v0 = val & m0;
        u32 v1 = val & m1;
        u32* p = (u32*)((u8*)dst + y * 8);
        u32* end = (u32*)((u8*)p + h * 8);
        m0 = ~m0; m1 = ~m1;
        for (; p < end; p += 2) { p[0] = (p[0] & m0) | v0; p[1] = (p[1] & m1) | v1; }
    }
}

// ============================================================================
// Cls_0211ed28 -- the font / tile blitter
// ============================================================================

// rom: 0x0209fe2c 12Cls_0211ed288blitRect
// Stencil the rect (x0,y0)-(x1,y1) of tile row `src` into the surface, 8 pixels at a time.
// The first argument is the tile surface (`Gfx`), so this is spelled as a free function under the
// member's mangled name (the class declaration in the header carries a different arity).
extern "C" void _ZN12Cls_0211ed288blitRectEPiP4Vec3iiii(Gfx* g, s32 v, s32 x, s32 y, s32 w, s32 h)
{
    s32 tx;
    s32 y1;
    s32 hh;
    u32 val;
    s32 ty;
    s32 tx1;
    s32 ty1;
    s32 pitch;
    u8 bpp;
    u8* row;
    s32 rowStep;
    s32 oy;
    s32 e;
    s32 x1;
    u8* p;
    s32 tx0;
    s32 ox;
    s32 ww;
    x1 = x + w;
    y1 = y + h;
    val = repByte((s32)g, v);
    ty = y & ~7;
    tx0 = x & ~7;
    tx1 = (x1 + 7) & ~7;
    ty1 = (y1 + 7) & ~7;
    pitch = func_0209fcc4(g);
    rowStep = g->stride * pitch;
    bpp = *(u8*)&g->pad;
    row = (u8*)g->base + pitch * ((ty / 8) * g->stride + tx0 / 8);
    for (; ty < ty1; ty += 8) {
        oy = ty < y ? y - ty : 0;
        e = y1 - ty;
        if (e > 8)
            e = 8;
        hh = e - oy;
        p = row;
        for (tx = tx0; tx < tx1; tx += 8) {
            ox = tx < x ? x - tx : 0;
            ww = x1 - tx;
            if (ww > 8)
                ww = 8;
            _Z10blitPixelsPviiji(p, ox, oy, ww - ox, hh, val, bpp);
            p += pitch;
        }
        row += rowStep;
    }
}

// Clears the whole surface to the replicated pixel value `v`.  The symbol is the member name dsd
// carved, but the routine works on the Gfx it is handed with the value in the second argument.
extern "C" void _ZN12Cls_0211ed287fillSrcEv(Gfx* g, s32 v)
{
    u32 val = repByte((s32)g, v);
    func_02015b10(val, g->base, g->rows * g->lines * func_0209fcc4(g));
}

// The bit reader 0x0209ffec works on is a three-field state the callers keep on their own
// stack, not a member of the class.
// rom: 0x0209ffec a5_bits
struct A5Bits { u8* p; s8 left; u8 cur; };

u32 a5_bits(void* sp, s32 want)
{
    A5Bits* st = (A5Bits*)sp;
    s32 left = st->left;
    u32 cur = st->cur;
    u32 v;
    if (left < want) {
        s32 rest = want - left;
        st->cur = *st->p++;
        st->left = 8;
        v = a5_bits(st, rest) | (cur << rest);
    } else {
        st->left = left - want;
        v = cur >> (left - want);
    }
    return v & (0xff >> (8 - want));
}

asm void Cls_0211ed28::blit4()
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
// Translate a pixel rect into a pointer into the tile surface, or 0 when it does not fit.
void* a5_addr(s32* outX, s32* outY, Gfx* g, s32 x, s32 y, s32 w, s32 h)
{
    s32 pitch = func_0209fcc4(g);
    u8 cw = w;
    u8 ch = h;
    s32 rows = g->rows;
    s32 lines = g->lines;
    s32 base = g->base;
    s32 tx0, ty0, nx, ny;
    u32 tx1, ty1;
    if (cw == 0) return 0;
    if (x + cw < 0 || y + ch < 0) return 0;
    tx0 = x <= 0 ? 0 : (u32)x >> 3;
    ty0 = y <= 0 ? 0 : (u32)y >> 3;
    tx1 = (u32)(x + cw + 7) >> 3;
    if (rows <= tx1) tx1 = rows;
    ty1 = (u32)(y + ch + 7) >> 3;
    if (lines <= ty1) ty1 = lines;
    ny = ty1 - ty0;
    nx = tx1 - tx0;
    if (nx < 0 || ny < 0) return 0;
    s32 off = pitch * (g->stride * ty0 + tx0);
    if (x >= 0) x &= 7;
    *outX = x;
    if (y >= 0) y &= 7;
    *outY = y;
    return (void*)(base + off);
}

asm void Cls_0211ed28::blit(s32* a, s32 b, s32 c, s32* d, s32 e, s32 f, s32 g)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x30
    ldr r4, [sp, #0x5c]
    str r1, [sp]
    mov r5, r0
    mov r10, r2
    mov sb, r3
    bl func_0209fcc4
    ldr r1, [sp]
    ldr r3, [r4]
    ldr r2, [r1]
    ldrb r1, [r3, #1]
    ldr r2, [r2, #8]
    mov r8, r0
    cmp r1, #0
    addeq sp, sp, #0x30
    ldmib r5, {r11, ip}
    ldr lr, [r5]
    ldrb r0, [r2, #1]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r7, r10, r1
    addmi sp, sp, #0x30
    ldmmifd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r2, sb, r0
    addmi sp, sp, #0x30
    ldmmifd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r3, #0
    cmp r10, #0
    movgt r3, r10, lsr #3
    mov r6, #0
    cmp sb, #0
    add r7, r7, #7
    movgt r6, sb, lsr #3
    cmp r11, r7, lsr #3
    mov r7, r7, lsr #3
    add r2, r2, #7
    movls r7, r11
    mov r11, r2, lsr #3
    cmp ip, r2, lsr #3
    movls r11, ip
    subs r2, r7, r3
    addmi sp, sp, #0x30
    sub ip, r11, r6
    ldmmifd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp ip, #0
    addlt sp, sp, #0x30
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r7, [r5, #0x10]
    cmp r10, #0
    mla r6, r7, r6, r3
    sub r3, r7, r2
    mul r11, r8, r3
    mla r7, r8, r6, lr
    ldr r6, [r4, #4]
    ldr r3, [sp, #0x58]
    andge r10, r10, #7
    sub r4, r3, #1
    ldr r3, [sp]
    str r6, [sp, #0xc]
    str r4, [sp, #0x2c]
    cmp sb, #0
    ldr r3, [r3]
    str r1, [sp, #0x18]
    str r0, [sp, #0x1c]
    ldr r0, [r3, #8]
    andge sb, sb, #7
    sub r1, sb, ip, lsl #3
    ldrb r0, [r0, #6]
    ldrb r4, [r5, #0xc]
    str r1, [sp, #4]
    str r0, [sp, #0x24]
    str r4, [sp, #0x28]
    cmp sb, r1
    ldr r1, [r3, #8]
    sub r6, r10, r2, lsl #3
    ldrb r1, [r1]
    smulbb r0, r0, r1
    str r0, [sp, #0x20]
    addle sp, sp, #0x30
    ldmlefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r4, sp, #8
_L20a04bc:
    mov r5, r10
    str sb, [sp, #0x14]
    cmp r10, r6
    ble _L20a04ec
_L20a04cc:
    mov r0, r4
    str r7, [sp, #8]
    str r5, [sp, #0x10]
    bl Cls_0211ed28_blit4
    sub r5, r5, #8
    cmp r5, r6
    add r7, r7, r8
    bgt _L20a04cc
_L20a04ec:
    ldr r0, [sp, #4]
    sub sb, sb, #8
    cmp sb, r0
    add r7, r7, r11
    bgt _L20a04bc
    add sp, sp, #0x30
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020a0508 fill
void Cls_0211ed28::fill(s32 row, s32 n, s32 color, s32)
{
    u32 val = repByte((s32)&gfx, color);
    s32 dst = gfx.base + row * gfx.rows * func_0209fcc4(&gfx);
    s32 size = gfx.rows * n * func_0209fcc4(&gfx);
    func_02015b10(val, dst, size);
}

// rom: 0x020a0564 func_020a0564
extern "C" void func_020a0564(void* self, unsigned int value)
{ *(unsigned char*)((char*)self + 53) = value; }

// rom: 0x020a056c func_020a056c
extern "C" void func_020a056c(void* self, unsigned int value)
{ *(unsigned char*)((char*)self + 52) = value; }

void Cls_0211ed28::alloc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    a5_20c5f1c((s32)&gfx, a, (u32)f >> 3, (u32)g >> 3, 4);
    m28 = _ZN11GameContext7getFontEv(GetGlobalContext());
    m24 = &gfx;
    m2c = 1;
    m30 = 1;
    func_020c6008(b, (u32)f >> 3, (u32)g >> 3, (u32)d >> 3, (u32)e >> 3, 0x20, c & 0x3ff, 0);
    m08 = b;
    x04 = 0;
    x06 = 0;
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
void Cls_0211ed28::vf00(Vec3* v, s32 flags)
{
 s32 x = *(volatile s32*)&v->x;
 s32 y = *(volatile s32*)&v->y;
 s32 z = *(volatile s32*)&v->z;
 Vec3 pos;
 *(volatile s32*)&pos.x = x;
 *(volatile s32*)&pos.y = y;
 *(volatile s32*)&pos.z = z;
 if ((*(u8**)((u8*)this + 0x38))[0xd8] & 0x80) {
  a5_palSet(*(u8**)((u8*)this + 0x38), (*(u8**)((u8*)this + 0x38))[0xd8] & 0x3f);
  (*(u8**)((u8*)this + 0x38))[0xd8] = 0;
 }
 s32 n = ((s32 (*)(void*, s32))_ZN6Cursor4peekEPi)(&pos, 0);
 void* font = _ZN11GameContext7getFontEv(GetGlobalContext());
 m20 = (void*)&a5_020de464;
((u32*)g_0217D350)[1] = (*(u8**)((u8*)this + 0x38))[0x2b];
 s32 w = a5_20c5e00((s32)&gfx, (s32)font, x04, x06 + *(s8*)((u8*)this + 0x35), 1, (u16)n);
 *(u8*)((u8*)this + 0x36) = 1;
 x04 = x04 + (s16)w;
 u8* host = *(u8**)((u8*)this + 0x38);
 if (host[0x25] == 2) {
  host[0xdc] = 0x78;
  (*(u8**)((u8*)this + 0x38))[0xac] = 0x5e;
  (*(u8**)((u8*)this + 0x38))[0xad] = 0x73;
 } else if (n != 0x120 && host[0xd] != 0 && ((s8*)host)[0xde] == 0) {
  host[0xde] = 4;
a5_sound(((u32*)(void*)data_020de480)[(*(u8**)((u8*)this + 0x38))[0xd]]);
 }
 (*(u8**)((u8*)this + 0x38))[0xd9] = 1;
}

void Cls_0211ed28::vf01()
{
    u8* host = *(u8**)((u8*)this + 0x38);
    if (host[0x25] != 2)
        host[0xd2] = 2;
    else
        host[0xdf] = 3;
    host = *(u8**)((u8*)this + 0x38);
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
    host = *(u8**)((u8*)this + 0x38);
    host[0xdf] = (host[0xdf] ^ 1) | 2;
    (*(u8**)((u8*)this + 0x38))[0xd9] = 0;
    host = *(u8**)((u8*)this + 0x38);
    if (host[0xe7] != 0)
        host[0xd2] = 1;
}

// rom: 0x020a0814 Cls_0211ed28_vf02
extern "C" void Cls_0211ed28_vf02(void* self, u32 v)
{
    if (v == 0xff)
        (*(u8**)((u8*)self + 0x38))[0xd6] = 1;
    else
        (*(u8**)((u8*)self + 0x38))[0xdd] = v;
}

// rom: 0x020a082c func_020a082c
extern "C" void func_020a082c(void* self, unsigned int first, unsigned int second)
{ *(unsigned short*)((char*)self + 4) = first; *(unsigned short*)((char*)self + 6) = second; }

// rom: 0x020a0838 Cls_0211ed28_vf03
extern "C" void Cls_0211ed28_vf03(void* self, unsigned value)
{
    (*(u8**)((u8*)self + 0x38))[0xdc] = (u8)value;
}

extern "C" u8 g_0217D350[];      // font host state: [0] mode, [8] dirty
extern "C" u32 data_0217d350[];  // the same words, cleared as a block
extern "C" u32 g_0217D358[];

void Cls_0211ed28::vf04()
{
    (*(u8**)((u8*)this + 0x38))[0xd6] = 1;
    u8* host = *(u8**)((u8*)this + 0x38);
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

void Cls_0211ed28::vf06()
{
    if (g_0217D350[0] == 1)
        return;
    func_02015b10(0, data_0217d350, 4);
    func_02015b10(0, g_0217D358, 0x14);
    g_0217D350[8] = g_0217D350[0] = 1;
}

// rom: 0x020a08f0 Cls_0211ed28::vf07
void Cls_0211ed28::vf07(s32 v)
{
    switch (v) {
    case 0: case 1: case 2: case 3:
        // The ROM host pointer is at +0x38; use its measured byte layout.
        (*(u8**)((u8*)this + 0x38))[13] = (u8)v;
    }
}

// rom: 0x020a0918 a5_expand
// Splice the (8 - skip) leading 4-bit nibbles of each source 32-bit row into the low half of
// the 32-byte destination block, then the same again offset by 32 bytes when `skip` is non-zero.
asm void a5_expand(u32 skip, s32 skipY, const u8* src, u8* dst, s32 pitch)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    rsb r7, r0, #8
    and r6, r7, #0xff
    mov lr, #0
_L20a0928:
    cmp r6, #0
    mov r5, r0
    mov r4, #0
    cmphi r6, #0
    bls _L20a0988
    add ip, r2, lr, lsl #2
    add r1, r3, lr, lsl #2
_L20a0944:
    ldrb r8, [ip, r4, lsr #1]
    tst r4, #1
    ldrb sb, [r1, r5, lsr #1]
    movne r8, r8, asr #4
    ands r10, r8, #0xf
    beq _L20a0978
    tst r5, #1
    andne r8, sb, #0xf
    orrne r8, r8, r10, lsl #4
    andeq r8, sb, #0xf0
    orreq r8, r8, r10
    and r8, r8, #0xff
    strb r8, [r1, r5, lsr #1]
_L20a0978:
    add r4, r4, #1
    cmp r4, r6
    add r5, r5, #1
    blo _L20a0944
_L20a0988:
    add lr, lr, #1
    cmp lr, #8
    blo _L20a0928
    cmp r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    add r5, r3, #0x20
    and r0, r7, #0xff
    mov r6, #0
_L20a09a8:
    cmp r0, #8
    mov r7, r0
    mov r8, #0
    cmplo r0, #8
    bhs _L20a0a08
    add r4, r2, r6, lsl #2
    add r3, r5, r6, lsl #2
_L20a09c4:
    ldrb r1, [r4, r7, lsr #1]
    tst r7, #1
    ldrb sb, [r3, r8, lsr #1]
    movne r1, r1, asr #4
    ands r10, r1, #0xf
    beq _L20a09f8
    tst r8, #1
    andne r1, sb, #0xf
    orrne r1, r1, r10, lsl #4
    andeq r1, sb, #0xf0
    orreq r1, r1, r10
    and r1, r1, #0xff
    strb r1, [r3, r8, lsr #1]
_L20a09f8:
    add r7, r7, #1
    cmp r7, #8
    add r8, r8, #1
    blo _L20a09c4
_L20a0a08:
    add r6, r6, #1
    cmp r6, #8
    blo _L20a09a8
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x020a0a18 blitPattern
// Four 8x8 quadrants: (dx,dy),(dx,dy+8) -> +0x00/+0x40, then the same pair -> +0x20/+0x60.
extern "C" void _Z9a5_expandiii(s32, s32, s32, s32, s32);
extern "C" void blitPattern(s32 dst, Gfx* g, s32 x, s32 y)
{
    s32 ox, oy;
    u8* a;
    a = (u8*)a5_addr(&ox, &oy, g, x, y, 8, 16);
    if (a) a5_expand(ox, oy, (const u8*)dst, a, 0x20);
    a = (u8*)a5_addr(&ox, &oy, g, x + 8, y, 8, 16);
    if (a) a5_expand(ox, oy, (const u8*)(dst + 0x40), a, 0x20);
    a = (u8*)a5_addr(&ox, &oy, g, x, y + 8, 8, 16);
    if (a) a5_expand(ox, oy, (const u8*)(dst + 0x20), a, 0x20);
    a = (u8*)a5_addr(&ox, &oy, g, x + 8, y + 8, 8, 16);
    if (a) a5_expand(ox, oy, (const u8*)(dst + 0x60), a, 0x20);
}

// rom: 0x020a0b64 Cls_0211ed28::vf08
void Cls_0211ed28::vf08(s32 idx)
{
    A5Codes31 codes = data_020de58c;
    u16 c = codes.v[idx];
    if (idx == 0x1c) {
        a5_winHide(*(u8**)((u8*)this + 0x38), 0);
        return;
    }
    u16 code = ((c & 0xc0) << 6) | 0x400 | (c & 0x3f);
    u8* host = *(u8**)((u8*)this + 0x38);
    host[0xd8] = host[0xd7] | 0x80;
    a5_palSet(*(u8**)((u8*)this + 0x38), (u8)(((code & 0xf000) >> 8) | 0x81));
    (*(u8**)((u8*)this + 0x38))[0xd9] = 0;
    u8 setting = a5_0212c7c8[0x8e];
    s32 alt = 1;
    if (setting != 1 && setting != 4) alt = 0;
    u8* data;
    if (alt)
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x286);
    else
        data = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x1be);
    blitPattern((s32)(data + ((u32)(code << 24) >> 17)), &gfx, x04, x06 + *(s8*)((u8*)this + 0x35));
    x04 += 0x10;
}

// rom: 0x020a0c90 Cls_0211ed28::vf09
void Cls_0211ed28::vf09(s32 idx)
{
    A5Codes14 codes = data_020de570;
    u16 c = codes.v[idx];
    u16 code = ((c & 0xc0) << 6) | 0x400 | (c & 0x3f);
    u8* host = *(u8**)((u8*)this + 0x38);
    host[0xd8] = host[0xd7] | 0x80;
    a5_palSet(*(u8**)((u8*)this + 0x38), (u8)(((code & 0xf000) >> 8) | 0x81));
    (*(u8**)((u8*)this + 0x38))[0xd9] = 0;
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
    blitPattern((s32)(data + ((u32)(code << 24) >> 17)), &gfx, x04, x06 + *(s8*)((u8*)this + 0x35));
    x04 += 0x10;
}
