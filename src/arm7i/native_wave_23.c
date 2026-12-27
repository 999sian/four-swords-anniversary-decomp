#include "native_recovered_network.h"
/* ARM7i partition 23 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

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
#define SHARED (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02fcc4f8
extern int func_02fcc430(int a, int b, int c, int d);
int ARM7i_Veneer_02FCC4F8(int a, int b, int c, int d)
{
    return func_02fcc430(a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02f96f04
struct Flags02F96F04 { u16 lo:7; u16 b7:1; u16 hi:8; };
void ARM7i_02F96F04(u16 v)
{
    F16(SHARED, 0x3ae) = v;
    REG16(0x0480802a) = v;
    if (((struct Flags02F96F04*)(SHARED + 0x33a))->b7)
        REG16(0x04808028) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02fca30c
extern void* func_02fca158(u32 flags);
extern void func_02fca4d4(void* p);
extern void func_02fca27c(void* p);
extern void func_037c57e8(void* p);
extern u8 data_02fe4ca0[];
extern u8 data_02fe4ccc[];
void ARM7i_02FCA30C(void* arg)
{
    void* p = func_02fca158(0x80000000);
    F32(p, 0x10) = 0;
    F32(p, 0x14) = 0;
    F32(p, 0x18) = (u32)arg;
    func_02fca4d4(p);
    func_02fca27c(p);
    if (p == *(void**)(data_02fe4ca0 + 0x44))
        func_037c57e8(data_02fe4ccc);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6368
#pragma optimization_level 2
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern u32* func_02fb6440(int h, int flags);
extern int func_02fbe40c(void);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb4b70(u32* p);
extern void ARM7i_Release_02FB65C4(u32* p);
extern int func_02fb6b70(u32 vol);
int ARM7i_02FB6368(int h)
{
    u32 vol;
    u32* p;
    int r;
    if (data_02fdcd00 == 0)
        return -1;
    r = 0;
    func_02fbe3f0(0);
    p = func_02fb6440(h, 0);
    if (p == 0) {
        if (func_02fbe40c() != 14)
            return -1;
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        F32(FPTR(data_02fdcd00, 0xf8) + h * 44, 24) = 1;
        func_02fbc828(FPTR(data_02fdcd00, 0x358));
        func_02fbe3f0(0);
        return 0;
    }
    vol = F32(*(u8**)p[0], 52);
    if (F16(p, 4) & 3) {
        if (func_02fb4b70(p) == 0)
            r = -1;
    }
    ARM7i_Release_02FB65C4(p);
    if (func_02fb6b70(vol) == 0)
        r = -1;
    return r;
}
#pragma optimization_level reset
#endif

#if ARM7I_FUNCTION == 0x02f917cc
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037de280(void);
extern void func_037de2b0(void);
extern u32 func_037de324(u32 bus, u32 reg, u32 value);
extern u32 ARM7i_02F91834(u32 reg);
void ARM7i_02F917CC(int enable)
{
    u32 reg = 0x30;
    u8 mask = 0x10;
    u8 value;
    u32 newValue;
    u32 state;
    func_037de280();
    value = enable ? 0x10 : 0;
    newValue = ARM7i_02F91834(reg);
    value &= mask;
    newValue &= (u8)~mask;
    newValue |= value;
    state = func_037c6ec0();
    func_037de280();
    func_037de324(4, reg, newValue);
    func_037de2b0();
    func_037c6ed4(state);
    func_037de2b0();
}
#endif

#if ARM7I_FUNCTION == 0x02f9a350
struct W404_02F9A350 { u16 state; u16 pad; u16 f4; };
extern void func_037c072c(int a, int b);
void ARM7i_02F9A350(void)
{
    u8* s = SHARED;
    struct W404_02F9A350* w = (struct W404_02F9A350*)(s + 4 + 0x400);
    w->f4 = 7;
    w->state = 0x25;
    func_037c072c(2, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fbb00c
extern void func_02fb53ec(void* dst, int v, u32 n);
int ARM7i_02FBB00C(u8* name, u8* ext, u8* src)
{
    int i;
    func_02fb53ec(name, ' ', 8);
    i = 0;
    name[8] = i;
    func_02fb53ec(ext, ' ', 3);
    ext[3] = i;
    if (src[0] == '.') {
        name[0] = '.';
        if (src[1] == '.') {
            name[1] = '.';
            return 1;
        }
        if (src[1] == 0)
            i = 1;
        return i;
    }
    while (*src != 0) {
        if (*src == '.') {
            src++;
            break;
        }
        if (i < 8)
            *name++ = *src;
        i++;
        src++;
    }
    i = 0;
    while (*src != 0) {
        if (i < 3)
            *ext++ = *src;
        i++;
        src++;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa7e1c
extern int func_037c7798(const void* a, const void* b, u32 n);
extern int ARM7i_SetBlob17C_02FA65D0(void* ctx, void* data, u32 len);
extern int ARM7i_SetBlob180_02FA663C(void* ctx, void* data, u32 len);
int ARM7i_02FA7E1C(u8* obj)
{
    register int i;
    int r = 0;
    register u8* tbl = FPTR(obj, 0xdc);
    register u8* found = 0;
    if (tbl == 0)
        return -1;
    for (i = 0; i < S32(obj, 0xe0); i++) {
        u8* cur;
        u8* e;
        e = tbl + i * 164;
        cur = FPTR(obj, 0xbc);
        if (func_037c7798(e, obj + 156, 6) == 0) {
            if (cur == 0 || (F32(cur, 20) == F32(e, 40) &&
                func_037c7798(e + 6, FPTR(cur, 16), F32(cur, 20)) == 0) ||
                F32(cur, 20) == 0) {
                found = e;
                break;
            }
        }
    }
    if (found != 0) {
        if (ARM7i_SetBlob17C_02FA65D0(FPTR(obj, 0xec), found + 44, F32(found, 84)) != 0 ||
            ARM7i_SetBlob180_02FA663C(FPTR(obj, 0xec), found + 88, F32(found, 128)) != 0)
            r = -1;
    } else {
        r = -1;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb76c
extern u32 ARM7i_02FBB6FC(u8* v, u32 start, u32 end, u32* err);
extern int ARM7i_Func_02FBBBC4(u8* v, u32 c);
extern void func_02fbe3f0(int code);
u32 ARM7i_02FBB76C(u8* v, u32 hint)
{
    u32 c;
    u32 err;
    if (hint < 2)
        hint = 2;
    if (hint >= F32(v, 124))
        hint = 2;
    c = ARM7i_02FBB6FC(v, hint, F32(v, 124), &err);
    if (err != 0)
        return 0;
    if (c == 0) {
        c = ARM7i_02FBB6FC(v, 2, hint, &err);
        if (err != 0)
            return 0;
    }
    if (c == 0) {
        c = ARM7i_02FBB6FC(v, F32(v, 124), F32(v, 56) + 1, &err);
        if (err != 0)
            return 0;
    }
    if (c == 0) {
        func_02fbe3f0(7);
    } else {
        if (ARM7i_Func_02FBBBC4(v, c) == 0)
            return 0;
        F32(v, 132)--;
    }
    return c;
}
#endif

#if ARM7I_FUNCTION == 0x02fca27c
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037c4f60(void* p);
extern u8 data_02fe4cc8[];
extern u8 data_02fe4cc0[];
void ARM7i_02FCA27C(u8* item)
{
    int pending = 1;
    while (pending) {
        u32 state = func_037c6ec0();
        u8* volatile* link = (u8* volatile*)data_02fe4cc8;
        while (*link != 0) {
            if (*link == item) {
                *link = FPTR(*link, 12);
                FPTR(item, 12) = 0;
                pending = 0;
                break;
            }
            link = (u8* volatile*)(*link + 12);
        }
        if (pending)
            func_037c4f60(data_02fe4cc0);
        func_037c6ed4(state);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb1504
extern u8 data_030463b8[];
extern u8 data_03046408[];
extern void func_02fb0fa4(u8* node);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void ARM7i_02FB1504(u32 id)
{
    u8* node;
    u8* m = data_03046408;
    u8* prev;
    u8* g = data_030463b8;
    node = FPTR(g, 0x48);
    prev = 0;
    func_037c5794(m);
    while (node != 0) {
        if (F32(node, 4) == id) {
            if (prev == 0) {
                FPTR(g, 0x48) = FPTR(node, 0);
                func_02fb0fa4(node);
            } else {
                FPTR(prev, 0) = FPTR(node, 0);
                func_02fb0fa4(node);
            }
            if (FPTR(g, 0x4c) == node)
                FPTR(g, 0x4c) = prev;
            break;
        }
        prev = node;
        node = FPTR(node, 0);
    }
    func_037c57e8(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f9aa9c
extern u8* func_037c0a00(void* pool, int size);
extern void func_02f97f2c(int bits);
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
extern u16 ARM7i_ReadByte_02F97C0C(u8* p);
extern void func_02f97be0(u8* p, u16 v);
extern void func_037c0ed8(void* list, void* item);
int ARM7i_02F9AA9C(u16* addr, u32 seq, u8* data)
{
    u8* m;
    u32 i;
    m = func_037c0a00(SHARED + 0x188, 0x3a);
    if (m == 0) {
        func_02f97f2c(1);
        return 0;
    }
    F16(m, 12) = 0x86;
    F16(m, 14) = 21;
    ARM7i_CopyThreeHalfwords((u16*)(m + 16), addr);
    F16(m, 22) = seq & 0xfff;
    F16(m, 24) = ARM7i_ReadByte_02F97C0C(data + 1);
    for (i = 0; i < F16(m, 24); i++) {
        if (i >= 32)
            break;
        func_02f97be0(m + 26 + i, ARM7i_ReadByte_02F97C0C(data + 2 + i));
    }
    for (; i < 32; i++)
        func_02f97be0(m + 26 + i, 0);
    func_037c0ed8(SHARED + 0x188, m);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9bbc
u16 ARM7i_02FB9BBC(u32 base, u32 shift, u32 count, u32 flag, u32 total, u32* type)
{
    u32 n;
    if (flag == 0 || (total >> 11) >= 512) {
        n = total + (shift << 7);
        *type = 8;
        return n / ((shift << 7) + 1);
    }
    n = (total - base - flag) / shift;
    {
        u32 div;
        if (n <= count * 12 + 0xff7) {
            div = 0x155;
            *type = 3;
        } else {
            *type = 4;
            div = 0x100;
        }
        return (n + div - 1) / div;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f94f90
extern u8 data_02fced30[];
extern u8 data_02fd0d30[];
extern u8 data_02fd0fe0[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_037c75d4(void* dst, int v, u32 n);
extern int ARM7i_02F90A8C(int v);
typedef void (*ARM7i_02F94F90_Callback)(void* msg);
int ARM7i_02F94F90(u8* req)
{
    u8* work = data_02fced30;
    u16 msg[14];

    func_037c5794(data_02fd0fe0);
    if (F32(data_02fd0d30, 0x2f0) == 1 && ARM7i_02F90A8C(24) == 1) {
        ARM7i_02F94F90_Callback cb;
        msg[0] = 24;
        msg[1] = 12;
        msg[2] = 0;
        cb = (ARM7i_02F94F90_Callback)FP(work + 0x2000, 0x2d8);
        func_037c75d4(&msg[3], 0, 6);
        msg[8] = 12;
        ((u8*)msg)[20] = req[1];
        msg[6] = 0;
        ((u8*)msg)[21] = 0;
        ((u8*)msg)[22] = 0;
        ((u8*)msg)[23] = 0;
        if (cb != 0)
            cb(msg);
        func_037c57e8(work + 0x22b0);
        return 0;
    }
    func_037c57e8(work + 0x22b0);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2090
extern u16 data_02fcc1c4;
extern void* data_02fe15f8;
extern u32 data_037fc4bc;
extern void ARM7i_02FC358C(void);
extern void ARM7i_02FC30E8(void);
extern void func_037ddc7c(u16 ch);
extern void func_037ddd80(u16 ch, u32 v);
extern void func_037ddd70(u16 ch, u32 v);
extern void func_037ddb8c(u16 ch, volatile void* src, void* dst, u32 size, void* cb, void* arg, u32 flags);
extern void func_03043a20(u8* buf, u32 n, u32 c);
void ARM7i_02FC2090(u8* buf, u32 n, u32 c)
{
    u16 dma = data_02fcc1c4;
    if (dma == 0xff)
        *(volatile u16*)0x04004900 = (*(volatile u16*)0x04004900 & ~0x1000) | 0x800;
    else
        *(volatile u16*)0x04004900 = *(volatile u16*)0x04004900 & ~0x1800;
    *(volatile u16*)0x04004904 = data_037fc4bc;
    *(volatile u16*)0x04004908 = n;
    *(volatile u16*)0x04004900 |= 2 | 0x400;
    *(volatile u16*)0x040048d8 = 2;
    if (data_02fcc1c4 != 0xff) {
        func_037ddc7c(data_02fcc1c4);
        func_037ddd80(data_02fcc1c4, 128);
        func_037ddd70(data_02fcc1c4, 0x70000);
        func_037ddb8c(data_02fcc1c4, (volatile void*)0x0400490c, buf, data_037fc4bc * n, ARM7i_02FC30E8, 0, 0x8000000);
    } else {
        data_02fe15f8 = (void*)ARM7i_02FC358C;
    }
    func_03043a20(buf, n, c);
}
#endif

#if ARM7I_FUNCTION == 0x02f99a28
extern void func_02f96fdc(void* dst, void* src);
extern u8* func_02f9ec70(void* a, u16 b, int c);
extern void func_02f98984(void* q, void* e);
extern void func_02f9cd40(int v);
extern void func_02f9dc4c(void* p);
extern void func_02f9de60(void* p);
int ARM7i_02F99A28(u8* in, u8* out)
{
    u8* st = SHARED + 0x404;
    u16 mode;
    u8* e;
    F16(out, 2) = 4;
    mode = F16(SHARED, 0x32e);
    if (mode != 3 && mode != 2 && mode != 1)
        return 11;
    if (F16(SHARED, 0x34c) < 48)
        return 1;
    if ((mode == 2 || mode == 3) && (F16(in, 16) & 1))
        return 5;
    func_02f96fdc(out + 6, in + 16);
    e = func_02f9ec70(out + 6, F16(in, 22), 0);
    if (e == 0)
        return 8;
    FP(st, 24) = in;
    FP(st, 28) = out;
    FP(st, 4) = e;
    F16(st, 0) = 0x41;
    if (F16(in, 16) & 1) {
        F16(e, 4) = F32(SHARED, 0x3ec);
        func_02f98984(SHARED + 0x188, e - 16);
        if ((F16(SHARED, 0x532) & ~F16(SHARED, 0x536)) == 0)
            func_02f9cd40(2);
    } else {
        func_02f9dc4c(in + 16);
        func_02f9de60(e);
    }
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02f93340
struct Data02F93340 { u8 f0; u8 pad1; u16 f2; u8 f4; u8 pad5; u8 mac[6]; u8 key[8]; u8 pad20[8]; u8 name[32]; };
struct Req02F93340 { void* data; u16 len; u16 pad; u32 f8; };
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* p);
extern void func_02f90a38(int v);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_02fad430(u32 ctx, struct Req02F93340* req);
void ARM7i_02F93340(u8* arg)
{
    struct Req02F93340 req;
    struct Data02F93340 data;
    u8* g = data_02fced30;
    u8* st = FPTR(data_02fd0d30, 0x2d4);
    struct Req02F93340* pr = &req;
    u32 ctx = F32(st, 40);
    u16 status = 0;
    u16* msg;
    if (F16(st, 36) != 4) {
        func_037c5794(g + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 15;
            msg[1] = 3;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
        return;
    }
    func_037c75d4(pr, 0, sizeof(req));
    func_037c75d4(&data, 0, sizeof(data));
    pr->data = &data;
    pr->len = sizeof(data);
    data.f0 = arg[2];
    data.f2 = arg[9];
    data.f4 = arg[10];
    func_037c7668(arg + 3, data.mac, 6);
    func_037c7668(arg + 43, data.key, 8);
    func_037c7668(arg + 11, data.name, arg[10]);
    if (func_02fad430(ctx, pr) != 0)
        status = 9;
    func_037c5794(g + 0x2298);
    func_02f90a38(15);
    msg = func_02f90940();
    if (msg != 0) {
        msg[0] = 15;
        msg[1] = status;
        func_02f909a4(msg);
    }
    func_037c57e8(g + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02fc8b18
struct Ent02FC8B18 { u32 id:25; u32 slot:4; u32 b29:1; u32 b30:1; u32 b31:1; };
extern char data_02fcc354[];
extern char* func_037c7c20(const char* s, const char* sub);
extern void* func_02fc7764(void* name, u32* out, int mode, void* owner);
extern struct Ent02FC8B18* ARM7i_02FC6948(void);
extern void func_02fc6d10(u32 h, int flag);
extern int ARM7i_02FBF248(void* a, void* b, void* c, int d);
extern int func_02fbe40c(void);
extern int func_02fc70a0(int a, u32 h, int c, void* d);
extern void func_02fc69c4(void* e);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC8B18(u8* obj)
{
    u32 h;
    int flag = func_037c7c20((char*)obj + 20, data_02fcc354) != 0;
    void* f;
    struct Ent02FC8B18* e;
    int r;
    f = func_02fc7764(obj + 36, &h, 4, obj);
    if (f == 0)
        return;
    e = ARM7i_02FC6948();
    if (e == 0) {
        F32(obj, 4) = 6;
        return;
    }
    e->b31 = flag;
    func_02fc6d10(h, 0);
    r = ARM7i_02FBF248((u8*)e + 4, (u8*)e + 0x64c, f, e->b31 == 0);
    if (r == 0 && func_02fbe40c() == 0) {
        e->slot = h;
        e->b30 = 0;
        F32(obj, 16) = e->id + 1;
        F32(obj, 4) = 0;
    } else if (func_02fc70a0(r, h, 6, obj + 4) != 0) {
        e->slot = h;
        e->b30 = 1;
        F32(obj, 16) = e->id + 1;
    } else {
        func_02fc69c4(e);
    }
    func_02fc6d98(h);
}
#endif

#if ARM7I_FUNCTION == 0x03041de4
typedef void (*Cb03041DE4)(u8* obj, void* buf);
struct G03041DE4 { u8 pad0[24]; u32 drops; u8 pad1c[0x50 - 0x1c]; Cb03041DE4 rx; };
extern struct G03041DE4 data_0304409c;
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_03041614(void* buf, u32 n);
extern void func_03041648(void* buf, u32 n);
extern void func_03041668(void* buf);
extern void func_030420d4(void* dev, void* buf);
extern void func_0304279c(void* dev, void* buf, int a, int b);
extern void ARM7i_03041DD0(void* dev, void* buf);
void ARM7i_03041DE4(u8* obj, u8* pkt)
{
    void* buf;
    u32 flag;
    u32 idx;
    idx = F32(pkt, 28);
    buf = FP(pkt, 8);
    flag = F32(pkt, 32);
    func_037c5794(obj + 68);
    ((u32*)(obj + 112))[idx]--;
    if (flag == 0) {
        func_03041614(buf, F32(pkt, 24) + 6);
        func_03041648(buf, 6);
    }
    func_037c57e8(obj + 68);
    if (flag != 0) {
        func_03041668(buf);
        return;
    }
    if (F32(obj, 44) == 1) {
        if (idx == F32(obj, 0x50c)) {
            func_030420d4(FP(obj, 0), buf);
            return;
        }
        if (F32(pkt, 24) < 24 || F32(pkt, 24) > 1664) {
            func_03041668(buf);
            return;
        }
        if (F32(obj, 0x448) != 0)
            func_0304279c(FP(obj, 0), buf, 1, 255);
        ARM7i_03041DD0(FP(obj, 0), buf);
        if (data_0304409c.rx != 0 && F32(obj, 0x440) == 0) {
            data_0304409c.rx(obj, buf);
            return;
        }
        func_03041668(buf);
        return;
    }
    if (data_0304409c.rx != 0 && F32(obj, 0x440) == 0)
        data_0304409c.rx(obj, buf);
    else
        func_03041668(buf);
    data_0304409c.drops++;
}
#endif

#if ARM7I_FUNCTION == 0x02fa1e0c
struct Loc02FA1E0C { const char* name; u32 f4; u32 f8; void* arg; const char* name2; u32 f20; };
extern u8 data_02fd40c8;
extern u8* data_02fcbba0;
extern char data_02fcbba4[];
extern char data_02fcbbac[];
extern char data_02fcbbbc[];
extern char data_02fcbbc4[];
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_02fa2288(void* dst, int v, u32 n);
extern int func_037c5540(void* q, int msg, int flags);
int ARM7i_02FA1E0C(u8* cfg, u16* data)
{
    struct Loc02FA1E0C loc;
    int ret;
    if (data_02fd40c8 == 0)
        return 1;
    func_037c7668(cfg, data_02fcbba0 + 4, 124);
    func_037c75d4(data_02fcbba0 + 0x1880, 0, 512);
    func_037c7668(data, data_02fcbba0 + 0x1880, data[0]);
    F16(data_02fcbba0, 0x1a80) = 1;
    func_02fa2288(&loc, 0, sizeof(loc));
    loc.name = data_02fcbba4;
    loc.name2 = data_02fcbba4;
    loc.arg = cfg;
    func_037c7668(data_02fcbbac, data_02fcbba0 + 0x20a0, 14);
    func_037c7668(data_02fcbbbc, data_02fcbba0 + 0x20ae, 7);
    func_037c7668(data_02fcbbbc, data_02fcbba0 + 0x20b5, 7);
    func_037c7668(data_02fcbbc4, data_02fcbba0 + 0x20bc, 7);
    func_037c7668(cfg, data_02fcbba0 + 0x20c3, 124);
    ret = 0;
    if (func_037c5540(data_02fcbba0 + 0x1234, 9, 0) == 0)
        ret = 1;
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fa25d8
struct Base02FA25D8 { u8 pad0[0x1872]; u16 pending; u8 pad1874[0x2074 - 0x1874]; void* bss; u8 pad2078[0x209c - 0x2078]; u32 state; };
struct Info02FA25D8 { u32 f0; u32 f4; u32 f8; u32 f12; u8* ie; u32 ieLen; u8 pad[80]; };
extern struct Base02FA25D8* data_02fcbba0;
extern u8 data_02fcaecc[];
extern u8 data_02fcaec8[];
extern void func_037c75d4(void* dst, int v, u32 n);
extern u8* ARM7i_02F92144(void* p, int id);
extern u8* ARM7i_02F92190(void* p, int id, const u8* oui);
extern void func_02fa9100(void* h, int ev, void* info);
void ARM7i_02FA25D8(void* unused, void* h, u8* req)
{
    struct Info02FA25D8 info;
    switch (data_02fcbba0->state) {
    case 10:
        break;
    case 11:
        func_02fa9100(h, 3, 0);
        break;
    case 12:
        func_037c75d4(&info, 0, sizeof(info));
        info.f0 = 0;
        info.f4 = 0;
        info.f8 = 0;
        info.f12 = 0;
        if (req[10] == 2)
            info.ie = ARM7i_02F92144(data_02fcbba0->bss, 48);
        else
            info.ie = ARM7i_02F92190(data_02fcbba0->bss, 221, data_02fcaecc);
        if (info.ie == 0)
            info.ie = ARM7i_02F92190(data_02fcbba0->bss, 221, data_02fcaec8);
        if (info.ie != 0)
            info.ieLen = info.ie[1] + 2;
        else
            info.ieLen = 0;
        func_02fa9100(h, 4, &info);
        func_02fa9100(h, 0, 0);
        break;
    case 13:
    case 14:
        func_02fa9100(h, 1, 0);
        break;
    case 15:
        info.f0 = data_02fcbba0->pending != 0 ? 1 : 0;
        data_02fcbba0->pending = 0;
        func_02fa9100(h, 2, &info);
        break;
    }
    data_02fcbba0->state = 10;
}
#endif

#if ARM7I_FUNCTION == 0x02fb76b0
extern void ARM7i_CopyTwoBytesB(u8* dst, const u8* src);
u8* ARM7i_02FB76B0(u8* src, u8* e, int n, u8 csum, u8 seq)
{
    int k;
    int end = 0;
    u8* p;
    while (n != 0 && end == 0) {
        p = e + 1;
        for (k = 0; k < 10; k += 2, p += 2) {
            if (end) {
                p[0] = p[1] = 0xff;
            } else {
                ARM7i_CopyTwoBytesB(p, src);
                src += 2;
                if (p[0] == 0 && p[1] == 0)
                    end = 1;
            }
        }
        p = e + 14;
        for (k = 0; k < 12; k += 2, p += 2) {
            if (end) {
                p[0] = p[1] = 0xff;
            } else {
                ARM7i_CopyTwoBytesB(p, src);
                src += 2;
                if (p[0] == 0 && p[1] == 0)
                    end = 1;
            }
        }
        p = e + 28;
        for (k = 0; k < 4; k += 2, p += 2) {
            if (end) {
                p[0] = p[1] = 0xff;
            } else {
                ARM7i_CopyTwoBytesB(p, src);
                src += 2;
                if (p[0] == 0 && p[1] == 0)
                    end = 1;
            }
        }
        if (src[0] == 0 && src[1] == 0)
            end = 1;
        n--;
        if (end)
            seq |= 0x40;
        e[0] = seq;
        e[11] = 15;
        e[12] = 0;
        e[13] = csum;
        *(u16*)(e + 26) = 0;
        e -= 32;
        seq++;
    }
    return src;
}
#endif

#if ARM7I_FUNCTION == 0x02f9f230
extern int func_02f9736c(void* a, void* b);
extern void ARM7i_02F98D24(u16 v);
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 state);
extern void func_037c0ed8(void* q, void* e);
int ARM7i_02F9F230(u8* frame)
{
    u8* st = SHARED + 0x344;
    u8* hw = SHARED + 0x4dc;
    u8* e;
    u16 b;
    u16 bits;
    u32 n;
    u32 s;
    if (F16(st, 8) != 64)
        return 1;
    if (func_02f9736c(frame + 30, st + 100) == 0 || func_02f9736c(frame + 36, st + 130) == 0)
        return 1;
    if ((F16(frame, 46) & (u16)(1 << F16(st, 106))) == 0)
        F16(hw, 6) = 0;
    else
        F16(hw, 6) = 0x2000;
    b = REG16(0x04808098);
    if ((b & 0x8000) && *(vu16*)(0x04804000 + (u16)(b << 1) + 4) != 0)
        F16(hw, 6) |= 0x4000;
    ARM7i_02F98D24(F16(st, 136));
    e = frame - 16;
    F16(frame, 6) = F16(frame, 16) - 28;
    F16(e, 12) = 0x182;
    F16(e, 14) = (F16(frame, 6) + 49u) >> 1;
    n = 0;
    for (bits = F16(e, 62); bits != 0; bits >>= 1)
        if (bits & 1)
            n++;
    s = func_037c43d4(0x1000000);
    F16(e, 24) = F16(hw, 8) | F16(hw, 6) | ((REG16(0x04808098) & 0x8000) >> 4) | ((REG16(0x04808094) & 0x8000) >> 3);
    F16(hw, 8) = 0;
    func_037c4364(s);
    F16(e, 26) = F16(e, 28) + (n * (F16(e, 60) + 10) + 252) / 16;
    func_037c0ed8(SHARED + 0x188, e);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fad430
struct Data02FAD430 { u8 type; u8 pad1; u16 index; u8 keyLen; u8 pad5; u8 mac[6]; u8 rsc[16]; u8 key[32]; };
struct Req02FAD430 { struct Data02FAD430* data; u16 len; };
struct Key02FAD430 { u8 f0; u8 len; u8 key[64]; };
struct Dev02FAD430 {
    void* hw;
    u8 pad4[64];
    u8 lock[115];
    u8 type;
    u8 keyLen;
    u8 type2;
    u8 keyLen2;
    u8 index;
    struct Key02FAD430 keys[4];
    u8 pad1c4[960 - 452];
    u32 enabled;
};
struct G0304410C { struct Data02FAD430 slot[2]; u32 type; u32 ok; };
extern struct G0304410C data_0304410c;
extern u8 data_03043e88[];
extern int func_037c7798(const void* a, const void* b, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_02fae6ec(void* hw, u8 index, int type, u8 bcast, u8 keyLen, u8* rsc, u8* key, int a, int b);
extern int ARM7i_02FAE7D0(void* hw, u8* key);
int ARM7i_02FAD430(struct Dev02FAD430* dev, struct Req02FAD430* req)
{
    struct Data02FAD430* data = req->data;
    int bcast;
    int type = 1;
    int r;
    u8 idx;
    if (dev->enabled == 0)
        return -1;
    bcast = 0;
    data_0304410c.ok = 0;
    if (func_037c7798(data->mac, data_03043e88, 6) == 0) {
        bcast = 1;
        func_037c7668(data, &data_0304410c.slot[1], sizeof(*data));
    } else {
        func_037c7668(data, &data_0304410c.slot[0], sizeof(*data));
    }
    switch (data->type) {
    case 0:
        type = 2;
        break;
    case 1:
        type = 3;
        break;
    case 3:
        type = 4;
        break;
    }
    data_0304410c.type = type;
    if (data->type != 6) {
        func_037c5794(dev->lock);
        dev->type = type;
        dev->keyLen = data->keyLen;
        dev->type2 = type;
        dev->keyLen2 = data->keyLen;
        dev->index = data->index;
        idx = data->index;
        func_037c75d4(dev->keys[idx].key, 0, 64);
        if (type != 1)
            func_037c7668(data->key, dev->keys[idx].key, data->keyLen);
        dev->keys[idx].len = data->keyLen;
        r = func_02fae6ec(dev->hw, data->index, type, bcast, data->keyLen, data->rsc, data->key, 3, 3);
        func_037c57e8(dev->lock);
        if (r != 0)
            r = -1;
    } else {
        r = ARM7i_02FAE7D0(dev->hw, data->key);
    }
    if (r == 0)
        data_0304410c.ok = 1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9f3c0
extern int func_02f9736c(void* a, void* b);
extern u32 func_02f9879c(void* addr);
extern u32 func_02f98e78(u32 idx);
extern int func_02f9eda8(void* addr, int v);
extern u16* func_02f9ec70(void* a, u16 b, int c);
extern void func_02f9de60(void* p);
extern void func_02f98bdc(u16 idx, int v);
extern void ARM7i_02F98D24(int i);
extern int func_02f98f64(int idx);
extern void func_02f97be0(u8* p, u8 v);
extern void func_037c7460(void* a, void* b, u32 n);
struct Fc02F9F3C0 { u16 lo:12; u16 b12:1; u16 hi:3; };
void ARM7i_02F9F3C0(u8* frame)
{
    u8* w = SHARED;
    u8* bcn;
    u8* st = w + 0x42c;
    u32 idx;
    u16 mask;
    bcn = FPTR(st, 144);
    u16 bit;
    u8* p;
    u16* m;
    if (F16(st, 60) == 0)
        return;
    if (func_02f9736c(frame + 24, w + 0x3a8) == 0)
        return;
    if (F16(frame, 16) - 24 > F16(bcn, 22) - 8)
        return;
    idx = func_02f9879c(frame + 30);
    if (idx == 255 || (idx != 0 && func_02f98e78(idx) != 64)) {
        if (func_02f9eda8(frame + 30, 192) != 0)
            return;
        m = func_02f9ec70(frame + 30, 7, 0);
        if (m == 0)
            return;
        m[0] = 2;
        func_02f9de60(m);
        return;
    }
    if (idx == 0)
        return;
    func_02f98bdc(idx, ((struct Fc02F9F3C0*)(frame + 20))->b12);
    ARM7i_02F98D24(idx);
    mask = 1 << func_02f98f64(idx);
    if (mask & F16(st, 154))
        return;
    if (!(mask & F16(st, 152)))
        return;
    F16(st, 154) |= mask;
    F16(bcn, 16) &= ~mask;
    p = bcn + 26;
    for (bit = mask >> 1; bit != 1; bit >>= 1)
        if (bit & F16(st, 152))
            p += F16(bcn, 22);
    *(u16*)p = F16(frame, 16) - 24;
    func_02f97be0(p + 3, F16(frame, 18));
    func_02f97be0(p + 2, F16(frame, 14));
    if (*(u16*)p != 0)
        func_037c7460(frame + 44, p + 8, *(u16*)p + 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f958c4
struct Cfg02F958C4 { u8* work; u32 stack; u32 stackSize; u32 prio; u32 f16; u32 f20; u32 f24; u32 f28; u8 f32[12]; u32 f44; u32 f48; };
extern void func_037c74fc(u32 v, void* dst, u32 n);
extern u32 func_037c4858(void);
extern void ARM7i_02F95B38(void* p);
extern void func_02fa1c3c(void);
extern void func_02fa1b90(int a, int b, void* p);
extern void func_02f95ca8(u32 a, u32 b);
extern void func_02f95a90(void);
extern void func_02f9955c(void);
extern void func_02f9aee0(void);
extern void func_02f992ec(void);
extern void ARM7i_02F97828(void);
extern int func_02fa1ab4(u32* out);
extern void ARM7i_02F97598(void);
extern void func_02f980d4(void);
extern void ARM7i_02F96C84(void);
extern void func_02f9760c(void);
extern void func_02f976ac(void);
extern void ARM7i_02F98264(void);
extern void func_02f983ec(void);
extern void ARM7i_InitRf_02F97644(void);
extern void ARM7i_Init_02F966D8(void);
extern void func_02f96c0c(void);
extern void func_037c0674(void* arg);
extern void func_037c4d20(void* thread, void (*fn)(void*), void* arg, u32 stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
extern void ARM7i_02F98750(void);
u16 ARM7i_02F958C4(struct Cfg02F958C4* cfg)
{
    u32 tmp;
    SHARED = cfg->work;
    func_037c74fc(0, SHARED, 0x698);
    F32(SHARED, 0x314) = func_037c4858();
    F32(SHARED, 0x30c) = cfg->f24;
    F32(SHARED, 0x310) = cfg->f28 >> 1;
    if (F32(SHARED, 0x310) == 0)
        F32(SHARED, 0x310) = -1;
    ARM7i_02F95B38(cfg->f32);
    func_02fa1c3c();
    REG16(0x04000304) |= 2;
    REG16(0x04000206) = 0x30;
    F32(SHARED, 0x690) = 3;
    func_02fa1b90(60, 2, SHARED + 0x696);
    func_02fa1b90(62, 2, SHARED + 0x694);
    F32(SHARED, 0x308) = cfg->f16;
    F32(SHARED, 0x304) = cfg->f20;
    func_02f95ca8(cfg->f44, cfg->f48 / 28);
    func_02f95a90();
    func_02f9955c();
    func_02f9aee0();
    func_02f992ec();
    ARM7i_02F97828();
    if (func_02fa1ab4(&tmp) != 0) {
        F16(SHARED, 0x33e) |= 0x80;
    } else {
        ARM7i_02F97598();
        func_02f980d4();
        ARM7i_02F96C84();
        func_02f9760c();
        func_02f976ac();
        ARM7i_02F98264();
        func_02f983ec();
        ARM7i_InitRf_02F97644();
        ARM7i_Init_02F966D8();
        func_02f96c0c();
    }
    func_037c4d20(SHARED + 24, func_037c0674, 0, cfg->stack, cfg->stackSize, cfg->prio);
    func_037c5030(SHARED + 24);
    ARM7i_02F98750();
    return F16(SHARED, 0x33e);
}
#endif

#if ARM7I_FUNCTION == 0x02fc9db8
struct Ent02FC9DB8 { u8 used; u8 kind:3; u8 type:2; u8 mode:2; u8 b7:1; u8 pad2[2]; char name[16]; char path[64]; };
struct Hdr02FC9DB8 { u8 pad[0x238]; u32 idLo; u32 idHi; };
extern int func_02fbc688(void);
extern int func_02fc1280(void* a, void* b);
extern void ARM7i_SeedSeq_02FC6700(void);
extern void ARM7i_02FCA0CC(void);
extern void ARM7i_02FCA4F8(void* p);
extern void ARM7i_02FC9D80(void);
extern void ARM7i_02FC9DA4(void);
extern int ARM7i_SetIfFree1_02FC0908(void (*fn)(void));
extern void ARM7i_02FC0928(void (*fn)(void));
extern struct Ent02FC9DB8* func_02fc6b74(void);
extern u32 func_037c7c80(const char* s);
extern void func_037c7b78(char* dst, const char* src);
extern void ARM7i_02FCA57C(char* name, int kind, u32 v);
extern void func_02fc6a40(void* dst, void* src, u32 n);
extern u32 ARM7i_02FCA630(char* path, const char* s);
extern u8* func_02fc67cc(void);
extern int func_02fb2038(u32 fd, u32* st);
extern int func_037c7ca0(const char* a, const char* b);
extern char data_02fcc404[];
extern char data_02fcc3dc[];
extern char data_02fcc3e4[];
extern void ARM7i_02FCA5E8(u32 v);
extern void ARM7i_02FCA30C(void* p);
int ARM7i_02FC9DB8(void* a, void* b, void* c)
{
    char path[130];
    char buf[18];
    u32 st[12];
    struct Hdr02FC9DB8* hdr;
    int ret = 0;
    struct Ent02FC9DB8* e;
    u32 len;
    u32 h;
    u32 size;
    int ok;
    if (func_02fbc688() != 0 && func_02fc1280(a, b) == 0)
        ret = 1;
    ARM7i_SeedSeq_02FC6700();
    ARM7i_02FCA0CC();
    ARM7i_02FCA4F8(c);
    if (ARM7i_SetIfFree1_02FC0908(ARM7i_02FC9D80) == 0)
        ARM7i_02FC0928(ARM7i_02FC9DA4);
    e = func_02fc6b74();
    hdr = (struct Hdr02FC9DB8*)0x02ffe000;
    for (; e->used != 0; e++) {
        len = func_037c7c80(e->name);
        func_037c7b78(buf, e->name);
        buf[len] = ':';
        buf[len + 1] = 0;
        if (e->type == 0) {
            if (e->kind == 0)
                ARM7i_02FCA57C(buf, 1, e->mode);
            else if (e->kind == 1)
                ARM7i_02FCA57C(buf, 0, e->mode);
        } else if (e->type == 1) {
            func_02fc6a40(path, e->path, 65);
            h = ARM7i_02FCA630(path, data_02fcc404);
            if (h != 0) {
                ok = 0;
                if (func_02fb2038(F32(func_02fc67cc(), 4), st) == 0) {
                    size = st[5];
                    if (func_037c7ca0(e->name, data_02fcc3dc) == 0) {
                        if (size == hdr->idLo)
                            ok = 1;
                    } else if (func_037c7ca0(e->name, data_02fcc3e4) == 0) {
                        if (size == hdr->idHi)
                            ok = 1;
                    } else if (size != 0) {
                        ok = 1;
                    }
                }
                if (ok)
                    ARM7i_02FCA57C(buf, 2, h);
                else
                    ARM7i_02FCA5E8(h);
            }
        }
    }
    ARM7i_02FCA30C(0);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02f88000
struct Wm02F88000 {
    u8 q0[0x20]; u32 q0buf[2];
    u8 q1[0x20]; u32 q1buf[4];
    u8 q2[0x20]; u32 q2buf[4];
    u8 q3[0x20]; u32 q3buf[32];
    u8 stack2[0x1000];
    u8 stack1[0x400];
    u8 mutex[0x18];
    u32 f1540; u32 f1544; u32 f1548; u32 f154c; u32 f1550;
    u8 flags[32];
    u32 f1574;
    u32 f1578; u32 f157c; u32 f1580; u32 f1584; u32 f1588; u32 f158c;
    u32 f1590;
};
struct Cfg02F88000 { u8 pad0[12]; u32 f12; void* q0; void* q1; u32 state; u8 pad1c[8]; u32 f36; u32 f40; };
struct Pri02F88000 { u32 f0; u32 f4; u32 f8; u32 f12; u32 f16; u32 f20; u32 f24; };
extern struct Wm02F88000 data_02fcd79c;
extern u8 data_037e5340[];
extern u8 data_037e529c[];
extern void func_037c5518(void* q, void* buf, int n);
extern void func_037c5770(void* m);
extern void func_02f888c4(void* arg);
extern void ARM7i_EventLoop_02F89C84(void* arg);
extern void ARM7i_TryPost_02F88284(void);
extern void func_037c4d20(void* thread, void (*fn)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
extern int func_037c697c(void);
extern void func_037c6938(void);
extern void func_037c78c0(void);
extern void func_037c79a8(int id, void (*fn)(void));
extern int func_037c8898(void);
extern void func_037c886c(int v);
extern void func_02f881fc(int v);
extern u16 ARM7i_02F958C4(struct Cfg02F88000* cfg);
void ARM7i_02F88000(struct Cfg02F88000* cfg, struct Pri02F88000* pri)
{
    int i;
    data_02fcd79c.f1540 = pri->f0;
    data_02fcd79c.f1544 = cfg->f36;
    data_02fcd79c.f1548 = cfg->f40;
    data_02fcd79c.f154c = 0;
    data_02fcd79c.f1550 = 0;
    data_02fcd79c.f1590 = 0;
    func_037c5518(data_02fcd79c.q0, data_02fcd79c.q0buf, 2);
    func_037c5518(data_02fcd79c.q1, data_02fcd79c.q1buf, 4);
    func_037c5518(data_02fcd79c.q2, data_02fcd79c.q2buf, 4);
    func_037c5518(data_02fcd79c.q3, data_02fcd79c.q3buf, 32);
    cfg->q1 = data_02fcd79c.q1;
    cfg->q0 = data_02fcd79c.q0;
    data_02fcd79c.f1578 = pri->f8;
    data_02fcd79c.f157c = pri->f24;
    data_02fcd79c.f1580 = pri->f16;
    data_02fcd79c.f1584 = pri->f4;
    data_02fcd79c.f1588 = pri->f20;
    data_02fcd79c.f158c = pri->f12;
    func_037c5770(data_02fcd79c.mutex);
    func_037c4d20(data_037e5340, func_02f888c4, 0, data_02fcd79c.stack1 + sizeof(data_02fcd79c.stack1), sizeof(data_02fcd79c.stack1), pri->f4);
    func_037c5030(data_037e5340);
    func_037c4d20(data_037e529c, ARM7i_EventLoop_02F89C84, 0, data_02fcd79c.stack2 + sizeof(data_02fcd79c.stack2), sizeof(data_02fcd79c.stack2), pri->f12);
    func_037c5030(data_037e529c);
    for (i = 0; i < 32; i++)
        data_02fcd79c.flags[i] = 0;
    data_02fcd79c.f1574 = 0;
    if (func_037c697c() == 0)
        func_037c6938();
    func_037c78c0();
    func_037c79a8(10, ARM7i_TryPost_02F88284);
    cfg->state = 2;
    cfg->f12 = pri->f20;
    if (func_037c8898() == 0) {
        func_037c886c(1);
        func_02f881fc(0xa410);
    }
    ARM7i_02F958C4(cfg);
    func_037c886c(0);
    func_02f881fc(0xa410);
}
#endif

#if ARM7I_FUNCTION == 0x02f90638
struct W02F90638 {
    u32 f0, f4, f8, f12;
    u8 thread1[0xa4];
    u8 stack1[0x1000];
    u8 thread2[0xa4];
    u8 stack2[0x1000];
    u8 qA[0x20]; u32 qAbuf[32];
    u8 qB[0x20]; u32 qBbuf[32];
    u8 mutex1[0x18];
    u8 mutex2[0x18];
    u32 f22c8; u32 f22cc; u32 f22d0; void* f22d4;
    u8 pad22d8[0x24d4 - 0x22d8];
    u8 qC[0x20]; u32 qCbuf[16];
    u8 pad2534[0x25f4 - 0x2534];
    u8 bufs[16][256];
    u8 qD[0x20]; u32 qDbuf[32];
    u8 pad3694[0x3714 - 0x3694];
    u8 small[32][16];
    u8 pad3914[4];
    struct { u8 q[0x20]; u32 buf[1]; u8 rest[0x120 - 0x24]; } ent[3];
};
struct Cfg02F90638 { u32 f0; u32 prio1; u32 prio2; u32 f12; u32 f16; u32 f20; u32 f24; u32 f28; u32 f32; };
extern struct W02F90638 data_02fced30;
extern void func_037c5518(void* q, void* buf, int n);
extern int func_037c5540(void* q, void* msg, int flags);
extern void func_037c5770(void* m);
extern void ARM7i_RequestThread_02F90ACC(void* arg);
extern void func_02f90d0c(void* arg);
extern void func_037c4d20(void* thread, void (*fn)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
extern void ARM7i_02FA1D14(u32* p);
extern void func_037c78c0(void);
extern void func_037c79a8(int id, void (*fn)(void));
extern void ARM7i_02F90844(void);
void ARM7i_02F90638(struct Cfg02F90638* cfg)
{
    u32 tmp[3];
    int i;
    struct W02F90638* w = &data_02fced30;
    data_02fced30.f22c8 = cfg->f0;
    data_02fced30.f22d0 = 0;
    data_02fced30.f22d4 = 0;
    func_037c5518(data_02fced30.qA, data_02fced30.qAbuf, 32);
    func_037c5518(data_02fced30.qB, data_02fced30.qBbuf, 32);
    for (i = 0; i < 3; i++)
        func_037c5518(w->ent[i].q, w->ent[i].buf, 1);
    func_037c5770(w->mutex1);
    func_037c5770(w->mutex2);
    func_037c5518(w->qC, w->qCbuf, 16);
    func_037c5518(w->qD, w->qDbuf, 32);
    for (i = 0; i < 16; i++)
        func_037c5540(w->qC, w->bufs[i], 1);
    for (i = 0; i < 32; i++)
        func_037c5540(w->qD, w->small[i], 1);
    func_037c4d20(w->thread1, ARM7i_RequestThread_02F90ACC, 0, w->stack1 + sizeof(w->stack1), 0x1000, cfg->prio1);
    func_037c5030(w->thread1);
    func_037c4d20(w->thread2, func_02f90d0c, 0, w->stack2 + sizeof(w->stack2), 0x1000, cfg->prio2);
    func_037c5030(w->thread2);
    w->f0 = cfg->f16;
    w->f4 = cfg->f20;
    w->f8 = cfg->f12;
    w->f12 = cfg->prio2;
    tmp[0] = cfg->f24;
    tmp[1] = cfg->f28;
    tmp[2] = cfg->f32;
    ARM7i_02FA1D14(tmp);
    func_037c78c0();
    func_037c79a8(22, ARM7i_02F90844);
}
#endif

#if ARM7I_FUNCTION == 0x02fb22b8
struct Bpb22B8 {
    u8 jump, name[9];
    u16 bytes;
    u8 spc, pad;
    u16 reserved;
    u8 fats, pad11;
    u16 entries, sectors;
    u8 media, pad17;
    u16 fatSize, track, heads, hiddenLow, hiddenHigh, pad22;
    u32 large, fatSize32, info, serial;
    u8 label[12], rest[20];
};
extern u8* data_02fdcd00;
extern void ARM7i_Func_02FBE420(int code);
extern int ARM7i_Set_02FBE3F0(u32 error);
extern int ARM7i_02FBE514(int drive);
extern u8* ARM7i_02FB288C(int drive);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int ARM7i_02FB2558(int drive, u8* volume);
extern int ARM7i_02FB2660(u32 drive, struct Bpb22B8* bpb);
extern int ARM7i_02FB2288(u16 spc);
extern void ARM7i_Copy_02FB5394(u8* dst, u8* src, int n);
extern int ARM7i_02FBA16C(u8* volume, struct Bpb22B8* bpb);
extern int ARM7i_02FBC320(u8* volume);
extern int ARM7i_Check_02FBC354(u8* volume);
extern int ARM7i_Func_02FBC388(u8* volume);

int ARM7I_02FB22B8(int drive)
{
    u8* volume, *p;
    struct Bpb22B8 bpb;
    int status, ok;
    if (!data_02fdcd00) {
        ARM7i_Func_02FBE420(3);
        return 0;
    }
    if (!ARM7i_02FBE514(drive)) {
        ARM7i_Set_02FBE3F0(11);
        return 0;
    }
    volume = ARM7i_02FB288C(drive);
    if (F32(volume, 0))
        return 1;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    p = volume;
    while (p < volume + 0x4a4)
        *p++ = 0;
    F32(volume, 0x34) = (u16)drive;
    func_02fbc828(FP(data_02fdcd00, 0x358));
    F32(volume, 0) = 1;
    status = 0;
    if (F32(volume, 0x4b0) & 2) {
        status = ARM7i_02FB2558(drive, volume);
        if (status) {
            if (status == -2 && !F32(volume, 0x4b4)) {
                ARM7i_Set_02FBE3F0(0);
                F32(volume, 0x8c) = 0;
            } else {
                ARM7i_Func_02FBE420(4);
                F32(volume, 0) = 0;
                return 0;
            }
        }
    }
    if (!ARM7i_02FB2660(drive & 0xffff, &bpb)) {
        ARM7i_Func_02FBE420(5);
        F32(volume, 0) = 0;
        return 0;
    }
    if (bpb.jump != 0xe9 && bpb.jump != 0xeb) {
        if ((F32(volume, 0x4b0) & 2) && status == -2)
            ARM7i_Set_02FBE3F0(61);
        else
            ARM7i_Set_02FBE3F0(60);
        ARM7i_Func_02FBE420(1);
        F32(volume, 0) = 0;
        return 0;
    }
    F16(volume, 0x56) = bpb.bytes;
    volume[0x58] = bpb.spc;
    F16(volume, 0x64) = bpb.entries;
    F32(volume, 0x68) = bpb.sectors;
    volume[0x6c] = bpb.media;
    F16(volume, 0x60) = bpb.reserved;
    F16(volume, 0x74) = bpb.track;
    F16(volume, 0x76) = bpb.heads;
    F32(volume, 0x78) = bpb.hiddenLow;
    F32(volume, 0x78) |= (u32)bpb.hiddenHigh << 16;
    ARM7i_Copy_02FB5394(volume + 16, bpb.label, 11);
    volume[0x1b] = 0;
    F32(volume, 12) = bpb.serial;
    if (!F32(volume, 0x68))
        F32(volume, 0x68) = bpb.large;
    F32(volume, 0x20) = volume[0x58] << 9;
    F32(volume, 0x24) = F32(volume, 0x20) - 1;
    F32(volume, 0x5c) = ARM7i_02FB2288(volume[0x58]);
    ARM7i_02FBA16C(volume, &bpb);
    if (F32(volume, 0x28) == 8)
        ok = ARM7i_02FBC320(volume);
    else if (F32(volume, 0x28) == 4)
        ok = ARM7i_Check_02FBC354(volume);
    else if (F32(volume, 0x28) == 3)
        ok = ARM7i_Func_02FBC388(volume);
    else {
        ARM7i_Set_02FBE3F0(60);
        ok = 0;
    }
    if (!ok) {
        ARM7i_Func_02FBE420(9);
        F32(volume, 0) = 0;
        return 0;
    }
    F32(volume, 0) = 1;
    F32(data_02fdcd00, 0x368)++;
    F32(volume, 8) = F32(data_02fdcd00, 0x368);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7564
struct History7564 { int count, index; u32 sector[3]; };
extern u8* func_030435f0(void* volume, u32 sector);
extern void ARM7i_02FB7540(u8* entry, int count);
extern int func_02fbd68c(u8* block);
extern void func_02fbd368(u8* block);
extern void func_02fbd30c(u8* block);

int ARM7I_02FB7564(void* volume, struct History7564* history)
{
    u8* block;
    int first, second, third;
    if (!history->count)
        return 1;
    block = func_030435f0(volume, history->sector[0]);
    if (!block)
        return 0;
    /* Delete long-name entries backwards from the recorded slot. */
    u8* entry = block + 0x1c;
    entry += history->index * 32;
    first = history->count > history->index + 1 ? history->index + 1 : history->count;
    if (first > 0)
        ARM7i_02FB7540(entry, first);
    if (!func_02fbd68c(block)) {
        func_02fbd368(block);
        return 0;
    }
    func_02fbd30c(block);
    if (history->sector[1]) {
        block = func_030435f0(volume, history->sector[1]);
        if (!block)
            return 0;
        second = history->count - first;
        if (second > 16)
            second = 16;
        if (second > 0)
            ARM7i_02FB7540(block + 0x1c + 15 * 32, second);
        if (!func_02fbd68c(block)) {
            func_02fbd368(block);
            return 0;
        }
        func_02fbd30c(block);
        if (history->sector[2]) {
            block = func_030435f0(volume, history->sector[2]);
            if (!block)
                return 0;
            third = history->count - (second + first);
            if (third > 16)
                third = 16;
            if (third > 0)
                ARM7i_02FB7540(block + 0x1c + 15 * 32, third);
            if (!func_02fbd68c(block)) {
                func_02fbd368(block);
                return 0;
            }
            func_02fbd30c(block);
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8124
struct Hist02FB8124 { u32 count; u8 pad4[16]; u8 csum; u8 pad15[3]; };
struct Dir02FB8124 { void* vol; u32 f4; u32 f8; u32 sector; int idx; u32 f20; u32 f24; u8* buf; };
extern void func_02fb7b04(struct Hist02FB8124* h);
extern struct Dir02FB8124* func_02fb89c0(void* path);
extern void func_02fbd30c(u8* buf);
extern void func_02fb7564(void* vol, struct Hist02FB8124* h);
extern void ARM7i_UpdateHistory(struct Hist02FB8124* h, u32 sector, int idx);
extern u8 ARM7i_Checksum_02FB74FC(u8* e);
extern int func_02fb91f8(struct Dir02FB8124* d);
extern u8* func_030435f0(void* vol, u32 sector);
extern void func_02fb95e0(struct Dir02FB8124* d);
int ARM7i_02FB8124(void* path, int remove)
{
    struct Hist02FB8124 hist;
    struct Dir02FB8124* dir;
    u8* buf;
    u8* e;
    u8 ord;
    int count;
    func_02fb7b04(&hist);
    ord = 0;
    dir = func_02fb89c0(path);
    if (dir == 0)
        return 0;
    count = 0;
    buf = func_030435f0(dir->vol, dir->sector);
    dir->buf = buf;
    while (buf != 0) {
        for (e = buf + 28 + dir->idx * 32; dir->idx < 16; dir->idx++, e += 32) {
            if (e[0] == 0) {
                func_02fbd30c(buf);
                goto done;
            }
            if (e[0] == 0xe5) {
                if (hist.count != 0) {
                    count++;
                    if (remove)
                        func_02fb7564(dir->vol, &hist);
                    func_02fb7b04(&hist);
                    ord = 0;
                }
            } else if (e[11] == 15) {
                if (e[0] & 0x40) {
                    if (hist.count != 0) {
                        count++;
                        if (remove)
                            func_02fb7564(dir->vol, &hist);
                        func_02fb7b04(&hist);
                    }
                    ord = e[0];
                    ARM7i_UpdateHistory(&hist, dir->sector, dir->idx);
                    hist.csum = e[13];
                } else {
                    ARM7i_UpdateHistory(&hist, dir->sector, dir->idx);
                    if (hist.count - 1 != 0 && (e[0] & 63) == (ord & 63) - 1 && e[13] == hist.csum) {
                        ord = e[0];
                    } else {
                        count++;
                        if (remove)
                            func_02fb7564(dir->vol, &hist);
                        func_02fb7b04(&hist);
                        ord = 0;
                    }
                }
            } else if (hist.count != 0) {
                if (ARM7i_Checksum_02FB74FC(e) != hist.csum || (ord & 63) != 1) {
                    count++;
                    if (remove)
                        func_02fb7564(dir->vol, &hist);
                }
                func_02fb7b04(&hist);
                ord = 0;
            }
        }
        func_02fbd30c(buf);
        if (func_02fb91f8(dir) == 0)
            break;
        dir->idx = 0;
        buf = func_030435f0(dir->vol, dir->sector);
        dir->buf = buf;
    }
done:
    func_02fb95e0(dir);
    return count;
}
#endif

#if ARM7I_FUNCTION == 0x02f94d38
struct Bss02F94D38 { u16 len; s16 rssi; u8 mac[6]; u16 ssidLen; u8 ssid[32]; u16 f44; u16 f46; u16 f48; u16 f50; u16 f52; u16 ch; u8 pad56[4]; u16 f60; u16 f62; u8 ie[1]; };
struct Scan02F94D38 { u16 count; u16 size; u8* buf; u8 pad8[4]; u8 f12; u8 f13; };
extern u8 data_02fced30[];
extern struct Scan02F94D38 data_02fd10b0;
extern struct Bss02F94D38 data_02fd2ad4;
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_02f90a8c(int v);
extern u32 ARM7i_02F9538C(u16 v);
extern struct Bss02F94D38* ARM7i_02F956D8(u8* mac, u8* buf, u16 size);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int ARM7i_02F953F0(u8* ie, u32 len, u16* outLen, u8* out);
extern u16 func_02f954fc(u8* dst, u8* src, u16 len);
extern void ARM7i_02F9556C(u16* a, u16* b, u8* ie, u16 len);
extern u16 ARM7i_02F9546C(u8* ie, u16 len);
int ARM7i_02F94D38(u8* frame, u32 len)
{
    u8* g = data_02fced30;
    struct Bss02F94D38* e;
    struct Scan02F94D38* s = &data_02fd10b0;
    struct Bss02F94D38* tmp;
    u16 ieLen;
    if (len < 16)
        return 0;
    func_037c5794(g + 0x22b0);
    if (func_02f90a8c(7) == 0) {
        func_037c57e8(g + 0x22b0);
        return 0;
    }
    func_037c57e8(g + 0x22b0);
    if (ARM7i_02F9538C(F16(frame, 0)) > 14 || ARM7i_02F9538C(F16(frame, 0)) == 0) {
        return 0;
    } else {
        if (s->f12 == 1 && s->f13 == 0 && frame[2] != 2)
            return 0;
        e = ARM7i_02F956D8(frame + 6, s->buf, s->size);
        if (e == 0)
            return 0;
        if (e->len != 0) {
            e->ch = ARM7i_02F9538C(F16(frame, 0));
            e->rssi = (s8)frame[3];
        } else {
            tmp = &data_02fd2ad4;
            if (len - 16 > 1600)
                return 0;
            func_037c75d4(tmp, 0, 0x680);
            tmp->ch = ARM7i_02F9538C(F16(frame, 0));
            tmp->rssi = (s8)frame[3];
            func_037c7668(frame + 6, tmp->mac, 6);
            if (ARM7i_02F953F0(frame + 16, len - 16, &tmp->ssidLen, tmp->ssid) == 0) {
                tmp->ssidLen = 0;
                func_037c75d4(tmp->ssid, 0, 32);
            }
            ieLen = func_02f954fc(tmp->ie, frame + 16, len - 16);
            tmp->f50 = F16(frame, 24);
            tmp->f44 = F16(frame, 26);
            ARM7i_02F9556C(&tmp->f46, &tmp->f48, frame + 16, len - 16);
            tmp->f60 = 0;
            tmp->f62 = ARM7i_02F9546C(frame + 16, len - 16);
            tmp->len = ieLen + 64;
            tmp->len = (tmp->len + 3) & ~3;
            if ((u8*)e + tmp->len > s->buf + s->size)
                return 0;
            func_037c7668(tmp, e, tmp->len);
            s->count++;
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1b70
struct Cfg02FB1B70 { u32 clock; u16 flags; u16 pad; u32 f8; };
struct Fn02FB1B70 { u8 en; u8 pad[3]; u32 one; u32 f8; u32 f12; };
struct Ent02FB1B70 { u32 f0; void* h; u32 f8; };
struct Dev02FB1B70;
typedef void* (*Open02FB1B70)(struct Dev02FB1B70* d);
struct Dev02FB1B70 { u8 pad0[24]; Open02FB1B70 open; u8 pad1c[24]; u8* info; };
typedef void (*Cb02FB1B70)(void* p);
extern u32 data_03044108;
extern int data_03044104;
struct Ctx02FB1B70 { struct Dev02FB1B70* dev; };
extern struct Ctx02FB1B70 data_03046e80;
extern struct Ent02FB1B70 data_03046f68[32];
extern u8 data_03046d90[];
extern void func_037c75d4(void* dst, int v, u32 n);
extern int func_037d95c4(struct Dev02FB1B70* d, int fn, int reg, u8* v, int a, int b);
extern int func_037d97ec(struct Dev02FB1B70* d, u32 cmd, void* arg, u32 size);
extern int func_037d9814(struct Dev02FB1B70* d, int v);
extern int func_037d986c(struct Dev02FB1B70* d, u16* out);
extern void ARM7i_02FB1E18(struct Ent02FB1B70* e);
int ARM7i_02FB1B70(void* unused, struct Dev02FB1B70* dev)
{
    struct Cfg02FB1B70 cfg;
    struct Fn02FB1B70 fn;
    u16 w;
    u8 b;
    u32 retry;
    int ok;
    struct Ctx02FB1B70* ctx = &data_03046e80;
    u32 i;
    ctx->dev = dev;
    if (data_03044108 != 0) {
        b = 0;
        if (func_037d95c4(dev, 0, 7, &b, 1, 1) < 0)
            return 0;
    }
    func_037c75d4(&cfg, 0, sizeof(cfg));
    cfg.flags = F16(dev->info, 160);
    if (data_03044108 != 0) {
        cfg.flags &= 0xfff0;
        cfg.flags |= 2;
    }
    cfg.clock = F32(dev->info, 156);
    if (cfg.clock > (u32)(25000000 >> data_03044104))
        cfg.clock = 25000000 >> data_03044104;
    if (func_037d97ec(dev, 0xc01c, &cfg, 12) < 0)
        return 0;
    if (F8(dev->info, 134) & 2) {
        if (func_037d9814(dev, 128) < 0)
            return 0;
    }
    if (func_037d986c(dev, &w) >= 0) {
        if (func_037d97ec(dev, 0x401a, &w, 2) < 0)
            return 0;
    }
    retry = 0;
    ok = 0;
    fn.one = 1;
    fn.en = 1;
    while (retry++ < 20 && ok == 0) {
        if (func_037d97ec(dev, 0x4012, &fn, 16) >= 0)
            ok = 1;
    }
    if (ok == 0)
        return 0;
    func_037c75d4(data_03046f68, 0, sizeof(data_03046f68));
    for (i = 0; i < 32; i++) {
        void* h = dev->open(dev);
        data_03046f68[i].h = h;
        if (h == 0)
            return 0;
        ARM7i_02FB1E18(&data_03046f68[i]);
    }
    ((Cb02FB1B70)FP(data_03046d90, 72))(ctx);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb48c
extern void func_02fbe3f0(int code);
extern u32 ARM7i_02FBB6FC(u8* vol, u32 start, u32 end, u32* err);
extern int func_02fbbf64(u8* vol, u32 cl, u32* out);
extern int func_02fbbbf0(u8* vol, u32 cl, u32 next);
extern int func_02fbbbc4(u8* vol, u32 cl);
u32 ARM7i_02FBB48C(u8* vol, u32* pcl, u32 n, int link)
{
    u32 v;
    u32 err = 0;
    u32 prev = *pcl;
    u32 first;
    u32 found;
    u32 end;
    u32 got;
    if (prev != 0 && (prev < 2 || prev > F32(vol, 56))) {
        func_02fbe3f0(101);
        return 0;
    }
    found = 0;
    if (prev != 0) {
        found = ARM7i_02FBB6FC(vol, prev, F32(vol, 56) + 1, &err);
        if (err != 0)
            return 0;
        end = prev;
    } else {
        end = F32(vol, 56) + 1;
    }
    if (found == 0 && (prev == 0 || prev >= F32(vol, 128))) {
        found = ARM7i_02FBB6FC(vol, F32(vol, 128), end, &err);
        if (err != 0)
            return 0;
        end = F32(vol, 128);
    }
    if (found == 0) {
        if (prev == 0 || prev > F32(vol, 124))
            found = ARM7i_02FBB6FC(vol, F32(vol, 124), end, &err);
        if (err != 0)
            return 0;
    }
    if (found == 0) {
        found = ARM7i_02FBB6FC(vol, 2, F32(vol, 124), &err);
        if (err != 0)
            return 0;
    }
    if (found == 0) {
        found = ARM7i_02FBB6FC(vol, 2, F32(vol, 56), &err);
        if (err != 0)
            return 0;
    }
    if (found == 0) {
        func_02fbe3f0(7);
        return 0;
    }
    v = 0;
    first = found;
    for (got = 1; got < n && found < F32(vol, 56); got++, found++) {
        if (func_02fbbf64(vol, found + 1, &v) == 0)
            return 0;
        if (v != 0)
            break;
        if (func_02fbbbf0(vol, found, found + 1) == 0)
            return 0;
    }
    if (func_02fbbbc4(vol, found) == 0)
        return 0;
    if (found < F32(vol, 56) && found >= F32(vol, 128))
        F32(vol, 128) = found + 1;
    if (link != 0 && prev != 0) {
        if (func_02fbbbf0(vol, prev, first) == 0)
            return 0;
    }
    *pcl = first;
    F32(vol, 132) -= got;
    return got;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb0d8
extern void func_02fb53ec(void* dst, int v, u32 n);
extern int ARM7i_02FBB35C(const u8* name);
extern int func_02fb5344(int c);
extern void ARM7i_UpperByteString(u8* dst, const u8* src);
int ARM7i_02FBB0D8(u8* out, const u8* name, int n)
{
    u8 base[12];
    u8 ext[4];
    int dot;
    int i;
    int k;
    int j;
    int p;
    func_02fb53ec(base, ' ', 8);
    if (n == -1 && ARM7i_02FBB35C(name) == 0)
        return 0;
    while (*name == '.' || *name == ' ')
        name++;
    for (dot = i = 0; name[i] != 0; i++)
        if (name[i] == '.')
            dot = i + 1;
    if (dot > 0 && name[dot] != 0) {
        for (i = dot, k = 0; name[i] != 0 && k < 3; i++) {
            if (name[i] != ' ') {
                if (func_02fb5344(name[i]) != 0)
                    ext[k++] = '_';
                else
                    ext[k++] = name[i];
            }
        }
        ext[k] = 0;
    } else {
        ext[0] = 0;
        dot = 512;
    }
    for (i = 0, k = 0; i < dot && name[i] != 0 && k < 8; i++) {
        if (name[i] != ' ' && name[i] != '.') {
            if (func_02fb5344(name[i]) != 0 || name[i] > 0x7f)
                base[k++] = '_';
            else
                base[k++] = name[i];
        }
    }
    for (; k < 8; k++)
        base[k] = ' ';
    base[8] = 0;
    ARM7i_UpperByteString(base, base);
    ARM7i_UpperByteString(ext, ext);
    if (n != -1) {
        for (p = 7; n > 0 && p > 0; p--) {
            base[p] = (u8)n % 10 + '0';
            n /= 10;
        }
        if (p == 0 && n > 0)
            return 0;
        base[p] = '~';
    }
    for (i = j = 0; i < 8; i++)
        if (base[i] != ' ')
            out[j++] = base[i];
    if (ext[0] != 0) {
        out[j++] = '.';
        k = 0;
        if (ext[0] != 0) {
            for (; ext[k] != 0; k++, j++)
                out[j] = ext[k];
        }
    }
    out[j] = 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x030407e4
struct Hdr030407E4 { u8 idx; u8 f1; u16 len; };
struct Pkt030407E4 { u8 pad0[12]; u8* buf; u8* data; u32 cap; u32 len; u8 pad1c[4]; u32 f32; u8 pad24[4]; void* done; void* doneArg; u32 hdr; };
typedef struct Pkt030407E4* (*Alloc030407E4)(void* ctx, u8 idx, u32 size);
typedef void (*Notify030407E4)(void* ctx, u8 idx);
typedef void (*Rx030407E4)(void* ctx, struct Pkt030407E4* p);
struct Ent030407E4 { u16 used; u8 pad2[10]; u8 queue[64]; void* ctx; u8 pad50[4]; Rx030407E4 rx; Notify030407E4 notify; u8 pad5c[4]; Alloc030407E4 alloc; u8 pad64[12]; };
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern struct Pkt030407E4* func_02faff28(void* q);
extern void ARM7i_030406B0(void);
extern int ARM7i_03040410(void* q, struct Pkt030407E4* p, u32 len);
extern int func_030404bc(u8* obj, struct Pkt030407E4* p, struct Hdr030407E4* next);
extern void func_03040abc(u8* obj, struct Pkt030407E4* p);
extern void ARM7i_02FB0DDC(void* q, int f);
extern void ARM7i_Gap_02FAAD18(u32 size, void (*fn)(void*), void* obj);
extern void ARM7i_02FAFF64(void* arg);
int ARM7i_030407E4(u8* obj, struct Hdr030407E4 hdr, u32* outFlag)
{
    u32 size;
    int result;
    struct Pkt030407E4* p;
    struct Hdr030407E4* h;
    struct Ent030407E4* e;
    int flag;
    result = 0;
    size = 0;
    p = 0;
    e = 0;
    flag = 0;
    if (F32(obj, 0x1134) != 0)
        flag = 1;
    if (outFlag != 0)
        *outFlag = flag;
    h = &hdr;
    do {
        if (h->idx >= 9) {
            result = 19;
            break;
        }
        if (h->len > 0x7fa) {
            result = 19;
            break;
        }
        e = (struct Ent030407E4*)(obj + h->idx * 112);
        if (e->used == 0) {
            result = 19;
            break;
        }
        if (e->alloc != 0) {
            size = h->len + 6;
            p = e->alloc(e->ctx, h->idx, size);
            func_037c5794(obj + 0xe10);
        } else {
            func_037c5794(obj + 0xe10);
            p = func_02faff28(e->queue);
            if (p == 0 && e->notify != 0) {
                func_037c57e8(obj + 0xe10);
                e->notify(e->ctx, h->idx);
                func_037c5794(obj + 0xe10);
                p = func_02faff28(e->queue);
            }
        }
        if (p == 0) {
            F32(obj, 0x113c) |= 1;
            result = 2;
            F32(obj, 0x1140) = h->idx;
        }
        func_037c57e8(obj + 0xe10);
        if (result != 0)
            break;
        if (h->len + 6 > p->cap) {
            result = 19;
            break;
        }
        p->hdr = *(u32*)&hdr;
        p->len = h->len + 6;
        if (flag) {
            p->done = (void*)ARM7i_030406B0;
            p->doneArg = obj;
        } else {
            p->done = 0;
        }
        result = ARM7i_03040410(obj + 0xe40, p, p->len);
        if (result != 0 || flag != 0)
            break;
        *(u32*)&hdr = 0;
        result = func_030404bc(obj, p, h);
        if (result != 0)
            break;
        if (p->len != 0) {
            e->rx(e->ctx, p);
        } else if (e->alloc != 0) {
            p->data = p->buf;
            p->f32 = 16;
            e->rx(e->ctx, p);
        } else {
            p->data = p->buf;
            func_03040abc(obj, p);
        }
        p = 0;
    } while (*(u32*)&hdr != 0);
    if (result == 2) {
        ARM7i_02FB0DDC(obj + 0xe40, flag != 0 ? 1 : 0);
        if (e->alloc != 0)
            ARM7i_Gap_02FAAD18(size, ARM7i_02FAFF64, obj);
        result = 0;
    } else if (result != 0 && p != 0) {
        if (e->alloc != 0) {
            p->data = p->buf;
            p->f32 = 16;
            e->rx(e->ctx, p);
        } else {
            p->data = p->buf;
            func_03040abc(obj, p);
        }
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ef14
struct Fc02F9EF14 { u16 lo:8; u16 b8:1; u16 b9:3; u16 b12:1; u16 hi:3; };
struct Frm02F9EF14 { u8 pad0[12]; u16 f12; u16 f14; u8 pad10[2]; u16 f18; u8 pad14[2]; u16 f22; u16 f24; u8 pad1a[6]; u16 f32; u16 f34; struct Fc02F9EF14 fc; u8 pad26[2]; u16 a1[3]; u16 a2[3]; u16 a3[3]; u16 seq; };
extern void func_037c0a98(void* q, void* f);
extern void func_037c0ed8(void* q, void* f);
extern u32 func_02f9879c(void* addr);
extern u32 func_02f98e78(u32 idx);
extern int func_02f9eda8(void* addr, int v);
extern void* func_02f9e468(void* addr, int v);
extern void* func_02f9ec70(void* a, u16 b, int c);
extern void func_02f9de60(void* p);
extern void func_02f98bdc(u16 idx, int v);
extern u16 ARM7i_02F98F18(u32 idx);
extern void func_02f96fdc(void* dst, void* src);
extern void func_02f96bcc(int v);
extern void ARM7i_02F98BBC(u16 idx, u8 v);
extern void ARM7i_02F98CE4(u32 idx, u16 seq);
extern void ARM7i_02F98D24(int i);
extern void func_037c072c(int a, int b);
void ARM7i_02F9EF14(void)
{
    u8* w;
    struct Frm02F9EF14* f;
    u8* st;
    u8* q;
    u32 idx;
    int drop;
    u8* cfg;
    u8* rx;
    int mcast;
    u16 state;
    u16 da;
    void* m;
    w = SHARED;
    q = w + 0x17c;
    f = (struct Frm02F9EF14*)F32(q, 72);
    cfg = w + 0x31c;
    st = w + 0x344;
    rx = w + 0x404;
    if ((int)f == -1)
        return;
    mcast = 0;
    if (f->fc.b8) {
        if (f->a3[0] & 1)
            mcast = 1;
    } else {
        if (f->a1[0] & 1)
            mcast = 1;
    }
    state = F16(st, 8);
    if (state != 64) {
        if (((struct Fc02F9EF14*)(cfg + 30))->b8 == 0 || mcast == 0 || state != 32 || F16(st, 18) != 1 || (F16(rx, 0) & 0xf0) == 0x30) {
            func_037c0a98(q + 72, f);
            return;
        }
    }
    drop = 1;
    if (mcast)
        F32(w, 0x56c)++;
    else
        F32(w, 0x568)++;
    F32(w, 0x564) += (int)(f->f24 & 0xf0) / 16 - 1;
    switch (F16(st, 12)) {
    case 1:
        if (F16(f, 36) & 1)
            break;
        idx = func_02f9879c(f->a2);
        if (idx == 255 || func_02f98e78(idx) != 64) {
            if (func_02f98e78(idx) == 48) {
                if (func_02f9eda8(f->a2, 160) != 0)
                    break;
                m = func_02f9e468(f->a2, 7);
            } else {
                if (func_02f9eda8(f->a2, 192) != 0)
                    break;
                m = func_02f9ec70(f->a2, 7, 1);
            }
            if (m != 0)
                func_02f9de60(m);
            break;
        }
        func_02f98bdc(idx, f->fc.b12);
        if (f->seq == ARM7i_02F98F18(idx)) {
            F32(w, 0x57c)++;
            break;
        }
        func_02f96fdc(f->a1, f->a3);
        drop = 0;
        break;
    case 2:
    case 3:
        if (F16(f, 36) & 1)
            break;
        if (F16(st, 14) != 0 && !(F16(f, 36) & 0x2000)) {
            if (f->a1[0] & 1)
                F16(st, 142) &= 0xfffe;
            else if (F16(st, 12) != 3)
                F16(st, 142) &= 0xfffd;
            if (F16(st, 142) == 0 && F16(q, 32) == 0 && F16(q, 44) == 0)
                func_02f96bcc(1);
        }
        idx = F16(st, 136);
        if (f->seq == ARM7i_02F98F18(idx)) {
            F32(w, 0x57c)++;
            break;
        }
        func_02f96fdc(f->a2, f->a3);
        drop = 0;
        break;
    }
    if (drop == 0) {
        f->f18 = idx;
        ARM7i_02F98BBC(idx, f->f34);
        ARM7i_02F98CE4(idx, f->seq);
        ARM7i_02F98D24(idx);
        f->f22 = f->f32 - 24;
        f->f12 = 0x180;
        f->f14 = (f->f22 + 45u) >> 1;
        func_037c0ed8(q + 72, f);
    } else {
        func_037c0a98(q + 72, f);
    }
    if (F16(q, 80) != 0)
        func_037c072c(2, 6);
}
#endif

#if ARM7I_FUNCTION == 0x02f9c008
struct Req02F9C008 { u8 pad0[16]; u16 cmd; u16 mode; u16 rate; u16 ch; };
extern int func_02fa1ab4(u32* out);
extern void ARM7i_02FA1BF0(int a, int b, u32* out);
extern u32 func_02f974bc(int reg);
extern void func_02f974e0(int reg, u32 v);
extern void ARM7i_Wait_02F9788C(int us);
extern void func_02f96830(u16 ch, int a);
extern void func_037c0f5c(void);
extern void func_037c12a0(void);
extern void func_037c7448(u32 v, void* dst, u32 n);
extern void ARM7i_02F9791C(void);
int ARM7i_02F9C008(struct Req02F9C008* req, u8* out)
{
    u8* st = SHARED + 0x344;
    u32 v;
    u32 i;
    u16* p;
    u16* buf;
    F16(out, 2) = 1;
    if ((F16(st, 8) & 0xf0) != 0x10)
        return 1;
    if (req->cmd > 1)
        return 5;
    if (req->rate != 10 && req->rate != 20)
        return 5;
    if (req->mode > 4)
        return 5;
    if (func_02fa1ab4(0) != 0)
        return 14;
    switch (req->cmd) {
    case 1:
        if (F16(st, 8) != 16)
            return 1;
        v = 0;
        ARM7i_02FA1BF0(101, 1, &v);
        if (v != func_02f974bc(1)) {
            func_02f974e0(1, v);
            ARM7i_Wait_02F9788C(5000);
        }
        switch (req->mode) {
        case 0:
        case 1:
        case 2:
            F16(st, 8) = 17;
            func_02f96830(req->ch, 1);
            REG16(0x04808040) = 0x8000;
            ARM7i_Wait_02F9788C(1500);
            F16(st, 22) = req->rate;
            v = func_02f974bc(2);
            if (req->mode <= 1)
                v |= 0x10;
            REG16(0x048081a4) = req->rate;
            if (req->mode == 1) {
                v |= 0x20;
                REG16(0x048081a2) = 3;
            } else {
                REG16(0x048081a2) = req->mode;
            }
            func_02f974e0(2, v);
            REG16(0x048081a0) = 0x823;
            break;
        case 3:
        case 4:
            st = SHARED + 0x344;
            func_037c0f5c();
            func_037c12a0();
            F16(st, 172) = func_02f974bc(6);
            if (req->mode == 4)
                func_02f974e0(6, 0);
            buf = (u16*)0x04804000;
            i = 0;
            func_037c7448(0, buf, 12);
            buf[4] = 20;
            buf[5] = 2000;
            for (p = buf + 6; i < 0x7ec; i += 2)
                *p++ = 0x5555;
            buf = (u16*)0x04804000;
            buf[6] = 8;
            REG16(0x04808194) = 6;
            F16(st, 8) = 18;
            F16(st, 24) = 1;
            func_02f96830(req->ch, 1);
            REG16(0x04808040) = 0x8000;
            ARM7i_Wait_02F9788C(1500);
            REG16(0x04808012) = 2;
            REG16(0x04808004) = 1;
            REG16(0x048080ae) = 1;
            REG16(0x048080a0) = (u16)(((u32)buf & 0x3fff) >> 1) | 0x8000;
            break;
        }
        break;
    case 0:
        if (F16(st, 8) == 17) {
            ARM7i_02F9791C();
            REG16(0x048081a0) = 0;
            REG16(0x048081a2) = 1;
            REG16(0x04808040) = 0;
            v = func_02f974bc(2) & ~0x30;
            func_02f974e0(2, v);
        } else if (F16(st, 8) == 18) {
            F16(st, 24) = 0;
            while (REG16(0x04808004) != 0)
                ;
            func_02f974e0(6, F16(st, 172));
        } else {
            return 1;
        }
        F16(st, 8) = 16;
        break;
    }
    return 0;
}
#endif

/* NEAR drafts below are NOT registered; notes say what still differs from the ROM. */

/* NEAR 0x02fc7a5c: 148/148, 11 words: needs opt_propagation off + one/zero locals; registers rotate (ROM one=r4, buf addr=r5, h=r6; mine buf=r4, h=r5, one=r6) */
#if ARM7I_FUNCTION == 0x02fc7a5c
#pragma opt_propagation off
extern void func_02fc6a40(void* dst, void* src, u32 n);
extern void* func_02fc7764(void* name, int a, int b, void* obj);
extern int func_02fb97a8(void* h, void* info);
extern int func_02fb986c(void* h, void* info);
extern int func_02fb9910(void* h, void* info);
void ARM7i_02FC7A5C(u8* obj)
{
    struct { u8 name[32]; u8 info[72]; } buf;
    void* h;
    int one;
    int zero;
    one = 1;
    func_02fc6a40(buf.name, obj + 16, 16);
    zero = 0;
    h = func_02fc7764(buf.name, zero, 2, obj);
    if (h != 0) {
        if (func_02fb97a8(h, buf.info) == 0) {
            F32(obj, 4) = one;
        } else {
            int r;
            if (F32(obj, 32) != 0)
                r = func_02fb986c(h, buf.info);
            else
                r = func_02fb9910(h, buf.info);
            if (r == 0)
                F32(obj, 4) = one;
            else
                F32(obj, 4) = zero;
        }
    }
}
#pragma opt_propagation reset
#endif

/* NEAR 0x02fc1490: 164/164, 2 words: ROM schedules mov r0,#4 before the data_02fe1606 literal load; statement order/volatile/array forms tried */
#if ARM7I_FUNCTION == 0x02fc1490
extern u8 data_02fdd2a0[];
extern u16 data_02fe1604;
extern u16 data_02fe1606;
extern u8 data_02fdd468[];
extern u8 data_02fdd424[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_02fc10fc(void* p);
extern void func_02fc3b20(int a);
extern void func_02fc2f28(u32 reg, u32 mask);
int ARM7i_02FC1490(void)
{
    u32 state;
    F32(data_02fdd2a0, 12) = 0;
    data_02fe1604 = 0;
    func_02fc10fc(data_02fdd468);
    func_02fc10fc(data_02fdd424);
    state = func_037c6ec0();
    REG16(0x04004900) = 0x402;
    REG16(0x04004900) = 0;
    REG16(0x04004904) = 0;
    REG16(0x04004908) = 1;
    func_02fc3b20(0);
    func_02fc2f28(0x04004828, 0xfffa);
    F16(data_02fdd2a0, 0) = 4;
    data_02fe1606 = 0;
    func_037c6ed4(state);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03041200
struct Node03041200 { struct Node03041200* next; void* desc; void* user; };
struct Desc03041200 { u8 pad[0x3c]; struct Node03041200* node; int result; };
struct Pool03041200 { struct Node03041200* free; u8 pad4[0x58]; void (*notify)(void* user, int status); };
extern struct Pool03041200 data_03046d90;
extern u8 data_03046d94[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void ARM7I_03041200(struct Desc03041200* desc)
{
    void* user;
    struct Node03041200* node;
    u32 status;
    node = desc->node;
    if (desc->result >= 0)
        status = 0;
    else
        status = -1;
    user = node->user;
    func_037c5794(data_03046d94);
    node->next = data_03046d90.free;
    data_03046d90.free = node;
    func_037c57e8(data_03046d94);
    data_03046d90.notify(user, status);
}
#endif

/* NEAR 0x02f8f8dc: 168/168 with #pragma optimize_for_size off (ROM uses smull for /20), 10-17 words: total/t register choice and VCOUNT literal schedule */
#if ARM7I_FUNCTION == 0x02f8f8dc
#pragma optimize_for_size off
extern int func_037cd904(int a);
u16 ARM7i_02F8F8DC(int a, u32 b, int c, int d)
{
    u32 total;
    int t;
    if (b & 0x8000)
        b &= 0x7fff;
    else
        b = (b + 28) * 4 + 102;
    total = (a + 34) * 4 + 96 + (b * func_037cd904(c) + 904);
    t = d - 2;
    t -= REG16(0x04000006);
    while (t < 0)
        t += 263;
    t = t * 127 / 20;
    if (t * 10 < total)
        t = 0;
    return t;
}
#pragma optimize_for_size reset
#endif

#if ARM7I_FUNCTION == 0x02fb6758
struct ARM7iSelectorPrefix;
struct ARM7iSplitEntryPrefix;
struct Fat;
struct File6758 {
    struct Fat* vol;
    struct ARM7iSplitEntryPrefix* entry;
};
struct Slot6758 {
    struct File6758* file;
    u32 reserved[2], cluster, sector, unknown[2], advance;
};
typedef u32 (*NextCluster6758)(struct Fat*, u32);
extern unsigned long ARM7i_ReadSplitIndex(const struct ARM7iSelectorPrefix*, const struct ARM7iSplitEntryPrefix*);
extern u32 ARM7i_02FB29DC(struct Fat*, u32);
int ARM7I_02FB6758(struct Slot6758* s)
{
    u32 cl;
    if (!s->cluster) {
        cl = ARM7i_ReadSplitIndex((const struct ARM7iSelectorPrefix*)s->file->vol, s->file->entry);
        s->cluster = cl;
        if (cl)
            s->sector = ARM7i_02FB29DC(s->file->vol, cl);
        else
            s->sector = 0;
    }
    if (s->advance && s->cluster) {
        NextCluster6758 next = *(NextCluster6758*)(FPTR(s->file->vol, 0x570) + 4);
        cl = next(s->file->vol, s->cluster);
        if (!cl)
            return 0;
        if (cl != ~0u) {
            s->cluster = cl;
            s->sector = ARM7i_02FB29DC(s->file->vol, cl);
            s->advance = 0;
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb4850 || ARM7I_FUNCTION == 0x02fbcc28
struct Vol4850;
struct Ops4850 {
    u32 reserved;
    u32 (*next)(struct Vol4850*, u32 cl);
    u32 pad8;
    int (*get)(struct Vol4850*, u32 cl, u32* value);
    int (*flush)(u32 drive);
    int (*release)(struct Vol4850*, u32 cl, u32 min, u32 max);
    u32 pad[2];
    int (*finish)(struct Vol4850*, u32 cl);
    int (*set)(struct Vol4850*, u32 cl, u32 value);
};
struct Vol4850 {
    u8 pad[0x20];
    u32 bytes, mask, fatBits, root, first, drive, last;
    u8 pad3c[0x5c - 0x3c];
    u32 shift;
    u8 pad60[0x7c - 0x60];
    u32 hint, pad80, free;
    u8 pad88[0x570 - 0x88];
    struct Ops4850* ops;
};
struct Entry4850 { u8 pad[0x1c]; u32 size; u32 pad20; int refs; };
struct File4850 { struct Vol4850* volume; struct Entry4850* entry; };
struct Slot4850 {
    struct File4850* file;
    u16 mode, reserved;
    u32 pos, cl, sector, dirty, busy, advance;
};
extern void* data_02fdcd00;
extern int ARM7i_Set_02FBE3F0(u32 code);
extern struct Slot4850* func_02fb6440(int handle, u32 mode);
extern int func_02fb6758(struct Slot4850* slot);
extern int func_02fb68bc(struct Slot4850* slot, u32 sector);
extern int func_02fb606c(struct Slot4850* slot, u32 off, u32* out, int whence);
extern u32 ARM7i_02FB2A08(struct Vol4850* volume, u32 bytes);
extern u32 func_02fba890(struct Vol4850* volume, struct Entry4850* entry);
extern void func_02fba8ac(struct Vol4850* volume, struct Entry4850* entry, u32 cl);
extern u32 ARM7i_02FB29DC(struct Vol4850* volume, u32 cl);
extern int func_02fb8f00(struct File4850* file, int attr, int time);
extern int func_02fb6b70(u32 drive);
#endif

#if ARM7I_FUNCTION == 0x02fb4850
int ARM7I_02FB4850(int handle, u32 size)
{
    struct Slot4850* slot;
    struct Vol4850* v;
    int ok;
    u32 drop;
    u32 cl;
    u32 tail;
    u32 prev;
    u32 count;
    int err;
    u32 old;
    if (!data_02fdcd00)
        return 0;
    err = 0;
    ARM7i_Set_02FBE3F0(0);
    ok = 0;
    slot = func_02fb6440(handle, 3);
    if (!slot)
        goto done;
    v = slot->file->volume;
    if (slot->file->entry->refs > 1) {
        err = 1;
        goto unlock;
    }
    if (!func_02fb6758(slot))
        goto unlock;
    func_02fb68bc(slot, 0);
    if (size > slot->file->entry->size) {
        err = 9;
        goto unlock;
    }
    if (!func_02fb606c(slot, size, &size, 0))
        goto unlock;
    if (size == slot->file->entry->size) {
        ok = 1;
        goto unlock;
    }
    slot->dirty = 1;
    old = ARM7i_02FB2A08(v, slot->file->entry->size);
    drop = old - ARM7i_02FB2A08(v, size);
    /* At a cluster boundary, seek points to the first cluster to release. */
    if (!(size & v->mask)) {
        tail = slot->cl;
        cl = func_02fba890(v, slot->file->entry);
        prev = cl;
        count = 0;
        while (cl != tail) {
            if (cl < 2 || cl > v->last || ++count > old) {
                ARM7i_Set_02FBE3F0(101);
                goto unlock;
            }
            prev = cl;
            cl = v->ops->next(v, cl);
            if (!cl)
                goto unlock;
        }
        slot->cl = prev;
        u32 sector;
        if (prev) {
            if (cl < 2 || cl > v->last) {
                ARM7i_Set_02FBE3F0(101);
                goto unlock;
            }
            sector = ARM7i_02FB29DC(v, prev);
        } else {
            sector = 0;
        }
        slot->sector = sector;
    } else {
        prev = slot->cl;
        tail = v->ops->next(v, prev);
        if (!tail)
            goto unlock;
        if (tail == ~0u)
            tail = 0;
    }
    slot->advance = 1;
    slot->file->entry->size = size;
    if (!size) {
        prev = 0;
        func_02fba8ac(v, slot->file->entry, 0);
        slot->cl = 0;
        slot->sector = 0;
        slot->pos = 0;
        slot->advance = 0;
    }
    ok = 1;
    if (!func_02fb8f00(slot->file, 1, 1))
        ok = 0;
    if (ok && drop && tail && !v->ops->release(v, tail, drop, drop))
        ok = 0;
    if (ok && prev && !v->ops->finish(v, prev))
        ok = 0;
    if (ok && !v->ops->flush(v->drive))
        ok = 0;
unlock:
    if (!func_02fb6b70(v->drive))
        return 0;
done:
    if (err)
        ARM7i_Set_02FBE3F0(err);
    return ok;
}
#endif

#if ARM7I_FUNCTION == 0x02fbcc28
extern int ARM7i_02FBE40C(void);
extern int ARM7i_02FBD144(struct Vol4850* volume, u32 start, u32* out, u32 need, int mode);
int ARM7I_02FBCC28(int handle, u32 size, u32* done, u32 requested, int mode)
{
    u32 old;
    u32 need;
    u32 last;
    u32 oldBytes;
    u32 total;
    struct Slot4850* slot;
    struct Vol4850* v;
    u32 newBytes;
    u32 cl;
    u32 found;
    u32 remain;
    u32 best;
    u32 count;
    u32 diff;
    u32 start;
    u32 first;
    u32 i;
    u32 end = ~0u;
    int ok;
    if (!data_02fdcd00)
        return 0;
    if (!size) {
        *done = 0;
        ok = 1;
        goto finish;
    }
    ok = 0;
    ARM7i_Set_02FBE3F0(0);
    slot = func_02fb6440(handle, 3);
    if (!slot)
        goto finish;
    first = 0;
    v = slot->file->volume;
    if (!func_02fb6758(slot))
        goto unlock;
    old = slot->file->entry->size;
    total = old + size;
    if (total > 0x80000000u || total < old) {
        ARM7i_Set_02FBE3F0(15);
        goto unlock;
    }
    newBytes = (total + v->mask) & ~v->mask;
    if (newBytes < total)
        newBytes = ~0u;
    oldBytes = (old + v->mask) & ~v->mask;
    if (oldBytes < old)
        oldBytes = ~0u;
    if (mode == 4 && (newBytes != total || oldBytes != old || !requested)) {
        ARM7i_Set_02FBE3F0(9);
        goto unlock;
    }
    need = ARM7i_02FB2A08(v, total);
    need -= ARM7i_02FB2A08(v, old);
    if (need) {
        last = slot->cl;
        cl = last;
        diff = (oldBytes - (slot->pos & ~v->mask)) >> (slot->file->volume->shift + 9);
        /* Follow the existing chain to the last allocated cluster. */
        if (diff) {
            if (last < 2 || last > v->last) {
                ARM7i_Set_02FBE3F0(101);
                goto unlock;
            }
            count = 0;
            while (cl != end) {
                if (++count > diff)
                    break;
                last = cl;
                cl = v->ops->next(v, cl);
                if (!cl)
                    goto unlock;
            }
            if (count != diff) {
                ARM7i_Set_02FBE3F0(101);
                goto unlock;
            }
            if (ARM7i_02FBE40C())
                goto unlock;
        }
        found = 0;
        best = 0;
        if (mode == 4 || oldBytes != slot->file->entry->size) {
            remain = need;
            start = mode == 4 ? requested : last + 1;
            while (remain) {
                if (!v->ops->get(v, start, &i) || i)
                    break;
                best++;
                remain--;
                start++;
            }
            if (ARM7i_02FBE40C())
                goto unlock;
            if (!remain) {
                best = 0;
                found = need;
                if (mode == 4)
                    first = requested;
                else
                    first = last + 1;
            }
        } else {
            start = last;
            if (!last)
                start = v->hint;
            while (start) {
                found = ARM7i_02FBD144(v, start, &first, need, mode);
                if (found == end) {
                    ok = 0;
                    goto unlock;
                }
                if (found >= need)
                    break;
                if (best < found)
                    best = found;
                if (start == last) {
                    start = v->hint;
                    if (last == start)
                        start = 2;
                } else if (start == v->hint && v->hint != 2) {
                    start = 2;
                } else {
                    break;
                }
            }
        }
        /* On a short run, return the largest possible extension in bytes. */
        if (found < need) {
            *done = best << (v->shift + 9);
            if (oldBytes > slot->file->entry->size)
                *done += oldBytes - slot->file->entry->size;
            goto unlock;
        }
        cl = first;
        for (i = 0; i < need - 1; i++) {
            if (!v->ops->set(v, cl, cl + 1))
                goto unlock;
            cl++;
            v->free--;
        }
        if (!v->ops->finish(v, cl))
            goto unlock;
        v->free--;
        if (last) {
            if (!v->ops->set(v, last, first))
                goto unlock;
        } else {
            func_02fba8ac(slot->file->volume, slot->file->entry, first);
            slot->cl = 0;
            slot->sector = 0;
            slot->pos = 0;
        }
        if (!v->ops->flush(v->drive))
            goto unlock;
    }
    *done = size;
    slot->file->entry->size = total;
    ok = 1;
    if (!func_02fb8f00(slot->file, 1, 1)) {
        ok = 0;
        goto unlock;
    }
    if (!func_02fb6758(slot))
        ok = 0;
unlock:
    if (!func_02fb6b70(v->drive))
        ok = 0;
finish:
    return ok;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6440
struct Drive6440 { u8 pad[0x4d4]; void* lock; };
struct Volume6440 { u8 pad[0x34]; u32 drive; };
struct File6440 { struct Volume6440* volume; };
struct Slot6440 {
    struct File6440* file;
    u16 mode;
    u8 pad6[0x18 - 6];
    u32 busy;
    u8 pad1c[0x2c - 0x1c];
};
struct State6440 {
    u8 pad[0xf8];
    struct Slot6440* slots;
    u8 padfc[0x2e4 - 0xfc];
    struct Drive6440* drives[(0x358 - 0x2e4) / sizeof(void*)];
    void* lock;
};
extern struct State6440* data_02fdcd00;
extern int func_02fbe500(void);
extern int ARM7i_Set_02FBE3F0(u32 code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
struct Slot6440* ARM7I_02FB6440(int handle, u32 mode)
{
    struct Slot6440* slot;
    if (handle >= 0 && handle < func_02fbe500()) {
        slot = &data_02fdcd00->slots[handle];
        func_02fbc81c(data_02fdcd00->lock);
        if (!slot->busy) {
            if (!slot->file) {
                ARM7i_Set_02FBE3F0(14);
            } else if (!mode || (slot->mode & mode)) {
                struct Volume6440* volume = slot->file->volume;
                func_02fbc828(data_02fdcd00->lock);
                func_02fbc81c(data_02fdcd00->drives[volume->drive]->lock);
                if (slot->file)
                    return slot;
                func_02fbc828(data_02fdcd00->drives[volume->drive]->lock);
                ARM7i_Set_02FBE3F0(14);
                return 0;
            } else {
                ARM7i_Set_02FBE3F0(1);
            }
        } else {
            ARM7i_Set_02FBE3F0(2);
        }
        func_02fbc828(data_02fdcd00->lock);
    } else {
        ARM7i_Set_02FBE3F0(2);
    }
    return 0;
}
#endif

/* NEAR 0x02fc6ddc: 268/268, 31 words: registers match; only the element-address add (tbl+i*84) is hoisted into the loop-test block (fills the ldrb delay) where ROM keeps it at the top of the body */
#if ARM7I_FUNCTION == 0x02fc6ddc
struct Ent02FC6DDC { u8 used; u8 b1; u8 kind:3; u8 rest:5; u8 b3; char name[80]; };
extern struct Ent02FC6DDC* func_02fc6b74(void);
extern int func_037c7ca0(const char* a, const char* b);
extern int func_037c7ccc(const char* a, const char* b, int n);
extern char data_02fcc230[];
void ARM7i_02FC6DDC(char* out)
{
    int found;
    int len;
    u32 i;
    struct Ent02FC6DDC* tbl;
    char* name;
    if (out == 0)
        return;
    tbl = func_02fc6b74();
    name = (char*)func_02fc6b74() + 0x3c0;
    found = 0;
    for (len = 0; name[len] != 0 && name[len] != ':'; len++)
        ;
    for (i = 0; i < 11 && tbl[i].used != 0; i++) {
        struct Ent02FC6DDC* e = tbl + i;
        char* s = e->name;
        if (e->kind == 0 && func_037c7ca0(s, data_02fcc230) != 0)
            continue;
        if (!found && func_037c7ccc(s, name, len) == 0)
            found = 1;
        while (*s != 0)
            *out++ = *s++;
        *out++ = 0;
    }
    if (!found) {
        int j;
        for (j = 0; j < len; j++)
            *out++ = name[j];
        *out++ = 0;
    }
    *out = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc70a0
struct Ent02FC70A0 { u8 b0; u8 kind:3; u8 rest:5; u8 pad[82]; };
struct Map02FC70A0 { int key; int val; };
extern struct Ent02FC70A0* func_02fc6b74(void);
extern int func_02fc0820(u32 dev);
extern int ARM7i_02FC08B4(int dev);
extern int func_02fbe40c(void);
extern void ARM7i_02FC07C0(u32 dev, u32* status, u32* extra);
extern struct Map02FC70A0 data_02fcba28[];
int ARM7I_02FC70A0(int skip, int idx, int mode, int* out)
{
    u32 dev;
    int err;
    if (func_02fc6b74()[idx].kind == 0)
        dev = 0x400;
    else
        dev = 0x401;
    if (func_02fc0820(dev) != 0) {
        err = 9;
    } else if (ARM7i_02FC08B4(dev) != 0) {
        err = 14;
    } else if (skip == 0) {
        /* Reuse the device index for the error code. */
        idx = func_02fbe40c();
        int i = 0;
        u32 status = i;
        u32 extra = i;
        ARM7i_02FC07C0(dev, &status, &extra);
        if (status & 0x40) {
            err = 8;
        } else if (idx == 6) {
            err = 7;
            if (mode != 1)
                err = 10;
        } else if (idx == 3) {
            if (mode == 0 || mode == 2)
                err = 7;
            else
                err = 1;
        } else {
            err = 1;
            for (; i < 19; i++) {
                if (idx == data_02fcba28[i].key) {
                    err = data_02fcba28[i].val;
                    break;
                }
            }
        }
    } else {
        err = 0;
    }
    *out = err;
    return err == 0;
}
#endif

/* NEAR 0x02f954fc: 96/112: loop shape differs (ROM tests length byte first, keeps dst in r3) */
#if ARM7I_FUNCTION == 0x02f954fc
extern void func_037c7668(const void* src, void* dst, u32 size);
u32 ARM7i_02F954FC(u8* dst, u8* src, u32 offset, u32 unused)
{
    u32 end = (u32)(src + offset);
    u8* p = src + 12;
    u16 count = 0;

    do {
        offset += 2;
        count = (u16)(count + offset);
        p += offset;
    } while (p[1] != 0 && p + offset + 2 <= (u8*)end);

    func_037c7668(src + 12, dst, count);
    return count;
}
#endif

/* NEAR 0x02fb5294: 104/132: ROM uses separate % and / _u32_div_f calls with base 10 held in two registers */
#if ARM7I_FUNCTION == 0x02fb5294
typedef unsigned long long ARM7i_02FB5294_U64;
extern ARM7i_02FB5294_U64 func_037c3bc8(u32 value, u32 base);
u8* ARM7i_02FB5294(u32 value, u8* dst)
{
    u8 buffer[33];
    u8* p = buffer + 32;
    u8* result = dst;

    *p = 0;
    do {
        ARM7i_02FB5294_U64 pair = func_037c3bc8(value, 10);
        u32 rem = (u32)(pair >> 32);
        value = (u32)pair;
        *--p = (u8)(rem < 10 ? rem + 48 : rem + 87);
    } while (value != 0);

    for (;;) {
        u8* current = dst;
        *dst++ = *p++;
        if (*current == 0)
            break;
    }
    return result;
}
#endif

/* NEAR 0x02fbc490: 164/212: second scan loop shape differs */
#if ARM7I_FUNCTION == 0x02fbc490
extern u16* func_02fbc188(void* object, u32 index, int write);
int ARM7i_02FBC490(u8* object)
{
    u16* table = func_02fbc188(object, 2, 0);
    u32 count = 0;
    u32 i;
    u32 end;

    if (table == 0)
        return 0;
    for (i = 2; i < 256; i++)
        if (table[i] == 0)
            count++;
    table = func_02fbc188(object, 256, 0);
    if (table == 0)
        return 0;
    end = F32(object, 0x38);
    if (end >= 256)
        for (i = 0; i <= end - 256; i++)
            if (table[i] == 0)
                count++;
    F32(object, 0x84) = count;
    return 1;
}
#endif

/* NEAR 0x02fa6af0: 196/224: comparison branch layout differs */
#if ARM7I_FUNCTION == 0x02fa6af0
int ARM7i_02FA6AF0(u8* a, u8* b)
{
    u32 aSize = F32(a, 0x54);
    u32 bSize = F32(b, 0x54);
    u32 aTime;
    u32 bTime;
    u32 delta;
    if (bSize == 0)
        bSize = F32(b, 0x80);
    if (bSize != 0) {
        if (aSize == 0)
            aSize = F32(a, 0x80);
        if (aSize == 0)
            return 1;
    } else {
        if (aSize == 0)
            aSize = F32(a, 0x80);
        if (aSize != 0)
            return -1;
    }
    if ((F16(a, 0x88) & 0x10) == 0) {
        if (F16(b, 0x88) & 0x10)
            return 1;
    } else if ((F16(b, 0x88) & 0x10) == 0) {
        return -1;
    }
    aTime = F32(a, 0x98);
    bTime = F32(b, 0x98);
    if (aTime != bTime) {
        aTime = F32(a, 0x94);
        bTime = F32(b, 0x94);
        delta = bTime - aTime;
        if ((delta < 0x80000000 ? delta : 0u - delta) >= 5)
            return (int)(F32(b, 0x98) - F32(a, 0x98));
    }
    aTime = F32(a, 0x94);
    bTime = F32(b, 0x94);
    if (aTime == bTime)
        return (int)(F32(b, 0x8c) - F32(a, 0x8c));
    return (int)(bTime - aTime);
}
#endif

#if ARM7I_FUNCTION == 0x02fbbbf0
extern int ARM7i_Set_02FBE3F0(u32 code);
extern int ARM7i_02FBC1D0(void* vol, u32 idx, u16* buf, int write);
extern u8* ARM7i_WriteLittle32(u8* p, unsigned long v);
extern int ARM7i_02FBAA3C(void* vol, u32 cl, u32* buf);
extern u8* ARM7i_WriteLittle16(u8* p, signed long v);

int ARM7I_02FBBBF0(u8* vol, u32 cl, u32 val)
{
    union { u16 half; u32 word; u8 bytes[4]; } value;
    u32 idx;
    u32 sub;
    if (cl < 2 || cl > F32(vol, 56)) {
        ARM7i_Set_02FBE3F0(101);
        return 0;
    }
    F32(vol, 68) = 1;
    if (F32(vol, 40) == 3) {
        /* Four packed FAT12 entries span three halfwords. */
        idx = (cl * 3) >> 2;
        sub = cl & 3;
        if (ARM7i_02FBC1D0(vol, idx, &value.half, 0) == 0)
            return 0;
        if (sub == 0) {
            u32 upper = value.bytes[1] & 0xf0;
            value.bytes[1] = (val >> 8) & 0x0f;
            value.bytes[1] = (u8)upper | value.bytes[1];
            value.bytes[0] = val;
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
        } else if (sub == 1) {
            value.bytes[1] = (value.bytes[1] & 0x0f) | (u8)((val << 4) & 0xf0);
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
            idx = (u16)(idx + 1);
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 0) == 0)
                return 0;
            value.bytes[0] = val >> 4;
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
        } else if (sub == 2) {
            value.bytes[1] = val;
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
            idx = (u16)(idx + 1);
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 0) == 0)
                return 0;
            value.bytes[0] = (u8)(value.bytes[0] & 0xf0) | (u8)((val >> 8) & 0x0f);
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
        } else if (sub == 3) {
            value.bytes[0] = (value.bytes[0] & 0x0f) | (u8)((val << 4) & 0xf0);
            value.bytes[1] = val >> 4;
            if (ARM7i_02FBC1D0(vol, idx, &value.half, 1) == 0)
                return 0;
        }
    } else if (F32(vol, 40) == 8) {
        ARM7i_WriteLittle32(value.bytes, val);
        if (ARM7i_02FBAA3C(vol, cl, &value.word) == 0)
            return 0;
    } else {
        ARM7i_WriteLittle16(value.bytes, (u16)val);
        if (ARM7i_02FBC1D0(vol, cl, &value.half, 1) == 0)
            return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9c46c
extern u32 ARM7i_02F9879C(u16* addr);
extern u16 ARM7i_Get_02F98E78(int idx);
extern int ARM7i_02F98F38(int idx);
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
extern void ARM7i_02F98984(void* q, void* e);
extern void ARM7I_02F9CD40(u32 q);
extern void ARM7i_02F989E0(u8* p);
extern void func_037c0b18(void* list, void* heap, void* node);
int ARM7I_02F9C46C(u8* frame)
{
    u8* w = SHARED;
    u8* queue = w + 0x200;
    u8* heap = w + 0x194;
    u8* st = w + 0x344;
    u8* cfg = w + 0x31c;
    u32 idx;
    if (F16(frame, 22) > 0x5e4)
        return 5;
    if (F16(cfg, 18) == 1) {
        idx = ARM7i_02F9879C((u16*)(frame + 40));
        if (idx == 255 || ARM7i_Get_02F98E78(idx) != 64)
            return 10;
    } else {
        idx = F16(st, 136);
    }
    F16(frame, 18) = idx;
    F16(frame, 20) = F32(SHARED, 0x3ec);
    if (F16(frame, 30) & 0xff) {
        F16(frame, 32) = F16(frame, 30);
        F16(frame, 30) = 0;
    } else {
        F16(frame, 32) = ARM7i_02F98F38(idx);
    }
    if (F16(frame, 22) == 0) {
        F16(frame, 36) = (F16(st, 138) | 0x40) & ~0x4000;
        F16(frame, 34) = 28;
    } else {
        F16(frame, 36) = F16(st, 138);
        if (F16(cfg, 24) == 0)
            F16(frame, 34) = F16(frame, 22) + 28;
        else
            F16(frame, 34) = F16(frame, 22) + 36;
    }
    switch (F16(cfg, 18)) {
    case 1:
        ARM7i_CopyThreeHalfwords((u16*)(frame + 52), (u16*)(frame + 46));
        ARM7i_CopyThreeHalfwords((u16*)(frame + 46), (u16*)(st + 100));
        if (idx == 0) {
            ARM7i_02F98984(queue, frame);
            if ((F16(SHARED, 0x532) & ~F16(SHARED, 0x536)) == 0)
                ARM7I_02F9CD40(2);
        } else {
            ARM7i_02F989E0(frame + 16);
            func_037c0b18(queue, heap, frame);
            ARM7I_02F9CD40(0);
        }
        break;
    case 2:
    case 3:
        ARM7i_CopyThreeHalfwords((u16*)(frame + 52), (u16*)(frame + 40));
        ARM7i_CopyThreeHalfwords((u16*)(frame + 40), (u16*)(st + 100));
        ARM7i_02F989E0(frame + 16);
        func_037c0b18(queue, heap, frame);
        ARM7I_02F9CD40(0);
        break;
    }
    return 0x81;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3730
struct Volume3730;
struct Ops3730 { u32 reserved; u32 (*next)(struct Volume3730* vol, u32 cluster); };
struct Volume3730 {
    u8 pad[0x28];
    u32 fatBits, root;
    u8 pad30[8];
    u32 last;
    u8 pad3c[0x58 - 0x3c];
    u8 sectorsPerCluster, pad59[3];
    u32 shift;
    u8 pad60[0x570 - 0x60];
    struct Ops3730* ops;
};
struct Entry3730 { u8 name[11], attributes, pad[16]; u32 size; };
struct File3730 { struct Volume3730* volume; struct Entry3730* entry; };
struct Stats3730 {
    u32 verbose, repair;
    u8 pad[0x24 - 8];
    u32 fileClusters, hiddenClusters, dirClusters;
    u8 pad30[0x298 - 0x30];
    u8 seen[0x2000];
};
struct Walk3730 { u8 pad[0x4c8]; u32 start, end, recount; };
extern struct Stats3730 data_02fd410c;
extern struct Walk3730 data_02fd610c;
extern u8 data_02fd43a4[];
extern int func_02fb96c4(struct File3730* file);
extern u32 func_02fb2980(struct Volume3730* vol, u32 cl);
extern u32 func_02fba890(struct Volume3730* vol, struct Entry3730* entry);
extern void func_02fba8ac(struct Volume3730* vol, struct Entry3730* entry, u32 cl);
extern u8 ARM7i_TestBit(const u8* map, u32 bit);
extern int ARM7i_02FB40F4(u32 cl);
extern int func_02fb8f00(struct File3730* file, int attr, int time);
extern void func_02fb5200(int code, u8* path, int newline);

int ARM7I_02FB3730(struct File3730* file, u8* path)
{
    u32 cluster, count;
    int directory, hidden = 0;
    int duplicate;
    if (func_02fb96c4(file)) {
        if (file->volume->fatBits == 8) {
            cluster = func_02fb2980(file->volume, file->volume->root);
            directory = 1;
        } else {
            return 1;
        }
    } else {
        if (file->entry->attributes & 0x10) {
            directory = 1;
        } else {
            if (file->entry->attributes & 2)
                hidden = 1;
            directory = 0;
        }
        cluster = func_02fba890(file->volume, file->entry);
    }
    count = 0;
    duplicate = 0;
    if (cluster < 2 || cluster > file->volume->last)
        cluster = 0;
    /* The bitmap covers the current 65536-cluster window. */
    while (cluster && cluster != ~0u) {
        count++;
        if (data_02fd610c.start <= cluster && cluster < data_02fd610c.end) {
            if (ARM7i_TestBit(data_02fd43a4, cluster - data_02fd610c.start) && !duplicate) {
                if (!ARM7i_02FB40F4(cluster))
                    return 0;
                duplicate = 1;
            }
            u32 bit = cluster - data_02fd610c.start;
            data_02fd410c.seen[bit >> 3] |= (u8)(1 << (bit & 7));
        }
        cluster = file->volume->ops->next(file->volume, cluster);
    }
    if (data_02fd610c.recount) {
        if (directory) {
            data_02fd410c.dirClusters += count;
        } else {
            if (hidden)
                data_02fd410c.hiddenClusters += count;
            else
                data_02fd410c.fileClusters += count;
            u32 mask = (file->volume->sectorsPerCluster << 9) - 1;
            u32 bytes = (count << file->volume->shift) << 9;
            u32 rounded = file->entry->size + mask;
            rounded &= ~mask;
            if (rounded != bytes) {
                if (data_02fd410c.repair) {
                    file->entry->size = bytes;
                    if (!file->entry->size)
                        func_02fba8ac(file->volume, file->entry, 0);
                    if (!func_02fb8f00(file, 1, 1)) {
                        if (data_02fd410c.verbose)
                            func_02fb5200(0xfb, path, 1);
                        return 0;
                    }
                    if (data_02fd410c.verbose)
                        func_02fb5200(0xfc, path, 1);
                } else if (data_02fd410c.verbose) {
                    func_02fb5200(0xfd, path, 1);
                }
            }
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3cec
struct Log02FB3CEC { u32 on; u8 pad4[20]; u32 count; };
struct It02FB3CEC { u32 f0; u8* ent; };
extern struct Log02FB3CEC data_02fd410c;
extern u8 data_02fd63a4[];
extern u8 data_02fd63be[];
extern void func_02fb5200(int code, const u8* path, int a);
extern int func_02fb96c4(void* dir);
extern int ARM7i_02FB3FAC(void* dir, const u8* path);
extern void func_02fb95e0(void* p);
extern struct It02FB3CEC* func_02fb8780(struct It02FB3CEC* it, void* dir, u8* name, int b, int flags);
extern void ARM7i_02FBAFD8(u8* dst, u8* ent, u8* name);
extern u8* ARM7i_02FB551C(u8* dst, const u8* dir, u8* name);
extern int ARM7i_IsDot_02FB802C(u8* ent, u8* name);
extern int ARM7i_IsDotDot_02FB8070(u8* ent, u8* name);
int ARM7I_02FB3CEC(const u8* path)
{
    u8 sub[524];
    void* dir;
    struct It02FB3CEC* it;
    dir = ARM7I_02FB8558(path);
    if (dir == 0) {
        if (data_02fd410c.on)
            func_02fb5200(255, path, 1);
        return 0;
    }
    if (data_02fd410c.on)
        func_02fb5200(100, path, 1);
    if (func_02fb96c4(dir) == 0)
        data_02fd410c.count++;
    if (ARM7i_02FB3FAC(dir, path) == 0) {
        func_02fb95e0(dir);
        if (data_02fd410c.on)
            func_02fb5200(256, path, 1);
        return 0;
    }
    it = func_02fb8780(0, dir, 0, 0, 2);
    if (it != 0) {
        do {
            if ((it->ent[11] & 0x18) == 0) {
                ARM7i_02FBAFD8(data_02fd63a4, it->ent, it->ent + 8);
                u8* filename = data_02fd63be;
                ARM7i_02FB551C(filename, path, data_02fd63a4);
                if (data_02fd410c.on)
                    func_02fb5200(0x101, filename, 1);
                if (ARM7i_02FB3FAC(it, filename) == 0) {
                    func_02fb95e0(it);
                    func_02fb95e0(dir);
                    if (data_02fd410c.on)
                        func_02fb5200(0x102, filename, 1);
                    return 0;
                }
            }
        } while (func_02fb8780(it, dir, 0, 0, 2) != 0);
        func_02fb95e0(it);
    }
    func_02fb95e0(dir);
    dir = ARM7I_02FB8558(path);
    if (dir == 0) {
        if (data_02fd410c.on)
            func_02fb5200(0x103, path, 1);
        return 0;
    }
    it = func_02fb8780(0, dir, 0, 0, 2);
    if (it != 0) {
        do {
            if ((it->ent[11] & 0x10) && ARM7i_IsDot_02FB802C(it->ent, it->ent + 8) == 0 && ARM7i_IsDotDot_02FB8070(it->ent, it->ent + 8) == 0) {
                ARM7i_02FBAFD8(data_02fd63a4, it->ent, it->ent + 8);
                ARM7i_02FB551C(sub, path, data_02fd63a4);
                if (ARM7I_02FB3CEC(sub) == 0) {
                    func_02fb95e0(dir);
                    func_02fb95e0(it);
                    return 0;
                }
            }
        } while (func_02fb8780(it, dir, 0, 0, 2) != 0);
        func_02fb95e0(it);
    }
    func_02fb95e0(dir);
    return 1;
}
#endif

/* NEAR 0x030404bc: 500/500 16 words: hdr byte-copy load order/regs, loop err-check kept in ROM but eliminated/threaded differently (else-switch form keeps size), e[1] reg r1 vs r2 */
#if ARM7I_FUNCTION == 0x030404bc
struct Pkt030404BC { u8 pad0[16]; u8* data; u8 pad14[4]; u32 len; u32 f28; u8 pad20[16]; u32 key; };
extern void func_02fafd9c(void* p, u16 n, const char* msg);
extern void func_03040318(void* a, u8* p, u32 n, u32 b);
extern char data_03043e9c[];
extern char data_03043eb8[];
extern char data_03043ed0[];
extern char data_03043ee4[];
int ARM7i_030404BC(void* ctx, struct Pkt030404BC* pkt, u8* out)
{
    u8* data = pkt->data;
    u8 hdr[4];
    u8* p;
    int left;
    int err;
    int n;
    u16 len;
    u32 f28;
    u8* start;
    len = data[2] | (data[3] << 8);
    hdr[1] = data[1];
    hdr[2] = data[2];
    hdr[3] = data[3];
    hdr[0] = data[0];
    err = 0;
    if (*(u32*)hdr != pkt->key) {
        func_02fafd9c(&pkt->key, 4, data_03043e9c);
        func_02fafd9c(data, 6, data_03043eb8);
        err = 19;
        goto end;
    }
    if (data[1] & 2) {
        n = data[4];
        if (n < sizeof(u16) || n > len) {
            err = 19;
            goto end;
        }
        p = data + 6 + len - n;
        f28 = pkt->f28;
        start = p;
        for (left = n; left > 0; ) {
            u8* e;
            if (left < sizeof(u16)) {
                err = 19;
                break;
            }
            e = p;
            left -= 2;
            p += 2;
            if (e[1] > left) {
                err = 19;
            } else switch (e[0]) {
            case 1:
                func_03040318(ctx, p, (u32)e[1] >> 1, f28);
                break;
            case 2:
                if (p[0] == (u8)~p[5] && out != 0) {
                    out[0] = p[1];
                    out[1] = p[2];
                    out[2] = p[3];
                    out[3] = p[4];
                }
                break;
            }
            if (err != 0)
                break;
            p += e[1];
            left -= e[1];
        }
        if (err != 0)
            func_02fafd9c(start, n, data_03043ed0);
        if (err != 0)
            goto end;
        pkt->len -= n;
    }
    pkt->data += 6;
    pkt->len -= 6;
end:
    if (err != 0)
        func_02fafd9c(data, pkt->len, data_03043ee4);
    return err;
}
#endif

/* NEAR 0x02fbf898: 596/596, 17 words: only count(ROM r5)/idx(ROM r6) register swap; greedy decl-order search fixed spill slots; size temp/types tried */
#if ARM7I_FUNCTION == 0x02fbf898
struct Vol02FBF898;
typedef u32 (*Run02FBF898)(struct Vol02FBF898* v, u32 cl, u32* next, u32 n, u32* eof);
struct Ops02FBF898 { u8 pad[28]; Run02FBF898 run; };
struct Vol02FBF898 { u8 pad0[40]; u32 fatBits; u8 pad2c[92 - 44]; u32 spcShift; u8 pad60[0x570 - 96]; struct Ops02FBF898* ops; };
struct Ent02FBF898 { u8 pad[28]; u32 size; };
struct File02FBF898 { struct Vol02FBF898* vol; struct Ent02FBF898* ent; };
struct Fd02FBF898 { struct File02FBF898* file; };
extern void func_02fbe3f0(int code);
extern u32 func_02fba890(struct Vol02FBF898* v, struct Ent02FBF898* e);
int ARM7i_02FBF898(struct Fd02FBF898* fd, u32 pos, void* out, u32 bufSize, u32* skip)
{
    u32 eof;
    u32 next;
    int result = 0;
    u32 csize;
    struct Vol02FBF898* vol;
    u32 count = 0;
    u32 size;
    u32 shift;
    u32 rem;
    u32 idx;
    u32 n;
    u32 cap;
    u32 cur;
    u32 k;
    struct Ent02FBF898* ent;
    u32 got;
    u32 j;
    func_02fbe3f0(0);
    if (out == 0 || ((u32)out & 3) != 0) {
        func_02fbe3f0(9);
        return 0;
    }
    if (fd == 0) {
        func_02fbe3f0(9);
        return 0;
    }
    vol = fd->file->vol;
    ent = fd->file->ent;
    shift = vol->spcShift + 9;
    csize = 1 << shift;
    size = ent->size;
    if (size == 0)
        goto end;
    rem = pos % csize;
    if (rem == 0 && pos == size) {
        idx = pos >> shift;
        n = idx;
    } else {
        idx = pos >> shift;
        n = idx + 1;
    }
    cur = next = func_02fba890(vol, ent);
    k = 0;
    if (rem == 0 && pos == fd->file->ent->size)
        idx--;
    if (vol->fatBits == 8)
        cap = bufSize >> 2;
    else
        cap = bufSize >> 1;
    if (cap == 0) {
        func_02fbe3f0(9);
        return 0;
    }
    if (idx >= cap) {
        *skip = idx + 1 - cap;
    } else {
        *skip = 0;
        if (cap >= (fd->file->ent->size + csize - 1) >> shift)
            cap = (fd->file->ent->size + csize - 1) >> shift;
        n = cap;
    }
    while (n != 0) {
        eof = 0;
        got = vol->ops->run(vol, cur, &next, n, &eof);
        if (got == 0) {
            func_02fbe3f0(101);
            goto end;
        }
        for (j = 0; j < got; j++) {
            if (k >= *skip) {
                if (vol->fatBits == 8)
                    ((u32*)out)[count++] = cur + j;
                else
                    ((u16*)out)[count++] = cur + j;
            }
            k++;
        }
        n -= got;
        if (n != 0 && eof != 0) {
            func_02fbe3f0(101);
            goto end;
        }
        cur = next;
    }
    result = 1;
end:
    return result;
}
#endif

/* NEAR 0x03041f40: only i/free register swap (ROM free=r7,i=r8); decl order, for-init, separate j, 2.0/sp2 tried */
#if ARM7I_FUNCTION == 0x03041f40
struct Ent03041F40 { u8 mac[6]; u8 key; u8 refs; };
struct Obj03041F40 {
    u32 pad0;
    u32 keys[6];
    u8 pad1c[0x23c - 0x1c];
    u8 next;
    u8 pad23d[0x3bf - 0x23d];
    u8 count;
    u8 pad3c0[4];
    struct Ent03041F40 tbl[1];
};
extern u8* func_0304177c(void* a);
extern int func_037c7798(const void* a, const void* b, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
u8 ARM7i_03041F40(void* a, struct Obj03041F40* o, u32* out)
{
    u8* f;
    int free;
    u8 i;
    *out = 0;
    f = func_0304177c(a);
    if (f[2] & 1)
        return 2;
    free = -1;
    for (i = 0; i < o->count; i++) {
        if (func_037c7798(f + 2, o->tbl[i].mac, 6) == 0) {
            *out = i + 1;
            o->tbl[i].refs++;
            return o->tbl[i].key;
        }
        if (free == -1 && o->tbl[i].refs == 0)
            free = i;
    }
    if (free == -1) {
        free = o->count;
        o->count++;
    }
    func_037c7668(f + 2, o->tbl[free].mac, 6);
    for (i = 2; i <= 5; i++) {
        if (o->keys[i] == 0) {
            o->tbl[free].key = i;
            break;
        }
    }
    if (i > 5) {
        o->tbl[free].key = o->next;
        if (++o->next > 5)
            o->next = 2;
    }
    *out = free + 1;
    o->tbl[free].refs++;
    return o->tbl[o->count - 1].key;
}
#endif

/* NEAR 0x02fb7e6c: 1 extra insn: loop call 5th stack arg gets own copy (mov ip,r0) where ROM stores done flag reg r6; done placement/assign-in-arg/2.0 tried */
#if ARM7I_FUNCTION == 0x02fb7e6c
extern int ARM7i_02FBAF20(u8* dst, const u8* src, int n);
extern void func_02fbac48(u8* dst, const u8* src);
extern void ARM7i_UpperByteString(u8* dst, const u8* src);
extern void* func_02fb8780(int a, void* dir, u8* name, int b, int c);
extern void func_02fb95e0(void* e);
extern int func_02fbe40c(void);
extern void func_02fbe3f0(int code);
extern void ARM7i_02FBB00C(u8* name, u8* ext, const u8* src);
int ARM7i_02FB7E6C(u8* name, u8* ext, const u8* src, void* dir)
{
    u8 tmp[26];
    u8 out[26];
    u8* s = tmp;
    void* e;
    int n;
    int done;
    if (ARM7i_02FBAF20(s, src, -1) != 0) {
        func_02fbac48(s, s);
        ARM7i_UpperByteString(s, s);
        e = func_02fb8780(0, dir, s, 0, 0);
        if (e != 0) {
            func_02fb95e0(e);
        } else {
            if (func_02fbe40c() != 6)
                return 0;
            func_02fbe3f0(0);
            ARM7i_02FBB00C(name, ext, s);
            ARM7i_UpperByteString(name, name);
            ARM7i_UpperByteString(ext, ext);
            return 1;
        }
    }
    n = 0;
    do {
        n++;
        if (ARM7i_02FBAF20(s, src, n) == 0) {
            func_02fbe3f0(7);
            return 0;
        }
        done = 0;
        e = func_02fb8780(0, dir, s, 0, 0);
        if (e != 0) {
            func_02fb95e0(e);
        } else {
            if (func_02fbe40c() != 6)
                return 0;
            done = 1;
        }
    } while (done == 0);
    func_02fbe3f0(0);
    func_02fbac48(out, tmp);
    ARM7i_02FBB00C(name, ext, out);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f93b38
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern const u8 data_02fca810[];
extern const u8 data_02fca814[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* p);
extern void func_02f90a38(int v);
extern int func_02f90a8c(int v);
extern int ARM7I_02FACF6C(u32 ctx, u8 a, u8 b, u8 c, u8 d, u8 e, u8 f, u8 g, u16 h, u16 i,
                          u32 j, u32 k, u32 l, u32 m, u32 n, u32 o, u32 p, u32 q, u32 r, u32 s, u32 t);
void ARM7I_02F93B38(u8* req)
{
    u8* g = data_02fced30;
    u8* st = FPTR(data_02fd0d30, 0x2d4);
    u32 ctx = F32(st, 40);
    u16* msg;
    u32 rate;
    u32 mode;
    if (F16(st, 36) != 3 && F16(FPTR(g, 0x22d4), 36) != 4 && F16(FPTR(g, 0x22d4), 36) != 5) {
        func_037c5794(g + 0x2298);
        msg = func_02f90940();
        msg[0] = 17;
        msg[1] = 3;
        func_02f909a4(msg);
        func_037c57e8(g + 0x2298);
        return;
    }
    rate = data_02fca814[req[4]];
    mode = data_02fca810[rate];
    if (ARM7I_02FACF6C(ctx, rate, req[5], mode, req[6], req[7], req[52], req[4],
                      F16(req, 36), F16(req, 38), F32(req, 8), F32(req, 8), F32(req, 12), F32(req, 24), F32(req, 28), F32(req, 32),
                      F32(req, 16), F32(req, 20), F32(req, 40), F32(req, 44), F32(req, 48)) != 0) {
        func_037c5794(g + 0x2298);
        func_02f90a38(17);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 17;
            msg[1] = 9;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
        return;
    }
    func_037c5794(g + 0x22b0);
    if (func_02f90a8c(17) == 1) {
        func_037c5794(g + 0x2298);
        func_02f90a38(17);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 17;
            msg[1] = 0;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
    }
    func_037c57e8(g + 0x22b0);
}
#endif

/* NEAR 0x02fb7184: 768/768, ~76-83 words: control flow matches; mwcc hoists nlfn+1 out of outer loop and keeps nlfn in a register where ROM spills nlfn/vol to [sp+12]/[sp+16] and recomputes per iteration; goto-loop/decl search tried */
#if ARM7I_FUNCTION == 0x02fb7184
struct Ent02FB7184 { u8 name[76]; u32 hist; u8 pad50[16]; u8 csum; };
struct Fd02FB7184 { u32 vol; struct Ent02FB7184* ent; u32 first; u32 sector; int idx; u32 f20; u32 f24; u8* buf; };
extern int func_02fbadd8(const u16* name);
extern int func_02fb7e6c(u8* name, u8* ext, const u16* src, u32* dir);
extern u32 func_02fbc848(u32* t);
extern void ARM7i_02FB8FEC(struct Ent02FB7184* e, u8* name, u8* ext, u32 a, u32 b, u32 c, u32 t);
extern u32 func_02fb9188(u32* dir);
extern void func_02fbe3f0(int code);
extern u8* func_030435f0(u32 vol, u32 sector);
extern u8 ARM7i_Checksum_02FB74FC(void* e);
extern void func_02fb7b04(u32* h);
extern void ARM7i_UpdateHistory(u32* h, u32 sector, int idx);
extern void ARM7i_Tick_02FB7B6C(u32* h);
extern int ARM7i_02FB7830(u32 vol, u32* h, const u16* name);
extern void func_02fbd368(u8* buf);
extern void func_02fb9078(u8* dst, struct Ent02FB7184* e);
extern int func_02fbd68c(u8* buf);
extern void func_02fb92f4(struct Ent02FB7184* e, u32 vol, u32 sector, int idx);
extern void func_02fbd30c(u8* buf);
extern int func_02fb91f8(struct Fd02FB7184* fd);
extern int func_02fbe40c(void);
extern u32 ARM7i_02FBA2EC(u32 vol, u32* dir);
extern u32 func_02fb29dc(u32 vol, u32 cl);
extern int ARM7i_Load_02FB2810(u32 vol, u32 cl);
extern u8* func_02fbd4ec(u32 vol, u32 sector);
extern void ARM7i_02FBA364(u32 vol, u32* dir, u32 cl);
int ARM7i_02FB7184(struct Fd02FB7184* fd, u32* dir, u32 a2, u32 a3, const u16* name)
{
    u8 name83[12];
    u32 time;
    u8 ext[4];
    u32 vol;
    int nlfn;
    u32 cl = 0;
    u8* buf;
    u8 csum;
    int end;
    int idx;
    u8* e;
    u32 need;
    nlfn = (func_02fbadd8(name) + 12) / 13;
    if (func_02fb7e6c(name83, ext, name, dir) == 0)
        return 0;
    ARM7i_02FB8FEC(fd->ent, name83, ext, a2, a3, 0, func_02fbc848(&time));
    vol = *dir;
    fd->vol = vol;
    fd->f20 = 0;
    fd->first = fd->sector = func_02fb9188(dir);
    if (fd->sector == 0) {
        func_02fbe3f0(100);
        return 0;
    }
    fd->idx = 0;
    buf = func_030435f0(fd->vol, fd->sector);
    fd->buf = buf;
    if (buf == 0)
        return 0;
    if (fd->ent->name[0] == 0xe5) {
        fd->ent->name[0] = 5;
        csum = ARM7i_Checksum_02FB74FC(fd->ent);
        fd->ent->name[0] = 0xe5;
    } else {
        csum = ARM7i_Checksum_02FB74FC(fd->ent);
    }
    end = 0;
    func_02fb7b04(&fd->ent->hist);
    fd->ent->csum = csum;
    while (buf != 0) {
        idx = 0;
        fd->idx = 0;
        e = buf + 28;
        need = nlfn + 1;
        for (; idx < 16; idx++, e += 32) {
            if (e[0] == 0)
                end = 1;
            if (e[0] == 0xe5 || end) {
                if (fd->ent->hist != need)
                    ARM7i_UpdateHistory(&fd->ent->hist, fd->sector, idx);
                if (fd->ent->hist == need) {
                    ARM7i_Tick_02FB7B6C(&fd->ent->hist);
                    if (ARM7i_02FB7830(fd->vol, &fd->ent->hist, name) == 0) {
                        func_02fbd368(buf);
                        goto fail;
                    }
                    fd->idx = idx;
                    func_02fb9078(e, fd->ent);
                    if (func_02fbd68c(buf) != 0) {
                        func_02fb92f4(fd->ent, fd->vol, fd->sector, fd->idx);
                        func_02fbd30c(buf);
                        return 1;
                    }
                    func_02fbd30c(buf);
                    return 0;
                }
            } else {
                func_02fb7b04(&fd->ent->hist);
            }
        }
        func_02fbd30c(buf);
        func_02fbe3f0(0);
        if (func_02fb91f8(fd) == 0) {
            if (func_02fbe40c() != 0)
                return 0;
            cl = ARM7i_02FBA2EC(fd->vol, dir);
            if (cl == 0)
                return 0;
            fd->sector = func_02fb29dc(fd->vol, cl);
            fd->idx = 0;
            if (ARM7i_Load_02FB2810(fd->vol, cl) == 0)
                break;
            buf = func_02fbd4ec(fd->vol, fd->sector);
            fd->buf = buf;
            if (buf == 0)
                break;
        } else {
            buf = func_030435f0(fd->vol, fd->sector);
            fd->buf = buf;
        }
    }
fail:
    if (cl != 0)
        ARM7i_02FBA364(vol, dir, cl);
    return 0;
}
#endif
