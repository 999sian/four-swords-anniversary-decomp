/* ARM7i slice A7I_52 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
typedef unsigned long long u64;

/* Field access at ROM-observed byte offsets. */
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
/* ARM7 shared-area pointer (fixed address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02fa3fa0
extern u8* data_02fcbba0;
extern u8* ARM7i_02FA340C(const char* a, const char* b);
extern u8* func_02fa2150(u32 size);
extern void func_02fa21e0(void* p);
extern void func_02fa2288(void* p, int value, u32 n);
extern void func_02fa2230(void* dst, void* src, u32 n);
extern void ARM7i_02FA32EC(u8* net);
extern void func_02fa3234(u8* net);
extern u32 func_037c7c80(const u8* s);
extern void func_037c7668(const u8* src, u8* dst, u32 n);
extern void ARM7i_Nop_02FA330C(u8* net);
extern int ARM7i_02FA315C(u8* cfg, u8* net);
u8* ARM7i_02FA3FA0(void)
{
    u8* cfg;
    u8* net;
    u8** out = 0;
    int err = 0;
    int len;

    cfg = ARM7i_02FA340C(0, 0);
    if (cfg == 0)
        return 0;
    net = func_02fa2150(228);
    if (net == 0) {
        func_02fa21e0(cfg);
        return 0;
    }
    func_02fa2288(net, 0, 228);
    F32(net, 8) = 0;
    ARM7i_02FA32EC(net);
    FPTR(net, 16) = func_02fa2150(32);
    if (FPTR(net, 16) == 0) {
        func_02fa3234(net);
        func_02fa21e0(cfg);
        return 0;
    }
    func_02fa2230(FPTR(net, 16), data_02fcbba0 + 4, 32);
    len = (u16)func_037c7c80(data_02fcbba0 + 4);
    if (len >= 32)
        len = 32;
    F32(net, 20) = len;
    F32(net, 0x5c) = F32(data_02fcbba0, 0x24);
    F32(net, 0x58) = F32(data_02fcbba0, 0x28);
    F32(net, 0x50) = F32(data_02fcbba0, 0x2c);
    F32(net, 0x54) = F32(data_02fcbba0, 0x30);
    FPTR(net, 0x4c) = (u8*)out;
    func_037c7668(data_02fcbba0 + 0x38, net + 0x28, 32);
    F32(net, 0x48) = 1;
    if (F32(net, 0x4c) != 0) {
        if (F32(net, 0x48) != 0)
            err++;
        ARM7i_Nop_02FA330C(net);
    }
    if (F32(net, 0x58) & 2) {
        if (F32(net, 0x48) == 0)
            err++;
    }
    if (F32(net, 0x54) & 0x10) {
        if (!(F32(net, 0x50) & 0x10))
            F32(net, 0x54) &= ~0x10;
    }
    if (err != 0) {
        func_02fa3234(net);
        net = 0;
    }
    if (out != 0)
        *out = net;
    if (ARM7i_02FA315C(cfg, net) != 0) {
        func_02fa3234(net);
        func_02fa21e0(cfg);
        return 0;
    }
    F32(cfg, 16) = 2;
    FPTR(cfg, 0) = net;
    return cfg;
}
#endif

#if ARM7I_FUNCTION == 0x02faca70
extern void func_037c3dac(void* dst, u32 n);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_037c7798(const void* a, const void* b, u32 n);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int ARM7i_02FAE2B0(int ctx, const void* addr, u16 v);
extern int ARM7i_02FAE330(void* ctx);
extern int ARM7i_02FAE18C(u8* a, u8 b, u8 c, u8 d, u32 e, u8 f, u32 g, u8 h, u32 len, const void* src, const void* mac, u16 x, u32 y);
extern void ARM7i_02FABD68(u8* p);
/* Install (or refresh) the pairwise key held at d+0x94; returns 0 on success, -1 on failure. */
int ARM7i_02FACA70(u8* d, u8 idx, u32 len, const u8* key, u16 x, const u8* mac)
{
    u8 zero[6];
    int err;
    int r;
    int diff;
    u32 cur;

    func_037c3dac(zero, 6);
    if (F32(d, 0x34) == 0)
        return -1;
    if (len == 0 || len - 1 > 32)
        return -1;
    cur = F8(d, 0x23d);
    if (cur != 0) {
        if (cur != len)
            diff = 1;
        else if (func_037c7798(d + 0x94, key, cur) != 0)
            diff = 1;
        else if (F8(d, 0xb4) != idx)
            diff = 1;
        else if (F16(d, 0x1d0) != x)
            diff = 1;
        else
            diff = func_037c7798(d + 0x1ca, mac, 6) != 0;
        if (diff == 0) {
            func_037c5794(d + 0x44);
            r = ARM7i_02FAE2B0(F32(d, 0), d + 0x1ca, F16(d, 0x1d0));
            func_037c57e8(d + 0x44);
            return r != 0 ? 0xffffffff : 0;
        }
        ARM7i_02FAE330((void*)F32(d, 0));
    }
    F8(d, 0x23d) = len;
    F8(d, 0xb4) = idx;
    func_037c75d4(d + 0x94, 0, 32);
    func_037c7668(key, d + 0x94, F8(d, 0x23d));
    if (func_037c7798(mac, zero, 6) != 0)
        func_037c7668(mac, d + 0x1ca, 6);
    else
        func_037c75d4(d + 0x1ca, 0, 6);
    F16(d, 0x1d0) = x;
    func_037c5794(d + 0x44);
    if (F8(d, 0xb5) == 2)
        ARM7i_02FABD68(d);
    err = ARM7i_02FAE18C((u8*)F32(d, 0), F8(d, 0xb4), F8(d, 0xb5), F8(d, 0xb6), F8(d, 0xb7), F8(d, 0xb8), F8(d, 0xb9), F8(d, 0xba), F8(d, 0x23d), d + 0x94, d + 0x1ca, F16(d, 0x1d0), F32(d, 0x534));
    if (err == 0)
        F32(d, 0x30) = 1;
    func_037c57e8(d + 0x44);
    return err != 0 ? 0xffffffff : 0;
}
#endif
