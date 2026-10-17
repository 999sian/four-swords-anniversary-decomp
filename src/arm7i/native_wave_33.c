/* ARM7i slice A7I_33 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))
/* ARM7 shared-area pointer (fixed address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02f9c604
struct TxSlot_C604 {
    u16 state;
    u16 count;
    u32 pad4;
    u8* buf;
    u32 padc[2];
};
struct Bits_C604 {
    u16 lo : 7;
    u16 b7 : 1;
};
struct TxQ_C604 {
    u8 pad[0x50];
    struct TxSlot_C604 slot[2];
};
extern u8 data_02fca948[];
extern void func_02f9702c(u8* dst, u8* b, u8* c, u8* d);
extern void func_02f970a4(void);
extern void func_02f97b38(u8* dst, u8* src, u32 n);
extern int func_037c43d4(u32 mask);
extern void func_037c4364(int state);
extern void ARM7i_02F96F94(void);
int ARM7i_02F9C604(u8* req, u8* out)
{
    u8* w = SHARED_PTR;
    u8* a;
    struct TxQ_C604* q;
    u16 flags;
    u8* e;
    u32 idx;
    u16* t;
    int st;

    flags = F16(w + 0x600, 0x94);
    a = w + 0x31c;
    q = (struct TxQ_C604*)(w + 0x2c + 0x400);
    F16(out, 2) = 1;
    if (F16(a, 0x12) != 2)
        return 11;
    if (F16(req, 0x10) > 0x204)
        return 5;
    if (q->slot[0].state == 0)
        idx = 0;
    else
        idx = 1;
    if (q->slot[idx].state != 0)
        return 8;
    if (*(vu16*)0x04808094 & 0x8000)
        return 8;
    e = q->slot[idx].buf;
    F16(e, 0) = 0;
    F16(e, 4) = 0;
    F16(e, 8) = 20;
    F16(e, 10) = F16(req, 0x10) + 30;
    F16(e, 12) = 0x118;
    func_02f9702c(e + 16, w + 0x3a8, a + 8, data_02fca948);
    F16(e, 0x24) = F16(req, 0x12);
    if (F16(req, 0x10) != 0) {
        if (idx == 0)
            func_02f970a4();
        func_02f97b38(e + 0x26, FPTR(req, 0x14), F16(req, 0x10));
    }
    if (flags & 4) {
        t = (u16*)(((u32)(e + 0x24) + (F16(req, 0x10) + 2) + 3) & ~3);
        t[0] = 0xb6b8;
        t[1] = 0x1d46;
    }
    st = func_037c43d4(0x1000000);
    q->slot[idx].state = 2;
    q->slot[idx].count++;
    *(vu16*)0x04808094 = (((u32)e & 0x3fff) >> 1) | 0x8000;
    if (!((struct Bits_C604*)(a + 0x1e))->b7)
        ARM7i_02F96F94();
    func_037c4364(st);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9c7a8
extern u8 data_02fca958[];
extern void func_02f9702c(u8* dst, u8* b, u8* c, u8* d);
extern void func_02f970a4(void);
extern void func_02f97b38(u8* dst, u8* src, u32 n);
extern u8* func_037c0a00(u8* heap, u32 size);
extern void func_037c0a98(u8* heap, u8* block);
extern u32 func_037c3bc8(u32 a, u32 b);
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
int ARM7i_02F9C7A8(u8* req, u8* out)
{
    u8* w;
    u8* e;
    u8* q;
    u8* a;
    u32 stride;
    u32 flags;
    u32 sz;
    u32 total;
    u32 wep, rateAdd, durAdd;
    u16 bit;
    u16 ctl;
    u32 n;
    int copy;
    u8* p;
    u32 aid;
    u32 x;
    u32 v;
    int st;
    int rest;

    w = SHARED_PTR;
    copy = 1;
    flags = F16(w + 0x600, 0x94);
    a = w + 0x31c;
    F16(out, 2) = 1;
    q = w + 0x2c + 0x400;
    if (F16(a, 0x12) != 1)
        return 11;
    if (F16(q, 0x3c) != 0)
        return 8;
    e = FPTR(q, 0x44);
    if (F16(req, 0x10) & 0x8000) {
        if (!(F16(req, 0x10) & 2))
            F16(req, 0x14) = F16(q, 0x94);
        if (!(F16(req, 0x10) & 4))
            F16(req, 0x16) = F16(q, 0xa0);
        if (!(F16(req, 0x10) & 8))
            F16(req, 0x18) = F16(q, 0x96);
        if (!(F16(req, 0x10) & 0x10)) {
            F16(req, 0x1c) = F16(q, 0x9c);
            copy = 0;
        }
    }
    if (F16(req, 0x1c) > 0x204)
        return 5;
    bit = 2;
    n = 0;
    for (; bit != 0; bit <<= 1) {
        if (F16(req, 0x16) & bit)
            n++;
    }
    F16(q, 0x94) = F16(req, 0x14);
    if (F16(req, 0x14) & 0x8000) {
        F16(req, 0x14) &= 0x7fff;
        sz = (u32)(F16(req, 0x14) - 0xd0) >> 2;
        F16(e, 14) = 0xea;
        if (sz > 0x10000)
            return 5;
    } else {
        if (flags & 2) {
            wep = 1;
            rateAdd = 2;
            durAdd = 6;
        } else {
            wep = 0;
            rateAdd = 0;
            durAdd = 0;
        }
        sz = F16(req, 0x14) + wep;
        if (sz > wep + 0x206)
            return 5;
        F16(req, 0x14) = rateAdd + (sz * 4 + 0xd0);
        F16(e, 14) = durAdd + 0xea;
    }
    stride = (sz + 9) & ~1;
    total = stride * n;
    FPTR(q, 0x90) = func_037c0a00(w + 0x188, total + 26);
    if (FPTR(q, 0x90) == 0)
        return 8;
    F16(q, 0x3c) = 1;
    F16(q, 0x3e)++;
    F16(q, 0x96) = F16(req, 0x18);
    F16(q, 0x98) = F16(req, 0x16);
    F16(q, 0x9a) = 0;
    F16(q, 0x9c) = F16(req, 0x1c);
    F16(q, 0x9e) = F16(req, 0x12);
    F16(e, 0) = 0;
    F16(e, 2) = F16(req, 0x16);
    F16(e, 4) = 0;
    F16(e, 8) = 20;
    F16(e, 10) = F16(req, 0x1c) + 34;
    F16(e, 12) = 0x228;
    F16(e, 14) += (u16)((F16(req, 0x14) + 10) * n);
    func_02f9702c(e + 16, data_02fca958, w + 0x3a8, a + 8);
    if ((F16(req, 0x10) & 0x8000) && F16(e, 0x22) != 0xffff) {
        ctl = 0x4000;
    } else {
        F16(e, 0x22) = 0xffff;
        ctl = 0;
    }
    F16(e, 0x24) = F16(req, 0x14);
    F16(e, 0x26) = F16(req, 0x16);
    F16(e, 0x28) = F16(req, 0x1e);
    if (copy && F16(req, 0x1c) != 0) {
        func_02f970a4();
        func_02f97b38(e + 0x2a, FPTR(req, 0x20), F16(req, 0x1c));
    }
    if (flags & 4) {
        u16* t = (u16*)(((u32)(e + 0x28) + (F16(req, 0x1c) + 2) + 3) & ~3);
        t[0] = 0xb6b8;
        t[1] = 0x1d46;
    }
    F16(FPTR(q, 0x90), 12) = 0x184;
    F16(FPTR(q, 0x90), 14) = (total + 11) >> 1;
    F16(FPTR(q, 0x90), 16) = F16(req, 0x16);
    F16(FPTR(q, 0x90), 20) = n;
    F16(FPTR(q, 0x90), 22) = stride;
    F16(FPTR(q, 0x90), 24) = 0;
    p = FPTR(q, 0x90) + 26;
    for (aid = 1, bit = 2; bit != 0; bit <<= 1, aid++) {
        if (F16(req, 0x16) & bit) {
            F16(p, 0) = 0xffff;
            F16(p, 2) = 0;
            F16(p, 6) = 0;
            F16(p, 4) = aid;
            p += stride;
        }
    }
    *(vu16*)0x048080c4 = F16(req, 0x14);
    *(vu16*)0x048080c0 = F16(e, 14);
    rest = 0x10000 - F16(req, 0x1a);
    if (F16(req, 0x18) == 0) {
        x = (F16(req, 0x1c) + 34) * 4 + 96;
        if (*(vu16*)0x04808000 != 0x1440)
            x += 1000;
        x += F16(req, 0x14) * n + 904;
        v = func_037c3bc8(x + 50, 10);
        st = func_037c6ec0();
        *(vu16*)0x04808118 = v;
        *(vu16*)0x04808090 = (((u32)e & 0x3fff) >> 1) | 0x8000 | ctl;
        func_037c6ed4(st);
    } else {
        st = func_037c6ec0();
        v = func_037c3bc8((u16)(rest + *(vu16*)0x048080f8), 10);
        if (v + 3 < F16(req, 0x18)) {
            *(vu16*)0x04808118 = F16(req, 0x18) - v - 1;
            *(vu16*)0x04808090 = (((u32)e & 0x3fff) >> 1) | 0x8000 | ctl;
            func_037c6ed4(st);
        } else {
            func_037c6ed4(st);
            func_037c0a98(w + 0x188, FPTR(q, 0x90));
            F16(q, 0x3c) = 0;
            F16(q, 0x3e)--;
            return 5;
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9d144
struct Fc_D144 {
    u16 lo : 8;
    u16 b8 : 1;
    u16 mid : 5;
    u16 b14 : 1;
    u16 b15 : 1;
};
extern void func_02f98a6c(u8* frame);
extern void func_02f9cd08(u8* list, u8* node);
extern int ARM7i_02F98EB8(u16 aid);
extern void ARM7i_02F98C34(u16 aid);
extern void func_02f9cd40(int q);
extern int func_02f98f84(u16 aid);
extern void func_02f96bcc(int v);
void ARM7i_02F9D144(u8* frame, int kick)
{
    u8* w = SHARED_PTR;
    u8* list = w + 0x194;
    u8* ap = w + 0x344;
    u8* node = frame - 16;

    func_02f98a6c(frame);
    if (!(F16(frame, 8) & 2)) {
        F32(w, 0x540)++;
        if (((struct Fc_D144*)(frame + 0x14))->b8) {
            if (F16(frame, 0x24) & 1)
                F32(w, 0x554)++;
            else
                F32(w, 0x550)++;
        } else {
            if (F16(frame, 0x18) & 1)
                F32(w, 0x554)++;
            else
                F32(w, 0x550)++;
        }
    } else {
        F32(w, 0x544)++;
    }
    if (((struct Fc_D144*)(frame + 0x14))->b14)
        F32(w, 0x558)++;
    func_02f9cd08(list, node);
    F16(SHARED_PTR + 0x400, 0x2c) = 0;
    if (ARM7i_02F98EB8(F16(frame, 2)) && !(F16(frame, 0x14) & 0x2000))
        ARM7i_02F98C34(F16(frame, 2));
    if (kick) {
        if (F16(list, 8) != 0) {
            func_02f9cd40(0);
        } else if ((F16(ap, 12) == 2 || F16(ap, 12) == 3) && F16(ap, 8) == 0x40 && F16(ap, 14) != 0
                   && func_02f98f84(F16(ap, 0x88)) == 0 && F16(ap, 0x8e) == 0) {
            func_02f96bcc(1);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9e640
extern u8* func_037c0a00(u8* heap, u32 size);
extern void func_02f97f2c(int reason);
extern u16 ARM7i_02F98D48(u32 aid);
extern u32 ARM7i_02F98ED8(u32 aid);
extern void func_02f9ed5c(u8* dst, u32 a);
extern u16 func_02f9ee80(u8* dst);
extern u32 func_02f97c0c(u8* src);
extern void func_02f97be0(u8* dst, u32 v);
u8* ARM7i_02F9E640(u32 aid, u32 status, u8* ies)
{
    u8* d;
    u16 assoc;
    u32 i;
    u8* p;
    u32 n;

    d = func_037c0a00(SHARED_PTR + 0x188, 0x60);
    if (d == 0) {
        func_02f97f2c(2);
        return d;
    }
    F16(d, 12) = 0xffff;
    if (status == 0) {
        assoc = ARM7i_02F98D48(aid);
        if (assoc == 0)
            status = 19;
    } else {
        assoc = 0;
    }
    func_02f9ed5c(d + 16, ARM7i_02F98ED8(aid));
    F16(d, 0x3c) = F16(SHARED_PTR + 0x300, 0xc0);
    F16(d, 0x3e) = status;
    F16(d, 0x40) = assoc;
    if (assoc != 0)
        F16(d, 0x40) |= 0xc000;
    F16(d, 0x16) = func_02f9ee80(d + 0x42) + 6;
    F16(d, 0x22) = F16(d, 0x16) + 28;
    F16(d, 0x24) = 16;
    p = d + 0x24 + F16(d, 0x22);
    if (ies != 0) {
        n = func_02f97c0c(ies + 1);
        func_02f97be0(p++, func_02f97c0c(ies));
        func_02f97be0(p++, n & 0xff);
        i = 0;
        if (i < n) {
            for (; i < n; i++, p++) {
                func_02f97be0(p, func_02f97c0c(ies + 2 + i));
            }
        }
    } else {
        func_02f97be0(p, 0);
        func_02f97be0(p + 1, 0);
    }
    return d + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02f9d2a4
struct Fc_D2A4 {
    u16 lo : 14;
    u16 b14 : 1;
    u16 b15 : 1;
};
extern void func_02f98a6c(u8* frame);
extern void func_037c0a98(u8* heap, u8* block);
extern int ARM7i_02F98EB8(u32 aid);
extern void ARM7i_02F98C34(u32 aid);
extern u32 func_02f98e78(u32 aid);
extern void func_02f98ad8(u16 aid, u32 state);
extern void ARM7i_02F9A9AC(u8* addr, u32 alg);
extern void ARM7i_02F9AA9C(u8* addr, u32 status, u8* ies);
extern void ARM7i_02F9AB94(u8* addr, u32 status, u8* ies);
extern void ARM7i_Remove_02F98DF8(u16 aid);
extern u16* func_02f9ec70(u8* addr, u32 a, u32 b);
extern void func_02f9de78(void);
extern void func_02f9cd40(int q);
extern void func_037c133c(u32 state);
extern void func_02f96f40(void);
extern void func_02f9a950(void);
extern void ARM7i_02F992A4(u16 aid);
extern void func_02f9aa24(u8* addr, u32 reason);
void ARM7i_02F9D2A4(u8* frame, int kick)
{
    u8* s;
    u16* p;
    u8* w;
    u8* ap;
    u8* mlme;
    u8* list;
    u32 type;
    u32 aid;
    u32 i;

    w = SHARED_PTR;
    aid = F16(frame, 2);
    ap = w + 0x344;
    mlme = w + 4 + 0x400;
    list = w + 0x1a0;
    if (!(F16(frame, 8) & 2)) {
        F32(w, 0x540)++;
        if (F16(frame, 0x18) & 1)
            F32(w, 0x554)++;
        else
            F32(w, 0x550)++;
        if (ARM7i_02F98EB8(aid) && !(F16(frame, 0x14) & 0x2000))
            ARM7i_02F98C34(aid);
    } else {
        F32(w, 0x544)++;
    }
    if (((struct Fc_D2A4*)(frame + 0x14))->b14)
        F32(w, 0x558)++;
    F32(w, 0x548) += F16(frame, 12) & 0xff;
    type = F16(frame, 0x14) & 0xfc;
    switch (type) {
    case 0xb0:
        if (aid == 0 || (F16(frame, 8) & 2))
            break;
        if (F16(frame, 0x2c) == 0 && F16(frame, 0x2e) == 2 && F16(frame, 0x30) == 0) {
            func_02f98ad8(aid, 0x30);
            ARM7i_02F9A9AC(frame + 0x18, F16(frame, 0x2c));
        } else if (F16(frame, 0x2c) == 1 && F16(frame, 0x2e) == 4 && F16(frame, 0x30) == 0) {
            func_02f98ad8(aid, 0x30);
            ARM7i_02F9A9AC(frame + 0x18, F16(frame, 0x2c));
        }
        break;
    case 0x10:
    case 0x30:
        if (aid == 0)
            break;
        if (!(F16(frame, 8) & 2)) {
            if (F16(frame, 0x2e) != 0)
                break;
            if (func_02f98e78(aid) != 0x30)
                break;
            func_02f98ad8(aid, 0x40);
            if (type == 0x10)
                ARM7i_02F9AA9C(frame + 0x18, F16(frame, 0x30), frame + 0x14 + F16(frame, 0x12));
            else
                ARM7i_02F9AB94(frame + 0x18, F16(frame, 0x30), frame + 0x14 + F16(frame, 0x12));
        } else {
            ARM7i_Remove_02F98DF8(aid);
            p = func_02f9ec70(frame + 0x18, 1, 0);
            if (p != 0) {
                *p = 2;
                if (kick) {
                    func_02f9de78();
                    func_02f9cd40(1);
                } else {
                    func_02f9de78();
                }
            }
        }
        break;
    case 0xa0:
        if (F16(ap, 12) == 1) {
            if (aid != 0) {
                if (func_02f98e78(aid) > 0x30)
                    func_02f98ad8(aid, 0x30);
            } else if (F16(frame, 0x18) & 1) {
                for (i = 1; i < F16(SHARED_PTR + 0x300, 0x22); i++) {
                    if (func_02f98e78(i) > 0x30)
                        func_02f98ad8(i, 0x30);
                }
            }
        } else if (F16(ap, 8) > 0x30) {
            func_037c133c(0x30);
            func_02f96f40();
        }
        if (F16(mlme, 0) == 0x71 && frame == FPTR(mlme, 4)) {
            if (!(F16(frame, 8) & 2))
                F16(FPTR(mlme, 28), 4) = 0;
            else
                F16(FPTR(mlme, 28), 4) = 12;
            F16(mlme, 0) = 0;
            func_02f9a950();
        }
        break;
    case 0xc0:
        if (F16(ap, 12) == 1) {
            if (aid != 0) {
                if (func_02f98e78(aid) > 0x20)
                    func_02f98ad8(aid, 0x20);
            } else if (F16(frame, 0x18) & 1) {
                for (i = 1; i < F16(SHARED_PTR + 0x300, 0x22); i++) {
                    if (func_02f98e78(i) > 0x20)
                        func_02f98ad8(i, 0x20);
                }
            }
        } else if (F16(ap, 8) > 0x20) {
            func_037c133c(0x20);
            func_02f96f40();
        }
        if (F16(mlme, 0) == 0x41 && frame == FPTR(mlme, 4)) {
            if (!(F16(frame, 8) & 2))
                F16(FPTR(mlme, 28), 4) = 0;
            else
                F16(FPTR(mlme, 28), 4) = 12;
            F16(mlme, 0) = 0;
            func_02f9a950();
        }
        if (F16(frame, 0) == 1) {
            if (aid != 0) {
                s = SHARED_PTR + 0x500;
                *(u16*)(s + 0x38) &= (u16)~(1 << aid);
                ARM7i_02F992A4(aid);
            }
            func_02f9aa24(frame + 0x18, 1);
        } else if (F16(frame, 0) == 2) {
            func_02f9aa24(frame + 0x18, F16(frame, 0x2c));
        }
        break;
    }
    func_02f98a6c(frame);
    func_037c0a98(list, frame - 16);
    F16(SHARED_PTR + 0x400, 0x40) = 0;
    if (kick && F16(list, 8) != 0)
        func_02f9cd40(1);
}
#endif

#if ARM7I_FUNCTION == 0x02f9ee10
extern void func_02f97be0(u8* dst, u32 v);
extern u32 func_02f97c0c(u8* src);
u32 ARM7i_02F9EE10(u8* dst)
{
    u8* ap = SHARED_PTR + 0x344;
    u32 n;
    u32 len;
    u32 i;

    len = F16(ap, 30);
    n = 0;
    func_02f97be0(dst + n, 0);
    func_02f97be0(dst + n + 1, len & 0xff);
    n += 2;
    for (i = 0; i < len; i++) {
        func_02f97be0(dst + n, func_02f97c0c(ap + 32 + i));
        n++;
    }
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ee80
extern u16 data_02fca960[];
extern void func_02f97be0(u8* dst, u32 v);
u32 ARM7i_02F9EE80(u8* dst)
{
    u8* ap = SHARED_PTR + 0x344;
    u32 n;
    u32 i;

    n = 0;
    func_02f97be0(dst + n++, 1);
    n++;
    for (i = 0; i < 16; i++) {
        if (F16(ap, 0x62) & (1 << i)) {
            if (F16(ap, 0x60) & (1 << i))
                func_02f97be0(dst + n, (data_02fca960[i] | 0x80) & 0xff);
            else
                func_02f97be0(dst + n, data_02fca960[i] & 0xff);
            n++;
        }
    }
    func_02f97be0(dst + 1, (n - 2) & 0xff);
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x02f9f56c
extern int func_02f9736c(u8* a, u8* b);
extern void func_037c0ed8(u8* list, u8* node);
int ARM7i_02F9F56C(u8* frame)
{
    u8* ap = SHARED_PTR + 0x344;
    u8* node;

    if (F16(SHARED_PTR + 0x300, 0x4c) != 0x40)
        return 1;
    if (!func_02f9736c(frame + 30, ap + 100) || !func_02f9736c(frame + 36, ap + 130))
        return 1;
    node = frame - 16;
    F16(frame, 6) = F16(frame, 16) - 28;
    F16(node, 12) = 0x185;
    F16(node, 14) = 24;
    F16(node, 24) |= (u16)(F16(SHARED_PTR + 0x400, 0xe2) | ((*(vu16*)0x04808098 & 0x8000) >> 4)
                           | ((*(vu16*)0x04808094 & 0x8000) >> 3));
    func_037c0ed8(SHARED_PTR + 0x188, node);
    return 0;
}
#endif
