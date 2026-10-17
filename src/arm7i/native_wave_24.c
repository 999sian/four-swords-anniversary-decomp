/* ARM7i autoload functions (wave 24 slice), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02f91c2c
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern int func_02fab1a0(u32 v);
extern void func_02f90a38(int v);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
void ARM7i_02F91C2C(void)
{
    u16* msg;
    u8* w = data_02fced30;
    if (func_02fab1a0(F32(FPTR(data_02fd0d30, 0x2d4), 0x28)) != 0) {
        func_02f90a38(6);
        func_037c5794(w + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 6;
            msg[1] = 9;
            func_02f909a4(msg);
        }
        func_037c57e8(w + 0x2298);
        return;
    } else {
        F16(FPTR(w, 0x22d4), 0x24) = 2;
        func_02f90a38(6);
        func_037c5794(w + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 6;
            msg[1] = 0;
            func_02f909a4(msg);
        }
    }
    func_037c57e8(w + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02f957d4
struct Cfg_02F957D4 {
    u8* start;
    u8* end;
    u32 size;
    u32 x0c;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1c;
    u32 x20;
    u32 x24;
    u32 arg;
    u8* buf;
    u32 bufsize;
};
struct Pri_02F957D4 { u32 a, b, c, d, e, f, g; };
extern u8 data_02fd39c8[];
extern u8 data_02fd39c8_hi[];
extern u8 data_02fd3208[];
extern void func_02f88000(struct Cfg_02F957D4* cfg, struct Pri_02F957D4* pri);
void ARM7i_02F957D4(u32 arg)
{
    struct Cfg_02F957D4 cfg;
    struct Pri_02F957D4 pri;
    cfg.arg = arg;
    cfg.start = data_02fd39c8;
    cfg.end = data_02fd39c8_hi;
    cfg.size = 0x600;
    cfg.x0c = 4;
    cfg.x20 = 0;
    cfg.x24 = 8;
    cfg.buf = data_02fd3208;
    cfg.bufsize = 0x1c0;
    pri.a = 3;
    cfg.x1c = 0x40;
    pri.c = 3;
    pri.g = 4;
    pri.e = 5;
    pri.b = 7;
    pri.f = 8;
    pri.d = 9;
    func_02f88000(&cfg, &pri);
}
#endif

#if ARM7I_FUNCTION == 0x02f98c34
extern int func_02f98e78(u16 bit);
void ARM7i_02F98C34(u16 bit)
{
    if (func_02f98e78(bit) == 0x40)
        F16(SHARED_PTR, 0x534) &= (u16)~(1 << bit);
}
#endif

#if ARM7I_FUNCTION == 0x02f9a670
struct W404 { u16 state; u16 pad; u32 cnt; u32 sum; u16 fc; u16 fe; u16 f10; u16 f12; u16 idx; u16 status; u8* req; u8* out; };
extern void func_037c072c(int a, int b);
void ARM7i_02F9A670(void) {
    u8* s = SHARED_PTR;
    struct W404* w = (struct W404*)(s + 4 + 0x400);
    F16(w->out, 4) = 7;
    w->state = 99;
    func_037c072c(2, 4);
}
#endif

#if ARM7I_FUNCTION == 0x02f9d744
void ARM7i_02F9D744(u16* p)
{
    u8* s = SHARED_PTR;
    F32(s, 0x548) += (u8)p[2];
    if ((p[0] & 2) == 0) {
        F32(s, 0x540)++;
        F32(s, 0x550)++;
    } else {
        F32(s, 0x544)++;
    }
    F16(SHARED_PTR, 0x454) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1478
extern u8 data_030463b8[];
extern u8 data_030463c8[];
extern void func_02fb0fa4(u8* node);
extern void func_037c67bc(void);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void ARM7i_02FB1478(u32 id)
{
    u8* node;
    u8* m;
    u8* prev;
    m = data_030463c8;
    node = FPTR(data_030463b8, 8);
    prev = 0;
    func_037c67bc();
    func_037c5794(m);
    while (node != 0) {
        u8* dead = node;
        if (F32(node, 4) == id) {
            if (prev == 0) {
                FPTR(data_030463b8, 8) = FPTR(node, 0);
                node = FPTR(node, 0);
                func_02fb0fa4(dead);
            } else {
                FPTR(prev, 0) = FPTR(node, 0);
                node = FPTR(node, 0);
                func_02fb0fa4(dead);
            }
        } else {
            prev = node;
            node = FPTR(node, 0);
        }
    }
    FPTR(data_030463b8, 0xc) = prev;
    func_037c57e8(m);
}
#endif

#if ARM7I_FUNCTION == 0x02fb4d70
extern u8 data_02fdce00[];
extern u8* data_02fdcd00;
extern void func_02fb53ec(void* p, int v, u32 n);
extern void func_037f0ac0(void);
extern void func_037f0ac8(void);
extern void func_037f0ad0(void);
extern void func_037f0ad8(void);
extern void func_037f0ae0(void);
extern void func_037f0ae8(void);
extern void func_037f0af0(void);
extern void func_037f0af8(void);
extern void func_037f0b00(void);
extern void func_037f0b08(void);
extern void func_037f0b10(void);
extern void func_037f0b18(void);
extern void func_037f0b20(void);
extern void func_037f0b28(void);
extern void func_037f0b30(void);
extern void func_037f0b38(void);
extern void func_037f0b40(void);
extern void func_037f0b48(void);
extern void func_037f0b50(void);
extern void func_037f0b58(void);
extern void func_037f0b60(void);
extern void func_037f0b68(void);
extern void func_037f0b70(void);
extern void func_037f0b78(void);
extern void func_037f0b80(void);
extern void func_037f0b88(void);
extern void func_037f0b90(void);
extern void func_037f0b98(void);
extern void func_037f0bb8(void);
extern void func_037f0bd8(void);
extern void func_037f0bf8(void);
extern void func_037f0c38(void);
extern void func_037f0cb4(void);
extern void func_037f0e6c(void);
extern void func_037f1294(void);
extern void func_037f16bc(void);
extern void func_037f1ae4(void);
extern void func_037f1f0c(void);
extern void func_037f2334(void);
extern void func_037f275c(void);
extern void func_037f2b84(void);
extern void func_037f2fac(void);
extern void func_037f33d4(void);
extern void func_037f3a34(void);
extern void func_037f4ad4(void);
extern void func_037f5ec0(void);
extern void func_037f88f0(void);
int ARM7i_02FB4D70(void)
{
    data_02fdcd00 = data_02fdce00;
    func_02fb53ec(data_02fdce00, 0, 0x36c);
    F32(data_02fdcd00, 0x0) = 8;
    F32(data_02fdcd00, 0x4) = 0x14;
    F32(data_02fdcd00, 0x8) = 0x10;
    F32(data_02fdcd00, 0xc) = 0xa;
    F32(data_02fdcd00, 0x10) = 0x33;
    F32(data_02fdcd00, 0x14) = 0x33;
    F32(data_02fdcd00, 0x18) = 1;
    F32(data_02fdcd00, 0x1c) = 2;
    F32(data_02fdcd00, 0x20) = 2;
    F32(data_02fdcd00, 0x24) = 8;
    F32(data_02fdcd00, 0x28) = 2;
    F32(data_02fdcd00, 0x2c) = 2;
    F32(data_02fdcd00, 0x30) = 2;
    F32(data_02fdcd00, 0x34) = 2;
    F32(data_02fdcd00, 0x38) = 2;
    F32(data_02fdcd00, 0x3c) = 2;
    F32(data_02fdcd00, 0x40) = 2;
    F32(data_02fdcd00, 0x84) = 2;
    F32(data_02fdcd00, 0x88) = 2;
    F32(data_02fdcd00, 0x8c) = 8;
    F32(data_02fdcd00, 0x90) = 2;
    F32(data_02fdcd00, 0x94) = 2;
    F32(data_02fdcd00, 0x98) = 2;
    F32(data_02fdcd00, 0x9c) = 2;
    F32(data_02fdcd00, 0xa0) = 2;
    F32(data_02fdcd00, 0xa4) = 2;
    F32(data_02fdcd00, 0xa8) = 2;
    F32(data_02fdcd00, 0xec) = (u32)func_037f88f0;
    F32(data_02fdcd00, 0xf0) = (u32)func_037f5ec0;
    F32(data_02fdcd00, 0xf4) = (u32)func_037f0bf8;
    F32(data_02fdcd00, 0xf8) = (u32)func_037f0cb4;
    F32(data_02fdcd00, 0xfc) = (u32)func_037f33d4;
    F32(data_02fdcd00, 0x100) = (u32)func_037f4ad4;
    F32(data_02fdcd00, 0x2a4) = (u32)func_037f0c38;
    F32(data_02fdcd00, 0x104) = (u32)func_037f1f0c;
    F32(data_02fdcd00, 0x108) = (u32)func_037f1ae4;
    F32(data_02fdcd00, 0x10c) = (u32)func_037f3a34;
    F32(data_02fdcd00, 0x110) = (u32)func_037f16bc;
    F32(data_02fdcd00, 0x114) = (u32)func_037f1294;
    F32(data_02fdcd00, 0x118) = (u32)func_037f0e6c;
    F32(data_02fdcd00, 0x11c) = (u32)func_037f2fac;
    F32(data_02fdcd00, 0x120) = (u32)func_037f2b84;
    F32(data_02fdcd00, 0x124) = (u32)func_037f275c;
    F32(data_02fdcd00, 0x128) = (u32)func_037f2334;
    F32(data_02fdcd00, 0x16c) = (u32)func_037f0b48;
    F32(data_02fdcd00, 0x170) = (u32)func_037f0b50;
    F32(data_02fdcd00, 0x174) = (u32)func_037f0b98;
    F32(data_02fdcd00, 0x178) = (u32)func_037f0b60;
    F32(data_02fdcd00, 0x17c) = (u32)func_037f0b68;
    F32(data_02fdcd00, 0x180) = (u32)func_037f0b30;
    F32(data_02fdcd00, 0x184) = (u32)func_037f0b10;
    F32(data_02fdcd00, 0x188) = (u32)func_037f0b80;
    F32(data_02fdcd00, 0x18c) = (u32)func_037f0b88;
    F32(data_02fdcd00, 0x190) = (u32)func_037f0b90;
    F32(data_02fdcd00, 0x1d4) = (u32)func_037f0b78;
    F32(data_02fdcd00, 0x1d8) = (u32)func_037f0ad0;
    F32(data_02fdcd00, 0x1dc) = (u32)func_037f0bd8;
    F32(data_02fdcd00, 0x1e0) = (u32)func_037f0b28;
    F32(data_02fdcd00, 0x1e4) = (u32)func_037f0af8;
    F32(data_02fdcd00, 0x1e8) = (u32)func_037f0ac0;
    F32(data_02fdcd00, 0x1ec) = (u32)func_037f0ad8;
    F32(data_02fdcd00, 0x1f0) = (u32)func_037f0ae8;
    F32(data_02fdcd00, 0x1f4) = (u32)func_037f0b08;
    F32(data_02fdcd00, 0x1f8) = (u32)func_037f0ae0;
    F32(data_02fdcd00, 0x23c) = (u32)func_037f0b20;
    F32(data_02fdcd00, 0x240) = (u32)func_037f0af0;
    F32(data_02fdcd00, 0x244) = (u32)func_037f0bb8;
    F32(data_02fdcd00, 0x248) = (u32)func_037f0b58;
    F32(data_02fdcd00, 0x24c) = (u32)func_037f0ac8;
    F32(data_02fdcd00, 0x250) = (u32)func_037f0b38;
    F32(data_02fdcd00, 0x254) = (u32)func_037f0b40;
    F32(data_02fdcd00, 0x258) = (u32)func_037f0b70;
    F32(data_02fdcd00, 0x25c) = (u32)func_037f0b18;
    F32(data_02fdcd00, 0x260) = (u32)func_037f0b00;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9224
extern void func_02fbe3f0(int code);
extern int func_02fb29b4(u8* v, u32 c);
extern u32 func_02fb2980(u8* v, u32 c);
extern u32 func_02fb29dc(u8* v, u32 c);
u32 ARM7i_02FB9224(u8* v, u32 c)
{
    u32 r;
    if (c < F32(v, 0x30)) {
        if (c < F32(v, 0x2c)) {
            func_02fbe3f0(100);
            return 0;
        }
        if (c + 1 >= F32(v, 0x30))
            return 0;
        return c + 1;
    }
    if (c >= F32(v, 0x68)) {
        func_02fbe3f0(100);
        return 0;
    }
    if (func_02fb29b4(v, c + 1) != 0)
        return c + 1;
    r = func_02fb2980(v, c);
    if (r < 2 || r > F32(v, 0x38)) {
        func_02fbe3f0(100);
        return 0;
    }
    r = ((u32 (*)(u8*, u32))FPTR(FPTR(v, 0x570), 4))(v, r);
    if (r == (u32)-1)
        return 0;
    if (r == 0)
        return 0;
    return func_02fb29dc(v, r);
}
#endif

#if ARM7I_FUNCTION == 0x02fbbae4
extern u32 func_02fbe40c(void);
extern void func_02fbe3f0(u32 v);
extern u32 func_02fbbe98(u8* vol, u32 c);
extern int func_02fbbbc4(u8* vol, u32 c);
extern int func_02fbb9f0(u8* vol, u32 c, u32 v, u32 n);
u32 ARM7i_02FBBAE4(u8* vol, u32 c, u32 target)
{
    u32 next;
    int i;
    u32 saved;
    if (c < 2 || c > F32(vol, 0x38))
        return 0;
    saved = func_02fbe40c();
    next = func_02fbbe98(vol, c);
    i = 0;
    while (next != (u32)-1 && ++i < 0x1000) {
        if (next == 0) {
            func_02fbe3f0(saved);
            return 0;
        }
        if (next == target) {
            if (func_02fbbbc4(vol, c) == 0)
                break;
            if (func_02fbb9f0(vol, target, 0, 0x1000) != 0)
                return c;
            func_02fbe3f0(saved);
            return 0;
        }
        c = next;
        next = func_02fbbe98(vol, c);
    }
    func_02fbe3f0(saved);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc3bc
extern u32* func_02fbc188(u8* vol, u32 cluster, int flag);
int ARM7i_02FBC3BC(u8* vol)
{
    u32 c;
    int i;
    int free;
    u32* p;
    u32 j;
    free = 0;
    i = 2;
    p = func_02fbc188(vol, i, 0);
    if (p == 0)
        return 0;
    p += 2;
    for (; i < 0x80; i++) {
        if (*p == 0)
            free++;
        p++;
    }
    c = 0x80;
    for (;;) {
        p = func_02fbc188(vol, c, 0);
        if (p == 0)
            return 0;
        c += 0x80;
        if (c > F32(vol, 0x38))
            break;
        for (i = 0; i < 0x80; i++) {
            if (*p == 0)
                free++;
            p++;
        }
    }
    j = c - 0x80;
    while (j++ <= F32(vol, 0x38)) {
        if (*p == 0)
            free++;
        p++;
    }
    F32(vol, 0x84) = free;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0820
#pragma opt_propagation off

extern u8 data_02fdd468[];
extern u8 data_02fdd424[];
extern u8* data_02fcc1cc;
extern int func_02fc6318(void);
extern void func_02fc6350(void);
extern void func_02fc63e0(void);
int ARM7i_02FC0820(u32 id)
{
    u8* state;
    int result;
    u32 flags;
    u32 mode;
    switch (id) {
    case 0x400:
        state = data_02fdd468;
        break;
    case 0x401:
        state = data_02fdd424;
        break;
    default:
        state = data_02fcc1cc;
        break;
    }
    flags = F32(state, 0x34);
    mode = F32(state, 0x38);
    if ((flags & 0x800) && (mode & 0x380000))
        result = 1;
    else
        result = 0;
    if (result == 1 && id == 0x401 && func_02fc6318() == 0) {
        func_02fc6350();
        func_02fc63e0();
    }
    return result;
}

#pragma opt_propagation reset
#endif

#if ARM7I_FUNCTION == 0x02fca1d0
struct Slot_02FCA1D0 { struct Slot_02FCA1D0* next; u32 x4; u8* req; u32 len; };
struct Mgr_02FCA1D0 { u32 cur; struct Slot_02FCA1D0* slots; u8 pad[0x3c]; u8* active; };
extern struct Mgr_02FCA1D0 data_02fe4ca0;
struct Req_02FCA1D0 { u8 pad[0xc]; struct Req_02FCA1D0* next; };
extern u8* data_02fe4cc8;
extern u8 data_02fe4cc0[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_037c4fb4(void* q);
#pragma opt_propagation off
#pragma opt_common_subs off
void ARM7i_02FCA1D0(u8* req)
{
    u32 s = func_037c6ec0();
    int found = 0;
    struct Slot_02FCA1D0* slot;
    data_02fe4ca0.cur = F32(req, 4);
    for (slot = data_02fe4ca0.slots; slot != 0; slot = slot->next) {
        if (slot->req == req) {
            slot->req = 0;
            slot->len = F32(req, 4);
            break;
        }
    }
    if (found == 0) {
        struct Req_02FCA1D0** p = (struct Req_02FCA1D0**)&data_02fe4cc8;
        while (*p != 0)
            p = &(*p)->next;
        *(u8**)p = req;
        FPTR(req, 0xc) = 0;
        if (req == data_02fe4ca0.active)
            func_037c4fb4(data_02fe4cc0);
    }
    func_037c6ed4(s);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#endif

#if ARM7I_FUNCTION == 0x03042890
struct Link_03042890 { struct Link_03042890* prev; struct Link_03042890* next; };
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
void* ARM7i_03042890(u8* owner, struct Link_03042890* list)
{
    struct Link_03042890* node;
    struct Link_03042890* result;
    void* object;
    func_037c5794(owner + 0xdf8);
    node = list->next;
    result = 0;
    if (node != list) {
        result = node;
        node->next->prev = node->prev;
        node->prev->next = node->next;
        node->next = node;
        node->prev = node;
    }
    object = result ? (void*)result : 0;
    func_037c57e8(owner + 0xdf8);
    return object;
}
#endif
