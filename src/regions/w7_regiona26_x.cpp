// Functions of the 0x0202A128-0x0202AB90 screen-mode driver cluster that sit OUTSIDE the carved
// src/regions/regiona26.cpp extent (0x0202A60C-0x0202A700), kept here so that unit's object
// reproduces exactly its own range under `make link-src`.
#include "regiona26.h"

extern u8        a26_mode;         // 0x0212C4DC  the three-way handshake byte
extern u8        a26_c500;         // 0x0212C500
extern u16       a26_c510;         // 0x0212C510
extern u8        a26_c5ac;         // 0x0212C5AC
extern Hub149C0  g_hub;           // 0x021349C0  layout is in the shared header
extern u8*       a26_p34890;       // 0x02134890  compared as a pointer
extern u8*       a26_p2f890;       // 0x0212F890  compared as a pointer

// rom: 0x0202a128 Blit_Expand
void Blit_Expand(u16* dst, u16* src, u32 n, u32 ctrl)
{
    u32 adv = (ctrl & 0x8000u) ? 64 - n : 32 - n;
    u32 adv2 = (u16)adv;
    ctrl &= 0x7fffu;
    do {
        u16 i = 0;
        while (i < n) {
            *dst = *src;
            dst++;
            src++;
            i++;
        }
        dst += adv2;
        ctrl = (u16)(ctrl - 1);
    } while (ctrl);
}

// rom: 0x0202a568 Pool_RemoveAt
asm void Pool_RemoveAt(u16* p)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r3, =0x213a7a0
    mov r4, #0
    ldrh r1, [r3]
    sub r2, r0, r3
    add r0, r3, #2
    mov r3, r2, lsl #0x10
    cmp r1, #0
    ldmlsfd sp!, {r3, r4, r5, pc}
_L202a58c:
    ldrh r2, [r0]
    cmp r2, r3, lsr #16
    bne _L202a5d4
    ldr r4, =0x213a7a0
    mov ip, r1, lsl #1
    sub r5, r4, #2
    mov lr, ip, lsl #1
    ldrh r2, [r5, lr]
    mov r3, #0
    add ip, r5, ip, lsl #1
    strh r2, [r0]
    strh r3, [r5, lr]
    ldrh r2, [ip, #2]
    sub r1, r1, #1
    strh r2, [r0, #2]
    strh r3, [ip, #2]
    strh r1, [r4]
    ldmia sp!, {r3, r4, r5, pc}
_L202a5d4:
    add r2, r4, #1
    mov r2, r2, lsl #0x10
    cmp r1, r2, lsr #16
    add r0, r0, #4
    mov r4, r2, lsr #0x10
    bhi _L202a58c
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x0202a728 Range_InBand
s32 Range_InBand(void* x)
{
    if ((u32)x >= (u32)&a26_p2f890 && (u32)x < (u32)&a26_p34890) {
        return 1;
    }
    return 0;
}

// rom: 0x0202a754 Blend_ColourPair
u32 Blend_ColourPair(u32 a, u32 b)
{
    u32 s = b & 0xff7f0068u;
    u32 r = a & 0x0000ffe7u;
    if (r & 0x20u) {
        r = (r & ~0x20u) | 0x00800000u;
    }
    if (r & 0x40u) {
        r = (r & ~0x40u) | 0x10u;
    }
    return r | s;
}

// rom: 0x0202a8bc Mode_WaitReady
s32 Mode_WaitReady(void)
{
    if (a26_c5ac != 0) {
        return 0;
    }
    g_hub.timer = g_hub.timer - 1;
    if (a26_c510 != 0) {
        goto one;
    }
    if (g_hub.timer != 0) {
        goto zero;
    }
one:
    a26_mode++;
    return 1;
zero:
    return 0;
}

// rom: 0x0202ab90 Mode_Advance
void Mode_Advance(void)
{
    a26_c500 = a26_c500 + 1;
    a26_mode = 0;
}
