#pragma once
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

extern "C" void func_020b52f8(void* p, void* hdr);
extern "C" void func_020b88dc(void* p, s32 v);
extern "C" s32  func_020bc588(s32 h);
extern "C" void func_020bc84c(s32 a, s32 b, s32 c, s32 d, u32 e, u16 f);
extern "C" s32  func_020c2c34(u32* a, s32 b);

// same-TU leaves kept extern so they are not inlined
extern "C" s16  f1_be860(u8* p);
extern "C" s32  f1_be5a4(u8* p, s32 delta);
extern "C" s32  f1_bef68(s32 a, s32 b, s32 lo, s32 hi);
extern "C" void f1_beff4(u32* out, s32 b, s32 c, s32 d, u32 e, u16 f);
