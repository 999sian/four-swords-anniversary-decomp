struct OamAttribute { unsigned int flags, remainder; };
// 12-byte sprite descriptor: tile number, 256-colour flag, palette.
struct OamDescriptor { unsigned int tile; unsigned char is256; unsigned char pad5[3]; unsigned int palette; };
struct OamListStorage {
 void* vtable;
 OamAttribute* attributes;
 int attributeCount;
 OamDescriptor descriptors[41];
 unsigned int occupiedMask[4];
};
#include "../region.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
#define W32(p, off) (*(u32*)((u8*)(p) + (off)))
struct CardCommon { u32 pad00; u32 flag; u8 pad08[0x514]; void* thread7; };
extern "C" CardCommon data_0217dae0;
#define CARD_CMN ((u8*)&data_0217dae0)
struct CardRomTask { u32 pad; void (*cb)(u8*); u32 arg; u32 src; u32 dst; u32 len; u32 z; };
struct CardRomState { u32 base; u32 func; u32 flush; u8* cur; CardRomTask task; };
extern "C" CardRomState data_0217e004;
extern "C" u8 data_0217e030[];
extern "C" int func_020a4a80(OamListStorage* self);
#define CARD_RS ((u8*)&data_0217e004)
struct CardPullOut { u32 resetCount; u32 pulledOut; u32 (*callback)(void); };
extern "C" CardPullOut data_0217e2c0;
#define CARD_PXI ((u8*)&data_0217e2c0)
struct CardHdrBits { u32 : 5; u32 b5 : 1; u32 : 2; u32 b8 : 1; u32 : 6; u32 b15 : 1; u32 b16 : 1; };

extern "C" void _Z17Dcache_CleanByMvav(...);

extern "C" void _Z16R1h_DCFlushRangeii(...);

extern "C" void _Z17R1c_CacheCleanAllv(...);
extern "C" void _Z14R1g_CacheRangejj(...);

extern "C" void _Z20R1b_DcacheCleanRangeii(...);
extern "C" void _Z18R1b_DcacheCleanAllv(...);
extern "C" u32 _Z16R1b_WriteDispCntjjjjj(...);
extern "C" u32 _Z13func_02019704v(void);
extern "C" void _Z13R1h_EnableIrqj(u32);
extern "C" void _Z12R1b_SetBlendjj(...);
extern "C" u32 _Z23CP15_ReadControlAndMaskv(void);

extern "C" void func_02015b10(...);
extern "C" void func_020a3910(...);
extern "C" void func_0201cea0(...);

extern "C" void DC_FlushRange(...);
extern "C" void func_02017c38(...);
extern "C" u8 data_0212498c[];
extern "C" void func_02016f78(u32);
extern "C" void func_0201a064(...);
extern "C" void func_0218a848(...);
extern "C" void func_020a3a60(u32 owner, u32 target);
extern "C" u32 func_020a3ae0(void);
extern "C" u32 func_020a3b54(void);
extern "C" void func_020a3b74(void);
extern "C" void func_020a3b9c(void);
extern "C" void func_020a3be8(u32 a, u32 b);
extern "C" u32 func_020a3c58(void (*func)(u8*), u32 async);
extern "C" void func_020a3ccc(void);
extern "C" u32 func_020a3d18(u8* c, u32 restart, void* cb, void* arg);
extern "C" void func_020a3d90(u8* c);
extern "C" const void* func_020a3ddc(u32 dma);
extern "C" void func_020a3e14(u32 p, u32 len, u32 limit);
extern "C" void func_020a3e30(u32 p, u32 len, u32 limit);
extern "C" void func_020a3e8c(u32 tag, u32 data, u32 err);
extern "C" void func_020a3ec0(u32 cmd, u32 arg);
extern "C" u32 func_020a3f40(void);
extern "C" void func_020a3f80(u32 offset);
extern "C" u32 func_020a3fc8(void);
extern "C" u32 func_020a4030(void);
extern "C" void func_020a4098(u32 mask);
extern "C" void func_020a40f8(void);
extern "C" s32 func_020a4144(void* userdata, void* buffer, u32 offset, u32 length);
extern "C" void func_020a4260(void);
extern "C" void func_020a4300(u8* t);
extern "C" void func_020a437c(u8* arg);
extern "C" u32 func_020a43ac(u32 dma, u32 dst, u32 src, u32 len);
extern "C" void func_020a4460(u8* c);
extern "C" void func_020a44ac(u32 dma, u32 src, u32 dst, u32 len, void* cb, void* arg, u32 async);
extern "C" void func_020a4634(void);
extern "C" u32 func_020a46b0(void);
extern "C" void func_020a46bc(const void* src);
extern "C" void func_020a46d4(void);
extern "C" void func_020a4708(u32 tag, u32 data, u32 err);
extern "C" u32 func_020a4798(void);
extern "C" void func_020a47a8(void);
extern "C" void func_020a47e8(u32 id);
extern "C" void func_020a4838(u32 a, u32 b);
extern "C" OamListStorage* Cls_02124994__ct(OamListStorage* self);
extern "C" void Cls_02124994_vf00(void);
extern "C" OamListStorage* Cls_02124994_vf01(OamListStorage* self);
extern "C" void func_020a48e4(OamListStorage* self, OamAttribute* attrs, int count);
extern "C" void func_020a4904(OamListStorage* self, const void* src);
extern "C" void func_020a4928(OamListStorage* self);
extern "C" void func_020a4968(OamListStorage* self, int index);
extern "C" s32 func_020a49c4(OamListStorage* self, int index, u32 a, u32 b, u32 c);


extern "C" u8* func_020a3944(void);

extern "C" u32 func_020173dc(void);

extern "C" void func_0201844c(...);
extern "C" void func_02016de0(...);
extern "C" void func_020a395c(...);

extern "C" void func_0201849c(...);
extern "C" void func_02016fa8(...);
extern "C" void func_020a39cc(...);
extern "C" void func_02015918(...);

extern "C" void OS_WakeupThread(...);
extern "C" void func_02019704(...);
extern "C" void func_02017a5c(...);
extern "C" void func_020184e8(...);
extern "C" void func_02018480(...);
extern "C" u32 func_02019044(void);
extern "C" void OS_EnableIrqMask(...);
extern "C" void func_02017434(...);
extern "C" void func_021894e4(...);
extern "C" void func_0201a1dc(...);
extern "C" unsigned char data_0212499c[];

extern "C" void func_02019718(...);
extern "C" u8* func_020a3950(void);
extern "C" void func_0201a16c(...);
extern "C" void data_020de6f0(...);
extern "C" void func_020184f4(...);
extern "C" void func_020184dc(...);
extern "C" void OS_WakeupThreadDirect(...);
extern "C" u32 func_020197d8(void);
extern "C" void func_02017ce8(...);
extern "C" void func_02018c20(...);
extern "C" void func_0218aa9c(...);
extern "C" void func_02015d0c(const void*, void*, unsigned int);
extern "C" void func_02019dd4(...);
extern "C" void func_020046b9_unk(...);
extern "C" void MI_CpuFill8(void*, int, unsigned int);
extern "C" void _ZdaPv(void*);
#define EXTERN_C_DECL extern "C"

extern "C" {
// rom: 0x020a3a60 func_020a3a60
void func_020a3a60(u32 owner, u32 target)
{
    u8* c = CARD_CMN;
    u32 irq = _Z13func_02019704v();
    if (W32(c, 0x14) != owner || W32(c, 0x18) == 0) {
        func_02019dd4();
    } else {
        if (W32(c, 0x24) != target) func_02019dd4();
        if (--W32(c, 0x18) == 0) {
            W32(c, 0x14) = (u32)-3;
            W32(c, 0x24) = 0;
            OS_WakeupThread(c + 0x1c);
        }
    }
    _Z13R1h_EnableIrqj(irq);
}
// rom: 0x020a3ae0 func_020a3ae0
u32 func_020a3ae0(void)
{
    u32 r = 0;
    if (func_020197d8() == 1) {
        r = 7;
    } else {
        u8* h = func_020a3950();
        CardHdrBits* b = (CardHdrBits*)(h + 0x1b4);
        u32 ok = r;
        if (b->b8) {
            r |= 4;
            ok = 1;
        } else if (b->b5) {
            ok = 1;
        }
        if (ok) {
            if (b->b15) r |= 1;
            if (b->b16) r |= 2;
        }
    }
    return r;
}
// rom: 0x020a3b54 func_020a3b54
u32 func_020a3b54(void)
{
    return func_020a3d18(CARD_CMN, 0, 0, 0);
}
// rom: 0x020a3b74 func_020a3b74
void func_020a3b74(void)
{
    u32* c = (u32*)CARD_CMN;
    c[5] = (u32)-3;
    c[6] = 0;
    c[9] = 0;
    c[8] = 0;
    c[7] = 0;
}
// rom: 0x020a3b9c func_020a3b9c
void func_020a3b9c(void)
{
    u8* buf = (u8*)REGW(0x217da80, 0x217da60, 0x217db40);
    *(u8**)CARD_CMN = buf;
    func_02015b10(0, buf, 0x60);
    DC_FlushRange(buf, 0x60);
    _Z12R1b_SetBlendjj(0xb, func_020a3e8c);
}
// Hook list (next, arg, func) walked with interrupts off; a hook may unlink itself.
struct CardHook { CardHook* next; u32 arg; void (*func)(u32, u32, u32); };
extern "C" CardHook* data_0217e000;
// The ROM pools the list head twice; the second spelling goes through the literal address.
#define CARD_HOOKS (*(CardHook**)REGW(0x217e000, 0x217dfe0, 0x217e0c0))
// rom: 0x020a3be8 func_020a3be8
void func_020a3be8(u32 a, u32 b)
{
    u32 irq;
    CardHook** link;
    CardHook* p;
    irq = _Z13func_02019704v();
    for (p = data_0217e000, link = &CARD_HOOKS; p != 0; p = *link) {
        if (p->func) p->func(p->arg, a, b);
        if (*link == p) link = &(*link)->next;
    }
    _Z13R1h_EnableIrqj(irq);
}
// rom: 0x020a3c58 func_020a3c58
u32 func_020a3c58(void (*func)(u8*), u32 async)
{
    u8* c = CARD_CMN;
    if (async) {
        func_02017c38(c + 0x28, W32(c, 8));
        *(void (**)(u8*))(c + 0x4e8) = func;
        W32(c, 4) |= 8;
        OS_WakeupThreadDirect(c + 0x28);
    } else {
        func(c);
        func_020a3d90(c);
    }
    if (async) return 1;
    return **(u32**)c == 0;
}
// rom: 0x020a3ccc func_020a3ccc
void func_020a3ccc(void)
{
    u8* c = CARD_CMN;
    for (;;) {
        u32 irq = _Z13func_02019704v();
        for (;;) {
            if (W32(c, 4) & 8) break;
            func_02017a5c(0);
        }
        _Z13R1h_EnableIrqj(irq);
        func_020a3c58(*(void (**)(u8*))(c + 0x4e8), 0);
    }
}
// rom: 0x020a3d18 func_020a3d18
u32 func_020a3d18(u8* c, u32 restart, void* cb, void* arg)
{
    u32 irq = _Z13func_02019704v();
    while (W32(c, 4) & 4) func_02017a5c(c + 0x4f4);
    if (restart) {
        W32(c, 4) |= 4;
        *(void**)(c + 0x4ec) = cb;
        *(void**)(c + 0x4f0) = arg;
    }
    _Z13R1h_EnableIrqj(irq);
    return **(u32**)c == 0;
}
// rom: 0x020a3d90 func_020a3d90
void func_020a3d90(u8* c)
{
    void (*cb)(void*) = *(void (**)(void*))(c + 0x4ec);
    void* arg = *(void**)(c + 0x4f0);
    u32 irq = _Z13func_02019704v();
    W32(c, 4) &= ~0x4c;
    OS_WakeupThread(c + 0x4f4);
    _Z13R1h_EnableIrqj(irq);
    if (cb) cb(arg);
}
// rom: 0x020a3ddc func_020a3ddc
extern "C" const void* func_020a3ddc(u32 dma)
{
    const void* ret = 0;
    u32 isNew = (dma & 0x10) ? 1 : 0;
    dma &= ~0x10;
    if (dma <= 3) {
        if (isNew == 0) ret = (const void*)REGW(data_020de6f0, 0x20de6d0, 0x20de70c);
        else ret = (const void*)REGW(0x218aa08, 0x218a9e8, 0x218aac8);
    }
    return ret;
}
// rom: 0x020a3e14 func_020a3e14
void func_020a3e14(u32 p, u32 len, u32 limit)
{
    if (len >= limit) _Z17R1c_CacheCleanAllv();
    else _Z20R1b_DcacheCleanRangeii(p, len);
}
// rom: 0x020a3e30 func_020a3e30
void func_020a3e30(u32 p, u32 len, u32 limit)
{
    u32 m;
    if (len >= limit) {
        _Z17Dcache_CleanByMvav();
        return;
    }
    m = p & 0x1f;
    if (m) {
        p -= m;
        _Z16R1h_DCFlushRangeii(p, 0x20);
        _Z16R1h_DCFlushRangeii(p + len, 0x20);
        len += 0x20;
    }
    _Z14R1g_CacheRangejj(p, len);
    _Z18R1b_DcacheCleanAllv();
}
// Card ROM interface registers and the TWL header copy word that holds the ROM control latency.
#define CARD_AUXSPICNT  (*(volatile u16*)0x040001a0)
#define CARD_ROMCTRL    (*(volatile u32*)0x040001a4)
#define CARD_CMD_HI     (*(volatile u32*)0x040001a8)
#define CARD_CMD_LO     (*(volatile u32*)0x040001ac)
#define CARD_DATA       (*(volatile u32*)0x04100010)
#define CARD_BSWAP32(x) ((((x) & 0xff000000) >> 24) | (((x) & 0x00ff0000) >> 8) | (((x) & 0x0000ff00) << 8) | ((x) << 24))
// rom: 0x020a3e8c func_020a3e8c
void func_020a3e8c(u32 tag, u32 data, u32 err)
{
    if (tag == 11 && err != 0) {
        data_0217dae0.flag &= ~0x20;
        OS_WakeupThreadDirect(data_0217dae0.thread7);
    }
}
// rom: 0x020a3ec0 func_020a3ec0
void func_020a3ec0(u32 cmd, u32 arg)
{
    u32 hi = (arg >> 8) | (cmd << 24);
    u32 lo = arg << 24;
    while (CARD_ROMCTRL & 0x80000000) {
    }
    CARD_AUXSPICNT = (CARD_AUXSPICNT & ~0x2000) | 0xc000;
    CARD_CMD_HI = CARD_BSWAP32(hi);
    CARD_CMD_LO = CARD_BSWAP32(lo);
}
// rom: 0x020a3f40 func_020a3f40
u32 func_020a3f40(void)
{
    u8* h = func_020a3950();
    if (func_020197d8() != 1) {
        CardHdrBits* b = (CardHdrBits*)(h + 0x1b4);
        if (b->b5 && !b->b8) return 1;
    }
    return 0;
}
// rom: 0x020a3f80 func_020a3f80
void func_020a3f80(u32 offset)
{
    u32 cmd = 0xb7;
    if (func_020a3f40()) {
        cmd = 0;
    }
    func_020a3ec0(cmd, offset);
    CARD_ROMCTRL = (*(u32*)0x02fffae0 & ~0x7000000) | 0xa1000000;
}
// rom: 0x020a3fc8 func_020a3fc8
u32 func_020a3fc8(void)
{
    u32 cmd = 0xb8;
    if (func_020a3f40()) {
        cmd = 0x90;
    }
    func_020a3ec0(cmd, 0);
    CARD_ROMCTRL = ((*(u32*)0x02fffae0 & ~0x7000000) | 0xa7000000) & ~0x1fff;
    while (!(CARD_ROMCTRL & 0x800000)) {
    }
    return CARD_DATA;
}
// rom: 0x020a4030 func_020a4030
u32 func_020a4030(void)
{
    if (!(*(u32*)0x02fffc00 & 0x20000000)) {
        return 0x20;
    }
    func_020a3ec0(0xd6, 0);
    CARD_ROMCTRL = ((*(u32*)0x02fffae0 & ~0x7000000) | 0xa7000000) & ~0x1fff;
    while (!(CARD_ROMCTRL & 0x800000)) {
    }
    return CARD_DATA;
}
// rom: 0x020a4098 func_020a4098
extern "C" u32 data_02129928;
void func_020a4098(u32 mask)
{
    if (!(mask & func_020a4030())) return;
    func_020a40f8();
    if (func_020a4030() & 0x20) return;
    do {
        if (data_02129928 && func_02019044()) func_02017ce8(1);
    } while (!(func_020a4030() & 0x20));
}
// rom: 0x020a40f8 func_020a40f8
void func_020a40f8(void)
{
    func_020a3ec0(0xb5, 0);
    CARD_ROMCTRL = ((*(u32*)0x02fffae0 & ~0x7000000) | 0xa0000000) & ~0x1fff;
    while (CARD_ROMCTRL & 0x80000000) {
    }
}
// rom: 0x020a4144 func_020a4144
#pragma optimization_level 2
#pragma opt_propagation off
#pragma opt_common_subs off
s32 func_020a4144(void* userdata, void* buffer, u32 offset, u32 length)
{
    struct CardCacheState { u32 initialized; u32 offset; };
    u32 originalLength;
    u32 cached;
    originalLength = length;
    cached = ((CardCacheState*)data_0212498c)->offset;
    u8* dst = (u8*)buffer;
    goto check;
    do {
        u32* out;
        u32 sector;
        s32 count;
        sector = offset & ~0x1ff;
        out = (u32*)dst;
        count = 0x200;
        if (sector == cached) {
            out = (u32*)REGW(0x217e0c0, 0x217e0a0, 0x217e180);
        } else {
            if (sector != offset || ((u32)dst & 3) || length < (u32)count) {
                out = (u32*)REGW(0x217e0c0, 0x217e0a0, 0x217e180);
                cached = sector;
            }
            func_020a3f80(sector);
            u32 index = 0;
            u32 status;
            do {
                status = CARD_ROMCTRL;
                if (status & 0x800000) {
                    u32 value = CARD_DATA;
                    if (index < 0x80) out[index++] = value;
                }
            } while (status & 0x80000000);
        }
        if (out == (u32*)REGW(0x217e0c0, 0x217e0a0, 0x217e180)) {
            u32 within = offset - sector;
            count = 0x200 - within;
            if (length <= (u32)count) count = length;
            func_02015d0c((u8*)(within + REGW(0x217e0c0, 0x217e0a0, 0x217e180)), dst, count);
        }
        dst += count;
        offset += count;
        length -= count;
check:
        ;
    } while (length != 0);
    u32 id = func_020a3fc8();
    func_020a47e8(id);
    ((CardCacheState*)data_0212498c)->offset = cached;
    return originalLength;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma optimization_level reset
// rom: 0x020a4260 func_020a4260
void func_020a4260(void)
{
    u8* t = (u8*)W32(CARD_RS, 0xc);
    if (!t) return;
    W32(t, 0xc) += 0x200;
    W32(t, 0x10) += 0x200;
    if ((W32(t, 0x14) -= 0x200) != 0) {
        func_020a3f80(W32(t, 0xc));
        return;
    }
    {
        u8* c = CARD_CMN;
        ((void (**)(u32))W32(c, 0x50c))[1](W32(c, 0x508));
    }
    func_02016f78(0x80000);
    func_02016fa8(0x80000);
    W32(CARD_RS, 0xc) = 0;
    func_020a47e8(func_020a3fc8());
    if (W32(t, 4)) ((void (*)(u32))W32(t, 4))(W32(t, 8));
}
// rom: 0x020a4300 func_020a4300
void func_020a4300(u8* t)
{
    u32 irq = _Z13func_02019704v();
    W32(CARD_RS, 0xc) = (u32)t;
    func_02016de0(0x80000, func_020a4260);
    func_02016fa8(0x80000);
    OS_EnableIrqMask(0x80000);
    _Z13R1h_EnableIrqj(irq);
    {
        u8* c = CARD_CMN;
        ((void (**)(u32, u32, u32, u32))W32(c, 0x50c))[0](W32(c, 0x508), 0x4100010, W32(t, 0x10), 0x200);
    }
    func_020a3f80(W32(t, 0xc));
}
// rom: 0x020a437c func_020a437c
void func_020a437c(u8* arg)
{
    func_020a47e8(func_020a3fc8());
    func_020a4098(8);
    **(u32**)CARD_CMN = 0;
    func_020a3d90(CARD_CMN);
}
// rom: 0x020a43ac func_020a43ac
static inline u32 CardOutside(u32 a, u32 len, u32 lo, u32 hi)
{
    u32 r = 1;
    if (a + len > lo && a < hi) r = 0;
    return r;
}
u32 func_020a43ac(u32 dma, u32 dst, u32 src, u32 len)
{
    u32 ret = 0;
    u32 b = 0;
    u32 a = 0;
    if (dma <= 3 && len != 0 && !(dst & 0x1f) && CardOutside(dst, len, 0x1ff8000, 0x2000000)) a = 1;
    if (a) {
        u32 r = 1;
        if (dst + len > _Z23CP15_ReadControlAndMaskv() && dst < _Z23CP15_ReadControlAndMaskv() + 0x4000) r = 0;
        if (r) b = 1;
    }
    if (b && !((src | len) & 0x1ff)) ret = 1;
    return ret;
}
// rom: 0x020a4460 func_020a4460
void func_020a4460(u8* c)
{
    ((void (*)(u32, u32, u32, u32))W32(CARD_RS, 4))(0, W32(c, 0x500), W32(c, 0x4fc), W32(c, 0x504));
    func_020a47e8(func_020a3fc8());
    func_020a4098(8);
    **(u32**)CARD_CMN = 0;
}
// rom: 0x020a44ac func_020a44ac
void func_020a44ac(u32 dma, u32 src, u32 dst, u32 len, void* cb, void* arg, u32 async)
{
    u8* c = CARD_CMN;
    const void* ops;
    func_020a3910();
    if (!(func_020a3ae0() & 4)) {
        func_02019dd4();
    }
    func_020a3d18(c, 1, cb, arg);
    ops = func_020a3ddc(dma);
    W32(c, 0x50c) = (u32)ops;
    W32(c, 0x508) = ops ? (dma & 3) : (u32)-1;
    if (W32(c, 0x508) <= 3) {
        ((void (*)(u32))W32(W32(c, 0x50c), 4))(W32(c, 0x508));
    }
    src += data_0217e004.base;
    W32(c, 0x500) = dst;
    W32(c, 0x4fc) = src;
    W32(c, 0x504) = len;
    data_0217e004.task.cb = func_020a437c;
    data_0217e004.task.arg = 0;
    data_0217e004.task.src = src;
    data_0217e004.task.dst = dst;
    data_0217e004.task.len = len;
    data_0217e004.task.z = 0;
    if (data_0217e004.func == (u32)func_020a4144 && func_020a43ac(W32(c, 0x508), dst, src, len)) {
        u32 irq = _Z13func_02019704v();
        if (data_0217e004.flush) {
            func_020a3e14(W32(c, 0x500), W32(c, 0x504), W32(c, 0xc));
        }
        if (*(u32*)data_0212498c) {
            func_020a3e30(W32(c, 0x500), W32(c, 0x504), W32(c, 0x10));
        }
        _Z13R1h_EnableIrqj(irq);
        func_020a4300((u8*)&data_0217e004.task);
        if (!async) {
            func_020a46b0();
        }
    } else {
        if (data_0217e004.flush) {
            func_020a3e14(W32(c, 0x500), W32(c, 0x504), W32(c, 0xc));
        }
        func_020a3c58(func_020a4460, async);
    }
}
// rom: 0x020a4634 func_020a4634
void func_020a4634(void)
{
    W32(CARD_RS, 4) = (u32)func_020a4144;
    if (func_020197d8() == 1 && W32(func_020a3944(), 0x80)) {
        u16 id = (u16)func_020173dc();
        func_020a395c(id);
        func_020a4144(0, data_0217e030, W32(func_020a3944(), 0x80), 0x88);
        func_020a39cc(id);
        func_02017434(id);
    }
    func_0218aa9c();
}
// rom: 0x020a46b0 func_020a46b0
u32 func_020a46b0(void)
{
    return func_020a3b54();
}
// rom: 0x020a46bc func_020a46bc
void func_020a46bc(const void* src)
{
    func_02015d0c(src, data_0217e030, 0x88);
}
// rom: 0x020a46d4 func_020a46d4
void func_020a46d4(void)
{
    func_0201a064();
    data_0217e2c0.resetCount = 0;
    data_0217e2c0.pulledOut = 0;
    func_0201a16c(14, func_020a4708);
    data_0217e2c0.callback = 0;
}
// rom: 0x020a4708 func_020a4708
void func_020a4708(u32 tag, u32 data, u32 err)
{
    u32 cmd = data & 0x3f;
    if (cmd == 17) {
        u32 terminate;
        if (data_0217e2c0.pulledOut) {
            return;
        }
        terminate = 1;
        data_0217e2c0.pulledOut = 1;
        func_020a3be8(1, 0);
        if (data_0217e2c0.callback) {
            terminate = data_0217e2c0.callback();
        }
        if (terminate) {
            func_020a47a8();
        }
    } else if (cmd == 2) {
        data_0217e2c0.resetCount++;
        data_0217e2c0.pulledOut = 0;
        func_020a3be8(2, 0);
    } else {
        func_02019dd4();
    }
}
// rom: 0x020a4798 func_020a4798
u32 func_020a4798(void)
{
    return W32(CARD_PXI, 4);
}
// rom: 0x020a47a8 func_020a47a8
void func_020a47a8(void)
{
    if ((*(u16*)0x2ffffa8 & 0x8000) >> 15) func_0201cea0();
    func_0218a848();
    func_020a4838(1, 1);
    func_02015918();
    func_021894e4();
    func_02019dd4();
}
// rom: 0x020a47e8 func_020a47e8
void func_020a47e8(u32 id)
{
    volatile u32 cur = *(u32*)0x2fffc00;
    if (id != cur) {
        u32 irq = _Z13func_02019704v();
        func_020a4708(0xe, 0x11, 0);
        _Z13R1h_EnableIrqj(irq);
    }
}
// rom: 0x020a4838 func_020a4838
void func_020a4838(u32 a, u32 b)
{
    if (_Z16R1b_WriteDispCntjjjjj(0xe, a, 0) == 0)
        return;
    do {
        func_020046b9_unk(b);
    } while (_Z16R1b_WriteDispCntjjjjj(0xe, a, 0) != 0);
}
// rom: 0x020a4888 Cls_02124994__ct
OamListStorage* Cls_02124994__ct(OamListStorage* self)
{
    self->vtable = (void*)data_0212499c;
    self->attributes = 0;
    self->attributeCount = 0;
    MI_CpuFill8(self->descriptors, 0, sizeof(self->descriptors));
    MI_CpuFill8(self->occupiedMask, 0, sizeof(self->occupiedMask));
    return self;
}
// rom: 0x020a48cc Cls_02124994_vf00
void Cls_02124994_vf00(void)
{ }
// rom: 0x020a48d0 Cls_02124994_vf01
OamListStorage* Cls_02124994_vf01(OamListStorage* self)
{
    _ZdaPv(self);
    return self;
}
// rom: 0x020a48e4 func_020a48e4
void func_020a48e4(OamListStorage* self, OamAttribute* attrs, int count)
{
    if (count < 0) count = 0;
    if (count > 0x80) count = 0x80;
    self->attributes = attrs;
    self->attributeCount = count;
    func_020a4928(self);
}
// rom: 0x020a4904 func_020a4904
void func_020a4904(OamListStorage* self, const void* src)
{
    func_02015d0c(src, self->descriptors, sizeof(self->descriptors));
    func_020a4928(self);
}
// rom: 0x020a4928 func_020a4928
void func_020a4928(OamListStorage* self)
{
    if (self->attributes) {
        for (int index = 0; index < self->attributeCount; ++index) func_020a4968(self, index);
    }
}
// rom: 0x020a4968 func_020a4968
void func_020a4968(OamListStorage* self, int index)
{
    OamAttribute* attributes = self->attributes;
    if (attributes == 0) return;
    attributes[index].flags = (attributes[index].flags & 0xc1fffcff) | 0x200;
    self->occupiedMask[index / 32] &= ~(1 << (index % 32));
}
// OBJ attribute words: attr0 = y | 256-colour << 13, attr1 = x | size 1, attr2 = tile | prio | palette.
static inline void OamSet(OamAttribute* attr, u32 y, u32 is256, u32 x, u32 tile, u32 prio, u32 pal)
{
    attr->flags = (y & 0xff) | (is256 << 13) | 0x40000000 | ((x & 0x1ff) << 16);
    *(u16*)&attr->remainder = tile | (prio << 10) | (pal << 12);
}
// rom: 0x020a49c4 func_020a49c4
s32 func_020a49c4(OamListStorage* self, int index, u32 x, u32 y, u32 prio)
{
    if (self->attributes == 0) return -1;
    s32 slot = func_020a4a80(self);
    if (slot < 0) return -1;
    u32 is256 = 0;
    if (self->descriptors[index].is256) is256 = 1;
    OamSet(&self->attributes[slot], y, is256, x, self->descriptors[index].tile, prio, self->descriptors[index].palette);
    self->occupiedMask[slot / 32] |= 1 << (slot % 32);
    return slot;
}
}
