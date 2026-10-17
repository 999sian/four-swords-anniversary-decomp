// Strays moved out of the carved unit src/regions/s14_gfx.cpp (extent 0x0209b90c..0x0209bad8):
// these verified functions of the VRAM / text-list cluster live outside that range, so they
// cannot sit in its object.  See src/regions/s14_gfx.h for the object map.

// rom: 0x0209a674 Spawn_3
// rom: 0x0209a854 Spawn_Clear
// rom: 0x0209a890 Gx_FifoOn
// rom: 0x0209aa2c Pal_Select
// rom: 0x0209ad08 Oam_Reset
// rom: 0x0209b394 Txt_Set
// rom: 0x0209b508 Txt_Fill
// rom: 0x0209b570 Txt_Clear
// rom: 0x0209b79c Alloc_Blk
// rom: 0x0209b7dc Free_Blks
// rom: 0x0209b830 Cmd_2
// rom: 0x0209b880 Cmd_3
#define EXTERN_C_DECL extern "C"

#include "s14_gfx.h"

// The spawned object: five zeroed bytes at +0x05, three 16-bit fields and a 32-bit one.
struct Spawn {
    u8  f00;
    u8  f01;
    u8  f02;
    u8  f03;
    u8  f04;
    u8  f05;
    u8  f06;
    s32 f08;
    u16 f0c;      // +0x0C
    u8  pad0e[10];
    s32 f18;      // +0x18
};

// 0x02FE0000 + 0x3000 + 0xFF8 is the GX FIFO word; the ROM keeps the two steps separate.
struct GxRegs {
    u8  pad[0x3000];
    u32 fifo[0x400];
};

void Gx_FifoOn(void) {
    volatile struct GxRegs* g = (volatile struct GxRegs*)0x02FE0000;
    u16 d = *(volatile u16*)0x04000006;
    g->fifo[0x3FE] = g->fifo[0x3FE] | 2;
}

void Pal_Select(s32 v) {
    volatile u32* p = (volatile u32*)0x04001000;
    if (v) {
        *p = (*p & ~0x1F00) | 0x1000;
    } else {
        *p = *p & ~0x1F00;
    }
}

void Spawn_3(Spawn* p, u32 a, u32 b) {
    func_0209a6a8(p);
    p->f05 = 0;
    p->f06 = 0;
    p->f08 = b;
    p->f18 = a;
    p->f04 = 1;
}

void Spawn_Clear(Spawn* p) {
    p->f04 = 1;
    p->f0c = 0;
    MI_CpuFill8((u8*)p + 5, 0, 6);
    MI_CpuFill8((u8*)p + 14, 0, 24);
}

void Oam_Reset(void) {
    NNS_G2dApplyOamManagerToHW(g_0217a23c);
    NNS_G2dResetOamManagerBuffer(g_0217a23c);
    *(s32*)(*(u32*)(g_0217d23c + 0x10C) + 0x460) = 0;
}

void Txt_Set(u16* p, s32 a, s32 b, s32 c, u16 d) {
    s32 i = a + b * 32;
    u16* q = p + i;
    q[0] = (u16)((q[0] & ~0x3FF) | (d & 0x3FF));
    q[0] = (u16)((q[0] & ~0xF000) | ((c & 0xF) << 12));
}

asm void Txt_Fill(register u16* p, register s32 a, register s32 b, register s32 n, s32 rows, s32 col) {
    stmdb sp!, {r3-r9, lr}
    ldr r6, [sp, #0x20]
    ldr r4, [sp, #0x24]
    cmp r6, #0
    mov lr, #0
    ldmlefd sp!, {r3-r9, pc}
_txt_outer:
    mov r7, r4, lsl #28
    mov r12, lr
_txt_row:
    mov r4, r12
    cmp r3, #0
    ble _txt_inner_done
    add r5, r2, lr
    add r5, r1, r5, lsl #5
_txt_inner:
    add r8, r4, r5
    mov r9, r8, lsl #1
    ldrh r8, [r0, r9]
    add r4, r4, #1
    cmp r4, r3
    bic r8, r8, #0xf000
    orr r8, r8, r7, lsr #16
    strh r8, [r0, r9]
    blt _txt_inner
_txt_inner_done:
    add lr, lr, #1
    cmp lr, r6
    blt _txt_row
    ldmia sp!, {r3-r9, pc}
}

void Txt_Clear(u16* p, s32 a, s32 b) {
    s32 i = a + b * 32;
    s32 j = a + (b + 1) * 32;
    u16* x = p + i;
    u16* y = p + j;
    x[0] = 0;
    y[0] = 0;
    x[1] = 0;
    y[1] = 0;
}

Blk* Alloc_Blk(void) {
    Blk* b = &g_0217d190[g_0217d18c];
    MI_CpuFill8(b, 0, 16);
    g_0217d18c++;
    return b;
}

void Free_Blks(Blk* p, s32 n) {
    s32 k = n + 1;
    func_02015d0c(p, (u8*)p + 16, (g_0217d18c - k) * 16);
    g_0217d18c--;
}

void Cmd_2(void) {
    *(u32*)(g_0217c23c + 0xF50) = 0;
    Blk* b = Alloc_Blk();
    b->f00 = 2;
    *(u32*)(g_0217d23c + 0xF8) = 0;
}

void Cmd_3(s32 v) {
    *(u32*)(g_0217c23c + 0xF50) = 0;
    Blk* b = Alloc_Blk();
    b->f00 = 3;
    b->f04 = 0;
    b->f0c = -v;
    *(u32*)(g_0217d23c + 0xF8) = b->f04 >> 12;
}

