
#include "../region.h"

extern "C" void func_0202a60c(...);

extern "C" void func_0204bb9c(...);

extern "C" void func_0204bbb8(...);

extern "C" void MIi_CpuClear16(...);

extern "C" void func_02029b38(...);

extern "C" void func_02029fe8(...);

extern "C" void f2076804(...);

extern "C" int Mode2_FaceCount(...);

extern "C" void func_02015ae4(...);
extern "C" void _Z11Actor_EnterP3Acti(...);
extern "C" void func_0202a92c(void);
extern "C" unsigned char g_0212c500;
extern "C" unsigned char data_0212c4dc;
extern "C" unsigned char data_0212c7c8;
extern "C" void (*data_020f25f0[])(void);
extern "C" void* (*g_0212c564)(void);
extern "C" void func_020830ec(void*);
extern "C" unsigned char data_02158fa0[];
extern "C" unsigned char data_02163fa4[];
extern "C" unsigned char g_0212C5AC;
typedef struct ModeState { unsigned char b0, b1, b2, b3; unsigned short timer; unsigned short pad6; unsigned char b8, b9, ba; } ModeState;
extern "C" ModeState data_021349c0;
extern "C" unsigned short data_0212c510;
typedef struct SubModeEnt { unsigned int team : 2; unsigned int rest : 30; unsigned char pad[0x30]; } SubModeEnt;
typedef struct PlayerEnt { unsigned char pad[0x8b]; unsigned char lo : 2; unsigned char team : 2; unsigned char hi : 4; unsigned char pad2[0x94 - 0x8c]; } PlayerEnt;
extern "C" SubModeEnt SubModeValueTable[];
extern "C" PlayerEnt g_players[];
extern "C" unsigned short g_0212C75C[];
extern "C" unsigned short data_0212c648[];
extern "C" unsigned char data_020cfc3c[];
#pragma cplusplus off

// rom: 0x202a8bc Mode_WaitReady
int Mode_WaitReady(void)
{
    if (g_0212C5AC != 0)
        return 0;
    data_021349c0.timer--;
    if (data_0212c510 != 0 || data_021349c0.timer == 0) {
        data_0212c4dc++;
        return 1;
    }
    return 0;
}

// rom: 0x202a92c func_0202a92c
void func_0202a92c(void)
{
    func_02015ae4(0, data_02158fa0, 0xb004);
    func_02015ae4(0, data_02163fa4, 0xb004);
}

// rom: 0x202a968 _Z10MainMode03v
void _Z10MainMode03v(void)
{
    data_020f25f0[g_0212c500]();
    func_020830ec(g_0212c564());
}

// rom: 0x202a9a0 func_0202a9a0
asm void func_0202a9a0(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r4, [pc, #0x1bc]
    bl func_0202a60c
    bl func_0204bb9c
    bl func_0204bbb8
    bl func_0202a92c
    mov r5, #0
    ldr r1, [pc, #0x1a4]
    mov r0, r5
    mov r2, #0x28
    bl MIi_CpuClear16
    ldr r0, [pc, #0x198]
    ldr lr, [pc, #0x198]
    strb r5, [r0, #0x8e]
    ldr r0, [pc, #0x194]
    mov r2, #0x94
    mov r3, #0x34
_L202a9e4:
    mul ip, r5, r3
    mla r1, r5, r2, r0
    ldr ip, [lr, ip]
    ldrb r6, [r1, #0x8b]
    mov ip, ip, lsl #0x1e
    mov ip, ip, lsr #0x1e
    and ip, ip, #0xff
    add r5, r5, #1
    bic r6, r6, #0xc
    mov ip, ip, lsl #0x1e
    orr r6, r6, ip, lsr #28
    strb r6, [r1, #0x8b]
    cmp r5, #4
    blt _L202a9e4
    mov r0, #2
    bl func_02029b38
    ldr r0, [pc, #0x140]
    ldrb r0, [r0, #1]
    cmp r0, #2
    beq _L202aa48
    cmp r0, #5
    beq _L202aa68
    cmp r0, #6
    beq _L202aa58
    b _L202aa78
_L202aa48:
    mov r0, #0x23
    bl func_02029b38
    mov r0, #0xc
    b _L202aa74
_L202aa58:
    mov r0, #0x34
    bl func_02029b38
    mov r0, #0x28
    b _L202aa74
_L202aa68:
    mov r0, #0x35
    bl func_02029b38
    mov r0, #0x29
_L202aa74:
    bl func_02029fe8
_L202aa78:
    ldr r0, [pc, #0xf8]
    mov r1, #0x1e40
    strh r1, [r0, #8]
    sub r2, r1, #0xff
    ldr r1, [pc, #0xec]
    strh r2, [r0, #0x14]
    strh r1, [r0, #0x20]
    mov r5, #0
    strh r5, [r0, #0x24]
    strh r5, [r0, #0x22]
    strh r5, [r0, #0x18]
    strh r5, [r0, #0x16]
    strh r5, [r0, #0xc]
    strh r5, [r0, #0xa]
    ldr r1, [pc, #0xc8]
    ldr r0, [pc, #0xc8]
    strh r5, [r1, #0x22]
    strh r5, [r1, #0x20]
    bl f2076804
    ldr r0, [pc, #0xa0]
    strb r5, [r4, #2]
    ldrb r1, [r0, #1]
    cmp r1, #2
    beq _L202aaec
    cmp r1, #5
    beq _L202aaf4
    cmp r1, #6
    beq _L202ab0c
    b _L202ab20
_L202aaec:
    bl Mode2_FaceCount
    b _L202ab1c
_L202aaf4:
    ldrb r0, [r0, #0x90]
    and r0, r0, #3
    cmp r0, #3
    moveq r0, #3
    addne r0, r0, #1
    b _L202ab1c
_L202ab0c:
    ldrb r0, [r0, #0x90]
    mov r0, r0, asr #2
    ands r0, r0, #3
    moveq r0, #1
_L202ab1c:
    strb r0, [r4, #3]
_L202ab20:
    ldr r2, [pc, #0x50]
    mov r5, #0
    ldrh r1, [r2]
    mov r0, r5
    strb r5, [r4, #8]
    orr r3, r1, #0x1700
    mov ip, #2
    mov r1, #1
    strb ip, [r4, #0xa]
    strh r3, [r2]
    bl _Z11Actor_EnterP3Acti
    ldr r1, [pc, #0x34]
    ldr r0, [pc, #0x34]
    ldrb r2, [r1]
    strb r5, [r0]
    add r0, r2, #1
    strb r0, [r1]
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x021349c0, 0x021349a0, 0x02134a80)
    dcd REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    dcd REGW(0x0212ca44, 0x0212ca24, 0x0212cb04)
    dcd REGW(0x0212ceb0, 0x0212ce90, 0x0212cf70)
    dcd REGW(0x0212c75c, 0x0212c73c, 0x0212c81c)
    dcd 0x1c42
    dcd REGW(0x0212c648, 0x0212c628, 0x0212c708)
    dcd REGW(0x020cfc3c, 0x020cfc1c, 0x020cfc58)
    dcd REGW(0x0212c500, 0x0212c4e0, 0x0212c5c0)
    dcd REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
}

// rom: 0x202ab90 func_0202ab90
void func_0202ab90(void)
{
    g_0212c500++;
    data_0212c4dc = 0;
}

// rom: 0x202abb8 func_0202abb8
int* func_0202abb8(int* p, int i)
{
    switch (data_0212c7c8) {
    case 2:
    default:
        return &p[i];
    case 3:
        return &(p + 2)[i];
    case 4:
        return &(p + 5)[i];
    }
}
