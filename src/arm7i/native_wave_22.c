#include "../arm7/network_config.h"
/* ARM7i partition 22 functions, written from the ROM disassembly. */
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
#define FP(p, o) (*(void**)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
#define REG16(a) (*(volatile u16*)(a))
#define REG32(a) (*(volatile u32*)(a))

#if ARM7I_FUNCTION == 0x02f941a8
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern void ARM7i_02FAD190(int a, int type, int idx, u32 w0, u32 w1, u32 w2, u32 w3);
int ARM7i_02F941A8(u8* obj, u32 a, u32 b)
{
    u8* g = data_02fced30;
    u8* t = FPTR(data_02fd0d30, 0x2cc);
    u32 i;
    u32 n;
    F32(FPTR(data_02fd0d30, 0x2d4), 52) = a;
    if (obj != 0 && F32(FPTR(g, 0x22d4), 48) != F32(obj, 0x1d8))
        return -1;
    if (t != 0) {
        n = F32(t, 208);
        for (i = 0; i < n && i < 16; i++) {
            if (a == F32(t + i * 8, 212) && b == F32(t + i * 8, 216))
                break;
        }
        if (i == n || i == 16)
            return -1;
        if (F32(t, 0) != 0)
            ARM7i_02FAD190(0, 0, 0, F32(t, 0), F32(t, 4), F32(t, 8), F32(t, 12));
        if (F32(t, 16) != 0)
            ARM7i_02FAD190(0, 1, 0, F32(t, 16), F32(t, 20), F32(t, 24), F32(t, 28));
        if (F32(t, 48) != 0)
            ARM7i_02FAD190(0, 2, 0, F32(t, 48), F32(t, 52), F32(t, 56), F32(t, 60));
        if (F32(t, 64) != 0)
            ARM7i_02FAD190(0, 3, 0, F32(t, 64), F32(t, 68), F32(t, 72), F32(t, 76));
        for (i = 0; i < 8; i++) {
            u8* e = t + i * 16;
            if (F32(e, 80) != 0)
                ARM7i_02FAD190(0, 4, i, F32(e, 80), F32(e, 84), F32(e, 88), F32(e, 92));
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f976ac
extern u16 data_02fca920[];
extern void ARM7i_02FA1B90(u32 addr, u32 len, void* out);
extern void ARM7i_WriteBb_02F97510(u32 v);
void ARM7i_02F976AC(void)
{
    u32 i;
    u32 b;
    u32 addr;
    u16* s = (u16*)(*(u8**)0x0380fff4 + 0x5fc);
    int n;
    u32 a = 0;
    u32 cnt;
    for (i = 0; i < 16; i++) {
        ARM7i_02FA1B90(i * 2 + 0x44, 2, &a);
        *(vu16*)(0x04808000 + data_02fca920[i]) = a;
    }
    b = ((u32)s[1] >> 7) << 8;
    b |= s[1] & 0x7f;
    *(vu16*)0x04808184 = b;
    n = ((s[1] & 0x7f) + 7) / 8;
    cnt = s[2];
    addr = 206;
    if (s[0] == 3) {
        ARM7i_02FA1B90(cnt + 206, 1, s + 4);
        for (i = 0; i < cnt; i++, addr++) {
            b = 0;
            ARM7i_02FA1B90(addr, 1, &b);
            b |= (i << 8) + 0x50000;
            ARM7i_WriteBb_02F97510(b);
        }
    } else {
        b = 0;
        while (cnt != 0) {
            ARM7i_02FA1B90(addr, n, &b);
            ARM7i_WriteBb_02F97510(b);
            cnt--;
            addr += n;
            if (s[0] == 2 && (b >> 18) == 9)
                *(u32*)(s + 6) = b & ~0x7c00;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f997a0
extern void func_037c133c(u32 v);
extern int ARM7i_TestChannel_02F9739C(u32 ch);
extern int func_02fa1ab4(int v);
extern void ARM7i_SetFlag2_02F96164(int v);
extern void ARM7i_SetAddress_02F96490(void* p);
extern void ARM7i_SetBytes_02F964F8(u32 n, void* p);
extern void ARM7i_Set3B2_02F96608(u32 v);
extern void func_02f96830(u32 ch, int v);
extern void ARM7i_02F96A9C(void* p);
extern void func_037c072c(int a, int b);
int ARM7i_02F997A0(u8* req, u16* reply)
{
    u8* g = *(u8**)0x0380fff4;
    u8* s = g + 0x404;
    u8* q = g + 0x344;
    u16 a;
    u16 b;
    reply[1] = 5;
    if (F16(g, 0x32e) != 3 && F16(g, 0x32e) != 2)
        return 11;
    if (F16(q, 8) < 32)
        return 1;
    func_037c133c(32);
    if (F16(req, 24) & 1)
        return 5;
    if (F16(req, 30) == 0)
        return 5;
    if (F16(req, 30) > 32)
        return 5;
    if (F16(req, 70) < 10)
        return 5;
    if (F16(req, 70) > 1000)
        return 5;
    if (F16(req, 72) > 255)
        return 5;
    if (F16(req, 74) & 0xfff0)
        return 5;
    if (ARM7i_TestChannel_02F9739C(F16(req, 74)) == 0)
        return 5;
    a = F16(req, 66);
    if (a & ~0xfff)
        return 5;
    b = F16(req, 68);
    if (b & ~0xfff)
        return 5;
    if (a == 0)
        return 5;
    if ((b | a) == 0)
        return 5;
    if (F16(req, 16) > 2000)
        return 5;
    if (func_02fa1ab4(0) != 0)
        return 14;
    if (F16(req, 64) & 0x20)
        ARM7i_SetFlag2_02F96164(1);
    else
        ARM7i_SetFlag2_02F96164(0);
    ARM7i_SetAddress_02F96490(req + 24);
    ARM7i_SetBytes_02F964F8(F16(req, 30), req + 32);
    ARM7i_Set3B2_02F96608(F16(req, 70));
    func_02f96830(F16(req, 74), 0);
    ARM7i_02F96A9C(req + 66);
    FP(s, 24) = req;
    FP(s, 28) = reply;
    F16(s, 0) = 32;
    func_037c072c(2, 1);
    return 128;
}
#endif

#if ARM7I_FUNCTION == 0x02fb39ac
extern u8 data_02fd610c[];
extern u8 data_02fd410c[];
extern u8 data_02fd43a4[];
extern int ARM7i_TestBit(void* bits, u32 idx);
extern int ARM7i_02FB3B3C(u8* vol, u32 cl);
typedef int (*Get02FB39AC)(u8* vol, u32 cl, u32* out);
int ARM7i_02FB39AC(u8* vol)
{
    u32 cl;
    u32 v;
    u32 type;
    for (cl = F32(data_02fd610c, 0x4c8); cl < F32(data_02fd610c, 0x4cc); cl++) {
        if (((Get02FB39AC)FP(FP(vol, 0x570), 12))(vol, cl, &v) == 0)
            return 0;
        if (v != 0) {
            if (ARM7i_TestBit(data_02fd43a4, cl - F32(data_02fd610c, 0x4c8)) == 0) {
                type = F32(vol, 40);
                if ((type == 3 && v == 0xff7) || (type == 4 && v == 0xfff7) || (type == 8 && v == 0xfffffff7))
                    F32(data_02fd410c, 32)++;
                type = F32(vol, 40);
                if ((type == 3 && (v < 0xff0 || v > 0xff8)) || (type == 4 && (v < 0xfff0 || v > 0xfff8))
                    || (type == 8 && (v < 0xfffffff0 || v > 0xfffffff8))) {
                    if (ARM7i_02FB3B3C(vol, cl) == 0)
                        return 0;
                }
            }
        } else {
            F32(data_02fd410c, 28)++;
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x030406b0
extern u8 data_03043ef8[];
extern int func_030404bc(u8* obj, u8* req, u32* out);
extern int func_030407e4(u8* obj, u32 v, int flag);
extern void func_02fafd9c(void* p, int n, void* tag);
extern void func_03040cf4(u8* p);
extern void ARM7i_03040ABC(u8* obj, u8* req);
typedef void (*Cb030406B0)(u32 arg, u8* req);
void ARM7i_030406B0(u8* obj, u8* req)
{
    u32 v = 0;
    u8* ch = obj + F32(req, 28) * 112;
    int err;
    F32(req, 40) = 0;
    err = F32(req, 32);
    if (err == 0) {
        err = func_030404bc(obj, req, &v);
        if (err == 0) {
            if (v != 0) {
                if (func_030407e4(obj, v, 0) == 19)
                    func_02fafd9c(&v, 4, data_03043ef8);
            } else {
                func_03040cf4(obj + 0xe40);
            }
            if (F32(req, 24) != 0) {
                ((Cb030406B0)FP(ch, 84))(F32(ch, 76), req);
            } else if (F32(ch, 96) != 0) {
                F32(req, 16) = F32(req, 12);
                F32(req, 32) = 16;
                ((Cb030406B0)FP(ch, 84))(F32(ch, 76), req);
            } else {
                F32(req, 16) = F32(req, 12);
                ARM7i_03040ABC(obj, req);
            }
        }
    }
    if (err != 0) {
        if (F32(ch, 96) != 0) {
            F32(req, 16) = F32(req, 12);
            F32(req, 32) = 16;
            ((Cb030406B0)FP(ch, 84))(F32(ch, 76), req);
        } else {
            F32(req, 16) = F32(req, 12);
            ARM7i_03040ABC(obj, req);
        }
    }
}
#endif

/* NEAR (not registered): 16 words: register assignment in the 0xff branch (old/bit/was r2/r1/r3 in ROM) and index operand order; table compare operand order */
#if ARM7I_FUNCTION == 0x02faeb00
extern u8 data_02fcb8fc[];
extern u8* ARM7i_03041430(u32 size);
extern void ARM7i_AddWord08(u8* buf, u32 n);
extern u8* ARM7i_GetWord10_0304177C(u8* buf);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void ARM7i_02FADCF4(u32 h, u32 tid, int flag);
extern int ARM7i_03042624(u8* obj, u8* buf, int type, int flag);
int ARM7i_02FAEB00(u8* obj, u8* p)
{
    u8 was;
    u8* buf;
    u8* d;
    if (F8(p, 62) >= 8 || F8(p, 62) > 7 || data_02fcb8fc[F8(p, 62) & 7] != F8(p, 56)
        || (F8(p, 57) != 0 && F8(p, 57) != 1 && F8(p, 57) != 2)
        || (F8(p, 59) != 0 && F8(p, 59) != 1)
        || (F8(p, 60) != 0 && F8(p, 60) != 1 && F8(p, 60) != 2)
        || (F8(p, 61) != 0xff && F8(p, 61) > 15))
        return 14;
    buf = ARM7i_03041430(63);
    if (buf == 0)
        return 2;
    ARM7i_AddWord08(buf, 63);
    d = ARM7i_GetWord10_0304177C(buf);
    func_037c75d4(d, 0, 63);
    func_037c7668(p, d, 63);
    if (F8(p, 61) == 0xff) {
        func_037c5794(obj + 44);
        was = F8(obj, 16) & (1 << F8(p, 56));
        F8(obj, 16) |= 1 << F8(p, 56);
        func_037c57e8(obj + 44);
    } else {
        u8 old;
        u8 tid;
        func_037c5794(obj + 44);
        old = F8(obj, 16);
        tid = F8(p, 56);
        ((u16*)(obj + 8))[tid] |= 1 << F8(p, 61);
        F8(obj, 16) |= 1 << F8(p, 56);
        was = old & (1 << tid);
        func_037c57e8(obj + 44);
    }
    if (was == 0)
        ARM7i_02FADCF4(F32(obj, 20), F8(p, 56), 1);
    return ARM7i_03042624(obj, buf, 5, 0);
}
#endif

/* NEAR (not registered): loop: ROM does not CSE tbl+i*84 between the loop test and body (one extra add) */
#if ARM7I_FUNCTION == 0x02fc6b74
struct Ent02FCC1F4 { u8 used; u8 f1; u8 perm : 3; u8 rest : 5; u8 f3; char name[80]; };
struct Cfg02FFDFC0 { u8 pad[500]; u32 b0 : 3, b3 : 1, b4 : 7, b11 : 1, b12 : 1, b13 : 1, b14 : 1, rest : 17; };
extern struct Ent02FCC1F4* data_02fcc1f4;
extern struct Cfg02FFDFC0 data_02ffdfc0;
extern u8 data_03801300[];
extern char data_02fcc220[];
extern char data_02fcc228[];
extern void func_037c7b78(void* dst, void* src);
extern int func_037c7ca0(const char* a, const char* b);
struct Ent02FCC1F4* ARM7i_02FC6B74(void)
{
    u32 i;
    u8 perm;
    if (data_02fcc1f4 == 0) {
        data_02fcc1f4 = (struct Ent02FCC1F4*)0x03800f40;
        func_037c7b78(&data_02ffdfc0, data_03801300);
        for (i = 0; i < 11 && data_02fcc1f4[i].used != 0; i++) {
            if (func_037c7ca0(data_02fcc1f4[i].name, data_02fcc220) == 0) {
                int rd = data_02ffdfc0.b11 ? 4 : 0;
                int wr = data_02ffdfc0.b12 ? 2 : 0;
                if (wr)
                    rd |= 4;
                perm = rd | wr;
            } else if (func_037c7ca0(data_02fcc1f4[i].name, data_02fcc228) == 0) {
                int rd = data_02ffdfc0.b13 ? 4 : 0;
                int wr = data_02ffdfc0.b14 ? 2 : 0;
                int v = rd | wr;
                if (data_02ffdfc0.b3 && v == 0)
                    v = 6;
                perm = v;
            } else
                continue;
            data_02fcc1f4[i].perm &= perm;
        }
    }
    return data_02fcc1f4;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bdc0
extern int func_02fa1ab4(int v);
extern void func_037c133c(u32 v);
int ARM7i_02F9BDC0(void* req, u16* reply)
{
    u8* q;
    reply[1] = 1;
    q = *(u8**)0x0380fff4;
    if (F16(q, 0x34c) > 32)
        return 1;
    if (F16(q, 0x356) != 0)
        return 1;
    if (func_02fa1ab4(0) != 0)
        return 14;
    func_037c133c(16);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97530
extern void ARM7i_02FA1B90(u32 addr, u32 len, void* out);
extern u32 ARM7i_02F97CAC(u32 b, u32 prev);
void ARM7i_02F97530(void)
{
    u32 v = 0;
    u32 addr;
    u32 i;
    u32 prev = 0;
    addr = 100;
    for (i = 0; i < 105; i++, addr++) {
        ARM7i_02FA1B90(addr, 1, &v);
        if (i == 1)
            v &= 0x80;
        prev = ARM7i_02F97CAC(v & 0xff, prev);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9aa24
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_02f97f2c(int v);
extern void func_02f96fdc(void* dst, void* src);
extern void func_037c0ed8(void* queue, void* p);
int ARM7i_02F9AA24(void* src, u16 v)
{
    u8* p = func_037c0a00(*(u8**)0x0380fff4 + 0x188, 24);
    if (p == 0) {
        func_02f97f2c(1);
        return 0;
    }
    F16(p, 12) = 0x85;
    F16(p, 14) = 4;
    func_02f96fdc(p + 16, src);
    F16(p, 22) = v;
    func_037c0ed8(*(u8**)0x0380fff4 + 0x188, p);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f978a0
extern void func_037c67bc(void* alarm);
extern u64 func_037c6408(void);
extern void func_037c6748(void* alarm, u64 start, u64 period, void* cb, void* arg);
void ARM7i_02F978A0(u32 usec, void* cb)
{
    u64 ticks;
    u64 start;
    func_037c67bc(*(u8**)0x0380fff4 + 0x60c);
    ticks = (u32)(((u64)usec * 0x82ea) >> 6);
    start = func_037c6408() + ticks;
    func_037c6748(*(u8**)0x0380fff4 + 0x60c, start, ticks, cb, 0);
}
#endif

#if ARM7I_FUNCTION == 0x03043280
u8* ARM7i_03043280(u8* dst, const u8* name, const u8* ext)
{
    int i;
    const u8* s;
    u8* start;
    start = dst;
    s = name;
    i = 0;
    while (*s != 0) {
        if (*s == ' ')
            break;
        *dst++ = *s++;
        if (++i == 8)
            break;
    }
    if (s != name) {
        if (*ext != 0 && *ext != ' ')
            *dst++ = '.';
        i = 0;
        while (ext != 0 && *ext != 0) {
            if (*ext == ' ')
                break;
            *dst++ = *ext++;
            if (++i == 3)
                break;
        }
    }
    *dst = 0;
    return start;
}
#endif

#if ARM7I_FUNCTION == 0x02fc628c
struct St02FE1718 { u8 state; u8 pad[3]; s32 id; u8 f8[4]; u32 ready; };
extern struct St02FE1718 data_02fe1718;
extern u8 data_02fe1718_obj[];
extern s32 func_037c4858(void);
extern int ARM7i_02FC6208(void* p);
extern int ARM7i_02FC6468(void* p);
extern void func_02fc64e8(void);
int ARM7i_02FC628C(void)
{
    if (data_02fe1718.ready == 0) {
        data_02fe1718.state = 0;
        data_02fe1718.id = func_037c4858();
        if (data_02fe1718.id == -3)
            return 0;
        if (ARM7i_02FC6208(data_02fe1718.f8) == 0)
            return 0;
        if (ARM7i_02FC6468(data_02fe1718_obj) == 0) {
            data_02fe1718.state = 0x40;
            func_02fc64e8();
            return 0;
        }
        data_02fe1718.ready = 1;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f937cc
struct Buf02F937CC { u8* data; u16 len; u16 pad; u32 f8; };
extern u8 data_02fd0d30[];
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_02fad430(u32 ctx, struct Buf02F937CC* d);
extern void func_02f90a38(int v);
typedef void (*Cb02F937CC)(u16* msg);
void ARM7i_02F937CC(u8* p)
{
    u32 d[3];
    u8 b[60];
    u16 msg[2];
    u32 ctx = F32(FPTR(data_02fd0d30, 0x2d4), 40);
    u16 err = 0;
    struct Buf02F937CC* pd = (struct Buf02F937CC*)d;
    func_037c75d4(pd, 0, 12);
    func_037c75d4(b, 0, 60);
    pd->data = b;
    pd->len = 60;
    b[0] = p[2];
    *(u16*)(b + 2) = p[9];
    b[4] = p[10];
    func_037c7668(p + 3, b + 6, 6);
    func_037c7668(p + 43, b + 12, 8);
    func_037c7668(p + 11, b + 28, p[10]);
    if (func_02fad430(ctx, pd) != 0)
        err = 9;
    if (FP(p, 52) != 0) {
        msg[0] = 26;
        msg[1] = err;
        ((Cb02F937CC)FP(p, 52))(msg);
    }
    func_02f90a38(25);
}
#endif

#if ARM7I_FUNCTION == 0x02fb551c
extern int func_030435c8(u8* s, int c);
extern void func_02fbac38(u8* p, int c);
u8* ARM7i_02FB551C(u8* dst, u8* dir, u8* name)
{
    u8* start = dst;
    u8* s = dir;
    u8 c[2];
    c[1] = 0;
    c[0] = 0;
    while (s[0] != 0 || s[1] != 0) {
        if (func_030435c8(s, ' ') != 0)
            break;
        c[0] = s[0];
        c[1] = s[1];
        dst[0] = s[0];
        dst[1] = s[1];
        s += 2;
        dst += 2;
    }
    if (s != dir && func_030435c8(c, '\\') == 0) {
        func_02fbac38(dst, '\\');
        dst += 2;
    }
    while (name[0] != 0 || name[1] != 0) {
        dst[0] = name[0];
        dst[1] = name[1];
        name += 2;
        dst += 2;
    }
    dst[0] = 0;
    dst[1] = 0;
    return start;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2fcc
extern u8* data_02fcbba0;
extern void ARM7i_Post_02F94514(void* ev);
int ARM7i_02FA2FCC(u8** obj, int flag)
{
    u8* st = *obj;
    if (flag == 0) {
        switch (F32(st, 0xf8)) {
        case 3:
        case 4:
            F32(data_02fcbba0, 0x2160) = 0;
            F32(data_02fcbba0, 0x2164) = 1;
            ARM7i_Post_02F94514(data_02fcbba0 + 0x2160);
            break;
        case 7:
            F32(data_02fcbba0, 0x2160) = 0;
            if (F32(st, 0x94) != 0)
                F32(data_02fcbba0, 0x2164) = 4;
            else
                F32(data_02fcbba0, 0x2164) = 3;
            ARM7i_Post_02F94514(data_02fcbba0 + 0x2160);
            break;
        case 5:
        case 6:
            F32(data_02fcbba0, 0x2160) = 0;
            F32(data_02fcbba0, 0x2164) = 2;
            ARM7i_Post_02F94514(data_02fcbba0 + 0x2160);
            break;
        }
    } else if (flag == 7) {
        F32(data_02fcbba0, 0x2160) = 7;
        FP(data_02fcbba0, 0x2164) = data_02fcbba0 + 0x1128;
        ARM7i_Post_02F94514(data_02fcbba0 + 0x2160);
    } else if (flag == 1 && F32(st, 0xf8) == 0) {
        F32(data_02fcbba0, 0x2160) = 0;
        F32(data_02fcbba0, 0x2164) = 0;
        ARM7i_Post_02F94514(data_02fcbba0 + 0x2160);
    }
    return 0;
}
#endif
 
#if ARM7I_FUNCTION == 0x02fb5700
u32 ARM7I_02FB5700(const u8* p)
{
    u32 high = (((u32)p[3] & 0xff) << 24) | (((u32)p[2] << 24) >> 8);
    u32 value = high | (((u32)p[1] << 24) >> 16);
    return value | p[0];
}
#endif

#if ARM7I_FUNCTION == 0x02f97c28
void ARM7i_02F97C28(u32 mul, u32 add)
{
    u8* g = *(u8**)0x0380fff4;
    u16* lcg = (u16*)(g + 0x5f4);
    lcg[0] = (mul & 0xfff8) + 5;
    lcg[1] = add | 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9df7c
struct Tx02F9DF7C { u16 busy; u16 pad; u32 f4; u32 len; };
void ARM7i_02F9DF7C(void)
{
    u8* g = *(u8**)0x0380fff4;
    struct Tx02F9DF7C* t = (struct Tx02F9DF7C*)(g + 0x4a4);
    t->busy = 1;
    REG16(0x04808080) = ((t->len & 0x3fff) >> 1) | 0x8000;
}
#endif

#if ARM7I_FUNCTION == 0x02fc64e8
extern u8 data_02fe1718;
/* Set bit 7 for odd parity across the state byte. */
void ARM7I_02FC64E8(void)
{
    u8 i;
    u8 count = 1;
    u8 value = data_02fe1718;
    for (i = 0; i < 7; i++)
        count += (value >> i) & 1;
    data_02fe1718 &= 0x7f;
    data_02fe1718 |= (u8)((count << 7) & 0x80);
}
#endif

#if ARM7I_FUNCTION == 0x02f9f640
#define SHARED_PTR (*(u8**)0x0380fff4)
struct Bits02F9F640 { u16 lo : 6; u16 b6 : 1; u16 hi : 9; };
struct Info02F9F640 { u8* data; u16 h4; u16 h6; u16 len; u16 flags; u16 hc; u16 he; u16 h10; u16 h12; u16 h14; u16 h16; u16 h18; u16 h1a; u8* p1c; u8* p20; u8* p24; u8* p28; };
extern u32 ARM7i_02F98844(u8* p);
extern void ARM7i_02F98BBC(int i, u16 v);
extern void func_037c74b4(int value, void* dst, u32 size);
extern void func_02fa0a28(struct Info02F9F640* info);
extern u8 ARM7i_ReadByte_02F97C0C(const u8* p);
extern void ARM7i_02F9FFE8(u8* rx, struct Info02F9F640* info);
extern void ARM7i_02F97A9C(void);
extern void func_02f96830(u16 v, int flag);
extern void ARM7i_02F98CC4(int i, u16 v);
extern int ARM7i_SetBeaconPeriod_02F9607C(u16 v, int apply);
extern int ARM7i_Set3B8_02F96660(u16 value);
extern void ARM7i_Set3B2_02F96608(u32 v);
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
extern void func_037c072c(int a, int b);
extern void func_037c7460(const void* src, void* dst, u32 size);
extern void ARM7i_02F98D24(int i);
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void ARM7i_02F9DEEC(void);
extern int ARM7i_Set354_02F96BCC(u32 value);
extern int ARM7i_SendProbe_02F9ADC4(u8* rx);
extern void ARM7i_02FA1904(u16 a, u8* rx, u8* p);
void ARM7I_02F9F640(u8* rx)
{
    u8* w = SHARED_PTR;
    u8* s344;
    u8* s404;
    u8* s31c;
    u8* s17c;
    struct Info02F9F640 info;
    u32 idx;
    u16 len;
    u8* p;
    F32(w, 0x574)++;
    s344 = w + 0x344;
    s404 = w + 4 + 0x400;
    s31c = w + 0x31c;
    s17c = w + 0x17c;
    idx = ARM7i_02F98844(rx + 0x1e);
    F16(rx, 2) = idx;
    if (idx == 0xff)
        return;
    ARM7i_02F98BBC((u16)idx, F16(rx, 0x12));
    len = F16(rx, 6);
    if (len <= 0xc)
        return;
    func_037c74b4(0, &info, sizeof(info));
    info.data = rx + 0x38;
    info.len = len - 0xc;
    info.flags = 2;
    if (F16(s344, 0x1e) == 0)
        info.flags |= 1;
    info.hc = 0x38;
    info.h4 = F16(rx, 8);
    info.h6 = F16(rx, 0x36);
    func_02fa0a28(&info);
    p = info.p20;
    if (p != 0 && (F16(rx, 0x16) & 0x8000)) {
        u8 lo = ARM7i_ReadByte_02F97C0C(p + 6);
        REG16(0x0480810c) = lo + (ARM7i_ReadByte_02F97C0C(p + 7) << 8);
    }
    if (F16(s404, 0) == 0x13 && F16(FPTR(s404, 0x18), 0x38) == 1) {
        if ((info.flags & 9) == 9)
            ARM7i_02F9FFE8(rx, &info);
        goto done;
    }
    if (!(info.flags & 8))
        goto done;
    if (F16(s404, 0) == 0x21) {
        ARM7i_02F97A9C();
        if ((info.flags & 0x30) != 0x30) {
            F16(s404, 4) = 0xc;
            F16(s404, 6) = 0xa;
        } else if (F16(rx, 0x34) > 1000) {
            F16(s404, 4) = 0xc;
            F16(s404, 6) = 1;
        } else {
            F16(s404, 4) = 0;
            if ((info.hc & 2) && !(info.flags & 2))
                func_02f96830(info.h12, 0);
            ARM7i_02F98CC4(idx, info.h16);
            if (F16(s344, 0xc) == 2) {
                p = info.p28;
                if (p != 0) {
                    u8 lo = ARM7i_ReadByte_02F97C0C(p + 6);
                    u8 lo2;
                    ARM7i_SetBeaconPeriod_02F9607C(lo + (ARM7i_ReadByte_02F97C0C(p + 7) << 8), 1);
                    lo2 = ARM7i_ReadByte_02F97C0C(info.p28 + 8);
                    REG16(0x0380fff0) = lo2 + (ARM7i_ReadByte_02F97C0C(info.p28 + 9) << 8);
                } else {
                    ARM7i_SetBeaconPeriod_02F9607C(0xffff, 1);
                    REG16(0x0380fff0) = 0;
                }
            }
            ARM7i_Set3B8_02F96660(ARM7i_ReadByte_02F97C0C(info.p24 + 3));
            F16(s344, 0x76) = ARM7i_ReadByte_02F97C0C(info.p24 + 2);
            ARM7i_Set3B2_02F96608(F16(rx, 0x34));
            F16(s344, 0x12) = 1;
            F16(s344, 0x1a) = 1;
            if (F16(s344, 0xc) == 2)
                REG16(0x04808048) = 3;
            REG16(0x04808038) |= 1;
        }
        ARM7i_CopyThreeHalfwords((u16*)(FPTR(s404, 0x1c) + 8), (u16*)(rx + 0x1e));
        F16(s404, 0) = 0x25;
        func_037c072c(2, 1);
    }
    switch (F16(s344, 0xc)) {
    case 2:
        p = info.p28;
        if (p != 0) {
            u8 lo = ARM7i_ReadByte_02F97C0C(p + 6);
            u8 lo2;
            u16 n;
            ARM7i_SetBeaconPeriod_02F9607C(lo + (ARM7i_ReadByte_02F97C0C(p + 7) << 8), 0);
            lo2 = ARM7i_ReadByte_02F97C0C(info.p28 + 8);
            REG16(0x0380fff0) = lo2 + (ARM7i_ReadByte_02F97C0C(info.p28 + 9) << 8);
            F16(s344, 0xa0) = ARM7i_ReadByte_02F97C0C(info.p28 + 1) - 8;
            if (F16(s344, 0xa0) > 0x80)
                F16(s344, 0xa0) = 0;
            n = F16(s344, 0xa0);
            if (n != 0) {
                if ((u32)info.p28 & 1) {
                    func_037c7460(info.p28 + 9, FPTR(s344, 0x9c), n + 2);
                    F16(s344, 0xa2) = 1;
                } else {
                    func_037c7460(info.p28 + 10, FPTR(s344, 0x9c), n + 1);
                    F16(s344, 0xa2) = 0;
                }
            }
        }
    case 3: {
        union Timestamp { u64 value; u16 part[4]; };
        union Timestamp stamp;
        union Timestamp* th;
        u32 period;
        union Timestamp first;
        union Timestamp second;
        int e;
        F16(s344, 0x80) = 0;
        ARM7i_02F98D24(idx);
        th = (void*)&stamp;
        stamp.value = *(u64*)(rx + 0x2c);
        period = F16(s344, 0x6e) << 10;
        stamp.value /= period;
        stamp.value++;
        stamp.value *= period;
        REG16(0x048080f6) = th->part[3];
        REG16(0x048080f4) = th->part[2];
        REG16(0x048080f2) = th->part[1];
        REG16(0x048080f0) = th->part[0] | 1;
        if (F16(s344, 0xc) == 2 && F16(s344, 0x1a) != 0) {
            u32 d;
            stamp.value -= period;
            e = func_037c6ec0();
            first.part[0] = REG16(0x048080f8);
            first.part[1] = REG16(0x048080fa);
            first.part[2] = REG16(0x048080fc);
            first.part[3] = REG16(0x048080fe);
            second.part[0] = REG16(0x048080f8);
            second.part[1] = REG16(0x048080fa);
            second.part[2] = REG16(0x048080fc);
            second.part[3] = REG16(0x048080fe);
            func_037c6ed4(e);
            if (first.part[0] < second.part[0])
                d = (first.value - stamp.value) >> 10;
            else
                d = (second.value - stamp.value) >> 10;
            if (d < F16(s31c, 0x20))
                REG16(0x04808134) = F16(s31c, 0x20) - d;
            else
                REG16(0x04808134) = 0;
        }
        if (F16(s344, 8) == 0x40 && info.p24 != 0 && F16(s344, 0xe) == 1) {
            u8 c = ARM7i_ReadByte_02F97C0C(info.p24 + 2);
            u32 off;
            u64 base;
            u32 end;
            u32 aid;
            if (F16(s344, 0x76) != c)
                F16(s344, 0x76) = c;
            F16(s344, 0x8e) = 0;
            if (c == 0) {
                if (ARM7i_ReadByte_02F97C0C(info.p24 + 4) & 1)
                    F16(s344, 0x8e) |= 1;
            }
            off = ARM7i_ReadByte_02F97C0C(info.p24 + 4) & 0xfe;
            base = off << 3;
            end = off + ARM7i_ReadByte_02F97C0C(info.p24 + 1) - 3;
            aid = F16(s344, 0x6a);
            if (aid >= off * 8 && aid <= end * 8) {
                u32 bit = aid - (u32)base;
                if (ARM7i_ReadByte_02F97C0C(info.p24 + 5 + (bit >> 3)) & (1 << (bit & 7))) {
                    F16(s344, 0x8e) |= 2;
                    ARM7i_02F9DEEC();
                }
            }
            if (F16(s17c, 0x20) == 0 && F16(s17c, 0x2c) == 0 && F16(s344, 0x8e) == 0)
                ARM7i_Set354_02F96BCC(1);
        }
        break;
    }
    }
    if (((struct Bits02F9F640*)(s31c + 0x1e))->b6)
        ARM7i_SendProbe_02F9ADC4(rx);
done:
    if (info.p1c != 0)
        ARM7i_02FA1904(info.h12, rx, info.p1c);
}
#endif

#if ARM7I_FUNCTION == 0x02f9ffe8
#define SHARED_PTR (*(u8**)0x0380fff4)
struct Info02F9FFE8 { u8* data; u16 h4; u16 h6; u16 len; u16 flags; u16 hc; u16 he; u16 h10; u16 h12; u16 h14; u16 h16; u16 h18; u16 h1a; u8* p1c; u8* p20; u8* p24; u8* p28; };
extern u8 data_02fca950[];
extern int ARM7i_EqualThreeHalfwords(const void* a, const void* b);
extern void func_037c7448(int value, void* dst, u32 size);
extern void func_037c74b4(int value, void* dst, u32 size);
extern void func_02fa0a28(struct Info02F9FFE8* info);
extern u8 ARM7i_ReadByte_02F97C0C(const u8* p);
extern u16* ARM7i_CopyThreeHalfwords(void* dst, const void* src);
extern void ARM7i_02F97BE0(u8* addr, u32 b);
extern void ARM7i_02F97A9C(void);
extern void func_037c072c(int a, int b);
void ARM7i_02F9FFE8(u8* rx, struct Info02F9FFE8* info)
{
    u8* w = SHARED_PTR;
    u8* s404 = w + 4 + 0x400;
    struct Info02F9FFE8 local;
    u8* bss;
    u8* rec;
    u32 i;
    u8* p;
    u32 n;
    u16 len;
    if (F16(w, 0x404) != 0x13)
        return;
    bss = FPTR(s404, 0x1c);
    p = FPTR(s404, 0x18) + 0x4e;
    for (i = 0; i < F16(FPTR(s404, 0x18), 0x4c); i++) {
        if (ARM7i_EqualThreeHalfwords(p, rx + 0x24)) {
            F16(bss, 6) |= (u16)(1 << i);
            return;
        }
        p += 6;
    }
    rec = bss + 0xa;
    for (i = 0; i < F16(bss, 8); i++) {
        if (ARM7i_EqualThreeHalfwords(rx + 0x24, rec + 4))
            return;
        rec += F16(rec, 0) * 2;
    }
    func_037c7448(0, rec, 0x40);
    len = F16(rx, 6);
    if (len <= 0xc)
        return;
    if (info == 0) {
        info = &local;
        func_037c74b4(0, info, sizeof(local));
        local.data = rx + 0x38;
        local.len = len - 0xc;
        local.flags = 3;
        local.hc = 0x38;
        local.h4 = F16(rx, 8);
        local.h6 = F16(rx, 0x36);
        func_02fa0a28(info);
    }
    if (info->p28 != 0) {
        F16(rec, 0x3c) = ARM7i_ReadByte_02F97C0C(info->p28 + 1) - 8;
        n = F16(rec, 0x3c);
    } else {
        n = info->h1a;
    }
    F16(rec, 0) = (n + 0x41) >> 1;
    if ((info->flags & 1) != 1 || F16(SHARED_PTR, 0x408) < F16(rec, 0))
        goto fail;
    F16(rec, 0x2c) = F16(rx, 0x36);
    ARM7i_CopyThreeHalfwords(rec + 4, rx + 0x24);
    F16(rec, 0x32) = F16(rx, 0x34);
    F16(rec, 2) = F16(rx, 0x12) & 0xff;
    if (info->p28 != 0) {
        for (i = 0; i < F16(rec, 0x3c); i++)
            ARM7i_02F97BE0(rec + 0x40 + i, ARM7i_ReadByte_02F97C0C(info->p28 + 0xa + i));
    } else {
        F16(rec, 0x3e) = info->h18;
        if (info->h18 != 0) {
            u8* q = rx + 0x38;
            u8* d = rec + 0x40;
            u32 m = 0;
            while (m < info->h18) {
                u8 id = ARM7i_ReadByte_02F97C0C(q);
                u8 l = ARM7i_ReadByte_02F97C0C(q + 1);
                if (id > 6 && q != info->p28) {
                    u32 c;
                    u32 cnt = l + 2;
                    for (c = 0; c < cnt; c++) {
                        ARM7i_02F97BE0(d, ARM7i_ReadByte_02F97C0C(q));
                        d++;
                        q++;
                    }
                    m++;
                } else {
                    q += l + 2;
                }
            }
        }
    }
    if (info->p1c != 0) {
        F16(rec, 0xa) = ARM7i_ReadByte_02F97C0C(info->p1c + 1);
        for (i = 0; i < F16(rec, 0xa); i++)
            ARM7i_02F97BE0(rec + 0xc + i, ARM7i_ReadByte_02F97C0C(info->p1c + 2 + i));
    } else {
        F16(rec, 0xa) = 0;
        for (i = 0; i < 0x20; i++)
            ARM7i_02F97BE0(rec + 0xc + i, 0);
    }
    F16(rec, 0x2e) = info->h14;
    F16(rec, 0x30) = info->h16;
    F16(rec, 0x36) = info->h12;
    if (info->p20 != 0)
        F16(rec, 0x38) = ARM7i_ReadByte_02F97C0C(info->p20 + 3);
    if (info->p24 != 0)
        F16(rec, 0x34) = ARM7i_ReadByte_02F97C0C(info->p24 + 3);
    F16(bss, 2) += F16(rec, 0);
    F16(bss, 8) += 1;
    F16(s404, 4) -= F16(rec, 0);
    if (F16(s404, 4) < 0x20) {
        ARM7i_02F97A9C();
        F16(s404, 0) = 0x15;
        func_037c072c(2, 0);
    }
    return;
fail:
    ARM7i_CopyThreeHalfwords(rec + 4, data_02fca950);
}
#endif

#if ARM7I_FUNCTION == 0x02fb8a4c
struct Ops02FB8A4C {
    u8 pad0[8];
    int (*release)(u8* vol, u32 cluster);
    u8 padC[4];
    int (*flush)(u32 drive);
};
struct Vol02FB8A4C {
    u8 pad0[0x34];
    u32 drive;
    u8 pad38[0x570 - 0x38];
    struct Ops02FB8A4C* ops;
};
extern int func_02fbae04(u8* name, u8* info);
extern int ARM7i_Set_02FBE3F0(u32 value);
extern u32 func_02fba2a4(u8* vol, u8* handle);
extern int func_02fb2810(u8* vol, u32 cluster);
extern void* ARM7i_Create_02FB9404(void);
extern void ARM7i_02FB954C(u8* entry);
extern u8* ARM7i_02FBE754(u8* file);
extern int func_02fb7184(u8* file, u8* handle, u8 mode, u32 cluster, u8* name, u8* info);
extern u32 func_02fb29dc(u8* vol, u32 cluster);
extern u8* func_030435f0(u8* vol, u32 sector);
extern u8* ARM7i_02FBD4EC(u8* vol, u32 sector);
extern void ARM7i_02FB8FEC(u8* entry, const u8* name, const u8* ext, u8 attr, u32 cluster, u32 size, u16* dt);
extern void ARM7i_02FB9078(u8* dst, const u8* src);
extern u32 func_02fba274(u8* vol, u8* file);
extern int func_02fbd68c(u8* buf);
extern void func_02fbd368(u8* buf);
extern void ARM7i_02FBD30C(u8* buf);
extern int ARM7i_02FB8F00(u8* file, int setAttr, int setTime);

#define RELEASE_FILE(file) do {                 \
    if ((file) != 0) {                          \
        ARM7i_02FB954C(FPTR(file, 4));          \
        ARM7i_02FBE754(file);                   \
    }                                           \
} while (0)

u8* ARM7I_02FB8A4C(u8* handle, u8* name, u8* info, u8 flags, u32 given)
{
    int ok = 1;
    u8* fd;
    u8* ent;
    u8 mode;
    u32 cluster;
    struct Vol02FB8A4C* vol;
    u32 isDir;
    u32 parent;
    u16 dt[2];
    u8 nm[4];
    u8 ext[4];
    u8 entry[100];

    if (handle == 0 || FPTR(handle, 0) == 0) {
        ARM7i_Set_02FBE3F0(0x67);
        return 0;
    }
    if (!func_02fbae04(name, info)) {
        ARM7i_Set_02FBE3F0(0xa);
        return 0;
    }
    vol = (struct Vol02FB8A4C*)FPTR(handle, 0);
    cluster = given;
    isDir = flags & 0x10;
    if (isDir && given == 0) {
        cluster = func_02fba2a4((u8*)vol, handle);
        if (cluster == 0) {
            ok = 0;
        } else if (!func_02fb2810((u8*)vol, cluster)) {
            vol->ops->release((u8*)vol, cluster);
            ok = 0;
        }
    }
    if (!ok)
        return 0;
    mode = flags;
    if (isDir)
        mode = 0;
    fd = ARM7i_Create_02FB9404();
    if (fd == 0)
        return 0;
    FPTR(fd, 0) = FPTR(handle, 0);
    if (!func_02fb7184(fd, handle, mode, cluster, name, info)) {
        if (cluster != 0 && given == 0)
            vol->ops->release((u8*)vol, cluster);
        RELEASE_FILE(fd);
        return 0;
    }
    if (isDir) {
        if (given != 0) {
            ent = func_030435f0((u8*)vol, func_02fb29dc((u8*)vol, given));
            if (ent == 0) {
                RELEASE_FILE(fd);
                return 0;
            }
        } else {
            ent = ARM7i_02FBD4EC((u8*)vol, func_02fb29dc((u8*)vol, cluster));
            if (ent == 0) {
                RELEASE_FILE(fd);
                vol->ops->release((u8*)vol, cluster);
                return 0;
            }
        }
        nm[0] = '.';
        nm[1] = 0;
        ext[0] = 0;
        dt[1] = F16(FPTR(fd, 4), 0x16);
        dt[0] = F16(FPTR(fd, 4), 0x18);
        ARM7i_02FB8FEC(entry, nm, ext, 0x10, cluster, 0, dt);
        ARM7i_02FB9078(ent + 0x1c, entry);
        parent = func_02fba274((u8*)vol, fd);
        nm[0] = '.';
        nm[1] = '.';
        nm[2] = 0;
        ext[0] = 0;
        ARM7i_02FB8FEC(entry, nm, ext, 0x10, parent, 0, dt);
        ARM7i_02FB9078(ent + 0x3c, entry);
        if (!func_02fbd68c(ent)) {
            func_02fbd368(ent);
            RELEASE_FILE(fd);
            if (given == 0)
                vol->ops->release((u8*)vol, cluster);
            return 0;
        }
        ARM7i_02FBD30C(ent);
        F8(FPTR(fd, 4), 0xb) = flags;
        if (!ARM7i_02FB8F00(fd, 0, 1)) {
            RELEASE_FILE(fd);
            if (given == 0)
                vol->ops->release((u8*)vol, cluster);
            return 0;
        }
    }
    if (vol->ops->flush(vol->drive))
        return fd;
    RELEASE_FILE(fd);
    return 0;
}
#undef RELEASE_FILE
#endif

#if ARM7I_FUNCTION == 0x02fba3d4
struct Geometry02FBA3D4 {
    u8 oem[8], pad8, sectorsPerCluster;
    u16 reserved;
    u8 fats, padD[3];
    u32 fatSize, hidden;
    u16 entries;
    u8 media, pad1B;
    u16 sectors, heads, cylinders;
    u8 drive, pad23;
    u32 serial;
    u8 label[12];
};
extern int ARM7i_02FB6BBC(int drive);
extern u8* func_02fbd434(void);
extern void func_02fbd48c(u8* block);
extern u8* ARM7i_FillBytes(u8* dst, u8 c, u32 size);
extern void ARM7i_02FB53AC(u8* dst, const u8* src, int size);
extern u8* ARM7i_WriteLittle16(u8* dst, signed long value);
extern u8* ARM7i_WriteLittle32(u8* dst, unsigned long value);
extern int ARM7i_Set_02FBE3F0(u32 error);
extern int func_02fb6f84(int drive, u32 sector, u8* src, u32 count, int flags);
extern const u8 data_02fcc044[];

int ARM7I_02FBA3D4(int drive, struct Geometry02FBA3D4* g, int flags)
{
    u8* block;
    u8* sector;
    u32 total, clusters, start;
    u16 i, j;
    if (flags)
        ARM7i_02FB6BBC(drive);
    int result = 0;
    block = func_02fbd434();
    if (!block)
        return 0;
    sector = block + 0x1c;
    ARM7i_FillBytes(sector, 0, 512);
    for (i = 0; i < g->reserved; i++) {
        if (!func_02fb6f84(drive, g->hidden + i, sector, 1, flags))
            goto done;
    }

    /* FAT32 boot sector. */
    ARM7i_FillBytes(sector, 0, 512);
    sector[0] = 0xe9;
    sector[1] = 0;
    sector[2] = 0;
    sector[64] = 0x80;
    sector[65] = 0;
    sector[66] = 0x29;
    ARM7i_02FB53AC(sector + 3, g->oem, 8);
    ARM7i_WriteLittle16(sector + 11, 512);
    sector[13] = g->sectorsPerCluster;
    ARM7i_WriteLittle16(sector + 14, g->reserved);
    ARM7i_WriteLittle16(sector + 17, g->entries);
    total = (u32)g->cylinders * g->sectors;
    total = total * g->heads - g->hidden;
    ARM7i_WriteLittle16(sector + 19, total > 0xffff ? 0 : (u16)total);
    if (!g->fatSize) {
        u32 n = (u32)g->sectorsPerCluster << 7;
        g->fatSize = (total + n) / (n + 1);
    }
    sector[21] = g->media;
    ARM7i_WriteLittle16(sector + 24, g->sectors);
    ARM7i_WriteLittle16(sector + 26, g->heads);
    ARM7i_WriteLittle32(sector + 28, g->hidden);
    sector[16] = g->fats;
    ARM7i_WriteLittle16(sector + 22, 0);
    ARM7i_WriteLittle32(sector + 36, g->fatSize);
    ARM7i_WriteLittle32(sector + 40, 0);
    ARM7i_WriteLittle32(sector + 44, 2);
    ARM7i_WriteLittle16(sector + 48, 1);
    ARM7i_WriteLittle16(sector + 50, 6);
    if (total > 0xffff)
        ARM7i_WriteLittle32(sector + 32, total);
    else
        ARM7i_WriteLittle32(sector + 32, 0);
    ARM7i_WriteLittle32(sector + 67, g->serial);
    ARM7i_02FB53AC(sector + 71, g->label, 11);
    ARM7i_02FB53AC(sector + 82, data_02fcc044, 8);
    ARM7i_WriteLittle16(sector + 510, 0xaa55);
    total -= g->fats * g->fatSize;
    total -= g->reserved;
    total -= (u32)g->entries >> 4;
    clusters = total / g->sectorsPerCluster;
    if ((int)(clusters << 3) > (int)(g->fatSize << 10)) {
        ARM7i_Set_02FBE3F0(9);
        goto done;
    }
    if (g->entries % 16) {
        ARM7i_Set_02FBE3F0(9);
        goto done;
    }
    if (!func_02fb6f84(drive, g->hidden, sector, 1, flags))
        goto done;

    /* FSInfo and its backup. */
    ARM7i_FillBytes(sector, 0, 512);
    ARM7i_WriteLittle32(sector, 0x41615252);
    ARM7i_WriteLittle32(sector + 484, 0x61417272);
    ARM7i_WriteLittle32(sector + 488, clusters - 1);
    ARM7i_WriteLittle32(sector + 492, 3);
    ARM7i_WriteLittle16(sector + 510, 0xaa55);
    if (!func_02fb6f84(drive, g->hidden + 7, sector, 1, flags))
        goto done;
    if (!func_02fb6f84(drive, g->hidden + 1, sector, 1, flags))
        goto done;

    for (i = 0; i < g->fats; i++) {
        ARM7i_FillBytes(sector, 0, 512);
        sector[0] = g->media;
        sector[1] = 0xff;
        sector[2] = 0xff;
        j = 12;
        while (j > 3u) {
            if (j % 4 == 0)
                sector[--j] = 0x0f;
            else
                sector[--j] = 0xff;
        }
        start = g->hidden + g->reserved + i * g->fatSize;
        for (j = 0; j < g->fatSize; j++) {
            if (!func_02fb6f84(drive, start, sector, 1, flags))
                goto done;
            start++;
            ARM7i_FillBytes(sector, 0, 512);
        }
    }
    start = g->hidden + g->reserved + g->fats * g->fatSize;
    ARM7i_FillBytes(sector, 0, 512);
    for (i = 0; i < g->sectorsPerCluster; i++) {
        if (!func_02fb6f84(drive, start + i, sector, 1, flags))
            goto done;
    }
    result = 1;
done:
    func_02fbd48c(block);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9dfe4
#define SHARED_PTR (*(u8**)0x0380fff4)
struct Bit0_02F9DFE4 { u16 b0 : 1; u16 rest : 15; };
extern u8 data_02fca940[];
extern int ARM7i_Rate_02F97470(void);
extern u16* ARM7i_CopyNineHalfwords(void* dst, const void* a, const void* b, const void* c);
extern void ARM7i_02F97BE0(u8* addr, u32 b);
extern u8 ARM7i_ReadByte_02F97C0C(const u8* p);
extern int func_02f9ee80(u8* p);
void ARM7i_02F9DFE4(void)
{
    u8* w = SHARED_PTR;
    u8* s31c = w + 0x31c;
    u8* s344 = w + 0x344;
    u32 i = 0;
    u32 zero = i;
    u8* hdr = FPTR(w, 0x4ac);
    u8* p;
    u8* body;
    u8* q;
    u32 v;
    F16(hdr, 0) = i;
    F16(hdr, 2) = i;
    F16(hdr, 4) = i;
    F16(hdr, 6) = i;
    F16(hdr, 8) = ARM7i_Rate_02F97470();
    F16(hdr, 0xc) = 0x80;
    F16(hdr, 0xe) = i;
    ARM7i_CopyNineHalfwords(hdr + 0x10, data_02fca940, s31c + 8, s31c + 8);
    F16(hdr, 0x22) = i;
    body = hdr + 0x24;
    F32(hdr, 0x24) = i;
    F32(body, 4) = i;
    F16(body, 8) = F16(s344, 0x6e);
    F16(body, 0xa) = F16(s344, 0x7c);
    p = body + 0xc;
    if (!((struct Bit0_02F9DFE4*)(s31c + 0x1e))->b0) {
        F16(s344, 0x92) = p - body;
        ARM7i_02F97BE0(p++, i);
        ARM7i_02F97BE0(p++, F16(s344, 0x1e) & 0xff);
        for (i = 0; i < F16(s344, 0x1e); i++) {
            ARM7i_02F97BE0(p, ARM7i_ReadByte_02F97C0C(s344 + 0x20 + i));
            p++;
        }
        ARM7i_02F97BE0(p + (-1 - i), i & 0xff);
    } else {
        F16(s344, 0x92) = i;
    }
    p += func_02f9ee80(p);
    ARM7i_02F97BE0(p++, 3);
    ARM7i_02F97BE0(p++, 1);
    ARM7i_02F97BE0(p++, F16(s344, 0x7a) & 0xff);
    F16(s344, 0x94) = p - body;
    REG16(0x04808084) = F16(s344, 0x94) + 2;
    ARM7i_02F97BE0(p++, 5);
    ARM7i_02F97BE0(p++, 5);
    ARM7i_02F97BE0(p++, zero);
    ARM7i_02F97BE0(p++, F16(s344, 0x74) & 0xff);
    ARM7i_02F97BE0(p++, zero);
    ARM7i_02F97BE0(p++, zero);
    ARM7i_02F97BE0(p++, zero);
    F16(s344, 0x96) = p - body;
    F16(s344, 0xa2) = F16(s344, 0x96) & 1;
    ARM7i_02F97BE0(p++, 0xdd);
    ARM7i_02F97BE0(p++, (F16(s344, 0xa0) + 8) & 0xff);
    ARM7i_02F97BE0(p++, zero);
    ARM7i_02F97BE0(p++, 9);
    ARM7i_02F97BE0(p++, 0xbf);
    ARM7i_02F97BE0(p++, zero);
    if (F16(s344, 0xe) == 1) {
        ARM7i_02F97BE0(p++, F16(s31c, 0x20) & 0xff);
        ARM7i_02F97BE0(p++, (F16(s31c, 0x20) >> 8) & 0xff);
    } else {
        ARM7i_02F97BE0(p++, 0xff);
        ARM7i_02F97BE0(p++, 0xff);
    }
    v = REG16(0x0380fff0);
    ARM7i_02F97BE0(p++, v & 0xff);
    ARM7i_02F97BE0(p++, (v >> 8) & 0xff);
    q = FPTR(s344, 0x9c);
    for (i = 0; i < F16(s344, 0xa0); i++) {
        ARM7i_02F97BE0(p, ARM7i_ReadByte_02F97C0C(q));
        p++;
        q++;
    }
    if (F16(s344, 0xa2) != 0) {
        q = FPTR(s344, 0x9c) + F16(s344, 0xa0) - 1;
        i = 0;
        if (i < F16(s344, 0xa0)) {
            for (; i < F16(s344, 0xa0); i++, q--)
                ARM7i_02F97BE0(q + 1, ARM7i_ReadByte_02F97C0C(q));
        }
    }
    if (F16(SHARED_PTR, 0x694) & 4) {
        u16* a = (u16*)((u32)(p + 3) & ~3);
        a[0] = 0xb6b8;
        a[1] = 0x1d46;
    }
    F16(s344, 0xa4) = zero;
    F16(hdr, 0xa) = (p + 0x1c) - body;
}
#endif

#if ARM7I_FUNCTION == 0x02f900dc
#define F64(p, o) (*(u64*)((u8*)(p) + (o)))
extern u8 data_02fce79c[];
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void ARM7i_SetRateC_02F88850(u32 value);
extern void ARM7i_SetRateD_02F8887C(u32 value);
int ARM7i_02F900DC(u8* req, u8* old)
{
    int e;
    int ret = 0;
    u32 flags = F32(req, 0);
    u8* st = FPTR(data_02fce79c, 0x550);
    u16 v;
    if ((u16)(F16(st, 0) + (u16)-9) <= 1) {
        if (flags & 0x2c00) {
            flags &= ~0x2c00;
            ret = 3;
        }
    }
    e = func_037c6ec0();
    if (old != 0) {
        F32(old, 0) = 0x3fff;
        F16(old, 4) = F16(st, 0x58);
        F16(old, 6) = F16(st, 0x5a);
        F16(old, 8) = F16(st, 0x5c);
        F16(old, 0xa) = F16(st, 0x30);
        F16(old, 0xc) = F16(st, 0x32);
        F16(old, 0xe) = F16(st, 0x44);
        F16(old, 0x10) = F16(st, 0x46);
        F16(old, 0x12) = F16(st, 0x40);
        F16(old, 0x14) = F16(st, 0x42);
        F16(old, 0x16) = F16(st, 0x98);
        F8(old, 0x18) = F16(st, 0x92);
        F8(old, 0x19) = F16(st, 0x94);
        F8(old, 0x1a) = F16(st, 0x9a);
        F8(old, 0x1b) = F16(st, 0x9c);
    }
    if (flags & 1) {
        v = F16(req, 4);
        if (v == 0)
            v = 0x10;
        F16(st, 0x58) = v;
        F16(st, 0x7c0) = v;
    }
    if (flags & 2) {
        v = F16(req, 6);
        if (v == 0)
            v = 0x10;
        F16(st, 0x5a) = v;
        F16(st, 0x7c2) = v;
        if (S16(st, 0x62) > v)
            F16(st, 0x62) = v;
    }
    if (flags & 4) {
        v = F16(req, 8);
        if (v == 0)
            v = 0x10;
        F16(st, 0x5c) = v;
        F16(st, 0x7c4) = v;
        if (S16(st, 0x62) > v)
            F16(st, 0x62) = v;
    }
    if (flags & 8) {
        if (F16(st, 0x34) < (u16)((F16(req, 0xa) + 1) & ~1))
            ret = 6;
        else
            ARM7i_SetRateC_02F88850(F16(req, 0xa));
    }
    if (flags & 0x10) {
        if ((u16)((F16(req, 0xc) + 1) & ~1) > 0x200)
            ret = 6;
        else
            ARM7i_SetRateD_02F8887C(F16(req, 0xc));
    }
    if (flags & 0x20) {
        v = F16(req, 0xe);
        if (v > 10000) {
            ret = 6;
        } else {
            F16(st, 0x44) = v;
            F64(st, 0x48) = (u64)v * 0x82ea / 64 / 1024;
        }
    }
    if (flags & 0x40) {
        v = F16(req, 0x10);
        if (v > 10000) {
            ret = 6;
        } else {
            F16(st, 0x46) = v;
            F64(st, 0x50) = (u64)v * 0x82ea / 64 / 1024;
        }
    }
    if (flags & 0x80) {
        if (F16(req, 0x12) <= 0xbe || (F16(req, 0x12) >= 0xdc && F16(req, 0x12) <= 0x106))
            F16(st, 0x40) = F16(req, 0x12);
        else
            ret = 6;
    }
    if (flags & 0x100) {
        if (F16(req, 0x14) <= 0xbe || (F16(req, 0x14) >= 0xdc && F16(req, 0x14) <= 0x106))
            F16(st, 0x42) = F16(req, 0x14);
        else
            ret = 6;
    }
    if (flags & 0x200) {
        v = F16(req, 0x16);
        F16(st, 0x98) = v;
        F16(st, 0x7ca) = v;
    }
    if (flags & 0x400)
        F16(st, 0x92) = F8(req, 0x18);
    if (flags & 0x800)
        F16(st, 0x94) = F8(req, 0x19);
    if (flags & 0x1000) {
        F16(st, 0x9a) = F8(req, 0x1a);
        F16(st, 0x7cc) = F16(st, 0x9a);
    }
    if (flags & 0x2000)
        F16(st, 0x9c) = F8(req, 0x1b);
    func_037c6ed4(e);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2c24
typedef u32 (*Rw02FC2C24)(u32 addr, u32 n, u32 sector);
extern u8 data_02fdd2a0[];
extern u8 data_02fcc1c4[];
extern u32 data_037fc4bc;
extern u32 func_037c6408(void);
extern void func_037c513c(u32 n);
extern void ARM7i_02FC0BC8(u16 v);
extern void func_037ddcb0(void);
extern void ARM7i_02FCC688(void);
extern void ARM7i_Call_02FC464C(void);
extern void ARM7i_02FC21E0(u32 v);
extern void ARM7i_Setup4804_02FC43FC(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
extern void ARM7i_02FC5498(void);
extern void func_02fc1534(int v);
#pragma always_inline on
static inline int Same02FC2C24(u32 res, u32 last, u32 stat, u32 laststat)
{
    if (res == last) {
        if (res == 0x800) {
            if (stat == laststat) {
                if (stat & 0x800000)
                    return 0;
                return 1;
            } else {
                return 0;
            }
        }
        if (res & 2)
            return 0;
        return 1;
    }
    return 0;
}
u32 ARM7i_02FC2C24(Rw02FC2C24 rw, u32 max, u8* req)
{
    u8* g = data_02fdd2a0;
    u32 result = 0;
    u32 stat;
    u32 addr = F32(req, 0);
    u32 sector = F32(req, 8);
    u32 lastres = 0;
    u32 laststat = 0;
    u32 done = 0;
    int retry;
    u32 fatal;
    u32 t;
    int k;
    u32 n;
    if (F32(g, 0x30) != 0 && (F32(req, 0x18) & 0x80)) {
        F32(g, 0x24) = F32(g, 0x24) * 0x10dcd + 0x3039;
        if ((F32(g, 0x24) & 0x1f0000) == 0x1f0000) {
            t = func_037c6408() * 0xfa00 / 0x82ea & 0xf;
            if (t < 2) {
                func_037c513c(t + 2);
                F32(g, 0x24) = func_037c6408() * 0xfa00 / 0x82ea;
            } else {
                func_037c513c(t);
            }
        }
    }
    ARM7i_02FC0BC8(F32(req, 0x1c));
    while (result == 0 && done < F32(req, 4)) {
        n = F32(req, 4) - done;
        if (max <= n)
            n = max;
        for (retry = 0; retry < 10; retry++) {
            F32(data_02fdd2a0, 0x34) = F32(req, 0x18);
            F32(data_02fdd2a0, 0x38) = sector;
            F32(data_02fdd2a0, 0x3c) = n;
            result = rw(addr, n, sector);
            stat = F32(FPTR(data_02fcc1c4, 8), 0x38);
            fatal = result & 0x80;
            if (fatal) {
                if (F16(data_02fcc1c4, 0) != 0xff)
                    func_037ddcb0();
                if (F16(data_02fcc1c4, 2) != 0xff)
                    func_037ddcb0();
                ARM7i_02FCC688();
            }
            if (result == 0 || fatal)
                break;
            if (retry != 0) {
                if (Same02FC2C24(result, lastres, stat, laststat))
                    break;
            }
            laststat = stat;
            lastres = result;
            if (F32(req, 0x1c) == 0x400) {
                for (k = 0; k < 10; k++) {
                    u32 s;
                    u16 m = F32(req, 0x1c);
                    u8* c = FPTR(data_02fcc1c4, 8);
                    F32(data_02fdd2a0, 0x2c) = 0;
                    F32(c, 0x34) = 0;
                    ARM7i_02FC0BC8(m);
                    ARM7i_Call_02FC464C();
                    ARM7i_02FC21E0(10);
                    ARM7i_Setup4804_02FC43FC();
                    ARM7i_Call67BC_02FC2258();
                    ARM7i_Clear4824Bit8_02FC4664();
                    s = F32(FPTR(data_02fcc1c4, 8), 0x34);
                    if (s == 0)
                        break;
                    if ((s & 8) && !(s & 2)) {
                        ARM7i_02FC5498();
                        goto next;
                    }
                }
                func_02fc1534(1);
            }
        }
next:
        done += n;
        sector += n;
        addr += n * data_037fc4bc;
    }
    return result;
}
#pragma always_inline reset
#endif

#if ARM7I_FUNCTION == 0x02f946c4
typedef void (*Cb02F946C4)(u8* msg);
extern u8 data_02fced30[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int ARM7i_02F90A8C(int v);
extern u16 ARM7i_02F9538C(u16 v);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* dst, int v, u32 n);
extern u8* ARM7i_02F90940(void);
extern void ARM7i_02F909A4(u8* m);
#pragma always_inline on
static inline void Fill02F946C4(u8* m, u8* ind)
{
    int total;
    F16(m, 4) = ARM7i_02F9538C(F16(ind, 0));
    func_037c7668(ind + 2, m + 6, 6);
    F16(m, 0x12) = F16(ind, 8);
    F8(m, 0x14) = F32(ind, 0xc);
    F8(m, 0x15) = F8(ind, 0x10);
    F8(m, 0x16) = F8(ind, 0x11);
    F8(m, 0x17) = F8(ind, 0x12);
    total = F8(ind, 0x10) + F8(ind, 0x11) + F8(ind, 0x12);
    if (total > 0) {
        func_037c7668(ind + 0x13, m + 0x18, total);
        if (F8(ind, 0x12) != 0) {
            u8* p = ind + 0x13 + F8(ind, 0x10) + F8(ind, 0x11);
            F16(m, 0xe) = (((p[5] << 8) & 0xff00) | p[4]) & 0x3fff;
        }
    }
}
int ARM7i_02F946C4(u8* ind, u32 len)
{
    u32 buf[0x80];
    Cb02F946C4 cb;
    u8* m;
    u8* g = data_02fced30;
    if (len < 0x14)
        return 0;
    func_037c5794(g + 0x22b0);
    if (F32(g, 0x22f0) == 1) {
        if (ARM7i_02F90A8C(0x18) == 1) {
            m = (u8*)buf;
            F16(m, 0) = 0x18;
            F16(m, 2) = 0;
            F16(m, 0x10) = 0;
            cb = (Cb02F946C4)FPTR(g, 0x22d8);
            Fill02F946C4(m, ind);
            if (cb != 0)
                cb(m);
        }
        func_037c57e8(g + 0x22b0);
        return 0;
    }
    func_037c57e8(g + 0x22b0);
    func_037c5794(g + 0x22b0);
    if (ARM7i_02F90A8C(8) == 0) {
        func_037c57e8(g + 0x22b0);
        return 0;
    }
    func_037c57e8(g + 0x22b0);
    func_037c5794(g + 0x2298);
    m = ARM7i_02F90940();
    if (m != 0) {
        func_037c75d4(m, 0, F8(ind, 0x10) + F8(ind, 0x11) + F8(ind, 0x12) + 0x18);
        F16(m, 0) = 8;
        F16(m, 2) = 0;
        Fill02F946C4(m, ind);
        F32(g, 0x3c78) = 0;
        F16(FPTR(g, 0x22d4), 0x24) = 4;
        ARM7i_02F909A4(m);
    }
    func_037c57e8(g + 0x2298);
    return 0;
}
#pragma always_inline reset
#endif

#if ARM7I_FUNCTION == 0x02f9e9a8
#define SHARED_PTR (*(u8**)0x0380fff4)
extern int ARM7i_02F9E438(void);
extern u8* func_037c0a00(void* pool, u32 size);
extern void ARM7i_02F97F2C(int bits);
extern void ARM7i_02F9ED5C(u8* dst, u32 a);
extern u32 ARM7i_02F9EE10(u8* p);
extern u32 ARM7i_02F9EE80(u8* p);
extern void ARM7i_02F97BE0(u32 addr, u32 b);
extern u8 ARM7i_ReadByte_02F97C0C(const void* p);
struct Buf02F9E9A8 { u8 h[0xc]; u16 fc; u8 pad[0x48 - 0xe]; u8 body[]; };
#pragma always_inline on
static inline u32 Vendor02F9E9A8(u32 p)
{
    u8* s344 = SHARED_PTR + 0x344;
    u8* s31c = SHARED_PTR + 0x31c;
    u32 k = 0;
    u32 v;
    ARM7i_02F97BE0(p + k, 0xdd);
    k++;
    ARM7i_02F97BE0(p + k, (F16(SHARED_PTR, 0x3e4) + 8) & 0xff);
    k++;
    ARM7i_02F97BE0(p + k, 0);
    k++;
    ARM7i_02F97BE0(p + k, 9);
    k++;
    ARM7i_02F97BE0(p + k, 0xbf);
    k++;
    ARM7i_02F97BE0(p + k, 0);
    k++;
    ARM7i_02F97BE0(p + k, F16(s31c, 0x20) & 0xff);
    k++;
    ARM7i_02F97BE0(p + k, (F16(s31c, 0x20) >> 8) & 0xff);
    k++;
    v = REG16(0x0380fff0);
    ARM7i_02F97BE0(p + k, v & 0xff);
    k++;
    ARM7i_02F97BE0(p + k, (v >> 8) & 0xff);
    k++;
    if (F16(s344, 0xa0) != 0) {
        u32 j;
        u8* src = FPTR(s344, 0x9c);
        if (F16(s344, 0xa2) & 1)
            src++;
        for (j = 0; j < F16(s344, 0xa0); j++) {
            ARM7i_02F97BE0(p + k, ARM7i_ReadByte_02F97C0C(src));
            k++;
            src++;
        }
    }
    return k;
}
u8* ARM7I_02F9E9A8(u32 a)
{
    u8* s344 = SHARED_PTR + 0x344;
    struct Buf02F9E9A8* buf;
    u32 len;
    u8* p;
    if (ARM7i_02F9E438() == 0)
        return 0;
    buf = (struct Buf02F9E9A8*)func_037c0a00(SHARED_PTR + 0x188, F16(s344, 0xa0) + 0x78);
    if (buf == 0) {
        ARM7i_02F97F2C(2);
        return (u8*)buf;
    }
    u8* frame = (u8*)buf + 0x10;
    buf->fc = 0xffff;
    ARM7i_02F9ED5C(frame, a);
    F16(buf, 0x44) = F16(s344, 0x6e);
    F16(buf, 0x46) = F16(s344, 0x7c);
    len = ARM7i_02F9EE10(buf->body);
    len += ARM7i_02F9EE80(buf->body + len);
    p = buf->body + len;
    ARM7i_02F97BE0((u32)p, 3);
    ARM7i_02F97BE0((u32)p + 1, 1);
    ARM7i_02F97BE0((u32)p + 2, F16(SHARED_PTR, 0x3be) & 0xff);
    len += 3;
    len += Vendor02F9E9A8((u32)(buf->body + len));
    F16(frame, 6) = len + 0xc;
    F16(frame, 0x12) = F16(frame, 6) + 0x1c;
    F16(frame, 0x14) = 0x50;
    return frame;
}
#pragma always_inline reset
#endif
