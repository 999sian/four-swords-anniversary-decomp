/* Static ARM7 instruction source; literal slots retain their runtime layout. */
#pragma thumb on

#if ARM7_FUNCTION == 1
// rom: 0x037c34c4 SVC_SoftReset
asm void SVC_SoftReset(void)
{
    swi 0
    bx lr
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c34c8 SVC_WaitByLoop
asm void SVC_WaitByLoop(void)
{
    swi 3
    bx lr
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c34cc SVC_IntrWait
asm void SVC_IntrWait(void)
{
    ldr r2, [pc, #8]
    mov ip, r2
    mov r2, #0
    swi 4
    bx lr
    lsl r0, r0, #0
    dcd 0x04000000 // literal loaded at 0x037c34cc
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c34dc SVC_WaitVBlankIntr
asm void SVC_WaitVBlankIntr(void)
{
    mov r2, #0
    swi 5
    bx lr
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c34e2 SVC_Halt
asm void SVC_Halt(void)
{
    swi 6
    bx lr
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c34e6 SVC_Sleep
asm void SVC_Sleep(void)
{
    swi 7
    bx lr
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c34ea SVC_SetSoundBias
asm void SVC_SetSoundBias(void)
{
    swi 8
    bx lr
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c34ee SVC_SoundBiasOn
asm void SVC_SoundBiasOn(void)
{
    add r1, r0, #0
    mov r0, #1
    swi 8
    bx lr
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c34f6 SVC_SoundBiasOff
asm void SVC_SoundBiasOff(void)
{
    add r1, r0, #0
    mov r0, #0
    swi 8
    bx lr
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c34fe SVC_Div
asm void SVC_Div(void)
{
    swi 9
    bx lr
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c3502 SVC_DivRem
asm void SVC_DivRem(void)
{
    swi 9
    add r0, r1, #0
    bx lr
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c3508 SVC_CpuSet
asm void SVC_CpuSet(void)
{
    swi 0xb
    bx lr
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c350c SVC_CpuSetFast
asm void SVC_CpuSetFast(void)
{
    swi 0xc
    bx lr
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c3510 SVC_Sqrt
asm void SVC_Sqrt(void)
{
    swi 0xd
    bx lr
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c3514 SVC_GetCRC16
asm void SVC_GetCRC16(void)
{
    swi 0xe
    bx lr
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c3518 SVC_IsDebugger
asm void SVC_IsDebugger(void)
{
    swi 0xf
    bx lr
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c351c SVC_BitUnpack
asm void SVC_BitUnpack(void)
{
    swi 0x10
    bx lr
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c3520 SVC_UncompressLZ8
asm void SVC_UncompressLZ8(void)
{
    swi 0x11
    bx lr
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c3524 SVC_UncompressLZ16
asm void SVC_UncompressLZ16(void)
{
    swi 0x12
    bx lr
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c3528 SVC_UncompressHuffman
asm void SVC_UncompressHuffman(void)
{
    swi 0x13
    bx lr
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c352c SVC_UncompressRL8
asm void SVC_UncompressRL8(void)
{
    swi 0x14
    bx lr
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c3530 SVC_UncompressRL16
asm void SVC_UncompressRL16(void)
{
    swi 0x15
    bx lr
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c3534 SVC_GetSineTable
asm void SVC_GetSineTable(void)
{
    swi 0x1a
    bx lr
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c3538 SVC_GetPitchTable
asm void SVC_GetPitchTable(void)
{
    ldr r3, [pc, #0x18]
    ldrb r2, [r3]
    lsl r1, r2, #0x1e
    blo L_037c3548
    lsl r1, r2, #0x1b
    bhs L_037c3548
    ldr r1, [pc, #0x10]
    sub r0, r0, r1
L_037c3548:
    swi 0x1b
    lsl r0, r0, #0x10
    lsr r0, r0, #0x10
    bx lr
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c3550 SVC_GetVolumeTable
asm void SVC_GetVolumeTable(void)
{
    swi 0x1c
    bx lr
    dcd 0x03ffffc8 // literal loaded at 0x037c3538
    dcd 0x0000046a // literal loaded at 0x037c3544
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c3580 FUN_037c3580
asm void FUN_037c3580(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c358c FUN_037c358c
asm void FUN_037c358c(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c3598 FUN_037c3598
asm void FUN_037c3598(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c35cc FUN_037c35cc
asm void FUN_037c35cc(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037c3608 FUN_037c3608
asm void FUN_037c3608(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c3638 FUN_037c3638
asm void FUN_037c3638(void)
{
    bx pc
    mov r8, r8
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c3670 FUN_037c3670
asm void FUN_037c3670(void)
{
    bx pc
    mov r8, r8
}
#endif
