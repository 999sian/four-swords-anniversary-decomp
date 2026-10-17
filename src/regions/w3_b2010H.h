// Slice w3_b2010 unit H - WM wireless manager (0x0201e498..0x02020000).
// Private types + externs.  SDK code written from disassembly (no pret WM source).
#ifndef W3_B2010H_H
#define W3_B2010H_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef volatile u32 vu32;
typedef unsigned int size_t;

#define NULL 0

extern "C" {
// OS / cache helpers (identity irrelevant to byte matching; only ABI shape matters).
void  OS_GetMacAddress(u8* dst);
void  DC_InvalidateRange(void* addr, u32 size);
void  DC_FlushRange(const void* addr, u32 size);
int   OS_DisableInterrupts(void);
void  OS_RestoreInterrupts(int state);

// WM internals.
void* WMi_GetSystemWork(void);
int   WMi_CheckStateEx(int okState1, int okState2, int okState3);
int   WMi_CheckInitialized(void);
}

#endif
