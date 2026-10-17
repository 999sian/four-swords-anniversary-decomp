#include "region.h"
extern void __init_atexit(void);
extern void HaltForever(void);
extern void NitroMain(void);

/* NitroSDK-style ARM9 start-up code.  ROM range 0x02004800..0x02005084 (15 functions).
   Owner: crt0 slice.  dsd/arm9/delinks.txt carves this unit as
   .text 0x02004800..0x02005084.

   Functions appear in ROM order, because mwcc's per-TU register allocation and
   dead-store elimination depend on the rest of the translation unit - the same
   body compiled next to different neighbours is not guaranteed to give the
   same bytes.  The unit holds: Entry (the crt0 entry point), the halt stub,
   CpuFill32, the CP15 control and protection-unit setup, the autoload-list
   machinery (region decompress, list append, list call, bss/ITCM copy), the
   word fill/copy primitives and the autoload callbacks.  The ITCM code stubs
   (data-as-code at 0x02004fc8/0x02005008/0x02005030) also live inside this
   .text range; Entry copies them to 0x01FF8000 and calls them. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* Callees outside this translation unit. */
extern void func_0200de04(void);      /* 0x0200de04 */
extern void func_0200c4d0(void);      /* 0x0200c4d0 */
extern void func_02005484(void);      /* 0x02005484 (Thumb: spin) */
void AppendCtorList(const u32* list);
void DecompressRegion(void* header);

/* ------------------------------------------------------- 0x02004800 Entry */
void init_cp15(void);
void init_cp15_mpu_regions(void);
void CpuFill32(u32 value, void* dst, u32 size);
void CpuFill(void* dst, u32 value, u32 size);
void CpuCopy(void* dst, const void* src, u32 size);
void SetupModuleRegions(void);
void CallCtorList(void);
void _start_AutoloadDoneCallback(void* info1, void* info2);
void HaltForever(void);
void __init_atexit(void);
int IsDSiMode(void);


// rom: 0x02004800 Entry
asm void _start(void)
{
    mov ip, #0x4000000
    str ip, [ip, #0x208]
    bl init_cp15
    mov r0, #0
    ldr r1, =0x2ffff80
    ldr r2, =0x68
    bl CpuFill32
    mov r0, #0
    ldr r1, =0x2fffff0
    ldr r2, =0x10
    bl CpuFill32
    mov r0, #0
    ldr r1, =0x2000620
    ldr r2, =0x39e0
    bl CpuFill32
    ldr r1, =0x2fffc40
    ldrh r2, [r1]
    cmp r2, #0
    moveq r2, #1
    streqh r2, [r1]
    ldr r1, =0x2005008
    ldr r2, =0x1ff8000
    add r3, r2, #0x28
_L200485c:
    ldr r0, [r1], #4
    str r0, [r2], #4
    cmp r2, r3
    blt _L200485c
    ldr r0, =0x2fffc28
    mov r1, #1
    strh r1, [r0]
    ldr r0, =0x2fffc24
    ldr r1, =0x2fffc26
    ldr r2, =0x1ff8000
    blx r2
    bl IsDSiMode
    bne _L20048f0
    ldr r1, =0x2004fc8
    ldr r2, =0x1ff8000
    add r3, r2, #0x1c
_L200489c:
    ldr r0, [r1], #4
    str r0, [r2], #4
    cmp r2, r3
    blt _L200489c
    ldr r0, =0x2fffc28
    mov r1, #4
    ldr r2, =0x1ff8000
    blx r2
    bl IsDSiMode
    bne _L20048f0
    ldr r1, =0x2005030
    ldr r2, =0x1ff8000
    add r2, r2, #0x1c
    mov r3, #0x34
_L20048d4:
    subs r3, r3, #4
    ldr r0, [r1, r3]
    str r0, [r2, r3]
    bgt _L20048d4
    mov r0, #1
    mov r1, #8
    blx r2
_L20048f0:
    bl init_cp15_mpu_regions
    mov r0, #0x13
    msr cpsr_c, r0
    ldr r1, =0x2fe0000
    add r1, r1, #0x4000
    sub sp, r1, #0x40
    sub r1, sp, #0x40
    mov r0, #0x12
    msr cpsr_c, r0
    sub sp, r1, #4
    tst sp, #4
    subeq sp, sp, #4
    ldr r0, =0x400
    sub r1, r1, r0
    mov r0, #0x1f
    msr cpsr_fsxc, r0
    sub sp, r1, #4
    tst sp, #4
    subne sp, sp, #4
    mov r0, #0
    ldr r1, =0x2fe0000
    mov r2, #0x4000
    bl CpuFill32
    mov r1, #0
    ldr r0, =0x5000000
    mov r2, #0x400
    bl CpuFill
    ldr r0, =0x7000000
    mov r2, #0x400
    bl CpuFill
    bl SetupModuleRegions
    mov r1, #0
    ldr r3, =0x2004fe4
    ldr r0, [r3, #0xc]
    ldr r2, [r3, #0x10]
    subs r2, r2, r0
    blgt CpuFill
    ldr r1, =0x2fe0000
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    ldr r0, =0x1ff80f0
    str r0, [r1]
    bl IsDSiMode
    blne HaltForever
    bl func_0200de04
    bl __init_atexit
    bl func_0200c4d0
    bl CallCtorList
    ldr r1, =0x4000006
_L20049b4:
    ldrh r0, [r1]
    cmp r0, #0
    bne _L20049b4
    ldr r1, =NitroMain
    ldr lr, =0xffff0000
    bx r1
}

/* ------------------------------------------------- 0x02004a28 halt stub */

extern void Thumb_02005484(void);     /* lcf alias: func_02005484 with the Thumb bit (0x02005485) */
// rom: 0x02004a28 func_02004a28
void HaltForever(void)
{
    Thumb_02005484();
}

/* ------------------------------------------------ 0x02004a34 word fill */

// rom: 0x02004a34 CpuFill32
asm void CpuFill32(register u32 value, register void* dst, register u32 size)
{
    add ip, r1, r2
_L2004a38:
    cmp r1, ip
    strlt r0, [r1], #4
    blt _L2004a38
    bx lr
}

/* ------------------------------------------- 0x02004a48 CP15 control word */

// rom: 0x02004a48 InitCp15Control
asm void init_cp15(void)
{
    mrc p15, 0, r0, c1, c0, 0
    tst r0, #1
    beq _L2004a88
    tst r0, #4
    beq _L2004a80
    mov r1, #0
_L2004a60:
    mov r2, #0
_L2004a64:
    orr r3, r1, r2
    mcr p15, 0, r3, c7, c10, 2
    add r2, r2, #0x20
    cmp r2, #0x400
    blt _L2004a64
    adds r1, r1, #0x40000000
    bne _L2004a60
_L2004a80:
    mov r1, #0
    mcr p15, 0, r1, c7, c10, 4
_L2004a88:
    ldr r1, =0xf9005
    bic r0, r0, r1
    ldr r1, =0x2078
    orr r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0
    mov r1, #0x20
    mcr p15, 0, r1, c9, c1, 1
    ldr r1, =0x2fe0000
    orr r1, r1, #0xa
    mcr p15, 0, r1, c9, c1, 0
    mov r1, #0x50000
    orr r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
}

/* -------------------------------------- 0x02004acc CP15 protection regions */

// rom: 0x02004acc InitProtectionUnit
asm void init_cp15_mpu_regions(void)
{
    mov ip, lr
    ldr r0, =0x4000033
    mcr p15, 0, r0, c6, c0, 0
    ldr r0, =0x2fe0000
    orr r0, r0, #0x1b
    mcr p15, 0, r0, c6, c4, 0
    ldr r0, =0x100002f
    mcr p15, 0, r0, c6, c5, 0
    ldr r0, =0xffff001d
    mcr p15, 0, r0, c6, c6, 0
    bl IsDSiMode
    bne _L2004b48
    ldr r0, =0x2000031
    mcr p15, 0, r0, c6, c1, 0
    ldr r0, =0x2f80025
    mcr p15, 0, r0, c6, c2, 0
    ldr r0, =0x8000035
    mcr p15, 0, r0, c6, c3, 0
    ldr r0, =0x2ffc01b
    mcr p15, 0, r0, c6, c7, 0
    mov r0, #0x4a
    mcr p15, 0, r0, c2, c0, 1
    mov r0, #0x4a
    mcr p15, 0, r0, c2, c0, 0
    mov r0, #0xa
    mcr p15, 0, r0, c3, c0, 0
    ldr r0, =0x5101011
    mcr p15, 0, r0, c5, c0, 3
    ldr r0, =0x15111011
    mcr p15, 0, r0, c5, c0, 2
    b _L2004b90
_L2004b48:
    ldr r0, =0x2000031
    mcr p15, 0, r0, c6, c1, 0
    ldr r0, =0x27ff017
    mcr p15, 0, r0, c6, c2, 0
    ldr r0, =0x8000035
    mcr p15, 0, r0, c6, c3, 0
    ldr r0, =0x2fff017
    mcr p15, 0, r0, c6, c7, 0
    mov r0, #0x42
    mcr p15, 0, r0, c2, c0, 1
    mov r0, #0x42
    mcr p15, 0, r0, c2, c0, 0
    mov r0, #2
    mcr p15, 0, r0, c3, c0, 0
    ldr r0, =0x5101011
    mcr p15, 0, r0, c5, c0, 3
    ldr r0, =0x15111111
    mcr p15, 0, r0, c5, c0, 2
_L2004b90:
    mrc p15, 0, r0, c1, c0, 0
    ldr r1, =0x5005
    orr r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0
    mov r1, #0
    mcr p15, 0, r1, c7, c6, 0
    mcr p15, 0, r1, c7, c5, 0
    bx ip
}

/* ------------------------------- 0x02004be8 bss copy / autoload handling */

// rom: 0x02004be8 func_02004be8
asm void SetupModuleRegions(void)
{
    stmdb sp!, {lr}
    ldr r1, [pc, #0x180]
    ldr r0, [r1, #0x14]
    bl DecompressRegion
    ldr r0, [pc, #0x174]
    ldr ip, [r0]
    ldr r3, [r0, #4]
    ldr r1, [r0, #8]
_L2004c08:
    cmp ip, r3
    bge _L2004c98
    stmdb sp!, {r3}
    ldr r0, [ip], #4
    ldr r2, [ip], #4
    stmdb sp!, {r0}
    bl CpuCopy
    stmfd sp!, {r0, r1}
    ldr r0, [ip], #4
    stmdb sp!, {ip}
    bl AppendCtorList
    ldmia sp!, {ip}
    ldmia sp!, {r0}
    mov r1, #0
    ldr r2, [ip], #4
    bl CpuFill
    ldmia sp!, {r1, r2}
    mov r3, #0x1000000
    cmp r2, r3
    movge r3, #0x2000000
    cmpge r3, r2
    bgt _L2004c90
    ldr r3, [pc, #0x110]
    cmp r2, r3
    addge r3, r3, #0x4000
    cmpge r3, r2
    bgt _L2004c90
    bic r2, r2, #0x1f
_L2004c78:
    cmp r2, r0
    bge _L2004c90
    mcr p15, 0, r2, c7, c14, 1
    mcr p15, 0, r2, c7, c5, 1
    add r2, r2, #0x20
    b _L2004c78
_L2004c90:
    ldmia sp!, {r3}
    b _L2004c08
_L2004c98:
    bl IsDSiMode
    bne _L2004d5c
    ldr r1, [pc, #0xd4]
    ldr r0, [r1]
    cmp r0, #0
    beq _L2004d5c
    ldr r1, [pc, #0xc8]
    ldr r0, [r1, #0xc]
    bl DecompressRegion
    ldr r0, [pc, #0xbc]
    ldr ip, [r0]
    ldr r3, [r0, #4]
    ldr r1, [r0, #8]
_L2004ccc:
    cmp ip, r3
    bge _L2004d5c
    stmdb sp!, {r3}
    ldr r0, [ip], #4
    ldr r2, [ip], #4
    stmdb sp!, {r0}
    bl CpuCopy
    stmfd sp!, {r0, r1}
    ldr r0, [ip], #4
    stmdb sp!, {ip}
    bl AppendCtorList
    ldmia sp!, {ip}
    ldmia sp!, {r0}
    mov r1, #0
    ldr r2, [ip], #4
    bl CpuFill
    ldmia sp!, {r1, r2}
    mov r3, #0x1000000
    cmp r2, r3
    movge r3, #0x2000000
    cmpge r3, r2
    bgt _L2004d54
    ldr r3, [pc, #0x4c]
    cmp r2, r3
    addge r3, r3, #0x4000
    cmpge r3, r2
    bgt _L2004d54
    bic r2, r2, #0x1f
_L2004d3c:
    cmp r2, r0
    bge _L2004d54
    mcr p15, 0, r2, c7, c14, 1
    mcr p15, 0, r2, c7, c5, 1
    add r2, r2, #0x20
    b _L2004d3c
_L2004d54:
    ldmia sp!, {r3}
    b _L2004ccc
_L2004d5c:
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    ldr r0, [pc, #0x8]
    ldr r1, [pc, #0x10]
    ldmia sp!, {lr}
    b _start_AutoloadDoneCallback
    dcd 0x2004fe4
    dcd 0x2fe0000
    dcd 0x2ffe1cc
    dcd 0x2004fb0
}

/* ------------------------------------------- 0x02004d84 list append */

// rom: 0x02004d84 func_02004d84
asm void AppendCtorList(register const u32* list)
{
    cmp r0, #0
    bxeq lr
    ldr r1, =0x2fe0000
    add r1, r1, #0x4000
    sub r1, r1, #0x40
    sub r1, r1, #0x40
    ldr r2, =0x400
    sub r1, r1, r2
    add r1, r1, #4
_L2004da8:
    ldr r2, [r1]
    cmp r2, #0
    addne r1, r1, #4
    bne _L2004da8
_L2004db8:
    ldr r2, [r0], #4
    str r2, [r1], #4
    cmp r2, #0
    bne _L2004db8
    bx lr
}

/* --------------------------------------------- 0x02004dd4 list call */

// rom: 0x02004dd4 func_02004dd4
asm void CallCtorList(void)
{
    stmdb sp!, {lr}
    ldr r1, =0x2fe0000
    add r1, r1, #0x4000
    sub r1, r1, #0x40
    sub r1, r1, #0x40
    ldr r2, =0x400
    sub r1, r1, r2
    add r1, r1, #4
_L2004df4:
    ldr r0, [r1]
    cmp r0, #0
    beq _L2004e18
    stmdb sp!, {r1}
    blx r0
    ldmia sp!, {r1}
    mov r0, #0
    str r0, [r1], #4
    b _L2004df4
_L2004e18:
    ldmia sp!, {lr}
    bx lr
}

/* --------------------------------------- 0x02004e28 region decompressor */

// rom: 0x02004e28 func_02004e28
asm void DecompressRegion(void* header)
{
    cmp r0, #0
    beq _L2004ed8
    stmfd sp!, {r4, r5, r6, r7, r8}
    ldmdb r0, {r1, r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
_L2004e4c:
    cmp r3, r1
    ble _L2004eb4
    ldrb r5, [r3, #-1]!
    mov r6, #8
_L2004e5c:
    subs r6, r6, #1
    blt _L2004e4c
    tst r5, #0x80
    bne _L2004e7c
    ldrb r0, [r3, #-1]!
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    b _L2004ea8
_L2004e7c:
    ldrb ip, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, ip, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #2
    add ip, ip, #0x20
_L2004e94:
    ldrb r0, [r2, r7]
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    subs ip, ip, #0x10
    bge _L2004e94
_L2004ea8:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt _L2004e5c
_L2004eb4:
    mov r0, #0
    bic r3, r1, #0x1f
_L2004ebc:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r3, c7, c5, 1
    mcr p15, 0, r3, c7, c14, 1
    add r3, r3, #0x20
    cmp r3, r4
    blt _L2004ebc
    ldmia sp!, {r4, r5, r6, r7, r8}
_L2004ed8:
    bx lr
}

/* ------------------------------------------------ 0x02004edc callbacks */

// rom: 0x02004edc AutoloadCallback
void _start_AutoloadDoneCallback(void* info1, void* info2) {
    (void)info1;
    (void)info2;
}

// rom: 0x02004ee0 func_02004ee0
void __init_atexit(void) {
}

// rom: 0x02004ee4 func_02004ee4
void __init_super_exit(void) {
}

// rom: 0x02004ee8 func_02004ee8
int IsDSiMode(void) {
    return (*(volatile u8*)0x04004000 & 3) == 1;
}

/* ------------------------------------------ 0x02004f08 word copy / fill */

// rom: 0x02004f08 CpuCopy
asm void CpuCopy(register void* dst, register const void* src, register u32 size)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
    bics r3, r2, #0x1f
    beq _L2004f28
    add r3, r0, r3
_L2004f18:
    ldmia r1!, {r4, r5, r6, r7, r8, sb, r10, r11}
    stmia r0!, {r4, r5, r6, r7, r8, sb, r10, r11}
    cmp r3, r0
    bgt _L2004f18
_L2004f28:
    tst r2, #0x10
    ldmneia r1!, {r4, r5, r6, r7}
    stmneia r0!, {r4, r5, r6, r7}
    tst r2, #8
    ldmneia r1!, {r4, r5}
    stmneia r0!, {r4, r5}
    tst r2, #4
    ldmneia r1!, {r4}
    stmneia r0!, {r4}
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
    bx lr
}

// rom: 0x02004f54 CpuFill
asm void CpuFill(register void* dst, register u32 value, register u32 size)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
    mov r4, r1
    mov r5, r1
    mov r6, r1
    mov r7, r1
    mov r8, r1
    mov sb, r1
    mov r10, r1
    mov r11, r1
    bics r3, r2, #0x1f
    beq _L2004f90
    add r3, r0, r3
_L2004f84:
    stmia r0!, {r4, r5, r6, r7, r8, sb, r10, r11}
    cmp r3, r0
    bgt _L2004f84
_L2004f90:
    tst r2, #0x10
    stmneia r0!, {r4, r5, r6, r7}
    tst r2, #8
    stmneia r0!, {r4, r5}
    tst r2, #4
    stmneia r0!, {r4}
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
    bx lr
}

// ROM tail: embedded autoload table, ITCM helpers, and ModuleParams.
asm void __crt0_tail(void)
{
    dcd 0x02404784
    dcd 0x02404794
    dcd 0x02400004
    dcd 0
    dcd 0xDEC01463
    dcd 0x6314C0DE

_L2004fc8:
    ldrh r2, [r0]
    cmp r1, r2
    bxeq lr
    mov r3, #0x10
_L2004fd8:
    subs r3, r3, #1
    bne _L2004fd8
    b _L2004fc8

    dcd REGW(0x021275e0, 0x021275c0, 0x021276a0)
    dcd REGW(0x02127600, 0x021275e0, 0x021276c0)
    dcd REGW(0x02127280, 0x02127260, 0x02127340)
    dcd REGW(0x02127280, 0x02127260, 0x02127340)
    dcd REGW(0x021870c0, 0x021870a0, 0x02187180)
    dcd 0
    dcd 0x05057534
    dcd 0xDEC00621
    dcd 0x2106C0DE

    ldrh r2, [r1]
    ldrh r3, [r0]
_L2005010:
    add r3, r3, #1
    strh r3, [r0]
    ldrh ip, [r1]
    cmp r2, ip
    beq _L2005010
    add r3, r3, #1
    strh r3, [r0]
    bx lr

    cmp r0, #0
    ldr r3, [pc, #0x24]
    ldrh r0, [r3]
    biceq r2, r0, #1
    orrne r2, r0, #1
    cmp r0, r2
    and r0, r0, #1
    bxeq lr
    strh r2, [r3]
_L2005054:
    subs r1, r1, #4
    bge _L2005054
    bx lr
    dcd 0x04004004

    dcd 0
    dcd 0
    dcd 0
    dcd 0
    dcd 0x900
    dcd 1
    dcd 0xDEC08133
    dcd 0x3381C0DE
}
