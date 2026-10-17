#include "w3_b20c0_font.h"

// rom: 0x020c6198 func_020c6198
void func_020c6198(u16* dst, s32 w, s32 h, s32 stride, s32 chr, u32 pal)
{
    u16 pb = (u16)(pal << 12);
    s32 j;
    for (s32 i = 0; i < h; i++) {
        u16* p = dst;
        for (j = 0; j < w; j++) {
            *p++ = chr++ | pb;
        }
        dst += stride;
    }
}

// rom: 0x020c6008 func_020c6008
void func_020c6008(u16* dst, s32 w, s32 h, s32 x, s32 y, s32 scrW, s32 chr, u32 pal)
{
    if (scrW <= 32) {
        func_020c6198(dst + (scrW * y + x), w, h, scrW, chr, pal);
    } else {
        s32 endX = x + w;
        s32 endY = y + h;
        u16 pb = (u16)(pal << 12);
        s32 xx;
        for (; y < endY; y++) {
            s32 rowY = y;
            if (y >= 32) rowY += 32;
            u16* row = dst + rowY * 32;
            for (xx = x; xx < endX; xx++) {
                s32 colX = xx;
                if (xx >= 32) colX += 992;
                row[colX] = chr++ | pb;
            }
        }
    }
}

// rom: 0x020c60b8 func_020c60b8
void func_020c60b8(u8* dst, s32 w, s32 h, s32 stride, s32 chr)
{
    s32 oddStart = ((u32)dst % 2) == 1;
    s32 oddWidth = (w % 2) == 1;
    s32 oddEnd = oddStart ^ oddWidth;
    s32 pairs = w / 2;
    u16* row = (u16*)((u32)dst & ~1u);
    if (oddStart && !oddWidth) pairs--;
    s32 halfStride = stride / 2;
    for (s32 i = 0; i < h; i++) {
        s32 j = 0;
        u16* p = row;
        // Boundary lanes come from the following halfword in the ROM.
        if (oddStart) {
            *p = (p[1] & 0xff) | (chr << 8);
            p++;
            chr++;
        }
        for (; j < pairs; j++) {
            *p++ = chr | ((chr + 1) << 8);
            chr += 2;
        }
        if (oddEnd) {
            *p = (p[1] & 0xff00) | chr;
            chr++;
        }
        row += halfStride;
    }
}

// rom: 0x020c61f4 func_020c61f4
asm u32 func_020c61f4(u32 a, u32 b)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r3, r0, lsr #3
    mov r5, r1, lsr #3
    mul lr, r3, r5
    and r4, r0, #2
    and r2, r0, #1
    add r2, r2, r4, lsr #1
    and r0, r0, #4
    mov ip, r2, lsl #1
    add lr, lr, #0
    add ip, ip, r0, lsr #2
    mla ip, r5, ip, lr
    and r4, r1, #2
    and lr, r1, #1
    add r4, lr, r4, lsr #1
    and lr, r1, #4
    mov r1, r4, lsl #1
    add r1, r1, lr, lsr #2
    mla ip, r3, r1, ip
    add r1, r2, r0, lsr #2
    add r0, r4, lr, lsr #2
    mla r0, r1, r0, ip
    ldmia sp!, {r3, r4, r5, pc}
}