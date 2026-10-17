typedef unsigned char u8;
typedef unsigned short u16;
typedef volatile unsigned short vu16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u32 x0[3]; s32 x0c; u32 x10; u32 x14; u32 x18; u32 x1c; } CardWork37;
typedef struct { u32 unk0 : 25; u32 field : 2; u32 unk27 : 5; } SharedFlags;
typedef struct { u16 lo; u16 hi; } HalfPair;
typedef struct { u32 x : 12; u32 y : 12; u32 touch : 1; u32 validity : 2; u32 : 5; } TpSample;
typedef struct { u32 pad; u32 command; u32 result; } TscRequest;
typedef struct { u8 pad[0x24]; u32 param; } TscContext;
extern CardWork37 data_037feb40;
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern int SPIi_SendCommandMessage(u32 command, u32 arg, u16 count, ...);
extern void SPIi_ReturnResult(u16 command, u8 result);
extern int FUN_037cc8f8(int mode);
extern void FUN_037cc914(int mode);
extern void FUN_037cc92c(int mode);
extern int FUN_037d35bc(TpSample* pos, u32 param, u16* count);
extern void FUN_037ce6fc(TpSample* pos, u16 count);

#if ARM7_FUNCTION == 1
// rom: 0x037cf9f4 FUN_037cf9f4
int FUN_037cf9f4(void) {
    u32 *p = (u32*)&data_037feb40;
    p[3] = -3;
    p[4] = 0;
    p[7] = 0;
    p[6] = 0;
    p[5] = 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037ce9e0 FUN_037ce9e0
void FUN_037ce9e0(u32 arg) {
    union { SharedFlags f; HalfPair h; } v;
    if (SPIi_SendCommandMessage(0, 16, 1, arg) == 0) {
        u16 result = arg & 0xff;
        v.f.field = 3;
        *(HalfPair*)0x02ffffaa = v.h;
        SPIi_ReturnResult(16, result);
    }
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037d33a0 FUN_037d33a0
void FUN_037d33a0(TscRequest* req, TscContext* ctx) {
    TpSample pos;
    u16 count;
    int irq = OS_DisableIrq();
    if (FUN_037cc8f8(0) == 0) {
        OS_RestoreIrq(irq);
        SPIi_ReturnResult(req->command, 4);
        return;
    }
    FUN_037cc914(0);
    OS_RestoreIrq(irq);
    if (FUN_037d35bc(&pos, ctx->param, &count) == 1) {
        FUN_037ce6fc(&pos, count);
        ((vu16*)0x02ffffaa)[0] = ((u16*)&pos)[0];
        ((vu16*)0x02ffffaa)[1] = ((u16*)&pos)[1];
    }
    if (req->command == 0) {
        SPIi_ReturnResult(req->command, 0);
    } else {
        u16 result = req->result & 0xff;
        SPIi_ReturnResult(req->command, result);
    }
    FUN_037cc92c(0);
}
#endif
