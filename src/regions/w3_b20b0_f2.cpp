// Slice f2 (0x020bf184-0x020c0058).  See w3_b20b0_f2.h for the layouts.
#include "w3_b20b0_f2.h"

// rom: 0x020bf184 func_020bf184
void func_020bf184(void)
{
    if (g_02181964.inited)
        return;
    g_02181964.inited = 1;
    func_0201afc0();
    g_02181964.cb1 = func_020bf3d4;
    g_02181964.x14 = 0;
    g_02181964.cb2 = func_020bf40c;
    g_02181964.x24 = 0;
    func_0201d678(g_02181974);
    func_0201d698(g_02181984);
    func_020bf4c8();
    func_020c02b0();
    func_020bfa68();
    g_02181964.idx = -1;
    g_02181964.flag = 1;
}

// rom: 0x020bf2b4 func_020bf2b4
asm s32 func_020bf2b4(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r4, =0x2181964
    ldr r0, [r4, #4]
    cmp r0, #0
    bne _L20bf360
    mov r5, #0
_L20bf2cc:
    mov r0, r5
    bl func_0201b0f0
    cmp r0, #0
    bne _L20bf2cc
    ldr r4, =0x2181964
    ldr r0, [r4, #8]
    bl func_0201b4e4
    cmp r0, #0
    moveq r0, r5
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldrsb r0, [r4]
    ldr r2, =0x21819a0
    cmp r0, #0
    movlt r0, #1
    strltb r0, [r4]
    ldr r4, =0x2181964
    ldr r0, =0x11e0
    ldrsb r1, [r4]
    mla r0, r1, r0, r2
    bl func_0201aeec
    bl func_0201b4b8
    str r0, [r4, #8]
    ldrsb r0, [r4]
    ldr r3, =0x21819a0
    ldr r1, =0x11e0
    cmp r0, #0
    moveq r0, #1
    movne r0, #0
    strb r0, [r4]
    ldr r0, =0x2181964
    ldrsb r2, [r0]
    mla r0, r2, r1, r3
    bl func_02018480
    mov r0, #0
    bl func_0201b2b0
    mov r0, #1
    ldmia sp!, {r3, r4, r5, pc}
_L20bf360:
    ldr r0, =0x21819a0
    bl func_0201aeec
    bl func_0201b4b8
    str r0, [r4, #8]
    mov r0, #0
    str r0, [r4, #4]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x020bf388 func_020bf388
s32 func_020bf388(s32 a, s32 b)
{
    u8* buf;
    if (g_02181964.idx < 0)
        buf = 0;
    else
        buf = g_021819a0 + g_02181964.idx * 0x11e0;
    if (!buf)
        return 0;
    return func_0201b7ec(buf, a, b);
}