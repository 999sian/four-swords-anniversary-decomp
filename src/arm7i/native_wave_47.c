/* ARM7i slice 47 functions, derived from ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define S8(p, o) (*(s8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FP(p, o) (*(void**)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
#define REG16(a) (*(volatile u16*)(a))
#define REG32(a) (*(volatile u32*)(a))


#if ARM7I_FUNCTION == 0x02fc4188
extern u8* data_02fcc1cc;
extern void func_03043bb4(u32 reg, u32 value);
extern void func_02fc3bb8(int value);
extern void func_02fc49bc(u32 setMask, int clearMask, int force);
union Arg02FC4188 { u32 word; u16 halves[2]; };
struct Args02FC4188 { union Arg02FC4188 value; u32 b; u32 c; u32 d; };
u16 ARM7i_02FC4188(volatile struct Args02FC4188 args)
{
    u32 reg;
    u32 value;
    value = args.value.word;
    reg = 0x04004826;
    if (value == 0x200)
        func_03043bb4(reg, 0x200);
    else
        func_03043bb4(reg, (u16)value);
    reg = 0x04004804;
    func_03043bb4(reg, args.value.halves[0]);
    func_03043bb4(reg + 2, args.value.halves[1]);
    func_02fc3bb8(16);
    func_02fc49bc(0xf9ff0008, 0, 0);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc1534
extern u8 data_02fcc1c4[];
extern u8 data_02fdd468[], data_02fdd424[];
extern int func_02fc4bc8(u16 v, u32 mask);
extern void ARM7i_02FC0BC8(u32 code);
extern u32 func_02fc1688(void);
extern int ARM7i_Apply_02FC1144(u8* p);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void ARM7i_02FC0FC0(void);
extern void func_02fc2258(void);
extern void func_02fc4664(void);
u32 ARM7i_02FC1534(u16 mask)
{
    u8* p;
    u8* dst;
    u32 r;
    u32 v;
    if (mask & 1) {
        if (func_02fc4bc8(*(volatile u16*)0x0400481c, 32) != 0) {
            ARM7i_02FC0BC8(0x400);
            F32(FPTR(data_02fcc1c4, 8), 52) = func_02fc1688();
        }
    }
    if (mask & 2) {
        ARM7i_02FC0BC8(0x401);
        if (ARM7i_Apply_02FC1144(FPTR(data_02fcc1c4, 8)) == 0)
            goto tail;
        p = FPTR(data_02fcc1c4, 4);
        if (p == 0 || F16(p, 66) != 1 || ARM7i_Apply_02FC1144(p) != 0) {
            F32(FPTR(data_02fcc1c4, 8), 52) = func_02fc1688();
        } else {
            r = 512;
            /* absolute-address store: the ROM keeps it ordered before the reload below */
            *(u32*)0x037fc4bc = r;
            p = FPTR(data_02fcc1c4, 4);
            if (p != 0) {
                switch (F16(p, 66)) {
                case 0:
                    dst = data_02fdd468;
                    break;
                case 1:
                    dst = data_02fdd424;
                    break;
                default:
                    goto check;
                }
                func_037c7668(p, dst, 68);
                r = 0;
                if (FPTR(data_02fcc1c4, 8) == dst) {
                    *(volatile u16*)0x04004824 = F16(FPTR(data_02fcc1c4, 8), 60);
                    *(volatile u16*)0x04004828 = F16(FPTR(data_02fcc1c4, 8), 62);
                }
            }
check:
            if (r != 0) {
                v = 0x200;
                goto store;
            }
        }
        ARM7i_02FC0FC0();
    }
tail:
    func_02fc2258();
    func_02fc4664();
    v = F32(FPTR(data_02fcc1c4, 8), 52);
store:
    F32(FPTR(data_02fcc1c4, 8), 52) = v;
    return F32(FPTR(data_02fcc1c4, 8), 52);
}
#endif

#if ARM7I_FUNCTION == 0x02fc1490
extern u8 data_02fdd2a0[], data_02fdd468[], data_02fdd424[];
extern u16 data_02fe1604;
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void ARM7i_02FC10FC(void* p);
extern void ARM7i_02FC3B20(int set);
extern void func_02fc2f28(u32 reg, u32 mask);
u32 ARM7i_02FC1490(void)
{
    u32 state;
    F32(data_02fdd2a0, 12) = 0;
    data_02fe1604 = 0;
    ARM7i_02FC10FC(data_02fdd468);
    ARM7i_02FC10FC(data_02fdd424);
    state = func_037c6ec0();
    REG16(0x04004900) = 0x402;
    REG16(0x04004900) = 0;
    REG16(0x04004904) = 0;
    REG16(0x04004908) = 1;
    ARM7i_02FC3B20(0);
    func_02fc2f28(0x04004828, 0xfffa);
    F16(data_02fdd2a0, 0) = 4;
    /* absolute-address store: the ROM schedules this pool word like a constant, not a symbol */
    *(u16*)0x02fe1606 = 0;
    func_037c6ed4(state);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc1e98
struct Dma02FC1E98 { u16 rx; u16 aux; };
struct St02FC1E98 { u32 f0, f4, f8; };
extern struct Dma02FC1E98 data_02fcc1c4;
extern struct St02FC1E98 data_02fdd2a0;
extern u32 data_037fc4bc;
extern void (*data_02fe15f8)(void);
extern u32 data_02fe1600;
extern void ARM7i_02FC1220(void);
extern void ARM7i_02FC10B0(u32 arg, u32 n);
extern void ARM7i_02FCD5C0(void);
extern void ARM7i_02FCD5E0(void);
extern void ARM7i_02FC30E8(void);
extern void ARM7i_02FC32D4(void);
extern void ARM7i_02FC336C(void);
extern u32 func_03043a20(u32 buf, u32 count, u32 sector);
extern void func_037ddc7c(u32 ch);
extern void func_037ddd80(u32 ch, u32 v);
extern void func_037ddd70(u32 ch, u32 v);
extern void func_037ddb8c(u32 ch, u32 src, void* dst, u32 size, void (*cb)(void), u32 arg, u32 mode);
extern void func_037ddac0(u32 ch, u32 src, u32 dst, u32 size, u32 a, u32 b);
int ARM7i_02FC1E98(void* buf, u32 count, u32 arg)
{
    int result = 0;
    u32 done = 0;
    u32 n;
    u32 rest;
    if (data_02fcc1c4.rx == 0xff)
        return 0x200;
    ARM7i_02FC1220();
    while (result == 0 && done < count) {
        rest = count - done;
        n = 0xffff0 / data_037fc4bc;
        REG16(0x04004900) = (REG16(0x04004900) & ~0x1000) | 0x800;
        if (n > rest)
            n = rest;
        REG16(0x04004904) = data_037fc4bc;
        REG16(0x04004908) = n;
        REG16(0x04004900) |= 2 | 0x400;
        REG16(0x040048d8) = 2;
        ARM7i_02FCD5C0();
        func_037ddc7c(data_02fcc1c4.rx);
        func_037ddd80(data_02fcc1c4.rx, 16);
        func_037ddd70(data_02fcc1c4.rx, 0x40000);
        func_037ddb8c(data_02fcc1c4.rx, 0x0400440c, buf, data_037fc4bc * n, ARM7i_02FC30E8, 0, 0x0b000000);
        if (data_02fcc1c4.aux == 0xff) {
            data_02fe15f8 = ARM7i_02FC32D4;
        } else {
            func_037ddc7c(data_02fcc1c4.aux);
            func_037ddd80(data_02fcc1c4.aux, 16);
            func_037ddd70(data_02fcc1c4.aux, 0x40000);
            func_037ddac0(data_02fcc1c4.aux, 0x0400490c, 0x04004408, 64, 0, 0);
            data_02fe15f8 = ARM7i_02FC336C;
        }
        ARM7i_02FC10B0(arg, n);
        data_02fe1600 = 1;
        data_02fdd2a0.f8 = 1;
        result = func_03043a20((u32)buf, n, arg);
        data_02fdd2a0.f8 = 0;
        data_02fe1600 = 0;
        ARM7i_02FCD5E0();
        done += n;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc243c
struct Dma02FC243C { u16 rx; u16 aux; };
struct St02FC243C { u32 f0, f4, f8; u8 pad0c[0x28]; u32 f34; };
extern struct Dma02FC243C data_02fcc1c4;
extern struct St02FC243C data_02fdd2a0;
extern u32 data_037fc4bc;
extern void (*data_02fe15f8)(void);
extern u32 data_02fe1600;
extern void ARM7i_02FC1220(void);
extern void ARM7i_02FC10B0(u32 arg, u32 n);
extern void ARM7i_02FCD5C0(void);
extern void ARM7i_02FCD5E0(void);
extern void ARM7i_02FC33F8(void);
extern void ARM7i_02FC34C8(void);
extern void ARM7i_Nop_02FC3848(void);
extern int ARM7i_03043748(void* buf, u32 n, u32 arg);
extern void func_037ddc7c(u32 ch);
extern void func_037ddd80(u32 ch, u32 v);
extern void func_037ddd70(u32 ch, u32 v);
extern void func_037ddbf4(u32 ch, void* src, u32 dst, u32 size, u32 cb, u32 arg, u32 mode);
extern void func_037ddb24(u32 ch, void* src, u32 dst, u32 size, u32 cb, u32 arg, u32 mode);
extern void func_037ddac0(u32 ch, u32 src, u32 dst, u32 size, u32 a, u32 b);
int ARM7i_02FC243C(void* buf, u32 count, u32 arg)
{
    int result = 0;
    u32 done = 0;
    u32 n;
    u32 rest;
    if (data_02fcc1c4.rx == 0xff)
        return 0x200;
    ARM7i_02FC1220();
    while (result == 0 && done < count) {
        rest = count - done;
        n = 0xffff0 / data_037fc4bc;
        if (n > rest)
            n = rest;
        if (count > 1)
            REG16(0x04004900) = (REG16(0x04004900) & ~0x800) | 0x1000;
        else
            REG16(0x04004900) = REG16(0x04004900) & ~0x1800;
        REG16(0x04004904) = data_037fc4bc;
        REG16(0x04004908) = n;
        REG16(0x04004900) |= 2 | 0x400;
        REG16(0x040048d8) = 2;
        ARM7i_02FCD5C0();
        func_037ddc7c(data_02fcc1c4.rx);
        func_037ddd80(data_02fcc1c4.rx, 16);
        func_037ddd70(data_02fcc1c4.rx, 0x40000);
        if (data_02fdd2a0.f34 & 0x40)
            func_037ddbf4(data_02fcc1c4.rx, buf, 0x04004408, data_037fc4bc * n, 0, 0, 0x0a000000);
        else
            func_037ddb24(data_02fcc1c4.rx, buf, 0x04004408, data_037fc4bc * n, 0, 0, 0x0a000000);
        if (n > 1) {
            if (data_02fcc1c4.aux == 0xff) {
                data_02fe15f8 = ARM7i_02FC33F8;
            } else {
                func_037ddc7c(data_02fcc1c4.aux);
                func_037ddd80(data_02fcc1c4.aux, 16);
                func_037ddd70(data_02fcc1c4.aux, 0x40000);
                func_037ddac0(data_02fcc1c4.aux, 0x0400440c, 0x0400490c, 64, 0, 0);
                data_02fe15f8 = ARM7i_02FC34C8;
            }
        } else {
            data_02fe15f8 = ARM7i_Nop_02FC3848;
        }
        ARM7i_02FC10B0(arg, n);
        data_02fe1600 = 1;
        data_02fdd2a0.f8 = 1;
        result = ARM7i_03043748(buf, n, arg);
        data_02fdd2a0.f8 = 0;
        data_02fe1600 = 0;
        ARM7i_02FCD5E0();
        done += n;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc1280
struct Dma02FC1280 { u16 rx; u16 aux; };
struct St02FC1280 { u32 f0, f4, f8, fc, f10; u8 pad14[8]; u32 f1c; u32 f20; u32 f24; u8 pad28[8]; u32 f30; };
extern struct Dma02FC1280 data_02fcc1c4;
extern struct St02FC1280 data_02fdd2a0;
extern u8 data_02fdd384[], data_02fdd344[], data_02fdd2b4[], data_02fdd364[], data_02fdd2c0[];
extern u8 data_02fdd324[], data_02fdd2f0[], data_02fdd304[], data_02fdd2b8[];
extern u8 data_02fdd550[], data_02fdd4ac[];
extern u8 data_02fdd5f4[0x2000], data_02fdf5f4[0x2000];
extern u16 data_02fe15f4;
extern void func_037c6394(void);
extern int func_037c6598(void);
extern void func_037c65a8(void* p);
extern u32 func_037c6408(void);
extern void func_037c5518(void* q, void* buf, int n);
extern void func_037c4d20(void* thread, void (*fn)(void), void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
extern void ARM7i_02FC2858(void);
extern void func_03043354(void);
extern void ARM7i_Reset_02FC0D30(void);
extern void ARM7i_02FC1220(void);
extern int ARM7i_02FC1490(void);
extern void ARM7i_02FC628C(void);
extern u16 ARM7i_DisableIme_02FC1268(void);
extern void ARM7i_Init481C_02FC3B88(void);
static inline u32 ClearIrqMask(u32 mask) { return REG32(0x0380fff8) &= ~mask; }
static inline u16 SetIme(u16 value) { u16 old = REG16(0x04000208); REG16(0x04000208) = value; return old; }
int ARM7i_02FC1280(int rx, int aux)
{
    int result;
    u16 ime;
    if (rx < 4 || rx == 0xff)
        data_02fcc1c4.rx = rx;
    else
        return 0x200;
    if (aux < 4 || aux == 0xff)
        data_02fcc1c4.aux = aux;
    else
        return 0x200;
    if (data_02fdd2a0.f1c == 0) {
        func_037c6394();
        if (func_037c6598() != 0)
            func_037c65a8(data_02fdd384);
        if (data_02fdd2a0.f30 != 0)
            data_02fdd2a0.f24 = func_037c6408() * 64000 / 0x82ea;
        func_037c5518(data_02fdd344, data_02fdd2b4, 1);
        func_037c5518(data_02fdd364, data_02fdd2c0, 1);
        func_037c5518(data_02fdd324, data_02fdd2f0, 5);
        func_037c5518(data_02fdd304, data_02fdd2b8, 1);
        func_037c4d20(data_02fdd550, ARM7i_02FC2858, 0, data_02fdf5f4 + sizeof(data_02fdf5f4), sizeof(data_02fdf5f4), 10);
        func_037c5030(data_02fdd550);
        REG32(0x0380ffc0) &= ~0x100;
        ClearIrqMask(1 << (data_02fcc1c4.rx + 28));
        func_037c4d20(data_02fdd4ac, func_03043354, 0, data_02fdd5f4 + sizeof(data_02fdd5f4), sizeof(data_02fdd5f4), 9);
        func_037c5030(data_02fdd4ac);
        data_02fdd2a0.f1c = 1;
    }
    data_02fdd2a0.f10 = 0;
    ARM7i_Reset_02FC0D30();
    ARM7i_02FC1220();
    result = ARM7i_02FC1490();
    ARM7i_02FC628C();
    ime = ARM7i_DisableIme_02FC1268();
    data_02fe15f4 = REG16(0x0400481c);
    ARM7i_Init481C_02FC3B88();
    SetIme(ime);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2858
struct Ctx02FC2858 { u8 pad0[0x2c]; u16 h2c; u8 pad2e[6]; u32 f34; };
struct Cur02FC2858 { u16 rx; u16 aux; u8* b; struct Ctx02FC2858* ctx; };
struct St02FC2858 { u32 f0, f4, f8, fc, f10; u8 pad14[0x10]; u32 f24; u8 pad28[4]; u32 f2c; u32 f30; };
struct Req02FC2858 { u32 f0, f4, f8; u8 padc[0xc]; u32 cmd; u32 f1c; };
typedef int (*Io02FC2858)(void* buf, u32 count, u32 arg);
extern struct Cur02FC2858 data_02fcc1c4;
extern struct St02FC2858 data_02fdd2a0;
extern u32 data_037fc4bc;
extern u16 data_02fe15f4;
extern u8 data_02fdd344[], data_02fdd364[];
extern void func_037c56fc(void* q, void* msg, int flags);
extern void func_037c5540(void* q, void* msg, int flags);
extern void func_037c55cc(void* q, void* msg, int flags);
extern u32 func_037c5378(void);
extern u32 func_037c6408(void);
extern int func_02fc4bc8(u16 value, u32 mask);
extern void ARM7i_SetBits34_02FC4AEC(u32 bits);
extern u32 ARM7i_02FC1534(u16 mask);
extern void ARM7i_02FC0BC8(u32 code);
extern void ARM7i_Call_02FC464C(void);
extern void ARM7i_03043BB4(u32 reg, u32 value);
extern void ARM7i_NandHalf_02FC2F8C(u32 reg, u32 mask);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
extern u16 ARM7i_DisableIme_02FC1268(void);
extern void ARM7i_02FC3A2C(u16 status, int on);
extern void ARM7i_02FC3AAC(u16 status, int on);
extern int ARM7i_02FC2C24(Io02FC2858 io, u32 max, struct Req02FC2858* req);
extern int ARM7i_02FC0EE4(Io02FC2858 io, u32 max, struct Req02FC2858* req);
extern void ARM7i_02FC0D4C(u32 v);
extern int ARM7i_02FC2198(void* buf, u32 count, u32 arg);
extern int ARM7i_02FC2090(void* buf, u32 count, u32 arg);
extern int ARM7i_02FC1E98(void* buf, u32 count, u32 arg);
extern int ARM7i_02FC2810(void* buf, u32 count, u32 arg);
extern int ARM7i_02FC2674(void* buf, u32 count, u32 arg);
extern int ARM7i_02FC243C(void* buf, u32 count, u32 arg);
static inline u16 SetIme(u16 value) { u16 old = REG16(0x04000208); REG16(0x04000208) = value; return old; }
void ARM7i_02FC2858(void)
{
    void* msg;
    volatile u16 status;
    struct Req02FC2858* req;
    int result;
    u16 ime;
    u32 v;
    u32 id;
    for (;;) {
        func_037c56fc(data_02fdd344, &msg, 1);
        req = msg;
        if (REG16(0x04004802) == 0 || data_02fdd2a0.f10 != 0) {
            ARM7i_SetBits34_02FC4AEC(0x80);
            result = data_02fcc1c4.ctx->f34;
        } else {
            switch (req->cmd) {
            case 0:
                result = ARM7i_02FC1534(req->f8);
                break;
            case 8:
                data_02fdd2a0.f2c = 0;
                data_02fcc1c4.ctx->f34 = 0;
                ARM7i_02FC0BC8(0x400);
                ARM7i_Call_02FC464C();
                ARM7i_03043BB4(0x04004804, 0);
                ARM7i_03043BB4(0x04004806, data_02fcc1c4.ctx->h2c);
                ARM7i_NandHalf_02FC2F8C(0x0400481e, 0x807f);
                ARM7i_NandHalf_02FC2F8C(0x0400481c, 1);
                ARM7i_03043BB4(0x04004800, 13);
                while (func_02fc4bc8(REG16(0x0400481c), 1) == 0) {
                    if (func_02fc4bc8(REG16(0x0400481e), 0x807f) != 0)
                        break;
                }
                ARM7i_Clear4824Bit8_02FC4664();
                ime = ARM7i_DisableIme_02FC1268();
                status = REG16(0x0400481c);
                ARM7i_NandHalf_02FC2F8C(0x0400481c, 0x18);
                if (func_02fc4bc8(data_02fe15f4, 32) != 0) {
                    if (func_02fc4bc8(status, 32) != 0) {
                        if (REG16(0x0400481e) & 0x40) {
                            ARM7i_02FC3A2C(status, 1);
                            ARM7i_02FC3AAC(status, 1);
                        }
                    } else {
                        ARM7i_02FC3A2C(status, 1);
                    }
                } else if (func_02fc4bc8(status, 32) != 0) {
                    ARM7i_02FC3AAC(status, 1);
                }
                data_02fe15f4 = status;
                SetIme(ime);
                break;
            case 0x81:
                result = ARM7i_02FC2C24(ARM7i_02FC2198, 0xffff, req);
                break;
            case 0x82:
                result = ARM7i_02FC2C24(ARM7i_02FC2090, 0xffff, req);
                break;
            case 0xa2:
                result = ARM7i_02FC0EE4(ARM7i_02FC2090, 0xffff, req);
                break;
            case 0x85:
                result = ARM7i_02FC2C24(ARM7i_02FC1E98, 0xffff0 / data_037fc4bc, req);
                break;
            case 0xa5:
                result = ARM7i_02FC0EE4(ARM7i_02FC1E98, 0xffff0 / data_037fc4bc, req);
                break;
            case 3:
                result = ARM7i_02FC2C24(ARM7i_02FC2810, 0xffff, req);
                ARM7i_02FC0D4C(req->f1c);
                break;
            case 4:
                result = ARM7i_02FC2C24(ARM7i_02FC2674, 0xffff, req);
                ARM7i_02FC0D4C(req->f1c);
                break;
            case 0x44:
                result = ARM7i_02FC2C24(ARM7i_02FC2674, 0xffff, req);
                ARM7i_02FC0D4C(req->f1c);
                break;
            case 6:
                result = ARM7i_02FC2C24(ARM7i_02FC243C, 0xffff0 / data_037fc4bc, req);
                ARM7i_02FC0D4C(req->f1c);
                break;
            case 0x46:
                result = ARM7i_02FC2C24(ARM7i_02FC243C, 0xffff0 / data_037fc4bc, req);
                ARM7i_02FC0D4C(req->f1c);
                break;
            case 9:
                v = req->f8;
                id = func_037c5378();
                if ((id & 0xff000000) == 0x01000000 && (id & 0xc00000) == 0x800000) {
                    result = 4;
                    break;
                }
                if (data_02fdd2a0.f30 == 0 && v != 0)
                    data_02fdd2a0.f24 = func_037c6408() * 64000 / 0x82ea;
                data_02fdd2a0.f30 = v;
                result = 0;
                break;
            default:
                result = 1;
                break;
            }
        }
        msg = (void*)result;
        func_037c5540(data_02fdd364, (void*)result, 1);
        func_037c55cc(data_02fdd344, &msg, 1);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc0948
extern u8 data_02fdd344[], data_02fdd364[];
extern int func_037c5540(void* q, void* msg, int flags);
extern int func_037c55cc(void* q, void* msg, int flags);
/* 0x02fdd298 is written through a fixed-address pointer: the ROM keeps the +4 store first with base 0x02fdd298 */
struct Cb02FC0948 { void* callback; u32 b; };
u32 ARM7i_02FC0948(u32 a, u32 b, void* callback)
{
    struct Cb02FC0948* cb = (struct Cb02FC0948*)0x02fdd298;
    void* reply;
    struct { u32 a, b, c, pad0, pad1, e, cmd, d; } msg;
    cb->b = b;
    cb->callback = callback;
    msg.c = a;
    msg.cmd = 0;
    reply = &msg;
    func_037c5540(data_02fdd344, reply, 1);
    func_037c55cc(data_02fdd364, &reply, 1);
    return (u32)reply;
}
#endif
