/* ARM7i slice A7I_31 functions, written from the ROM disassembly. */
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

#if ARM7I_FUNCTION == 0x02f8db20
typedef unsigned long long u64;
extern u8 data_02fce79c[];
extern u8 data_037e543c[];
extern u8 data_02fcd824[];
extern void func_02f8d910(void);
extern void func_037c6a74(void* alarm, u32 a, u32 b, void (*fn)(void), u32 c);
extern u64 func_037c6408(void);
extern u32* func_02f88724(void);
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern void func_02f8dd34(void);
#define F64(p, o) (*(u64*)((u8*)(p) + (o)))
void ARM7i_02F8DB20(void)
{
    int ok;
    u8* st = FPTR(data_02fce79c, 0x550);
    u32* p;
    u16* m;
    if (F32(st, 12) != 1)
        return;
    func_037c6a74(data_037e543c, 200, 263, func_02f8d910, 1);
    if (F64(st, 0x7b8) != 0) {
        u64 now;
        ok = 0;
        now = func_037c6408() | 1;
        if (F64(st, 0x738) != 0 && now - F64(st, 0x738) > F64(st, 0x7b8)) {
            F64(st, 0x738) = 0;
            p = func_02f88724();
            if (p != 0) {
                p[0] = 37;
                p[1] = 0;
                p[2] = 0x8001;
                ok = func_037c5540(data_02fcd824, p, 0);
            }
            if (ok == 0) {
                m = func_037dd618();
                m[0] = 128;
                m[1] = 8;
                m[2] = 22;
                m[3] = 37;
                func_037dd5cc(m);
            }
            return;
        }
    }
    func_02f8dd34();
}
#endif

#if ARM7I_FUNCTION == 0x02f8d590
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u8* func_02f8a8a0(void* buf);
extern void func_02f8d728(u16 code, u16 status);
extern int func_02f88410(int n, void* buf);
extern u8* func_02f8a82c(void* buf);
extern u8* func_02f89d74(void* buf, int a, int b, int c);
extern void func_037c75d4(void* dst, int v, u32 n);
extern u8* func_02f8a128(void* buf, u16 a, u16 b, u16 d, u8* key);
extern u8* func_02f8a814(void* buf);
void ARM7i_02F8D590(u16* req) {
    u8 key[16];
    u8 buf[512];
    u16 v;
    u8* r;
    u16 hi;
    u16 a;
    u16 b;
    u16 lo;
    u16 d;
    u16* m;
    u16 c;
    u8* bp = buf;
    u8* st = FPTR(data_02fce79c, 0x550);
    u16 err;
    if (F16(st, 0) != 2) {
        m = func_037dd618();
        m[0] = 30;
        m[1] = 3;
        func_037dd5cc(m);
        return;
    }
    r = func_02f8a8a0(bp);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8d728(0x308, err);
        return;
    }
    v = F16(r, 6);
    F16(st, 0xe6) = 2;
    if (v == 16) {
        if (func_02f88410(10, bp) == 0)
            return;
        r = func_02f8a82c(bp);
        err = F16(r, 4);
    if (err != 0) {
            func_02f8d728(0x303, err);
            return;
        }
        F16(st, 0) = 3;
        r = func_02f89d74(bp, 1, 0, 1);
        err = F16(r, 4);
    if (err != 0) {
            func_02f8d728(1, err);
            return;
        }
        F16(st, 0xc6) = 1;
    }
    a = req[1];
    b = req[2];
    c = req[3];
    d = req[4];
    func_037c75d4(key, 0, 16);
    key[0] = c;
    r = func_02f8a128(bp, a, b, d, key);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8d728(10, err);
        return;
    }
    v = F16(r, 8);
    lo = v & 0xff;
    hi = v >> 8;
    r = func_02f8a814(bp);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8d728(0x302, err);
        return;
    }
    F16(st, 0) = 2;
    m = func_037dd618();
    m[0] = 30;
    m[1] = 0;
    m[4] = lo;
    m[5] = hi;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8b144
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* m);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u8* func_02f89f78(void* buf, u8* mac, int n);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02f8c7a8(int a, u16 id, u8* mac);
extern u8* func_02f89d28(void* buf, int v);
extern void func_02f8b2fc(u32 code, u16 status);
extern u8* func_02f8a814(void* buf);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_02f8878c(void);
void ARM7i_02F8B144(void)
{
    u8 mac[8];
    u8 buf[512];
    int i;
    u16* m;
    u16 err;
    int j;
    u32 s;
    u8* st = FPTR(data_02fce79c, 0x550);
    if (F16(st, 0) != 7) {
        m = func_037dd618();
        m[0] = 9;
        m[1] = 3;
        func_037dd5cc(m);
        return;
    }
    F16(st, 246) = 0;
    for (i = 1; i < 16; i++) {
        if (F16(st, 0x182) & (1 << i)) {
            func_037c7668(st + 296 + (i - 1) * 6, mac, 6);
            for (j = 0; j < 2; j++) {
                u16 r = F16(func_02f89f78(buf, mac, 3), 4);
                if (r == 0)
                    break;
                if (r != 7 && r != 12)
                    break;
            }
            s = func_037c6ec0();
            if (F16(st, 0x182) & (1 << i)) {
                F16(st, 0x182) &= (u16)~(1 << i);
                F16(st, 134) &= (u16)~(1 << i);
                F32(st + i * 8, 1848) = 0;
                F32(st + i * 8, 1852) = 0;
                func_037c6ed4(s);
                func_02f8c7a8(1, i, mac);
            } else {
                func_037c6ed4(s);
            }
        }
    }
    err = F16(func_02f89d28(buf, 1), 4);
    if (err != 0) {
        func_02f8b2fc(0, err);
        return;
    }
    F16(st, 194) = 0;
    F16(st, 0) = 3;
    err = F16(func_02f8a814(buf), 4);
    if (err != 0) {
        func_02f8b2fc(0x302, err);
        return;
    }
    F16(st, 0) = 2;
    F32(st, 408) = 0;
    F16(st, 0x196) = 0;
    func_037c75d4(st + 412, 0, 80);
    func_02f8878c();
    m = func_037dd618();
    m[0] = 9;
    m[1] = 0;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8aeb4
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern int func_02f88410(int n, void* buf);
extern u8* func_02f8a82c(void* buf);
extern void func_02f8b108(u16 code, u16 status);
extern u8* func_02f89d74(void* buf, u16 a, int b, int c);
extern void func_037c7448(u32 value, void* dst, u32 size);
extern void func_02f8834c(void* out, void* in);
extern u8* func_02f8a068(void* buf, int a, u16* info, u16 b, int c, u16 d, int e, int f, u16 len, void* hdr);
extern void func_02f887c0(u16 v);
extern void func_02f88808(u16 v);
void ARM7i_02F8AEB4(u32* req)
{
    u16 info[16];
    u8 buf[512];
    u8 hdr[128];
    u8* bp = buf;
    u8* st = FPTR(data_02fce79c, 0x550);
    u16* m;
    u16 flag;
    u32 want;
    u8* r;
    u16 err;
    u32 s;
    u8* p;
    if (F16(st, 0) != 2 || (F32(st, 0xc8) & 1)) {
        m = func_037dd618();
        m[0] = 8;
        m[1] = 3;
        m[4] = 0;
        func_037dd5cc(m);
        return;
    }
    want = req[1];
    if ((F16(st, 0x1f6) & ((1 << F16(st, 0x11a)) >> 1)) == 0) {
        m = func_037dd618();
        m[0] = 8;
        m[1] = 6;
        m[4] = 0;
        func_037dd5cc(m);
        return;
    }
    F16(st, 0xe6) = 1;
    F16(st, 0x188) = 0;
    s = func_037c6ec0();
    F16(st, 0x182) = 0;
    F16(st, 0x86) = 0;
    func_037c6ed4(s);
    F16(st, 0x1ee) = 1;
    if (func_02f88410(8, bp) == 0)
        return;
    r = func_02f8a82c(bp);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8b108(0x303, err);
        return;
    }
    flag = want != 0 ? 1 : 0;
    r = func_02f89d74(bp, flag, 0, 1);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8b108(1, err);
        return;
    }
    F16(st, 0xc6) = flag;
    p = st + 0xe8;
    func_037c7448(0, hdr, 128);
    func_02f8834c(hdr, p);
    func_037c7448(0, info, 32);
    info[0] = F32(p, 8);
    info[1] = F32(p, 8) >> 16;
    info[2] = F16(p, 12);
    info[3] = 0;
    r = func_02f8a068(bp, 32, info, F16(p, 24), 2, F16(p, 50), 3, 3, F16(p, 4) + 16, hdr);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8b108(9, err);
        return;
    }
    func_02f887c0(F16(p, 52) + (F16(p, 20) != 0 ? 42 : 0));
    func_02f88808(F16(p, 54) + (F16(p, 20) != 0 ? 6 : 0));
    m = func_037dd618();
    F16(st, 0) = 7;
    m[0] = 8;
    m[1] = 0;
    m[4] = 0;
    m[22] = F16(st, 0x30);
    m[23] = F16(st, 0x32);
    func_037dd5cc(m);
    F16(st, 0xc2) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a9c8
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02f8f17c(int a, u16 b);
extern void func_02f8d854(void);
extern void func_02f88674(void);
extern void func_02f8f4c4(u16 v);
extern void func_02f8c7a8(int mode, u16 id, u8* mac);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u8* func_02f8a8a0(void* buf);
extern u8* func_02f8a7e8(void* buf);
extern void func_02f8ad20(u16 code, u16 status);
extern u8* func_02f89f78(void* buf, u8* mac, int n);
extern u8* func_02f89d28(void* buf, int v);
extern u8* func_02f8a814(void* buf);
extern u8* func_02f8a514(void* buf, int v);
extern void func_02f8878c(void);
void ARM7i_02F8A9C8(void)
{
    u8 mac[6];
    u8 bc[6];
    u8 buf[512];
    int i;
    u8* st = FPTR(data_02fce79c, 0x550);
    int restart = 0;
    int flag;
    u32 s;
    u16 bits;
    u8* r;
    u16 err;
    u16 mode;
    u16 sub;
    u16* m;
    s = func_037c6ec0();
    if (F32(st, 12) == 1) {
        func_02f8f17c(0, 0xffff);
        F32(st, 12) = 0;
        restart = 1;
        func_02f8d854();
        func_02f88674();
        if (F16(st, 0) == 10)
            F16(st, 0) = 8;
        else if (F16(st, 0) == 9)
            F16(st, 0) = 7;
    }
    if (F16(st, 0) == 7 || F16(st, 0) == 8) {
        bits = F16(st, 0x182);
        flag = F16(st, 0) == 7;
    } else {
        bits = 0;
    }
    F16(st, 0x182) = 0;
    F16(st, 0x86) = 0;
    F32(st, 0x14) = 0;
    F32(st, 0x10) = 0;
    F32(st, 0x1c) = 0;
    F16(st, 0xc2) = 0;
    func_037c6ed4(s);
    if (restart)
        func_02f8f4c4(0xffff);
    if (flag)
        F16(st, 0xf6) = 0;
    if (bits != 0) {
        for (i = 0; i < 16; i++) {
            if (bits & (1 << i))
                func_02f8c7a8(flag, i, i == 0 ? st + 0x18a : st + 0x128 + (i - 1) * 6);
        }
    }
    func_037c75d4(st + 0x128, 0, 90);
    r = func_02f8a8a0(buf);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8ad20(0x308, err);
        return;
    }
    mode = F16(r, 6);
    r = func_02f8a7e8(buf);
    err = F16(r, 4);
    if (err != 0) {
        func_02f8ad20(0x284, err);
        return;
    }
    sub = F16(r, 6);
    switch (mode) {
    case 48:
    case 64:
        if (sub == 2 || sub == 3) {
            func_037c7668(st + 0x18a, mac, 6);
            for (i = 0; i < 2; i++) {
                if (F16(st, 0) != 8)
                    break;
                switch (F16(func_02f89f78(buf, mac, 3), 4)) {
                case 0:
                    F16(st, 0) = 3;
                    goto done;
                case 7:
                case 12:
                    continue;
                }
                break;
            }
        done:;
        } else if (sub == 1) {
            func_037c75d4(bc, 0xff, 6);
            if (F16(func_02f89f78(buf, bc, 3), 4) == 0)
                F16(st, 0) = 3;
        }
    case 32:
        r = func_02f89d28(buf, 1);
        err = F16(r, 4);
        if (err != 0) {
            func_02f8ad20(0, err);
            return;
        }
    case 0:
        r = func_02f8a814(buf);
        err = F16(r, 4);
        if (err != 0) {
            func_02f8ad20(0x302, err);
            return;
        }
    case 16:
        if (F16(st, 0x1ee) == 0) {
            r = func_02f8a514(buf, 1);
            err = F16(r, 4);
            if (err != 0) {
                func_02f8ad20(0x20e, err);
                return;
            }
            F16(st, 0x1ee) = 1;
        }
        F16(st, 0) = 2;
        F32(st, 0x198) = 0;
        func_02f8878c();
        break;
    case 17:
    case 18:
    default:
        func_02f8ad20(0x308, 0);
        return;
    }
    m = func_037dd618();
    m[0] = 1;
    m[1] = 0;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8cc78
extern u8 data_02fce79c[];
extern int func_02f8f028(u16 bits, u16 a20, u16 a16, u32 valid,
                         u32 a4, u16 a8, u32 a24, u32 a28);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8CC78(u32* req) {
    u32 a4;
    u16 a16;
    u16 a8;
    u16 mode;
    u32 valid;
    u32 a24;
    u16 a20;
    u32 a28;
    int status;
    u16 bits;
    u8* st;
    u16* m;
    u16 s30, s32;
    a8 = req[2];
    a16 = req[4];
    st = FPTR(data_02fce79c, 0x550);
    a20 = req[5];
    mode = F16(st + 0x100, 0x88);
    bits = F16(st + 0x100, 0x82);
    a4 = req[1];
    valid = req[3];
    a24 = req[6];
    a28 = req[7];
    if (mode != 0)
        valid = 1;
    if (F32(st, 12) == 0)
        status = 3;
    else if ((valid & bits) == 0)
        status = 0;
    else
        status = func_02f8f028(bits, a20, a16, valid, a4, a8, a24, a28);
    if (status == 2)
        return;
    m = func_037dd618();
    m[0] = 129;
    m[1] = status;
    m[4] = 20;
    m[5] = a16;
    m[6] = valid;
    m[7] = status == 10 ? valid & bits : 0;
    m[8] = 0;
    m[12] = a8;
    F32(m, 20) = a4;
    F32(m, 28) = a24;
    F32(m, 32) = a28;
    m[13] = 0xffff;
    s30 = F16(st, 0x30);
    s32 = F16(st, 0x32);
    m[18] = F16(st + 0x100, 0x88) == 0 ? s30 : s32;
    m[19] = F16(st + 0x100, 0x88) == 0 ? s32 : s30;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d910
extern u8 data_02fce79c[];
extern u8 data_037e543c[];
extern void func_037c6a74(void* alarm, int a, int b, void (*cb)(void), int c);
extern void ARM7i_02F8DA60(void);
extern void func_02f8db20(void);
void ARM7i_02F8D910(void)
{
    u8* w = FPTR(data_02fce79c, 0x550);
    u32 now = REG16(0x0380fff0);
    F32(w, 0xd0) = now;
    if (F32(w, 0xd4) != now) {
        u8* x;
        u32 hi;
        u32 lo;
        int i;
        u32 t;
        u32 vc;
        u32 limit;
        F32(w, 0xd4) = now;
        x = FPTR(data_02fce79c, 0x550);
        F32(x, 0xd0) <<= 6;
        lo = REG16(0x048080f8);
        hi = REG16(0x048080fa);
        t = REG16(0x048080f8);
        if (lo > t)
            hi = REG16(0x048080fa);
        hi = t | (hi << 16);
        vc = REG16(0x04000006);
        limit = hi & 0x3fffc0;
        limit = ((limit * 2 + ((0x107 - vc) * 127)) >> 1) & 0x3fffc0;
        if (F32(x, 0xd0) > limit) {
            F32(x, 0xd8) = 0;
        } else {
            for (i = 1; i < 30; i++) {
                F32(x, 0xd0) += 0x414b;
                if (F32(x, 0xd0) > limit) {
                    F32(x, 0xd8) = F32(x, 0xd0) - limit;
                    if (F32(x, 0xd8) > 0x400e)
                        F32(x, 0xd8) = 0;
                    goto done;
                }
            }
            F32(x, 0xd8) = 0;
        }
    }
done:
    if (F32(w, 0xd8) > 127) {
        func_037c6a74(data_037e543c, 208, 263, ARM7i_02F8DA60, 2);
    } else {
        F32(w, 0x1c) = 1;
        func_037c6a74(data_037e543c, S16(w, 0x42), 263, func_02f8db20, 4);
    }
}
#endif
