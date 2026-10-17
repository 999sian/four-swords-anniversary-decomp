// w5_r3: fresh (previously unclaimed) functions in 0x02020000-0x02030000.
// Private header: scalar typedefs and the field-access macro every body in w5_r3.cpp uses.
// Callees outside the TU are declared by address (func_XXXXXXXX / g_XXXXXXXX) next to the body that
// needs them, with the argument shape the ROM call sites use.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

#define F(T, p, o) (*(T*)((char*)(p) + (o)))
