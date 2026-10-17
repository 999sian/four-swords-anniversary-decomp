/* ARM7i partition 32 functions, written from the ROM disassembly. */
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

#if ARM7I_FUNCTION == 0x02f980d4
#define MACREG(off) (*(vu16*)(0x04808000 + (off)))
struct Reg02F980D4 { u16 off; u16 mask; };
extern struct Reg02F980D4 data_02fcab94[];
extern const u16 data_02fcab24[];
void ARM7i_02F980D4(void)
{
    u32 err;
    u32 j;
    u32 i;
    u16 pat;
    err = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 27; j++) {
            vu16* reg = &MACREG(data_02fcab94[j].off);
            u32 v = data_02fcab24[i] & data_02fcab94[j].mask;
            *reg = v;
            if (*reg != v) {
                if (err++ > 32)
                    goto out;
            }
        }
    }
    pat = 0x1234;
    for (j = 0; j < 27; j++) {
        vu16* reg = &MACREG(data_02fcab94[j].off);
        *reg = pat & data_02fcab94[j].mask;
        pat += 0x1234;
    }
    pat = 0x1234;
    for (j = 0; j < 27; j++) {
        vu16* reg = &MACREG(data_02fcab94[j].off);
        if (*reg != (pat & data_02fcab94[j].mask)) {
            if (err++ > 32)
                goto out;
        }
        pat += 0x1234;
    }
    for (j = 0; j < 27; j++) {
        vu16* reg = &MACREG(data_02fcab94[j].off);
        *reg = 0;
        if (*reg != 0) {
            if (err++ > 32)
                goto out;
        }
    }
out:
    if (err != 0)
        F16(SHARED, 0x33e) |= 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ab94
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_037c0ed8(void* pool, void* msg);
extern void func_02f97f2c(int code);
extern void func_02f96fdc(void* dst, void* src);
extern u8 func_02f97c0c(u8* p);
extern void func_02f97be0(u8* p, u8 v);
int ARM7i_02F9AB94(void* addr, u16 id, u8* ie)
{
    u8* f;
    u32 i;
    f = func_037c0a00(SHARED + 0x188, 58);
    if (f == 0) {
        func_02f97f2c(1);
        return 0;
    }
    F16(f, 12) = 0x87;
    F16(f, 14) = 21;
    func_02f96fdc(f + 16, addr);
    F16(f, 22) = id;
    F16(f, 24) = func_02f97c0c(ie + 1);
    for (i = 0; i < F16(f, 24); i++) {
        if (i >= 32)
            break;
        func_02f97be0(f + 26 + i, func_02f97c0c(ie + 2 + i));
    }
    for (; i < 32; i++)
        func_02f97be0(f + 26 + i, 0);
    func_037c0ed8(SHARED + 0x188, f);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bca4
extern u8 func_02f97c0c(u8* p);
extern void func_02f97be0(u8* p, u8 v);
extern void func_037c7460(const void* src, void* dst, u32 size);
int ARM7i_02F9BCA4(void* unused, u8* e)
{
    u8* sh;
    if (F16(e, 2) > 1)
        F16(e, 6) = F16(SHARED, 0x3e4);
    sh = SHARED;
    if (F16(sh, 0x3e4) > (F16(e, 2) - 2) * 2)
        return 4;
    if (F16(e, 6) != 0) {
        if (F16(sh, 0x3e6) & 1) {
            u8* src = FPTR(sh, 0x3e0) + 1;
            u8* dst = e + 8;
            u32 i = 0;
            for (; i < F16(e, 6); i++) {
                func_02f97be0(dst, func_02f97c0c(src));
                dst++;
                src++;
            }
        } else {
            func_037c7460(FPTR(sh, 0x3e0), e + 8, F16(e, 6) + 1);
        }
    }
    F16(e, 2) = (F16(e, 6) + 1) / 2 + 2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f990f8
extern u32 func_02f98e78(u32 idx);
extern void func_02f98ad8(u16 idx, u32 b);
extern void func_02f9db54(u32 idx);
extern void func_02f98bdc(u16 idx, int v);
extern u16* func_02f9ec70(void* addr, int reason, int check);
extern void func_02f9de60(void* msg);
extern void func_037c133c(u32 v);
extern void func_02f96f40(void);
extern void func_02f9aa24(void* mac, u16 v);
void ARM7i_02F990F8(void)
{
    u8* sh = SHARED;
    u8* e = FPTR(sh, 0x31c) + 28;
    u32 idx;
    u32 found = 0;
    u32 total = F16(sh, 0x530);
    for (idx = 1; idx < F16(sh, 0x322); idx++, e += 28) {
        if (F16(e, 0) != 0) {
            if (F16(e, 24) != 0 && F16(e, 24) != 0xffff) {
                F16(e, 24)--;
                if (F16(e, 24) == 0) {
                    if (F16(e, 0) >= 32) {
                        u32 n = func_02f98e78(idx);
                        func_02f98ad8(idx, 32);
                        func_02f9db54(idx);
                        if (F16(sh, 0x350) == 1) {
                            if (n > 32) {
                                u16* msg;
                                u32 bit = 1 << idx;
                                F16(SHARED, 0x538) |= bit;
                                func_02f98bdc(idx, 0);
                                F16(SHARED, 0x534) |= bit;
                                msg = func_02f9ec70(e + 4, 1, 0);
                                if (msg != 0) {
                                    *msg = 1;
                                    func_02f9de60(msg);
                                    found++;
                                    continue;
                                }
                                func_02f9aa24(e + 4, 1);
                            }
                        } else if (idx == F16(sh, 0x3cc)) {
                            u16* msg = func_02f9ec70(e + 4, 1, 0);
                            if (msg != 0) {
                                *msg = 1;
                                func_02f9de60(msg);
                                found++;
                                continue;
                            }
                            func_037c133c(32);
                            func_02f96f40();
                            func_02f9aa24(e + 4, 1);
                        }
                    }
                    F16(e, 0) = 0;
                    F16(sh, 0x530)--;
                }
            }
            found++;
        }
        if (found >= total)
            break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9a078
extern void func_037c133c(u32 v);
extern u8 func_02f97c0c(u8* p);
extern int func_02fa1ab4(int a);
extern void func_02f96830(u16 v, int flag);
extern void func_037c0f5c(void);
extern void* func_02f9e91c(void* p);
extern void func_02f9de60(void* msg);
extern void func_02f979c4(u16 t, void (*cb)(void));
extern void func_02f9a24c(void);
extern void func_037c12a0(void);
extern void func_02f9a950(void);
extern void func_037c072c(int a, int b);
void ARM7i_02F9A078(void)
{
    u8* sh = SHARED;
    u8* st = sh + 0x404;
    u8* b = sh + 0x344;
    int err = 0;
    u8 v;
    switch (F16(sh, 0x404)) {
    case 16:
        func_037c133c(32);
        F16(b, 12) = 2;
        F16(FPTR(st, 28), 8) = 0;
        F16(FPTR(st, 28), 6) = 0;
        F16(st, 6) = 0;
        F16(st, 8) = 0;
        if (F16(FPTR(st, 24), 56) == 0) {
            F16(st, 12) = (F16(FPTR(st, 24), 74) + 3) / 4;
            if (F16(st, 12) < 10)
                F16(st, 12) = 10;
        } else {
            F16(st, 12) = F16(FPTR(st, 24), 74);
        }
        F16(FPTR(st, 28), 4) = 0;
    case 17:
        v = func_02f97c0c(FPTR(st, 24) + 58 + F16(st, 6));
        if (v == 0) {
            F16(st, 0) = 21;
            err = 1;
            break;
        }
        F16(st, 6)++;
        F16(st, 10) = 0;
        if (func_02fa1ab4(0) != 0) {
            F16(FPTR(st, 28), 4) = 14;
            F16(st, 0) = 21;
            err = 1;
            break;
        }
        if (F16(st, 0) == 16) {
            func_02f96830(v, 0);
            func_037c0f5c();
        } else {
            func_02f96830(v, 0);
        }
        F16(st, 0) = 18;
    case 18:
    case 19:
        F16(st, 0) = 19;
        if (F16(FPTR(st, 24), 56) == 0) {
            void* m = func_02f9e91c(FPTR(st, 24) + 16);
            if (m == 0) {
                F16(FPTR(st, 28), 4) = 8;
                F16(st, 0) = 21;
                err = 1;
                break;
            }
            func_02f9de60(m);
        }
        func_02f979c4(F16(st, 12), func_02f9a24c);
        break;
    case 21:
        F16(st, 0) = 0;
        func_037c12a0();
        F16(b, 12) = F16(SHARED, 0x32e);
        func_02f9a950();
        break;
    case 20:
        break;
    }
    if (err)
        func_037c072c(2, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f970a4
void ARM7i_02F970A4(void)
{
    u8* sh = SHARED;
    u16 v;
    F32(sh, 0x590) += REG16(0x048081b0) & 0xff;
    v = REG16(0x048081b2);
    F32(sh, 0x58c) += v >> 8;
    F32(sh, 0x59c) += v & 0xff;
    v = REG16(0x048081b4);
    F32(sh, 0x598) += v >> 8;
    F32(sh, 0x594) += v & 0xff;
    v = REG16(0x048081b6);
    F32(sh, 0x5a0) += v >> 8;
    F32(sh, 0x578) += v & 0xff;
    F32(sh, 0x588) += REG16(0x048081b8) & 0xff;
    F32(sh, 0x560) += REG16(0x048081ba) & 0xff;
    v = REG16(0x048081bc);
    F32(sh, 0x570) += v >> 8;
    F32(sh, 0x584) += v & 0xff;
    v = REG16(0x048081be);
    F32(sh, 0x57c) += v & 0xff;
    F32(sh, 0x580) += v >> 8;
    F32(sh, 0x54c) += REG16(0x048081c0) & 0xff;
    v = REG16(0x048081d0);
    F32(sh, 0x5b8) += v >> 8;
    v = REG16(0x048081d2);
    F32(sh, 0x5bc) += v & 0xff;
    F32(sh, 0x5c0) += v >> 8;
    v = REG16(0x048081d4);
    F32(sh, 0x5c4) += v & 0xff;
    F32(sh, 0x5c8) += v >> 8;
    v = REG16(0x048081d6);
    F32(sh, 0x5cc) += v & 0xff;
    F32(sh, 0x5d0) += v >> 8;
    v = REG16(0x048081d8);
    F32(sh, 0x5d4) += v & 0xff;
    F32(sh, 0x5d8) += v >> 8;
    v = REG16(0x048081da);
    F32(sh, 0x5dc) += v & 0xff;
    F32(sh, 0x5e0) += v >> 8;
    v = REG16(0x048081dc);
    F32(sh, 0x5e4) += v & 0xff;
    F32(sh, 0x5e8) += v >> 8;
    v = REG16(0x048081de);
    F32(sh, 0x5ec) += v & 0xff;
    F32(sh, 0x5f0) += v >> 8;
}
#endif

#if ARM7I_FUNCTION == 0x02f92b10
extern u8 data_02fd0d30[];
extern u8 data_02fd1d30[];
extern u8 data_02fced30[];
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern int func_03041858(void* buf, u32 ctx);
extern void func_037c7548(const void* src, void* dst, u32 size);
extern void func_037c513c(u32 n);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int func_037c5540(void* queue, void* message, int flags);
extern int func_037c55cc(void* queue, void* out, int flags);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
extern int func_02f90a8c(int v);
void ARM7i_02F92B10(u32* req)
{
    u8* g = data_02fced30;
    void* src;
    void* tag;
    void* buf;
    u32 ctx = F32(FPTR(data_02fd0d30, 0x2d4), 40);
    u32 tries = 0;
    u16 len = req[3];
    u16* msg;
    tag = (void*)req[1];
    src = (void*)req[2];
    if (F32(data_02fd1d30, 0x914) == 0)
        return;
    buf = func_03041430(len);
    while (buf == 0 && tries < 10) {
        func_037c513c(tries / 4 + 1);
        buf = func_03041430(len);
        tries++;
    }
    if (buf == 0) {
        func_037c5794(g + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 11;
            msg[1] = 8;
            *(void**)(msg + 2) = tag;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
        return;
    }
    func_03041614(buf, len);
    func_037c7548(src, func_0304177c(buf), (len + 3) & ~3);
    func_037c5540(g + 0x23b4, tag, 1);
    if (func_03041858(buf, ctx) != 0) {
        func_037c5794(g + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 11;
            msg[1] = 9;
            *(void**)(msg + 2) = tag;
            func_02f909a4(msg);
        }
        func_037c57e8(g + 0x2298);
        return;
    }
    func_037c5794(g + 0x22b0);
    if (func_02f90a8c(11) == 1) {
        void* out = 0;
        func_037c55cc(g + 0x23b4, &out, 0);
        if (out != 0) {
            func_037c5794(g + 0x2298);
            msg = func_02f90940();
            if (msg != 0) {
                msg[0] = 11;
                msg[1] = 0;
                *(void**)(msg + 2) = out;
                func_02f909a4(msg);
            }
            func_037c57e8(g + 0x2298);
        }
    }
    func_037c57e8(g + 0x22b0);
}
#endif

#if ARM7I_FUNCTION == 0x02f96830
typedef void (*Read02F96830)(u32 addr, int n, u32* out);
extern void func_02fa1bf0(u32 addr, int n, u32* out);
extern void func_02fa1b90(u32 addr, int n, u32* out);
extern void func_02f97510(u32 v);
extern void func_02f974e0(u32 reg, u32 value);
int ARM7i_02F96830(u32 ch, int flag)
{
    Read02F96830 read;
    u32 b;
    u32 a;
    u16 saved;
    read = flag != 0 ? func_02fa1bf0 : func_02fa1b90;
    if (!(F16(SHARED, 0x32c) & (1 << ch)))
        return 5;
    saved = REG16(0x04808040);
    REG16(0x04808040) = 0x8001;
    while (1) {
        int s = REG16(0x0480803c) >> 8;
        u16 t = REG16(0x04808214);
        if (s == 2 && (t == 0 || t == 9))
            break;
    }
    F16(SHARED, 0x3be) = ch;
    switch (F16(SHARED, 0x5fc)) {
    case 2:
    case 5: {
        u32 base;
        u32 i = ch - 1;
        base = i * 6;
        b = 0;
        read(base + 242, 3, &b);
        func_02f97510(b);
        read(base + 245, 3, &b);
        func_02f97510(b);
        b = 0;
        if (F32(SHARED, 0x608) & 0x10000) {
            if (F32(SHARED, 0x608) & 0x8000)
                break;
            read(i + 340, 1, &b);
            b = F32(SHARED, 0x608) | ((b & 0x1f) << 10);
            func_02f97510(b);
        } else {
            read(i + 326, 1, &b);
            func_02f974e0(30, b);
        }
        break;
    }
    case 3: {
        u32 addr = F16(SHARED, 0x600) + 207;
        u32 i;
        for (i = 0; i < F16(SHARED, 0x604); i++) {
            b = 0;
            a = 0;
            read(addr, 1, &a);
            read(addr + ch, 1, &b);
            func_02f974e0(a, b);
            addr += 15;
        }
        for (i = 0; i < F16(SHARED, 0x602); i++) {
            b = 0;
            read(addr, 1, &b);
            b <<= 8;
            read(addr + ch, 1, &b);
            b |= 0x50000;
            func_02f97510(b);
            addr += 15;
        }
        break;
    }
    }
    REG16(0x04808040) = saved;
    REG16(0x04808048) = 3;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9495c
struct Msg_02F9495C { u16 type; u16 code; u16 arg; };
struct Ind_02F9495C { u16 type; u16 code; u16 f4; u8 mac[6]; u16 f12; u16 f14; u16 val; u16 f18; u8 f20; u8 f21; u8 f22; u8 f23; u32 f24; };
struct Tbl_02F9495C { u32 w[10]; };
typedef void (*Callback_02F9495C)(void* msg);
extern u8 data_02fced30[];
extern struct Tbl_02F9495C data_02fcbb78;
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int func_02f90a8c(int v);
extern void func_02f90a38(int v);
extern struct Ind_02F9495C* func_02f90940(void);
extern void func_02f909a4(void* m);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern u8* func_02f90b98(int a);
extern int func_02f90bfc(void);
extern int func_037c5540(void* queue, void* message, int flags);
int ARM7i_02F9495C(u8* req, u32 len)
{
    u8* g = data_02fced30;
    volatile struct Tbl_02F9495C tbl = data_02fcbb78;
    struct Ind_02F9495C ind;
    struct Msg_02F9495C msg;
    u16 reason;
    if (len < 11)
        return 0;
    switch (req[8]) {
    case 1:
        reason = 1;
        break;
    case 2:
        reason = 2;
        break;
    case 3:
        reason = 3;
        break;
    case 4:
        reason = 4;
        break;
    case 5:
        if (F16(req, 0) == 15)
            reason = 10;
        else
            reason = 5;
        break;
    case 6:
        if (F16(req, 0) == 17)
            reason = 7;
        else
            reason = 6;
        break;
    case 7:
        reason = 13;
        break;
    case 8:
        reason = 8;
        break;
    case 10:
        reason = 9;
        break;
    default:
        reason = 14;
        break;
    }
    func_037c5794(g + 0x22b0);
    if (F32(g + 0x2000, 0x2f0) == 1) {
        if (func_02f90a8c(29) == 1) {
            Callback_02F9495C cb = (Callback_02F9495C)FP(g + 0x2000, 0x2ec);
            msg.type = 29;
            msg.code = 0;
            msg.arg = reason;
            if (cb != 0)
                cb(&msg);
            FP(g + 0x2000, 0x2ec) = 0;
            func_02f90a38(29);
            if (func_02f90a8c(24) == 1)
                func_02f90a38(24);
        } else if (func_02f90a8c(24) == 1) {
            Callback_02F9495C cb;
            ind.type = 24;
            ind.code = 1;
            ind.f4 = 0;
            cb = (Callback_02F9495C)FP(g + 0x2000, 0x2d8);
            func_037c7668(req + 2, ind.mac, 6);
            ind.val = reason;
            ind.f12 = 0;
            ind.f21 = 0;
            ind.f22 = 0;
            ind.f23 = 0;
            if (F32(FPTR(g + 0x2000, 0x2d4), 0xa0) == 0) {
                FP(g + 0x2000, 0x2d8) = 0;
                func_02f90a38(24);
            }
            if (cb != 0)
                cb(&ind);
        }
        func_037c57e8(g + 0x22b0);
        return 0;
    }
    func_037c57e8(g + 0x22b0);
    func_037c5794(g + 0x22b0);
    if (func_02f90a8c(9) == 0 && func_02f90a8c(8) == 0) {
        func_037c57e8(g + 0x22b0);
        return 0;
    }
    func_037c57e8(g + 0x22b0);
    if (func_02f90a8c(9) == 1) {
        struct Ind_02F9495C* m;
        func_037c5794(g + 0x2298);
        m = func_02f90940();
        if (m != 0) {
            m->type = 9;
            m->code = 0;
            m->f4 = reason;
            F16(FPTR(g + 0x2000, 0x2d4), 36) = 3;
            F8(g + 0x3000, 0xda0) = 0;
            func_02f90a38(9);
            if (func_02f90a8c(8) == 1)
                func_02f90a38(8);
            if (F32(FPTR(g + 0x2000, 0x2d4), 0xa0) == 1)
                F32(FPTR(g + 0x2000, 0x2d4), 0xa0) = 0;
            func_02f909a4(m);
        }
        func_037c57e8(g + 0x2298);
    }
    if (func_02f90a8c(8) == 1) {
        u8* st = FPTR(g + 0x2000, 0x2d4);
        if (reason == 3) {
            struct Ind_02F9495C* m;
            if (F32(st, 0xa0) == 0) {
                F16(st, 36) = 3;
                F8(g + 0x3000, 0xda0) = 0;
                func_02f90a38(8);
            }
            func_037c5794(g + 0x2298);
            m = func_02f90940();
            if (m != 0) {
                m->type = 8;
                m->code = 1;
                m->f4 = 0;
                func_037c7668(req + 2, m->mac, 6);
                m->val = F16(g + 0x2300, 0x78);
                m->f12 = 0;
                m->f21 = 0;
                m->f22 = 0;
                m->f23 = 0;
                func_02f909a4(m);
            }
            func_037c57e8(g + 0x2298);
        } else {
            F16(g + 0x2300, 0x78) = reason;
            if (F32(st, 0xa0) == 0) {
                u8* p = func_02f90b98(20);
                if (func_02f90bfc() == 0)
                    func_037c5540(g + 0x24d4, p, 1);
            }
        }
    }
    return 0;
}
#endif
