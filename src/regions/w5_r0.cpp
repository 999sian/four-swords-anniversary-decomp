// Slice w5_r0: fresh TwlSDK functions in 0x02010000-0x02020000 (PAL canonical).
// The SDK is C; `cplusplus off` also avoids C++-mode scalar replacement of local structs.
#pragma cplusplus off
#include "w5_r0.h"

#define reg_OS_IME (*(vu16*)0x04000208)
#define reg_OS_IE (*(vu32*)0x04000210)
#define reg_OS_IF (*(vu32*)0x04000214)

// rom: 0x02017c34 OSi_NopStub_02017c34
void OSi_NopStub_02017c34(void) {}





// rom: 0x020133a8 G2_GetBG0CharPtr
void* G2_GetBG0CharPtr(void) {
    s32 cb = (*(vu16*)0x04000008 & 0x3c) >> 2;
    u32 base = (*(vu32*)0x04000000 & 0x07000000) >> 24;
    return (void*)(0x06000000 + base * 0x10000 + cb * 0x4000);
}

// rom: 0x020133fc G2_GetBG1CharPtr
void* G2_GetBG1CharPtr(void) {
    s32 cb = (*(vu16*)0x0400000a & 0x3c) >> 2;
    u32 base = (*(vu32*)0x04000000 & 0x07000000) >> 24;
    return (void*)(0x06000000 + base * 0x10000 + cb * 0x4000);
}

// rom: 0x02016f1c OS_SetIrqMask
u32 OS_SetIrqMask(u32 mask) {
    u16 regIme;
    u32 regIe;
    u16 unused;
    regIme = reg_OS_IME;
    reg_OS_IME = 0;
    regIe = reg_OS_IE;
    reg_OS_IE = mask;
    unused = reg_OS_IME;
    reg_OS_IME = regIme;
    return regIe;
}

// rom: 0x02016fa8 OS_ResetRequestIrqMask
u32 OS_ResetRequestIrqMask(u32 mask) {
    u16 regIme;
    u32 regIf;
    u16 unused;
    regIme = reg_OS_IME;
    reg_OS_IME = 0;
    regIf = reg_OS_IF;
    reg_OS_IF = mask;
    unused = reg_OS_IME;
    reg_OS_IME = regIme;
    return regIf;
}

// rom: 0x02017f64 func_02017f64
void func_02017f64(void) {
    if (data_020dfb9c.b != (u32)-1) return;
    data_020dfb9c.b = 0x1800004;
    data_020dfb9c.b |= func_02017f9c();
}
