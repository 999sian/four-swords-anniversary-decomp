/* ARM7i wireless driver routines (0x02f963c0..0x02f9d744), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

#define WORK (*(u8**)0x0380fff4)
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define REG16(o) (*(vu16*)(0x04808000 + (o)))

struct Flags33A { u16 low:6; u16 bit6:1; u16 bit7:1; u16 bit8:1; u16 high:7; };
#define FLAGS33A (*(struct Flags33A*)(WORK + 0x33a))

u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);

#if ARM7I_FUNCTION == 0x02f963c0
int ARM7i_SetFlag6_02F963C0(u32 on) { if (on > 1) return 5; FLAGS33A.bit6 = on; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f96400
int ARM7i_SetFlag7_02F96400(u32 on) {
    if (on > 1) return 5;
    FLAGS33A.bit7 = on;
    if (on == 1) REG16(0x28) = REG16(0x2a);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96450
int ARM7i_SetFlag8_02F96450(u32 on) { if (on > 1) return 5; FLAGS33A.bit8 = on; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f96490
int ARM7i_SetAddress_02F96490(const u16* mac) {
    ARM7i_CopyThreeHalfwords((u16*)(WORK + 0x3a8), mac);
    ARM7i_CopyThreeHalfwords((u16*)0x04808020, mac);
    if (mac[0] & 1) REG16(0xd0) &= 0xfbff;
    else REG16(0xd0) |= 0x400;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96660
int ARM7i_Set3B8_02F96660(u16 value) {
    if (value < 1 || value > 0xff) return 5;
    F16(WORK, 0x3b8) = value;
    REG16(0x8e) = value;
    REG16(0x88) = 0;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f966a4
int ARM7i_Set3B4_02F966A4(u32 value) { if (value < 1 || value > 0xff) return 5; F16(WORK, 0x3b4) = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f96bf8
int ARM7i_SetReg40_02F96BF8(u16 value) { REG16(0x40) = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f986c4
void ARM7i_SetReg10_02F986C4(void) { REG16(0x10) = 0x800; }
#endif

#if ARM7I_FUNCTION == 0x02f97c60
void ARM7i_Set5F8_02F97C60(u16 value) { F16(WORK, 0x5f8) = value; }
#endif

#if ARM7I_FUNCTION == 0x02f96608
void func_02f96d30(u16 value);
int ARM7i_Set3B2_02F96608(u16 value) {
    if (value < 10 || value > 1000) return 5;
    F16(WORK, 0x3b2) = value;
    REG16(0x8c) = value;
    func_02f96d30(F16(WORK, 0x338));
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96adc
void func_02fa1b90(int index, int count, u32* out);
int func_02f97470(void);
void ARM7i_Update140_02F96ADC(void) {
    u32 value = 0xe2e2;
    func_02fa1b90(0x58, 2, &value);
    value += 0x202;
    if (func_02f97470() == 20) {
        value -= 0x6161;
        if (REG16(0xbc) & 2) value -= 0x6060;
    }
    REG16(0x140) = value;
}
#endif

#if ARM7I_FUNCTION == 0x02f96b5c
void func_02f9607c(u16 value, int flag);
int ARM7i_Set352_02F96B5C(u16 value) {
    u8* work = WORK;
    u8* sub = work + 0x31c;
    F16(work, 0x352) = value;
    if (value != 0 && F16(sub, 0x12) != 1) {
        REG16(6) |= 0x40;
    } else {
        REG16(6) &= 0xffbf;
        func_02f9607c(F16(sub, 0x20), 0);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96bcc
int ARM7i_Set354_02F96BCC(u32 value) { F16(WORK, 0x354) = value >> 1; REG16(0x3c) = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f96c0c
void func_02f97510(u16 value);
void func_037c345c(void);
void func_02f974e0(int index, u16 value);
void ARM7i_Setup158_02F96C0C(void) {
    if (F16(WORK, 0x5fc) == 2) func_02f97510(0xc008);
    REG16(0x158) = 0x601e;
    func_037c345c();
    func_02f974e0(30, REG16(0x15c) | 0x3f);
    REG16(0x168) = 0x800d;
    REG16(0x36) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f97c0c
u8 ARM7i_ReadByte_02F97C0C(const void* address) {
    return ((u32)address & 1) ? (u8)(*(const u16*)((u32)address - 1) >> 8) : (u8)*(const u16*)address;
}
#endif

#if ARM7I_FUNCTION == 0x02f97b38
void func_037c7460(const void* src, void* dst, u32 size);
void ARM7i_CopyEven_02F97B38(void* dst, const void* src, u32 size) { func_037c7460(src, dst, (size + 1) & ~1); }
#endif

#if ARM7I_FUNCTION == 0x02f964f8
u8 ARM7i_ReadByte_02F97C0C(const void* address);
void func_02f97be0(void* address, u8 value);
int ARM7i_SetBytes_02F964F8(u32 count, const u8* src) {
    u8* work = WORK;
    u8* sub = work + 0x344;
    u32 i;
    u32 zero = 0;
    int mirror = zero;
    u8* dst;
    if (count > 32) return 5;
    if (F16(sub, 8) == 0x40 && F16(work, 0x32e) == 1) {
        if (F16(sub, 0x1e) != count) return 6;
        if (F16(sub, 0x92) != 0) mirror = 1;
    }
    for (i = 0; i < count; i++) { func_02f97be0(sub + 0x20 + i, ARM7i_ReadByte_02F97C0C(src)); src++; }
    for (; i < 32; i++) func_02f97be0(sub + 0x20 + i, zero);
    F16(sub, 0x1e) = count;
    if (mirror) {
        dst = (u8*)F32(WORK, 0x4ac) + 0x26 + F16(sub, 0x92);
        for (i = 0; i < count; i++) func_02f97be0(dst + i, ARM7i_ReadByte_02F97C0C(sub + 0x20 + i));
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f966d8
void func_02fa1b90(int index, int count, void* out);
void func_02f95d24(const u16* mac);
void func_02f95d80(u16 value);
void func_02f95db0(u16 value);
void func_02f95df0(u16 value);
void func_02f95e6c(u16 value);
void func_02f95ea0(u16 value);
void func_02f95f54(u16 value);
void func_02f95f78(const void* data);
int ARM7i_Set3B2_02F96608(u16 value);
void func_02f95fd4(u16 value);
void func_02f9600c(u16 value);
void func_02f96044(u16 value);
void func_02f9607c(u16 value, int flag);
void func_02f96134(const void* data);
void func_02f96164(u16 value);
void func_02f96224(u16 value);
int func_02f96a9c(const void* data);
void func_02f96248(u16 a, u16 b);
void func_02f96d30(u16 value);
void func_02f962f4(u16 a, u16 b);
void func_02f9628c(u16 value);
int ARM7i_SetFlag6_02F963C0(u32 on);
int ARM7i_SetFlag7_02F96400(u32 on);
int ARM7i_SetFlag8_02F96450(u32 on);
void func_02f97c28(u32 a, u16 b);
extern const u8 data_02fca980[], data_02fca8e0[], data_02fca8dc[];
void ARM7i_Init_02F966D8(void) {
    u16 value;
    u16 mac[3];
    func_02fa1b90(0x36, 6, mac);
    func_02fa1b90(0x3c, 2, &value);
    func_02f95d24(mac);
    func_02f95d80(7);
    func_02f95db0(value & 0x7ffe);
    func_02f95df0(2);
    func_02f95e6c(0);
    func_02f95ea0(0);
    func_02f95f54(0);
    func_02f95f78(data_02fca980);
    ARM7i_Set3B2_02F96608(500);
    func_02f95fd4(0);
    func_02f9600c(0);
    func_02f96044(16);
    func_02f9607c(0xffff, 0);
    func_02f96134(data_02fca8e0);
    func_02f96164(1);
    func_02f96224(0);
    func_02f96a9c(data_02fca8dc);
    func_02f96248(0, 31);
    func_02f96d30(5);
    func_02f962f4(0, 0);
    func_02f9628c(0);
    ARM7i_SetFlag6_02F963C0(0);
    ARM7i_SetFlag7_02F96400(0);
    ARM7i_SetFlag8_02F96450(0);
    func_02f97c28(REG16(0x44) + (REG16(0x44) << 8), REG16(0x44));
    F16(WORK, 0x358) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f96d30
int ARM7i_Set338_02F96D30(u16 value) {
    u8* work = WORK;
    u8* b = work + 0x344;
    u8* a = work + 0x31c;
    u32 ticks;
    if (value == 0xffff) {
        F16(a, 0x1c) = 0xffff;
        F16(b, 0x8c) = 0xffff;
    } else {
        ticks = (u32)(value * F16(b, 0x6e)) / 100;
        if (ticks > 0x10000) return 5;
        F16(a, 0x1c) = value;
        F16(b, 0x8c) = ticks;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96d94
void ARM7i_Enable3EA_02F96D94(void) {
    F16(WORK, 0x3ea) = 1;
    if (F16(WORK, 0x468) == 0) { REG16(0x38) &= 0xfffd; REG16(0x48) = 0; }
}
#endif

#if ARM7I_FUNCTION == 0x02f96de4
void ARM7i_Disable3EA_02F96DE4(void) { F16(WORK, 0x3ea) = 0; REG16(0x38) |= 2; }
#endif

#if ARM7I_FUNCTION == 0x02f9739c
u32 ARM7i_TestChannel_02F9739C(u32 channel) { return F16(WORK, 0x32c) & (1 << channel); }
#endif

#if ARM7I_FUNCTION == 0x02f97470
int ARM7i_Rate_02F97470(void) {
    u8* work = WORK;
    switch (F16(work, 0x330)) {
    case 0:
        if (F16(work, 0x3a4) & 1) return 10;
        break;
    case 1:
        return 10;
    }
    return 20;
}
#endif

#if ARM7I_FUNCTION == 0x02f974bc
void func_037c345c(void);
u16 ARM7i_ReadRf_02F974BC(u16 index) { REG16(0x158) = index | 0x6000; func_037c345c(); return REG16(0x15c); }
#endif

#if ARM7I_FUNCTION == 0x02f974e0
int func_037c345c(void);
u32 ARM7i_WriteRf_02F974E0(u32 index, u32 value) {
    REG16(0x15a) = value;
    REG16(0x158) = index | 0x5000;
    if (func_037c345c() != 0) return -1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97510
int func_037c3490(void);
int ARM7i_WriteBb_02F97510(u32 value) { REG16(0x17e) = value; REG16(0x17c) = value >> 16; return func_037c3490(); }
#endif

#if ARM7I_FUNCTION == 0x02f9788c
void func_037c337c(u32 time, void (*callback)(u32*));
void ARM7i_ClearWord_02F97880(u32* word);
void ARM7i_Wait_02F9788C(u32 time) { func_037c337c(time, ARM7i_ClearWord_02F97880); }
#endif
