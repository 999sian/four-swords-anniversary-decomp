#include "native_recovered_network.h"
/* ARM7i partition 18 functions, written from the ROM disassembly. */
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

#if ARM7I_FUNCTION == 0x02f8cc78
extern u8 data_02fce79c[];
extern int func_02f8f028(u32 state, u32 value, u32 size, u32 valid,
                         u32 offset, u32 mask, u32 length, u32 flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8CC78(u8* req, u32 mask) {
    u8* state = FPTR(data_02fce79c, 0x550);
    u8* cfg = state + 0x100;
    u32 valid = F32(req, 12);
    u16 bits = F16(cfg, 0x82);
    u16 status;
    u16* msg;
    if (F16(cfg, 0x88) == 0) {
        status = 3;
    } else {
        if (F32(state, 12) != 0) valid = 1;
        if ((valid & bits) == 0) {
            status = 0;
        } else {
            status = (u16)func_02f8f028(bits, F32(req, 20), F32(req, 16),
                                        valid, F32(req, 4), mask,
                                        F32(req, 24), F32(req, 28));
        }
    }
    if (status == 2) return;
    msg = func_037dd618();
    msg[0] = 129;
    msg[1] = status;
    msg[4] = 20;
    msg[5] = F16(req, 16);
    msg[6] = (u16)valid;
    msg[7] = status == 10 ? (u16)(valid & bits) : 0;
    msg[8] = 0;
    msg[10] = F16(req, 4);
    msg[12] = (u16)mask;
    msg[13] = 0xffff;
    msg[14] = F16(req, 24);
    msg[16] = F16(req, 28);
    if (F16(cfg, 0x88) == 0) msg[18] = F16(state, 0x30);
    else msg[18] = F16(state, 0x32);
    if (F16(cfg, 0x88) != 0) msg[19] = F16(state, 0x30);
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8c7a8
extern u8 data_02fce79c[];
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8C7A8(int mode, u16 b, u8* src) {
    u16* m;
    u8* w = FPTR(data_02fce79c, 0x550);
    m = func_037dd618();
    m[1] = 0;
    if (mode != 0) {
        m[0] = 8;
        m[4] = 26;
        m[9] = 0xf001;
        m[8] = b;
        func_037c7668(src, m + 5, 6);
        m[22] = F16(w, 48);
        m[23] = F16(w, 50);
    } else {
        m[0] = 12;
        m[4] = 26;
        m[6] = 0xf001;
        m[5] = F16(w, 0x188);
        func_037c7668(src, m + 8, 6);
        m[11] = F16(w, 48);
        m[12] = F16(w, 50);
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8c86c
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8C86C(u16 a, u16 b, u16 c, u16 d) {
    u16* msg = func_037dd618();
    msg[0] = 13; msg[1] = 1; msg[2] = a; msg[3] = b; msg[4] = c; msg[5] = d;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d3b4
extern u8* func_02f8a628(void* buf, u16 a);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D3B4(u8* req) {
    u8 buf[512];
    u16* m;
    u16 st = F16(func_02f8a628(buf, (u16)F32(req, 4)), 4);
    if (st != 0) {
        m = func_037dd618();
        m[0] = 25; m[1] = 1; m[2] = 0x215; m[3] = st;
    } else {
        m = func_037dd618();
        m[0] = 25; m[1] = 0;
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8dce8
extern u8 data_02fce79c[];
extern u8 data_037e543c[];
extern void func_02f8dc30(void* arg);
extern void func_037c6a74(void* a, int b, int c, void (*cb)(void*), void* arg);
extern void func_02f8dd34(void);
void ARM7i_02F8DCE8(void) {
    if (F32(FPTR(data_02fce79c, 0x550), 12) == 1) {
        func_037c6a74(data_037e543c, 203, 263, func_02f8dc30, (void*)3);
        func_02f8dd34();
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8dd34
extern u8 data_02fce79c[];
extern u8 data_02fcd79c[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern u32* func_02f88724(void);
extern int func_037c5540(void* q, void* msg, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8DD34(void) {
    u8* g = data_02fcd79c;
    u8* w = FPTR(data_02fce79c, 0x550);
    u32 s = func_037c6ec0();
    u32* m;
    u16* msg;
    int r;
    if (F16(w, 0xce) == 1) { func_037c6ed4(s); return; }
    F16(w, 0xce) = 1;
    func_037c6ed4(s);
    m = func_02f88724();
    if (m == 0) {
        r = 0;
    } else {
        *m = 28;
        r = func_037c5540(g + 0x88, m, 0);
    }
    if (r == 0) {
        F16(w, 0xce) = 0;
        if (F32(g, 0x154c) != 0) {
            msg = func_037dd618();
            msg[0] = 128;
            msg[1] = 8;
            msg[2] = 22;
            msg[3] = 28;
            func_037dd5cc(msg);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8dff4
struct Ent2f8 { u16 next; u8 pad[30]; };
struct W2f8 { u8 pad[0x2f8]; struct Ent2f8 e[32]; u16 head; u16 tail; u16 x[4][2]; u16 y[4][2]; u8 mutex[4]; };
extern u8 data_02fce79c[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_037c7448(u32 v, void* dst, u32 n);
void ARM7i_02F8DFF4(void) {
    u16 i;
    struct W2f8* w = (struct W2f8*)FPTR(data_02fce79c, 0x550);
    func_037c5794(w->mutex);
    i = 0;
    func_037c7448(i, w->e, 0x400);
    for (; i < 31; i++) w->e[i].next = i + 1;
    w->e[i].next = 0xffff;
    w->head = 0;
    w->tail = i;
    for (i = 0; i < 4; i++) {
        w->y[i][0] = 0xffff;
        w->y[i][1] = 0xffff;
        w->x[i][0] = 0xffff;
        w->x[i][1] = 0xffff;
    }
    func_037c57e8(w->mutex);
}
#endif

#if ARM7I_FUNCTION == 0x02f8f984
extern u8 data_02fce79c[];
extern void func_02f8834c(u8* dst, u8* src);
extern u8* func_02f8a730(u8* buf, u16 n, u8* src);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8F984(u8* req) {
    u8 buf2[512];
    u8 buf[128];
    u8* w = FPTR(data_02fce79c, 0x550);
    u8* res;
    u16* m;
    F16(w, 0xf6) = F32(req, 4);
    func_02f8834c(buf, w + 0xe8);
    res = func_02f8a730(buf2, (u16)(F16(w, 0xec) + 16), buf);
    m = func_037dd618();
    m[0] = 33;
    if (F16(res, 4) == 0) {
        m[1] = 0;
    } else {
        m[1] = 1;
        m[2] = 0x245;
        m[3] = F16(res, 4);
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8fa14
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u8* func_02f89f78(u8* buf, u8* key, u32 n);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8FA14(u8* req) {
    u8 key[8];
    u8 buf[512];
    int i;
    u8* res;
    u16* m;
    func_037c7668(req + 4, key, 6);
    for (i = 0; i < 2; i++) {
        res = func_02f89f78(buf, key, 19);
        if (F16(res, 4) == 0) break;
        if (F16(res, 4) != 7 && F16(res, 4) != 12) break;
    }
    m = func_037dd618();
    m[0] = 34;
    if (F16(res, 4) == 0) {
        m[1] = 0;
    } else {
        m[1] = 1;
        m[2] = 5;
        m[3] = F16(res, 4);
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8fd44
extern u8 data_02fce79c[];
extern void func_02fcc650(int a);
extern int func_02f8fde4(u16* a, u16* b);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8FD44(void) {
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* m;
    u16 a, b;
    if (F16(w, 0) != 1) {
        m = func_037dd618();
        m[0] = 5;
        m[1] = 3;
    } else {
        func_02fcc650(0);
        if (func_02f8fde4(&a, &b) == 0) {
            func_02fcc650(1);
            m = func_037dd618();
            m[0] = 5;
            m[1] = 1;
            m[2] = a;
            m[3] = b;
        } else {
            F16(w, 0) = 2;
            m = func_037dd618();
            m[0] = 5;
            m[1] = 0;
        }
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f9007c
extern u16 func_02f900dc(u8* p, u8* out);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern void func_037c7668(const void* src, void* dst, u32 n);
void ARM7i_02F9007C(u8* p) {
    u8 buf[28];
    u16 st = func_02f900dc(p + 4, buf);
    u16* m = func_037dd618();
    m[0] = 35;
    m[1] = st;
    F32(m, 4) = F32(p, 4);
    func_037c7668(buf, m + 4, 28);
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f90a38
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
void ARM7i_02F90A38(u32 i) {
    u8* g = data_02fced30;
    if (FPTR(data_02fd0d30, 0x2d4) != 0) {
        func_037c5794(g + 0x22b0);
        FPTR(g, 0x22d4)[i] = 0;
        func_037c57e8(g + 0x22b0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f92e98
struct Mac6 { u8 b[6]; };
extern u8 data_02fced30[];
extern struct Mac6 data_02fca800;
extern struct Mac6 data_02fca808;
extern void func_037c5540(void* q, void* msg, int flags);
extern u8* func_03041430(u32 n);
extern void func_03041614(u8* p, u32 n);
extern u8* func_0304177c(u8* p);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_02f944a8(u32 a, u8* pk);
void ARM7i_02F92E98(u32* m) {
    struct Mac6 a;
    struct Mac6 b;
    u16 n = m[3];
    void* arg = (void*)m[1];
    u8* g = data_02fced30;
    int i;
    u8* pk;
    if (n <= 2) {
        func_037c5540(g + 0x3918 + n * 0x120, arg, 0);
        return;
    }
    a = data_02fca800;
    b = data_02fca808;
    for (i = 0; i < n && i < 16; i++) {
        pk = func_03041430(142);
        func_03041614(pk, 142);
        func_037c7668(&b, func_0304177c(pk), 6);
        func_037c7668(&a, func_0304177c(pk) + 6, 6);
        func_0304177c(pk)[12] = 8;
        func_0304177c(pk)[13] = 0;
        func_037c75d4(func_0304177c(pk) + 14, 0xaa, 128);
        func_02f944a8(F32(FPTR(g + 0x2000, 0x2d4), 40), pk);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f92fec
u16 ARM7i_02F92FEC(u8* p) {
    u16 v = ((p[12] << 8) & 0xff00) | p[13];
    if (v <= 0x5f2) v = ((p[20] << 8) & 0xff00) | p[21];
    return v;
}
#endif

#if ARM7I_FUNCTION == 0x02f93254
struct G3254 { u8 pad[0x2298]; u8 mutex[0x58]; u32 active; u8 pad2[0x20]; u32 mode; u32 a; u32 b; u32 c; u32 d; u8 data[0x40]; u32 e; u32 f; };
extern struct G3254 data_02fced30;
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_02f90a38(u32 i);
extern u16* func_02f90940(void);
extern void func_02f909a4(void);
void ARM7i_02F93254(u16* m) {
    struct G3254* g = &data_02fced30;
    u16* r;
    switch (m[1]) {
    case 4: g->mode = 1; g->b = 8; g->c = 8; break;
    case 5: g->mode = 2; g->b = 8; g->c = 8; break;
    case 6: g->mode = 1; g->b = 16; g->c = 16; break;
    case 7: g->mode = 2; g->b = 16; g->c = 16; break;
    }
    g->a = 2;
    g->d = 1;
    g->e = 0;
    g->f = 0;
    func_037c7668(m + 2, g->data, 32);
    g->active = 1;
    func_037c5794(g->mutex);
    func_02f90a38(18);
    r = func_02f90940();
    if (r != 0) {
        r[0] = 18;
        r[1] = 0;
        func_02f909a4();
    }
    func_037c57e8(g->mutex);
}
#endif

#if ARM7I_FUNCTION == 0x02f9443c
extern u8 data_02fced30[];
extern u32* func_02f94580(int a);
extern int func_037c5540(void* q, void* msg, int flags);
int ARM7i_02F9443C(int a, u32 b) {
    u8* g = data_02fced30;
    u32* m = func_02f94580(a);
    if (m == 0) return -1;
    m[0] = 3;
    m[1] = b;
    m[2] = 0;
    if (func_037c5540(g + 0x21f8, m, 0) == 0)
        func_037c5540(g + 0x35f4, m, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97598
extern void func_037c7448(u32 v, void* dst, u32 n);
extern void func_02fa1b90(u32 id, int a, void* p);
void ARM7i_02F97598(void) {
    u8* p = SHARED_PTR + 0x5fc;
    func_037c7448(0, p, 16);
    func_02fa1b90(0x40, 1, p);
    func_02fa1b90(0x41, 1, p + 2);
    func_02fa1b90(0x42, 1, p + 4);
    func_02fa1b90(0x43, 1, p + 6);
}
#endif

#if ARM7I_FUNCTION == 0x02f97828
extern int func_037c6598(void);
extern void func_037c65a8(void* p);
void ARM7i_02F97828(void) {
    u8* s = SHARED_PTR;
    if (func_037c6598() == 0) { F16(s, 0x33e) |= 0x40; return; }
    func_037c65a8(s + 0x60c);
    func_037c65a8(s + 0x638);
    func_037c65a8(s + 0x664);
}
#endif

#if ARM7I_FUNCTION == 0x02f979c4
extern void func_037c67bc(void* alarm);
extern void func_037c66d8(void* alarm, unsigned long long ticks, void (*cb)(void), void* arg);
void ARM7i_02F979C4(u32 ms, void (*cb)(void)) {
    func_037c67bc(SHARED_PTR + 0x638);
    func_037c66d8(SHARED_PTR + 0x638, ((unsigned long long)ms * 0x82ea) >> 6, cb, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f97b58
extern void func_037c7460(void* dst, const void* src, u32 n);
void ARM7i_02F97B58(u8* src, u8* hdr, u8* data, u32 len) {
    func_037c7460(hdr, src, 36);
    if (len != 0) func_037c7460(data, src + 36, (len + 1) & ~1);
}
#endif

#if ARM7I_FUNCTION == 0x02f97cac
extern u16 data_02fca900[];
u16 ARM7i_02F97CAC(int data, u16 crc) {
    u16 t;
    t = (crc >> 4) & 0xfff;
    crc = data_02fca900[crc & 0xf] ^ t ^ data_02fca900[data & 0xf];
    t = (crc >> 4) & 0xfff;
    crc = data_02fca900[crc & 0xf] ^ t ^ data_02fca900[(data >> 4) & 0xf];
    return crc;
}
#endif

#if ARM7I_FUNCTION == 0x02f97e34
extern int func_02f97d2c(u8* t);
extern void func_02f97dac(void);
extern void func_02f9dfe4(void);
extern void func_02f97de8(u8* t);
extern void func_02f9ed04(u32 a);
void ARM7i_02F97E34(void) {
    u8* s = SHARED_PTR;
    u16 st = F16(s + 0x300, 0x50);
    u8* q = s + 0x344;
    u8* t = s + 0x42c;
    switch (st) {
    case 1:
        if (func_02f97d2c(t + 120)) { func_02f97dac(); func_02f9dfe4(); }
        if (func_02f97d2c(t + 40)) func_02f97de8(t + 40);
        break;
    case 2:
        func_02f97d2c(t + 100);
        if (func_02f97d2c(t + 40)) {
            if (F16(t, 40)) func_02f97dac();
            func_02f9ed04(F16(q, 106));
            F16(q, 184)++;
        }
        break;
    }
    if (func_02f97d2c(t + 20)) func_02f97de8(t + 20);
    if (func_02f97d2c(t)) func_02f97de8(t);
    if (REG16(0x04808004) == 0) REG16(0x04808004) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f98ce4
void ARM7i_02F98CE4(int i, u16 v) { F16(FPTR(SHARED_PTR, 0x31c) + i * 28, 20) = v; }
#endif

#if ARM7I_FUNCTION == 0x02f98f38
int ARM7i_02F98F38(int i) { return (F16(FPTR(SHARED_PTR, 0x31c) + i * 28, 16) & 2) ? 20 : 10; }
#endif

#if ARM7I_FUNCTION == 0x02f98f64
u16 ARM7i_02F98F64(int i) { return F16(FPTR(SHARED_PTR, 0x31c) + i * 28, 2); }
#endif

#if ARM7I_FUNCTION == 0x02f98fa4
extern int func_02f98e78(u32 idx);
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 s);
extern u8 func_02f97c0c(u8* p);
extern void func_02f97be0(u8* p, u32 v);
extern u16 func_02f98f64(u32 idx);
void ARM7i_02F98FA4(u32 idx) {
u8* s;
u8* p;
u32 st;
u32 a;
    if (func_02f98e78(idx) != 0x40) return;
    s = SHARED_PTR;
    if (F16(s + 0x500, 0x38) & (1 << idx)) return;
    p = (u8*)(F16(s + 0x300, 0xd8) + 0x0480425c);
    st = func_037c43d4(0x1000000);
    if (idx == 0) {
        func_02f97be0(p + 4, (u8)(func_02f97c0c(p + 4) | 1));
    } else {
        a = func_02f98f64(idx);
        p = p + 5 + (a >> 3);
        func_02f97be0(p, (u8)(func_02f97c0c(p) | (1 << (a & 7))));
    }
    func_037c4364(st);
}
#endif

#if ARM7I_FUNCTION == 0x02f992a4
extern void func_02f9db54(int i);
void ARM7i_02F992A4(int i) {
    func_02f9db54(i);
    F16(FPTR(SHARED_PTR, 0x31c), i * 28) = 0;
    F16(SHARED_PTR, 0x530)--;
}
#endif

#if ARM7I_FUNCTION == 0x02f992ec
extern u8 data_02fca940[];
extern void func_037c7448(u32 v, void* dst, u32 n);
extern void func_02f9940c(u32 idx, void* p);
extern void func_02f98ad8(u32 a, u32 b);
void ARM7i_02F992EC(void) {
    u16 n = F16(SHARED_PTR + 0x300, 0x22);
    u8* arr = FPTR(SHARED_PTR, 0x31c);
    u32 i;
    func_037c7448(0, arr, n * 28);
    func_037c7448(0, SHARED_PTR + 0x530, 16);
    F16(arr, 26) = 0xffff;
    for (i = 1; i < n; i++) F16(arr + i * 28, 26) = 0xffff;
    func_02f9940c(0, data_02fca940);
    func_02f98ad8(0, 64);
}
#endif

#if ARM7I_FUNCTION == 0x02f9940c
extern void func_037c7448(u32 v, void* dst, u32 n);
extern void func_02f98bdc(u16 idx, int a);
extern void func_02f96fdc(void* dst, void* src);
extern void func_02f98ad8(u16 idx, u32 b);
void ARM7i_02F9940C(u32 idx, u16* p) {
    u8* e = FPTR(SHARED_PTR, 0x31c) + idx * 28;
    if (F16(e, 0) == 0) F16(SHARED_PTR, 0x530)++;
    func_037c7448(0, e, 26);
    F16(SHARED_PTR, 0x538) &= ~(1 << idx);
    func_02f98bdc(idx, 0);
    F16(SHARED_PTR, 0x534) |= (u16)(1 << idx);
    func_02f96fdc(e + 4, p);
    F16(e, 20) = 0xffff;
    F16(e, 16) = F16(SHARED_PTR + 0x300, 0xa6);
    F16(e, 24) = F16(e, 26);
    func_02f98ad8(idx, 32);
}
#endif

#if ARM7I_FUNCTION == 0x02f99f94
extern u8 func_02f97c0c(u8* p);
extern int func_02f9739c(void);
extern void func_02f9a6ac(void);
int ARM7i_02F99F94(u8* req, u16* out) {
    u8* w = SHARED_PTR + 4 + 0x400;
    u32 i;
    out[1] = 18;
    if (F16(SHARED_PTR + 0x300, 0x4c) != 0x20) return 1;
    if (F16(req, 18) > 3) return 5;
    if (F16(req, 20) > 63) return 5;
    if (F16(req, 22) == 0) return 5;
    if (F16(req, 22) > 1000) return 5;
    for (i = 0; i < 16; i++) {
        if (func_02f97c0c(req + 24 + i) == 0) break;
        if (func_02f9739c() == 0) return 5;
    }
    if (i == 0) return 5;
    FP(w, 24) = req;
    FP(w, 28) = out;
    F16(w, 0) = 128;
    out[2] = 128;
    func_02f9a6ac();
    return 128;
}
#endif

#if ARM7I_FUNCTION == 0x02f9a578
struct W404 { u16 state; u16 pad; u32 cnt; u32 sum; u16 fc; u16 fe; u16 f10; u16 f12; u16 idx; u16 status; u8* req; u8* out; };
extern void func_037c072c(int a, int b);
void ARM7i_02F9A578(void) {
    u8* s = SHARED_PTR;
    struct W404* w = (struct W404*)(s + 4 + 0x400);
    F16(w->out, 4) = 7;
    w->state = 0x53;
    func_037c072c(2, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02f9a6ac
struct Out404 { u16 a; u16 b; u16 status; u16 c; u16 vals[16]; };
struct W404 { u16 state; u16 pad; u32 cnt; u32 sum; u16 fc; u16 fe; u16 f10; u16 f12; u16 idx; u16 status; u8* req; struct Out404* out; };
extern u16 func_02f974bc(int a);
extern void func_02f974e0(int a, u16 v);
extern void func_02f96248(u16 a, u16 b);
extern u8 func_02f97c0c(u8* p);
extern int func_02fa1ab4(int a);
extern void func_02f96830(u16 c, int a);
extern void func_037c0f5c(void);
extern void func_02f96bf8(u32 v);
extern void func_02f979c4(u16 t, void (*cb)(void));
extern void func_02f9a904(void);
extern void func_037c12a0(void);
extern void func_02f9a950(void);
extern void func_037c072c(int a, int b);
void ARM7i_02F9A6AC(void) {
    u8* s = SHARED_PTR;
    u8* q = s + 0x344;
    struct W404* w = (struct W404*)(s + 4 + 0x400);
    u32 c;
    u32 pct;
    u32 i;
    switch (F16(s + 0x400, 4)) {
    case 0x80:
        w->idx = 0;
        w->fe = func_02f974bc(19);
        w->f10 = func_02f974bc(53);
        func_02f96248(F16(w->req, 18), F16(w->req, 20));
        F16(q, 12) = 4;
        w->status = 0;
    case 0x81:
        w->cnt = 0;
        w->sum = 0;
        c = func_02f97c0c(w->req + 24 + w->idx);
        if (c == 0 || w->idx >= 16) {
            w->state = 0x84;
            break;
        }
        if (func_02fa1ab4(0) != 0) {
            w->status = 14;
            w->state = 0x84;
            break;
        }
        if (w->state == 0x80) {
            func_02f96830(c, 0);
            func_037c0f5c();
            w->fc = REG16(0x04808040);
            func_02f96bf8(0x8000);
        } else {
            func_02f96830(c, 0);
        }
        w->state = 0x82;
        func_02f979c4(F16(w->req, 22), func_02f9a904);
    case 0x82:
        w->cnt++;
        if (REG16(0x0480819c) & 1) w->sum += 100;
        break;
    case 0x83:
        c = func_02f97c0c(w->req + 24 + w->idx);
        pct = 0;
        if (w->cnt != 0 && w->sum != 0) {
            pct = w->sum / w->cnt + 1;
            if (pct > 100) pct = 100;
        }
        w->out->vals[w->idx] = c | (pct << 8);
        w->idx++;
        w->state = 0x81;
        break;
    case 0x84:
        func_037c12a0();
        F16(q, 12) = F16(SHARED_PTR + 0x300, 0x2e);
        func_02f974e0(19, w->fe);
        func_02f974e0(53, w->f10);
        func_02f96bf8(w->fc);
        w->out->status = w->status;
        w->state = 0;
        for (i = w->idx; i < 16; i++) w->out->vals[i] = 0;
        func_02f9a950();
        break;
    }
    if (w->state != 0) func_037c072c(2, 5);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b1ac
extern void func_02f9607c(u16 a, int b);
void ARM7i_02F9B1AC(u8* req, u16* out) { out[1] = 1; func_02f9607c(F16(req, 16), 0); }
#endif

#if ARM7I_FUNCTION == 0x02f9b1e0
extern void func_02f96164(u16 a);
void ARM7i_02F9B1E0(u8* req, u16* out) { out[1] = 1; func_02f96164(F16(req, 16)); }
#endif

#if ARM7I_FUNCTION == 0x02f9b25c
struct Ent28 { u16 used; u8 pad[22]; u16 f24; u16 f26; };
struct Req25c { u8 pad[16]; u16 idx; u16 v; u16 w; };
extern void func_02f96d30(void);
int ARM7i_02F9B25C(struct Req25c* req, u16* out) {
    struct Ent28* arr = (struct Ent28*)FPTR(SHARED_PTR, 0x31c);
    u32 i;
    u16 idx;
    out[1] = 1;
    idx = req->idx;
    if (idx >= F16(SHARED_PTR + 0x300, 0x22) && idx != 0xffff) return 5;
    if (req->w > 63 && req->w != 0xffff) return 5;
    if (idx == 0xffff) {
        for (i = 1; i < F16(SHARED_PTR + 0x300, 0x22); i++) {
            arr[i].f26 = req->v;
            if (arr[i].f24 != 0) arr[i].f24 = req->v;
        }
    } else if (idx != 0) {
        arr[idx].f26 = req->v;
        if (arr[req->idx].f24 != 0) arr[req->idx].f24 = req->v;
    }
    if (req->w != 0) func_02f96d30();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b780
extern void func_02f96fdc(void* dst, void* src);
int ARM7i_02F9B780(u8* req, u16* out) { out[1] = 4; func_02f96fdc(out + 3, SHARED_PTR + 0x324); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9b810
int ARM7i_02F9B810(u8* req, u16* out) { out[1] = 2; out[3] = F16(SHARED_PTR + 0x300, 0x2e); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9b8e0
struct Flags3a { u16 b0 : 1; u16 b1 : 1; u16 rest : 14; };
int ARM7i_02F9B8E0(u8* req, u16* out) { out[1] = 2; out[3] = ((struct Flags3a*)(SHARED_PTR + 0x33a))->b1; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9bb38
struct Flags3a { u16 lo : 7; u16 b7 : 1; u16 rest : 8; };
int ARM7i_02F9BB38(u8* req, u16* out) {
    out[1] = 2;
    if (F16(SHARED_PTR + 0x300, 0x4c) < 16) return 1;
    out[3] = ((struct Flags3a*)(SHARED_PTR + 0x300 + 0x3a))->b7;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bc54
int ARM7i_02F9BC54(u8* req, u16* out) { out[1] = 2; out[3] = F16(SHARED_PTR + 0x300, 0xb8); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f9beb0
extern void func_02f97078(void);
int ARM7i_02F9BEB0(u8* req, u16* out) {
    if (F16(SHARED_PTR + 0x300, 0x4c) == 0) return 1;
    out[1] = 1; func_02f97078(); return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bee8
extern u8 data_02fcaeb8[];
extern void func_037c7460(const void* a, void* b, u32 n);
extern u16 func_02f974bc(int a);
extern u16 func_02f97530(void);
int ARM7i_02F9BEE8(u8* req, u16* out) {
    u16 v;
    out[1] = 9;
    func_037c7460(data_02fcaeb8, out + 3, 8);
    out[7] = REG16(0x04808000);
    if (!(F16(SHARED_PTR + 0x600, 0x94) & 0x8000)) {
        out[8] = 109;
        out[9] = 0x933d;
    } else {
        out[8] = func_02f974bc(0);
        out[9] = func_02f97530();
    }
    out[10] = (F16(SHARED_PTR + 0x600, 0x94) & 0x4000) ? F16(SHARED_PTR + 0x500, 0xfc) : 2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9e34c
extern void func_02f97b38(u8* dst, void* src, u32 n);
extern void func_02f97be0(u8* p, u32 v);
void ARM7i_02F9E34C(void) {
    u8* q = SHARED_PTR + 0x344;
    u8* buf = FPTR(SHARED_PTR, 0x4ac) + 36 + F16(q, 150);
    if (F16(q, 160) != 0) {
        void* src = FP(q, 156);
        u8* d = buf + 10;
        if (F16(q, 162) & 1) {
            func_02f97b38(d - 1, src, F16(q, 160) + 2);
            func_02f97be0(buf + 9, (*(u16*)0x0380fff0 >> 8) & 0xff);
        } else {
            func_02f97b38(d, src, F16(q, 160) + 1);
        }
    }
    F16(FPTR(SHARED_PTR, 0x4ac), 10) = F16(q, 150) + 38 + F16(q, 160);
    func_02f97be0(buf + 1, (F16(q, 160) + 8) & 0xff);
    if (F16(SHARED_PTR + 0x600, 0x94) & 4) {
        u16* t = (u16*)((u32)(buf + 13 + F16(q, 160)) & ~3);
        t[0] = 0xb6b8;
        t[1] = 0x1d46;
    }
    F16(q, 164) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ed04
extern void func_02f96ff8(void* dst, void* a, void* b);
void ARM7i_02F9ED04(u32 a) {
    u16* m = (u16*)FPTR(SHARED_PTR, 0x45c);
    m[0] = 0; m[1] = 0; m[2] = 0;
    m[5] = 20; m[6] = 0xa4; m[7] = a | 0xc000;
    func_02f96ff8(m + 8, SHARED_PTR + 0x3a8, SHARED_PTR + 0x324);
}
#endif

#if ARM7I_FUNCTION == 0x02f9fd5c
struct Fl16 { u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 b3 : 1; u16 b4 : 1; u16 b5 : 1; u16 rest : 10; };
extern int func_02f9eda8(u8* p, u32 mask);
extern u32 func_02f98e78(u16 idx);
extern int func_02f9ec70(u8* p, u32 a, u32 b);
extern void func_02f9de60(void);
extern void func_02f98ad8(u16 idx, u32 b);
extern void func_02f9ac80(u8* p, u32 a);
extern int func_02f98f64(u16 idx);
extern void func_037c74b4(u32 v, void* dst, u32 n);
extern void func_02fa0a28(u8* info);
extern void func_02f98ca4(u16 idx);
extern void func_02f98cc4(u16 idx, u16 v);
extern int func_02f9e640(u16 idx, u32 r, u32 a);
void ARM7i_02F9FD5C(u8* p) {
    u8 info[44];
    u8* q = SHARED_PTR + 0x31c;
    u16 len = F16(p, 6);
    u16 idx;
    u32 r;
    if (len <= 4) return;
    if (F16(SHARED_PTR + 0x300, 0x50) != 1) return;
    if (func_02f9eda8(p + 30, 16) != 0) return;
    idx = F16(p, 2);
    if (idx == 0 || func_02f98e78(idx) < 48) {
        if (func_02f9eda8(p + 30, 0xc0) != 0) return;
        if (func_02f9ec70(p + 30, 6, 1) != 0) func_02f9de60();
        return;
    }
    if (func_02f98e78(idx) == 64) {
        func_02f98ad8(idx, 48);
        func_02f9ac80(p + 30, 1);
    } else if (func_02f98f64(idx) != 0) {
        return;
    }
    func_037c74b4(0, info, 44);
    FP(info, 0) = p + 48;
    F16(info, 8) = len - 4;
    func_02fa0a28(info);
    if ((F16(p, 44) & 0xffc2) || !((struct Fl16*)(p + 44))->b0
        || (F16(q, 24) == 0 && ((struct Fl16*)(p + 44))->b4 == 1)
        || (F16(q, 24) != 0 && ((struct Fl16*)(p + 44))->b4 == 0)
        || (((struct Fl16*)(q + 30))->b2 == 1 && ((struct Fl16*)(p + 44))->b5 == 0)) {
        r = 10;
    } else {
        func_02f98ca4(idx);
        if (!(F16(info, 10) & 1)) r = 1;
        else if (!(F16(info, 10) & 4)) r = 18;
        else {
            func_02f98cc4(idx, F16(info, 22));
            r = 0;
        }
    }
    if (func_02f9e640(idx, r, F32(info, 28)) != 0) func_02f9de60();
}
#endif

#if ARM7I_FUNCTION == 0x02fa2750
extern u8* data_02fcbba0;
extern void func_037c75d4(void* dst, u32 v, u32 n);
struct Cfg2750 { u8* buf; u16 size; u16 mask; u16 a; u16 b; u8 pad[52]; };
int ARM7i_02FA2750(void) {
    struct Cfg2750 cfg;
    func_037c75d4(data_02fcbba0 + 0x1880, 0, 0x200);
    func_037c75d4(&cfg, 0, sizeof(cfg));
    cfg.size = 0x200;
    cfg.buf = data_02fcbba0 + 0x1880;
    cfg.mask = 0x1fff;
    cfg.a = 200;
    cfg.b = 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa290c
struct Cfg290c { u8 kind; u8 pad; u16 x; u8 n; u8 flags; u8 mac[6]; u8 key[16]; u8 data[32]; };
struct Msg290c { u16 id; u8 kind; u8 mac[6]; u8 x; u8 n; u8 data[32]; u8 key[8]; u8 pad; void (*cb)(void); };
extern u8* data_02fcbba0;
extern void func_02fa3118(void);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_02f90c18(u32 id, struct Msg290c* m);
extern void func_037c55cc(void* q, void* msg, int flags);
int ARM7i_02FA290C(u32 a0, int mode, u8* mac, u16 x, u32 e, u8* key, u32 keylen, u8* data, u32 datalen) {
    struct Cfg290c s;
    struct Msg290c m;
    void* reply;
    u8 kind;
    int ret;
    if (mode == 0) return 0;
    switch (mode) {
    case 1: kind = 0; break;
    case 2: kind = 1; break;
    case 3: kind = 3; break;
    default: return -1;
    }
    if (keylen > 8) return -2;
    if (datalen > 32) return -3;
    func_037c75d4(&s, 0, sizeof(s));
    s.kind = kind;
    s.flags = 2;
    if (e != 0) {
        s.flags |= 0x81;
        func_037c7668(mac, s.mac, 6);
    } else {
        func_037c75d4(s.mac, 0, 6);
    }
    s.x = x;
    s.n = datalen;
    func_037c7668(key, s.key, keylen);
    func_037c7668(data, s.data, datalen);
    m.cb = func_02fa3118;
    m.id = 25;
    m.kind = s.kind;
    func_037c7668(s.mac, m.mac, 6);
    m.x = s.x;
    m.n = s.n;
    func_037c7668(s.data, m.data, 32);
    func_037c7668(s.key, m.key, 8);
    if (func_02f90c18(25, &m) != 1) {
        ret = 1;
    } else {
        ret = 0;
        func_037c55cc(data_02fcbba0 + 0x2078, &reply, 1);
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fa326c
extern void func_02fa3234(void* p);
extern void func_02fa3378(void* p);
extern void func_02fa21e0(void* p);
void ARM7i_02FA326C(u8* p) {
    u8* n;
    u8* cur;
    n = FPTR(p, 0);
    while (n != 0) { cur = n; n = FPTR(n, 0); func_02fa3234(cur); }
    n = FPTR(p, 0x44);
    while (n != 0) { cur = n; n = FPTR(n, 12); func_02fa3378(cur); }
    func_02fa21e0(FP(p, 24));
    func_02fa21e0(FP(p, 28));
    func_02fa21e0(FP(p, 36));
    func_02fa21e0(FP(p, 40));
    func_02fa21e0(FP(p, 44));
    func_02fa21e0(FP(p, 4));
    func_02fa21e0(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fa82ec
extern void func_02fa6cd0(u8* p, u32 t, int z);
extern void func_02fa2230(u8* dst, u8* src, u32 n);
extern void func_02fa50d8(void* h, u8* a, u32 b, u32 c);
void ARM7i_02FA82EC(u8* p, u8* a, u32 b, u32 c) {
    u32 st = F32(p, 200);
    u32 t;
    if (st == 4 && F32(FP(p, 188), 224) == 0) return;
    if (F32(p, 260) == 0) {
        if (FP(p, 188) != 0) t = 10;
        else if (st == 1 || st == 8) t = 70;
        else t = 10;
        func_02fa6cd0(p, t, 0);
    }
    F32(p, 260)++;
    if (F32(p, 148) != 0) return;
    func_02fa2230(p + 268, a, 6);
    if (FP(FP(p, 228), 84) != 0) ((void (*)(void*))FP(FP(p, 228), 84))(FP(p, 212));
    if (FP(p, 188) != 0 && F32(FP(p, 188), 224) == 0) func_02fa50d8(FP(p, 236), a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02faa014
extern u8 data_02fcaff0[];
extern u32 data_02fcb0fc[];
#define GETU32(k) (((u32)(k)[0] << 24) ^ ((u32)(k)[1] << 16) ^ ((u32)(k)[2] << 8) ^ (u32)(k)[3])
void ARM7i_02FAA014(u32* rk, const u8* key) {
    int i;
    u32 t;
    rk[0] = GETU32(key);
    rk[1] = GETU32(key + 4);
    rk[2] = GETU32(key + 8);
    rk[3] = GETU32(key + 12);
    for (i = 0; i < 10; i++) {
        t = rk[3];
        rk[4] = rk[0] ^ ((data_02fcb0fc[(t >> 16) & 0xff] << 8) & 0xff000000) ^ (data_02fcb0fc[(t >> 8) & 0xff] & 0xff0000)
            ^ (data_02fcb0fc[t & 0xff] & 0xff00) ^ ((data_02fcb0fc[(t >> 24) & 0xff] >> 8) & 0xff) ^ (data_02fcaff0[i] << 24);
        rk[5] = rk[1] ^ rk[4];
        rk[6] = rk[2] ^ rk[5];
        rk[7] = rk[3] ^ rk[6];
        rk += 4;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fadb80
u32 ARM7i_02FADB80(u8* p) { return FP(p, 0x3c0) == 0 ? 0xffffffff : 0; }
#endif

#if ARM7I_FUNCTION == 0x02fadcf4
struct Obj4dc { u8 pad0[0x2c]; u32 active; u8 pad1[0xc]; void* h; u8 pad2[0x49c]; u32 a[4]; u32 b[4]; u8 c[4]; u8 max; };
extern void func_02fb01fc(void* h, u32 x, u32 v);
void ARM7i_02FADCF4(struct Obj4dc* p, int idx, u32 v) {
    u32 x;
    int i;
    if (p->active != 0) {
        x = p->a[idx];
        p->b[idx] = v;
        if (v != 0) {
            if (p->c[idx] > p->max) p->max = p->c[idx];
        } else if (p->max == p->c[idx]) {
            p->max = 0;
            for (i = 0; i < 4; i++) {
                if (p->b[i] != 0 && p->c[i] > p->max) p->max = p->c[i];
            }
        }
    } else {
        x = idx;
    }
    func_02fb01fc(p->h, x, v);
}
#endif

#if ARM7I_FUNCTION == 0x02fadfa0
extern u32 func_03041784(u8* pkt);
extern void func_03041668(u8* pkt);
extern u32* func_0304177c(u8* pkt);
extern int func_03041648(u8* pkt, u32 n);
extern void func_02fac7ec(u32 h, u32 a, u32 b, u32 c, u32 d);
extern void func_02fac7f0(u32 h, u32 a);
extern void func_02fac7f4(u32 h, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void func_02fad860(u32 a, u32 b);
extern void func_02fad894(u32 a, u32 b);
extern void func_02fad8c8(void);
extern void func_02fac790(u32 h, u32 a, u32 b);
int ARM7i_02FADFA0(u8* ctx, u8* pkt) {
    int ret = 0;
    u16 type;
    u32* d;
    u32 len;
    if (func_03041784(pkt) < 4) {
        F32(ctx, 24)++;
        func_03041668(pkt);
        return -1;
    }
    type = *func_0304177c(pkt);
    if (func_03041648(pkt, 4) != 0) {
        F32(ctx, 24)++;
        func_03041668(pkt);
        return -1;
    }
    d = func_0304177c(pkt);
    len = func_03041784(pkt);
    switch (type) {
    case 0x3001:
        if (len < 16) { ret = 14; break; }
        func_02fac7ec(F32(ctx, 20), d[0], d[1], d[2], d[3]);
        break;
    case 0x3002:
        if (len < 4) { ret = 14; break; }
        func_02fac7f0(F32(ctx, 20), d[0]);
        break;
    case 0x3003:
        if (len < 24) { ret = 14; break; }
        func_02fac7f4(F32(ctx, 20), d[0], d[1], d[2], d[3], d[4], d[5]);
        break;
    case 0x3004:
        func_02fad860(d[0], d[1]);
        break;
    case 0x3005:
        func_02fad894(d[1], d[0]);
        break;
    case 0x3006:
        func_02fad8c8();
        break;
    case 0x3007:
        if (len < 8) break;
        func_02fac790(F32(ctx, 20), d[0], d[1]);
        break;
    case 0x3008:
        break;
    default:
        F32(ctx, 28)++;
        ret = -1;
        break;
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fae434
extern u8* func_03041430(u32 n);
extern void func_03041614(u8* p, u32 n);
extern u8* func_0304177c(u8* p);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern int func_03042624(u32 a, u8* p, int b, int c);
int ARM7i_02FAE434(u32 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u8 h, u8 i, u32 j) {
    u8* p;
    u8* q;
    p = func_03041430(20);
    if (p == 0) return 2;
    func_03041614(p, 20);
    q = func_0304177c(p);
    func_037c75d4(q, 0, 20);
    F16(q, 0) = b;
    F16(q, 2) = c;
    F16(q, 4) = d;
    F16(q, 12) = e;
    F16(q, 6) = f;
    F16(q, 8) = g;
    q[10] = h;
    q[11] = i;
    F32(q, 16) = j;
    return func_03042624(a, p, 8, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fae4dc
extern u8* func_03041430(u32 n);
extern void func_03041614(u8* p, u32 n);
extern u8* func_0304177c(u8* p);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern int func_03042624(u32 a, u8* p, int b, int c);
int ARM7i_02FAE4DC(u32 a, u32 b, u32 c) {
    u8* p;
    u8* d;
    if (b >= 7) return 14;
    p = func_03041430(8);
    if (p == 0) return 2;
    func_03041614(p, 8);
    d = func_0304177c(p);
    func_037c75d4(d, 0, 8);
    d[0] = b;
    F32(d, 4) = c;
    return func_03042624(a, p, 9, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf0ac
int ARM7i_02FAF0AC(s32* p, int mode) {
    int r = 0;
    if (mode == 1) {
        if (p[3] != -1 || p[4] != 0 || p[5] != p[6] || p[5] != p[7] || p[8] != 0 || p[9] != 0 || p[11] != 0x2000 || p[12] != 0)
            r = 14;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02faf1e4
extern u8* func_03041430(u32 n);
extern void func_03041614(u8* p, u32 n);
extern u32* func_0304177c(u8* p);
extern int func_03042624(u32 a, u8* p, int b, int c);
int ARM7i_02FAF1E4(u32 a, u32 b) {
    u8* p = func_03041430(4);
    if (p == 0) return 2;
    func_03041614(p, 4);
    *func_0304177c(p) = b;
    return func_03042624(a, p, 0x47, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faff64
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_02fb0e08(void* p, int a);

struct Obj { u8 pad[0xe10]; u8 mutex[0x30]; u8 ev[0x2fc]; u32 flags; u32 state; };
void ARM7i_02FAFF64(void* arg) {
    struct Obj* p = arg;
    int hit = 0;
    func_037c5794(p->mutex);
    if (p->flags & 1) {
        p->flags &= ~1;
        p->state = 9;
        hit = 1;
    }
    func_037c57e8(p->mutex);
    if (hit && !(p->flags & 2)) func_02fb0e08(p->ev, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fb0714
struct Ent714 { u16 id; u8 pad[18]; u8 sub[0x5c]; };
struct Obj714 { u8 ent[0xde4]; void* cb2; void* cb1; void* arg; };
extern void func_02fb0674(void);
extern void func_02fb06dc(void);
extern void func_02fb0634(struct Obj714* p, void* sub);
void ARM7i_02FB0714(struct Obj714* p, void* a, void* b, void* c, u16* ids, int n) {
    int i, j;
    if (c != 0) {
        p->arg = a;
        p->cb1 = c;
        p->cb2 = b;
    } else {
        p->cb1 = func_02fb0674;
        p->cb2 = func_02fb06dc;
        p->arg = p;
    }
    func_02fb0634(p, ((struct Ent714*)p)[0].sub);
    for (i = 0; i < n; i++) {
        for (j = 1; j < 9; j++) {
            struct Ent714* e = &((struct Ent714*)p)[j];
            if (e->id == ids[i]) {
                func_02fb0634(p, e->sub);
                break;
            }
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb0908
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_03040fe0(u32 a, u32 b, void* c, u32 d, u32 e, u32 f);
void ARM7i_02FB0908(u8* p) {
    u32 v;
    func_037c5794(p);
    p[0x28] = 0; p[0x29] = 0; p[0x2a] = 0; p[0x2b] = 0;
    func_037c7668(p + 0x28, &v, 4);
    func_037c57e8(p);
    func_03040fe0(F32(p, 0x2c), 0x418, &v, 4, 0x25a, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1a10
int ARM7i_02FB1A10(u32 a, int mode, u32* out) {
    u32 i;
    switch (mode) {
    case 1:
        out[0] = 1; out[1] = 0x80; out[2] = 0x80; out[3] = 0x80;
        break;
    case 2:
        for (i = 0; i < 4; i++) out[i] = (i << 11) + 0x800;
        break;
    case 4:
        out[0] = 1;
        break;
    default:
        return -1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb20ac
struct St20ac { u32 a; u32 b; u32 c; u32 d; u32 e; u32 f; u16 f24; u16 f26; u16 f28; u16 f30; u16 f32; u16 f34; u32 g; u32 h; u8 i; };
extern u32 data_02fdcd00;
extern void func_02fbe3f0(int a);
extern int func_02fb6a34(const u8 *path);
extern void func_02fb21c0(void* v, struct St20ac* st);
extern void func_02fb95e0(u8* e);
extern void func_02fb6b28(int h);
int ARM7i_02FB20AC(const u8 *path, struct St20ac* st) {
    u8* e;
    int h;
    int ret;
    u32 x;
    if (data_02fdcd00 == 0) return -1;
    func_02fbe3f0(0);
    h = func_02fb6a34(path);
    if (h < 0) return -1;
    e = ARM7I_02FB8558(path);
    if (e != 0) {
        if (F32(e, 20) != 0) {
            x = F32(FPTR(FPTR(e, 4), 52), 52);
            st->f26 = 0;
            st->a = x;
            st->e = x;
            st->b = 0;
            st->i = 16;
            st->c = 0x4000;
            st->d = 1;
            st->f = 0;
            st->f24 = st->f26;
            st->f28 = st->f26;
            st->f30 = st->f26;
            st->f32 = st->f26;
            st->f34 = st->f26;
            st->g = F32(FPTR(FPTR(e, 4), 52), 32);
            st->h = (F32(FPTR(e, 4), 28) + 511) >> 9;
        } else {
            func_02fb21c0(FP(e, 4), st);
        }
        ret = 0;
    } else {
        ret = -1;
    }
    if (e != 0) func_02fb95e0(e);
    func_02fb6b28(h);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5254
extern u8 data_02fcbf48[];
extern u8 data_02fcbf4c[];
extern void* func_02fbb420(u32 a);
extern void func_02fbc844(void* s);
void ARM7i_02FB5254(u32 a, u32 flags) {
    func_02fbc844(func_02fbb420(a));
    if (flags & 1) func_02fbc844(data_02fcbf48);
    if (flags & 2) func_02fbc844(data_02fcbf4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6724
extern int func_02fb6610(u32 a, int b);
int ARM7i_02FB6724(u32 a) { int r = 1; if (func_02fb6610(a, r) != 0) r = 0; return r; }
#endif

#if ARM7I_FUNCTION == 0x02fb6800
extern int func_02fb702c(u32 a, u32 b, void* c, int d, int e);
extern int func_02fbe40c(void);
extern void func_02fbe3f0(int a);
int ARM7i_02FB6800(u8** h) {
    u8* o = FPTR(*h, 4);
    u8* x = FPTR(o, 44);
    u32 old;
    u32 fl;
    if (x != 0 && FP(o, 48) != 0) {
        old = F32(FPTR(x, 20), 0x4b0);
        F32(FPTR(x, 20), 0x4b0) = old | 32;
        fl = old & 32;
        if (func_02fb702c(F32(FPTR(x, 20), 0x34), F32(x, 24), x + 28, 1, 0) == 0) {
            if (!fl) F32(FPTR(x, 20), 0x4b0) &= ~32;
            if (func_02fbe40c() == 0) func_02fbe3f0(72);
            return 0;
        }
        if (!fl) F32(FPTR(x, 20), 0x4b0) &= ~32;
        FP(FPTR(*h, 4), 48) = 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6ebc
extern u8* func_02fb288c(u32 a);
extern int func_02fb6cc4(u8* o, int e);
extern int func_02fb6e84(u8* o);
int ARM7i_02FB6EBC(u32 a, u32 b, u32 c, u32 d, int e) {
    u8* o = func_02fb288c(a);
    if ((F32(o, 0x4b0) & 2) && e == 0) b += F32(o, 0x8c);
    do {
        if (!(F32(o, 0x4b0) & 1)) return 0;
        if (func_02fb6cc4(o, e) == 0) return 0;
        if (((int (*)(u32, u32, u32, u32, int))FP(o, 0x4cc))(a, b, c, d, 1) != 0) return 1;
        if (func_02fb6cc4(o, e) != 0) return 0;
    } while (func_02fb6e84(o) == 2);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7bf0
extern int func_02fbadd8(const u8* s);
extern int func_030435c8(const u8* p, int c);
int ARM7i_02FB7BF0(u8* dir, u8* name, u32 unused, u8* path) {
    int i;
    int isroot;
    u8* lastsep;
    u8* last;
    u8* colon;
    u8* p;
    u8* fname;
    if (func_02fbadd8(path) > 260) return 0;
    fname = 0;
    lastsep = fname;
    p = path;
    colon = fname;
    isroot = 0;
    for (i = 0; p[0] != 0 || p[1] != 0; p += 2, i++) {
        if (func_030435c8(p, '\\') != 0) {
            lastsep = p;
        } else if (func_030435c8(p, ':') != 0) {
            if (i != 1) return 0;
            colon = p;
        }
    }
    if (lastsep == path) isroot = 1;
    else if (colon != 0 && lastsep != 0 && lastsep == colon + 2) isroot = 1;
    for (p = path; p[0] != 0 || p[1] != 0;) {
        if (func_030435c8(p, '\\') != 0 || func_030435c8(p, ':') != 0) {
            p += 2;
            fname = p;
        } else {
            p += 2;
        }
    }
    if (fname != 0) {
        for (p = path; p < fname; p += 2) {
            if (p == lastsep && isroot == 0) break;
            dir[0] = p[0];
            dir[1] = p[1];
            dir += 2;
        }
    }
    dir[0] = 0;
    dir[1] = 0;
    if (fname == 0) fname = path;
    while (func_030435c8(fname, ' ') != 0) fname += 2;
    if (func_02fbadd8(fname) > 255) return 0;
    last = 0;
    while (fname[0] != 0 || fname[1] != 0) {
        name[0] = fname[0];
        name[1] = fname[1];
        fname += 2;
        if (func_030435c8(name, ' ') != 0) {
            if (last == 0) last = name;
        } else {
            last = 0;
        }
        name += 2;
    }
    if (last != 0) {
        last[0] = 0;
        last[1] = 0;
    } else {
        name[0] = 0;
        name[1] = 0;
    }
    return 1;
}
#endif


#if ARM7I_FUNCTION == 0x02fb8000
extern void* func_02fb9cf8(int id);
extern int func_02fb5318(void* p, u32 a);
int ARM7i_02FB8000(u32 a) { return func_02fb5318(func_02fb9cf8(0x66), a) != 0 ? 1 : 0; }
#endif

#if ARM7I_FUNCTION == 0x02fb833c
extern u32 data_02fdcd00;
extern void func_02fbe3f0(int e);
extern int func_02fbe40c(void);
extern int func_02fb6a34(u32 a);
extern int func_02fb6b70(int h);
extern u8* func_02fb28c0(void);
extern int func_02fb7bf0(u8* a, u8* b, u8* name, u32 path);
extern int func_02fb9698(u8* d);
extern int func_02fb9680(u8* d);
extern u8* func_02fb8780(int a, u8* d, u8* b, u8* name, int c);
extern int func_02fb96c4(u8* e);
extern int func_02fb8de0(u8* e);
extern void func_02fb95e0(u8* e);
int ARM7i_02FB833C(u32 path) {
    u8* ent;
    u8 name[8];
    u8* vol;
    u8* dir;
    int ok;
    int h;
    int err;
    if (data_02fdcd00 == 0) return 0;
    ok = 0;
    dir = 0;
    ent = 0;
    err = 0;
    func_02fbe3f0(0);
    h = func_02fb6a34(path);
    if (h < 0) return 0;
    vol = func_02fb28c0();
    if (func_02fb7bf0(vol + 152, vol + 676, name, path) == 0) {
        err = 10;
    } else if ((dir = ARM7I_02FB8558(vol + 152)) != 0) {
        if (func_02fb9698(dir) == 0 || func_02fb9680(dir) != 0) {
            err = 1;
        } else if ((ent = func_02fb8780(0, dir, vol + 676, name, 0)) != 0) {
            if (func_02fb96c4(ent) != 0 || S32(FP(ent, 4), 36) > 1 || (FPTR(ent, 4)[11] & 0x19)) {
                err = 1;
                ok = 0;
            } else {
                ok = func_02fb8de0(ent);
            }
        }
    }
    if (ent != 0) func_02fb95e0(ent);
    if (dir != 0) func_02fb95e0(dir);
    if (err != 0 && func_02fbe40c() == 0) func_02fbe3f0(err);
    if (func_02fb6b70(h) == 0) ok = 0;
    return ok;
}
#endif


#if ARM7I_FUNCTION == 0x02fb8fec
extern void func_02fb53ac(void* dst, const void* src, u32 n);
extern void func_02fb53ec(void* dst, int v, u32 n);
extern void func_02fb80d4(u8* p);
void ARM7i_02FB8FEC(u8* p, const u8* name, const u8* ext, u8 attr, u32 a5, u32 a6, u16* dt) {
    func_02fb53ac(p, name, 8);
    func_02fb53ac(p + 8, ext, 3);
    p[11] = attr;
    func_02fb53ec(p + 12, 0, 8);
    F16(p, 22) = dt[1];
    F16(p, 24) = dt[0];
    F16(p, 14) = dt[1];
    F16(p, 16) = dt[0];
    F16(p, 20) = a5 >> 16;
    F16(p, 26) = a5;
    F32(p, 28) = a6;
    func_02fb80d4(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fb954c
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* m);
extern void func_02fbc828(void* m);
extern void func_02fbe818(u8* e);
void ARM7i_02FB954C(u8* e) {
    if (e == 0) return;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    if (F32(e, 36) != 0) {
        if (--F32(e, 36) != 0) {
            func_02fbc828(FP(data_02fdcd00, 0x358));
            return;
        }
        if (FP(e, 0x44) != 0) FP(FP(e, 0x44), 0x40) = FP(e, 0x40);
        else FP(data_02fdcd00, 0x2d8) = FP(e, 0x40);
        if (FP(e, 0x40) != 0) FP(FP(e, 0x40), 0x44) = FP(e, 0x44);
    }
    func_02fbc828(FP(data_02fdcd00, 0x358));
    func_02fbe818(e);
}
#endif

#if ARM7I_FUNCTION == 0x02fbab4c
void ARM7i_02FBAB4C(u8* out, u8* in) {
    if (in[1] == 0) {
        u8 c = in[0];
        if (c >= 'a' && c <= 'z') c -= 32;
        out[1] = 0;
        out[0] = c;
    } else {
        out[0] = in[0];
        out[1] = in[1];
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbab90
extern void func_02fbab4c(u8* out, u32 a);
int ARM7i_02FBAB90(u32 a, int b) {
    u8 buf[4];
    func_02fbab4c(buf, a);
    if (buf[1] == 0) return buf[0] - b;
    return buf[1] + (buf[0] << 8);
}
#endif

#if ARM7I_FUNCTION == 0x02fbaf20
extern u8* func_02fbd434(void);
extern void func_02fbd48c(u8* p);
extern void func_02fbac48(u8* p, u32 b);
extern int func_02fbb0d8(u8* a, u8* b, u32 c);
extern void func_03043324(u32 a, u8* p);
int ARM7i_02FBAF20(u32 a, u32 b, u32 c) {
    u8* x;
    u8* y;
    int r = 0;
    x = func_02fbd434();
    y = func_02fbd434();
    if (x != 0 && y != 0) {
        func_02fbac48(x + 28, b);
        if (func_02fbb0d8(y + 28, x + 28, c) != 0) {
            func_03043324(a, y + 28);
            r = 1;
        }
    }
    if (x != 0) func_02fbd48c(x);
    if (y != 0) func_02fbd48c(y);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbafd8
extern void func_03043280(void* buf);
extern void func_03043324(u32 a, void* buf);
u32 ARM7i_02FBAFD8(u32 a) { u8 buf[16]; func_03043280(buf); func_03043324(a, buf); return a; }
#endif

#if ARM7I_FUNCTION == 0x02fbb6fc
extern int func_02fbbf64(u32 a, u32 i, u32* out);
u32 ARM7i_02FBB6FC(u32 a, u32 i, u32 end, u32* found) {
    u32 v;
    *found = 0;
    for (; i < end; i++) {
        if (func_02fbbf64(a, i, &v) == 0) { *found = 1; return 0; }
        if (v == 0) return i;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbbf64
extern void func_02fbe3f0(int e);
extern int func_02fbc1d0(u8* v, u32 sec, u8* buf, int z);
extern int func_02fbaa74(u8* v, u32 c, u32* out);
extern u32 func_02fb572c(const u8* p);
int ARM7i_02FBBF64(u8* v, u32 c, u32* out) {
    u32 val;
    u8 b[4];
    u8 b2[4];
    u16 idx;
    u32 m;
    if (c < 2 || c > F32(v, 56)) {
        func_02fbe3f0(101);
        return 0;
    }
    val = 0;
    if (F32(v, 40) == 3) {
        idx = (u16)(c * 3) >> 2;
        m = c & 3;
        if (func_02fbc1d0(v, idx, b, 0) == 0) return 0;
        if (m == 0) {
            b[1] &= 15;
            val = b[0] | (b[1] << 8);
        } else if (m == 1) {
            if (func_02fbc1d0(v, (u16)(idx + 1), b2, 0) == 0) return 0;
            val = (b2[0] << 4) | (u8)(b[1] >> 4);
        } else if (m == 2) {
            if (func_02fbc1d0(v, (u16)(idx + 1), b2, 0) == 0) return 0;
            val = b[1] | ((u16)(b2[0] & 15) << 8);
        } else if (m == 3) {
            val = (b[1] << 4) | ((u32)b[0] >> 4);
        }
    } else if (F32(v, 40) == 8) {
        if (func_02fbaa74(v, c, &val) == 0) return 0;
    } else {
        if (func_02fbc1d0(v, c, b, 0) != 0) val = func_02fb572c(b);
        else return 0;
    }
    *out = val;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbcbcc
extern u32 data_02fdcd00;
extern void func_02fbe3f0(int a);
extern int func_02fb6a34(u32 a);
extern u8* func_02fb28c0(void);
extern void func_02fb6b28(int h);
u32 ARM7i_02FBCBCC(u32 a) {
    int h;
    u32 r;
    if (data_02fdcd00 == 0) return 0;
    func_02fbe3f0(0);
    h = func_02fb6a34(a);
    if (h < 0) return 0;
    r = F32(func_02fb28c0(), 32);
    func_02fb6b28(h);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd144
int ARM7i_02FBD144(u8* v, u32 c, u32* out, u32 need, int mode) {
    u32 best;
    u32 maxlen;
    u32 start;
    u32 run;
    u32 maxstart;
    u32 val;
    u32 bestlen;
    u32 max = F32(v, 56);
    best = 0;
    bestlen = 0;
    start = 0;
    run = 0;
    maxlen = 0;
    maxstart = 0;
    for (; c <= max; c++) {
        if (((int (*)(u8*, u32, u32*))FP(FP(v, 0x570), 12))(v, c, &val) == 0) return -1;
        if (val == 0) {
            if (start != 0) run++;
            else { run = 1; start = c; }
            if (mode == 1 && run >= need) { best = start; bestlen = run; break; }
        }
        if (run == 0) continue;
        if (val == 0 && c != max) continue;
        if (run > maxlen) { maxlen = run; maxstart = start; }
        if (mode == 2) {
            if (run == need) { best = start; bestlen = run; break; }
            if (run > need && (best == 0 || run < bestlen)) { bestlen = run; best = start; }
        } else if (mode == 3) {
            if (run >= need && (best == 0 || run > bestlen)) { bestlen = run; best = start; }
        }
        run = 0;
        start = 0;
    }
    if (best != 0) { *out = best; return bestlen; }
    *out = maxstart;
    return maxlen;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd368
struct NodeD { struct NodeD* next; struct NodeD* prev; struct NodeD* x8; u32 state; u32 x10; u8* owner; };
struct ListD { u32 x0; u32 x4; struct NodeD* head; struct NodeD* free; u32 x10; u32 nfree; };
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* m);
extern void func_02fbc828(void* m);
extern void func_02fbd6e8(struct ListD* l, struct NodeD* n);
void ARM7i_02FBD368(struct NodeD* n) {
    struct ListD* l;
    if (n == 0 || n->state == 0) return;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    l = *(struct ListD**)(n->owner + 0x568);
    if (n->state == 2 || n->state == 3) {
        func_02fbd6e8(l, n);
        if (n->next != 0 && n->next->prev == n) n->next->prev = n->prev;
        if (n->prev != 0 && n->prev->next == n) n->prev->next = n->next;
        if (l->head == n) l->head = n->next;
    }
    n->state = 0;
    n->next = l->free;
    l->nfree++;
    l->free = n;
    func_02fbc828(FP(data_02fdcd00, 0x358));
}
#endif

#if ARM7I_FUNCTION == 0x02fbfe74
extern u32 data_02fdcd00;
extern void func_02fbe3f0(int e);
extern int func_02fbe40c(void);
extern int func_02fb6a34(u32 a);
extern int func_02fb6b70(int h);
extern u8* func_02fb28c0(void);
extern int func_02fb7bf0(u8* a, u8* b, u8* name, u32 path);
extern int func_02fb9698(u8* d);
extern int func_02fb9680(u8* d);
extern u8* func_02fb8780(int a, u8* d, u8* b, u8* name, int c);
extern u8* func_02fbffe8(u8* d, u8* b, u8* name, int attr, int c);
extern void func_02fb95e0(u8* e);
int ARM7i_02FBFE74(u32 path) {
    u8* ent;
    u8* dir;
    int ok;
    int h;
    u8 name[8];
    u8* vol;
    int err;
    if (data_02fdcd00 == 0) return 0;
    err = 0;
    dir = 0;
    ent = 0;
    ok = 0;
    func_02fbe3f0(0);
    h = func_02fb6a34(path);
    if (h < 0) return 0;
    vol = func_02fb28c0();
    if (func_02fb7bf0(vol + 152, vol + 676, name, path) == 0) {
        err = 10;
    } else if ((dir = ARM7I_02FB8558(vol + 152)) != 0) {
        if (func_02fb9698(dir) == 0 || func_02fb9680(dir) != 0) {
            err = 6;
        } else if ((ent = func_02fb8780(0, dir, vol + 676, name, 0)) != 0) {
            err = 3;
        } else if (func_02fbe40c() == 6) {
            func_02fbe3f0(0);
            ent = func_02fbffe8(dir, vol + 676, name, 16, 0);
            if (ent != 0) ok = 1;
        }
    }
    if (ent != 0) func_02fb95e0(ent);
    if (dir != 0) func_02fb95e0(dir);
    if (err != 0) func_02fbe3f0(err);
    if (vol != 0 && FP(vol, 0x4d0) != 0) ((void (*)(int, int, int))FP(vol, 0x4d0))(h, 7, 0);
    if (func_02fb6b70(h) == 0) ok = 0;
    return ok;
}
#endif


#if ARM7I_FUNCTION == 0x02fc09ac
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern void func_037c5540(void* q, void* msg, int flags);
extern void func_037c55cc(void* q, void* msg, int flags);
void ARM7i_02FC09AC(void) {
    u32* msg;
    u32 buf[8];
    buf[6] = 8;
    msg = buf;
    func_037c5540(data_02fdd344, msg, 1);
    func_037c55cc(data_02fdd364, &msg, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fc0b54
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern void func_037c5540(void* q, void* msg, int flags);
extern void func_037c55cc(void* q, void* msg, int flags);
u32 ARM7i_02FC0B54(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 msg;
    u32 buf[8];
    if (b == 0) return 0x200;
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[7] = d;
    buf[5] = e;
    buf[6] = 0x44;
    msg = (u32)buf;
    func_037c5540(data_02fdd344, (void*)msg, 1);
    func_037c55cc(data_02fdd364, &msg, 1);
    return msg;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0cdc
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern void func_037c5540(void* q, void* msg, int flags);
extern void func_037c55cc(void* q, void* msg, int flags);
u32* ARM7i_02FC0CDC(u32 a) {
    u32* msg;
    u32 buf[8];
    buf[2] = a;
    buf[6] = 9;
    msg = buf;
    func_037c5540(data_02fdd344, msg, 1);
    func_037c55cc(data_02fdd364, &msg, 1);
    return msg;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2198
extern void func_02fc35f0(void);
extern void (*data_02fe15f8)(void);
extern u32 func_03043a20(u32 buf, u32 count, u32 sector);
void ARM7i_02FC2198(u32 a, u32 b, u32 c) {
    REG16(0x04004900) &= 0xfffd;
    REG16(0x040048d8) = 0;
    data_02fe15f8 = func_02fc35f0;
    func_03043a20(a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2edc
extern u16 func_02fc2f10(void);
void ARM7i_02FC2EDC(u16* dst, u16 bits) { u16 ime = func_02fc2f10(); *dst |= bits; SetIme(ime); }
#endif

#if ARM7I_FUNCTION == 0x02fc2f10
u16 ARM7i_02FC2F10(void) { u16 old = IME; IME = 0; return old; }
#endif

#if ARM7I_FUNCTION == 0x02fc2f5c
extern u16 func_02fc2f10(void);
void ARM7i_02FC2F5C(u16* dst, u16* src) { u16 ime = func_02fc2f10(); *dst = *src; SetIme(ime); }
#endif

#if ARM7I_FUNCTION == 0x02fc3664
extern u32 data_037fc4b4;
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8 data_02fdd324[];
extern void func_02fc30e8(void);
extern void func_02fc3294(void);
extern void func_037e4eec(u32 a, u32 reg, u32 b);
extern void func_037c5540(void* q, void* msg, int flags);
void ARM7i_02FC3664(void) {
    if (data_037fc4b8 == 1) func_02fc3294();
    func_037e4eec(data_037fc4b4, 0x0400490c, data_037fc4bc);
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc4848
extern u8* data_02fcc1cc;
extern void func_02fc2f8c(u32 reg, u32 v);
extern void func_02fc2f28(u32 reg, u32 mask);
extern int func_02fc4bc8(u16 v, u32 mask);
extern void func_02fc2edc(u32 reg, u32 bits);
extern void func_02fc3bb8(u32 a);
void ARM7i_02FC4848(void) {
    u32 saved;
    int i;
    func_02fc2f8c(0x0400481c, 5);
    func_02fc2f28(0x04004822, 0x7f80);
    for (i = 0; i < 3; i++) {
        saved = (*(volatile u32*)(data_02fcc1cc + 0x34));
        (*(volatile u32*)(data_02fcc1cc + 0x34)) = 0;
        if (func_02fc4bc8(REG16(0x0400481e), 0x4000) == 1) func_02fc2edc(0x04004808, 1);
        else func_02fc3bb8(12);
        while (func_02fc4bc8(REG16(0x0400481c), 5) == 0) {
            if ((*(volatile u32*)(data_02fcc1cc + 0x34)) != 0) break;
        }
        if ((*(volatile u32*)(data_02fcc1cc + 0x34)) == 0) { (*(volatile u32*)(data_02fcc1cc + 0x34)) |= saved; break; }
        (*(volatile u32*)(data_02fcc1cc + 0x34)) |= saved;
    }
    func_02fc2edc(0x04004822, 0x807f);
}
#endif

#if ARM7I_FUNCTION == 0x02fc5498
extern u8 data_02fe1608[];
extern void func_02fc0d4c(u32 a);
extern u8* func_02fb288c(u32 a);
void ARM7i_02FC5498(void) {
    u8* p;
    F32(data_02fe1608, 8) = 0;
    func_02fc0d4c(0x400);
    p = func_02fb288c(F32(data_02fe1608, 12));
    if (p != 0) F32(p, 0x4b0) &= ~0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6468
extern u32 data_02fe1718[];
extern void func_037cc774(u32 m);
extern void func_037cc7d8(u32 m);
extern int func_02fc6370(u32 a);
extern void func_037da230(u32 h, int a, u32 b);
extern int func_02fc6540(void);
int ARM7i_02FC6468(u32 a) {
    int r;
    if (data_02fe1718[2] == 0) return 0;
    func_037cc774(data_02fe1718[1]);
    if (func_02fc6370(12) == 1) {
        r = 1;
        func_037da230(data_02fe1718[2], r, a);
        func_037cc7d8(data_02fe1718[1]);
    } else {
        func_037cc7d8(data_02fe1718[1]);
        return 0;
    }
    if (func_02fc6540() == 0) r = 0;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6888
struct Ent172c { u32 val : 25; u32 kind : 4; u32 flag : 1; u32 b30 : 1; u32 b31 : 1; };
extern u8 data_02fe172c[];

void ARM7i_02FC6888(struct Ent172c* e) {
    u8* base = data_02fe172c;
    if ((u8*)e < base || (u8*)e >= base + 0x60) return;
    F32(base, 0x32e0)--;
    e->flag = 0;
    e->val = (e->val + 8) & 0x1ffffff;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7868
extern u32 data_02fe4a20[];
void ARM7i_02FC7868(int i) { if (i < 0) return; if ((u32)i < 26) data_02fe4a20[i] = 0; }
#endif

#if ARM7I_FUNCTION == 0x02fc7888
extern void func_02fc6a40(u8* dst, const u8* src, u32 n);
extern int func_02fc7764(u8* name, u32* idx, int z, u8* p);
extern u8* func_02fc6b74(void);
extern int func_02fc6614(int c, u32 x);
extern int func_02fc54d4(int c);
extern u8* func_02fc6ff4(u32 a, int b, void* c);
extern int func_02fbed6c(u32 h, int c);
extern void func_02fc783c(int c, u8* e);
void ARM7i_02FC7888(u8* p) {
    u32 idx;
    u8 name[32];
    u32 x;
    int c, r;
    u8* e;
    func_02fc6a40(name, p + 24, 16);
    if (func_02fc7764(name, &idx, 0, p) == 0) return;
    x = F32(p, 20);
    c = func_02fc6b74()[idx * 84];
    if (c >= 'A' && c <= 'Z') c -= 'A';
    else if (c >= 'a' && c <= 'z') c -= 'a';
    if (F32(p, 16) == 0) {
        r = func_02fc6614(c, x);
        if (r != 0) F32(p, 4) = 0; else F32(p, 4) = 1;
    } else if (F32(p, 16) == 1) {
        if (x != 0) { F32(p, 4) = 5; return; }
        r = func_02fc54d4(c);
        if (r != 0) F32(p, 4) = 0; else F32(p, 4) = 1;
    } else if (F32(p, 16) == 2) {
        e = func_02fc6ff4(x, 4, p + 4);
        if (e == 0) return;
        if (func_02fbed6c(F32(e, 4), c) == 0) { F32(p, 4) = 1; return; }
        func_02fc783c(c, e);
        F32(p, 4) = 0;
    } else {
        F32(p, 4) = 5;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc7d00
struct Obj7d00 { u8 pad[0x45c]; u32 a; u32 b; u32 c; u32 d; u32 e; };
extern u8* func_02fc7764(void* a, u32* h, int b, void* c);
extern void func_02fc6d10(u32 h, int a);
extern int func_02fb20ac(u8* e, u8* out);
extern int func_02fc70a0(int ok, u32 h, int c, void* d);
extern int func_02fc6ee8(u32 h);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC7D00(struct Obj7d00* p) {
    u32 h;
    u8 buf[48];
    int ok = 0;
    u8* e = func_02fc7764((u8*)p + 16, &h, ok, p);
    if (e == 0) return;
    func_02fc6d10(h, ok);
    if (func_02fb20ac(e, buf) == 0) ok = 1;
    if (func_02fc70a0(ok, h, 3, (u8*)p + 4) != 0) {
        p->a = F32(buf, 20);
        p->b = (F16(buf, 24) << 16) | F16(buf, 26);
        p->c = (F16(buf, 28) << 16) | F16(buf, 30);
        p->d = (F16(buf, 32) << 16) | F16(buf, 34);
        p->e = buf[44];
        if (func_02fc6ee8(h) != 0) p->e |= 0x200;
    }
    func_02fc6d98(h);
}
#endif

#if ARM7I_FUNCTION == 0x02fc832c
struct Ent172c { u32 val : 25; u32 kind : 4; u32 flag : 1; u32 b30 : 1; u32 b31 : 1; };
extern struct Ent172c* func_02fc6ff4(u32 a, int b, void* c);
extern int func_02fb6368(u32 a);
extern void func_02fc70a0(int ok, u32 kind, int c, void* d);
extern void func_02fc6888(struct Ent172c* e);

void ARM7i_02FC832C(u8* p) {
    struct Ent172c* e;
    int ok = 0;
    e = func_02fc6ff4(F32(p, 16), 0, p + 4);
    if (e != 0) {
        if (func_02fb6368(((u32*)e)[1]) >= 0) ok = 1;
        func_02fc70a0(ok, e->kind, 5, p + 4);
        func_02fc6888(e);
    }
    F32(p, 16) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8770
struct Ent172c { u32 val : 25; u32 kind : 4; u32 flag : 1; u32 b30 : 1; u32 b31 : 1; };
extern struct Ent172c* func_02fc6ff4(u32 a, int b, void* c);
extern int func_02fb2038(u32 h, u8* st);
extern int func_02fc70a0(int ok, u32 kind, int c, void* d);
extern int func_02fb5f50(u32 h, int pos, int whence);
void ARM7i_02FC8770(u8* p) {
    struct Ent172c* e;
    int pos;
    u8 st[48];
    int size, np, r;
    e = func_02fc6ff4(F32(p, 16), 4, p + 4);
    if (e == 0) return;
    pos = S32(p, 20);
    if (func_02fc70a0(func_02fb2038(((u32*)e)[1], st) == 0 ? 1 : 0, e->kind, 5, p + 4) == 0) return;
    size = S32(st, 20);
    np = pos;
    if (S32(p, 24) == 1) {
        r = func_02fb5f50(((u32*)e)[1], 0, 1);
        np = pos + r;
        if (r < 0) np = -1;
    } else if (S32(p, 24) == 2) {
        np = pos + size;
    }
    if (np < 0 || np > size) { F32(p, 4) = 5; return; }
    r = func_02fb5f50(((u32*)e)[1], pos, S32(p, 24));
    if (func_02fc70a0(r >= 0 ? 1 : 0, e->kind, 5, p + 4) != 0) S32(p, 20) = r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8c60
struct Ent172c { u32 val : 25; u32 kind : 4; u32 flag : 1; u32 b30 : 1; u32 b31 : 1; };
extern struct Ent172c* func_02fc7054(u32 a, int b, void* c);
extern void func_02fbaaac(void* p);
extern void func_02fc69c4(struct Ent172c* e);
void ARM7i_02FC8C60(u8* p) {
    struct Ent172c* e = func_02fc7054(F32(p, 16), 0, p + 4);
    if (e != 0) {
        if (e->b30) {
            e->b30 = 0;
            func_02fbaaac(e + 1);
        }
        func_02fc69c4(e);
        F32(p, 4) = 0;
    }
    F32(p, 16) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc9a70
extern int func_02fc0cdc(u32 a);
void ARM7i_02FC9A70(u8* p) {
    if (F32(p, 16) == 0) { F32(p, 4) = 5; return; }
    if (func_02fc0cdc(1) == 0) F32(p, 4) = 0; else F32(p, 4) = 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fca1a4
extern u8 data_02fe4ca0[];
extern u8 data_02fe4ccc[];
extern void func_037c57e8(void* p);
void ARM7i_02FCA1A4(u32 a) { if (a == F32(data_02fe4ca0, 0x44)) func_037c57e8(data_02fe4ccc); }
#endif

#if ARM7I_FUNCTION == 0x02fca364
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_037c5030(void* q);
extern u8 data_02fe5d04[];
struct Node5d { u8 pad[8]; u32 flags; struct Node5d* next; };
extern struct Node5d* data_02fe5d00;

void ARM7i_02FCA364(struct Node5d* node, int flag) {
    u32 s = func_037c6ec0();
    struct Node5d* volatile* pp = &data_02fe5d00;
    while (*pp != 0) pp = &(*pp)->next;
    *pp = node;
    node->next = 0;
    if (flag) node->flags |= 1;
    func_037c5030(data_02fe5d04);
    func_037c6ed4(s);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc434
extern void func_02fcc4f8(u8* dst, const u8* src, u32 len);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_02fcc504(u8* ctx);
extern void func_02fcc510(u8* ctx, const void* data, u32 len);
void ARM7i_02FCC434(u8* ctx, const u8* key, u32 len) {
    u8 pad[64];
    int i;
    if (ctx == 0) return;
    if (len != 0 && key == 0) return;
    if (len > 64) {
        func_02fcc4f8(ctx + 100, key, len);
        F32(ctx, 164) = 20;
    } else {
        func_037c7668(key, ctx + 100, len);
        F32(ctx, 164) = len;
    }
    for (i = 0; i < F32(ctx, 164); i++) pad[i] = ctx[100 + i] ^ 0x36;
    for (; i < 64; i++) pad[i] = 0x36;
    func_02fcc504(ctx);
    func_02fcc510(ctx, pad, 64);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc820
extern u8 data_02fcbac0[];
extern int func_037dddd8(u32 a, u32 b, u32 c, u32 d, u32 e, void* f);
int ARM7i_02FCC820(u32 a, u32 b, u32 c, u32 d, u32 e) { return func_037dddd8(a, b, c, d, e, data_02fcbac0); }
#endif

#if ARM7I_FUNCTION == 0x02fcc878
u32 ARM7i_02FCC878(void) { return REG32(0x0400440c); }
#endif

#if ARM7I_FUNCTION == 0x02fcc938
int ARM7i_02FCC938(void) { return (REG32(0x04004400) & 0x200000) ? 1 : 0; }
#endif

#if ARM7I_FUNCTION == 0x02fccbe4
int ARM7i_02FCCBE4(u32 a, u32 n) {
    if (a >= 0x2000000 && a + n <= 0x3000000) return 1;
    if (a >= 0xd000000 && a + n <= 0xe000000) return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd5e0
extern u8 data_02fe7dfc[];
extern void func_037c57e8(void* p);
void ARM7i_02FCD5E0(void) { func_037c57e8(data_02fe7dfc); }
#endif

#if ARM7I_FUNCTION == 0x03040c3c
extern void func_03041288(void* p);
extern void func_03040b7c(u8* p, u8* q);
void ARM7i_03040C3C(u8* p, u8* q) {
    u32 v = 0;
    int flag = 0;
    u32 w;
    if (F32(q, 32) == 0) {
        if (F32(p, 60) != 0) {
            u32* e = (u32*)FP(q, 16);
            w = e[0];
            if (w & 2) v = e[1];
            if (w & 1) flag = 1;
        } else {
            u8* e = FPTR(q, 16);
            w = e[0] & p[40];
            if (w & 1) {
                w &= 0xfe;
                if (e[5] & 1) v = F32(e, 8);
            }
            if (w) flag = 1;
        }
        if (flag || v == 0) func_03041288(FP(p, 44));
        else ((void (*)(void*, u32, u32))FP(p, 0x2f0))(FP(p, 64), v, 0);
    }
    func_03040b7c(p, q);
}
#endif

#if ARM7I_FUNCTION == 0x030428f4
struct Link { struct Link* next; struct Link* prev; };
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
void ARM7i_030428F4(u8* obj, struct Link* node, struct Link* head) {
    func_037c5794(obj + 0xdf8);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    func_037c57e8(obj + 0xdf8);
}
#endif

#if ARM7I_FUNCTION == 0x03043be0
extern u8* data_02fcc1cc;
extern int func_02fc4bc8(u16 v, u32 mask);
extern void func_03043bb4(u32 reg, u16 v);
u16 ARM7i_03043BE0(u16 v) {
    while (func_02fc4bc8(REG16(0x0400481e), 0x4000) == 1) {
        if (F32(data_02fcc1cc, 0x34) != 0) goto done;
    }
    func_03043bb4(0x04004800, v);
    while (func_02fc4bc8(REG16(0x0400481c), 5) == 0) {
        if (F32(data_02fcc1cc, 0x34) != 0) break;
    }
done:
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x03043c7c
struct Arg3c7c { u16 a; u16 b; u32 pad[3]; };
extern u8* data_02fcc1cc;
extern void func_02fc4b50(void);
extern void func_02fc2f28(u32 reg, u32 mask);
extern void func_03043bb4(u32 reg, u16 v);
extern void func_03043be0(u32 v);
u16 ARM7i_03043C7C(struct Arg3c7c s) {
    func_02fc4b50();
    if (!(REG16(0x04004900) & 2)) func_02fc2f28(0x04004822, 0xfdff);
    func_03043bb4(0x04004804, s.a);
    func_03043bb4(0x04004806, s.b);
    func_03043be0(25);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fb8de0
struct Volume8DE0;
struct Ops8DE0 {
    u8 pad[0x10];
    int (*flush)(u32 drive);
    int (*release)(struct Volume8DE0* volume, u32 cluster, u32 start, u32 end);
};
struct Volume8DE0 {
    u8 pad[0x34];
    u32 drive;
    u8 pad38[0x570 - 0x38];
    struct Ops8DE0* ops;
};
struct Entry8DE0 { u8 name[11]; u8 pad[0x24 - 11]; int refs; };
struct File8DE0 { struct Volume8DE0* volume; struct Entry8DE0* entry; };
extern int ARM7i_Set_02FBE3F0(u32 error);
extern void ARM7i_Func_02FBE420(int error);
extern u32 func_02fba890(struct Volume8DE0* volume, struct Entry8DE0* entry);
extern int ARM7i_Call7564_02FB80BC(struct File8DE0* file);
extern void func_02fba8ac(struct Volume8DE0* volume, struct Entry8DE0* entry, u32 cluster);
extern int ARM7i_02FB8F00(struct File8DE0* file, int setAttr, int setTime);
extern void ARM7i_02FBD908(struct Volume8DE0* volume, u32 cluster);
extern int ARM7i_02FBE40C(void);
int ARM7I_02FB8DE0(struct File8DE0* file)
{
    struct Volume8DE0* volume;
    u32 cluster;
    if (file->entry->refs > 1) {
        ARM7i_Set_02FBE3F0(1);
error:
        ARM7i_Func_02FBE420(8);
        goto fail;
    }
    volume = file->volume;
    file->entry->name[0] = 0xff;
    cluster = func_02fba890(volume, file->entry);
    if (!ARM7i_Call7564_02FB80BC(file))
        goto error;
    func_02fba8ac(volume, file->entry, 0);
    if (!ARM7i_02FB8F00(file, 1, 1))
        goto fail;
    if (!cluster)
        return 1;
    ARM7i_02FBD908(volume, cluster);
    if (!volume->ops->release(volume, cluster, 0, ~0u)) {
        if (ARM7i_02FBE40C() == 101)
            volume->ops->flush(file->volume->drive);
        return 0;
    }
    if (volume->ops->flush(file->volume->drive))
        return 1;
fail:
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc63e0
extern u32 data_02fe1718[];
extern u8 data_02fe1718_obj[];
extern int ARM7i_02FC6540(void);
extern int ARM7i_02FC6370(u16 type);
extern void func_037cc774(u32 value);
extern void func_037da124(void);
extern void func_037da444(u32 object, u32 enabled, void* data);
extern void func_037da188(void);
extern void func_037cc7d8(u32 value);
int ARM7I_02FC63E0(void) {
    if (!ARM7i_02FC6540()) return 0;
    if (!data_02fe1718[2]) return 0;
    func_037cc774(data_02fe1718[1]);
    if (ARM7i_02FC6370(10) == 1) {
        func_037da124();
        int enabled = 1;
        func_037da444(data_02fe1718[2], enabled, data_02fe1718_obj);
        func_037da188();
        func_037cc7d8(data_02fe1718[1]);
        return enabled;
    }
    func_037cc7d8(data_02fe1718[1]);
    return 0;
}
#endif
