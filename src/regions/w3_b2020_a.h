// WM (wireless manager) SDK code, 0x020200c0-0x0202203c.  Recovered from disassembly; callees
// outside this file are declared by address with the argument shapes the call sites use.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define F(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" {
void* fn_0201eddc(void);                    // WMi_GetSystemWork
int   fn_0201ee4c(int n, ...);              // WMi_CheckStateEx
int   fn_0201ecc0(int id, int argc, ...);   // WMi_SendCommand
void  fn_02018480(void* p, u32 n);          // DC_InvalidateRange
void  fn_0201849c(void* p, u32 n);          // DC_StoreRange
void  fn_02015ae4(u32 v, void* p, u32 n);   // MI_CpuFill32 (dst=r1, len=r2)
int   fn_0201ff40(int, int, int, int, int, int);
void  fn_02015ab0(u32 v, void* dst, u32 n); // MI_CpuFill8 (val, dst, size)
void  fn_02015ac8(const void* src, void* dst, u32 n); // MI_CpuCopy8
void  fn_02015b10(u32 v, void* dst, u32 n); // MI_CpuFill16
u32   fn_02015528(u32 v);                   // popcount
u32   fn_02019704(void);                    // OS_DisableInterrupts
void  fn_02019718(u32 old);                 // OS_RestoreInterrupts
u32   fn_0201f2e8(void);                    // WM_GetAID
u32   fn_0201f318(void);                    // WM_GetAidBitmap
void  fn_0201f3c4(u32 port, void* cb, void* arg); // WM_SetPortCallback
void  fn_0201ec48(u32 id, void* cb);        // WMi_SetCallback
int   fn_0201ed6c(void* buf, u32 n);        // WMi_SendCommandDirect
void* fn_02020df8(void* ds, u32 bitmap, void* p, u32 aid); // slot address within a data set
}
