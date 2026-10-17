/* ARM7 functions rebuilt from ROM disassembly (slice A7_52); one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#if ARM7_FUNCTION == 1
extern u8 data_037e581c;
extern u32 data_037de230[];
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u8 I2C_ReadRegister(int dev, int reg);
// rom: 0x037e4ca8 FUN_037e4ca8
u8 FUN_037e4ca8(void)
{
    if (data_037e581c == 0) {
        u32 e = OS_DisableIrq();
        u32 v;
        I2Ci_Lock();
        v = I2C_ReadRegister(4, 0);
        I2Ci_Unlock();
        OS_RestoreIrq(e);
        data_037e581c = v;
        if (v >= 0x21)
            data_037de230[4] = 0x90;
    }
    return data_037e581c;
}
#endif

#if ARM7_FUNCTION == 3
typedef struct {
    u8 type;            /* 0 */
    u8 pad1[11];
    void* name;         /* 12 */
    u32 flags;          /* 16 */
    u16 blockSize;      /* 20 */
    u16 maxBlocks;      /* 22 */
    u16 timeout;        /* 24 */
    u8 f26;             /* 26 */
    u8 pad27;
    u32 clock;          /* 28 */
    u8 f32;             /* 32 */
    u8 f33;             /* 33 */
    u8 pad34[2];
    void* self;         /* 36 */
    void* request;      /* 40 */
    void* config;       /* 44 */
    u8 rest[0x2ac - 48];
} SdioHcd;
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } SdioState;
extern volatile SdioHcd data_037ffca4;
extern volatile SdioState data_037ffc84;
extern u8 data_037e528c[];
extern void MI_CpuFill8(void* dst, int value, u32 size);
extern int FUN_037d8d60(void);
extern int FUN_037d8114(void* arg);
extern void FUN_037d81a4(void* arg, int b);
extern void FUN_037d84a0(void);
extern void FUN_037d8adc(void);
// rom: 0x037d8e94 sdio_samplehcd_Init
int sdio_samplehcd_Init(int unused, u32 arg)
{
    int status;
    int ret = 0;
    MI_CpuFill8((void*)&data_037ffca4, 0, sizeof(SdioHcd));
    data_037ffc84.f4 = 0;
    data_037ffc84.f1c = 0;
    data_037ffc84.fc = arg;
    data_037ffca4.name = data_037e528c;
    data_037ffca4.type = 39;
    data_037ffca4.f26 = 0;
    data_037ffca4.flags = 0x406;
    data_037ffca4.blockSize = 0x200;
    data_037ffca4.maxBlocks = 0xffff;
    data_037ffca4.timeout = 500;
    data_037ffca4.f32 = 1;
    data_037ffca4.f33 = 1;
    data_037ffca4.clock = 0x00ff95b0;
    data_037ffca4.self = (void*)&data_037ffca4;
    data_037ffca4.request = FUN_037d84a0;
    data_037ffca4.config = FUN_037d8adc;
    status = FUN_037d8d60();
    if (!(status >= 0)) {
        if (status != 0)
            ret = -1;
        goto done;
    }
    data_037ffc84.f8 = 1;
    status = FUN_037d8114((void*)&data_037ffca4);
    if (!(status >= 0)) {
        if (status != 0)
            ret = -1;
        goto done;
    }
    FUN_037d81a4((void*)&data_037ffca4, 1);
    data_037ffc84.f18 = 1;
    ret = 1;
done:
    return ret;
}

#endif
