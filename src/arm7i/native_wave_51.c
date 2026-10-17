/* ARM7i slice A7I_51 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
typedef unsigned long long u64;

/* Field access at ROM-observed byte offsets. */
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
#define IME (*(vu16*)0x04000208)
#define SHARED (*(u8**)0x0380fff4)
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02f8dde4
extern u8 data_02fce79c[];
extern void ARM7i_PushRing_02F88554(u32 value);
extern int ARM7i_RingAverageLevel_02F885D0(void);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02f8e56c(u16 v);
extern void func_02f8e0ac(void);
void ARM7i_02F8DDE4(void) {
    int ok;
    int flag;
    u8* st = FPTR(data_02fce79c, 0x550);
    u32 s;
    F16(st, 0xce) = 0;
    F16(st, 0x88) = 1;
    F16(st, 0xc0)--;
    if (F16(st, 0xc0) == 0) {
        if (F16(st, 0xbe) == 0xffff)
            F16(st, 0xbe) = 4;
        ARM7i_PushRing_02F88554((u8)F16(st, 0xbe));
        F16(st, 0xbc) = ARM7i_RingAverageLevel_02F885D0();
        F16(st, 0xbe) = 0xffff;
        F16(st, 0xc0) = 1;
    }
    if (F16(st, 0) == 9) {
        s = func_037c6ec0();
        if (F16(st, 0x182) == 0) {
            S16(st, 0x62) = 0;
            func_037c6ed4(s);
            return;
        }
        ok = 1;
        if (S16(st, 0x62) > 0 && S16(st, 0x64) > 0)
            ok = 0;
        if (S16(st, 0x62) < 0)
            S16(st, 0x62) = 0;
        S16(st, 0x62) += S16(st, 0x7c2);
        if (S16(st, 0x62) > 256)
            S16(st, 0x62) = 256;
        S16(st, 0x64) = F16(st, 0x7c4);
        flag = ok && S16(st, 0x62) > 0 && S16(st, 0x64) > 0;
        func_037c6ed4(s);
        if (flag)
            func_02f8e56c(0xffff);
        if (F16(st, 0x7c6) == 1) {
            F16(st, 0xa0)--;
            if (F16(st, 0xa0) == 0) {
                F16(st, 0x9e) = 1;
                F16(st, 0xa0) = 60;
            }
        }
    } else if (F16(st, 0) == 10) {
        s = func_037c6ec0();
        flag = 0;
        if (F32(st, 0x734) != 1) {
            flag = 1;
            F16(st, 0x60) = 0;
        }
        func_037c6ed4(s);
        if (flag == 1)
            func_02f8e0ac();
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9392c
struct Msg_02F9392C { u16 type; u16 code; u16 arg; };
typedef void (*Callback_02F9392C)(struct Msg_02F9392C* msg);
struct G_02F9392C { u8 pad[0x22e4]; Callback_02F9392C cb; };
extern u8 data_02fd0d30[];
extern struct G_02F9392C data_02fced30;
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c7548(const void* src, void* dst, u32 size);
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern int func_03041858(void* buf, u32 ctx);
extern void func_02f90a38(int v);
#pragma opt_propagation off
void ARM7i_02F9392C(u8* req)
{
    u8* st = FPTR(data_02fd0d30, 0x2d4);
    struct G_02F9392C* g = &data_02fced30;
    struct Msg_02F9392C msg;
    u32 ctx = F32(st, 0x28);
    void* buf;
    u8* dst;
    F32(data_02fd0d30, 0x2e4) = F32(req, 16);
    dst = FPTR(req, 4);
    if (F16(req, 2) >= 14) {
        func_037c7668(req + 8, dst, 6);
        func_037c7668(st + 0x40, dst + 6, 6);
    }
    buf = func_03041430(F16(req, 2));
    if (buf != 0) {
        u32 size;
        func_03041614(buf, F16(req, 2));
        size = (F16(req, 2) + 3) & ~3;
        func_037c7548(FPTR(req, 4), func_0304177c(buf), size);
        if (func_03041858(buf, ctx) == 0) {
            func_02f90a38(27);
            return;
        }
    }
    {
        Callback_02F9392C cb = g->cb;
        if (cb != 0) {
            msg.type = 27;
            msg.code = 9;
            if (cb != 0)
                cb(&msg);
            g->cb = 0;
        }
    }
    func_02f90a38(27);
}
#pragma opt_propagation reset
#endif
