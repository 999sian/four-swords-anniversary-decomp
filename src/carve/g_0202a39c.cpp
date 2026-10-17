
#include "../region.h"
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

extern "C" void func_02029a50(...);
#pragma cplusplus off

// rom: 0x202a39c func_0202a39c
asm void func_0202a39c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r2, [pc, #0x1b4]
    mov r1, r0
    ldrh lr, [r2]
    ldr r0, [pc, #0x1ac]
    add r1, r1, #3
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    ldr r5, [pc, #0x1a0]
    cmp lr, #0
    mov r1, r0, lsr #0x10
    sub r4, r5, r0, lsr #16
    mov ip, #1
    mov r6, #0
    bls _L202a440
_L202a3d8:
    add r0, r2, r6, lsl #2
    ldrh r3, [r0, #2]
    ldrh r0, [r0, #4]
    add r3, r2, r3
    add r0, r2, r0
    cmp r3, r4
    cmpls r4, r0
    movls ip, #0
    bls _L202a440
    cmp r3, r5
    cmpls r5, r0
    movls ip, #0
    bls _L202a440
    cmp r3, r4
    cmpls r5, r0
    movls ip, #0
    bls _L202a440
    cmp r4, r3
    cmpls r0, r5
    movls ip, #0
    bls _L202a440
    add r0, r6, #1
    mov r0, r0, lsl #0x10
    cmp lr, r0, lsr #16
    mov r6, r0, lsr #0x10
    bhi _L202a3d8
_L202a440:
    cmp ip, #0
    bne _L202a510
    add r0, r2, #6
    add r5, r0, lr, lsl #2
    mov r3, #0
_L202a454:
    add r0, r2, r3, lsl #2
    ldrh r4, [r0, #2]
    ldr r0, [pc, #0xf8]
    mov r7, #0
    add r6, r0, r4
    sub r4, r6, r1
    mov ip, r7
    cmp r4, r5
    blo _L202a4fc
    cmp lr, #0
    mov ip, #1
    bls _L202a4f4
_L202a484:
    add r8, r2, r7, lsl #2
    ldrh sb, [r8, #2]
    ldrh r8, [r8, #4]
    add sb, r0, sb
    cmp sb, r4
    add r8, r0, r8
    bhi _L202a4ac
    cmp r4, r8
    movlo ip, #0
    blo _L202a4f4
_L202a4ac:
    cmp sb, r6
    bhs _L202a4c0
    cmp r6, r8
    movls ip, #0
    bls _L202a4f4
_L202a4c0:
    cmp sb, r4
    cmpls r6, r8
    movls ip, #0
    bls _L202a4f4
    cmp r4, sb
    cmpls r8, r6
    movls ip, #0
    bls _L202a4f4
    add r7, r7, #1
    mov r7, r7, lsl #0x10
    cmp lr, r7, lsr #16
    mov r7, r7, lsr #0x10
    bhi _L202a484
_L202a4f4:
    cmp ip, #0
    bne _L202a510
_L202a4fc:
    add r0, r3, #1
    mov r0, r0, lsl #0x10
    cmp lr, r0, lsr #16
    mov r3, r0, lsr #0x10
    bhi _L202a454
_L202a510:
    cmp ip, #0
    moveq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    mov r3, lr, lsl #1
    ldr r5, [pc, #0x34]
    add r0, r3, #1
    sub r6, r4, r5
    mov r2, r0, lsl #1
    add r0, r3, #2
    strh r6, [r5, r2]
    add r3, r6, r1
    mov r2, r0, lsl #1
    mov r0, r4
    strh r3, [r5, r2]
    add r2, lr, #1
    strh r2, [r5]
    bl func_02029a50
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    dcd REGW(0x0213a7a0, 0x0213a780, 0x0213a860)
    dcd 0xfffc
    dcd REGW(0x0213cfa0, 0x0213cf80, 0x0213d060)
}

// rom: 0x202a568 func_0202a568
void func_0202a568(void* p)
{
    unsigned short* tbl = (unsigned short*)REGW_DATA(0x0213a7a0);
    unsigned short count = tbl[0];
    unsigned short* e = &tbl[1];
    unsigned short key = (unsigned short)((unsigned int)p - (unsigned int)tbl);
    unsigned short i;
    for (i = 0; i < count; i++) {
        if (e[0] == key) {
            unsigned short* last = &(tbl - 1)[count * 2];
            e[0] = last[0];
            last[0] = 0;
            e[1] = last[1];
            last[1] = 0;
            tbl[0] = count - 1;
            return;
        }
        e += 2;
    }
}

// rom: 0x202a5f4 func_0202a5f4
void func_0202a5f4(void)
{
    func_02029a50((void*)REGW_DATA(0x0213a7a0), 0x2800);
}
