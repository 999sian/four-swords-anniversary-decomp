#include "../region.h"
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
s32 func_02017fcc(void);
void func_02019dd4(void);
void func_021876f4(u32, u32, u32);
void func_021876fc(u32);
void func_02187708(u32, u32, u32);
void func_0218770c(u32, u32);
void func_02187718(u32, u32, u32);
void func_0218771c(u32, u32);
void func_02187720(u32, u32, u32, u32);
}

// rom: 0x0200de04 _fp_init
#pragma arm
void _fp_init(void)
{
}

// rom: 0x0200de08 TWL_guarded_stub_3arg_0200de08
#pragma thumb on
void TWL_guarded_stub_3arg_0200de08(u32 a, u32 b, u32 c)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_021876f4(a, b, c);
}

// rom: 0x0200de28 TWL_guarded_stub_4arg_0200de28
void TWL_guarded_stub_4arg_0200de28(u32 a, u32 b, u32 c, u32 d)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_02187720(a, b, c, d);
}

// rom: 0x0200de4c TWL_guarded_stub_1arg_0200de4c
void TWL_guarded_stub_1arg_0200de4c(u32 a)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_021876fc(a);
}

// rom: 0x0200de64 TWL_guarded_stub_3arg_0200de64
void TWL_guarded_stub_3arg_0200de64(u32 a, u32 b, u32 c)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_02187708(a, b, c);
}

// rom: 0x0200de84 TWL_guarded_stub_2arg_0200de84
void TWL_guarded_stub_2arg_0200de84(u32 a, u32 b)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_0218770c(a, b);
}

// rom: 0x0200dea0 TWL_guarded_stub_3arg_0200dea0
void TWL_guarded_stub_3arg_0200dea0(u32 a, u32 b, u32 c)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_02187718(a, b, c);
}

// rom: 0x0200dec0 TWL_guarded_stub_2arg_0200dec0
void TWL_guarded_stub_2arg_0200dec0(u32 a, u32 b)
{
    if (func_02017fcc() == 0)
        func_02019dd4();
    func_0218771c(a, b);
}
#pragma thumb off
