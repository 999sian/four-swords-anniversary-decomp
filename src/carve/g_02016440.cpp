#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "g_02016440_decls.h"

extern "C" void func_02019768(...);

extern "C" void func_02018250(...);

extern "C" void func_02015940(...);
extern "C" void func_02015578(...);
extern "C" void func_02019730(...);
extern "C" void func_02019054(...);

extern "C" void func_020159cc(...);
extern "C" void func_02189338(...);
extern "C" void func_02015528(...);
extern "C" void Mem_Copy1(...);
extern "C" void func_02019704(...);
extern "C" void func_02019744(...);
extern "C" void func_0201918c(...);
extern "C" void func_020196f0(...);

extern "C" void func_01ff8020(...);
extern "C" void func_020158b0(...);
extern "C" void func_0200db54(...);
extern "C" void func_02019718(...);
extern "C" void func_02019dd4(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_020046b9_unk(...);
extern "C" void func_02015ae4(...);
extern "C" void func_02019e64(...);
extern "C" void func_020197d8(...);
extern "C" void a5_alloc(...);

// rom: 0x2016440 func_02016440
asm void func_02016440(void)
{
    swp r0, r0, [r1]
    bx lr
}

// rom: 0x2016448 func_02016448
asm void func_02016448(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    ldr r5, [r0], #4
    mov r2, r5, lsr #8
    mov r7, #0
    tst r5, #0xf
    movne r7, #1
_L2016460:
    cmp r2, #0
    ble _L2016520
    ldrb lr, [r0], #1
    mov r4, #8
_L2016470:
    subs r4, r4, #1
    blt _L2016460
    tst lr, #0x80
    bne _L2016494
    ldrb r6, [r0], #1
    swpb r6, r6, [r1]
    add r1, r1, #1
    sub r2, r2, #1
    b _L2016510
_L2016494:
    ldrb r5, [r0]
    cmp r7, #0
    moveq r6, #3
    beq _L20164dc
    tst r5, #0xe0
    movne r6, #1
    bne _L20164dc
    add r0, r0, #1
    and r6, r5, #0xf
    mov r6, r6, lsl #4
    tst r5, #0x10
    beq _L20164d4
    mov r6, r6, lsl #8
    ldrb r5, [r0], #1
    add r6, r6, r5, lsl #4
    add r6, r6, #0x100
_L20164d4:
    add r6, r6, #0x11
    ldrb r5, [r0]
_L20164dc:
    add r3, r6, r5, asr #4
    add r0, r0, #1
    and r5, r5, #0xf
    mov ip, r5, lsl #8
    ldrb r6, [r0], #1
    orr r5, r6, ip
    add ip, r5, #1
    sub r2, r2, r3
_L20164fc:
    ldrb r5, [r1, -ip]
    swpb r5, r5, [r1]
    add r1, r1, #1
    subs r3, r3, #1
    bgt _L20164fc
_L2016510:
    cmp r2, #0
    movgt lr, lr, lsl #1
    bgt _L2016470
    b _L2016460
_L2016520:
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
}

// rom: 0x2016528 MI_UncompressLZ16
asm void MI_UncompressLZ16(const void* src, void* dst)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r3, #0
    ldr r8, [r0], #4
    mov r10, r8, lsr #8
    mov r2, #0
    mov r11, #0
    tst r8, #0xf
    movne r11, #1
_L2016548:
    cmp r10, #0
    ble _L2016644
    ldrb r6, [r0], #1
    mov r7, #8
_L2016558:
    subs r7, r7, #1
    blt _L2016548
    tst r6, #0x80
    bne _L2016584
    ldrb sb, [r0], #1
    orr r3, r3, sb, lsl r2
    sub r10, r10, #1
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    b _L2016634
_L2016584:
    ldrb sb, [r0]
    cmp r11, #0
    moveq r8, #3
    beq _L20165cc
    tst sb, #0xe0
    movne r8, #1
    bne _L20165cc
    add r0, r0, #1
    and r8, sb, #0xf
    mov r8, r8, lsl #4
    tst sb, #0x10
    beq _L20165c4
    mov r8, r8, lsl #8
    ldrb sb, [r0], #1
    add r8, r8, sb, lsl #4
    add r8, r8, #0x100
_L20165c4:
    add r8, r8, #0x11
    ldrb sb, [r0]
_L20165cc:
    add r5, r8, sb, asr #4
    ldrb sb, [r0], #1
    and r8, sb, #0xf
    mov r4, r8, lsl #8
    ldrb sb, [r0], #1
    orr r8, sb, r4
    add r4, r8, #1
    rsb r8, r2, #8
    and sb, r4, #1
    eor lr, r8, sb, lsl #3
    sub r10, r10, r5
_L20165f8:
    eor lr, lr, #8
    rsb r8, r2, #8
    add r8, r4, r8, lsr #3
    mov r8, r8, lsr #1
    mov r8, r8, lsl #1
    ldrh sb, [r1, -r8]
    mov r8, #0xff
    and r8, sb, r8, lsl lr
    mov r8, r8, asr lr
    orr r3, r3, r8, lsl r2
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    subs r5, r5, #1
    bgt _L20165f8
_L2016634:
    cmp r10, #0
    movgt r6, r6, lsl #1
    bgt _L2016558
    b _L2016548
_L2016644:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}

// rom: 0x201664c func_0201664c
asm void func_0201664c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r5, r1
    mov r6, r0
    mov r7, r3
    mvn r1, #0
    mov r4, r2
    bl func_02015940
    mov r0, r6
    mov r1, r5
    mov r2, r7
    mov r3, #0x1000000
    bl func_020159cc
    cmp r7, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    add r0, r6, r6, lsl #1
    add r0, r0, #2
    mov r0, r0, lsl #2
    add r0, r0, #0xb0
    add r1, r0, #0x4000000
_L2016698:
    ldr r0, [r1]
    tst r0, #0x80000000
    bne _L2016698
    ldr r3, [pc, #0x18]
    mov ip, #0
    mov r0, r6
    mov r1, r5
    mov r2, r4
    str ip, [sp]
    bl func_01ff8020
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
    dcd 0xaf000001
}

// rom: 0x20166c8 func_020166c8
asm void func_020166c8(void)
{
    stmfd sp!, {r3, lr}
    mov r0, #3
    bl func_02015578
    bl func_02189338
    mov r0, #0
    bl func_020158b0
    ldmia sp!, {r3, pc}
}

// rom: 0x20166e4 func_020166e4
asm void func_020166e4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r6, r1
    mvn r4, r6
    sub r1, r6, #1
    and r1, r4, r1
    mov r7, r0
    mov r5, r2
    clz r1, r1
    rsb sb, r1, #0x20
    ldr r0, [pc, #0x74]
    ldr r8, [pc, #0x70]
    ldr lr, [pc, #0x6c]
    ldr ip, [pc, #0x68]
    ldr r2, [pc, #0x64]
    ldr r4, [pc, #0x60]
    str r0, [r7, #0x10]
    mov r0, r3
    add r1, r6, #0xc
    str sb, [r7]
    str r8, [r7, #0x14]
    str lr, [r7, #0x18]
    str ip, [r7, #4]
    str r2, [r7, #8]
    str r4, [r7, #0xc]
    bl func_0200db54
    mul r2, r0, r6
    ldr r1, [r7, #0x14]
    add r2, r5, r2
    add r1, r1, r0
    str r1, [r7, #0x14]
    b _L2016778
_L2016760:
    stmib r2, {r4, r5}
    ldr r1, [r7, #8]
    add r5, r5, r6
    str r2, [r7, #8]
    str r1, [r2], #0xc
    sub r0, r0, #1
_L2016778:
    cmp r0, #0
    bne _L2016760
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    dcd 0x0
}

// rom: 0x2016788 func_02016788
asm void func_02016788(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r8, r0
    mov r7, r1
    mov r6, r2
    bl func_02019704
    mov r4, r0
    add r5, r8, #0xc
    mov r1, #1
    b _L20167d0
_L20167ac:
    ldr r0, [r5]
    ldr r0, [r0, #4]
    sub r0, r0, r7
    cmp r0, #0x20
    bhs _L20167cc
    tst r6, r1, lsl r0
    mvnne r0, r1, lsl r0
    andne r6, r6, r0
_L20167cc:
    ldr r5, [r5]
_L20167d0:
    ldr r0, [r5]
    cmp r0, #0
    bne _L20167ac
    mov r0, r6
    bl func_02015528
    ldr r1, [r8, #0x14]
    sub r2, r0, r1
    cmp r2, #0
    ble _L2016860
    add r3, r8, #4
    ldr r1, [r8, #0x10]
    b _L2016854
_L2016800:
    sub r1, r1, #1
    cmp r1, r2
    bge _L2016850
    add ip, r8, #8
    b _L2016818
_L2016814:
    ldr ip, [ip]
_L2016818:
    ldr r0, [ip]
    cmp r0, #0
    bne _L2016814
    ldr r1, [r3]
    mov r0, #0
    str r1, [ip]
    str r0, [r3]
    ldr r1, [r8, #0x10]
    ldr r0, [r8, #0x14]
    sub r1, r1, r2
    add r0, r0, r2
    str r1, [r8, #0x10]
    str r0, [r8, #0x14]
    b _L2016860
_L2016850:
    ldr r3, [r3]
_L2016854:
    ldr r0, [r3]
    cmp r0, #0
    bne _L2016800
_L2016860:
    mov r0, #0
    mov r2, #1
    b _L20168c0
_L201686c:
    mvn ip, r6
    sub r3, r6, #1
    ldr r1, [r8, #8]
    and r3, ip, r3
    clz r3, r3
    rsb lr, r3, #0x20
    ldr ip, [r1]
    add r3, r7, lr
    str ip, [r8, #8]
    str r3, [r1, #4]
    str r0, [r1]
    str r1, [r5]
    ldr ip, [r8, #0x14]
    ldr r5, [r8, #0x18]
    mvn r3, r2, lsl lr
    sub lr, ip, #1
    sub ip, r5, #1
    mov r5, r1
    str lr, [r8, #0x14]
    str ip, [r8, #0x18]
    and r6, r6, r3
_L20168c0:
    ldr r1, [r8, #8]
    cmp r1, #0
    beq _L20168d4
    cmp r6, #0
    bne _L201686c
_L20168d4:
    mov r0, r4
    bl func_02019718
    cmp r6, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, [pc, #0x10]
    ldr r1, [r0]
    cmp r1, #0
    moveq r1, #1
    streq r1, [r0]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
    dcd REGW(0x02129880, 0x02129860, 0x02129940)
}

// rom: 0x2016900 func_02016900
asm void func_02016900(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1c
    mov r10, r0
    ldr r0, [r10]
    mov r8, r3
    str r0, [sp, #0x10]
    mov r0, #1
    str r0, [sp, #0xc]
    mov r0, r2
    add r3, r0, r8
    mov sb, r1
    str r2, [sp]
    ldr r0, [sp, #0x10]
    ldr r1, [sp, #0xc]
    ldr r2, [sp, #0xc]
    mov r7, r1, lsl r0
    ldr r1, [sp]
    add r2, r3, r2, lsl r0
    mov r0, r1, lsr r0
    str r0, [sp, #8]
    sub r0, r2, #1
    str r0, [sp, #0x14]
    b _L2016a58
_L201695c:
    mov r0, #1
    mov r0, r0, lsl r11
    sub r5, r0, #1
    bl func_02019704
    add r6, r10, #4
    str r0, [sp, #4]
    str r6, [sp, #0x18]
    b _L2016a10
_L201697c:
    ldr r1, [lr, #4]
    ldr r0, [sp, #8]
    sub r4, r1, r0
    cmp r4, r11
    bhs _L2016a0c
    mov r0, #1
    tst r5, r0, lsl r4
    beq _L2016a0c
    ldr r0, [lr]
    cmp sb, #0
    str r0, [r6]
    ldr r0, [r10, #4]
    ldr r6, [sp, #0x18]
    str r0, [lr]
    str lr, [r10, #4]
    beq _L2016a00
    ldr r3, [lr, #4]
    ldr r1, [r10]
    ldr r0, [sp]
    mov ip, #0
    rsbs r0, r0, r3, lsl r1
    mov r2, r7
    movmi r1, ip
    addmi r2, r7, r0
    submi ip, r1, r0
    movmi r0, r1
    add r1, r0, r2
    cmp r1, r8
    ldr r3, [lr, #8]
    subhi r2, r8, r0
    add r1, sb, r0
    add r0, r3, ip
    bl Mem_Copy1
_L2016a00:
    mov r0, #1
    mvn r0, r0, lsl r4
    and r5, r5, r0
_L2016a0c:
    ldr r6, [r6]
_L2016a10:
    ldr lr, [r6]
    cmp lr, #0
    beq _L2016a24
    cmp r5, #0
    bne _L201697c
_L2016a24:
    ldr r0, [sp, #4]
    bl func_02019718
    cmp r5, #0
    beq _L2016a4c
    ldr r1, [sp, #8]
    mov r3, #0
    mov r0, r10
    mov r2, r5
    str r3, [sp, #0xc]
    bl func_02016788
_L2016a4c:
    ldr r0, [sp, #8]
    add r0, r0, r11
    str r0, [sp, #8]
_L2016a58:
    ldr r2, [sp, #8]
    ldr r1, [sp, #0x14]
    ldr r0, [sp, #0x10]
    rsb r11, r2, r1, lsr r0
    cmp r11, #0x20
    movhi r11, #0x20
    cmp r11, #0
    bne _L201695c
    ldr r0, [sp, #0xc]
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x2016a84 func_02016a84
asm void func_02016a84(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    mov r6, r1
    mov r4, #1
_L2016a94:
    ldr r5, [r7, #0xc]
    cmp r5, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    ldr r1, [r7]
    ldr r0, [r5, #4]
    mov r3, r4, lsl r1
    mov r2, r0, lsl r1
    ldr r1, [r5, #8]
    ldmia r6, {r0, ip}
    blx ip
    bl func_02019704
    ldr r2, [r5]
    ldr r1, [r7, #4]
    str r2, [r7, #0xc]
    str r1, [r5]
    ldr r2, [r7, #0x10]
    ldr r1, [r7, #0x18]
    add r2, r2, #1
    add r1, r1, #1
    str r5, [r7, #4]
    str r2, [r7, #0x10]
    str r1, [r7, #0x18]
    bl func_02019718
    b _L2016a94
}

// rom: 0x2016af4 func_02016af4
asm void func_02016af4(void)
{
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x2016af8 MIi_UncompressBackwardChecked
asm void MIi_UncompressBackwardChecked(void)
{
    stmfd sp!, {r3, lr}
    add r0, r0, r1
    ldr r3, [r0, #-8]
    bic r3, r3, #0xff000000
    cmp r3, r1
    mvnhi r0, #0
    ldmhifd sp!, {r3, pc}
    ldrb r3, [r0, #-5]
    cmp r3, #8
    bhs _L2016b2c
    cmp r3, #0xb
    mvnhi r0, #0
    ldmhifd sp!, {r3, pc}
_L2016b2c:
    ldr r3, [r0, #-4]
    add r1, r1, r3
    cmp r1, r2
    mvnhi r0, #3
    ldmhifd sp!, {r3, pc}
    bl func_02016b4c
    mov r0, #0
    ldmia sp!, {r3, pc}
}

// rom: 0x2016b4c func_02016b4c
asm void func_02016b4c(void)
{
    cmp r0, #0
    beq _L2016bfc
    stmfd sp!, {r4, r5, r6, r7, r8}
    ldmdb r0, {r1, r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
_L2016b70:
    cmp r3, r1
    ble _L2016bd8
    ldrb r5, [r3, #-1]!
    mov r6, #8
_L2016b80:
    subs r6, r6, #1
    blt _L2016b70
    tst r5, #0x80
    bne _L2016ba0
    ldrb r0, [r3, #-1]!
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    b _L2016bcc
_L2016ba0:
    ldrb ip, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, ip, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #2
    add ip, ip, #0x20
_L2016bb8:
    ldrb r0, [r2, r7]
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    subs ip, ip, #0x10
    bge _L2016bb8
_L2016bcc:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt _L2016b80
_L2016bd8:
    mov r0, #0
    bic r3, r1, #0x1f
_L2016be0:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r3, c7, c5, 1
    mcr p15, 0, r3, c7, c14, 1
    add r3, r3, #0x20
    cmp r3, r4
    blt _L2016be0
    ldmia sp!, {r4, r5, r6, r7, r8}
_L2016bfc:
    bx lr
}

// rom: 0x2016c00 func_02016c00
asm void func_02016c00(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r6, r0
    mov r5, r1
    bl func_02019704
    mov r4, r0
    cmp r6, #0
    beq _L2016c34
    ldr r0, [pc, #0x50]
    mvn r1, r5
    add r0, r0, #0x3000
    ldr r2, [r0, #0xff8]
    and r1, r2, r1
    str r1, [r0, #0xff8]
_L2016c34:
    ldr r1, [pc, #0x38]
    add r0, r1, #0x3000
    ldr r0, [r0, #0xff8]
    tst r5, r0
    bne _L2016c68
    add r0, r1, #0x3f8
    ldr r6, [pc, #0x24]
    add r7, r0, #0x3c00
_L2016c54:
    mov r0, r6
    bl func_02017a5c
    ldr r0, [r7]
    tst r5, r0
    beq _L2016c54
_L2016c68:
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
    dcd 0x2fe0000
    dcd 0x2fe00a0
}

// rom: 0x2016c7c func_02016c7c
extern "C" void func_02016c7c(void)
{
}

// rom: 0x2016c80 func_02016c80
asm void func_02016c80(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r1, #0xc
    mul r5, r0, r1
    ldr r2, [pc, #0x60]
    ldr r3, [pc, #0x60]
    mov r4, r0, lsl #1
    ldr r1, [r2, r5]
    mov r0, #0
    ldrh r3, [r3, r4]
    mov r4, #1
    str r0, [r2, r5]
    cmp r1, #0
    mov r4, r4, lsl r3
    beq _L2016cc4
    ldr r0, [pc, #0x3c]
    ldr r0, [r0, r5]
    blx r1
_L2016cc4:
    ldr r0, [pc, #0x34]
    ldr r1, [pc, #0x34]
    add r0, r0, #0x3000
    ldr r2, [r0, #0xff8]
    ldr r1, [r1, r5]
    orr r2, r2, r4
    str r2, [r0, #0xff8]
    cmp r1, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r0, r4
    bl func_02016f78
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x02129884, 0x02129864, 0x02129944)
    dcd REGW(0x020dfb84, 0x020dfb64, 0x020dfc44)
    dcd REGW(0x0212988c, 0x0212986c, 0x0212994c)
    dcd 0x2fe0000
    dcd REGW(0x02129888, 0x02129868, 0x02129948)
}

// rom: 0x2016d08 func_02016d08
extern "C" void func_02016d08(void) { ((void (*)(int))func_02016c80)(0); }

// rom: 0x2016d18 func_02016d18
extern "C" void func_02016c80(void);
extern "C" void func_02016d18(void) { ((void (*)(int))func_02016c80)(1); }

// rom: 0x2016d28 func_02016d28
asm void func_02016d28(void)
{
    ldr ip, [pc, #0x4]
    mov r0, #2
    bx ip
    dcd 0x2016c80
}

// rom: 0x2016d38 func_02016d38
asm void func_02016d38(void)
{
    ldr ip, [pc, #0x4]
    mov r0, #3
    bx ip
    dcd 0x2016c80
}

// rom: 0x2016d48 func_02016d48
extern "C" void func_02016d48(void) { ((void (*)(int))func_02016c80)(8); }

// rom: 0x2016d58 func_02016d58
asm void func_02016d58(void)
{
    ldr ip, [pc, #0x4]
    mov r0, #9
    bx ip
    dcd 0x2016c80
}

// rom: 0x2016d68 func_02016d68
asm void func_02016d68(void)
{
    ldr ip, [pc, #0x4]
    mov r0, #0xa
    bx ip
    dcd 0x2016c80
}

// rom: 0x2016d78 func_02016d78
asm void func_02016d78(void)
{
    ldr ip, [pc, #0x4]
    mov r0, #0xb
    bx ip
    dcd 0x2016c80
}

// rom: 0x2016d88 func_02016d88
extern "C" void func_02016d88(void)
{
    ((void (*)(int))func_02016c80)(4);
}

// rom: 0x2016d98 func_02016d98
extern "C" void func_02016d98(void) { ((void (*)(int))func_02016c80)(5); }

// rom: 0x2016da8 func_02016da8
extern "C" void func_02016da8(void) { ((void (*)(int))func_02016c80)(6); }

// rom: 0x2016db8 func_02016db8
extern "C" void func_02016db8(void)
{
    ((void (*)(int))func_02016c80)(7);
}

// rom: 0x2016dc8 func_02016dc8
void func_02016dc8(void)
{
    unsigned int *p = (unsigned int *)0x02FE00A0;

    p[1] = 0;
    p[0] = 0;
}

// rom: 0x2016de0 func_02016de0
asm void func_02016de0(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov ip, #0
    mov r4, #0xc
    ldr sb, [pc, #0x88]
    ldr r2, [pc, #0x88]
    mov r3, ip
    mov r8, ip
    mov r7, #1
    mov r5, r4
    mov r6, r4
_L2016e08:
    tst r0, #1
    beq _L2016e68
    mov lr, r3
    cmp ip, #8
    blt _L2016e2c
    cmp ip, #0xb
    suble r10, ip, #8
    mlale lr, r10, r6, r2
    ble _L2016e60
_L2016e2c:
    cmp ip, #0x1c
    blt _L2016e44
    cmp ip, #0x1f
    suble r10, ip, #0x18
    mlale lr, r10, r5, r2
    ble _L2016e60
_L2016e44:
    cmp ip, #3
    blt _L2016e5c
    cmp ip, #6
    addle r10, ip, #5
    mlale lr, r10, r4, r2
    ble _L2016e60
_L2016e5c:
    str r1, [sb, ip, lsl #2]
_L2016e60:
    cmp lr, #0
    stmneia lr, {r1, r7, r8}
_L2016e68:
    add ip, ip, #1
    cmp ip, #0x20
    mov r0, r0, lsr #1
    blt _L2016e08
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    dcd 0x2fe0020
    dcd REGW(0x02129884, 0x02129864, 0x02129944)
}

// rom: 0x2016e84 func_02016e84
asm void func_02016e84(unsigned int idx, unsigned int arg1, unsigned int arg2)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r3, #0xc
    mul r6, r0, r3
    ldr ip, [pc, #0x28]
    add r4, r0, #8
    mov r5, #1
    mov r0, r5, lsl r4
    ldr r3, [pc, #0x1c]
    str r1, [ip, r6]
    str r2, [r3, r6]
    bl OS_EnableIrqMask
    and r1, r0, r5, lsl r4
    ldr r0, [pc, #0xc]
    str r1, [r0, r6]
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x02129884, 0x02129864, 0x02129944)
    dcd REGW(0x0212988c, 0x0212986c, 0x0212994c)
    dcd REGW(0x02129888, 0x02129868, 0x02129948)
}

// rom: 0x2016ecc func_02016ecc
asm void func_02016ecc(void)
{
    ldr ip, [pc]
    bx ip
    dcd REGW(0x0218a570, 0x0218a550, 0x0218a630)
}

// rom: 0x2016ed8 func_02016ed8
asm void func_02016ed8(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r3, #0xc
    mul r5, r0, r3
    ldr ip, [pc, #0x24]
    add r0, r0, #3
    mov r4, #1
    mov r0, r4, lsl r0
    ldr r3, [pc, #0x18]
    str r1, [ip, r5]
    str r2, [r3, r5]
    bl OS_EnableIrqMask
    ldr r0, [pc, #0xc]
    str r4, [r0, r5]
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x021298e4, 0x021298c4, 0x021299a4)
    dcd REGW(0x021298ec, 0x021298cc, 0x021299ac)
    dcd REGW(0x021298e8, 0x021298c8, 0x021299a8)
}

// rom: 0x2016f1c func_02016f1c
asm void func_02016f1c(void)
{
    ldr r3, [pc, #0x20]
    mov r1, #0
    ldrh r2, [r3]
    strh r1, [r3]
    ldr r1, [r3, #8]
    str r0, [r3, #8]
    ldrh r0, [r3]
    mov r0, r1
    strh r2, [r3]
    bx lr
    dcd 0x4000208
}

// rom: 0x2016f48 OS_EnableIrqMask
extern "C" unsigned int OS_EnableIrqMask(unsigned int mask)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    volatile unsigned int* ie = (volatile unsigned int*)0x04000210;
    unsigned short saved = *ime;
    *ime = 0;
    unsigned int old = *ie;
    *ie = old | mask;
    (void)*ime;
    *ime = saved;
    return old;
}

// rom: 0x2016f78 func_02016f78
asm void func_02016f78(void)
{
    ldr ip, [pc, #0x24]
    mov r2, #0
    ldrh r3, [ip]
    mvn r1, r0
    strh r2, [ip]
    ldr r0, [ip, #8]
    and r1, r0, r1
    str r1, [ip, #8]
    ldrh r1, [ip]
    strh r3, [ip]
    bx lr
    dcd 0x4000208
}

// rom: 0x2016fa8 func_02016fa8
asm void func_02016fa8(void)
{
    ldr r3, [pc, #0x20]
    mov r1, #0
    ldrh r2, [r3]
    strh r1, [r3]
    ldr r1, [r3, #0xc]
    str r0, [r3, #0xc]
    ldrh r0, [r3]
    mov r0, r1
    strh r2, [r3]
    bx lr
    dcd 0x4000208
}

// rom: 0x2016fd4 func_02016fd4
asm void func_02016fd4(void)
{
    ldr ip, [pc, #0x1c]
    ldr r3, [pc, #0x1c]
    add r0, ip, #0x3000
    ldr r2, [pc, #0x18]
    ldr r1, [pc, #0x18]
    str r3, [r0, #0xf7c]
    add r0, ip, #0x3f80
    str r2, [r0, -r1]
    bx lr
    dcd 0x2fe0000
    dcd 0xfddb597d
    dcd 0x7bf9dd5b
    dcd 0x400
}

// rom: 0x2017008 func_02017008
asm void func_02017008(void)
{
    stmfd sp!, {r3, lr}
    and r0, r1, #0x7f00
    mov r0, r0, lsl #8
    mov r0, r0, lsr #0x10
    cmp r0, #0x10
    ldreq r0, [pc, #0x2c]
    moveq r1, #1
    streqh r1, [r0]
    ldmeqfd sp!, {r3, pc}
    cmp r0, #0x20
    bne _L2017048
    ldr r0, [pc, #0x14]
    mov r1, #1
    strh r1, [r0, #2]
    bl func_02019dd4
    ldmia sp!, {r3, pc}
_L2017048:
    bl func_02019dd4
    ldmia sp!, {r3, pc}
    dcd REGW(0x02129914, 0x021298f4, 0x021299d4)
}

// rom: 0x2017054 func_02017054
asm void func_02017054(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r6, r0, lsl #8
    mov r5, #0xc
    mov r4, #0
_L2017064:
    mov r0, r5
    mov r1, r6
    mov r2, r4
    bl func_0201a1dc
    cmp r0, #0
    bne _L2017064
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x2017080 func_02017080
asm void func_02017080(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r1
    cmp r0, #0
    bne _L20170ec
    mov r4, #0
    strb r4, [r5, #2]
    mov r6, #0x400
_L201709c:
    and r0, r4, #0xf
    orr r0, r0, #0x80
    strb r0, [r5]
    b _L20170b4
_L20170ac:
    mov r0, r6
    dcd REGW(0xfaffb580, 0xfbffb423, 0xfbffb48c) // blx func_020046b9_unk
_L20170b4:
    ldrb r1, [r5]
    ldrb r0, [r5, #1]
    cmp r1, r0
    beq _L20170d0
    ldrb r0, [r5, #2]
    cmp r0, #0
    beq _L20170ac
_L20170d0:
    ldrb r0, [r5, #2]
    add r4, r4, #1
    cmp r0, #0
    beq _L201709c
    mov r0, #1
    strb r0, [r5, #3]
    ldmia sp!, {r4, r5, r6, pc}
_L20170ec:
    mov r6, #0
    strb r6, [r5, #1]
    mov r4, #0x400
_L20170f8:
    ldrb r1, [r5, #1]
    ldrb r0, [r5]
    cmp r1, r0
    ldrneb r0, [r5]
    strneb r0, [r5, #1]
    ldrneb r0, [r5, #1]
    addne r6, r6, r0
    bne _L2017120
    mov r0, r4
    dcd REGW(0xfaffb565, 0xfbffb408, 0xfbffb471) // blx func_020046b9_unk
_L2017120:
    cmp r6, #0x300
    blt _L20170f8
    mov r0, #0
    strb r0, [r5, #3]
    mov r0, #1
    strb r0, [r5, #2]
    ldrb r0, [r5, #3]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    mov r4, #0x400
_L2017148:
    mov r0, r4
    dcd REGW(0xfaffb559, 0xfbffb3fc, 0xfbffb465) // blx func_020046b9_unk
    ldrb r0, [r5, #3]
    cmp r0, #0
    beq _L2017148
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x2017160 func_02017160
asm void func_02017160(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r3, [pc, #0x74]
    ldr r0, [r3]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    mov r5, #1
    ldr r4, [pc, #0x64]
    sub r1, r5, #2
    mov ip, #0x10000
    mov r6, #0
    mov r0, r6
    str r1, [r4]
    rsb ip, ip, #0
    add r1, r4, #0x10
    mov r2, #0x28
    str r5, [r3]
    str ip, [r4, #4]
    bl func_02015ae4
    ldr r3, [pc, #0x38]
    mov r0, r6
    ldrh r2, [r3]
    add r1, r4, #0x40
    orr r2, r2, #0x800
    strh r2, [r3]
    ldrh r2, [r3]
    orr r2, r2, #0x80
    strh r2, [r3]
    bl func_02017080
    mov r0, r5
    add r1, r4, #0x40
    bl func_02017080
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x02129918, 0x021298f8, 0x021299d8)
    dcd 0x2ffffb0
    dcd 0x4000204
}

// rom: 0x20171ec func_020171ec
asm int func_020171ec(void* a, unsigned int b, int c, unsigned int d)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r8, r0
    mov r7, r1
    mov r6, r2
    mov r5, r3
    bl func_020172cc
    cmp r0, #0
    ldmlefd sp!, {r4, r5, r6, r7, r8, pc}
    mov r4, #0x400
_L2017210:
    mov r0, r4
    dcd REGW(0xfaffb527, 0xfbffb3ca, 0xfbffb433) // blx func_020046b9_unk
    mov r0, r8
    mov r1, r7
    mov r2, r6
    mov r3, r5
    bl func_020172cc
    cmp r0, #0
    bgt _L2017210
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x2017238 func_02017238
void func_02017238(void* self, unsigned int bits, int mode)
{
    ((void (*)(void*, unsigned int, int, unsigned int))func_020171ec)(self, bits, mode, 0);
}

// rom: 0x2017248 func_02017248
asm void func_02017248(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r1
    ldrh r1, [r7, #4]
    mov r6, r2
    mov r5, r3
    cmp r0, r1
    mvnne r0, #1
    ldmnefd sp!, {r3, r4, r5, r6, r7, pc}
    cmp r5, #0
    beq _L2017278
    bl func_02019730
    b _L201727c
_L2017278:
    bl func_02019704
_L201727c:
    mov r4, r0
    mov r0, #0
    strh r0, [r7, #4]
    cmp r6, #0
    beq _L2017294
    blx r6
_L2017294:
    mov r0, #0
    str r0, [r7]
    cmp r5, #0
    mov r0, r4
    beq _L20172b0
    bl func_02019744
    b _L20172b4
_L20172b0:
    bl func_02019718
_L20172b4:
    mov r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x20172bc func_020172bc
void func_020172bc(void* self, unsigned int bits, int mode)
{
    ((void (*)(void*, unsigned int, int, unsigned int))func_02017248)(self, bits, mode, 0);
}

// rom: 0x20172cc func_020172cc
asm int func_020172cc(void* a, unsigned int b, int c, unsigned int d)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    movs r6, r3
    mov sb, r0
    mov r8, r1
    mov r7, r2
    beq _L20172ec
    bl func_02019730
    b _L20172f0
_L20172ec:
    bl func_02019704
_L20172f0:
    mov r5, r0
    mov r0, sb
    mov r1, r8
    bl func_02016440
    movs r4, r0
    bne _L2017318
    cmp r7, #0
    beq _L2017314
    blx r7
_L2017314:
    strh sb, [r8, #4]
_L2017318:
    cmp r6, #0
    mov r0, r5
    beq _L201732c
    bl func_02019744
    b _L2017330
_L201732c:
    bl func_02019718
_L2017330:
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x2017338 func_02017338
void func_02017338(void* self, unsigned int bits, int mode)
{
    ((void (*)(void*, unsigned int, int, unsigned int))func_020172cc)(self, bits, mode, 0);
}

// rom: 0x2017348 func_02017348
extern "C" void func_02017348(void* arg0)
{
    func_020172bc(arg0, 0x02FFFFE0, (int)func_020173c4);
}

// rom: 0x2017364 func_02017364
asm void func_02017364(void* self)
{
    ldr r1, [pc, #0x8]
    ldr r2, [pc, #0x8]
    ldr ip, [pc, #0x8]
    bx ip
    dcd 0x2ffffe0
    dcd 0x2017380
    dcd 0x2017338
}

// rom: 0x2017380 func_02017380
asm void func_02017380(void)
{
    ldr r0, [pc, #0x30]
    ldrh r0, [r0]
    and r0, r0, #0xc
    mov r0, r0, asr #2
    cmp r0, #2
    ldreq r1, [pc, #0x20]
    ldreq r0, [r1]
    orreq r0, r0, #0x20000000
    streq r0, [r1]
    ldr r1, [pc, #0x14]
    ldrh r0, [r1]
    bic r0, r0, #0x800
    strh r0, [r1]
    bx lr
    dcd 0x4004010
    dcd 0x40001a4
    dcd 0x4000204
}

// rom: 0x20173c4 func_020173c4
asm void func_020173c4(void)
{
    ldr r1, [pc, #0xc]
    ldrh r0, [r1]
    orr r0, r0, #0x800
    strh r0, [r1]
    bx lr
    dcd 0x4000204
}

// rom: 0x20173dc func_020173dc
asm void func_020173dc(void)
{
    ldr r3, [pc, #0x48]
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    movne r0, #0x40
    bne _L2017410
    add r3, r3, #4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, [pc, #0x24]
    bxeq lr
    mov r0, #0x60
_L2017410:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x2ffffb0
    dcd 0xfffffffd
}

// rom: 0x2017434 func_02017434
asm void func_02017434(void)
{
    ldr r3, [pc, #0x24]
    cmp r0, #0x60
    addpl r3, r3, #4
    subpl r0, r0, #0x60
    submi r0, r0, #0x40
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x2ffffb0
}

// rom: 0x2017464 func_02017464
extern "C" void func_02017464(void) { unsigned char* p = (unsigned char*)REGW(0x0212991c, 0x021298fc, 0x021299dc); *(unsigned int*)(p + 0x18) += 1; }

// rom: 0x201747c func_0201747c
asm void func_0201747c(void)
{
    ldr ip, [r0]
    b _L2017490
_L2017484:
    cmp ip, r1
    bxeq lr
    ldr ip, [ip, #0x80]
_L2017490:
    cmp ip, #0
    beq _L20174a8
    ldr r3, [ip, #0x70]
    ldr r2, [r1, #0x70]
    cmp r3, r2
    bls _L2017484
_L20174a8:
    cmp ip, #0
    bne _L20174d4
    ldr r3, [r0, #4]
    mov r2, #0
    cmp r3, #0
    streq r1, [r0]
    strne r1, [r3, #0x80]
    str r3, [r1, #0x7c]
    str r2, [r1, #0x80]
    str r1, [r0, #4]
    bx lr
_L20174d4:
    ldr r2, [ip, #0x7c]
    cmp r2, #0
    streq r1, [r0]
    strne r1, [r2, #0x80]
    str r2, [r1, #0x7c]
    str ip, [r1, #0x80]
    str r1, [ip, #0x7c]
    bx lr
}

// rom: 0x20174f4 func_020174f4
asm void func_020174f4(void)
{
    ldr r2, [r0]
    cmp r2, #0
    beq _L2017520
    ldr r1, [r2, #0x80]
    str r1, [r0]
    cmp r1, #0
    movne r0, #0
    strne r0, [r1, #0x7c]
    moveq r1, #0
    streq r1, [r0, #4]
    streq r1, [r2, #0x78]
_L2017520:
    mov r0, r2
    bx lr
}

// rom: 0x2017528 func_02017528
asm void func_02017528(void)
{
    ldr ip, [r0]
    mov r2, ip
    cmp ip, #0
    beq _L2017574
_L2017538:
    cmp r2, r1
    ldr r3, [r2, #0x80]
    bne _L2017568
    cmp ip, r2
    ldr ip, [r2, #0x7c]
    streq r3, [r0]
    strne r3, [ip, #0x80]
    ldr r1, [r0, #4]
    cmp r1, r2
    streq ip, [r0, #4]
    strne ip, [r3, #0x7c]
    b _L2017574
_L2017568:
    mov r2, r3
    cmp r3, #0
    bne _L2017538
_L2017574:
    mov r0, r2
    bx lr
}

// rom: 0x201757c func_0201757c
asm OSMutexLink* func_0201757c(OSMutexQueue* queue)
{
    ldr r2, [r0]
    cmp r2, #0
    beq _L20175a4
    ldr r1, [r2, #0x10]
    str r1, [r0]
    cmp r1, #0
    movne r0, #0
    strne r0, [r1, #0x14]
    moveq r1, #0
    streq r1, [r0, #4]
_L20175a4:
    mov r0, r2
    bx lr
}

// rom: 0x20175ac func_020175ac
asm void func_020175ac(void)
{
    stmfd sp!, {r3, lr}
    ldr r1, [pc, #0x4c]
    mov ip, #0
    ldr lr, [r1, #0x24]
    mov r3, lr
    b _L20175cc
_L20175c4:
    mov ip, r3
    ldr r3, [r3, #0x68]
_L20175cc:
    cmp r3, #0
    beq _L20175e4
    ldr r2, [r3, #0x70]
    ldr r1, [r0, #0x70]
    cmp r2, r1
    blo _L20175c4
_L20175e4:
    cmp ip, #0
    ldreq r1, [pc, #0x14]
    streq lr, [r0, #0x68]
    streq r0, [r1, #0x24]
    ldrne r1, [ip, #0x68]
    strne r1, [r0, #0x68]
    strne r0, [ip, #0x68]
    ldmia sp!, {r3, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017608 func_02017608
asm void func_02017608(void)
{
    ldr r1, [pc, #0x3c]
    mov r2, #0
    ldr r1, [r1, #0x24]
    b _L2017620
_L2017618:
    mov r2, r1
    ldr r1, [r1, #0x68]
_L2017620:
    cmp r1, #0
    beq _L2017630
    cmp r1, r0
    bne _L2017618
_L2017630:
    cmp r2, #0
    ldreq r1, [r0, #0x68]
    ldreq r0, [pc, #0xc]
    streq r1, [r0, #0x24]
    ldrne r0, [r0, #0x68]
    strne r0, [r2, #0x68]
    bx lr
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017650 func_02017650
asm void func_02017650(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r5, [pc, #0xb0]
    ldr r0, [r5, #4]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrh r0, [r5, #0x1e]
    ldr r4, [pc, #0xa0]
    cmp r0, #0
    bne _L2017680
    bl func_02019768
    cmp r0, #0x12
    bne _L201768c
_L2017680:
    mov r0, #1
    strh r0, [r4]
    ldmia sp!, {r4, r5, r6, pc}
_L201768c:
    ldr r0, [r5, #8]
    ldr r6, [r0]
    bl func_02017b3c
    mov r5, r0
    cmp r6, r5
    cmpne r5, #0
    ldmeqfd sp!, {r4, r5, r6, pc}
    ldr r0, [r6, #0x64]
    cmp r0, #2
    beq _L20176c4
    mov r0, r6
    bl func_02017eb8
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
_L20176c4:
    ldr r0, [pc, #0x40]
    ldr r2, [r0]
    cmp r2, #0
    beq _L20176e0
    mov r0, r6
    mov r1, r5
    blx r2
_L20176e0:
    ldr r2, [r4, #0xc]
    cmp r2, #0
    beq _L20176f8
    mov r0, r6
    mov r1, r5
    blx r2
_L20176f8:
    ldr r1, [pc, #0xc]
    mov r0, r5
    str r5, [r1, #0x20]
    bl func_02017f04
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
    dcd REGW(0x02129938, 0x02129918, 0x021299f8)
}

// rom: 0x2017714 func_02017714
asm void func_02017714(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #8
    ldr r0, [pc, #0x104]
    ldr r1, [r0, #0xc]
    cmp r1, #0
    addne sp, sp, #8
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r3, #1
    ldr r2, [pc, #0xf0]
    str r3, [r0, #0xc]
    str r2, [r0, #8]
    ldr r1, [pc, #0xe8]
    mov r2, #0x10
    str r2, [r1, #0x70]
    mov r2, #0
    str r2, [r1, #0x6c]
    str r3, [r1, #0x64]
    str r2, [r1, #0x68]
    str r2, [r1, #0x74]
    ldr r2, [pc, #0xcc]
    str r1, [r0, #0x24]
    str r1, [r0, #0x20]
    cmp r2, #0
    ldrle r0, [pc, #0xc0]
    ldrgt r1, [pc, #0xc0]
    ldrgt r0, [pc, #0xc0]
    addgt r1, r1, #0x3f80
    subgt r0, r1, r0
    sub r3, r0, r2
    ldr r1, [pc, #0xac]
    ldr r0, [pc, #0xac]
    add r2, r1, #0x3f80
    sub r2, r2, r0
    ldr r1, [pc, #0x90]
    mov r4, #0
    str r2, [r1, #0x94]
    str r3, [r1, #0x90]
    ldr r0, [pc, #0x94]
    str r4, [r1, #0x98]
    str r0, [r2, #-8]
    ldr r2, [r1, #0x90]
    ldr r3, [pc, #0x88]
    ldr r0, [pc, #0x64]
    str r3, [r2]
    str r4, [r1, #0xa0]
    str r4, [r1, #0x9c]
    strh r4, [r0, #0x1c]
    strh r4, [r0, #0x1e]
    ldr r2, [pc, #0x70]
    ldr r1, [pc, #0x70]
    mov r0, r4
    str r2, [r1]
    bl func_02017da8
    ldr r5, [pc, #0x64]
    mov ip, #0xc8
    mov r2, r4
    ldr r1, [pc, #0x5c]
    ldr r3, [pc, #0x5c]
    mov r0, r5
    str ip, [sp]
    mov r4, #0x1f
    str r4, [sp, #4]
    bl OS_CreateThread
    mov r0, #0x20
    str r0, [r5, #0x70]
    mov r0, #1
    str r0, [r5, #0x64]
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
    dcd REGW(0x0212993c, 0x0212991c, 0x021299fc)
    dcd REGW(0x02129a08, 0x021299e8, 0x02129ac8)
    dcd 0x0
    dcd 0x2fe0a00
    dcd 0x2fe0000
    dcd 0x400
    dcd 0xfddb597d
    dcd 0x7bf9dd5b
    dcd REGW(0x02129938, 0x02129918, 0x021299f8)
    dcd 0x2ffffa0
    dcd REGW(0x02129948, 0x02129928, 0x02129a08)
    dcd 0x2017dd0
    dcd REGW(0x02129b90, 0x02129b70, 0x02129c50)
}

// rom: 0x2017860 OS_CreateThread
asm void OS_CreateThread(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov sb, r0
    mov r6, r1
    mov r8, r2
    mov r7, r3
    bl func_02019704
    mov r5, r0
    bl func_02017464
    str r0, [sb, #0x6c]
    ldr r0, [sp, #0x24]
    mov r4, #0
    str r0, [sb, #0x70]
    str r4, [sb, #0x64]
    str r4, [sb, #0x74]
    mov r0, sb
    bl func_020175ac
    mov r1, r6
    str r7, [sb, #0x94]
    str r4, [sb, #0x98]
    ldr r2, [sp, #0x20]
    ldr r0, [pc, #0x8c]
    sub r6, r7, r2
    str r6, [sb, #0x90]
    str r0, [r7, #-8]
    sub r2, r7, #8
    ldr r7, [pc, #0x7c]
    ldr r3, [sb, #0x90]
    mov r0, sb
    str r7, [r3]
    str r4, [sb, #0xa0]
    str r4, [sb, #0x9c]
    bl func_02017e4c
    str r8, [sb, #4]
    add r1, r6, #4
    ldr r2, [pc, #0x5c]
    mov r0, r4
    str r2, [sb, #0x3c]
    ldr r2, [sp, #0x20]
    sub r2, r2, #0xc
    bl func_02015ae4
    str r4, [sb, #0x84]
    str r4, [sb, #0x88]
    str r4, [sb, #0x8c]
    mov r0, sb
    mov r1, r4
    bl func_02017e44
    str r4, [sb, #0x78]
    str r4, [sb, #0x80]
    str r4, [sb, #0x7c]
    mov r0, r4
    add r1, sb, #0xa4
    mov r2, #0xc
    bl func_02015ae4
    str r4, [sb, #0xb0]
    mov r0, r5
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    dcd 0xfddb597d
    dcd 0x7bf9dd5b
    dcd 0x2017950
}

// rom: 0x2017950 OS_ExitThread
asm void OS_ExitThread(void)
{
    stmfd sp!, {r3, lr}
    bl func_02019704
    ldr r0, [pc, #0xc]
    mov r1, #0
    ldr r0, [r0, #0x20]
    bl func_02017970
    ldmia sp!, {r3, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017970 func_02017970
asm void func_02017970(unsigned long *, unsigned long)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r2, [pc, #0x44]
    mov r5, r0
    ldr r2, [r2, #0x14]
    mov r4, r1
    cmp r2, #0
    beq _L20179b4
    ldr r1, [pc, #0x30]
    bl func_02017e4c
    ldr r0, [r5]
    mov r1, #1
    orr r2, r0, #0x80
    stmia r5, {r2, r4}
    mov r0, r5
    str r1, [r5, #0x64]
    bl func_02017f04
    ldmia sp!, {r3, r4, r5, pc}
_L20179b4:
    mov r0, r4
    bl func_020179c8
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
    dcd 0x20179c8
}

// rom: 0x20179c8 func_020179c8
asm void func_020179c8(void)
{
    stmfd sp!, {r3, lr}
    ldr r1, [pc, #0x28]
    ldr r1, [r1, #8]
    ldr r3, [r1]
    ldr r2, [r3, #0xb4]
    cmp r2, #0
    beq _L20179f4
    mov r1, #0
    str r1, [r3, #0xb4]
    blx r2
    bl func_02019704
_L20179f4:
    bl func_02017a00
    ldmia sp!, {r3, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017a00 func_02017a00
asm void func_02017a00(void)
{
    stmfd sp!, {r4, lr}
    ldr r0, [pc, #0x4c]
    ldr r0, [r0, #8]
    ldr r4, [r0]
    bl func_02017de0
    mov r0, r4
    bl func_02018250
    ldr r0, [r4, #0x78]
    cmp r0, #0
    beq _L2017a30
    mov r1, r4
    bl func_02017528
_L2017a30:
    mov r0, r4
    bl func_02017608
    mov r1, #2
    add r0, r4, #0x9c
    str r1, [r4, #0x64]
    bl OS_WakeupThread
    bl func_02017e10
    bl func_02017b68
    bl func_02019dd4
    ldmia sp!, {r4, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017a5c func_02017a5c
asm void func_02017a5c(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r6, r0
    bl func_02019704
    ldr r1, [pc, #0x38]
    mov r4, r0
    ldr r0, [r1, #8]
    cmp r6, #0
    ldr r5, [r0]
    beq _L2017a90
    mov r0, r6
    mov r1, r5
    str r6, [r5, #0x78]
    bl func_0201747c
_L2017a90:
    mov r0, #0
    str r0, [r5, #0x64]
    bl func_02017650
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017aac OS_WakeupThread
asm void OS_WakeupThread(...)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    bl func_02019704
    ldr r1, [r7]
    mov r6, r0
    cmp r1, #0
    beq _L2017b08
    beq _L2017af8
    mov r5, #1
    mov r4, #0
_L2017ad4:
    mov r0, r7
    bl func_020174f4
    str r5, [r0, #0x64]
    str r4, [r0, #0x78]
    str r4, [r0, #0x80]
    str r4, [r0, #0x7c]
    ldr r0, [r7]
    cmp r0, #0
    bne _L2017ad4
_L2017af8:
    mov r0, #0
    str r0, [r7, #4]
    str r0, [r7]
    bl func_02017650
_L2017b08:
    mov r0, r6
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x2017b14 OS_WakeupThreadDirect
asm void OS_WakeupThreadDirect(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    bl func_02019704
    mov r1, #1
    mov r4, r0
    str r1, [r5, #0x64]
    bl func_02017650
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2017b3c func_02017b3c
asm void func_02017b3c(void)
{
    ldr r0, [pc, #0x20]
    ldr r0, [r0, #0x24]
    b _L2017b4c
_L2017b48:
    ldr r0, [r0, #0x68]
_L2017b4c:
    cmp r0, #0
    bxeq lr
    ldr r1, [r0, #0x64]
    cmp r1, #1
    bne _L2017b48
    bx lr
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017b68 func_02017b68
asm void func_02017b68(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    mov r4, r0
    bl func_02017650
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r4, pc}
}

// rom: 0x2017b84 OS_YieldThread
asm void OS_YieldThread(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r5, [pc, #0xa0]
    mov r7, #0
    mov r4, r7
    mov r8, r7
    ldr r6, [r5, #0x20]
    bl func_02019704
    ldr r1, [r5, #0x24]
    mov r5, r0
    mov r0, r7
    cmp r1, #0
    beq _L2017be0
    ldr r2, [r6, #0x70]
_L2017bb8:
    cmp r1, r6
    moveq r7, r0
    ldr r0, [r1, #0x70]
    cmp r2, r0
    moveq r4, r1
    mov r0, r1
    ldr r1, [r1, #0x68]
    addeq r8, r8, #1
    cmp r1, #0
    bne _L2017bb8
_L2017be0:
    cmp r8, #1
    ble _L2017bf0
    cmp r4, r6
    bne _L2017bfc
_L2017bf0:
    mov r0, r5
    bl func_02019718
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L2017bfc:
    cmp r7, #0
    ldreq r1, [r6, #0x68]
    ldreq r0, [pc, #0x24]
    streq r1, [r0, #0x24]
    ldrne r0, [r6, #0x68]
    strne r0, [r7, #0x68]
    ldr r0, [r4, #0x68]
    str r0, [r6, #0x68]
    str r6, [r4, #0x68]
    bl func_02017650
    mov r0, r5
    bl func_02019718
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017c34 OSi_NopStub_02017c34
asm void OSi_NopStub_02017c34(void)
{
    bx lr
}

// rom: 0x2017c38 func_02017c38
asm void func_02017c38(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r2, [pc, #0x94]
    mov r7, r0
    mov r6, r1
    ldr r8, [r2, #0x24]
    mov r4, #0
    bl func_02019704
    mov r5, r0
    b _L2017c64
_L2017c5c:
    mov r4, r8
    ldr r8, [r8, #0x68]
_L2017c64:
    cmp r8, #0
    beq _L2017c74
    cmp r8, r7
    bne _L2017c5c
_L2017c74:
    cmp r8, #0
    ldrne r0, [pc, #0x5c]
    cmpne r8, r0
    bne _L2017c94
    mov r0, r5
    bl func_02019718
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L2017c94:
    ldr r0, [r8, #0x70]
    cmp r0, r6
    beq _L2017cc8
    cmp r4, #0
    ldreq r1, [r7, #0x68]
    ldreq r0, [pc, #0x28]
    streq r1, [r0, #0x24]
    ldrne r0, [r7, #0x68]
    strne r0, [r4, #0x68]
    mov r0, r7
    str r6, [r7, #0x70]
    bl func_020175ac
    bl func_02017650
_L2017cc8:
    mov r0, r5
    bl func_02019718
    mov r0, #1
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
    dcd REGW(0x02129948, 0x02129928, 0x02129a08)
}

// rom: 0x2017ce0 OS_GetThreadPriority
asm void OS_GetThreadPriority(void)
{
    ldr r0, [r0, #0x70]
    bx lr
}

// rom: 0x2017ce8 func_02017ce8
asm void func_02017ce8(void)
{
    stmfd sp!, {r4, r5, lr}
    sub sp, sp, #0x34
    add r4, sp, #8
    mov r5, r0
    mov r0, r4
    bl func_02019054
    ldr r0, [pc, #0x74]
    ldr r0, [r0, #8]
    ldr r0, [r0]
    str r0, [sp, #4]
    bl func_02019704
    ldr r1, [pc, #0x64]
    ldr r2, [sp, #4]
    umull r1, ip, r5, r1
    mov r1, r1, lsr #6
    str r4, [r2, #0xb0]
    add r2, sp, #4
    mov r5, r0
    str r2, [sp]
    ldr r3, [pc, #0x48]
    mov r0, r4
    mov r2, ip, lsr #6
    orr r1, r1, ip, lsl #26
    bl func_0201918c
    ldr r0, [sp, #4]
    cmp r0, #0
    beq _L2017d6c
    mov r4, #0
_L2017d58:
    mov r0, r4
    bl func_02017a5c
    ldr r0, [sp, #4]
    cmp r0, #0
    bne _L2017d58
_L2017d6c:
    mov r0, r5
    bl func_02019718
    add sp, sp, #0x34
    ldmia sp!, {r4, r5, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
    dcd 0x82ea
    dcd 0x2017d88
}

// rom: 0x2017d88 func_02017d88
asm void func_02017d88(void** queue)
{
    ldr r2, [r0]
    mov r1, #0
    str r1, [r0]
    ldr ip, [pc, #0x8]
    mov r0, r2
    str r1, [r2, #0xb0]
    bx ip
    dcd 0x2017b14
}

// rom: 0x2017da8 func_02017da8
asm void func_02017da8(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    bl func_02019704
    ldr r1, [pc, #0x10]
    ldr r4, [r1, #0x28]
    str r5, [r1, #0x28]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017dd0 func_02017dd0
extern "C" void func_02017dd0(void)
{
    ((void (*)(void))func_020196f0)();
    for (;;)
        ((void (*)(void))func_02019e64)();
}

// rom: 0x2017de0 func_02017de0
asm void func_02017de0(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    ldr r1, [pc, #0x1c]
    ldr r3, [r1, #4]
    cmn r3, #1
    addlo r2, r3, #1
    movlo r4, r3
    strlo r2, [r1, #4]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r4, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017e10 func_02017e10
asm void func_02017e10(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    ldr r1, [pc, #0x20]
    mov r4, #0
    ldr r3, [r1, #4]
    cmp r3, #0
    subne r2, r3, #1
    movne r4, r3
    strne r2, [r1, #4]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r4, pc}
    dcd REGW(0x0212991c, 0x021298fc, 0x021299dc)
}

// rom: 0x2017e44 func_02017e44
asm void func_02017e44(void)
{
    str r1, [r0, #0xb4]
    bx lr
}

// rom: 0x2017e4c func_02017e4c
asm void func_02017e4c(void)
{
    add r1, r1, #4
    str r1, [r0, #0x40]
    str r2, [r0, #0x44]
    sub r2, r2, #0x40
    tst r2, #4
    subne r2, r2, #4
    str r2, [r0, #0x38]
    ands r1, r1, #1
    movne r1, #0x3f
    moveq r1, #0x1f
    str r1, [r0]
    mov r1, #0
    str r1, [r0, #4]
    str r1, [r0, #8]
    str r1, [r0, #0xc]
    str r1, [r0, #0x10]
    str r1, [r0, #0x14]
    str r1, [r0, #0x18]
    str r1, [r0, #0x1c]
    str r1, [r0, #0x20]
    str r1, [r0, #0x24]
    str r1, [r0, #0x28]
    str r1, [r0, #0x2c]
    str r1, [r0, #0x30]
    str r1, [r0, #0x34]
    str r1, [r0, #0x3c]
    bx lr
}

// rom: 0x2017eb8 func_02017eb8
asm void func_02017eb8(void)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, [pc, #0x38]
    blx r1
    ldmia sp!, {r0, lr}
    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    mov r0, #0xd3
    msr cpsr_c, r0
    str sp, [r1, #0x40]
    msr cpsr_c, r2
    mov r0, #1
    stmia r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr}
    add r0, pc, #8
    str r0, [r1, #0x3c]
    mov r0, #0
    bx lr
    dcd 0x200eec8
}

// rom: 0x2017f04 func_02017f04
asm void func_02017f04(void)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, [pc, #0x48]
    blx r1
    ldmia sp!, {r0, lr}
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1
    ldr r1, [r0], #4
    msr spsr_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr} ^
    mov r0, r0
    stmfd sp!, {r0, r1}
    ldr r0, [pc, #0x14]
_L2017f48:
    ldr r1, [r0]
    ands r1, r1, #0x8000
    bne _L2017f48
    ldmia sp!, {r0, r1}
    subs pc, lr, #4
    dcd 0x200ef08
    dcd 0x4000280
}

// rom: 0x2017f64 func_02017f64
asm void func_02017f64(void)
{
    stmfd sp!, {r4, lr}
    ldr r4, [pc, #0x24]
    ldr r0, [r4, #4]
    cmn r0, #1
    ldmnefd sp!, {r4, pc}
    ldr r0, [pc, #0x18]
    str r0, [r4, #4]
    bl func_02017f9c
    ldr r1, [r4, #4]
    orr r0, r1, r0
    str r0, [r4, #4]
    ldmia sp!, {r4, pc}
    dcd REGW(0x020dfb9c, 0x020dfb7c, 0x020dfc5c)
    dcd 0x1800004
}

// rom: 0x2017f9c func_02017f9c
asm unsigned int func_02017f9c(void)
{
    stmfd sp!, {r3, lr}
    bl func_020197d8
    ldr r1, [pc, #0x4]
    ldr r0, [r1, r0, lsl #2]
    ldmia sp!, {r3, pc}
    dcd REGW(0x020cd26c, 0x020cd24c, 0x020cd288)
}

// rom: 0x2017fb4 func_02017fb4
asm void func_02017fb4(void)
{
    stmfd sp!, {r3, lr}
    bl func_02017f64
    tst r0, #0x10000000
    movne r0, #1
    moveq r0, #0
    ldmia sp!, {r3, pc}
}

// rom: 0x2017fcc func_02017fcc
asm void func_02017fcc(void)
{
    mov r0, #1
    bx lr
}

// rom: 0x2017fd4 func_02017fd4
asm void func_02017fd4(void)
{
    mov r3, #0
    str r3, [r0, #4]
    str r3, [r0]
    str r3, [r0, #0xc]
    str r3, [r0, #8]
    str r1, [r0, #0x10]
    str r2, [r0, #0x14]
    str r3, [r0, #0x18]
    str r3, [r0, #0x1c]
    bx lr
}

// rom: 0x2017ffc func_02017ffc
asm int func_02017ffc(void* queue, void* message, int flags)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r5, r0
    mov r4, r1
    mov r7, r2
    bl func_02019704
    ldr r2, [r5, #0x1c]
    ldr r1, [r5, #0x14]
    mov r6, r0
    cmp r1, r2
    bgt _L2018058
    and r7, r7, #1
_L2018028:
    cmp r7, #0
    bne _L2018040
    mov r0, r6
    bl func_02019718
    mov r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L2018040:
    mov r0, r5
    bl func_02017a5c
    ldr r2, [r5, #0x1c]
    ldr r1, [r5, #0x14]
    cmp r1, r2
    ble _L2018028
_L2018058:
    ldr r0, [r5, #0x18]
    add r0, r0, r2
    bl a5_alloc
    ldr r2, [r5, #0x10]
    add r0, r5, #8
    str r4, [r2, r1, lsl #2]
    ldr r1, [r5, #0x1c]
    add r1, r1, #1
    str r1, [r5, #0x1c]
    bl OS_WakeupThread
    mov r0, r6
    bl func_02019718
    mov r0, #1
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
