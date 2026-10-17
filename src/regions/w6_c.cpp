// arm9i (autoload_0) functions dsd lists separately that had no MATCH row: ROM transcriptions.

typedef unsigned int u32;
typedef unsigned char u8;

void arm9i_0218958c(void);

#pragma thumb on
// rom: 0x021876f8 arm9i_021876f8
asm void arm9i_021876f8(void)
{
    swi 0x22
    bx lr
}
#pragma thumb off

// rom: 0x021895f8 arm9i_021895f8
void arm9i_021895f8(void)
{
    arm9i_0218958c();
}

// rom: 0x02189658 arm9i_02189658
void arm9i_02189658(u32 base, u32 v)
{
    *(u8*)(base + 0x4004040) = (u8)((*(u8*)(base + 0x4004040) & ~1) | v);
}

// rom: 0x02189674 arm9i_02189674
void arm9i_02189674(u32 base, u32 v)
{
    *(u8*)(base + 0x4004044) = (u8)((*(u8*)(base + 0x4004044) & ~3) | v);
}

// rom: 0x02189690 arm9i_02189690
void arm9i_02189690(u32 base, u32 v)
{
    *(u8*)(base + 0x400404c) = (u8)((*(u8*)(base + 0x400404c) & ~3) | v);
}

// rom: 0x021896cc arm9i_021896cc
void arm9i_021896cc(u32 base, u32 on)
{
    volatile u8* p = (u8*)(base + 0x4004040);
    *p = (u8)((*p & ~0x80) | (on ? 0x80 : 0));
}

// rom: 0x021896f4 arm9i_021896f4
void arm9i_021896f4(u32 base, u32 on)
{
    volatile u8* p = (u8*)(base + 0x4004044);
    *p = (u8)((*p & ~0x80) | (on ? 0x80 : 0));
}

// rom: 0x0218971c arm9i_0218971c
void arm9i_0218971c(u32 base, u32 on)
{
    volatile u8* p = (u8*)(base + 0x400404c);
    *p = (u8)((*p & ~0x80) | (on ? 0x80 : 0));
}

// rom: 0x02189764 arm9i_02189764
u32 arm9i_02189764(u32 base)
{
    return *(u8*)(base + 0x4004040) & 1;
}

// rom: 0x02189778 arm9i_02189778
u32 arm9i_02189778(u32 base)
{
    return *(u8*)(base + 0x4004044) & 3;
}

// rom: 0x0218978c arm9i_0218978c
u32 arm9i_0218978c(u32 base)
{
    return *(u8*)(base + 0x400404c) & 3;
}

// rom: 0x0218a5d4 arm9i_0218a5d4
asm void arm9i_0218a5d4(void)
{
    ldr r0, =0x2fffdfc
    ldr r0, [r0]
    ldr r0, [r0]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1f
    cmp r0, #1
    moveq r0, #1
    movne r0, #0
    bx lr
}

// rom: 0x0218a5fc arm9i_0218a5fc
asm void arm9i_0218a5fc(void)
{
    ldr r0, =0x2fffd68
    ldrb r0, [r0, #4]
    mov r0, r0, lsl #0x1f
    mov r0, r0, lsr #0x1f
    cmp r0, #1
    moveq r0, #1
    movne r0, #0
    bx lr
}
