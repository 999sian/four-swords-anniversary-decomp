#include "native_recovered_network.h"
/* ARM7i partition 17 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FP(p, o) (*(void**)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
#define REG16(a) (*(volatile u16*)(a))
#define REG32(a) (*(volatile u32*)(a))
#define IME (*(vu16*)0x04000208)
/* ARM7 shared-area pointer (fixed address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }

extern u8 data_02fd0d30[];

#if ARM7I_FUNCTION == 0x02f8ad20
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8AD20(u16 a, u16 b) {
    u16* msg = func_037dd618();
    msg[0] = 1;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8bb78
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u8* func_02f8a814(void* buf);
extern u8* func_02f8a514(void* buf, int a);
extern void func_02f8bc3c(u32 err, u16 status);
void ARM7i_02F8BB78(void) {
    u8 buf[512];
    u8* b = buf;
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* msg;
    u16 st;
    if (F16(w, 0) != 5) {
        msg = func_037dd618();
        msg[0] = 11;
        msg[1] = 3;
        func_037dd5cc(msg);
        return;
    }
    st = F16(func_02f8a814(b), 4);
    if (st != 0) {
        func_02f8bc3c(0x302, st);
        return;
    }
    F16(w, 0) = 2;
    if (F16(w, 0x1ee) == 0) {
        st = F16(func_02f8a514(b, 1), 4);
        if (st != 0) {
            func_02f8bc3c(0x20e, st);
            return;
        }
        F16(w, 0x1ee) = 1;
    }
    msg = func_037dd618();
    msg[0] = 11;
    msg[1] = 0;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8c8f4
typedef unsigned long long u64_C8F4;
extern u8 data_02fce79c[];
extern u8 data_02fcd79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern void func_02f8f4c4(u16 a);
extern void ARM7i_02F8DFF4(void);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 old);
extern void func_02f900dc(void* p, u32 a);
extern u64_C8F4 func_037c6408(void);
extern void ARM7i_Apply_02F886CC(void);
extern void ARM7i_02F8D868(void);
extern u16* func_02f8a680(void* buf, u16 a);
void ARM7i_02F8C8F4(u8* req)
{
    u8 buf[0x200];
    u32 addr;
    u32 addr2;
    u32 old;
    u8* w;
    u32 len;
    u32 len2;
    u8* g;
    int err;
    int i;
    u16* msg;
    u16* res;
    w = FPTR(data_02fce79c, 0x550);
    addr = F32(req, 4);
    addr2 = F32(req, 0xc);
    len = F32(req, 8);
    len2 = F32(req, 0x10);
    g = data_02fcd79c;
    err = 0;
    if (F16(w, 0x9c) == 0) {
        if (len2 < ((F16(w, 0x3c) + 0x1f) & ~0x1f))
            err = 6;
        if (len < ((F16(w, 0x188) == 0 ? (F16(w, 0x3e) + 0xc) * F16(w, 0xf8) + 0x29 : F16(w, 0x3e) + 0x51) & ~0x1f))
            err = 6;
    }
    if (F16(w, 0xe6) == 2) {
        if (!(F16(w, 0x1f6) & ((1 << F16(FPTR(g + 0x1000, 0x54c), 0x46)) >> 1)))
            err = 6;
    }
    if (err != 0) {
        msg = func_037dd618();
        msg[0] = 0xe;
        msg[1] = err;
        msg[2] = 10;
        func_037dd5cc(msg);
        return;
    }
    {
        int flag = 0;
        if (F32(w, 0xc) != 0) {
            F32(w, 0xc) = 0;
            flag = 1;
        }
        if (flag)
            func_02f8f4c4(0xffff);
    }
    ARM7i_02F8DFF4();
    old = func_037c6ec0();
    func_02f900dc(req + 0x14, 0);
    {
        u32 flags = F32(req, 0x30);
        u8* s = FPTR(data_02fce79c, 0x550);
        if (F16(s, 0) != 9 && F16(s, 0) != 10) {
            u32 old2 = func_037c6ec0();
            u16 a, b, c;
            a = (flags & 4) ? F16(req, 0x38) : F16(s, 0x5c);
            if (a == 0)
                a = 0x10;
            b = (flags & 1) ? F16(req, 0x34) : F16(s, 0x58);
            if (b == 0)
                b = 0x10;
            if (b > a)
                b = a;
            c = (flags & 2) ? F16(req, 0x36) : F16(s, 0x5a);
            if (c == 0)
                c = 0x10;
            if (c > a)
                c = a;
            F16(s, 0x7c4) = a;
            F16(s, 0x7c0) = b;
            F16(s, 0x7c2) = c;
            if (S16(s, 0x62) > a)
                S16(s, 0x62) = a;
            F16(s, 0x7ca) = (flags & 0x200) ? F16(req, 0x3a) : F16(s, 0x98);
            F16(s, 0x7c6) = (flags & 0x400) ? F8(req, 0x3c) : F16(s, 0x92);
            F16(s, 0x7c8) = (flags & 0x800) ? F8(req, 0x3d) : F16(s, 0x94);
            F16(s, 0x7cc) = (flags & 0x1000) ? F8(req, 0x3e) : F16(s, 0x9a);
            func_037c6ed4(old2);
        }
    }
    if (F16(w, 0) == 7 || F16(w, 0) == 8) {
        F16(w, 0x84) = 0;
        F16(w, 0x5e) = 0;
        F16(w, 0x60) = 1;
        F16(w, 0x88) = 0;
        F16(w, 0x9e) = 0;
        F16(w, 0xa0) = 0x3c;
        F32(w, 0x734) = 0;
        F16(w, 0x8c) = 0;
        F16(w, 0x8e) = 0;
        F16(w, 0x90) = 0;
        F16(w, 0x66) = 0;
        F32(w, 0x74) = addr;
        F16(w, 0x72) = len;
        F32(w, 0x78) = addr + len;
        F16(w, 0x70) = 0;
        F32(w, 0x7c) = addr2;
        F16(w, 0x80) = len2;
        F16(w, 0x62) = 0;
        F16(w, 0x64) = 0;
        F16(w, 0x68) = 0;
        F16(w, 0x6a) = 0;
        F16(w, 0xbe) = 0xffff;
        F16(w, 0xc0) = 1;
        {
            u64_C8F4 seed = func_037c6408() | 1;
            for (i = 0; i < 16; i++)
                *(u64_C8F4*)(w + 0x738 + i * 8) = seed;
        }
        ARM7i_Apply_02F886CC();
        F16(w, 0xce) = 0;
        ARM7i_02F8D868();
        if (F16(w, 0) == 8)
            F16(w, 0) = 10;
        else if (F16(w, 0) == 7)
            F16(w, 0) = 9;
        msg = func_037dd618();
        msg[0] = 0xe;
        msg[1] = 0;
        msg[2] = 10;
        func_037dd5cc(msg);
        F32(w, 0xc) = 1;
        func_037c6ed4(old);
        res = func_02f8a680(buf, 1);
        if (res[2] != 0) {
            msg = func_037dd618();
            msg[0] = 0xe;
            msg[1] = 1;
            msg[2] = 0x216;
            msg[3] = res[2];
            func_037dd5cc(msg);
        }
        return;
    }
    func_037c6ed4(old);
    msg = func_037dd618();
    msg[0] = 0xe;
    msg[1] = 3;
    msg[2] = 10;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d134
extern u8 data_02fce79c[];
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D134(u32* req) {
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* msg;
    F16(w, 0x196) = req[1];
    switch (F16(w, 0x196)) {
    case 0:
        F32(w, 0x198) = 0;
        break;
    case 1:
    case 2:
    case 3:
        F32(w, 0x198) = 1;
        break;
    default:
        F32(w, 0x198) = 0;
        break;
    }
    if (F32(w, 0x198) == 1)
        func_037c7668((void*)req[2], w + 0x19c, 0x50);
    else
        func_037c75d4(w + 0x19c, 0, 0x50);
    msg = func_037dd618();
    msg[0] = 0x14;
    msg[1] = 0;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d1d0
extern u8 data_02fce79c[];
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u8* func_02f8a3f0(void* buf, u16 v);
void ARM7i_02F8D1D0(u32* req) {
    u8 buf[512];
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* msg;
    u16 st;
    F16(w, 0x196) = req[1];
    switch (F16(w, 0x196)) {
    case 0:
        F32(w, 0x198) = 0;
        break;
    case 1:
    case 2:
    case 3:
        F32(w, 0x198) = 1;
        break;
    default:
        F32(w, 0x198) = 0;
        break;
    }
    if (F32(w, 0x198) == 1)
        func_037c7668((void*)req[2], w + 0x19c, 0x50);
    else
        func_037c75d4(w + 0x19c, 0, 0x50);
    F16(w, 0xc4) = req[3];
    st = F16(func_02f8a3f0(buf, F16(w, 0xc4)), 4);
    if (st != 0) {
        msg = func_037dd618();
        msg[0] = 20;
        msg[1] = 1;
        msg[2] = 0x207;
        msg[3] = st;
        func_037dd5cc(msg);
    }
    msg = func_037dd618();
    msg[0] = 39;
    msg[1] = 0;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d7c0
extern u8* func_02f8a888(void* buf);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern void func_037c7460(const void* src, void* dst, u32 size);
void ARM7i_02F8D7C0(void) {
    u8 buf[512];
    u8* r = func_02f8a888(buf);
    u16 n = F16(r, 4);
    u16* msg;
    if (n != 0) {
        msg = func_037dd618();
        msg[0] = 0x20;
        msg[1] = 1;
        msg[2] = 0x307;
        msg[3] = n;
        func_037dd5cc(msg);
    } else {
        msg = func_037dd618();
        msg[0] = 0x20;
        msg[1] = 0;
        func_037c7460(r + 8, msg + 4, 0xb4);
        func_037dd5cc(msg);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8dc30
extern u8 data_02fce79c[];
extern u8 data_037e543c[];
extern void func_02f8dce8(void* arg);
extern void func_037c6a74(void* alarm, s16 a, int b, void (*handler)(void*), void* arg);
void ARM7i_02F8DC30(void) {
    u8* w = FPTR(data_02fce79c, 0x550);
    u16 lo1;
    u16 hi;
    u16 lo2;
    u32 line;
    if (F16(w, 0xdc) >= 60) {
        s32 v = REG16(0x04000006);
        if (v >= 203 && v < 210) {
            REG16(0x04000006) = v;
            F16(w, 0xdc) = 0;
        }
    } else {
        F16(w, 0xdc)++;
    }
    line = REG16(0x04000006);
    lo1 = REG16(0x048080f8);
    hi = REG16(0x048080fa);
    lo2 = REG16(0x048080f8);
    if (lo1 > lo2) hi = REG16(0x048080fa);
    REG16(0x0380fff0) = (((u32)(lo2 | (hi << 16)) << 1) - line * 127) >> 7;
    func_037c6a74(data_037e543c, S16(w, 0x40), 263, func_02f8dce8, (void*)5);
}
#endif

#if ARM7I_FUNCTION == 0x02f8fde4
extern u8 data_02fce79c[];
extern u16* ARM7i_Request304_02F8A844(void* buf);
extern u16* func_02f8a814(void* buf);
extern u16* ARM7i_Request283_02F8A7D0(void* buf);
extern u16 func_037dd66c(u16 value);
extern void func_02f8a56c(void* buf, u16 a, u16 b, u16 c);
extern u16* ARM7i_Request306_02F8A870(void* buf);
extern void func_037c7460(const void* src, void* dst, u32 size);
extern u16* ARM7i_Request281_02F8A7B8(void* buf);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern u16* func_02f8a628(void* buf, u16 a);
int ARM7i_02F8FDE4(u16* cmd, u16* status)
{
    u8 buf[0x200];
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* res;
    res = ARM7i_Request304_02F8A844(buf);
    if (res[2] != 0) {
        *cmd = 0x304;
        *status = res[2];
        return 0;
    }
    res = func_02f8a814(buf);
    if (res[2] != 0) {
        *cmd = 0x302;
        *status = res[2];
        return 0;
    }
    REG16(0x04808124) = 200;
    REG16(0x04808128) = 2000;
    REG16(0x04808150) = 0x202;
    res = ARM7i_Request283_02F8A7D0(buf);
    if (res[2] != 0) {
        *cmd = 0x283;
        *status = res[2];
        return 0;
    }
    {
        u16 v = res[3];
        F16(w, 0x1f4) = v;
        F16(w, 0x1f6) = func_037dd66c(v >> 1);
    }
    func_02f8a56c(buf, 0xffff, 0x28, 5);
    F32(w, 0x7b8) = 0x1ff621;
    F32(w, 0x7bc) = 0;
    F16(w, 0x1ec) = 2;
    F16(w, 0x1ee) = 1;
    res = ARM7i_Request306_02F8A870(buf);
    if (res[2] != 0) {
        *cmd = 0x306;
        *status = res[2];
        return 0;
    }
    func_037c7460(res + 3, w + 0x20, 8);
    F16(w, 0x28) = res[7];
    F16(w, 0x2c) = res[8];
    F16(w, 0x2e) = res[9];
    F16(w, 0x2a) = res[10];
    res = ARM7i_Request281_02F8A7B8(buf);
    if (res[2] != 0) {
        *cmd = 0x281;
        *status = res[2];
        return 0;
    }
    func_037c7668(res + 3, w + 0xe0, 6);
    res = func_02f8a628(buf, 1);
    if (res[2] != 0) {
        *cmd = 0x215;
        *status = res[2];
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f909e4
extern u8 data_02fced30[];
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
void ARM7i_02F909E4(u32 i) {
    u8* w = data_02fced30;
    if (FPTR(data_02fd0d30, 0x2d4) != 0) {
        func_037c5794(w + 0x22b0);
        FPTR(w + 0x2000, 0x2d4)[i] = 1;
        func_037c57e8(w + 0x22b0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9296c
extern u8 data_02fced30[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
extern void func_02f90a38(u32 a);
extern int func_02fac8e0(void* obj, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
extern int func_02fac970(void* obj, u32 a);
extern int func_02face2c(void* obj);
extern int ARM7i_02FA1F6C(void);
void ARM7i_02F9296C(void)
{
    u8* g = data_02fced30;
    u8* ctx = FP(data_02fd0d30, 0x2d4);
    u16 state = F16(ctx, 0x24);
    void* obj = FP(ctx, 0x28);
    u16* msg;
    if (state != 4 && state != 5) {
        func_037c5794(g + 0x2298);
        msg = func_02f90940();
        if (msg) {
            msg[0] = 9;
            msg[1] = 3;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
        return;
    }
    if (func_02fac8e0(obj, 0xffff, 0xffff, 0xffff, 200, 200, 200, 0, 1) != 0)
        goto fail;
    if (func_02fac970(obj, 1) != 0)
        goto fail;
    if (F32(g, 0x22f0) == 1) {
        if (ARM7i_02FA1F6C() == 0)
            goto done;
        goto fail;
    }
    if (func_02face2c(obj) == 0)
        goto done;
fail:
    func_02f90a38(9);
    func_037c5794(g + 0x2298);
    msg = func_02f90940();
    if (msg) {
        msg[0] = 9;
        msg[1] = 9;
        msg[2] = 0;
        func_02f909a4(msg);
    }
    func_037c57e8(g + 0x2298);
done:
    ;
}
#endif

#if ARM7I_FUNCTION == 0x02f92a9c
extern void func_02fac970(void* a, u32 b);
extern void func_02fac8e0(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
extern void func_02face2c(void* a);
extern void func_02f90a38(u32 a);
void ARM7i_02F92A9C(void) {
    void* p = FP(FP(data_02fd0d30, 0x2d4), 0x28);
    func_02fac970(p, 1);
    func_02fac8e0(p, 0xffff, 0xffff, 0xffff, 200, 200, 200, 0, 1);
    func_02face2c(p);
    func_02f90a38(0x14);
}
#endif

#if ARM7I_FUNCTION == 0x02f93038
extern void func_02f92fec(void);
extern void func_02f92fd4(void);
void ARM7i_02F93038(void) { func_02f92fec(); func_02f92fd4(); }
#endif

#if ARM7I_FUNCTION == 0x02f9304c
struct WepKey_304C { u8* key; u16 len; u16 flags; u32 pad; };
extern u8 data_02fced30[];
extern void func_037c75d4(void* dst, int value, u32 size);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
extern void func_02f90a38(u32 a);
extern int func_02fad5d4(void* drv, struct WepKey_304C* key);
extern int ARM7i_02FACEDC(void* drv, u32 index);
void ARM7i_02F9304C(u8* req)
{
    u8* g = data_02fced30;
    void* drv = FP(FP(data_02fd0d30, 0x2d4), 0x28);
    struct WepKey_304C key;
    struct WepKey_304C* p = &key;
    u8 i;
    u16* msg;
    for (i = 0; i < 4; i++) {
        func_037c75d4(p, 0, sizeof(key));
        p->key = req + 8 + i * 0x14;
        p->len = F16(req, 6);
        p->flags |= (u16)(F16(req, 2) == 0 ? 0x2000 : 0x4000);
        p->flags |= (u16)(i + 1);
        if (F16(req, 6) != 0) {
            if (func_02fad5d4(drv, p) != 0)
                goto fail;
        } else {
            if (ARM7i_02FACEDC(drv, i) != 0)
                goto fail;
        }
    }
    if (F16(req, 6) != 0) {
        func_037c75d4(&key, 0, sizeof(key));
        p->len = 0;
        p->flags |= (u16)(F16(req, 4) + 1);
        if (func_02fad5d4(drv, p) != 0)
            goto fail;
    }
    F32(g, 0x22f0) = 0;
    func_037c5794(g + 0x2298);
    func_02f90a38(0xd);
    msg = func_02f90940();
    if (msg) {
        msg[0] = 0xd;
        msg[1] = 0;
        func_02f909a4(msg);
    }
    func_037c57e8(g + 0x2298);
    return;
fail:
    func_037c5794(g + 0x2298);
    func_02f90a38(0xd);
    msg = func_02f90940();
    if (msg) {
        msg[0] = 0xd;
        msg[1] = 9;
        func_02f909a4(msg);
    }
    func_037c57e8(g + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02f94100
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037de280(void);
extern void func_037de2b0(void);
extern u32 func_037de324(u32 bus, u32 reg, u32 value);
extern u32 func_02f9416c(u32 reg);
u32 ARM7i_02F94100(u32 reg, u8 value, u8 mask) {
    u32 state;
    u32 result;
    u32 newValue;
    func_037de280();
    newValue = func_02f9416c(reg);
    newValue &= (u8)~mask;
    newValue |= value & mask;
    state = func_037c6ec0();
    func_037de280();
    result = func_037de324(4, reg, newValue);
    func_037de2b0();
    func_037c6ed4(state);
    func_037de2b0();
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f943d0
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F943D0(u32 unused, u32 a, u32 b) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 1;
    msg[1] = a;
    msg[2] = b;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f945d0
extern u8 data_02f95320[];
extern u8 data_02f95328[];
extern void* data_02fca81c[];
void* ARM7i_02F945D0(u32 id) {
    u16 index = id - 0x1001;
    if (id == 5) return data_02f95320;
    if (id == 6) return data_02f95328;
    if (index >= 24) return 0;
    return data_02fca81c[index];
}
#endif

#if ARM7I_FUNCTION == 0x02f95054
struct Scan { u16 count; u16 id; u32 list; u32 x8; };
extern struct Scan data_02fd10b0;
extern u8 data_02fd0fe0[];
extern u8 data_02fced30[];
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_037c5540(void* queue, void* msg, int flags);
extern int func_02f90a8c(int a);
extern u8* func_02f90940(void);
extern void func_02f909a4(u8* m);
extern u8* func_02f920c8(u32 list, u16 id, u16 i);
extern u16 func_02f95730(s16 v);
extern u8* func_02f90b98(int a);
extern int func_02f90bfc(void);
int ARM7i_02F95054(void) {
    u8* g = data_02fced30;
    u32 zero = 0;
    struct Scan* sc = &data_02fd10b0;
    u8* m;
    u8* q;
    u16 i, j;
    func_037c5794(data_02fd0fe0);
    if (func_02f90a8c(7) == 1) {
        i = zero;
        FPTR(g + 0x2000, 0x2d4)[7] = i;
        func_037c5794(g + 0x2298);
        m = func_02f90940();
        if (m != 0) {
            F16(m, 0) = 7;
            F16(m, 2) = i;
            F32(m, 4) = sc->x8;
            j = i;
            F16(m, 10) = i;
            F32(m, 12) = i;
            for (; j < sc->count && j < 32; j++) {
                u8* e = func_02f920c8(sc->list, sc->id, j);
                F32(m + i * 4, 16) = (u32)e;
                if (e != 0) {
                    F32(m, 12) += F16(e, 0);
                    F16(m + i * 2, 0x90) = func_02f95730(S16(F32(m + i * 4, 16), 2));
                    F16(m, 10)++;
                    i++;
                }
            }
            func_02f909a4(m);
        }
        func_037c57e8(g + 0x2298);
        func_037c75d4(sc, 0, 52);
    }
    func_037c57e8(g + 0x22b0);
    q = func_02f90b98(21);
    F32(q, 4) = zero;
    if (func_02f90bfc() == 0) func_037c5540(g + 0x24d4, q, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95c10
extern void func_02f95c68(void* list);
void ARM7i_02F95C10(void) {
    u8* s = SHARED_PTR;
    func_02f95c68(s + 0x194);
    func_02f95c68(s + 0x1a0);
    func_02f95c68(s + 0x1ac);
    func_02f95c68(s + 0x1b8);
    func_02f95c68(s + 0x1c4);
    func_02f95c68(s + 0x1d0);
    func_02f95c68(s + 0x1dc);
    func_02f95c68(s + 0x1e8);
}
#endif

#if ARM7I_FUNCTION == 0x02f9793c
extern void func_037c072c(int a, int b);
void ARM7i_02F9793C(void) {
    u8* s = SHARED_PTR;
    F32(s, 0x3ec)++;
    func_037c072c(1, 10);
    func_037c072c(2, 18);
    func_037c072c(1, 17);
    if (F16(s, 0x1fc)) func_037c072c(2, 19);
    if (F16(s, 0x3f4)) func_037c072c(2, 21);
}
#endif

#if ARM7I_FUNCTION == 0x02f97ff0
extern void func_037c12a0(void);
extern void func_02f9a950(void);
extern void func_02f96c0c(void);
extern u16 func_037c07e4(int a);
extern void func_037c072c(int a, int b);
void ARM7i_02F97FF0(void) {
    F16(SHARED_PTR, 0x33e) |= 0x8000;
    if (F16(SHARED_PTR, 0x34c) != 0) {
        func_037c12a0();
        if (F16(SHARED_PTR, 0x404) != 0) {
            F16(SHARED_PTR, 0x404) = 0;
            F16(FPTR(SHARED_PTR, 0x420), 4) = 6;
            func_02f9a950();
        }
        func_02f96c0c();
    }
    while (func_037c07e4(3) != 0xffff) {}
    func_037c072c(3, 23);
}
#endif

#if ARM7I_FUNCTION == 0x02f9808c
extern void func_02f98778(void);
extern void func_037c0a98(void* heap, void* block);
extern void func_037c4e1c(void);
void ARM7i_02F9808C(void) {
    u8* heap = SHARED_PTR + 0x188;
    func_02f98778();
    func_037c0a98(heap, FPTR(SHARED_PTR, 0x318) - 12);
    func_037c0a98(heap, FPTR(SHARED_PTR, 0x3e0) - 12);
    func_037c4e1c();
}
#endif

#if ARM7I_FUNCTION == 0x02f98c78
void ARM7i_02F98C78(int bit) { F16(SHARED_PTR, 0x534) |= (u16)(1 << bit); }
#endif

#if ARM7I_FUNCTION == 0x02f98cc4
void ARM7i_02F98CC4(int i, u16 v) { F16(FPTR(SHARED_PTR, 0x31c) + i * 28, 16) = v; }
#endif

#if ARM7I_FUNCTION == 0x02f98f18
u16 ARM7i_02F98F18(int i) { return F16(FPTR(SHARED_PTR, 0x31c) + i * 28, 20); }
#endif

#if ARM7I_FUNCTION == 0x02f99054
extern int func_02f98e78(void);
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 st);
extern u8 func_02f97c0c(u8* addr);
extern void func_02f97be0(u8* addr, u8 value);
extern u32 func_02f98f64(int idx);
void ARM7i_02F99054(int idx) {
    u8* base;
    u32 st;
    if (func_02f98e78() != 0x40) return;
    base = (u8*)0x0480425c + F16(SHARED_PTR, 0x3d8);
    st = func_037c43d4(0x01000000);
    if (idx == 0) {
        func_02f97be0(base + 4, func_02f97c0c(base + 4) & 0xfe);
    } else {
        u32 bit = func_02f98f64(idx);
        u8* p = base + 5 + (bit >> 3);
        func_02f97be0(p, func_02f97c0c(p) & ~(1 << (bit & 7)));
    }
    func_037c4364(st);
}
#endif

#if ARM7I_FUNCTION == 0x02f9955c
void ARM7i_02F9955C(void) { F16(SHARED_PTR, 0x428) = 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9a5b4
extern int func_02f9e58c(void* p);
extern void func_037c072c(int a, int b);
extern void func_02f9de60(int r);
extern void func_02f979c4(u16 id, void (*cb)(void));
extern void func_02f9a670(void);
extern void func_02f9da64(int a);
extern void func_02f9ddd4(int a, int b);
extern void func_02f9a950(void);
void ARM7i_02F9A5B4(void) {
    u8* s = SHARED_PTR;
    u8* q = s + 0x404;
    int r;
    switch (F16(s, 0x404)) {
    case 0x60:
        r = func_02f9e58c(FPTR(q, 0x18) + 16);
        if (r == 0) {
            F16(FPTR(q, 0x1c), 4) = 8;
            F16(q, 0) = 0x63;
            func_037c072c(2, 4);
        } else {
            F16(q, 0) = 0x61;
            func_02f9de60(r);
            func_02f979c4(F16(FPTR(q, 0x18), 0x18), func_02f9a670);
        }
        break;
    case 0x63:
        func_02f9da64(1);
        func_02f9ddd4(1, 0);
        F16(q, 0) = 0;
        func_02f9a950();
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9ac80
extern u8* func_037c0a00(void* heap, u32 size);
extern void func_037c0ed8(void* heap, void* block);
extern void func_02f97f2c(int err);
extern void func_02f96fdc(void* dst, const void* src);
int ARM7i_02F9AC80(const void* key, u16 v) {
    u8* e = func_037c0a00(SHARED_PTR + 0x188, 24);
    if (e == 0) { func_02f97f2c(1); return 0; }
    F16(e, 12) = 0x88;
    F16(e, 14) = 4;
    func_02f96fdc(e + 16, key);
    F16(e, 22) = v;
    func_037c0ed8(SHARED_PTR + 0x188, e);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9af08
extern u32 func_02f95d24(void* p);
extern u32 func_02f95d80(u16 v);
extern u32 func_02f95db0(u16 v);
extern u32 func_02f95df0(u16 v);
extern u32 func_02f95e6c(u16 v);
extern u32 func_02f95ea0(u16 v);
extern u32 func_02f95f54(u16 v);
extern u32 func_02f95f78(void* p);
extern u32 func_02f95fd4(u16 v);
extern u32 func_02f9600c(u16 v);
extern u32 func_02f96044(u16 v);
extern u32 func_02f9607c(u16 v, int b);
extern u32 func_02f96134(void* p);
extern u32 func_02f96164(u16 v);
extern u32 func_02f96224(u16 v);
u32 ARM7i_02F9AF08(u8* a, u8* b) {
    u32 r;
    F16(b, 2) = 1;
    if (F16(SHARED_PTR, 0x34c) != 16) return 1;
    r = func_02f95d24(a + 16);
    r |= func_02f95d80(F16(a, 22));
    r |= func_02f95db0(F16(a, 24));
    r |= func_02f95df0(F16(a, 28));
    r |= func_02f95e6c(F16(a, 30));
    r |= func_02f95ea0(F16(a, 32));
    r |= func_02f95f54(F16(a, 34));
    r |= func_02f95f78(a + 36);
    r |= func_02f95fd4(F16(a, 116));
    r |= func_02f9600c(F16(a, 118));
    r |= func_02f96044(F16(a, 120));
    r |= func_02f9607c(F16(a, 122), 0);
    r |= func_02f96134(a + 124);
    r |= func_02f96164(F16(a, 156));
    r |= func_02f96224(F16(a, 158));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b1c8
extern void func_02f96134(u8* a, u8* b);
void ARM7i_02F9B1C8(u8* a, u8* b) { F16(b, 2) = 1; func_02f96134(a + 0x10, b); }
#endif

#if ARM7I_FUNCTION == 0x02f9b364
int ARM7i_02F9B364(u8* a, u8* b) {
    F16(b, 2) = 1;
    if (F16(SHARED_PTR, 0x34c) > 32) return 1;
    F16(a, 0x10)++;
    if (F16(a, 0x10) > F16(SHARED_PTR, 0x320)) return 5;
    F16(SHARED_PTR, 0x322) = F16(a, 0x10);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b3bc
extern int func_02f9628c(u16 id);
int ARM7i_02F9B3BC(u8* a, u8* b) {
    int r = 1;
    F16(b, 2) = 1;
    if (F16(SHARED_PTR, 0x34c) >= 16) r = func_02f9628c(F16(a, 0x10));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b7b0
int ARM7i_02F9B7B0(void* a, u8* b) { F16(b, 2) = 2; F16(b, 6) = F16(SHARED_PTR, 0x32a); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9b7d8
int ARM7i_02F9B7D8(void* a, u8* b) { F16(b, 2) = 3; F16(b, 6) = F16(SHARED_PTR, 0x32c); F16(b, 8) = F16(SHARED_PTR, 0x3be); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9b8b0
struct Bits33a { u16 b0:1; u16 b1:5; u16 b6:1; u16 rest:9; };
int ARM7i_02F9B8B0(void* a, u8* b) { F16(b, 2) = 2; F16(b, 6) = ((struct Bits33a*)(SHARED_PTR + 0x33a))->b0; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9bafc
struct Bits33a { u16 b0:1; u16 b1:5; u16 b6:1; u16 rest:9; };
int ARM7i_02F9BAFC(void* a, u8* b) {
    F16(b, 2) = 2;
    if (F16(SHARED_PTR, 0x34c) < 16) return 1;
    F16(b, 6) = ((struct Bits33a*)(SHARED_PTR + 0x33a))->b6;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bc2c
int ARM7i_02F9BC2C(void* a, u8* b) { F16(b, 2) = 2; F16(b, 6) = F16(SHARED_PTR, 0x3b2); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9d0c4
struct Req_D0C4 { u8 pad0[4]; u16 len; u8 pad6[0x14 - 6]; u16 b01 : 2; u16 b23 : 2; u16 b47 : 4; u16 rest : 8; };
struct Shared344 { u8 pad0[0xc]; u16 mode; u8 pad0e[0x8c - 0xe]; u16 rate; u8 pad8e[0xa8 - 0x8e]; u32 now; };
int ARM7i_02F9D0C4(struct Req_D0C4* req)
{
    struct Shared344* s = (struct Shared344*)(SHARED_PTR + 0x344);
    u32 limit = (u16)(s->rate << 3);
    if (req->b23 == 0) {
        if (s->mode == 1) {
            switch (req->b47) {
            case 1:
            case 3:
            case 11:
                limit = (u16)(limit >> 3);
                break;
            }
        }
    } else {
        limit = (u16)(limit >> 3);
    }
    return limit < (u16)(s->now - req->len);
}
#endif

#if ARM7I_FUNCTION == 0x02f9dcfc
extern void func_02f9ddd4(int a, int b);
extern void func_037c0a98(void* heap, void* block);
void ARM7i_02F9DCFC(void) {
    u8* s = SHARED_PTR;
    u8* q = s + 0x42c;
    switch (F16(s, 0x350)) {
    case 1:
        func_02f9ddd4(0, 1);
        func_02f9ddd4(1, 0);
        func_02f9ddd4(2, 1);
        if (F16(q, 0x3c) != 0) {
            F16(q, 0x3c) = 0;
            F16(q, 0x3e)--;
            func_037c0a98(SHARED_PTR + 0x188, FPTR(q, 0x90));
        }
        break;
    case 2:
    case 3:
        func_02f9ddd4(0, 1);
        func_02f9ddd4(1, 0);
        func_02f9ddd4(2, 0);
        break;
    default:
        func_02f9ddd4(0, 0);
        func_02f9ddd4(1, 0);
        func_02f9ddd4(2, 0);
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9e91c
extern u8* func_037c0a00(void* heap, u32 size);
extern void func_02f97f2c(int err);
extern void func_02f9ed5c(void* dst, const void* key);
extern int func_02f9ee10(u8* p);
extern int func_02f9ee80(u8* p);
u8* ARM7i_02F9E91C(const void* key) {
    int len;
    int n;
    u8* e = func_037c0a00(SHARED_PTR + 0x188, 0x5a);
    if (e == 0) { func_02f97f2c(2); return e; }
    F16(e, 12) = 0xffff;
    func_02f9ed5c(e + 16, key);
    n = func_02f9ee10(e + 0x3c);
    len = n + func_02f9ee80(e + 0x3c + n);
    F16(e, 22) = len;
    F16(e, 34) = len + 28;
    F16(e, 36) = 0x40;
    return e + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6934
extern u8* func_02fa68dc(u8* list, const void* addr);
extern u8* func_02fa2124(u32 size);
extern void* func_02fa2230(void* dst, const void* src, u32 size);
extern int func_02fa2074(void* p);
int ARM7i_02FA6934(u8* obj, const void* addr) {
    u32 n = F32(FPTR(obj, 0x90), 0x14);
    u8* e = func_02fa68dc(FPTR(obj, 0x118), addr);
    if (e != 0) {
        F32(e, 12)++;
        return 0;
    }
    e = func_02fa2124(24);
    if (e == 0) return -1;
    func_02fa2230(e + 4, addr, 6);
    F32(e, 12) = 1;
    if (n != 0 && func_02fa2074(e + 16) == 0) {
        F32(e, 16) += n;
    } else {
        F32(e, 16) = 0;
        F32(e, 20) = 0;
    }
    FPTR(e, 0) = FPTR(obj, 0x118);
    FPTR(obj, 0x118) = e;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa8ca4
extern u32 data_02fd40fc;
extern u32 data_02fcbbf8;
extern u32 data_02fd4104;
extern u32 data_02fd4100;
extern u8* func_02fa2124(u32 size);
extern u32 func_02fa22d0(u32 a);
extern int func_02fa3470(u8* o);
extern void func_02fa8e00(u8* o);
extern int func_02fa20d4(u32 a);
static inline int Enable(void) { return 1; }
u8* ARM7i_02FA8CA4(u32* cfg) {
    u8* o;
    int ok;
    if (cfg == 0) return 0;
    data_02fd40fc = cfg[9];
    o = func_02fa2124(0x34);
    if (o == 0) return 0;
    F32(o, 4) = cfg[0];
    F32(o, 8) = cfg[1];
    F32(o, 12) = cfg[2];
    F32(o, 0x24) = cfg[8];
    if (cfg[3] != 0) F32(o, 16) = func_02fa22d0(cfg[3]);
    if (cfg[7] != 0) F32(o, 0x20) = func_02fa22d0(cfg[7]);
    data_02fcbbf8 = F32(o, 0x14) = cfg[4];
    data_02fd4104 = F32(o, 0x18) = cfg[5];
    data_02fd4100 = F32(o, 0x1c) = cfg[6];
    data_02fd40fc = F32(o, 0x28) = cfg[9];
    if (func_02fa3470(o) != 0) {
        func_02fa8e00(o);
        return 0;
    }
    if ((F32(o, 0x2c) = Enable()) == 0) { func_02fa8e00(o); return 0; }
    if (F32(o, 0x24) != 0) {
        if ((F32(o, 0x30) = Enable()) == 0) { func_02fa8e00(o); return 0; }
    }
    if (F32(o, 8) != 0 && F32(o, 4) != 0) {
        if (func_02fa20d4(F32(o, 16)) != 0) { func_02fa8e00(o); return 0; }
    }
    return o;
}
#endif

#if ARM7I_FUNCTION == 0x02faaf5c
struct Driver { u32 w0; u32 w4; u32 w8; u32 wc; };
extern struct Driver data_0304409c;
extern void func_02fb1478(void* p);
extern void func_02fb1504(void* p);
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern void func_02fabcec(u8* o);
extern void func_02fae330(u32 a);
extern void func_02fae434(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j);
extern int func_02faf0a4(u32 a);
extern void func_02fae61c(u32 a, int b);
extern void func_037c513c(int a);
extern void func_02faf238(u32 a);
extern void func_02fadf88(u32 a);
extern void func_02fafd04(u32 a);
extern void func_02fafb64(u32 a, int b);
extern void func_02faf270(void);
extern void func_02fafd3c(void);
void ARM7i_02FAAF5C(u8* o) {
    u32 x = F32(o, 0x3c);
    func_02fb1478(o + 0x44c);
    func_02fb1504(o + 0x44c);
    if (F32(o, 0x34) == 1) {
        if (data_0304409c.w0 == 0) {
            if (F32(o, 0x38) == 1 || F32(o, 0x30) == 1) {
                func_037c5794(o + 0x44);
                func_02fabcec(o);
                func_02fae330(F32(o, 0));
                func_037c57e8(o + 0x44);
            }
            func_02fae434(F32(o, 0), 0xffff, 0xffff, 0xffff, 0, 20, 50, 3, 0, 0);
            if (func_02faf0a4(F32(o, 0)) == 2) {
                func_037c5794(o + 0x44);
                func_02fae61c(F32(o, 0), 1);
                func_037c57e8(o + 0x44);
                func_037c513c(1);
            }
            func_02faf238(F32(o, 0));
            F32(o, 0x34) = 0;
            F32(o, 0x38) = 0;
            F32(o, 0x30) = 0;
            func_02fadf88(F32(o, 0));
            F32(o, 0x2c) = 0;
            F32(o, 0x3c0) = 1;
            F32(o, 0x70) = 0;
            F32(o, 0x74) = 0;
            F32(o, 0x78) = 0;
            F32(o, 0x7c) = 0;
        }
    } else if (F32(o, 0x2c) == 1) {
        func_02fadf88(F32(o, 0));
        F32(o, 0x2c) = 0;
        F32(o, 0) = 0;
    }
    data_0304409c.wc = 1;
    func_02fafd04(x);
    func_02fafb64(F32(o, 0x3c), 0);
    func_02faf270();
    F32(o, 0x43c) = 0;
    F32(o, 0x4cc) = 0;
    data_0304409c.wc = 0;
    func_02fafd3c();
}
#endif

#if ARM7I_FUNCTION == 0x02fab1d0
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_02fb03d4(u32 a, u16* req, u32* info);
extern void func_02fadf80(u32 a, u32 b);
int ARM7i_02FAB1D0(u8* o, u16* req) {
    u32 info[5];
    int r;
    func_037c75d4(info, 0, 20);
    r = func_02fb03d4(F32(o, 0x3c), req, info);
    if (r == 0) {
        switch (req[0]) {
        case 0x100:
            if (F32(o, 0x2c) != 0) func_02fadf80(F32(o, 0), info[2]);
            F32(o, 0x50c) = info[2];
            break;
        case 0x101:
            F32(o, 0x4dc) = info[2];
            (o + info[2])[0x501] = 0;
            break;
        case 0x102:
            F32(o, 0x4e0) = info[2];
            (o + info[2])[0x501] = 1;
            break;
        case 0x103:
            F32(o, 0x4e4) = info[2];
            (o + info[2])[0x501] = 2;
            break;
        case 0x104:
            F32(o, 0x4e8) = info[2];
            (o + info[2])[0x501] = 3;
            break;
        case 0xfe00:
            F32(o, 0x50c) = info[2];
            break;
        default:
            r = 14;
            break;
        }
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fabcec
extern void func_037c75d4(void* dst, u32 value, u32 size);
void ARM7i_02FABCEC(u8* p) {
    p[0x23d] = 0;
    func_037c75d4(p + 0x94, 0, 32);
    p[0xb4] = 1;
    p[0xb5] = 1;
    p[0xb6] = 1;
    p[0xb7] = 1;
    p[0xb8] = 0;
    p[0xb9] = 1;
    p[0xba] = 0;
    func_037c75d4(p + 0x1ca, 0, 6);
    func_037c75d4(p + 0x1c4, 0, 6);
    F16(p, 0x1d2) = 0;
    F32(p, 0x448) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fabffc
struct Driver { u32 w[9]; u32 w24; u32 w28; };
extern struct Driver data_0304409c;
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_02faddf0(u8* p);
void ARM7i_02FABFFC(u8* p, int ev, int a2, int a3, int a4, u16 code) {
    if (ev == 3) {
        F32(p, 0x30) = 0;
    } else {
        F32(p, 0x30) = 1;
        if ((ev == 6 && code == 0x11) || (ev == 6 && code == 0 && data_0304409c.w24 == 1)) {
            F32(p, 0x38) = 1;
            return;
        }
    }
    F32(p, 0x38) = 0;
    if (!(ev == 8 && data_0304409c.w24 == 1)) data_0304409c.w24 = 0;
    if (ev != 8) data_0304409c.w28 = 0;
    func_037c75d4(p + 0x1c4, 0, 6);
    F16(p, 0x1d2) = 0;
    F16(p, 0x446) = 0;
    func_02faddf0(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fad8f0
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern int func_02faf178(void* object, u8 value);
int ARM7i_02FAD8F0(u8* obj, int value) {
    int r = 0;
    func_037c5794(obj + 0x44);
    if (FPTR(obj, 0) == 0 || func_02faf178(FPTR(obj, 0), value) != 0) r = -1;
    func_037c57e8(obj + 0x44);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fadab4
extern int func_02fad9d0(void* a, u32** b, u8* c);
int ARM7i_02FADAB4(void* a, u32* b, u8* c, u32 n) {
    u32 i;
    int r = 0;
    for (i = 0; i < n; i += 4) {
        r = func_02fad9d0(a, &b, c + i);
        if (r != 0) break;
        b++;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fadd94
extern void* func_03041520(int size);
extern u8* func_02faad08(void);
extern void* func_0304177c(void* m);
extern u32 func_02faad10(void* m);
u8* ARM7i_02FADD94(void* a, u32 b, int c) {
    u8* o;
    void* m = func_03041520(c);
    if (m == 0) return 0;
    o = func_02faad08();
    FP(o, 8) = m;
    FP(o, 0x10) = func_0304177c(m);
    FP(o, 0xc) = func_0304177c(m);
    F32(o, 0x14) = func_02faad10(m);
    F32(o, 0x1c) = b;
    return o;
}
#endif

#if ARM7I_FUNCTION == 0x02fae558
extern void* func_03041430(int n);
extern void func_03041614(void* m, int n);
extern u8* func_0304177c(void* m);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042624(void* a, void* m, int b, int c);
int ARM7i_02FAE558(void* a, u32 type, u32 flags, u32 len, const void* data) {
    void* m;
    u8* p;
    if (type > 5) return 14;
    if (len > 32) return 14;
    if ((flags & 2) && len != 0) return 14;
    if ((flags & 1) && len == 0) return 14;
    m = func_03041430(35);
    if (m == 0) return 2;
    func_03041614(m, 35);
    p = func_0304177c(m);
    func_037c75d4(p, 0, 35);
    p[0] = type;
    p[1] = flags;
    p[2] = len;
    func_037c7668(data, p + 3, len);
    return func_03042624(a, m, 10, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fae844
extern void* func_03041430(int n);
extern void func_03041614(void* m, int n);
extern u8* func_0304177c(void* m);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_03042624(void* a, void* m, int b, int c);
int ARM7i_02FAE844(void* a, u32 v) {
    u8* p;
    void* m;
    if (v > 3) return 14;
    m = func_03041430(1);
    if (m == 0) return 2;
    func_03041614(m, 1);
    p = func_0304177c(m);
    func_037c75d4(p, 0, 1);
    *p = v;
    return func_03042624(a, m, 0x17, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faefe0
extern void* func_03041430(int n);
extern void func_03041614(void* m, int n);
extern void* func_0304177c(void* m);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_03042624(void* a, void* m, int b, int c);
int ARM7i_02FAEFE0(void* a, u32 v) {
    u32* p;
    void* m = func_03041430(4);
    if (m == 0) return 2;
    func_03041614(m, 4);
    p = func_0304177c(m);
    func_037c75d4(p, 0, 4);
    *p = v;
    return func_03042624(a, m, 0x22, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf10c
extern void* func_03041430(int n);
extern void func_03041614(void* m, int n);
extern void* func_0304177c(void* m);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_03042624(void* a, void* m, int b, int c);
int ARM7i_02FAF10C(u8* a, u8 v) {
    u8* p;
    void* m = func_03041430(1);
    if (m == 0) return 2;
    func_03041614(m, 1);
    p = func_0304177c(m);
    func_037c75d4(p, 0, 1);
    *p = v;
    a[0x28] = v;
    return func_03042624(a, m, 0x3d, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf178
extern void* func_03041430(int n);
extern void func_03041614(void* m, int n);
extern u8* func_0304177c(void* m);
extern int func_03042624(void* a, void* m, int b, int c);
int ARM7i_02FAF178(void* a, u8 v) {
    void* m = func_03041430(1);
    if (m == 0) return 2;
    func_03041614(m, 1);
    *func_0304177c(m) = v;
    return func_03042624(a, m, 0x41, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb0cd8
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern u8* func_03040bb8(u8* o);
extern void func_03040b7c(u8* o, u8* m);
extern int func_03040fe0(u32 a, u32 b, void* data, u32 size, u32 c, u8* m);
extern void func_02fb0c2c(void);
int ARM7i_02FB0CD8(u8* o, int flag, int mode) {
    int r = 0;
    u8* m = 0;
    u32 tmp;
    func_037c5794(o);
    if (flag) o[0x28] |= 1;
    else o[0x28] &= ~1;
    func_037c7668(o + 0x28, &tmp, 4);
    func_037c57e8(o);
    if (mode) {
        m = func_03040bb8(o);
        if (m == 0) {
            r = 2;
        } else {
            func_037c7668(&tmp, FPTR(m, 16), 4);
            F32(m, 0x28) = (u32)func_02fb0c2c;
            FPTR(m, 0x2c) = o;
            func_03040fe0(F32(o, 0x2c), 0x418, FPTR(m, 16), 4, 0x26a, m);
        }
    } else {
        r = func_03040fe0(F32(o, 0x2c), 0x418, &tmp, 4, 0x25a, 0);
    }
    if (r != 0 && m != 0) func_03040b7c(o, m);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2980
u32 ARM7i_02FB2980(u8* p, u32 a) {
    if (a >= F32(p, 0x68) || F32(p, 0x30) > a) return 0;
    return ((a - F32(p, 0x30)) >> F32(p, 0x5c)) + 2;
}
#endif

#if ARM7I_FUNCTION == 0x02fb4ca8
typedef int (*Op1)(int h);
typedef int (*Op3)(int h, int a, int b);
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int err);
extern int func_02fc03b0(int x);
extern int func_02fb6a34(int x);
extern u8* func_02fb28c0(void);
extern int func_02fb6724(u8* fs);
extern int func_02fb6b70(int h);
int ARM7i_02FB4CA8(int x) {
    int h;
    u8* fs;
    int r;
    if (data_02fdcd00 == 0) return 0;
    r = 0;
    func_02fbe3f0(0);
    if (func_02fc03b0(x) == 0) return 1;
    h = func_02fb6a34(x);
    if (h >= 0) {
        fs = func_02fb28c0();
        if (fs != 0) {
            if (func_02fb6724(fs) != 0) {
                if (((Op1)F32(FPTR(fs, 0x570), 0x10))(h) != 0) r = 1;
            }
            if ((Op3)F32(fs, 0x4d0) != 0) {
                if (((Op3)F32(fs, 0x4d0))(h, 7, 0) == 0) r = 1;
            }
        }
        if (func_02fb6b70(h) == 0) r = 0;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5180
extern u8 data_02fdcd04[];
extern u8 data_02fdcd1c[];
extern void func_037c5770(void* p);
void* ARM7i_Alloc_02FB5180(void)
{
    int i;
    for (i = 0; i < 9; i++) {
        u8* e = data_02fdcd04 + i * 28;
        if (F32(e, 0x18) != 1) {
            F32(data_02fdcd1c, i * 28) = 1;
            func_037c5770(e);
            return e;
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5370
int ARM7i_StrCopy_02FB5370(u8* dst, u8* src)
{
    int i = 0;
    do {
        dst[i] = src[i];
    } while (src[i++] != 0);
    return i;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7830
struct Lfn { int total; u32 idx; u32 id0; u32 id1; u32 id2; u8 csum; };
extern u8* func_030435f0(u8* fs, u32 id);
extern u8* func_02fb76b0(u8* out, u8* src, int n, u8 csum, u8 seq);
extern int func_02fbd68c(u8* n);
extern void func_02fbd30c(u8* n);
extern void func_02fbd368(u8* n);
int ARM7i_02FB7830(u8* fs, struct Lfn* d, u8* out) {
    u8* c;
    u8* src;
    int k;
    int m;
    u8* c2;
    int n;
    if (d->total == 0) return 0;
    c = func_030435f0(fs, d->id0);
    if (c == 0) return 0;
    src = c + 28; src += d->idx * 32;
    n = d->idx + 1;
    if (d->total <= n) n = d->total;
    if (n > 0) out = func_02fb76b0(out, src, n, d->csum, 1);
    if (!func_02fbd68c(c)) {
        func_02fbd368(c);
        return 0;
    }
    func_02fbd30c(c);
    if (d->id1 != 0) {
        c2 = func_030435f0(fs, d->id1);
        if (c2 == 0) return 0;
        k = d->total - n;
        if (k > 16) k = 16;
        if (k > 0) out = func_02fb76b0(out, c2 + 0x1fc, k, d->csum, n + 1);
        if (!func_02fbd68c(c2)) {
            func_02fbd368(c2);
            return 0;
        }
        func_02fbd30c(c2);
        if (d->id2 != 0) {
            c2 = func_030435f0(fs, d->id2);
            if (c2 == 0) return 0;
            m = d->total - (k + n);
            if (m > 16) m = 16;
            if (m > 0) func_02fb76b0(out, c2 + 0x1fc, m, d->csum, k + n + 1);
            if (!func_02fbd68c(c2)) {
                func_02fbd368(c2);
                return 0;
            }
            func_02fbd30c(c2);
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb89c0
extern int func_02fb9698(u32* vol);
extern void func_02fbe3f0(int err);
extern u32* func_02fb9404(void);
extern u32 func_02fb9188(u32* vol);
extern void func_02fb954c(u32 p);
extern void func_02fbe754(void* p);
u32* ARM7i_02FB89C0(u32* vol) {
    u32* h;
    u32 r;
    if (!func_02fb9698(vol)) { func_02fbe3f0(0x66); return 0; }
    h = func_02fb9404();
    if (h == 0) return 0;
    h[5] = 0;
    h[0] = vol[0];
    h[4] = 0;
    r = func_02fb9188(vol);
    h[2] = r;
    h[3] = r;
    if (r == 0) {
        if (h != 0) {
            func_02fb954c(h[1]);
            func_02fbe754(h);
        }
        return 0;
    }
    return h;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9104
extern u32* func_02fb9404(void);
extern void* func_02fb9374(u8* volume, int a, int b);
extern void func_02fb954c(void* p);
extern void func_02fb92f4(void* node, u8* volume, int a, int b);
u32* ARM7i_OpenRoot_02FB9104(u8* volume)
{
    void* node;
    u32* h = func_02fb9404();
    if (h == 0)
        return 0;
    h[0] = (u32)volume;
    node = func_02fb9374(volume, 0, 0);
    if (node != 0) {
        func_02fb954c((void*)h[1]);
        h[1] = (u32)node;
    } else {
        func_02fb92f4((void*)h[1], volume, 0, 0);
    }
    h[0] = (u32)volume;
    h[2] = F32(volume, 0x2c);
    h[3] = F32(volume, 0x2c);
    h[4] = 0;
    h[5] = 1;
    return h;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9404
extern void* func_02fbe754(void* p);
extern void* func_02fbe818(int a);
void* ARM7i_Create_02FB9404(void)
{
    void* p = func_02fbe754(0);
    if (p != 0) {
        void* q = func_02fbe818(0);
        FPTR(p, 4) = q;
        if (q == 0) {
            func_02fbe754(p);
            p = 0;
        }
    }
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fb94b8
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb954c(u8* p);
void ARM7i_02FB94B8(u32 key) {
    u8* n;
    func_02fbc81c(FPTR(data_02fdcd00, 0x358));
    n = FPTR(data_02fdcd00, 0x2d8);
    func_02fbc828(FPTR(data_02fdcd00, 0x358));
    while (n != 0) {
        if (F32(n, 0x34) == key) {
            F32(n, 0x24) = 1;
            func_02fb954c(n);
            func_02fbc81c(FPTR(data_02fdcd00, 0x358));
            n = FPTR(data_02fdcd00, 0x2d8);
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
        } else {
            func_02fbc81c(FPTR(data_02fdcd00, 0x358));
            n = FPTR(n, 0x40);
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb96cc
extern u32 func_037c3bc8(u32 a, u32 b);
void ARM7i_02FB96CC(u32 total, u32* cyl, u32* heads, u32* secs) {
    u32 c, h, s;
    if (total >= 0x3e823f) {
        s = 63;
        h = 255;
        c = func_037c3bc8(total, 255 * 63);
        if (c > 1023) c = 1023;
    } else {
        s = 1;
        h = 1;
        c = 1;
        if (total >= 0x3d0bf) s = 63;
        while (c < 1023 && (c + 1) * h * s <= total) {
            if (h > c || h == 255)
                c++;
            else if (s > h || s == 63)
                h++;
            else
                s++;
        }
    }
    if (cyl) *cyl = c;
    if (heads) *heads = h;
    if (secs) *secs = s;
}
#endif

#if ARM7I_FUNCTION == 0x02fba364
typedef int (*FsOp)(u8* fs, u32 a, u32 c);
extern u32 func_02fba890(u8* fs, u32 key);
extern u32 func_02fb2980(u8* fs, u32 a);
int ARM7i_02FBA364(u8* fs, u8* f, u32 c) {
    u32 a;
    if (F32(fs, 0x28) == 8) {
        a = func_02fba890(fs, F32(f, 4));
        if (a == 0) a = func_02fb2980(fs, F32(fs, 0x2c));
        return ((FsOp)F32(FPTR(fs, 0x570), 0x18))(fs, a, c);
    }
    return ((FsOp)F32(FPTR(fs, 0x570), 0x18))(fs, func_02fba890(fs, F32(f, 4)), c);
}
#endif

#if ARM7I_FUNCTION == 0x02fba9ac
extern u8* func_030435f0(u8* fs, u16 id);
extern void func_02fbe3f0(int err);
extern void func_02fb5750(u8* dst, u32 v);
extern int func_02fbd68c(u8* n);
extern void func_02fbd30c(u8* n);
extern void func_02fbd368(u8* n);
extern void func_02fbe420(int a);
int ARM7i_02FBA9AC(u8* fs) {
    u8* n;
    if (F32(fs, 0x28) == 8) {
        n = func_030435f0(fs, F16(fs, 0x88));
        if (n == 0) {
            func_02fbe3f0(0x41);
            goto fail;
        }
        func_02fb5750(n + 0x204, F32(fs, 0x84));
        func_02fb5750(n + 0x208, F32(fs, 0x7c));
        if (func_02fbd68c(n) == 0) {
            func_02fbe3f0(0x4a);
            func_02fbd368(n);
        fail:
            func_02fbe420(0);
            return 0;
        }
        func_02fbd30c(n);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbaa74
extern u32* func_02fbc188(void* a, u32 b, int c);
int ARM7i_02FBAA74(void* a, u32 index, u32* out) {
    u32* table = func_02fbc188(a, index, 0);
    if (table == 0) return 0;
    *out = table[index & 0x7f];
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbbe98
extern int func_02fbbf64(u8* fs, u32 a, u32* out);
extern void func_02fbe3f0(int err);
u32 ARM7i_02FBBE98(u8* fs, u32 a) {
    u32 v;
    u32 bad = 0xffffffff;
    if (!func_02fbbf64(fs, a, &v)) return 0;
    if (F32(fs, 0x28) == 3) {
        if (v > 0xff7 && v <= 0xfff) v = bad;
    } else if (F32(fs, 0x28) == 8) {
        v &= 0x0fffffff;
        if (v > 0x0ffffff7 && v <= 0x0fffffff) v = bad;
    } else {
        if (v > 0xfff7 && v <= 0xffff) v = bad;
    }
    if (v == bad) return v;
    if (v < 2 || v > F32(fs, 0x38)) {
        func_02fbe3f0(0x65);
        return 0;
    }
    return v;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc564
extern void func_02fbe3f0(int err);
extern int func_02fb5478(int x);
extern int func_02fbe514(int h);
extern u8* func_02fbe230(void);
int ARM7i_02FBC564(int x) {
    int h;
    func_02fbe3f0(0);
    h = func_02fb5478(x);
    if (h < 0 || func_02fbe514(h) == 0) {
        func_02fbe3f0(11);
        return 0;
    }
    F32(func_02fbe230(), 0x10) = 1;
    F32(func_02fbe230(), 0xc) = h;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd6e8
void ARM7i_02FBD6E8(u8* tab, u8* node) {
    u8* cur = ((u8**)FPTR(tab, 0x2c))[F32(node, 0x18) & F32(tab, 0x28)];
    if (cur == node) { ((u8**)FPTR(tab, 0x2c))[F32(node, 0x18) & F32(tab, 0x28)] = FPTR(node, 8); return; }
    while (cur != 0) {
        if (FPTR(cur, 8) == node) { FPTR(cur, 8) = FPTR(node, 8); return; }
        cur = FPTR(cur, 8);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbd734
struct Node { struct Node* next; struct Node* prev; struct Node* hnext; u32 state; u32 pad10; u8* owner; u32 key; };
struct Tab { u32 pad0[2]; struct Node* head; u32 pad0c[7]; u32 mask; struct Node** buckets; };
struct Node* ARM7i_02FBD734(u8* fs, u32 key) {
    struct Tab* t = (struct Tab*)FPTR(fs, 0x568);
    struct Node* n;
    for (n = t->buckets[key & t->mask]; n != 0; n = n->hnext) {
        if (n->key == key && n->owner == fs) {
            if (n->state == 3 && t->head != n) {
                n->prev->next = n->next;
                if (n->next != 0) n->next->prev = n->prev;
                n->prev = 0;
                n->next = t->head;
                if (t->head != 0) t->head->prev = n;
                t->head = n;
            }
            return n;
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd9e4
struct HTab { u32 pad0[3]; u8* nodes; u32 n10; u32 n14; u32 pad18; u32 n1c; u32 used; u32 nb; u32 mask; u8* buckets; };
extern void func_02fb53ec(void* dst, int value, u32 size);
int ARM7i_02FBD9E4(struct HTab* t, int n, u8* nodes, int nb, u8* buckets) {
    int i = 0;
    u8* p;
    int z = 0;
    func_02fb53ec(t, 0, 0x30);
    func_02fb53ec(buckets, 0, nb * 4);
    p = nodes;
    if (n - 1 > 0) {
        for (; i < n - 1; i++) {
            func_02fb53ec(p, 0, 0x21c);
            *(u8**)p = p + 0x21c;
            p += 0x21c;
        }
    }
    func_02fb53ec(p, z, 0x21c);
    t->nodes = nodes;
    t->nb = nb;
    t->mask = nb - 1;
    t->buckets = buckets;
    t->n10 = n;
    t->n14 = n;
    t->n1c = n;
    t->used = z;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbea74
extern void* data_02fdd230[];
extern void func_02fb5fdc(void* f, u32 offset, u32* out, int whence);
extern int func_02fb5b0c(void* f, void* buf, u32 size);
extern int func_02fb4214(void* f, void* buf, u32 size);
int ARM7i_02FBEA74(u32 drv, u32 sector, void* buf, int count, int mode) {
    u32 pos[2];
    u32 d = drv & ~0x80;
    int r;
    int i = 0;
    func_02fb5fdc(data_02fdd230[d], sector << 9, pos, i);
    if (mode) {
        r = func_02fb5b0c(data_02fdd230[d], buf, count << 9);
    } else if (drv & 0x80) {
        for (; i < count; i++) r = func_02fb4214(data_02fdd230[d], buf, 512);
    } else {
        r = func_02fb4214(data_02fdd230[d], buf, count << 9);
    }
    return r >= 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc02b8
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int err);
extern int func_02fb6a34(u8* x);
extern int func_02fb8f00(u8* n, int a, int b);
extern void func_02fb95e0(u8* n);
extern int func_02fb6b70(int h);
int ARM7i_02FC02B8(u8* x, u32 attr, u16* time) {
    u8* d;
    u8* n;
    int r;
    int h;
    if (data_02fdcd00 == 0) return 0;
    r = 0;
    func_02fbe3f0(0);
    if (attr & 0xc0) {
        func_02fbe3f0(9);
        return r;
    }
    h = func_02fb6a34(x);
    if (h < 0) return r;
    n = ARM7I_02FB8558(x);
    if (n != 0) {
        if (F32(n, 0x14) != 0) {
            func_02fbe3f0(1);
        } else {
            if (time != 0) {
                F16(FPTR(n, 4), 22) = time[1];
                F16(FPTR(n, 4), 24) = time[0];
            }
            d = FPTR(n, 4);
            if ((attr & 0x18) == (d[11] & 0x18)) {
                d[11] = attr;
                r = func_02fb8f00(n, 0, 0);
            } else {
                func_02fbe3f0(1);
            }
        }
        func_02fb95e0(n);
    }
    if (func_02fb6b70(h) == 0) r = 0;
    return r;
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

#if ARM7I_FUNCTION == 0x02fc08b4
extern u8 data_02fdd468[];
extern u8 data_02fdd424[];
extern u8* data_02fcc1cc;
int ARM7i_02FC08B4(int id) {
    u8* p;
    switch (id) {
    case 0x400: p = data_02fdd468; break;
    case 0x401: p = data_02fdd424; break;
    default: p = data_02fcc1cc; break;
    }
    return (F32(p, 0x34) & 0x80) ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0ae0
struct Req { u32 a; u32 b; u32 c; u32 pad[2]; u32 e; u32 cmd; u32 d; };
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern int func_037c5540(void* queue, void* msg, int flags);
extern int func_037c55cc(void* queue, void** msg, int flags);
u32 ARM7i_02FC0AE0(u32 a, u32 b, u32 c, u32 d, u32 e) {
    void* msg;
    struct Req req;
    if (b == 0) return 0x200;
    req.a = a;
    req.b = b;
    req.c = c;
    req.d = d;
    req.e = e;
    req.cmd = 4;
    msg = &req;
    func_037c5540(data_02fdd344, msg, 1);
    func_037c55cc(data_02fdd364, &msg, 1);
    return (u32)msg;
}
#endif

#if ARM7I_FUNCTION == 0x02fc1220
extern u16 func_02fc1268(void);
extern void func_02fc3028(void);
extern void func_037c4228(u32 mask, void (*handler)(void));
extern void func_037c439c(u32 mask);
u16 ARM7i_02FC1220(void) {
    u16 ime = func_02fc1268();
    REG16(0x0400021c) = 0x100;
    func_037c4228(0x100, func_02fc3028);
    func_037c439c(0x100);
    return SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc1268
u16 ARM7i_DisableIme_02FC1268(void) { return SetIme(0); }
#endif

#if ARM7I_FUNCTION == 0x02fc21e0
typedef unsigned long long u64;
extern u8 data_02fdd2a0[];
extern u8 data_02fdd384[];
extern u8 data_02fdd2c8[];
extern u16 func_02fc1268(void);
extern void func_02fc3114(void* arg);
extern void func_037c67bc(void* alarm);
extern void func_037c66d8(void* alarm, u64 ticks, void (*handler)(void*), void* arg);
void ARM7i_02FC21E0(u32 t) {
    u16 ime = func_02fc1268();
    F32(data_02fdd2a0, 0x28) = t;
    func_037c67bc(data_02fdd384);
    func_037c66d8(data_02fdd384, ((u64)t * 0x82ea) >> 6, func_02fc3114, data_02fdd2c8);
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2258
u16 func_02fc1268(void);
void func_037c67bc(void* arg);
extern u8 data_02fdd384[];
void ARM7i_Call67BC_02FC2258(void) {
    u16 ime = func_02fc1268();
    func_037c67bc(data_02fdd384);
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2f8c
u16 func_02fc2f10(void);
u16 ARM7i_NandHalf_02FC2F8C(vu16* reg, u16 mask) {
    u16 ime = func_02fc2f10();
    u16 old = *reg;
    *reg = ~(old & mask);
    SetIme(ime);
    return old;
}
#endif

#if ARM7I_FUNCTION == 0x02fc34c8
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8* data_02fcc1cc;
extern u16 data_02fcc1c6;
extern u8 data_02fdd324[];
extern void func_02fc3294(void);
extern void func_02fc30e8(void);
extern void func_037ddd18(u16 v);
extern int func_037c5540(void* queue, void* msg, int flags);
void ARM7i_02FC34C8(void) {
    int timeout = 0;
    u32 i;
    if (data_037fc4b8 == 1) func_02fc3294();
    for (i = 0; i < (data_037fc4bc >> 6); i++) {
        while ((REG32(0x04004400) & 0x3e0) < 0x200) {
            if (timeout++ > 0x10000) {
                F32(data_02fcc1cc, 0x34) |= 0x100;
                return;
            }
        }
        func_037ddd18(data_02fcc1c6);
    }
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, (void*)func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3754
extern u32 data_037fc4b8;
extern u8* data_037fc4b4;
extern u32 data_037fc4bc;
extern u8 data_02fdd324[];
extern void func_02fc3294(void);
extern void func_02fc30e8(void);
extern u16 func_02fc2f8c(vu16* reg, u16 mask);
extern void func_037c747c(const void* src, volatile void* dst, u32 size);
extern int func_037c5540(void* queue, void* msg, int flags);
void ARM7i_02FC3754(void) {
    func_02fc2f8c((vu16*)0x0400481e, 0x200);
    if (data_037fc4b8 == 1) func_02fc3294();
    func_037c747c(data_037fc4b4, (volatile void*)0x04004830, data_037fc4bc);
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, (void*)func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3fd4
extern u8* data_02fcc1cc;
extern void func_03043bb4(vu16* reg, u16 value);
extern void func_02fc3bb8(u32 value);
extern void func_02fc2f5c(void* dst, vu16* reg);
u16 ARM7i_02FC3FD4(void) {
    u8* p;
    if (S16(data_02fcc1cc, 0x2e) != 0) {
        func_03043bb4((vu16*)0x04004804, 0);
        func_03043bb4((vu16*)0x04004806, 1);
    } else {
        func_03043bb4((vu16*)0x04004804, 0);
        func_03043bb4((vu16*)0x04004806, 0);
    }
    func_02fc3bb8(3);
    p = data_02fcc1cc;
    if (F32(p, 0x34) == 0) {
        if (S16(p, 0x2e) != 0)
            F16(p, 0x2c) = 1;
        else
            func_02fc2f5c(p + 0x2c, (vu16*)0x0400480e);
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4218
extern u8* data_02fcc1cc;
extern void func_03043bb4(vu16* reg, u16 value);
extern void func_02fc3bb8(u32 value);
extern void func_02fc2f5c(void* dst, vu16* reg);
u16 ARM7i_02FC4218(int mode) {
    vu16* reg;
    func_03043bb4((vu16*)0x04004804, 0);
    if (mode) {
        func_03043bb4((vu16*)0x04004806, 0);
        func_02fc3bb8(2);
    } else {
        func_03043bb4((vu16*)0x04004806, F16(data_02fcc1cc, 0x2c));
        func_02fc3bb8(10);
    }
    if (F32(data_02fcc1cc, 0x34) == 0) {
        reg = (vu16*)0x0400480c;
        func_02fc2f5c(data_02fcc1cc, reg);
        func_02fc2f5c(data_02fcc1cc + 2, reg + 1);
        func_02fc2f5c(data_02fcc1cc + 4, reg + 2);
        func_02fc2f5c(data_02fcc1cc + 6, reg + 3);
        func_02fc2f5c(data_02fcc1cc + 8, reg + 4);
        func_02fc2f5c(data_02fcc1cc + 10, reg + 5);
        func_02fc2f5c(data_02fcc1cc + 12, reg + 6);
        func_02fc2f5c(data_02fcc1cc + 14, reg + 7);
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc43fc
extern u8* data_02fcc1cc;
void func_03043bb4(vu16* reg, u16 value);
void func_02fc3bb8(u32 value);
void ARM7i_Setup4804_02FC43FC(void) {
    vu16* reg = (vu16*)0x04004804;
    func_03043bb4(reg, 0);
    func_03043bb4(reg + 1, F16(data_02fcc1cc, 0x2c));
    func_02fc3bb8(0xd);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4664
void func_02fc2f28(vu16* reg, u16 mask);
void ARM7i_Clear4824Bit8_02FC4664(void) { func_02fc2f28((vu16*)0x04004824, 0xfeff); }
#endif

#if ARM7I_FUNCTION == 0x02fc4bd8
extern int func_02fc0e70(u32 b, u32 c, u32 a, u32 size, u32* out);
extern int func_02fc0b54(u32 b, u32 c, u32 a, u32 size, u32* out);
extern int func_02fc0ae0(u32 b, u32 c, u32 a, u32 size, u32* out);
int ARM7i_02FC4BD8(u32 flags, u32 a, u32 b, u32 c, int mode) {
    u16 r;
    u32 out[2];
    if (mode)
        r = func_02fc0e70(b, c, a, 0x400, out);
    else if (flags & 0x80)
        r = func_02fc0b54(b, c, a, 0x400, out);
    else
        r = func_02fc0ae0(b, c, a, 0x400, out);
    return r == 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6350
extern u8 data_02fe1718;
void func_02fc64e8(void);
void ARM7i_SetFlag10_02FC6350(void) { data_02fe1718 |= 0x10; func_02fc64e8(); }
#endif

#if ARM7I_FUNCTION == 0x02fc6948
struct Big { u32 id:25; u32 b25:4; u32 used:1; u32 b30:1; u32 b31:1; u8 rest[0x64c]; };
struct Pool { u8 small[0x60]; struct Big big[8]; u32 x; u32 count; };
extern struct Pool data_02fe172c;
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
struct Big* ARM7i_02FC6948(void) {
    struct Big* r = 0;
    u32 st = func_037c6ec0();
    struct Pool* p = &data_02fe172c;
    int i;
    for (i = 0; i < 8; i++) {
        struct Big* e = &p->big[i];
        if (!e->used) { e->used = 1; e->b30 = 0; e->b31 = 0; p->count++; r = e; break; }
    }
    func_037c6ed4(st);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc76fc
int ARM7i_02FC76FC(u16* dst, const u16* src, int n) {
    int i = 0;
    while (i < n - 1 && src[i] != 0) { dst[i] = src[i]; i++; }
    if (n > 0) dst[i] = 0;
    while (src[i] != 0) i++;
    return i;
}
#endif

#if ARM7I_FUNCTION == 0x02fc783c
struct Count25 { u32 value:25; u32 high:7; };
extern u32 data_02fe4a20[];
void ARM7i_SetSlot_02FC783C(s32 index, const struct Count25* count) {
    if (index < 0) return;
    if ((u32)index < 26) data_02fe4a20[index] = count->value + 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8514
struct Cmd_8514 { u32 f0; u32 result; u32 f8; u32 fc; u32 handle; u8* buf; u32 size; };
struct Ent_8514 { u32 f0; void* file; u32 flags; };
struct File_8514 { u8** f0; u32 f4; u32 flags; };
extern struct Ent_8514* func_02fc6ff4(u32 handle, u32 mode, u32* result);
extern struct File_8514* func_02fb6440(void* file, u32 a);
extern int func_02fb2038(void* file, void* stat);
extern int func_02fc70a0(int ok, u32 drive, u32 code, u32* result);
extern u32 func_02fb5f50(void* file, u32 a, u32 b);
extern void func_02fc6d10(u32 drive, u32 size);
extern s32 func_02fb4214(void* file, void* dst, u32 size);
extern int func_02fbe40c(void);
extern void func_02fb6b28(void* h);
extern void func_02fc6d98(u32 drive);
void ARM7i_02FC8514(struct Cmd_8514* cmd)
{
    void* h;
    s32 last;
    u8 stat[0x30];
    struct Ent_8514* entry;
    struct File_8514* file;
    int aligned;
    u8* buf;
    u32 done;
    u32 chunk;
    entry = func_02fc6ff4(cmd->handle, 2, &cmd->result);
    if (entry != 0) {
        aligned = 0;
        file = func_02fb6440(entry->file, 0);
        if (file != 0) {
            h = FP(*file->f0, 0x34);
            if ((file->flags & 3) == 0)
                aligned = 1;
            done = 0;
            cmd->result = 0;
            buf = cmd->buf;
            if (entry->flags & 0x10) {
                if (func_02fc70a0(func_02fb2038(entry->file, stat) == 0, (entry->f0 << 3) >> 28, 5, &cmd->result) != 0) {
                    u32 pos = func_02fb5f50(entry->file, 0, 1);
                    if (cmd->size > F32(stat, 0x14) - pos)
                        cmd->size = F32(stat, 0x14) - pos;
                }
            }
            if (cmd->result != 0)
                return;
            func_02fc6d10((entry->f0 << 3) >> 28, cmd->size);
            while (done < cmd->size) {
                chunk = cmd->size - done;
                if (!aligned) {
                    if (chunk > 0x3ff - (file->flags & 0x1ff))
                        chunk = 0x3ff - (file->flags & 0x1ff);
                }
                last = func_02fb4214(entry->file, buf + done, chunk);
                done += last;
                if (last != chunk) {
                    func_02fc70a0((s32)chunk >= 0 && func_02fbe40c() == 0, (entry->f0 << 3) >> 28, 5, &cmd->result);
                    break;
                }
            }
            func_02fb6b28(h);
            func_02fc6d98((entry->f0 << 3) >> 28);
            if (last == -1)
                cmd->size = -1;
            else
                cmd->size = done;
        } else {
            func_02fc70a0(file != 0, (entry->f0 << 3) >> 28, 5, &cmd->result);
            cmd->size = -1;
        }
    } else {
        cmd->size = -1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc8710
struct Ent { u32 lo:25; u32 kind:4; u32 hi:3; u32 w1; };
extern struct Ent* func_02fc6ff4(u32 a, int b, void* c);
extern int func_02fbf6b4(u32 a, u32 b, u32 c);
extern int func_02fc70a0(int a, int kind, int b, void* c);
void ARM7i_02FC8710(u8* p) {
    struct Ent* e = func_02fc6ff4(F32(p, 0x10), 4, p + 4);
    if (e == 0) return;
    if (F32(p, 0x14) & 3) { F32(p, 4) = 5; return; }
    func_02fc70a0(func_02fbf6b4(e->w1, F32(p, 0x14), F32(p, 0x18)), e->kind, 5, p + 4);
}
#endif

#if ARM7I_FUNCTION == 0x02fc88bc
struct Ent { u32 lo:25; u32 kind:4; u32 hi:3; u32 w1; };
extern struct Ent* func_02fc6ff4(u32 a, int b, void* c);
extern int func_02fb2038(u32 a, u32* info);
extern int func_02fc70a0(int a, int kind, int b, void* c);
void ARM7i_02FC88BC(u8* p) {
    u32 info[12];
    struct Ent* e = func_02fc6ff4(F32(p, 0x10), 4, p + 4);
    if (e == 0) return;
    if (func_02fc70a0(func_02fb2038(e->w1, info) == 0, e->kind, 5, p + 4)) F32(p, 0x14) = info[5];
}
#endif

#if ARM7I_FUNCTION == 0x02fc8cc0
struct Ent { u32 lo:25; u32 kind:4; u32 b29:1; u32 b30:1; u32 b31:1; };
extern struct Ent* func_02fc7054(u32 a, int b, void* c);
extern int func_02fc9f9c(u8* dst, u8* name, u8 n, u8* a, u8* b);
extern void func_037c7b78(u8* dst, u8* src);
extern int func_02fc76fc(u8* dst, u8* src, int n);
extern int func_02fc6ee8(u32 kind);
extern int func_02fbf3f8(u8* a, u8* b, int c);
extern void func_02fbaaac(u8* a);
void ARM7i_02FC8CC0(u8* p) {
    struct Ent* e = func_02fc7054(F32(p, 16), 4, p + 4);
    u8* b;
    if (e == 0) return;
    if (!e->b30) {
        F32(p, 4) = 3;
        return;
    }
    b = (u8*)e;
    if (func_02fc9f9c(p + 20, b + 18, b[0x64c], b + 4, b + 14) == 0) func_037c7b78(p + 20, b + 18 + 0x200);
    func_02fc76fc(p + 36, b + 18, 0x105);
    F32(p, 0x240) = b[0x220];
    if (func_02fc6ee8(e->kind)) F32(p, 0x240) |= 0x200;
    F32(p, 0x230) = (b[0x220] & 0x10) ? 0 : F32(b, 0x228);
    F32(p, 0x238) = (F16(b, 0x224) << 16) | F16(b, 0x222);
    F32(p, 4) = 0;
    if (func_02fbf3f8(b + 4, b + 0x64c, !e->b31) == 0) {
        e->b30 = 0;
        func_02fbaaac(b + 4);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fcc5c4
extern int func_02fcc424(int a, int b, int c, int d);
int ARM7i_Veneer_02FCC5C4(int a, int b, int c, int d)
{
    return func_02fcc424(a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc650
extern void func_037c886c(int on);
extern void func_037c513c(int a);
void ARM7i_02FCC650(int mode) {
    int v;
    switch (mode) {
    case 0: v = 1; break;
    case 1: v = 0; break;
    default: return;
    }
    func_037c886c(v);
    func_037c513c(5);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc688
void ARM7i_02FCC688(void)
{
    REG32(0x04004400) = 0x10c00;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc6e4
void ARM7i_Write3_02FCC6E4(const u32* src)
{
    volatile u32* dst = (volatile u32*)0x04004420;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
#endif

#if ARM7I_FUNCTION == 0x02fcc784
void ARM7i_Write4_02FCC784(const u32* src)
{
    volatile u32* dst = (volatile u32*)0x040044a0;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
#endif

#if ARM7I_FUNCTION == 0x02fcc868
void ARM7i_Set408_02FCC868(u32 value)
{
    REG32(0x04004408) = value;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd4f4
extern void func_02fcc708(u32 a);
extern void func_02fcc8a8(int a, int b, int c, int d, int e);
extern void func_02fcc868(u32 v);
extern void func_02fcc90c(void);
extern u32 func_02fcc878(void);
void ARM7i_02FCD4F4(u32 a, u32* out) {
    func_02fcc708(a);
    func_02fcc8a8(2, 0, 1, 0, 0);
    func_02fcc868(0);
    func_02fcc868(0);
    func_02fcc868(0);
    func_02fcc868(0);
    func_02fcc90c();
    out[0] = func_02fcc878();
    out[1] = func_02fcc878();
    out[2] = func_02fcc878();
    out[3] = func_02fcc878();
}
#endif

#if ARM7I_FUNCTION == 0x03041668
struct Hook { u32 limit; void* arg; void (*fn)(void* arg); };
extern struct Hook data_03043f50;
extern u8 data_0304401c[], data_03043f5c[], data_03043f7c[], data_0304407c[], data_0304405c[];
extern u8 data_0304403c[], data_03043ffc[], data_03043fdc[], data_03043f9c[], data_03043fbc[];
extern void func_030417f8(u8* q, u8* m);
void ARM7i_03041668(u8* m) {
    u8* q;
    u32 lim = 0;
    if (m == 0) return;
    switch (F32(m, 4)) {
    case 0: q = data_0304401c; break;
    case 1: q = data_03043f5c; break;
    case 2: q = data_03043f7c; break;
    case 3: q = data_0304407c; break;
    case 4: q = data_0304405c; break;
    case 6: q = data_0304403c; lim = 0x680; break;
    case 7: q = data_03043ffc; lim = 0x400; break;
    case 8: q = data_03043fdc; lim = 0x200; break;
    case 9: q = data_03043f9c; lim = 0x100; break;
    case 10: q = data_03043fbc; lim = 0x80; break;
    case 5:
        return;
    default:
        return;
    }
    if (data_03043f50.limit != 0 && lim > data_03043f50.limit) {
        data_03043f50.limit = 0;
        data_03043f50.fn(data_03043f50.arg);
    }
    func_030417f8(q, m);
}
#endif

#if ARM7I_FUNCTION == 0x030417b4
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
u32* ARM7i_030417B4(u32** q) {
    u32* n = q[0];
    if (n == 0) return 0;
    func_037c5794(q + 2);
    q[0] = (u32*)n[0];
    if (q[0] == 0) q[1] = q[0];
    func_037c57e8(q + 2);
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x03041d88
extern int func_03041628(void* b, int n);
extern u8* func_0304177c(void* b);
int ARM7i_03041D88(void* a, void* b, u8 c) {
    u8* p;
    if (func_03041628(b, 2)) return 2;
    p = func_0304177c(b);
    p[1] = c;
    p[0] = 0;
    return 0;
}
#endif
