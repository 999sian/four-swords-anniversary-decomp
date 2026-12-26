typedef unsigned int u32;
typedef signed int s32;

/* ARM9i C implementations and unresolved instruction references.
 * Existing native C implementations remain in their original translation units.
 * External symbols carry regional addresses through the native linker registry.
 * Only the final three DCD entries are data: the original literal-pool slots. */

#if FUNCTION == 409
void func_02019dd4(void);
void func_02015ae4(void);
void func_0200de4c(void);
void func_0200de64(void);
void ARM9i_VerifyHmac(void);
extern unsigned char data_0218abc4[];
extern unsigned char data_021bfbfc[];
extern unsigned char data_021bfb98[];

/* rom: 0x0218b0e4; 0x2a0 instruction bytes followed by 3 literal words. */
asm void ARM9i_InitCacheLayout(void)
{
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0x80
    mov r7, r1
    ldr r5, [r7, #0x204]
    mov r9, #0x14
    mul r1, r5, r9
    add r6, r1, #0xff
    ldr r4, [r7, #0x200]
    ldr r8, [r7, #0x1fc]
    mov r10, #0x600
    add r1, r2, #0x1f
    add r8, r8, #0x1f
    mov r2, r4, lsl #5
    bic r1, r1, #0x1f
    bic r12, r8, #0x1f
    add r11, r2, #0x1f
    add r2, r1, r3
    mov r8, r0
    add r3, r1, r12
    bic r0, r11, #0x1f
    add r0, r3, r0
    add r6, r6, #0x500
    rsb r10, r10, #0
    and r6, r6, r10
    mov r6, r6, lsl #2
    add r6, r6, #0x1f
    bic r6, r6, #0x1f
    add r10, r0, r6
    add r6, r10, #0x200
    bic r11, r2, #0x1f
    add r2, r6, #0x60
    str r3, [r8, #0x60]
    str r1, [r8, #0x5c]
    str r0, [r8, #0x64]
    str r10, [r8, #0x68]
    str r6, [r8, #0x6c]
    cmp r2, r11
    bls L_0218b188
    bl func_02019dd4
    add sp, sp, #0x80
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
L_0218b188:
    mov r6, #0
    mov r0, r6
    sub r2, r2, r1
    bl func_02015ae4
    ldr r2, [r7, #0x1e0]
    ldr r1, [r7, #0x1e4]
    ldr r0, [r7, #0x1e8]
    ldr r10, [r7, #0x1ec]
    ldr lr, [r7, #0x1f0]
    ldr r12, [r7, #0x1f4]
    ldr r3, [r7, #0x1f8]
    ldr r11, [r7, #0x1fc]
    str r2, [r8]
    ldr r2, [sp, #0xa8]
    str r1, [r8, #4]
    ldr r1, [sp, #0xac]
    str r0, [r8, #8]
    ldr r0, [sp, #0xb0]
    str r10, [r8, #0xc]
    mov r10, #4
    str lr, [r8, #0x10]
    mov lr, #0x20
    str r3, [r8, #0x18]
    str r2, [r8, #0x34]
    str r0, [r8, #0x30]
    str r12, [r8, #0x14]
    str r11, [r8, #0x1c]
    str r4, [r8, #0x20]
    str r5, [r8, #0x24]
    str r10, [r8, #0x28]
    str lr, [r8, #0x2c]
    str r1, [r8, #0x38]
    ldr r3, [pc, #0x174]
    add r2, sp, #0x40
    add r0, sp, #0
    b L_0218b230
L_0218b218:
    ldrb r1, [r3, r6]
    eor r4, r1, #0x36
    eor r1, r1, #0x5c
    strb r4, [r2, r6]
    strb r1, [r0, r6]
    add r6, r6, #1
L_0218b230:
    cmp r6, #0x40
    blt L_0218b218
    ldr r4, [pc, #0x148]
    mov r0, r4
    bl func_0200de4c
    ldr r6, [pc, #0x140]
    mov r0, r6
    bl func_0200de4c
    mov r0, r4
    mov r4, #0x40
    add r1, sp, #0x40
    mov r2, r4
    bl func_0200de64
    mov r0, r6
    mov r2, r4
    add r1, sp, #0
    bl func_0200de64
    ldr r0, [r8, #0x30]
    ldr r1, [r8, #0x5c]
    ldr r2, [r8, #0x18]
    ldr r3, [r8, #0x1c]
    ldr r4, [r8, #0x34]
    blx r4
    ldr r1, [r8, #0x5c]
    ldr r2, [r8, #0x1c]
    add r0, r7, #0x328
    bl ARM9i_VerifyHmac
    ldr r4, [r8, #0x68]
    mov r6, #0
    mvn r1, #0
    b L_0218b2d4
L_0218b2ac:
    sub r0, r6, #1
    add r0, r4, r0, lsl #4
    str r0, [r4, r6, lsl #4]
    ldr r3, [r8, #0x60]
    ldr r2, [r8, #0x20]
    add r0, r4, r6, lsl #4
    mla r2, r6, r2, r3
    str r2, [r0, #0xc]
    str r1, [r0, #4]
    add r6, r6, #1
L_0218b2d4:
    ldr r0, [r8, #0x2c]
    cmp r6, r0
    blo L_0218b2ac
    mul r1, r5, r9
    ldr r2, [r8, #0x68]
    mov r0, #0
    str r0, [r2]
    ldr r2, [r8, #0x2c]
    ldr r3, [r8, #0x68]
    sub r2, r2, #1
    add r3, r3, r2, lsl #4
    add r1, r1, #0xff
    add r2, r1, #0x500
    sub r1, r0, #0x600
    str r3, [r8, #0x4c]
    str r0, [r8, #0x44]
    str r0, [r8, #0x48]
    and r6, r2, r1
    ldr r5, [r8, #0x6c]
    mvn r3, #0
    b L_0218b350
L_0218b328:
    add r4, r0, #1
    mul r1, r0, r9
    mla r2, r4, r9, r5
    str r2, [r5, r1]
    add r2, r5, r1
    str r3, [r2, #4]
    ldr r1, [r8, #0x64]
    mla r1, r0, r6, r1
    mov r0, r4
    str r1, [r2, #0x10]
L_0218b350:
    ldr r1, [r8, #0x28]
    cmp r0, r1
    blo L_0218b328
    sub r0, r1, #1
    mul r1, r0, r9
    ldr r2, [r8, #0x6c]
    mov r0, #0
    str r2, [r8, #0x58]
    str r0, [r2, r1]
    str r0, [r8, #0x50]
    str r0, [r8, #0x54]
    add sp, sp, #0x80
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    dcd data_0218abc4
    dcd data_021bfbfc
    dcd data_021bfb98
}
#endif

#if FUNCTION == 410
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc20(u32 a, u32 b, u32 c)
{
    __asm__ volatile ("swi 0x20" : : "r"(a), "r"(b), "r"(c) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 411
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
s32 ARM9i_Svc22(const void *source, void *work, u32 a, u32 b)
{
    s32 result;
    __asm__ volatile ("swi 0x22" : "=r"(result) : "0"(source), "r"(work), "r"(a), "r"(b) : "memory", "cc");
    return result;
}
#pragma thumb off
#endif

#if FUNCTION == 412
/* rom: 0x021876fc. */
#pragma thumb on
asm void ARM9i_Svc24(void)
{
    mov r3, #0x60
    add r3, r0
    mov r2, #0
    str r2, [r3, #0]
    swi 0x24
    bx lr
}
#pragma thumb off
#endif

#if FUNCTION == 413
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc25(void *context, const void *data, u32 length)
{
    __asm__ volatile ("swi 0x25" : : "r"(context), "r"(data), "r"(length) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 414
/* rom: 0x0218770c; two trailing zero alignment bytes. */
#pragma thumb on
asm void ARM9i_Svc26(void)
{
    mov r12, r1
    add r1, r0, #0
    mov r0, r12
    swi 0x26
    bx lr
    dcb 0
    dcb 0
}
#pragma thumb off
#endif

#if FUNCTION == 415
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc27(u32 a, u32 b, u32 c)
{
    __asm__ volatile ("swi 0x27" : : "r"(a), "r"(b), "r"(c) : "memory", "cc");
}
#pragma thumb off
#endif

#if FUNCTION == 416
/* C implementation with one minimal BIOS SWI operation. */
#pragma thumb on
void ARM9i_Svc28(u32 a, u32 b)
{
    __asm__ volatile ("swi 0x28" : : "r"(a), "r"(b) : "memory", "cc");
}
#pragma thumb off
#endif
