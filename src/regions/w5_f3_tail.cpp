#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

typedef signed short s16;
extern "C" void GetGlobalContext(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void* F_02076858(int, int, int);
extern "C" void Ent_RecalcBox(void*, void*);
extern "C" void Msg_ShakeHp(void*, int);
extern "C" void* En_fxTable[];
extern "C" u32 Rand32(void);
extern "C" int data_0212c7d4[];   // per-player funds
extern "C" int _Z15FX_SetRotMatrixPKsPs(...);

// rom: 0x020503d0 func_020503d0
extern "C" asm void func_020503d0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r10, r0
    mov sb, r1
    mov r8, r2
    bl GetGlobalContext
    mov r11, #0x94
    ldr r4, =REGW(0x212c7d4, 0x212c7b4, 0x212c894)
    mul r5, r10, r11
    ldr r1, [r4, r10, lsl #2]
    ldr r6, =En_fxTable
    subs r1, r1, sb
    ldr r7, [r6, r5]
    bpl _L2050428
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    eor r1, r10, #1
    ldr r0, [r4, r1, lsl #2]
    subs r0, r0, sb
    ldmmifd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mul r0, r1, r11
    ldr r7, [r6, r0]
_L2050428:
    cmp sb, #0x32
    bgt _L2050460
    bge _L2050494
    cmp sb, #5
    bgt _L2050454
    cmp sb, #1
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    beq _L205047c
    cmp sb, #5
    beq _L2050484
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2050454:
    cmp sb, #0x14
    beq _L205048c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2050460:
    cmp sb, #0x64
    bgt _L2050470
    beq _L205049c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2050470:
    cmp sb, #0xc8
    beq _L20504a4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L205047c:
    mov r1, #1
    b _L20504a8
_L2050484:
    mov r1, #2
    b _L20504a8
_L205048c:
    mov r1, #3
    b _L20504a8
_L2050494:
    mov r1, #6
    b _L20504a8
_L205049c:
    mov r1, #8
    b _L20504a8
_L20504a4:
    mov r1, #9
_L20504a8:
    mov r0, #0
    mov r2, #1
    bl F_02076858
    movs r4, r0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [r6, r5]
    mov r1, r4
    bl Ent_RecalcBox
    orr r2, r8, #0x80
    rsb r0, sb, #0
    mov r1, r0, lsl #0x10
    strb r2, [r4, #0x2b]
    mov r0, #0x20000
    str r0, [r4, #0x10]
    ldrsh r2, [r4, #0x3a]
    mov r0, r7
    mov r1, r1, asr #0x10
    sub r2, r2, #4
    strh r2, [r4, #0x3a]
    bl Msg_ShakeHp
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x02050504 func_02050504
extern "C" void func_02050504(int player, u16 amount)
{
    s16 n = amount / 20;
    amount %= 20;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 20, d); }
    n = amount / 5;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 5, d); }
    n = amount % 5;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 1, d); }
}

// rom: 0x0205063c Win_Apply
extern "C" int Win_Apply(int r0, int r1)
{
    int r2, r4, r5;
    r5 = r1;
    r1 = (F(int, r5, 28));
    r4 = REGW(0x212dd90, 0x212dd70, 0x212de50);
    r1 = ((r1) << 2);
    r1 = ((u32)(r1) >> 27);
    r1 = (r4 + ((r1) << 5));
    r0 = _Z15FX_SetRotMatrixPKsPs(r0, r1);
    r0 = (F(int, r5, 28));
    r0 = ((r0) << 2);
    r0 = ((u32)(r0) >> 27);
    r0 = (r4 + ((r0) << 5));
    r2 = ((r0) + 6);
    r0 = (F(u16, r0, 6));
    r1 = ((r2) + 1024);
    F(u16, r1, 0) = (r0);
    r0 = (F(u16, r2, 8));
    F(u16, r1, 8) = (r0);
    r0 = (F(u16, r2, 16));
    F(u16, r1, 16) = (r0);
    r0 = (F(u16, r2, 24));
    F(u16, r1, 24) = (r0);
    return r0;
}
