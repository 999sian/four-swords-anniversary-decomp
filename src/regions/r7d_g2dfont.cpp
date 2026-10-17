// Slice R7D: NNS_G2d font layer + CharCanvas tile arithmetic, 0x020c4dc8-0x020c5bec.
// See r7d_g2dfont.h for the layouts.
#define EXTERN_C_DECL extern "C"

#include "r7d_g2dfont.h"

struct R7DTextSize { s32 width,height; };

extern "C" void func_020c5180(...);

extern "C" s32 func_020c4f74(NNSG2dFont* font, s32 spacing, const void* text, const void** next);
extern "C" void data_020df144(...);
extern "C" void func_02015b10(...);
extern "C" void func_020c6ecc(...);
extern "C" void func_020c53b4(...);
extern "C" void func_020c5284(...);

#define GLYPH_NONE 0xFFFF

// The four-byte CMAP pair the type-2 search walks: {code, glyph index}.
struct CMapEntry {
    u16 code;
    u16 index;
};

// rom: 0x020c4dc8 NNSi_G2dFontGetGlyphIndexFromCMAP
u16 NNSi_G2dFontGetGlyphIndexFromCMAP(NNSG2dCMapInfo* map, u32 code)
{
    u16 index = GLYPH_NONE;

    switch (map->mappingType) {
    case 0:
        index = (u16)(map->numCodes + (code - map->firstCode));
        break;
    case 1:
        index = ((const u16*)((const u8*)map + 0x0c))[code - map->firstCode];
        break;
    case 2: {
        const CMapEntry* lo = (const CMapEntry*)((const u8*)map + 0x0e);
        const CMapEntry* hi = lo + (map->numCodes - 1);

        while (lo <= hi) {
            const CMapEntry* mid = lo + (hi - lo) / 2;
            u16 key = mid->code;

            if (key < code) {
                lo = mid + 1;
            } else if (code < key) {
                hi = mid - 1;
            } else {
                index = mid->index;
                break;
            }
        }
        break;
    }
    default:
        break;
    }
    return index;
}

// rom: 0x020c4e90 NNS_G2dFontInitAuto
void NNS_G2dFontInitAuto(NNSG2dFont* font, const void* src)
{
    NNSi_G2dFontUnpack(src, font);
    font->nextChar = g_NNS_G2dFontCharSplitters[font->info->encoding];
}

// rom: 0x020c4ec0 NNS_G2dFontInitUTF16
void NNS_G2dFontInitUTF16(NNSG2dFont* font, const void* src)
{
    NNSi_G2dFontUnpack(src, font);
    font->nextChar = (u32 (*)(const void**))0x020c6f2c;
}

// rom: 0x020c4ee4 NNS_G2dFontGetGlyphIndex
u16 NNS_G2dFontGetGlyphIndex(NNSG2dFont* font, u32 code)
{
    NNSG2dCMapInfo* map = (NNSG2dCMapInfo*)font->info->map;

    while (map != 0) {
        if (map->firstCode <= code && code <= map->lastCode) {
            return NNSi_G2dFontGetGlyphIndexFromCMAP(map, code);
        }
        map = map->next;
    }
    return GLYPH_NONE;
}

// rom: 0x020c4f2c NNS_G2dFontGetCharWidthsFromIndex
const NNSG2dCharWidths* NNS_G2dFontGetCharWidthsFromIndex(NNSG2dFont* font, u16 index)
{
    NNSG2dCharWidthsPosInfo* blk = (NNSG2dCharWidthsPosInfo*)font->info->widths;
    NNSG2dFontInformation* info = font->info;

    while (blk != 0) {
        if (blk->firstPos <= index && index <= blk->lastPos) {
            return (const NNSG2dCharWidths*)((const u8*)blk + 8 + (index - blk->firstPos) * 3);
        }
        blk = blk->next;
    }
    return &info->defaultWidth;
}

// rom: 0x020c4f74 NNS_G2dFontGetTextWidthEx
s32 NNS_G2dFontGetTextWidthEx(NNSG2dFont* font, s32 hSpace, const void* str, const void** next)
{
    const void* cursor;
    const void** cursorPtr = &cursor;
    s32 total = 0;
    u32 (*nextChar)(const void**) = font->nextChar;
    cursor = str;
    u32 c;

    while ((c = nextChar(cursorPtr)) != 0) {
        if (c == '\n') {
            break;
        }
        {
            u16 index = NNS_G2dFontGetGlyphIndex(font, c);
            if (index == GLYPH_NONE) {
                index = font->info->alterIndex;
            }
            total += NNS_G2dFontGetCharWidthsFromIndex(font, index)->charWidth + hSpace;
        }
    }
    if (next != 0) {
        *next = (c == '\n') ? cursor : 0;
    }
    if (total > 0) {
        total -= hSpace;
    }
    return total;
}

// rom: 0x020c5020 NNS_G2dFontGetTextHeight
asm s32 NNS_G2dFontGetTextHeight(NNSG2dFont* font, s32 vSpace, const void* str)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0xc
    mov r8, r0
    add r5, sp, #8
    ldr r7, [r8, #4]
    add ip, sp, #0
    mov r3, #0
    mov r0, r5
    mov r4, r1
    str r2, [sp, #8]
    str r3, [ip]
    str r3, [ip, #4]
    mov r6, #1
    blx r7
    cmp r0, #0
    beq _L20c5078
_L20c5060:
    cmp r0, #0xa
    mov r0, r5
    addeq r6, r6, #1
    blx r7
    cmp r0, #0
    bne _L20c5060
_L20c5078:
    ldr r0, [r8]
    ldrsb r0, [r0, #1]
    add r0, r4, r0
    mul r0, r6, r0
    sub r0, r0, r4
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}

// rom: 0x020c5094 NNS_G2dFontGetTextWidths
s32 NNS_G2dFontGetTextWidths(NNSG2dFont* font, s32 hSpace, const void* str)
{
    s32 max = 0;

    while (str != 0) {
        s32 width = NNS_G2dFontGetTextWidthEx(font, hSpace, str, &str);
        if (width > max) {
            max = width;
        }
    }
    return max;
}

// rom: 0x020c50ec NNS_G2dFontGetTextSizes
void NNS_G2dFontGetTextSizes(s32* out, NNSG2dFont* font, s32 hSpace, s32 vSpace, const void* str)
{
    R7DTextSize size = {0, 0};
    s32 lines = 1;
    while (str != 0)
    {
        s32 width = func_020c4f74(font, hSpace, str, &str);
        if (width > size.width)
            size.width = width;
        ++lines;
    }
    size.height = (lines - 1) * (vSpace + font->info->linefeed) - vSpace;
    *(R7DTextSize*)out = size;
}

// rom: 0x020c5180 NNSi_G2dCharCanvasCalcTileOffset
asm s32 NNSi_G2dCharCanvasCalcTileOffset(s32 x, s32 y, s32 width, s32 height, u32 widthShift, u32 heightShift)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov lr, #3
    ldr r8, [sp, #0x20]
    ldr r7, [sp, #0x24]
    ldr sb, =data_020df144
    mov r6, #0
    mov ip, lr
    mvn r5, #0
_L20c51a0:
    and r10, r3, r5, lsl r7
    cmp r10, r1
    and r4, r2, r5, lsl r8
    bhi _L20c51e0
    mla r6, r2, r10, r6
    cmp r4, r0
    movhi r2, r4
    subhi r1, r1, r10
    subhi r3, r3, r10
    bhi _L20c5224
    sub r3, r3, r10
    mla r6, r4, r3, r6
    sub r0, r0, r4
    sub r1, r1, r10
    sub r2, r2, r4
    b _L20c5224
_L20c51e0:
    cmp r4, r0
    mvn r3, r5, lsl r7
    mlals r6, r4, r10, r6
    movls r3, r10
    subls r0, r0, r4
    subls r2, r2, r4
    bls _L20c5224
    and r2, r1, r5, lsl r7
    mla r6, r4, r2, r6
    and r2, r0, r5, lsl r8
    mvn r4, r5, lsl r8
    add r2, r6, r2, lsl r7
    and r1, r1, r3
    add r1, r2, r1, lsl r8
    and r0, r0, r4
    add r0, r1, r0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L20c5224:
    cmp r2, #8
    movlt r4, r2
    movge r8, lr
    clzlt r4, r4
    rsblt r8, r4, #0x1f
    cmp r3, #8
    movge r4, ip
    movlt r4, r3
    clzlt r4, r4
    rsblt r4, r4, #0x1f
    add r4, sb, r4, lsl #3
    add r7, r4, r8, lsl #1
    ldrb r8, [r4, r8, lsl #1]
    ldrb r7, [r7, #1]
    b _L20c51a0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x020c5268 NNSi_G2dGetGlyphDrawFunc
u32 NNSi_G2dGetGlyphDrawFunc(const void* sizeIdx)
{
    return g_NNS_G2dGlyphMasks[((const u8*)sizeIdx)[1]][((const u8*)sizeIdx)[0]];
}

// rom: 0x020c5284 NNSi_G2dCharCanvasClearRect
asm void NNSi_G2dCharCanvasClearRect(void* dst, s32 x, s32 y, s32 width, s32 height, u32 color, s32 bpp)
{
    stmfd sp!, {r3, r4, r5, lr}
    cmp r3, #8
    ldreq r4, [sp, #0x10]
    mov ip, r0
    ldr r0, [sp, #0x14]
    cmpeq r4, #8
    bne _L20c52b4
    ldr r2, [sp, #0x18]
    mov r1, ip
    mov r2, r2, lsl #3
    bl func_02015b10
    ldmia sp!, {r3, r4, r5, pc}
_L20c52b4:
    ldr r4, [sp, #0x18]
    cmp r4, #4
    bne _L20c5314
    mov r5, r1, lsl #2
    add r4, r5, r3, lsl #2
    mvn r3, #0
    rsb r4, r4, #0x20
    mov r3, r3, lsr r5
    add r1, r4, r1, lsl #2
    mov r3, r3, lsl r1
    ldr r1, [sp, #0x10]
    add r2, ip, r2, lsl #2
    add r5, r2, r1, lsl #2
    and r1, r0, r3, lsr r4
    mvn r3, r3, lsr r4
    cmp r2, r5
    ldmhsfd sp!, {r3, r4, r5, pc}
_L20c52f8:
    ldr r0, [r2]
    and r0, r0, r3
    orr r0, r1, r0
    str r0, [r2], #4
    cmp r2, r5
    blo _L20c52f8
    ldmia sp!, {r3, r4, r5, pc}
_L20c5314:
    mov r1, r1, lsl #3
    add r3, r1, r3, lsl #3
    rsb r3, r3, #0x40
    mvn r4, #0
    cmp r3, #0x20
    mov r5, r4, lsr r1
    subhs lr, r3, #0x20
    addhs r4, r1, lr
    movhs r4, r5, lsl r4
    movhs r5, r4, lsr lr
    mvn lr, #0
    movlo r5, r5, lsl r1
    cmp r1, #0x20
    mov r4, lr, lsl r3
    subhs lr, r1, #0x20
    addhs r1, lr, r3
    movhs r1, r4, lsr r1
    movhs r3, r1, lsl lr
    movlo r3, r4, lsr r3
    add r4, ip, r2, lsl #3
    ldr r1, [sp, #0x10]
    and r2, r0, r3
    add ip, r4, r1, lsl #3
    and r1, r0, r5
    mvn r5, r5
    mvn r3, r3
    cmp r4, ip
    ldmhsfd sp!, {r3, r4, r5, pc}
_L20c5384:
    ldr r0, [r4]
    and r0, r0, r5
    orr r0, r1, r0
    str r0, [r4]
    ldr r0, [r4, #4]
    and r0, r0, r3
    orr r0, r2, r0
    str r0, [r4, #4]
    add r4, r4, #8
    cmp r4, ip
    blo _L20c5384
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x020c53b4 NNSi_G2dCharCanvasBlit
asm void NNSi_G2dCharCanvasBlit(void)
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
    str r4, [sp, #0x10]
    ldr r4, [sp]
    cmp r7, #4
    mul r5, r4, r7
    ldr r4, [sp, #0x10]
    str r5, [sp]
    mla r4, r1, r4, sb
    ldr r1, [r0, #4]
    str r1, [sp, #0x14]
    ldr r1, [r0]
    bne _L20c5520
    ldr r7, [r0, #0x24]
    add r0, r1, r2, lsl #2
    str r0, [sp, #0xc]
    add r0, r1, r3, lsl #2
    ldr r1, [sp, #0xc]
    str r0, [sp, #8]
    cmp r1, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r11, #0xf
    add r5, sp, #0x20
_L20c5488:
    ldr r0, [sp, #0xc]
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
    bl func_020c6ecc
    ldr r6, [sp]
    mov r0, r6
    cmp r0, r10
    bhs _L20c54f8
_L20c54cc:
    mov r0, r5
    mov r1, r8
    bl func_020c6ecc
    cmp r0, #0
    mvnne r1, r11, lsl r6
    addne r0, r7, r0
    andne r1, sb, r1
    orrne sb, r1, r0, lsl r6
    add r6, r6, #4
    cmp r6, r10
    blo _L20c54cc
_L20c54f8:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    str sb, [r1], #4
    cmp r1, r0
    ldr r0, [sp, #0x10]
    str r1, [sp, #0xc]
    add r4, r4, r0
    blo _L20c5488
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5520:
    ldr r5, [r0, #0x24]
    add r0, r1, r3, lsl #3
    add r11, r1, r2, lsl #3
    str r0, [sp, #4]
    cmp r11, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c553c:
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
    bl func_020c6ecc
    ldr sb, [sp]
    mov r0, sb
    cmp r0, r10
    bhs _L20c55c4
_L20c557c:
    add r0, sp, #0x18
    mov r1, r8
    bl func_020c6ecc
    cmp r0, #0
    beq _L20c55b8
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
_L20c55b8:
    add sb, sb, #8
    cmp sb, r10
    blo _L20c557c
_L20c55c4:
    ldr r0, [sp, #4]
    str r7, [r11, #4]
    str r6, [r11], #8
    cmp r11, r0
    ldr r0, [sp, #0x10]
    add r4, r4, r0
    blo _L20c553c
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c55e8 NNS_G2d_unknown_020c55e8
asm void NNS_G2d_unknown_020c55e8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2c
    ldr r4, [sp, #0x54]
    ldrb r6, [r0, #0xc]
    str r4, [sp, #0x54]
    ldr r4, [r4]
    ldr r5, [r1]
    mov r7, r6, lsl #6
    ldrb r4, [r4, #1]
    mov r6, r7, asr #2
    add r6, r7, r6, lsr #29
    cmp r4, #0
    ldr r5, [r5, #8]
    mov r10, r2
    mov sb, r3
    mov r8, r6, asr #3
    addeq sp, sp, #0x2c
    ldmib r0, {r11, ip}
    ldr lr, [r0]
    ldrb r2, [r5, #1]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r7, r10, r4
    addmi sp, sp, #0x2c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r3, sb, r2
    addmi sp, sp, #0x2c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r5, #0
    cmp r10, #0
    movgt r5, r10, lsr #3
    mov r6, #0
    cmp sb, #0
    add r7, r7, #7
    movgt r6, sb, lsr #3
    cmp r11, r7, lsr #3
    mov r7, r7, lsr #3
    add r3, r3, #7
    movls r7, r11
    mov r11, r3, lsr #3
    cmp ip, r3, lsr #3
    movls r11, ip
    subs r3, r7, r5
    addmi sp, sp, #0x2c
    sub ip, r11, r6
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp ip, #0
    addlt sp, sp, #0x2c
    ldmltfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r7, [r0, #0x10]
    cmp r10, #0
    mla r6, r7, r6, r5
    sub r5, r7, r3
    mla r7, r8, r6, lr
    ldr r6, [sp, #0x54]
    mul r11, r8, r5
    ldr r6, [r6, #4]
    ldr r5, [sp, #0x50]
    str r4, [sp, #0x14]
    sub r5, r5, #1
    andge r10, r10, #7
    str r6, [sp, #8]
    cmp sb, #0
    ldr r1, [r1]
    str r5, [sp, #0x28]
    str r2, [sp, #0x18]
    ldr r2, [r1, #8]
    ldrb r4, [r0, #0xc]
    ldrb r0, [r2, #6]
    andge sb, sb, #7
    sub r2, sb, ip, lsl #3
    str r0, [sp, #0x20]
    str r4, [sp, #0x24]
    ldr r1, [r1, #8]
    str r2, [sp]
    ldrb r1, [r1]
    cmp sb, r2
    sub r6, r10, r3, lsl #3
    smulbb r0, r0, r1
    str r0, [sp, #0x1c]
    addle sp, sp, #0x2c
    ldmlefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r4, sp, #4
_L20c5730:
    mov r5, r10
    str sb, [sp, #0x10]
    cmp r10, r6
    ble _L20c5760
_L20c5740:
    mov r0, r4
    str r7, [sp, #4]
    str r5, [sp, #0xc]
    bl func_020c53b4
    sub r5, r5, #8
    cmp r5, r6
    add r7, r7, r8
    bgt _L20c5740
_L20c5760:
    ldr r0, [sp]
    sub sb, sb, #8
    cmp sb, r0
    add r7, r7, r11
    bgt _L20c5730
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c577c NNS_G2d_unknown_020c577c
asm void NNS_G2d_unknown_020c577c(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x4c
    ldr r4, [sp, #0x74]
    ldrb r6, [r0, #0xc]
    ldr r7, [r1]
    ldr r5, [r4]
    ldr r7, [r7, #8]
    mov r8, r6, lsl #6
    ldrb r6, [r5, #1]
    mov r5, r8, asr #2
    add r5, r8, r5, lsr #29
    ldrb r7, [r7, #1]
    str r2, [sp, #8]
    str r3, [sp, #0xc]
    cmp r6, #0
    mov sb, r5, asr #3
    addeq sp, sp, #0x4c
    ldmib r0, {r2, r3}
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r5, [sp, #8]
    adds r5, r5, r6
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r8, [sp, #0xc]
    adds r8, r8, r7
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r10, [sp, #8]
    add r5, r5, #7
    cmp r10, #0
    movle r10, #0
    strle r10, [sp, #0x10]
    movgt r10, r10, lsr #3
    strgt r10, [sp, #0x10]
    ldr r10, [sp, #0xc]
    cmp r10, #0
    movle r10, #0
    movgt r10, r10, lsr #3
    cmp r2, r5, lsr #3
    mov r5, r5, lsr #3
    movls r5, r2
    add r2, r8, #7
    cmp r3, r2, lsr #3
    mov r8, r2, lsr #3
    ldr r2, [sp, #0x10]
    movls r8, r3
    subs r3, r5, r2
    sub r5, r8, r10
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r5, #0
    addlt sp, sp, #0x4c
    ldmltfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r2, [sp, #8]
    ldr r8, [r4, #4]
    cmp r2, #0
    andge r2, r2, #7
    strge r2, [sp, #8]
    ldr r2, [sp, #0xc]
    str r6, [sp, #0x34]
    cmp r2, #0
    andge r2, r2, #7
    strge r2, [sp, #0xc]
    ldr r2, [sp, #0x70]
    str r7, [sp, #0x38]
    sub r4, r2, #1
    str r4, [sp, #0x48]
    ldr r2, [r1]
    str r8, [sp, #0x28]
    ldr r1, [r2, #8]
    ldr r4, [sp, #0xc]
    ldrb r1, [r1, #6]
    ldrb r7, [r0, #0xc]
    sub r4, r4, r5, lsl #3
    str r1, [sp, #0x40]
    str r7, [sp, #0x44]
    ldr r2, [r2, #8]
    ldr r6, [r0, #0x10]
    ldrb r5, [r2]
    str r4, [sp, #0x1c]
    mov r7, r6, lsl #0x18
    smulbb r1, r1, r5
    str r1, [sp, #0x3c]
    ldr r1, [sp, #8]
    ldr r4, [sp, #0xc]
    ldr r2, [sp, #0x1c]
    sub r5, r1, r3, lsl #3
    ldr r1, [r0, #4]
    ldr r11, [r0]
    ldr r0, [r0, #8]
    mov r6, r6, lsl #0x10
    mov r8, r7, lsr #0x18
    cmp r4, r2
    mov r7, r6, lsr #0x18
    str r1, [sp, #0x14]
    str r0, [sp, #0x18]
    addle sp, sp, #0x4c
    ldmlefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5904:
    ldr r0, [sp, #0xc]
    ldr r6, [sp, #0x10]
    str r0, [sp, #0x30]
    ldr r0, [sp, #8]
    cmp r0, r5
    mov r4, r0
    ble _L20c5960
_L20c5920:
    ldr r2, [sp, #0x14]
    str r8, [sp]
    ldr r3, [sp, #0x18]
    mov r0, r6
    mov r1, r10
    str r7, [sp, #4]
    bl func_020c5180
    mla r1, r0, sb, r11
    add r0, sp, #0x24
    str r4, [sp, #0x2c]
    str r1, [sp, #0x24]
    bl func_020c53b4
    sub r4, r4, #8
    add r6, r6, #1
    cmp r4, r5
    bgt _L20c5920
_L20c5960:
    ldr r0, [sp, #0xc]
    add r10, r10, #1
    sub r1, r0, #8
    ldr r0, [sp, #0x1c]
    str r1, [sp, #0xc]
    cmp r1, r0
    bgt _L20c5904
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c5984 NNS_G2d_unknown_020c5984
asm void NNS_G2d_unknown_020c5984(void)
{
    stmfd sp!, {r3, lr}
    mov r3, r0
    ldrb r2, [r3, #0xc]
    ldr ip, [r3, #4]
    cmp r2, #4
    orreq r0, r1, r1, lsl #4
    orreq r0, r0, r0, lsl #8
    orrne r0, r1, r1, lsl #8
    orr r1, r0, r0, lsl #16
    ldr r0, [r3, #8]
    mov r2, r2, lsl #6
    mul lr, ip, r0
    mov r0, r2, asr #2
    add r0, r2, r0, lsr #29
    mov r2, r0, asr #3
    mov r0, r1
    mul r2, lr, r2
    ldr r1, [r3]
    bl func_02015b10
    ldmia sp!, {r3, pc}
}

// rom: 0x020c59d4 NNS_G2d_unknown_020c59d4
asm void NNS_G2d_unknown_020c59d4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r7, r0
    ldrb r2, [r7, #0xc]
    mov r6, r1
    ldr sb, [r7]
    cmp r2, #4
    orreq r0, r6, r6, lsl #4
    orreq r0, r0, r0, lsl #8
    orrne r0, r6, r6, lsl #8
    mov r1, r2, lsl #6
    orr r6, r0, r0, lsl #16
    mov r0, r1, asr #2
    add r0, r1, r0, lsr #29
    mov r3, r0, asr #3
    ldr r2, [r7, #0x10]
    ldr r1, [r7, #4]
    ldr r0, [r7, #8]
    mul r5, r3, r2
    mul r4, r3, r1
    mov r8, #0
    cmp r0, #0
    ldmlefd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L20c5a2c:
    mov r0, r6
    mov r1, sb
    mov r2, r4
    bl func_02015b10
    ldr r0, [r7, #8]
    add r8, r8, #1
    cmp r8, r0
    add sb, sb, r5
    blt _L20c5a2c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x020c5a54 NNS_G2d_unknown_020c5a54
asm void NNS_G2d_unknown_020c5a54(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x30
    ldr r4, [sp, #0x58]
    mov sb, r2
    ldrb r11, [r0, #0xc]
    mov r10, r1
    add r1, sb, r4
    str r1, [sp, #0x28]
    ldr r2, [sp, #0x5c]
    mov r1, r3
    add r1, r1, r2
    cmp r11, #4
    str r1, [sp, #0x24]
    orreq r1, r10, r10, lsl #4
    orreq r1, r1, r1, lsl #8
    orrne r1, r10, r10, lsl #8
    str r3, [sp, #0xc]
    orr r10, r1, r1, lsl #16
    ldr r1, [sp, #0xc]
    mov r6, r11, lsl #6
    bic r1, r1, #7
    mov r4, r6, asr #2
    mov r2, r1, asr #2
    str r1, [sp, #0x2c]
    add r1, r1, r2, lsr #29
    ldr r2, [r0, #0x10]
    mov r3, r1, asr #3
    mul r1, r3, r2
    bic r3, sb, #7
    mov r5, r3, asr #2
    add r4, r6, r4, lsr #29
    str r3, [sp, #0x18]
    add r5, r3, r5, lsr #29
    mov r3, r4, asr #3
    str r3, [sp, #0x14]
    add r4, r1, r5, asr #3
    ldr r3, [sp, #0x24]
    ldr r5, [r0]
    ldr r1, [sp, #0x14]
    ldr r0, [sp, #0x28]
    mla r4, r1, r4, r5
    add r3, r3, #7
    bic r1, r3, #7
    str r1, [sp, #0x20]
    ldr r1, [sp, #0x14]
    add r0, r0, #7
    mul r1, r2, r1
    str r1, [sp, #0x10]
    ldr r2, [sp, #0x2c]
    ldr r1, [sp, #0x20]
    str r4, [sp, #0x1c]
    cmp r2, r1
    bic r6, r0, #7
    addge sp, sp, #0x30
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5b30:
    ldr r1, [sp, #0x2c]
    ldr r0, [sp, #0xc]
    ldr r7, [sp, #0x1c]
    cmp r1, r0
    movlt r1, r0
    ldrlt r0, [sp, #0x2c]
    sublt r8, r1, r0
    ldr r1, [sp, #0x24]
    ldr r0, [sp, #0x2c]
    movge r8, #0
    sub r0, r1, r0
    cmp r0, #8
    movgt r0, #8
    sub r5, r0, r8
    ldr r0, [sp, #0x18]
    cmp r0, r6
    mov r4, r0
    bge _L20c5bbc
_L20c5b78:
    ldr r0, [sp, #0x28]
    sub r1, sb, r4
    sub r0, r0, r4
    cmp r4, sb
    movge r1, #0
    cmp r0, #8
    movgt r0, #8
    sub r3, r0, r1
    mov r0, r7
    mov r2, r8
    stmia sp, {r5, r10, r11}
    bl func_020c5284
    ldr r0, [sp, #0x14]
    add r4, r4, #8
    add r7, r7, r0
    cmp r4, r6
    blt _L20c5b78
_L20c5bbc:
    ldr r1, [sp, #0x1c]
    ldr r0, [sp, #0x10]
    add r0, r1, r0
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x2c]
    add r1, r0, #8
    ldr r0, [sp, #0x20]
    str r1, [sp, #0x2c]
    cmp r1, r0
    blt _L20c5b30
    add sp, sp, #0x30
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
