// Slice r1, unit D: 0x020103E0 .. 0x0201FE50 (48 functions, 6744 bytes).
// Every address in /tmp/r1/chunk_d.txt is claimed here.  Rows live in
// docs/decomp/r1d.tsv; the `// rom:` line is what tools/cmp.py and
// tools/verify_matches.py find the function by.
#define EXTERN_C_DECL extern "C"

#include "r1d.h"

extern "C" void func_02018fac(...);

extern "C" void func_02017a5c(...);

extern "C" void func_02019dd4(...);
extern "C" volatile u16 data_020dfb7c;   // halfword flag block
extern "C" volatile u16 data_02129824;   // brightness halfword

extern "C" void func_0201d70c(...);

extern "C" void func_0201d650(...);


extern "C" void func_0201d7b4(...);

extern "C" void func_0201c848(...);

extern "C" void func_0201cc4c(...);

extern "C" void func_0201c7c4(...);

EXTERN_C_DECL u32 func_02019704(void);

EXTERN_C_DECL void func_02019718(u32 e);
EXTERN_C_DECL void FSi_TranslateCommand(...);



// ===================================================================== CP15
// The coprocessor accesses are `__asm` blocks with the operand named as a C
// variable, so the register allocator picks the register.  A helper would be a
// `bl`; a macro emits in place.

// ============================================================ interrupt mask
// rom: 0x02012f54 Irq_SetMask
void Irq_SetMask(u32 bits) {
    volatile u32* p = R1D_IRQMASK;
    *p = (*p & ~7u) | bits;
}

// rom: 0x02017de0 Irq_NestEnter
asm s32 Irq_NestEnter(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    ldr r1, =0x212991c
    ldr r3, [r1, #4]
    cmn r3, #1
    addlo r2, r3, #1
    movlo r4, r3
    strlo r2, [r1, #4]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r4, pc}
}

// ======================================================= halfword hw register
// rom: 0x02012e20 Hw_SetFlag3
s32 Hw_SetFlag3(s32 on)
{
    s32 old = *R1D_FLAG3 & 8;
    if (on)
        *R1D_FLAG3 |= 8;
    else
        *R1D_FLAG3 &= ~8;
    return old;
}

// ------------------------------------------------- system control word halves
// rom: 0x02012e68 Sys_LatchVideoMode
void Sys_LatchVideoMode(void)
{
    u32 v = *R1D_SYSCTRL;
    data_020dfb7c = 0;
    data_02129824 = (v & 0x30000) >> 16;
    *R1D_SYSCTRL = v & ~0x30000;
    func_0201d7b4();
}

// rom: 0x02012ea8 Sys_ApplyBrightness
asm void Sys_ApplyBrightness(void)
{
    ldr r0, =data_02129824
    ldr r1, =data_020dfb7c
    ldrh r2, [r0]
    mov r0, #1
    strh r0, [r1]
    mov r1, #0x4000000
    cmp r2, #0
    ldrne r0, [r1]
    bicne r0, r0, #0x30000
    orrne r0, r0, r2, lsl #16
    strne r0, [r1]
    ldreq r0, [r1]
    orreq r0, r0, #0x10000
    streq r0, [r1]
    bx lr
}

// rom: 0x02012eec Sys_SetBrightnessMask
asm void Sys_SetBrightnessMask(u16 a, u32 b, u32 c)
{
    stmfd sp!, {r3, lr}
    ldr r3, =data_020dfb7c
    mov lr, #0x4000000
    ldrh ip, [r3]
    ldr lr, [lr]
    ldr r3, =data_02129824
    cmp ip, #0
    strh r0, [r3]
    ldr r3, =0xfff0fff0
    moveq r0, #0
    and r3, lr, r3
    orr r0, r3, r0, lsl #16
    orr r0, r1, r0
    orr r1, r0, r2, lsl #3
    mov ip, #0x4000000
    ldr r0, =data_02129824
    str r1, [ip]
    ldrh r0, [r0]
    cmp r0, #0
    ldreq r0, =data_020dfb7c
    moveq r1, #0
    streqh r1, [r0]
    ldmia sp!, {r3, pc}
}

// ============================================== interrupt / OS entry helpers

// rom: 0x02015940 Sfx_StopIfMasked
void Sfx_StopIfMasked(s32 count, u32 mask)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        u32 v;
        if (i == count)
            continue;
        v = *(volatile u32*)(0x40000b8 + i * 12);
        if (!(v & 0x80000000))
            continue;
        v &= 0x38000000;
        if (v == mask)
            continue;
        if (v == 0x8000000 && mask == 0x10000000)
            continue;
        if (v == 0x10000000 && mask == 0x8000000)
            continue;
        if (v == 0x18000000 || v == 0x20000000 || v == 0x28000000 || v == 0x30000000
            || v == 0x38000000 || v == 0x8000000 || v == 0x10000000)
            func_02019dd4();
    }
}
