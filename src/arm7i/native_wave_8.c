/* ARM7i autoload-1 functions 0x02fb9e28..0x02fc1268, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

/* Context block pointer used by the 0x02fbe230 slot table (+0x2a4: slots of 0x7c bytes). */
extern u8* data_02fdcd00;

#if ARM7I_FUNCTION == 0x02fba984
int ARM7i_IsKnownCode_02FBA984(int code)
{
    if (code == 1 || code == 4 || code == 6 || code == 14 || code == 11 || code == 12 || code == 85)
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fba274
extern int func_02fb2980(u8* a, u32 b);
int ARM7i_Func_02FBA274(u8* a, u8* b)
{
    if (F32(a, 0x28) == 8 && F32(b, 8) == F32(a, 0x2c))
        return 0;
    return func_02fb2980(a, F32(b, 8));
}
#endif

#if ARM7I_FUNCTION == 0x02fbafd8
extern void func_03043280(u8* buf);
extern void func_03043324(void* x, u8* buf);
void* ARM7i_Func_02FBAFD8(void* x)
{
    u8 buf[16];
    func_03043280(buf);
    func_03043324(x, buf);
    return x;
}
#endif

#if ARM7I_FUNCTION == 0x02fbbbc4
extern int func_02fbbbf0(u8* a, u32 b, u32 mask);
int ARM7i_Func_02FBBBC4(u8* a, u32 b)
{
    if (F32(a, 0x28) == 8)
        return func_02fbbbf0(a, b, 0x0fffffff);
    else
        return func_02fbbbf0(a, b, 0xffff);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc320
extern int func_02fbc220(void* x);
extern int func_02fbc3bc(void* x);
int ARM7i_Func_02FBC320(void* x)
{
    return func_02fbc220(x) && func_02fbc3bc(x);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc354
extern int func_02fbc220(void* x);
extern int func_02fbc490(void* x);
int ARM7i_Func_02FBC354(void* x)
{
    return func_02fbc220(x) && func_02fbc490(x);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc388
extern int func_02fbc220(void* x);
extern int func_02fbc2b4(void* x);
int ARM7i_Func_02FBC388(void* x)
{
    return func_02fbc220(x) && func_02fbc2b4(x);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc7dc
extern void func_02fbac38(u8* p, int c);
void ARM7i_SetDrivePrefix_02FBC7DC(u8* p, int drive)
{
    func_02fbac38(p, (u8)(drive + 'A'));
    func_02fbac38(p + 2, ':');
    p[4] = 0;
    p[5] = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc810
extern void func_02fb5180(void);
void ARM7i_TailCall_02FBC810(void) { func_02fb5180(); }
#endif

#if ARM7I_FUNCTION == 0x02fbc81c
extern void func_037c5794(void);
void ARM7i_TailCall_02FBC81C(void) { func_037c5794(); }
#endif

#if ARM7I_FUNCTION == 0x02fbc828
extern void func_037c57e8(void);
void ARM7i_TailCall_02FBC828(void) { func_037c57e8(); }
#endif

#if ARM7I_FUNCTION == 0x02fbc834
extern u32 data_037fc5ac[];
u32 ARM7i_GetWord_02FBC834(void) { return data_037fc5ac[1]; }
#endif

#if ARM7I_FUNCTION == 0x02fbd2a0
extern int func_02fb702c(u32 a, u32 b, u8* c, int d, int e);
int ARM7i_Func_02FBD2A0(u8* p)
{
    return func_02fb702c(F32(FPTR(p, 0x14), 0x34), F32(p, 0x18), p + 0x1c, 1, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbd6c4
void ARM7i_HashInsert_02FBD6C4(u8* table, u8* node)
{
    u32 index = F32(node, 0x18) & F32(table, 0x28);
    F32(node, 8) = ((u32*)FPTR(table, 0x2c))[index];
    ((u8**)FPTR(table, 0x2c))[index] = node;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe038
u8* ARM7i_HashFind_02FBE038(u8* table, u32 key)
{
    u8* node = ((u8**)FPTR(table, 0x3c))[key & F32(table, 0x30)];
    while (node != 0) {
        if (F32(node, 0x10) == key)
            return node;
        node = FPTR(node, 8);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe3f0
extern u8* func_02fbe230(void);
int ARM7i_SetSlotWord4_02FBE3F0(u32 value)
{
    F32(func_02fbe230(), 4) = value;
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe40c
extern u8* func_02fbe230(void);
u32 ARM7i_GetSlotWord4_02FBE40C(void) { return F32(func_02fbe230(), 4); }
#endif

#if ARM7I_FUNCTION == 0x02fbe420
extern void func_02fb51e4(int a, int b);
extern void func_02fb522c(void* x, int b);
void ARM7i_Func_02FBE420(void* x)
{
    func_02fb51e4(0x7d2, 0);
    func_02fb522c(x, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe500
u32 ARM7i_GetContextWordC_02FBE500(void) { return F32(data_02fdcd00, 0xc); }
#endif

#if ARM7I_FUNCTION == 0x02fbf214
extern int func_02fb70e4(u32 a, u32 b, u8* c, u16 d, int e);
int ARM7i_Func_02FBF214(u8* p, int value)
{
    return func_02fb70e4(F32(FPTR(p, 0x14), 0x34), F32(p, 0x18), p + 0x1c, (u16)value, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc03b0
extern int func_02fb54a8(void** out, void* x);
extern int func_02fc03e4(void* p);
int ARM7i_Func_02FC03B0(void* x)
{
    void* p;
    int result = 0;
    if (func_02fb54a8(&p, x))
        result = func_02fc03e4(p);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0908
extern u32 data_02fdd298[];
int ARM7i_SetIfFree1_02FC0908(u32 value)
{
    if (data_02fdd298[1] == 0) {
        data_02fdd298[1] = value;
        return 0;
    }
    return 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0928
extern u32 data_02fdd298[];
int ARM7i_SetIfFree0_02FC0928(u32 value)
{
    if (data_02fdd298[0] == 0) {
        data_02fdd298[0] = value;
        return 0;
    }
    return 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0d30
extern u32 data_037fb490[];
void ARM7i_Reset_02FC0D30(void)
{
    data_037fb490[1] = 0;
    data_037fb490[2] = -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0d4c
extern u32 data_037fb490[];
void ARM7i_ResetIfOwner_02FC0D4C(u32 owner)
{
    if (owner == data_037fb490[0]) {
        data_037fb490[1] = 0;
        data_037fb490[2] = -1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc1060
extern void func_037c355c(void);
void ARM7i_TailCall_02FC1060(void) { func_037c355c(); }
#endif
