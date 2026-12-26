#pragma once
// NitroSDK CP (hardware divider) inlines: DIVCNT 0x04000280, NUMER 0x04000290,
// DENOM 0x04000298 (64-bit register), DIV_RESULT 0x040002a0.
static inline void CP_SetDiv32_32(u32 numer, u32 denom)
{
    *(volatile u16*)0x04000280 = 0;
    *(volatile u32*)0x04000290 = numer;
    *(volatile unsigned long long*)0x04000298 = denom;
}
// SDK form: NUMER/DENOM written through non-volatile REGType32/REGType64.
static inline void CP_SetDivImm32_32(u32 numer, u32 denom)
{
    *(u32*)0x04000290 = numer;
    *(unsigned long long*)0x04000298 = denom;
}
static inline void CP_SetDivDenom32(u32 denom)
{
    *(unsigned long long*)0x04000298 = denom;
}
static inline void CP_SetDiv32_32_Sdk(u32 numer, u32 denom)
{
    *(volatile u16*)0x04000280 = 0;
    CP_SetDivImm32_32(numer, denom);
}
static inline void CP_WaitDiv(void)
{
    while (*(volatile u16*)0x04000280 & 0x8000) {
    }
}
static inline s32 CP_GetDivResult32(void)
{
    CP_WaitDiv();
    return *(volatile s32*)0x040002a0;
}
