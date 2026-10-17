/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)

typedef struct { u16 v[5]; } TscCoef5;
typedef struct { u16 v[3]; } TscCoef3;
typedef struct { u8 page; u8 reg; } TscRegAddr;

extern void FUN_037d1978(void);
extern void FUN_037d1bd4(void);
extern void FUN_037cc8f8(int device);
extern void OS_Sleep(u32 ms);
extern void OS_InitMutex(void* mutex);
extern void FUN_037d10f4(int a, int b, int c);
extern void FUN_037d1324(int a, int b, int c);

extern void TSC_WriteRegister(int reg, int value);
extern void FUN_037d2558(int value);
extern int FUN_037d25a0(int reg);
extern int FUN_037d25f4(void);
extern void FUN_037d27cc(int page);
extern void FUN_037d2498(int reg, int value, int mask);
extern void FUN_037d2640(int reg, const u8* buf, u32 len);
extern void FUN_037d2704(int reg, u8* buf, u32 len);
extern void FUN_037d26d8(int page, int reg, const void* buf, u32 len);
extern int FUN_037d2624(int page, int reg);
extern void FUN_037d22fc(void);
extern void FUN_037d2358(void);
extern void FUN_037d212c(int index, const u16* coef);

extern u8 data_037ff124;
extern u8 data_037ff128[];
extern TscCoef5 data_037ff0c0[10];
extern const TscCoef5 data_037dd222;
extern const TscRegAddr data_037dd22c[];
extern const TscRegAddr data_037dd21c[];

#if ARM7_FUNCTION == 1
// rom: 0x037d196c FUN_037d196c
void FUN_037d196c(void) { FUN_037d1978(); }
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037d1bc8 FUN_037d1bc8
void FUN_037d1bc8(void) { FUN_037d1bd4(); }
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037d1da0 FUN_037d1da0
void FUN_037d1da0(void)
{
    FUN_037d27cc(1);
    TSC_WriteRegister(0x22, (u8)(FUN_037d25a0(0x22) & ~0x80));
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037d2484 FUN_037d2484
void FUN_037d2484(void) { OS_InitMutex(data_037ff128); }
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037d2498 FUN_037d2498
void FUN_037d2498(int reg, int value, int mask)
{
    int old = FUN_037d25a0(reg);
    TSC_WriteRegister(reg, (old & (u8)~mask) | (value & mask));
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037d24d0 FUN_037d24d0
void FUN_037d24d0(int page, int reg, int value, int mask)
{
    FUN_037d27cc(page);
    FUN_037d2498(reg, value, mask);
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037d24fc TSC_WriteRegister
void TSC_WriteRegister(int reg, int value)
{
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)(reg << 1));
    REG_SPICNT = 0x8200;
    REG_SPIDATA = (u8)value;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037d2558 FUN_037d2558
void FUN_037d2558(int value)
{
    REG_SPIDATA = (u8)value;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037d257c FUN_037d257c
void FUN_037d257c(int page, int reg, int value)
{
    FUN_037d27cc(page);
    TSC_WriteRegister(reg, value);
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037d25a0 FUN_037d25a0
int FUN_037d25a0(int reg)
{
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)((reg << 1) | 1));
    REG_SPICNT = 0x8200;
    return (u8)FUN_037d25f4();
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037d25f4 FUN_037d25f4
int FUN_037d25f4(void)
{
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
    return (u8)REG_SPIDATA;
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037d2624 FUN_037d2624
int FUN_037d2624(int page, int reg)
{
    FUN_037d27cc(page);
    return FUN_037d25a0(reg);
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037d2640 FUN_037d2640
void FUN_037d2640(int reg, const u8* buf, u32 len)
{
    u32 i;
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)(reg << 1));
    for (i = 0; i < len - 1; i++) {
        while (REG_SPICNT & 0x80) {
        }
        REG_SPIDATA = *buf++;
    }
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8200;
    REG_SPIDATA = *buf;
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037d26d8 FUN_037d26d8
void FUN_037d26d8(int page, int reg, const void* buf, u32 len)
{
    FUN_037d27cc(page);
    FUN_037d2640(reg, buf, len);
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037d2704 FUN_037d2704
void FUN_037d2704(int reg, u8* buf, u32 len)
{
    u32 i;
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)((reg << 1) | 1));
    for (i = 0; i < len - 1; i++) {
        while (REG_SPICNT & 0x80) {
        }
        *buf++ = FUN_037d25f4();
    }
    REG_SPICNT = 0x8200;
    *buf = FUN_037d25f4();
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037d278c FUN_037d278c
void FUN_037d278c(int page, int reg, u8* buf, u32 len)
{
    FUN_037d27cc(page);
    FUN_037d2704(reg, buf, len);
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037d27b8 FUN_037d27b8
void FUN_037d27b8(void) { data_037ff124 = 99; }
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037d27cc FUN_037d27cc
void FUN_037d27cc(int page)
{
    if (data_037ff124 != page) {
        if (data_037ff124 == 0xff) {
            TSC_WriteRegister(0x7f, page);
        } else {
            TSC_WriteRegister(0, page);
        }
        data_037ff124 = page;
    }
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037d22fc FUN_037d22fc
void FUN_037d22fc(void)
{
    int i;
    vu8 status;
    for (i = 0; i < 60; i++) {
        status = FUN_037d2624(0, 0x25);
        if (!(status & 0x80) && !(status & 0x08)) {
            break;
        }
        OS_Sleep(1);
    }
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037d2358 FUN_037d2358
void FUN_037d2358(void)
{
    int i;
    vu8 status;
    for (i = 0; i < 60; i++) {
        status = FUN_037d2624(0, 0x24);
        if (!(status & 0x40)) {
            break;
        }
        OS_Sleep(1);
    }
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037d23a8 FUN_037d23a8
void FUN_037d23a8(void)
{
    int i = 0;
    TscCoef5 coef = data_037dd222;
    for (; i < 10; i++) {
        data_037ff0c0[i] = coef;
    }
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037d2414 FUN_037d2414
int FUN_037d2414(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        if (!(data_037ff0c0[i].v[0] == 0x7fff && data_037ff0c0[i].v[1] == 0 && data_037ff0c0[i].v[2] == 0
              && data_037ff0c0[i].v[3] == 0 && data_037ff0c0[i].v[4] == 0)) {
            return 0;
        }
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037d2058 FUN_037d2058
void FUN_037d2058(int index, const TscCoef5* coef)
{
    int a = 0;
    int b = 0;
    if (index > 4) {
        a = 1;
    } else {
        b = 1;
    }
    FUN_037d10f4(a, b, 0);
    if (index >= 15) {
        data_037ff0c0[index - 15] = *coef;
        data_037ff0c0[index - 10] = *coef;
    } else if (index >= 5) {
        data_037ff0c0[index - 5] = *coef;
    }
    FUN_037d212c(index, coef->v);
    FUN_037d1324(a, b, 0);
}
#endif

#define SWAP16(x) ((u16)((x) << 8) | (((x) & 0xff00) >> 8))

#if ARM7_FUNCTION == 6
// rom: 0x037d212c FUN_037d212c
void FUN_037d212c(int index, const u16* coef)
{
    u16 buf[5];
    buf[0] = SWAP16(coef[0]);
    buf[1] = SWAP16(coef[1]);
    buf[2] = SWAP16(coef[2]);
    buf[3] = SWAP16(coef[3]);
    buf[4] = SWAP16(coef[4]);
    if (index < 5) {
        FUN_037d2358();
    } else {
        FUN_037d22fc();
    }
    if (index < 15) {
        FUN_037d26d8(data_037dd22c[index].page, data_037dd22c[index].reg, buf, 10);
    } else {
        FUN_037d26d8(data_037dd22c[index - 10].page, data_037dd22c[index - 10].reg, buf, 10);
        FUN_037d26d8(data_037dd22c[index - 5].page, data_037dd22c[index - 5].reg, buf, 10);
    }
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037d2234 FUN_037d2234
void FUN_037d2234(int index, const u16* coef)
{
    u16 buf[3];
    buf[0] = SWAP16(coef[0]);
    buf[1] = SWAP16(coef[1]);
    buf[2] = SWAP16(coef[2]);
    if (index == 0) {
        FUN_037d2358();
    } else {
        FUN_037d22fc();
    }
    if (index < 3) {
        FUN_037d26d8(data_037dd21c[index].page, data_037dd21c[index].reg, buf, 6);
    } else {
        FUN_037d26d8(9, 2, buf, 6);
        FUN_037d26d8(9, 8, buf, 6);
    }
}
#endif
