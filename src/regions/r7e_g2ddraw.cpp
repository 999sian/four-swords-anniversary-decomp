// Band 0x020C5BEC-0x020C8DCC -- R7E's slice of the NitroSystem G2D block: the CharCanvas
// init/draw path, the NFTR font unpacker, the bit-stream reader and the encoding getChars.
#define EXTERN_C_DECL extern "C"

#include "r7e_g2ddraw.h"
#include "r7d_g2dfont.h"

extern "C" void data_020df144(...);

extern "C" void func_020c5180(...);
extern "C" void data_020df138(...);

extern "C" void func_020c5284(...);
extern "C" void func_020c5dd8(...);

// 0x020c6f2c  NNSi_G2dFontGetCharUTF16
u16 r7e_getchar_utf16(u8 **cur) {
    u16 c = *(u16 *)*cur;
    *cur += 2;
    return c;
}

// 0x020c7004  NNSi_G2dFontGetCharCP1252
u16 r7e_getchar_cp1252(u8 **cur) {
    u16 c = **cur;
    *cur += 1;
    return c;
}

// 0x020c6fb0  NNSi_G2dFontGetCharShiftJIS
u16 r7e_getchar_sjis(u8 **cur) {
    u8 c = **cur;
    u16 r;
    if (c >= 0x81) {
        if (c < 0xa0) goto two;
    }
    if (c < 0xe0) goto one;
two:
    r = (u16)((c << 8) | (*cur)[1]);
    *cur += 2;
    goto out;
one:
    r = c;
    *cur += 1;
out:
    return r;
}

// 0x020c6f40  NNSi_G2dFontGetCharUTF8
u16 r7e_getchar_utf8(u8 **cur) {
    u8 *p = *cur;
    u8 c = p[0];
    u16 r;
    if (!(c & 0x80)) {
        r = c;
        *cur = p + 1;
    } else if ((c & 0xe0) == 0xc0) {
        r = (u16)(((c & 0x1f) << 6) | (p[1] & 0x3f));
        *cur = p + 2;
    } else {
        r = (u16)(((c & 0x1f) << 12) | ((p[1] & 0x3f) << 6) | (p[2] & 0x3f));
        *cur = p + 3;
    }
    return r;
}

// --- CharCanvas glyph dispatch, rectangle clear and init family (0x020c5bec..0x020c5fcc) ---
// Layout pinned by NNSi_G2dCharCanvasInit's stores: word at +0 and +4 (one `stm`), word at
// +8, BYTE at +0xc, word at +0x10, pointer at +0x14 (the glyph-function table -- 0x020c5e00
// does `ldr r0,[canvas,#0x14]; ldr r4,[r0]; blx r4`).
typedef struct R7eCharCanvas {
    u32  vram;   // 0x00
    u32  width;   // 0x04
    u32  height;  // 0x08
    u8   format;  // 0x0c
    u8   pad[3];  // 0x0d
    u32  size;    // 0x10
    void *funcs;  // 0x14
} R7eCharCanvas;

// Glyph-draw-function tables named by the three InitFor* wrappers (0x020df120/0x020df12c/0x020df138).
extern void *r7e_glyphFnOBJ2DRect[];
extern void *r7e_glyphFnBG[];
extern void *r7e_glyphFnOBJ1D[];
// Per-size 1D-mapping table indexed [log2(height)][log2(width)]*2 (0x020df144).
extern u8 r7e_objSizeMap[];

extern u16 NNS_G2dFontGetGlyphIndex(NNSG2dFont *font, u32 code);
extern const NNSG2dCharWidths *NNS_G2dFontGetCharWidthsFromIndex(NNSG2dFont *font, u16 index);
extern s32 NNSi_G2dCharCanvasCalcTileOffset(s32 x, s32 y, s32 width, s32 height,
                                         u32 widthShift, u32 heightShift);
extern void NNSi_G2dCharCanvasClearRect(void *dst, s32 x, s32 y, s32 width,
                                      s32 height, u32 color, s32 bpp);

// rom: 0x020c5bec r7e_cc_clear_rect_obj1d
asm void r7e_cc_clear_rect_obj1d(R7eCharCanvas *cc, u32 color, s32 x, s32 y, s32 w, s32 h)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x48
    ldrb r4, [r0, #0xc]
    mov r10, r2
    mov r11, r1
    str r4, [sp, #0x10]
    ldr r1, [sp, #0x10]
    ldr r4, [sp, #0x70]
    cmp r1, #4
    add r1, r10, r4
    str r1, [sp, #0x3c]
    ldr r2, [sp, #0x74]
    mov r1, r3
    add r1, r1, r2
    bic r2, r10, #7
    str r1, [sp, #0x38]
    str r3, [sp, #0xc]
    str r2, [sp, #0x28]
    ldr r2, [sp, #0xc]
    orreq r1, r11, r11, lsl #4
    bic r2, r2, #7
    str r2, [sp, #0x40]
    ldr r2, [sp, #0x10]
    orreq r1, r1, r1, lsl #8
    mov r5, r2, lsl #6
    ldr r2, [sp, #0x38]
    mov r3, r5, asr #2
    add r6, r2, #7
    ldr r2, [sp, #0x28]
    add r3, r5, r3, lsr #29
    mov r4, r2, asr #2
    ldr r2, [sp, #0x40]
    orrne r1, r11, r11, lsl #8
    mov r5, r2, asr #2
    bic r2, r6, #7
    str r2, [sp, #0x34]
    mov r2, r3, asr #3
    str r2, [sp, #0x14]
    ldr r2, [sp, #0x28]
    orr r11, r1, r1, lsl #16
    add r2, r2, r4, lsr #29
    mov r2, r2, asr #3
    str r2, [sp, #0x2c]
    ldr r2, [sp, #0x40]
    ldr r3, [sp, #0x40]
    add r2, r2, r5, lsr #29
    mov r8, r2, asr #3
    ldr r2, [sp, #0x34]
    ldr r1, [r0, #0x10]
    cmp r3, r2
    ldr r2, [sp, #0x3c]
    add r2, r2, #7
    bic r7, r2, #7
    ldr r2, [r0, #4]
    str r2, [sp, #0x18]
    ldr r2, [r0, #8]
    ldr r0, [r0]
    str r2, [sp, #0x1c]
    str r0, [sp, #0x30]
    mov r0, r1, lsl #0x18
    mov r0, r0, lsr #0x18
    str r0, [sp, #0x20]
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x18
    str r0, [sp, #0x24]
    addge sp, sp, #0x48
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5cf8:
    ldr r1, [sp, #0x40]
    ldr r0, [sp, #0xc]
    ldr r6, [sp, #0x2c]
    cmp r1, r0
    movlt r1, r0
    ldrlt r0, [sp, #0x40]
    sublt sb, r1, r0
    ldr r1, [sp, #0x38]
    ldr r0, [sp, #0x40]
    movge sb, #0
    sub r0, r1, r0
    cmp r0, #8
    movgt r0, #8
    sub r5, r0, sb
    ldr r0, [sp, #0x28]
    cmp r0, r7
    mov r4, r0
    bge _L20c5db4
_L20c5d40:
    ldr r0, [sp, #0x20]
    ldr r2, [sp, #0x18]
    str r0, [sp]
    ldr r0, [sp, #0x24]
    ldr r3, [sp, #0x1c]
    str r0, [sp, #4]
    mov r0, r6
    mov r1, r8
    bl func_020c5180
    ldr r2, [sp, #0x3c]
    sub r1, r10, r4
    cmp r4, r10
    sub r2, r2, r4
    movge r1, #0
    cmp r2, #8
    movgt r2, #8
    stmia sp, {r5, r11}
    sub r3, r2, r1
    ldr r2, [sp, #0x10]
    ldr ip, [sp, #0x14]
    str r2, [sp, #8]
    ldr r2, [sp, #0x30]
    mla r0, ip, r0, r2
    mov r2, sb
    bl func_020c5284
    add r4, r4, #8
    add r6, r6, #1
    cmp r4, r7
    blt _L20c5d40
_L20c5db4:
    ldr r0, [sp, #0x40]
    add r8, r8, #1
    add r1, r0, #8
    ldr r0, [sp, #0x34]
    str r1, [sp, #0x40]
    cmp r1, r0
    blt _L20c5cf8
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// 0x020c5dd8  NNSi_G2dCharCanvasInit
void r7e_cc_init(R7eCharCanvas *cc, u32 vram, u32 w, u32 h, u32 fmt, void *funcs, u32 size) {
    cc->height = h;
    cc->format = (u8)fmt;
    cc->vram = vram;
    cc->width = w;
    cc->funcs = funcs;
    cc->size = size;
}

// 0x020c5f1c  NNS_G2dCharCanvasInitForBG
void r7e_cc_init_bg(R7eCharCanvas *cc, u32 w, u32 h, u32 fmt, u32 mode) {
    r7e_cc_init(cc, w, h, fmt, mode, (void *)r7e_glyphFnBG, h);
}

// rom: 0x020c5f48 r7e_cc_init_obj1d
asm void r7e_cc_init_obj1d(R7eCharCanvas *cc, u32 vram, s32 width, s32 height, u32 bpp)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x10
    cmp r2, #8
    movlt r4, r2
    movge r6, #3
    clzlt r4, r4
    rsblt r6, r4, #0x1f
    cmp r3, #8
    movlt r4, r3
    movge r5, #3
    clzlt r4, r4
    rsblt r5, r4, #0x1f
    ldr r4, =data_020df144
    ldr lr, [sp, #0x20]
    add r5, r4, r5, lsl #3
    add r4, r5, r6, lsl #1
    ldrb r4, [r4, #1]
    ldr ip, [sp, #0xc]
    ldrb r5, [r5, r6, lsl #1]
    bic r6, ip, #0xff
    ldr ip, =data_020df138
    str lr, [sp]
    orr r5, r6, r5
    bic lr, r5, #0xff00
    mov r4, r4, lsl #0x18
    str ip, [sp, #4]
    orr r4, lr, r4, lsr #16
    str r4, [sp, #8]
    bl func_020c5dd8
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, pc}
}

// 0x020c5fcc  NNS_G2dCharCanvasInitForOBJ2DRect
void r7e_cc_init_obj2d(R7eCharCanvas *cc, u32 w, u32 h, u32 fmt, u32 bpp) {
    r7e_cc_init(cc, w, h, fmt, bpp, (void *)r7e_glyphFnOBJ2DRect, (bpp == 4) ? 0x20 : 0x10);
}


// 0x020c7018  NNS_G2dGetBGScreenSizeFromCNT
extern u16 *r7e_bgCntTbl[];
void r7e_get_bgscreen_size(u32 *w, u32 *h, s32 bg) {
    u32 cnt = *r7e_bgCntTbl[bg];
    s32 n = bg & 3;
    s32 sz = (s32)(cnt & 0xc000) >> 14;
    s32 mode;
    if (bg <= 3) mode = *(volatile u32 *)0x04000000 & 7;
    else mode = *(volatile u32 *)0x04001000 & 7;
    if ((n == 2 && (mode == 2 || mode >= 4)) || (n == 3 && mode >= 1)) {
        u32 v = 0x10 << sz;
        *w = v;
        *h = v;
        return;
    }
    *w = (sz & 1) ? 0x40 : 0x20;
    *h = (sz & 2) ? 0x40 : 0x20;
}

// rom: 0x020c5e00 r7e_cc_draw_char
asm s32 r7e_cc_draw_char(R7eCharCanvas *cc, NNSG2dFont *font, s32 x, s32 y,
                         u32 color, u16 code)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    mov r7, r1
    ldrh r1, [sp, #0x2c]
    mov r8, r0
    mov r0, r7
    mov r6, r2
    mov r5, r3
    bl NNS_G2dFontGetGlyphIndex
    ldr r1, =0xffff
    mov r4, r0
    cmp r4, r1
    ldreq r0, [r7]
    ldreqh r4, [r0, #2]
    mov r0, r7
    mov r1, r4
    bl NNS_G2dFontGetCharWidthsFromIndex
    ldr r3, [r7]
    str r0, [sp, #8]
    ldr r2, [r3, #8]
    ldrh r1, [r2, #2]
    add r2, r2, #8
    mla r1, r4, r1, r2
    str r1, [sp, #0xc]
    ldr r3, [r3, #8]
    ldrb r1, [r3, #7]
    cmp r1, #7
    addls pc, pc, r1, lsl #2
    b _L20c5edc
    b _L20c5e94
    b _L20c5ea0
    b _L20c5ea0
    b _L20c5eb4
    b _L20c5eb4
    b _L20c5ecc
    b _L20c5ecc
    b _L20c5e94
_L20c5e94:
    ldrsb r0, [r0]
    add r6, r6, r0
    b _L20c5edc
_L20c5ea0:
    ldrb r1, [r3]
    ldrsb r0, [r0]
    sub r6, r6, r1
    add r5, r5, r0
    b _L20c5edc
_L20c5eb4:
    ldrsb r2, [r0]
    ldrb r1, [r0, #1]
    ldrb r0, [r3, #1]
    add r1, r2, r1
    sub r6, r6, r1
    b _L20c5ed8
_L20c5ecc:
    ldrsb r1, [r0]
    ldrb r0, [r3, #1]
    add r0, r1, r0
_L20c5ed8:
    sub r5, r5, r0
_L20c5edc:
    ldr r0, [sp, #0x28]
    add r1, sp, #8
    str r0, [sp]
    str r1, [sp, #4]
    ldr r0, [r8, #0x14]
    mov r1, r7
    ldr r4, [r0]
    mov r0, r8
    mov r2, r6
    mov r3, r5
    blx r4
    ldr r0, [sp, #8]
    ldrsb r0, [r0, #2]
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}
