// Shared declarations for src/regions/w3_b2020_d.cpp (0x02028280-0x0202a128).
#pragma once
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
void MIi_CpuClear16(u16 v, u16* p, u32 n);   // 0x02015AB0
void MIi_CpuCopy32(void* d, void* s, u32 n); // 0x02015AC8 (args as used)
void* getWmManager(void);
void* GetGlobalContext(void);
int Game_IsBusy(void);
int func_020921b0(void* w);
int func_02029828(u32 player);
void func_020280ac(int);
void func_0202809c(void);
void func_02082ee0(int);
void func_02028894(u32);
void func_02028944(void);
}

struct Ctl {          // 0x0212C9A8
    u8 f0, phase, cnt, flags;
    u8 pad4[4];
    u32 state;
    u8 padc[4];
    u8 a10;
    u8 pad11[0x33];
    u8 a44;
};
struct Rec34 { u8 f0; u8 on; u16 v[5]; u8 pad[0x34 - 12]; };
extern Rec34 g_0212ca20[4];
extern u8 g_0212ca2c[];
extern Ctl g_0212c9a8;
extern u32 g_0212c538;
extern u16 g_02134cb0[4][16];
extern u8 g_0212c504;
extern u8 g_0212c9ec[];
extern u8 g_0212c9b8[];

// Shared mode state also used by the mode initializer.
struct St_02077ce8;
struct Win_02077ce8;
extern "C" St_02077ce8 data_021349c0;
extern "C" Win_02077ce8 g_0212c75c;
