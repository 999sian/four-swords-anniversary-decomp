#define EXTERN_C_DECL extern "C"

#include "w4_font_text.h"

extern "C" void func_02019dd4(...);

extern "C" void NNSi_G2dUnpackNFTR(...);

// rom: 0x020c6828 func_020c6828
void func_020c6828(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 color,
                   const void* text, const void** next, NNSG2dTextDir dir)
{
    NNSG2dFont* font = tc->font;
    const void* cursor = text;
    u32 (*split)(const void**) = font->nextChar;
    s32 spacing = tc->hSpace;
    u32 ch = split(&cursor);
    while (ch != 0) {
        if (ch == '\n') break;
        s32 advance = spacing + a5_20c5e00(tc->canvas, font, x, y, color, ch);
        x += advance * dir.x;
        y += advance * dir.y;
        ch = split(&cursor);
    }
    if (next) *next = ch == '\n' ? cursor : 0;
}

// rom: 0x020c68dc func_020c68dc
void func_020c68dc(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 width, s32 color,
                   u32 flags, const void* text, NNSG2dTextDir dir)
{
    s32 linefeed = tc->vSpace + tc->font->info->linefeed;
    s32 dx = linefeed * -dir.y;
    s32 dy = linefeed * dir.x;
    const void* cursor = text;
    s32 line = 0;
    while (cursor) {
        s32 px = x + line * dx;
        s32 py = y + line * dy;
        if (flags & 0x800) {
            s32 offset = width - func_020c4f74(tc->font, tc->hSpace, cursor, 0);
            px += offset * dir.x;
            py += offset * dir.y;
        } else if (flags & 0x400) {
            s32 offset = (width + 1) / 2 - (func_020c4f74(tc->font, tc->hSpace, cursor, 0) + 1) / 2;
            px += offset * dir.x;
            py += offset * dir.y;
        }
        func_020c6828(tc, px, py, color, cursor, &cursor, dir);
        line++;
    }
}

static inline W4TextSize TextSize(const NNSG2dTextCanvas* tc, const void* text)
{
    W4TextSize size;
    s32 values[2];
    func_020c50ec(values, tc->font, tc->hSpace, tc->vSpace, text);
    size.width = values[0];
    size.height = values[1];
    return size;
}

// rom: 0x020c6a2c func_020c6a2c
void func_020c6a2c(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 color, u32 flags,
                   const void* text, NNSG2dTextDir dir)
{
    W4TextSize size = TextSize(tc, text);
    if (flags & 0x10) {
        s32 offset = -(size.width + 1) / 2;
        x += offset * dir.x;
        y += offset * dir.y;
    } else if (flags & 0x20) {
        x += -size.width * dir.x;
        y += -size.width * dir.y;
    }
    if (flags & 2) {
        s32 offset = -(size.height + 1) / 2;
        x += offset * -dir.y;
        y += offset * dir.x;
    } else if (flags & 4) {
        s32 offset = -size.height;
        x += offset * -dir.y;
        y += offset * dir.x;
    }
    func_020c68dc(tc, x, y, size.width, color, flags, text, dir);
}

// rom: 0x020c6b50 func_020c6b50
void func_020c6b50(const NNSG2dTextCanvas* tc, s32 x, s32 y, s32 width, s32 height,
                   s32 color, u32 flags, const void* text, NNSG2dTextDir dir)
{
    if (flags & 0x100) {
        s32 offset = height - func_020c5020(tc->font, tc->vSpace, text);
        x += offset * -dir.y;
        y += offset * dir.x;
    } else if (flags & 0x80) {
        s32 offset = (height + 1) / 2 - (func_020c5020(tc->font, tc->vSpace, text) + 1) / 2;
        x += offset * -dir.y;
        y += offset * dir.x;
    }
    func_020c68dc(tc, x, y, width, color, flags, text, dir);
}

// rom: 0x020c6df4 func_020c6df4
void func_020c6df4(void* file)
{
    u8* base = (u8*)file;
    u32* block = (u32*)(base + *(u16*)(base + 12));
    for (s32 i = 0; i < *(u16*)(base + 14); i++) {
        switch (block[0]) {
        case 0x46494e46:
            block[4] += (u32)base;
            if (block[5]) block[5] += (u32)base;
            if (block[6]) block[6] += (u32)base;
            break;
        case 0x43574448:
            if (block[3]) block[3] += (u32)base;
            break;
        case 0x434d4150:
            if (block[4]) block[4] += (u32)base;
            break;
        case 0x43474c50:
            break;
        }
        block = (u32*)((u8*)block + block[1]);
    }
}

// rom: 0x020c6ecc func_020c6ecc
u32 func_020c6ecc(BitReader* reader, s32 count)
{
    s32 bits = reader->bits;
    u32 current = reader->cur;
    u32 result;
    if (bits < count) {
        s32 remaining = count - bits;
        reader->cur = *reader->src++;
        reader->bits = 8;
        result = func_020c6ecc(reader, remaining) | (current << remaining);
    } else {
        result = current >> (bits - count);
        reader->bits = bits - count;
    }
    return result & (0xff >> (8 - count));
}

struct W4FontFile {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 blockCount;
};

static inline bool FontSignature(const W4FontFile* file)
{
    return file && file->signature == 0x4e465452;
}

static inline bool FontVersion(const W4FontFile* file, u16 version)
{
    return file && file->version >= version;
}

static inline bool FontValid(const W4FontFile* file, u16 version)
{
    if (!file) return false;
    if (FontSignature(file)) return FontVersion(file, version);
    return false;
}

// rom: 0x020c6c30 func_020c6c30
asm s32 func_020c6c30(W4FontFile* file, NNSG2dFont* font)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r4, #0
    movs r7, r0
    mov r6, r1
    mov r5, r4
    beq _L20c6cac
    cmp r7, #0
    beq _L20c6c64
    ldr r1, [r7]
    ldr r0, =0x4e465452
    cmp r1, r0
    moveq r0, #1
    beq _L20c6c68
_L20c6c64:
    mov r0, #0
_L20c6c68:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq _L20c6cb0
    cmp r7, #0
    beq _L20c6c98
    ldrh r1, [r7, #6]
    ldr r0, =0x102
    cmp r1, r0
    movhs r0, #1
    bhs _L20c6c9c
_L20c6c98:
    mov r0, #0
_L20c6c9c:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    b _L20c6cb0
_L20c6cac:
    mov r0, r5
_L20c6cb0:
    cmp r0, #0
    bne _L20c6da4
    cmp r7, #0
    beq _L20c6d20
    beq _L20c6cd8
    ldr r1, [r7]
    ldr r0, =0x4e465452
    cmp r1, r0
    moveq r0, #1
    beq _L20c6cdc
_L20c6cd8:
    mov r0, #0
_L20c6cdc:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq _L20c6d24
    cmp r7, #0
    beq _L20c6d0c
    ldrh r1, [r7, #6]
    ldr r0, =0x101
    cmp r1, r0
    movhs r0, #1
    bhs _L20c6d10
_L20c6d0c:
    mov r0, #0
_L20c6d10:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    b _L20c6d24
_L20c6d20:
    mov r0, #0
_L20c6d24:
    cmp r0, #0
    bne _L20c6da4
    cmp r7, #0
    beq _L20c6d90
    beq _L20c6d4c
    ldr r1, [r7]
    ldr r0, =0x4e465452
    cmp r1, r0
    moveq r0, #1
    beq _L20c6d50
_L20c6d4c:
    mov r0, #0
_L20c6d50:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq _L20c6d94
    cmp r7, #0
    beq _L20c6d7c
    ldrh r0, [r7, #6]
    cmp r0, #0x100
    movhs r0, #1
    bhs _L20c6d80
_L20c6d7c:
    mov r0, #0
_L20c6d80:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    b _L20c6d94
_L20c6d90:
    mov r0, #0
_L20c6d94:
    cmp r0, #0
    bne _L20c6da0
    bl func_02019dd4
_L20c6da0:
    mov r5, #1
_L20c6da4:
    mov r0, r7
    bl NNSi_G2dUnpackNFTR
    ldr r1, =0x46494e46
    mov r0, r7
    bl func_020c3058
    cmp r0, #0
    moveq r0, #0
    streq r0, [r6]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    add r0, r0, #8
    str r0, [r6]
    cmp r5, #0
    ldrne r0, [r0, #8]
    strneb r4, [r0, #7]
    mov r0, #1
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
