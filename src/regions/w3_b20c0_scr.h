// w3_b20c0 slice scr: Screen3 asset helpers + Cls_021271bc / Cls_02127204 (MainMode11/12), 0x020c7da0-0x020c8c48.
#pragma once
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Cls_021271bc;
struct ManpagesNarcName { u8 b[21]; };
struct ManpagesNarcEnt { u32 a, b; };

struct Scr3Slots { u8 pad0[20]; void* f14; void* slots[3]; };
extern ManpagesNarcName g_020df1e8;   // 0x020df1e8 (21 bytes)
extern ManpagesNarcEnt g_02187070[];  // 0x02187070 table, stride 8
extern u8 g_02187050[];               // 0x02187050
extern u8 g_021271ac[];               // 0x021271ac
extern void func_020befd0(void* a, void* b, ManpagesNarcName* n, void* c, void* list);

extern Scr3Slots g_0218704c;           // 0x0218704c
extern void func_020bf06c(void* a, void* b);
extern void func_020c8094(void* p);
extern void Sound_Reset(void);
extern void func_020c7ed4(void);
extern void MI_CpuFill8(void* dst, u32 v, u32 n);
extern struct Cls_021271bc* func_020c8104(void);
extern void func_020c8340(Cls_021271bc* t);   // 0x020c8340 (Cls_021271bc in the mangled name is the class)

extern void func_02012c40(void);
extern void func_02012e68(void);
extern void func_0201500c(u32);
extern void func_02015b10(u32 v, u32 dst, u32 n);
extern void func_02015448(void);
extern void func_020148f0(u32);
extern void func_02014af4(u32);
extern void func_02012eec(u32, u32, u32);
extern void GX_SetBankForSubBG(u32);
extern void func_02015120(u32);
extern void func_0201c0e0(void);
extern u32 func_0201c154(void* p);
extern void func_02019dd4(void);
extern void func_0201c1e8(void* p);
extern u8* GetGlobalContext(void);
extern void func_0209a674(void* p, u32 a, u32 b);
extern void func_02049a28(void);
extern void func_0202a60c(void);
extern void func_0204bb9c(void);
extern void func_0204bbb8(void);
extern void func_0204a048(void);
extern void func_0204a0b4(void);
extern void Msg_ResetAll(void);
extern void func_02082ee0(u32);
extern void Screen3_SetVariant2(void);
extern void func_020827a8(u32);
extern u8 g_0212c57c[];
extern u32 g_0212c524;
extern u16 g_021355a0;
extern u8 g_0212c4dc;
#define REG_DISPCNT_SUB (*(volatile u32*)0x04001000)
#define REG_DISPCNT_MAIN (*(volatile u32*)0x04000000)
#define PAL_MAIN0 (*(volatile u16*)0x05000000)

extern void* NNS_FndAllocFromAllocator(void* a, s32 n);
extern void func_0200eec8(void* p);
extern void func_0200ef08(void* p);
#define REG_DIVCNT (*(volatile u16*)0x04000280)

extern u32 g_0218708c;   // 0x0218708c: guard flags
extern u8 g_0218709c[]; // 0x0218709c: singleton
extern u8 g_02187090[];
extern void func_0200c574(void* obj, void* dtor, void* reg);

struct Cls_021271bc {
    void* vt;
    u8 f4;
    s32 f8;
    u8 fc, fd, fe, ff, f10;
};
extern u8 g_021271c4[];
extern void Cls_021271bc__ct(Cls_021271bc* t);
extern void Cls_021271bc_vf00(Cls_021271bc* t);
extern u8 func_020c8198(Cls_021271bc* t);     // 0x020c8198 (Cls_021271bc in the mangled name is the class)
extern void func_0208d9b4(void);
extern s32 func_0201d550(void);
extern s32 func_02012e58(void);
extern s32 func_0201d514(s32 enabled);
extern void func_020909c8(void);
extern s32 func_02090ea4(void);
extern void func_0201d038(s32 mode, u32 flags, s32 arg);
extern void func_02012ea8(void);
#define REG_MANUAL_STATUS (*(volatile u16*)0x02ffffa8)
struct Blk02fe { u8 pad[0x3ff8]; volatile u32 f3ff8; };
extern Blk02fe g_02fe0000;
