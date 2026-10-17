#include "w4_game_graphics.h"

// One BG screen-map entry.
struct BgCell { u16 tile : 10; u16 flip : 2; u16 pal : 4; };


// rom: 0x0209a8b8 func_0209a8b8
void func_0209a8b8(void) {
    int i = 31;
    int* value = &g_0217d178;
    GraphicsScanlineState** state = &g_0217d348;
    do { (*state)->offsets[i] = -*value; i++; } while (i < 63);
    value = &g_0217d17c;
    i = 63;
    do { (*state)->offsets[i] = -*value; i++; } while (i < 95);
    value = &g_0217d180;
    i = 95;
    do { (*state)->offsets[i] = -*value; i++; } while (i < 127);
    value = &g_0217d184;
    i = 127;
    do { (*state)->offsets[i] = -*value; i++; } while (i < 159);
}

// rom: 0x0209a974 SubTask_InitBgSub0
void SubTask_InitBgSub0(int enabled) {
    volatile u16* ime = (volatile u16*)0x04000208;
    if (enabled) {
        func_0209a8b8();
        func_02012de8(1);
        (void)*ime;
        *ime = 0;
        func_02016de0(2, Gx_FifoOn);
        func_02016f48(2);
        (void)*ime;
        *ime = 1;
    } else {
        int i = 0;
        int* value = &g_0217d178;
        GraphicsScanlineState** state = &g_0217d348;
        do { (*state)->offsets[i] = *value; i++; } while (i < 256);
        func_02012de8(0);
        (void)*ime;
        *ime = 0;
        func_02016f78(2);
        (void)*ime;
        *ime = 1;
    }
}

// rom: 0x0209aeb8 func_0209aeb8
u32 func_0209aeb8(u32 code) {
    switch (code) {
    case 32: return 0;
    case 45: return 85;
    case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: return code - 26;
    case 97: case 98: case 99: case 100: case 101: case 102: return code + 3;
    default: return code;
    }
}

// rom: 0x0209af98 func_0209af98
u32 func_0209af98(u32 code) {
    switch (code) {
    case 32: return 0;
    case 45: return 85;
    case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: return code + 38;
    case 97: case 98: case 99: case 100: case 101: case 102: return code + 3;
    default: return code;
    }
}

// rom: 0x0209b2f4 func_0209b2f4
asm void func_0209b2f4(u16* map, int x, int y, int width, int height, int palette, u16 tile)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [sp, #0x28]
    ldr r5, [sp, #0x2c]
    str r4, [sp, #0x28]
    cmp r4, #0
    mov r4, #0
    ldmlefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrh r11, [sp, #0x30]
    mov r6, #0x400
    mov sb, r5, lsl #0x1c
    rsb r6, r6, #0
_L209b320:
    add r5, r2, r4
    add r8, r1, r5, lsl #5
    add r7, r11, r4, lsl #5
    add lr, r0, r8, lsl #1
    mov r5, #0
    cmp r3, #0
    mov r8, r7, lsl #0x10
    ble _L209b380
_L209b340:
    mov ip, r5, lsl #1
    ldrh r10, [lr, ip]
    add r7, r5, r8, lsr #16
    mov r7, r7, lsl #0x10
    and r10, r10, r6
    mov r7, r7, lsr #0x10
    and r7, r7, r6, lsr #22
    orr r7, r10, r7
    strh r7, [lr, ip]
    ldrh r7, [lr, ip]
    add r5, r5, #1
    cmp r5, r3
    bic r7, r7, #0xf000
    orr r7, r7, sb, lsr #16
    strh r7, [lr, ip]
    blt _L209b340
_L209b380:
    ldr r5, [sp, #0x28]
    add r4, r4, #1
    cmp r4, r5
    blt _L209b320
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0209b3d8 Gfx_MapB
void Gfx_MapB(u16* map, int x, int y, u16 palette, u16 tile)
{
    BgCell* m = (BgCell*)map;
    BgCell* a = &m[x + y * 32];
    BgCell* b = &m[x + (y + 1) * 32];
    a[0].tile = tile;
    a[0].pal = palette;
    b[0].tile = tile + 0x20;
    b[0].pal = palette;
    a[1].tile = tile + 1;
    a[1].pal = palette;
    b[1].tile = tile + 0x21;
    b[1].pal = palette;
}