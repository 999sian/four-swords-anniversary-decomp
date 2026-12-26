/* ARM7i partition 21 functions, written from the ROM disassembly. */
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
#define REG16(a) (*(volatile u16*)(a))
#define REG32(a) (*(volatile u32*)(a))
/* ARM7 shared-area pointer (fixed address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

struct Link { struct Link* next; struct Link* prev; };
struct Flags33A { u16 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, rest:10; };
#define FLAGS33A (*(struct Flags33A*)(SHARED_PTR + 0x33a))

#if ARM7I_FUNCTION == 0x02faff28
/* Unlink and return the last node of a circular list (0 when empty). */
void* ARM7i_02FAFF28(struct Link* head)
{
    struct Link* node = head->prev;
    struct Link* result = 0;
    if (node != head) {
        result = node;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = node;
        node->next = node;
    }
    if (result != 0)
        return result;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f98bdc
struct Mask530 { u16 h0, bits, h4, mask; };
void ARM7i_02F98BDC(int bit, int val)
{
    struct Mask530* p = (struct Mask530*)(SHARED_PTR + 0x530);
    p->bits = (p->bits & ~(1 << bit)) | (val << bit);
    if (p->bits & ~p->mask)
        REG16(0x48080ac) = 8;
    else
        REG16(0x48080ae) = 8;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ba9c
int ARM7i_02F9BA9C(u8* req, u16* reply)
{
    reply[1] = 3;
    if (F16(SHARED_PTR, 0x34c) < 16)
        return 1;
    reply[3] = FLAGS33A.b4;
    reply[4] = FLAGS33A.b5 ^ FLAGS33A.b3;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6768
typedef int (*Fn02FA6768)(void* ctx, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
struct Ops02FA6768 { u8 pad[0x14]; Fn02FA6768 fn; };
struct Obj02FA6768 { u8 pad[0xd4]; void* ctx; u8 pad2[0xc]; struct Ops02FA6768* ops; u8 pad3[0x2c]; u32 f114; };
int ARM7i_02FA6768(struct Obj02FA6768* obj, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h)
{
    if (obj->ops->fn != 0) {
        obj->f114 = 0;
        return obj->ops->fn(obj->ctx, a, b, c, d, e, f, g, h);
    }
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fadb14
extern u8 data_03043d78[];
extern int func_02fad93c(u32 h, u32* a, u32* b);
extern int ARM7i_02FADAB4(u32 h, u32 addr, void* buf, u32 n);
int ARM7i_02FADB14(u8* obj)
{
    u32 addr;
    u32 out;
    u32 val;
    int ret;
    addr = F32(data_03043d78, 12);
    if (func_02fad93c(F32(obj, 0x40), &addr, &out) != 0) {
        ret = -1;
    } else {
        addr = out;
        val = 2;
        if (ARM7i_02FADAB4(F32(obj, 0x40), addr, &val, 4) != 0)
            ret = -1;
        else
            ret = 0;
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02f95a90
extern void func_037c072c(int a, int b);
extern const u32 data_02fca87c[];
struct Ent95 { u16 a, b; u32 c; };
struct S95 { u16 h0[4]; u16 h8[4]; u16 h10, h12; u8 pad[0xbc - 0x14]; struct Ent95 e[24]; };
void ARM7i_02F95A90(void)
{
    struct S95* s = (struct S95*)SHARED_PTR;
    u32 i;
    s->h10 = 0;
    s->h12 = 0;
    for (i = 0; i < 4; i++)
        s->h0[i] = s->h8[i] = 0xffff;
    for (i = 0; i < 24; i++) {
        s->e[i].a = 0xffff;
        s->e[i].b = 0;
        s->e[i].c = data_02fca87c[i];
    }
    func_037c072c(3, 12);
}
#endif

#if ARM7I_FUNCTION == 0x02fafd9c
extern int func_037c4920(char* dst, const char* fmt, ...);
extern void func_037c75d4(void* p, int v, u32 n);
extern const char data_03043e94[];
/* Formats a byte buffer 16 bytes per line into a scratch line buffer. */
void ARM7i_02FAFD9C(const u8* data, u32 len)
{
    char buf[60];
    u32 i;
    u16 pos;
    u16 count;
    count = 0;
    pos = 0;
    for (i = 0; i < len; i++) {
        func_037c4920(buf + pos, data_03043e94, data[i]);
        count++;
        pos += 3;
        if (count == 16) {
            count = 0;
            pos = 0;
            func_037c75d4(buf, 0, sizeof buf);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbc220
extern void func_02fbb48c(void);
extern void func_02fbbe98(void);
extern void ARM7i_02FBB928(void);
extern void func_02fbbf64(void);
extern void ARM7i_02FBB998(void);
extern void ARM7i_02FBB9F0(void);
extern void func_02fbbae4(void);
extern void ARM7i_02FBC108(void);
extern void ARM7i_Func_02FBBBC4(void);
extern void func_02fbbbf0(void);
struct Ops02FBC220 { void (*fn[10])(void); };
/* ROM keeps two literal-pool entries for the same table address, so the
   table is filled and published through two distinct symbols. */
extern struct Ops02FBC220 data_02fdd1f0;
extern struct Ops02FBC220 data_02fdd1f0_ops;
int ARM7i_02FBC220(u8* obj)
{
    data_02fdd1f0.fn[0] = func_02fbb48c;
    data_02fdd1f0.fn[1] = func_02fbbe98;
    data_02fdd1f0.fn[2] = ARM7i_02FBB928;
    data_02fdd1f0.fn[3] = func_02fbbf64;
    data_02fdd1f0.fn[4] = ARM7i_02FBB998;
    data_02fdd1f0.fn[5] = ARM7i_02FBB9F0;
    data_02fdd1f0.fn[6] = func_02fbbae4;
    data_02fdd1f0.fn[7] = ARM7i_02FBC108;
    data_02fdd1f0.fn[8] = ARM7i_Func_02FBBBC4;
    data_02fdd1f0.fn[9] = func_02fbbbf0;
    *(struct Ops02FBC220**)(obj + 0x570) = &data_02fdd1f0_ops;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb01fc
extern void func_037c5794(void* p);
extern void func_037c57e8(void* p);
typedef void (*Notify02FB01FC)(u32 a, u32 b, int c);
struct Ch02FB01FC { u16 used; u8 pad[0x22]; u32 flags; u8 pad2[0x70 - 0x28]; };
/* Sets or clears bit 31 of a channel's flags under the object lock; notifies on change. */
void ARM7i_02FB01FC(u8* obj, int ch, int on)
{
    struct Ch02FB01FC* c = (struct Ch02FB01FC*)(obj + ch * 0x70);
    int changed = 0;
    if (c->used == 0)
        return;
    func_037c5794(obj + 0xe28);
    if (on) {
        if (!(c->flags & 0x80000000)) {
            c->flags |= 0x80000000;
            changed = 1;
        }
    } else {
        if (c->flags & 0x80000000) {
            c->flags &= ~0x80000000;
            changed = 1;
        }
    }
    if (changed)
        ((Notify02FB01FC)F32(obj, 0xde4))(F32(obj, 0xdec), *(u32*)F32(obj, 0xdd0), 1);
    func_037c57e8(obj + 0xe28);
}
#endif

#if ARM7I_FUNCTION == 0x02fa1ab4
extern int func_02f97c0c(u8* p);
extern u16 ARM7i_02F97CAC(u8 data, u16 crc);
/* Validates the CRC-16 of the block at shared+0x318; *out gets stored|computed<<16. */
int ARM7i_02FA1AB4(u32* out)
{
    u32 crc;
    u16* hdr = (u16*)FPTR(SHARED_PTR, 0x318);
    u32 len = hdr[1];
    u8* p;
    u16 stored;
    if (len < 0xa4 || len > 0x1d6)
        return 2;
    p = (u8*)(hdr + 1);
    crc = 0;
    while (len != 0) {
        crc = ARM7i_02F97CAC(func_02f97c0c(p++), crc);
        len--;
    }
    stored = *(u16*)FPTR(SHARED_PTR, 0x318);
    if (out != 0)
        *out = stored | (crc << 16);
    return crc != stored;
}
#endif

#if ARM7I_FUNCTION == 0x02f9a474
extern void func_037c072c(int a, int b);
void ARM7i_02F9A474(void)
{
    u8* w = SHARED_PTR + 0x404;
    F16(FPTR(w, 0x1c), 4) = 7;
    F16(w, 0) = 0x35;
    func_037c072c(2, 2);
}
#endif

#if (ARM7I_FUNCTION == 0x03040cf4) || (ARM7I_FUNCTION == 0x03040d7c)
struct Dev03040FE0;
struct Request03040CF4 {
    u8 link[16];
    void* data;
    u8 pad14[20];
    void (*done)(u8*, u8*);
    u8* owner;
};
struct Queue03040CF4 {
    u8 pad0[0x18];
    struct {
        u8 irq, cpu, error, counter;
        u8 pad1c, valid;
        u16 pad1e;
        u32 lookahead;
        u32 pad24;
    } status;
    u8 mask, cpuMask, errorMask, counterMask;
    struct Dev03040FE0** dev;
    u8 pad30[12];
    int (*submit)(struct Dev03040FE0**, void*, struct Request03040CF4*);
    void* owner;
    u8 pad44[0x2f0 - 0x44];
    int (*notify)(void*, u32, u32*);
    u32 active;
};
extern int ARM7i_03040FE0(struct Dev03040FE0** dev, u32 addr, void* data, u32 size, u32 flags, void* user);
#endif

#if ARM7I_FUNCTION == 0x03040cf4
extern void* ARM7i_03040BB8(u8* obj);
extern void ARM7i_03040C3C(u8* owner, u8* request);
int ARM7I_03040CF4(u8* obj)
{
    struct Queue03040CF4* q = (struct Queue03040CF4*)obj;
    int result = 0;
    struct Request03040CF4* r;
    if (q->active) {
        r = ARM7i_03040BB8(obj);
        if (!r) {
            result = 2;
        } else {
            r->done = ARM7i_03040C3C;
            r->owner = obj;
            if (q->submit)
                result = q->submit(q->dev, r->data, r);
            else
                result = ARM7i_03040FE0(q->dev, 0x400, r->data, 16, 0x269, r);
        }
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x03040d7c
extern int ARM7i_Close_02FB0F30(u8* obj);
extern void ARM7i_Call_03041288(u32* dev);
int ARM7I_03040D7C(struct Queue03040CF4* q)
{
    int status = 0;
    int done = 0;
    u32 defer = 0;
    u8 ackError[4];
    u8 ackCpu[4];
    u32 pending[2];

    while (!done) {
        u8 irq = 0;
        u32 lookahead = 0;
        if (q->submit) {
            status = q->submit(q->dev, pending, 0);
            if (status)
                goto checked;
            if (pending[0] & 2)
                lookahead = pending[1];
            if (!(pending[0] & 1) || !(q->mask & 0xd0))
                goto checked;
        }
        status = ARM7i_03040FE0(q->dev, 0x400, &q->status, sizeof(q->status), 0x259, 0);
        if (!status) {
            irq = q->status.irq & q->mask;
            if (!q->submit) {
                if (irq & 1) {
                    irq &= 0xfe;
                    if (q->status.valid & 1)
                        lookahead = q->status.lookahead;
                }
            } else {
                irq &= 0xfe;
            }
        }
    checked:
        if (status)
            goto next;
        if (!irq && !lookahead) {
            done = 1;
            goto next;
        }
        if (lookahead) {
            status = q->notify(q->owner, lookahead, &defer);
            if (status)
                goto next;
        }
        if ((irq & 0x40) >> 6) {
            u8 bits = q->status.cpu & q->cpuMask;
            q->status.cpu &= (u8)~bits;
            ackCpu[0] = bits;
            ackCpu[1] = 0;
            ackCpu[2] = 0;
            ackCpu[3] = 0;
            status = ARM7i_03040FE0(q->dev, 0x401, ackCpu, sizeof(ackCpu), 0x15a, 0);
            if (status)
                goto next;
        }
        if ((irq & 0x80) >> 7) {
            u8 bits = q->status.error & 15;
            q->status.error &= (u8)~bits;
            ackError[0] = bits;
            ackError[1] = 0;
            ackError[2] = 0;
            ackError[3] = 0;
            status = ARM7i_03040FE0(q->dev, 0x402, ackError, sizeof(ackError), 0x15a, 0);
            if (status)
                goto next;
        }
        if ((irq & 0x10) >> 4) {
            if (q->status.counter & q->counterMask & 1)
                status = ARM7i_Close_02FB0F30((u8*)q);
            else
                status = 0;
        }
    next:
        if (status)
            break;
        if (!q->active)
            defer = 0;
        if (defer)
            break;
    }
    if (!status && !defer)
        ARM7i_Call_03041288((u32*)q->dev);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03040318
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int ARM7i_03040108(u8* ctx, u8* ch, u8* pkt);
typedef void (*Notify03040318)(u32, void*, u32);
void ARM7I_03040318(u8* ctx, u8* report, int count, u32 source)
{
    int i;
    u32 total = 0;
    int notify = 0;
    u8* node;
    func_037c5794(ctx + 0xe28);
    for (i = 0; i < count; ++i, report += 2) {
        u32 id = report[0];
        u8* ch;
        if (id >= 9)
            break;
        ch = ctx + id * 0x70;
        if (id == 0) {
            F32(ch, 0x34) += report[1];
        } else {
            F32(ch, 0x38) += report[1];
            notify = 1;
        }
        total += report[1];
    }
    if (notify)
        ((Notify03040318)F32(ctx, 0xde4))(F32(ctx, 0xdec), FPTR(FPTR(ctx, 0xdd0), 0), 0);
    func_037c57e8(ctx + 0xe28);
    if (total) {
        for (node = FPTR(ctx, 0xdd0); node; node = FPTR(node, 0)) {
            u8* ch = FPTR(node, 0x34);
            if (S32(ch, 0x68) > 0)
                ARM7i_03040108(ctx, ch, 0);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x03040410
struct Req03040410 { u8 pad[0x10]; u32 f10; u32 f14; u8 pad2[8]; u32 result; u8 pad3[4]; void (*cb)(u32 a, struct Req03040410* req); u32 arg; };
struct Obj03040410 { u8 pad[0x2c]; u32 f2c; u8 pad2[4]; u32 align; u32 f38; };
extern int func_03040fe0(u32 a, u32 b, u32 c, u32 d, u32 e, struct Req03040410* f);
int ARM7i_03040410(struct Obj03040410* obj, struct Req03040410* req, u32 len)
{
    int sync = 1;
    int ret;
    u32 size;
    if (req->cb != 0)
        sync = 0;
    size = (len + obj->align) & ~obj->align;
    if (size > req->f14) {
        if (req->cb != 0) {
            req->result = 14;
            req->cb(req->arg, req);
        }
        return 14;
    }
    ret = func_03040fe0(obj->f2c, obj->f38, req->f10, size, sync ? 0x299 : 0x2a9, sync ? 0 : req);
    if (sync)
        req->result = ret;
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ff34
extern int func_02f9eda8(u8* p, int n);
extern void func_037c74b4(int value, void* dst, u32 size);
struct Info02F9FF34 { u8* p; u16 h4; u16 h6; u16 id; u16 flags; u16 mode; u8 pad[44 - 14]; };
extern void func_02fa0a28(struct Info02F9FF34* info);
extern int func_02f9e9a8(u8* p);
extern void func_02f9de60(void);
void ARM7i_02F9FF34(u8* obj)
{
    struct Info02F9FF34 info;
    if (func_02f9eda8(obj + 30, 0x50) != 0)
        return;
    if (!(F16(obj, 36) & 1) && !(F16(obj, 8) & 0x8000))
        return;
    func_037c74b4(0, &info, sizeof info);
    info.p = obj + 44;
    info.id = F16(obj, 6);
    if (FLAGS33A.b1 == 0)
        info.mode = 0x800;
    func_02fa0a28(&info);
    if ((info.flags & 1) == 1 && func_02f9e9a8(obj + 30) != 0)
        func_02f9de60();
}
#endif

#if ARM7I_FUNCTION == 0x02f9347c
extern u8 data_02fced30[];
extern u8 data_02fd0d30[];
extern void func_037c5794(void* p);
extern void func_037c57e8(void* p);
extern u16* func_02f90940(void);
extern void func_02f909a4(void);
extern void func_02f90a38(int a);
extern int func_02fad228(u32 h, u32* args);
void ARM7i_02F9347C(u32* req)
{
    u8* g = data_02fced30;
    int err = 0;
    u8* dev = FPTR(data_02fd0d30, 0x2d4);
    u32 h = F32(dev, 40);
    u32 args[2];
    u16* m;
    if (F16(dev, 36) != 3 && F16(FPTR(g, 0x22d4), 36) != 4) {
        func_037c5794(g + 0x2298);
        m = func_02f90940();
        if (m != 0) {
            m[0] = 16;
            m[1] = 3;
            func_02f909a4();
        }
        func_037c57e8(g + 0x2298);
        return;
    } else {
        args[0] = req[1];
        args[1] = req[2];
        if (func_02fad228(h, args) != 0)
            err = 9;
        func_037c5794(g + 0x2298);
        func_02f90a38(16);
        m = func_02f90940();
        if (m != 0) {
            m[0] = 16;
            m[1] = err;
            func_02f909a4();
        }
    }
    func_037c57e8(g + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02fbf51c
extern void func_02fb5394(void* dst, const void* src, u32 n);
extern void func_03043280(u8* a, u8* b, u8* c);
extern int ARM7i_Call79BC_02FB80E4(u8* a, u8* b);
extern void ARM7i_02FBAFD8(u8* a, u8* b, u8* c);
void ARM7i_02FBF51C(u8* obj, u8* flags, int full)
{
    u8* p = FPTR(obj, 0x640);
    u8* src = FPTR(p, 4);
    func_02fb5394(obj, src, 8);
    F8(obj, 8) = 0;
    func_02fb5394(obj + 10, src + 8, 3);
    F8(obj, 13) = 0;
    func_03043280(obj + 0x20e, obj, obj + 10);
    F8(obj, 0x21c) = F8(src, 11);
    F16(obj, 0x21e) = F16(src, 22);
    F16(obj, 0x220) = F16(src, 24);
    F32(obj, 0x224) = F32(src, 28);
    if (full) {
        if (ARM7i_Call79BC_02FB80E4(p, obj + 14) != 0)
            return;
        F8(obj, 14) = F8(obj, 15) = 0;
        ARM7i_02FBAFD8(obj + 14, obj, obj + 10);
        *flags |= 0x80;
    } else {
        F8(obj, 14) = F8(obj, 15) = 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x03042a1c
struct Sd03042A1C { u32 busy; u32 status; };
extern struct Sd03042A1C data_03045d2c;
extern u32 data_03045d30;
extern void func_02fb1a10(u32 dev, int id, u32* out, u32 n);
extern int func_03040fe0(u32 dev, u32 reg, void* buf, u32 len, u32 a, u32 b);
int ARM7i_03042A1C(u32 dev, void* buf, u32 len)
{
    u32 info[4];
    int count;
    int ret;
    u32 st;
    func_02fb1a10(dev, 2, info, 16);
    data_03045d2c.status = st = 0;
    count = 1000;
    while (count-- != 0 && st == 0) {
        if (func_03040fe0(dev, 0x450, &data_03045d30, 4, 0x259, 0) != 0)
            return -1;
        st = data_03045d2c.status &= 0xff;
    }
    if (st != 0) {
        ret = func_03040fe0(dev, info[0], buf, len, 0x25a, 0);
        if (ret != 0)
            ret = -1;
    } else {
        ret = -1;
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2288
struct Pm02FC2288 { u8* a; u8* b; u8* ctx; };
extern struct Pm02FC2288 data_02fcc1c4;
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_02FC21E0(u32 us);
extern int ARM7i_ContainsMask(u32 value, u32 mask);
extern void ARM7i_Setup4804_02FC43FC(void);
extern u16 ARM7i_02FC49BC(u32 setMask, u32 clrMask, int force);
extern void ARM7i_02FC2F5C(u16* out, u16* reg);
extern void ARM7i_02FC3208(int restart);
u16 ARM7I_02FC2288(void)
{
    u16 v;
    u32 saved38;
    u32 saved34;
    ARM7i_Call67BC_02FC2258();
    saved38 = F32(data_02fcc1c4.ctx, 0x38);
    saved34 = F32(data_02fcc1c4.ctx, 0x34);
    F32(data_02fcc1c4.ctx, 0x34) = 0;
    ARM7i_02FC21E0(2000);
    if (ARM7i_ContainsMask(REG16(0x0400481e), 0x4000) != 0) {
        v = 0x700;
    } else {
        ARM7i_Setup4804_02FC43FC();
        ARM7i_02FC49BC(0xf93f0008, 0, 0);
        ARM7i_02FC2F5C(&v, (u16*)0x0400480c);
        v = (v & 0x1e00) >> 1;
    }
    if (!F32(data_02fcc1c4.ctx, 0x34)) {
        if (v == 0x500 || v == 0x600)
            ARM7i_02FC3208(1);
        else
            ARM7i_02FC3208(0);
    } else {
        ARM7i_02FC3208(1);
    }
    ARM7i_Call67BC_02FC2258();
    F32(data_02fcc1c4.ctx, 0x34) |= saved34;
    F32(data_02fcc1c4.ctx, 0x38) = saved38;
    return F32(data_02fcc1c4.ctx, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc452c
extern void ARM7i_03043BB4(u16* reg, u16 value);
extern u8* data_02fcc1cc;
#define SET_CLOCK(value) ARM7i_03043BB4((u16*)0x04004824, value)
u16 ARM7I_02FC452C(u16 speed)
{
    u16 rate = (speed >> 11) & 15;
    speed = (u16)(speed & 0x700) >> 8;
    switch (speed) {
    case 0:
        if (rate > 12)
            SET_CLOCK(0x110);
        else if (rate > 6)
            SET_CLOCK(0x120);
        else if (rate == 1)
            SET_CLOCK(0x180);
        else
            SET_CLOCK(0x140);
        break;
    case 1:
        if (rate == 1)
            SET_CLOCK(0x110);
        else if (rate <= 5)
            SET_CLOCK(0x108);
        else if (rate <= 9)
            SET_CLOCK(0x104);
        else
            SET_CLOCK(0x102);
        break;
    case 2:
        if (rate > 4)
            SET_CLOCK(0x100);
        else
            SET_CLOCK(0x101);
        break;
    case 3:
        SET_CLOCK(0x100);
        break;
    default:
        if (speed != 7)
            SET_CLOCK(0x100);
        break;
    }
    return F32(data_02fcc1cc, 0x34);
}
#undef SET_CLOCK
#endif

#if ARM7I_FUNCTION == 0x02fafe2c
struct Req02FAFE2C { u8 pad[0xc]; u32 f0c; u32 f10; u32 cap; u32 size; u8 pad2[4]; int result; u8 pad3[4]; u32 f28; u8 pad4[4]; u32 hdr; };
extern int ARM7i_02FB0E34(u8* q, u8* hdr, u32 timeout);
extern struct Req02FAFE2C* func_03042890(u8* obj, u8* pool);
extern int ARM7i_03040410(u8* obj, struct Req02FAFE2C* req, u32 len);
extern int func_030404bc(u8* obj, struct Req02FAFE2C* req, int a);
extern void ARM7i_030428F4(u8* obj, struct Req02FAFE2C* req, u8* pool);
int ARM7i_02FAFE2C(u8* obj, struct Req02FAFE2C** out)
{
    u32 raw;
    int ret;
    struct Req02FAFE2C* req = 0;
    u8* hdr = (u8*)&raw;
    *out = 0;
    ret = ARM7i_02FB0E34(obj + 0xe40, hdr, 2000);
    if (ret != 0)
        goto end;
    if (hdr[0] != 0) {
        ret = 19;
        goto end;
    }
    if (ret != 0) {
        ret = 19;
        goto end;
    }
    req = func_03042890(obj, obj + 0xddc);
    if (req == 0) {
        ret = 2;
        goto end;
    }
    req->hdr = raw;
    req->size = F16(hdr, 2) + 6;
    if (req->size > req->cap) {
        ret = 19;
        goto end;
    }
    req->f28 = 0;
    ret = ARM7i_03040410(obj + 0xe40, req, req->size);
    if (ret != 0)
        goto end;
    ret = func_030404bc(obj, req, 0);
    req->result = ret;
    if (ret == 0)
        *out = req;
end:
    if (ret != 0 && req != 0) {
        req->f10 = req->f0c;
        ARM7i_030428F4(obj, req, obj + 0xddc);
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fc9f9c
extern void func_037c75d4(void* p, int v, u32 n);
extern u8* func_03043280(u8* a, const char* name, const char* ext);
extern s8* ARM7i_02FBAFD8(s8* a, const char* name, const char* ext);
/* Lower-cases up to 10 name / 4 extension characters into stack copies as selected by flags. */
int ARM7I_02FC9F9C(u8* entry, s8* lfn, u32 flags, const char* name, const char* ext)
{
    union { u32 word; char bytes[4]; } extbuf;
    char nbuf[10];
    char* p;
    const char* src = name;
    int i;
    const char* e = ext;
    if (!(flags & 0x18))
        return 0;
    if (flags & 8) {
        p = nbuf;
        func_037c75d4(nbuf, 0, sizeof nbuf);
        for (i = 0; i < 10; i++) {
            if (*src == 0)
                break;
            if (*src >= 'A' && *src <= 'Z')
                *p++ = *src++ + 0x20;
            else
                *p++ = *src++;
        }
        name = nbuf;
    }
    if (flags & 16) {
        extbuf.word = 0;
        char* dst = extbuf.bytes;
        src = ext;
        for (i = 0; i < 4; i++) {
            if (*src == 0)
                break;
            if (*src >= 'A' && *src <= 'Z')
                *dst++ = *src++ + 0x20;
            else
                *dst++ = *src++;
        }
        e = extbuf.bytes;
    }
    func_03043280(entry, name, e);
    if (flags & 0x80) {
        lfn[0] = lfn[1] = 0;
        ARM7i_02FBAFD8(lfn, name, e);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9d10
int ARM7i_02FB9D10(u8* fs, u8* bpb)
{
    u32 limit;
    u32 fatsz;
    u32 q;
    F32(fs, 0x70) = F16(bpb, 24);
    F8(fs, 0x62) = F8(bpb, 16);
    F32(fs, 0x3c) = F16(bpb, 14);
    F32(fs, 0x2c) = F32(fs, 0x70) * F8(fs, 0x62) + F32(fs, 0x3c);
    F32(fs, 0x40) = ((int)F16(fs, 0x64) + 15) / 16;
    F32(fs, 0x30) = F32(fs, 0x2c) + F32(fs, 0x40);
    F32(fs, 0x38) = (F32(fs, 0x68) - F32(fs, 0x30)) / F8(fs, 0x58) + 1;
    fatsz = F32(fs, 0x70);
    F32(fs, 0x28) = F32(fs, 0x38) < 0xff7 ? 3 : 4;
    if (F32(fs, 0x28) == 3)
    {
        q = fatsz / 3;
        limit = (q << 10) + (fatsz - q * 3) * 341;
    }
    else
        limit = fatsz << 8;
    limit--;
    if (F32(fs, 0x38) > limit)
        F32(fs, 0x38) = limit;
    if (F32(fs, 0x38) >= 0xfff0 && F32(fs, 0x38) <= 0xffff)
        F32(fs, 0x38) = 0xffef;
    F32(fs, 0x7c) = (u16)(F32(fs, 0x38) >> 5);
    if (F32(fs, 0x7c) < 2)
        F32(fs, 0x7c) = 2;
    F32(fs, 0x80) = F32(fs, 0x7c);
    F16(fs, 0x88) = 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd7d0
struct Node02FBD7D0 { struct Node02FBD7D0* next; struct Node02FBD7D0* prev; u32 f8; int state; int refs; u32 owner; };
struct Pool02FBD7D0 { u32 f0; u32 f4; struct Node02FBD7D0* used; struct Node02FBD7D0* free; int max; int nfree; u32 f18; int low; int fails; };
extern void ARM7i_02FBD6E8(struct Pool02FBD7D0* pool, struct Node02FBD7D0* node);
extern void func_02fbe3f0(u32 err);
struct Node02FBD7D0* ARM7i_02FBD7D0(u32 owner, struct Pool02FBD7D0* pool)
{
    struct Node02FBD7D0* victim = 0;
    int count = 0;
    struct Node02FBD7D0* n = 0;
    struct Node02FBD7D0* p;
    int i;
    if (pool->free != 0) {
        n = pool->free;
        pool->free = n->next;
        pool->nfree--;
    }
    p = pool->used;
    if (p != 0) {
        i = 0;
        while (p != 0) {
            if (p->state == 3 && p->refs == 0) {
                victim = p;
                count++;
            }
            p = p->next;
            if (i++ > pool->max) {
                func_02fbe3f0(103);
                return 0;
            }
        }
        if (n == 0 && victim != 0) {
            ARM7i_02FBD6E8(pool, victim);
            if (victim->next != 0)
                victim->next->prev = victim->prev;
            if (victim->prev != 0)
                victim->prev->next = victim->next;
            if (pool->used == victim)
                pool->used = victim->next;
        }
    }
    if (n == 0)
        n = victim;
    if (n != 0) {
        if (pool->nfree + count < pool->low)
            pool->low = pool->nfree + count;
        n->refs = 0;
        n->state = 1;
        n->owner = owner;
    } else {
        pool->fails++;
        func_02fbe3f0(111);
    }
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x02f91aec
struct G02F91AEC { u8 pad[0x2298]; u8 lock[0x3c]; u8* dev; };
extern struct G02F91AEC data_02fced30;
extern u8 data_02fd0d30[];
extern void func_037c5794(void* p);
extern void func_037c57e8(void* p);
extern u16* func_02f90940(void);
extern void func_02f909a4(void);
extern void func_02f90a38(int a);
extern int ARM7i_02FAB130(u32 h);
extern void ARM7i_02FAD070(u32 h, int a);
extern int ARM7i_Read_02FAD0B8(u32 h, u8* count, u16* rates);
extern int ARM7i_02F9538C(u16 rate);
void ARM7i_02F91AEC(void)
{
    struct G02F91AEC* g = &data_02fced30;
    u8 count;
    u16 rates[32];
    int i;
    u16 mask;
    u16* m;
    if (ARM7i_02FAB130(F32(FPTR(data_02fd0d30, 0x2d4), 40)) != 0) {
        func_037c5794(g->lock);
        func_02f90a38(5);
        m = func_02f90940();
        if (m != 0) {
            m[0] = 5;
            m[1] = 9;
            func_02f909a4();
        }
        func_037c57e8(g->lock);
        return;
    } else {
        ARM7i_02FAD070(F32(g->dev, 40), 127);
        mask = 0;
        count = 0;
        if (ARM7i_Read_02FAD0B8(F32(g->dev, 40), &count, rates) == 0) {
            for (i = 0; i < count; i++)
                mask |= (u16)(1 << ARM7i_02F9538C(rates[i]));
            F16(g->dev, 0x9e) = mask;
        }
        F16(g->dev, 0x24) = 3;
        func_037c5794(g->lock);
        func_02f90a38(5);
        m = func_02f90940();
        if (m != 0) {
            m[0] = 5;
            m[1] = 0;
            func_02f909a4();
        }
    }
    func_037c57e8(g->lock);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d910
/* NEAR: 9 words; register allocation/scheduling of the timer|VCOUNT limit expression differs. */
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
        u32 lo;
        u32 t;
        u32 hi;
        int i;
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
        limit = (((hi & 0x3fffc0) * 2 + ((0x107 - REG16(0x04000006)) * 127)) >> 1) & 0x3fffc0;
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

#if ARM7I_FUNCTION == 0x03041c30
extern u32 ARM7i_WordDifference10Minus14_0304178C(void* pkt);
extern u8* func_0304177c(void* pkt);
extern u32 func_03041784(void* pkt);
extern int func_03041628(void* pkt, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
#define SWAP16_03041C30(x) ((((x) & 0xff00) >> 8) | (((x) & 0xff) << 8))
/* Rewrites an Ethernet II frame header as 802.3 + LLC/SNAP. */
int ARM7i_03041C30(void* dev, void* pkt)
{
    u8 hdr[14];
    u8* d;
    u32 type;
    if (ARM7i_WordDifference10Minus14_0304178C(pkt) < 10)
        return 2;
    d = func_0304177c(pkt);
    func_037c7668(d, hdr, 6);
    if (hdr[0] == 0 && hdr[1] == 0 && hdr[2] == 0 && hdr[3] == 0 && hdr[4] == 0 && hdr[5] == 0)
        return 14;
    type = F16(d, 12);
    if ((u16)SWAP16_03041C30(type) < 0x600)
        return 0;
    func_037c7668(d, hdr, 6);
    func_037c7668(d + 6, hdr + 6, 6);
    *(u16*)(hdr + 12) = SWAP16_03041C30(func_03041784(pkt) - 6);
    if (func_03041628(pkt, 8) != 0)
        return 2;
    d = func_0304177c(pkt);
    func_037c7668(hdr, d, 14);
    d[14] = 0xaa;
    d[15] = 0xaa;
    d[16] = 3;
    d[17] = 0;
    d[18] = 0;
    d[19] = 0;
    F16(d, 20) = type;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa4ab0
/* NEAR: 8 words; ROM stores the two stack args of the alloc call before reloading obj+0x128. */
struct Ops02FA4AB0 {
    void* ctx;
    u8 pad[0x20];
    int (*get)(void* ctx, u8* out);
    u8 pad2[0xc];
    void* (*alloc)(void* ctx, int a, int b, int c, u32* len, u8** body);
};
extern void func_02fa2230(u8* dst, u8* src, u32 n);
extern void func_02fa3c50(u8* p, u32 n);
extern void func_02fa4994(u8* obj, u8* peer, int ver, u8* addr, u32 type, void* frame, u32 len, u8* mic);
void ARM7i_02FA4AB0(u8* obj, int a1, int a2)
{
    u32 len;
    u8* body;
    u8 addr[8];
    int info;
    int ver = 2;
    void* frame;
    u16 v;
    u8* mic;
    if (F32(obj, 0x164) != 16)
        ver = 1;
#define OPS (*(struct Ops02FA4AB0**)(obj + 0x128))
    if (OPS->get(OPS->ctx, addr) < 0)
        return;
    frame = OPS->alloc(OPS->ctx, 3, 0, 95, &len, &body);
#undef OPS
    if (frame == 0)
        return;
    body[0] = F32(obj, 0x160) == 2 ? 2 : 254;
    info = ver | 0x800;
    if (F32(obj, 0xa4) != 0)
        info |= 0x100;
    if (a1 != 0)
        info |= 0x400;
    if (a2 != 0)
        info |= 8;
    v = info;
    body[1] = v >> 8;
    body[2] = v;
    body[3] = 0;
    body[4] = 0;
    func_02fa2230(body + 5, obj + 0xfc, 8);
    func_02fa3c50(obj + 0xfc, 8);
    body[93] = 0;
    body[94] = 0;
    mic = 0;
    if (info & 0x100)
        mic = body + 77;
    func_02fa4994(obj, obj + 36, ver, addr, 0x888e, frame, len, mic);
}
#endif

#if ARM7I_FUNCTION == 0x02f9e7b8
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_02f97f2c(int err);
extern u16 ARM7i_02F98D48(u8* sta);
extern u8* ARM7i_02F98ED8(u8* sta);
extern void func_02f9ed5c(u8* dst, u8* addr);
extern int func_02f9ee80(u8* p);
extern void func_02f97be0(u8* p, u8 v);
extern u8 func_02f97c0c(u8* p);
u8* ARM7i_02F9E7B8(u8* sta, u16 status, u8* ie)
{
    u8* buf;
    u16 aid;
    u32 i;
    u8* p;
    u32 n;
    buf = func_037c0a00(SHARED_PTR + 0x188, 0x60);
    if (buf == 0) {
        func_02f97f2c(2);
        return buf;
    }
    F16(buf, 12) = 0xffff;
    if (status == 0) {
        aid = ARM7i_02F98D48(sta);
        if (aid == 0)
            status = 19;
    } else {
        aid = 0;
    }
    func_02f9ed5c(buf + 16, ARM7i_02F98ED8(sta));
    F16(buf, 60) = F16(SHARED_PTR, 0x3c0);
    F16(buf, 62) = status;
    F16(buf, 64) = aid | 0xc000;
    F16(buf, 22) = func_02f9ee80(buf + 66) + 6;
    F16(buf, 34) = F16(buf, 22) + 28;
    F16(buf, 36) = 48;
    p = buf + 36 + F16(buf, 34);
    if (ie != 0) {
        n = func_02f97c0c(ie + 1);
        func_02f97be0(p, func_02f97c0c(ie));
        func_02f97be0(p + 1, n);
        p += 2;
        ie += 2;
        for (i = 0; i < n; i++) {
            func_02f97be0(p, func_02f97c0c(ie + i));
            p++;
        }
    } else {
        func_02f97be0(p, 0);
        func_02f97be0(p + 1, 0);
    }
    return buf + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8848
/* NEAR: 4 bytes short; ROM moves the second func_02fba890 result to r1 (mov r1,r0) before the range check. */
extern u8* data_02fdcd00;
extern int func_02fb9698(void);
extern u32 func_02fba890(u8* vol, u32 cl);
extern u32* func_02fb9104(u8* vol);
extern u32* func_02fb9404(void);
extern void func_02fb954c(u32 h);
extern void func_02fbe754(u32* d);
extern void func_02fbe3f0(u32 err);
extern u32 func_02fb29dc(u8* vol);
extern u8* func_030435f0(u8* vol, u32 c);
extern void func_02fbc81c(u32 lock);
extern void ARM7i_CopyEntry_02FB9604(u32 h, u8* e);
extern void func_02fbc828(u32 lock);
extern void func_02fbd30c(u8* e);
extern u32 func_02fb9374(u8* vol, u32 c, int a);
extern void func_02fb92f4(u32 h, u32 vol, u32 c, u32 pos);
u32* ARM7i_02FB8848(u32* arg)
{
    u32* d;
    u8* vol;
    u32 cl;
    u32 c;
    u8* e;
    u32 n;
    vol = (u8*)arg[0];
    if (func_02fb9698() == 0) {
        func_02fbe3f0(102);
        return 0;
    }
    if (func_02fba890(vol, arg[1]) == 0)
        return func_02fb9104(vol);
    d = func_02fb9404();
    if (d == 0)
        return 0;
    d[0] = (u32)vol;
    cl = func_02fba890(vol, arg[1]);
    if (cl < 2 || cl > F32(vol, 0x38)) {
        if (d != 0) {
            func_02fb954c(d[1]);
            func_02fbe754(d);
        }
        func_02fbe3f0(101);
        return 0;
    }
    c = func_02fb29dc(vol);
    d[0] = (u32)vol;
    d[2] = c;
    d[3] = c;
    d[4] = 0;
    d[5] = 0;
    e = func_030435f0(vol, c);
    d[7] = (u32)e;
    if (e != 0) {
        func_02fbc81c(F32(data_02fdcd00, 0x358));
        ARM7i_CopyEntry_02FB9604(d[1], e + 28);
        func_02fbc828(F32(data_02fdcd00, 0x358));
        func_02fbd30c(e);
        n = func_02fb9374(vol, c, 0);
        if (n != 0) {
            func_02fb954c(d[1]);
            d[1] = n;
        } else {
            func_02fb92f4(d[1], d[0], d[3], d[4]);
        }
        return d;
    }
    if (d != 0) {
        func_02fb954c(d[1]);
        func_02fbe754(d);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf978
struct Req02FAF978 { u8 pad[8]; u8* owner; u8* buf; u8* data; u32 size; u8 pad2[4]; u32 f1c; u8 pad3[316 - 0x20]; };
typedef void (*Start02FAF978)(u8* s);
extern u8* ARM7i_02FB0F88(u32 size);
extern void func_037c75d4(void* p, int v, u32 n);
extern void func_037c5770(void* m);
extern void ARM7i_02FAFD5C(void);
extern void func_030407e4(void);
extern int ARM7i_02FB07C0(u8* p);
extern void ARM7i_030428F4(u8* s, struct Req02FAF978* req, u8* list);
extern void ARM7i_02FB0FA4(u8* s);
extern Start02FAF978 data_0304639c;
int ARM7i_02FAF978(u32 arg)
{
    u8* s;
    int ret;
    int i;
    struct Req02FAF978* req;
    s = ARM7i_02FB0F88(0x114c);
    if (s == 0) {
        ret = -1;
    } else {
        i = 0;
        func_037c75d4(s, i, 0x114c);
        func_037c5770(s + 0xdf8);
        func_037c5770(s + 0xe10);
        func_037c5770(s + 0xe28);
        F32(s, 0xdd4) = (u32)(s + 0xdd4);
        F32(s, 0xdd8) = (u32)(s + 0xdd4);
        F32(s, 0xddc) = (u32)(s + 0xddc);
        F32(s, 0xde0) = (u32)(s + 0xddc);
        F32(s, 0xe6c) = arg;
        F32(s, 0xe80) = (u32)s;
        F32(s, 0x112c) = (u32)ARM7i_02FAFD5C;
        F32(s, 0x1130) = (u32)func_030407e4;
        F32(s, 0x1140) = 9;
        ret = ARM7i_02FB07C0(s + 0xe40);
        if (ret == 0) {
            for (; i < 6; i++) {
                req = (struct Req02FAF978*)(s + 0x3f0) + i;
                req->owner = s;
                req->buf = s + 0x424 + i * 316;
                req->size = 0x106;
                req->f1c = 0;
                req->data = req->buf;
                ARM7i_030428F4(s, req, s + 0xddc);
            }
            for (; i < 8; i++) {
                req = (struct Req02FAF978*)(s + 0x3f0) + i;
                req->buf = s + 0x424 + i * 316;
                req->size = 0x106;
                ARM7i_030428F4(s, req, s + 0xdd4);
            }
        }
    }
    if (ret == 0)
        data_0304639c(s);
    else if (s != 0)
        ARM7i_02FB0FA4(s);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8198
struct File02FC8198 { u32 id : 25; u32 slot : 4; u32 rest : 3; int fd; u32 flags; };
extern u8* func_02fc7764(u8* name, u32* h, int mode, u8* req);
extern struct File02FC8198* ARM7i_02FC681C(void);
extern void ARM7i_02FC6D10(u32 h, int v);
extern int ARM7i_02FBFAEC(u8* entry, u32 mode, u32 flags);
extern int func_02fc70a0(int ok, u32 h, int c, void* d);
extern int ARM7i_02FB2038(int fd, u8* st);
extern void func_02fb6368(int fd);
extern void ARM7i_02FC6888(struct File02FC8198* f);
extern void ARM7i_Check_02FC6D98(u32 h);
void ARM7i_02FC8198(u8* req)
{
    u32 h;
    u8 st[48];
    u32 oflags = 0;
    u32 mode = 0x8000;
    s8* m = (s8*)(req + 20);
    u8* e;
    struct File02FC8198* f;
    if (*m == 'r') {
        if (*++m == '+') {
            oflags |= 6;
            mode |= 2;
        } else {
            oflags |= 4;
        }
    } else if (*m == 'w') {
        if (*++m == '+') {
            mode |= 2;
            oflags |= 6;
        } else {
            mode |= 1;
            oflags |= 2;
        }
        mode |= 0x200;
    }
    if (m[1] == 'l')
        oflags |= 16;
    e = func_02fc7764(req + 36, &h, oflags & 6, req);
    if (e == 0)
        return;
    f = ARM7i_02FC681C();
    if (f == 0) {
        F32(req, 4) = 6;
        return;
    }
    f->flags = oflags;
    ARM7i_02FC6D10(h, 0);
    f->fd = ARM7i_02FBFAEC(e, mode, 0);
    if (func_02fc70a0(f->fd >= 0 ? 1 : 0, h, 5, req + 4) != 0) {
        if (func_02fc70a0(ARM7i_02FB2038(f->fd, st) == 0 ? 1 : 0, h, 5, req + 4) != 0 && F32(st, 20) < 0x80000000) {
            F32(req, 16) = f->id + 1;
            f->slot = h;
            F32(req, 4) = 0;
        } else {
            func_02fb6368(f->fd);
            ARM7i_02FC6888(f);
            F32(req, 4) = 8;
        }
    } else {
        ARM7i_02FC6888(f);
    }
    ARM7i_Check_02FC6D98(h);
}
#endif

#if ARM7I_FUNCTION == 0x02fabe50
struct Key02FABE50 { u8 type; u8 pad; u16 idx; u8 len; u8 pad2[7]; u8 seq[16]; u8 key[32]; };
struct Keys02FABE50 { struct Key02FABE50 k[2]; u32 mode; u32 valid; };
extern u8 data_0304409c[];
extern struct Keys02FABE50 data_0304410c;
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_037c75d4(void* p, int v, u32 n);
extern void ARM7i_02FAE6EC(u32 h, u8 idx, u32 mode, int a, u8 len, u8* seq, u8* key, int b, int c);
extern void ARM7i_02FAE7D0(u32 h, u8* key);
extern void ARM7i_02FADDF0(u8* sm);
extern void ARM7i_02FABD68(u8* sm);
void ARM7i_02FABE50(u8* sm, u16 aid, u8* addr)
{
    struct Keys02FABE50* ks;
    u32 mode;
    struct Key02FABE50* k;
    func_037c7668(addr, sm + 0x1c4, 6);
    F16(sm, 0x1d2) = aid;
    if (F32(data_0304409c, 40) == 1 && (ks = &data_0304410c)->valid == 1) {
        mode = ks->mode;
        k = &data_0304410c.k[1];
        if (ks->k[0].type != 6) {
            if (mode == 1)
                goto done;
            if (ks->k[0].len != 0)
                ARM7i_02FAE6EC(*(u32*)sm, ks->k[0].idx, mode, 0, ks->k[0].len, ks->k[0].seq, ks->k[0].key, 0, 1);
        } else {
            ARM7i_02FAE7D0(*(u32*)sm, ks->k[0].key);
        }
        if (k->type != 6) {
            if (mode != 1 && k->len != 0)
                ARM7i_02FAE6EC(*(u32*)sm, k->idx, data_0304410c.mode, 1, k->len, k->seq, k->key, 0, 0);
        } else {
            ARM7i_02FAE7D0(*(u32*)sm, k->key);
        }
    done:
        F32(data_0304409c, 40) = 0;
    }
    ARM7i_02FADDF0(sm);
    if (F8(sm, 0xb5) == 1 && F8(sm, 0xb6) == 1 && F8(sm, 0xb7) == 2 && F32(sm, 0x38) == 0)
        ARM7i_02FABD68(sm);
    F32(sm, 0x38) = 1;
    F32(sm, 0x30) = 0;
    if (F8(sm, 0xb4) == 2 && F8(sm, 0x3be) != 0) {
        func_037c75d4(sm + 0x3c4, 0, 120);
        F8(sm, 0x3bf) = 0;
        F8(sm, 0x23c) = 2;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb2660
/* NEAR: 2 words; boot signature address is split as buf+0x11c, [+0xfe] in ROM. */
extern void func_02fb53ec(void* p, int v, u32 n);
extern u8* func_02fbd434(void);
extern void func_02fbe3f0(u32 err);
extern int func_02fb6ebc(u32 dev, u32 sector, u8* buf, u32 count, u32 flags);
extern void func_02fbd48c(u8* buf);
extern void func_02fb5394(void* dst, const void* src, u32 n);
extern u16 func_02fb572c(u8* p);
extern u32 func_02fb5700(u8* p);
extern int ARM7i_02FBA8C4(u32 dev, u8* bpb, u8* sector);
int ARM7i_02FB2660(u32 dev, u8* bpb)
{
    u8* buf;
    func_02fb53ec(bpb, 0, 84);
    buf = func_02fbd434();
    if (buf == 0) {
        func_02fbe3f0(111);
        return 0;
    }
    if (func_02fb6ebc(dev, 0, buf + 28, 1, 0) == 0) {
        func_02fbe3f0(64);
        func_02fbd48c(buf);
        return 0;
    }
    if (((u16*)(buf + 28))[255] != 0xaa55) {
        func_02fbe3f0(61);
        func_02fbd48c(buf);
        return 0;
    }
    bpb[0] = buf[28];
    func_02fb5394(bpb + 1, buf + 31, 8);
    bpb[9] = 0;
    bpb[12] = buf[41];
    bpb[16] = buf[44];
    bpb[22] = buf[49];
    bpb[44] = buf[64];
    bpb[45] = buf[66];
    F16(bpb, 10) = func_02fb572c(buf + 39);
    F16(bpb, 14) = func_02fb572c(buf + 42);
    F16(bpb, 18) = func_02fb572c(buf + 45);
    F16(bpb, 20) = func_02fb572c(buf + 47);
    F16(bpb, 24) = func_02fb572c(buf + 50);
    F16(bpb, 26) = func_02fb572c(buf + 52);
    F16(bpb, 28) = func_02fb572c(buf + 54);
    F16(bpb, 30) = func_02fb572c(buf + 56);
    F16(bpb, 32) = func_02fb572c(buf + 58);
    F32(bpb, 36) = func_02fb5700(buf + 60);
    F32(bpb, 48) = func_02fb5700(buf + 67);
    func_02fb5394(bpb + 52, buf + 71, 11);
    if (F16(bpb, 18) == 0 && ARM7i_02FBA8C4(dev, bpb, buf + 28) == 0) {
        func_02fbd48c(buf);
        func_02fbe3f0(65);
        return 0;
    }
    func_02fbd48c(buf);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x03042938
extern u8 data_03045f88[];
extern u32 data_03045f8c;
extern u32 data_03045d2c;
extern void func_037c75d4(void* dst, int value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int ARM7i_03042A1C(u32 dev, void* buf, u32 size);
/* NEAR: 10 dsi/1.2p1 attempts; 216/228 bytes, register allocation differs. */
int ARM7i_03042938(void* dev, const u8* src, u32 size)
{
    register u8* buffer = data_03045f88;
    register u32 offset = 0;
    register u32 remaining;
    u32 type;
    u32 chunk;
    func_037c75d4(buffer, offset, 0x208);
    if (data_03045d2c != 0)
        return -1;
    remaining = size;
    type = 14;
    offset += 8;
    do {
        chunk = remaining;
        if (chunk >= 0x1f8)
            chunk = 0x1f8;
        func_037c7668(&type, buffer, 4);
        func_037c7668(&chunk, &data_03045f8c, 4);
        func_037c7668(src + (size - remaining), buffer + offset, chunk);
        if (ARM7i_03042A1C((u32)dev, buffer, offset + chunk) != 0)
            return -1;
        remaining -= chunk;
    } while (remaining != 0);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x0304279c
#pragma opt_propagation off
extern u8 data_02fcb8fc[];
extern u8* func_0304177c(u8* p);
extern u32 ARM7i_Gap_02FABE3C(const u8* p);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_037c75d4(void* dst, int value, u32 size);
extern int func_02faeb00(u8* obj, u8* p);
struct Msg0304279C {
    u8 pad[8];
    u32 timeout;
    u8 pad0c[44];
    u8 index;
    u8 pad39[4];
    u8 marker;
    u8 priority;
};
int ARM7I_0304279C(u8* obj, u8* arg, u32 flag, u32 priority)
{
    u8* p;
    u32 index = 0;
    u32 ipv4 = 0x0800;
    u32 flags;
    u32 timeout;
    u32 marker;
    struct Msg0304279C msg;
    p = func_0304177c(arg);
    if (priority == 0xff && F16(p, 22) == (u16)(((ipv4 & 0xff00) >> 8) | ((ipv4 & 0xff) << 8)))
        priority = ARM7i_Gap_02FABE3C(p + 24);
    if (priority < 8)
        index = data_02fcb8fc[priority & 7];
    if (flag == 0)
        p[1] |= (u8)((priority & 7) << 2);
    func_037c5794(obj + 44);
    flags = obj[16];
    func_037c57e8(obj + 44);
    if (flags & (1u << index))
        return index;
    func_037c75d4(&msg, 0, 63);
    timeout = 0x1388;
    marker = 0xff;
    msg.index = index;
    msg.priority = priority;
    msg.timeout = timeout;
    msg.marker = marker;
    func_02faeb00(obj, (u8*)&msg);
    return index;
}
#pragma opt_propagation reset
#endif
