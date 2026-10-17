#include "../region.h"
#include "../data/s1_DataMgr.h"

#pragma thumb on

// rom: 0x0208bc9c
asm void func_0208bc9c(void)
{
    dcd 0x00001000
    dcd 0x0000fff8
    dcd REGW(0x0211aa70, 0x0211aa50, 0x0211ab30)
    dcd REGW(0x0211aa88, 0x0211aa68, 0x0211ab48)
    dcd 0x0000f3ff
    dcd 0x000000d5
    dcd REGW(0x0215afa4, 0x0215af84, 0x0215b064)
    dcd REGW(0x0211a370, 0x0211a350, 0x0211a430)
    dcd 0x00000100
    dcd 0x0000fffe
}

// rom: 0x0208bcc4 Sprite_Update5
asm void Sprite_Update5(void)
{
    dcd REGW(0x0211aa94, 0x0211aa74, 0x0211ab54)
    dcd 0x00020000
    dcd REGW(0x0211aac0, 0x0211aaa0, 0x0211ab80)
    dcd 0x00010000
}

#pragma thumb off

// rom: 0x0208bcd4 _ZN7ResBaseC2Ev
extern "C" void _ZN7ResBaseC2Ev(void* self)
{
    *(void**)self = (void*)REGW(0x0211aad8, 0x0211aab8, 0x0211ab98);
}
