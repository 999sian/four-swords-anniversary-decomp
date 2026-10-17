/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
#define NULL ((void*)0)

#if ARM7_FUNCTION == 1
typedef struct { u32 link; u32 x; } Node1;
extern void* FUN_037d9a28(void* q);
// rom: 0x037d9a08 FUN_037d9a08
Node1* FUN_037d9a08(u8* q)
{
    void* r = FUN_037d9a28(q + 32);
    if (r != 0)
        return (Node1*)((char*)r - (char*)&((Node1*)0)->link);
    return 0;
}
#endif

#if ARM7_FUNCTION == 2
typedef struct {
    u8 unk0[0x18];
    u16 max;
    u8 unk1a[0x16];
    u8 mutex[0x164];
    u16 used;
} Pool2;
typedef struct {
    u8 unk0[0x34];
    Pool2* pool;
    u8 unk38[0x1c];
    u16 reserved;
} Obj2;
extern int FUN_037d4b3c(void* m);
extern void FUN_037d4b8c(void* m);
// rom: 0x037d71fc FUN_037d71fc
int FUN_037d71fc(Obj2* o, int acquire, u16* amount)
{
    int r = FUN_037d4b3c(o->pool->mutex);
    u16 v;
    if (r < 0)
        return r;
    r = -2;
    if (acquire) {
        u16 n = *amount;
        Pool2* p;
        if (n == 0 || o->reserved != 0)
            goto out;
        p = o->pool;
        if ((u32)(p->used + n) > p->max) {
            *amount = p->max - p->used;
            r = -7;
            goto out;
        }
        p->used += n;
        v = *amount;
    } else {
        u16 n = o->reserved;
        Pool2* p;
        if (n == 0)
            goto out;
        p = o->pool;
        if (n <= p->used)
            p->used -= n;
        v = 0;
    }
    o->reserved = v;
    r = 0;
out:
    FUN_037d4b8c(o->pool->mutex);
    return r;
}
#endif

#if ARM7_FUNCTION == 3
#define CONTAINER3(p, T, m) ((T*)((char*)(p) - (char*)&((T*)0)->m))
typedef struct Link3 { struct Link3* prev; struct Link3* next; } Link3;
typedef struct { Link3 head; u32 count; } List3;
typedef struct Dev3 {
    u8 unk0[0x14];
    int count;
    u8 unk18[8];
    void (*close)(struct Dev3* d, void* req);
    u8 unk24[0x1c];
    u8 queue[0x20];
    u8 flags;
} Dev3;
typedef struct Ent3 {
    Link3 link;
    u8 unk8[4];
    u32 flags;
    u32 state;
    u8 unk14[0x24];
    void (*done)(struct Ent3* e);
    u8 unk3c[4];
    int status;
    Dev3* dev;
} Ent3;
typedef struct {
    u8 unk0[0x50];
    u8 mutex[0x18];
    Link3 list;
    u8 unk70[4];
    Ent3* cur;
} Host3;
typedef struct {
    u8 unk0[8];
    Link3 link;
    u8 unk10[0x10];
    u32 x20;
    u8 unk24[0xc];
    Dev3* dev;
    Host3* host;
} Req3;
typedef struct { u8 unk0[0x58]; u8 mutex[0x18]; } Core3;
extern Core3* data_037ff468;
extern void* data_037e5284;
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern int FUN_037d4b3c(void* m);
extern void FUN_037d4b8c(void* m);
extern void FUN_037d7b74(void* link);
extern u32 FUN_037d8380(u32* p, u32 mask);
extern void FUN_037d8248(Req3* req);
// rom: 0x037d7dfc FUN_037d7dfc
int FUN_037d7dfc(Req3* req)
{
    List3 done;
    Link3* l;
    Ent3* e;
    Host3* h;
    int r;
    done.head.prev = &done.head;
    done.head.next = &done.head;
    done.count = 0;
    if (req->dev != NULL && req->dev->close != NULL) {
        OS_LockMutex(req->host->mutex);
        req->dev->flags |= 1;
        {
            Link3* next;
            for (l = req->host->list.next; l != &req->host->list; l = next) {
                e = CONTAINER3(l, Ent3, link);
                next = l->next;
                if (e->dev == req->dev) {
                    e->status = -8;
                    FUN_037d7b74(e);
                    e->link.prev = done.head.prev;
                    e->link.next = &done.head;
                    done.head.prev->next = &e->link;
                    done.head.prev = &e->link;
                }
            }
        }
        FUN_037c57e8(req->host->mutex);
        for (;;) {
            Link3* n = NULL;
            if (done.head.next != &done.head) {
                n = done.head.next;
                FUN_037d7b74(n);
            }
            e = n != NULL ? CONTAINER3(n, Ent3, link) : NULL;
            if (e == NULL)
                break;
            e->flags &= ~0x140;
            if (e->done != NULL) {
                FUN_037d8380(&e->state, 0x8000);
                e->done(e);
            } else {
                FUN_037d8380(&e->state, 0x8000);
            }
        }
        OS_LockMutex(req->host->mutex);
        h = req->host;
        e = h->cur;
        if (e != NULL && e->dev == req->dev && e->dev != NULL) {
            e->flags |= 0x20;
            FUN_037c57e8(req->host->mutex);
            OS_ReceiveMessage(req->dev->queue, data_037e5284, 1);
        } else {
            FUN_037c57e8(h->mutex);
        }
        r = FUN_037d4b3c(data_037ff468->mutex);
        if (r < 0)
            return r;
        req->dev->close(req->dev, req);
        req->dev->count--;
        req->x20 = 0;
        FUN_037d4b8c(data_037ff468->mutex);
        FUN_037d8248(req);
        FUN_037d7b74(&req->link);
        req->dev->flags &= ~1;
        req->dev = NULL;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 4
typedef struct { u8 queue[0x1d4]; int busy; } RtcWork4;
typedef struct { u8 unk0[0xd8]; u16 cmd; } RtcState4;
extern RtcWork4 data_03800b8c;
extern RtcState4 data_03800c8c;
extern int FUN_037dac48(int cmd);
extern int OS_SendMessage(void* queue, void* msg, int flags);
extern void FUN_037dadbc(int cmd, int result);
// rom: 0x037dacc0 FUN_037dacc0
void FUN_037dacc0(int tag, u32 data, int err)
{
    u16 cmd;
    if (err)
        return;
    cmd = (u16)((data & 0x7f00) >> 8);
    if (FUN_037dac48(cmd) == 1) {
        if (data_03800b8c.busy != 0) {
            FUN_037dadbc(cmd, 3);
        } else {
            data_03800b8c.busy = 1;
            data_03800c8c.cmd = cmd;
            if (!OS_SendMessage(&data_03800b8c, 0, 0))
                FUN_037dadbc(cmd, 4);
        }
    } else {
        switch (cmd) {
        case 0x50:
        case 0x52:
        case 0x53:
        case 0x62:
        case 0x63:
            if (data_03800b8c.busy != 0) {
                FUN_037dadbc(cmd, 3);
            } else {
                data_03800b8c.busy = 1;
                data_03800c8c.cmd = cmd;
                if (!OS_SendMessage(&data_03800b8c, 0, 0))
                    FUN_037dadbc(cmd, 4);
            }
            break;
        default:
            FUN_037dadbc(cmd, 1);
            break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 5
typedef struct { u8 queue[0x1d4]; int busy; } RtcWork5;
typedef struct { u8 unk0[0xd8]; u16 cmd; } RtcState5;
typedef struct { u16 f0 : 1; u16 hour24 : 1; u16 f2 : 14; u16 x2; u32 x4; } RtcArgs5;
extern RtcArgs5 data_02fffde8;
extern RtcWork5 data_03800b8c;
extern u8 data_03800b74[];
extern RtcState5 data_03800c8c;
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern void FUN_037dadbc(int cmd, int result);
extern int FUN_037db358();
extern int FUN_037db39c();
extern int FUN_037db4e4();
extern int FUN_037db510();
extern int FUN_037db548();
extern int FUN_037db574();
extern int FUN_037db5a0();
extern int FUN_037db5d8();
extern int FUN_037db640();
extern int FUN_037db6b0();
extern int FUN_037db714();
extern int FUN_037db780();
extern int FUN_037db7e0();
extern int FUN_037db848();
extern int FUN_037db874();
extern int FUN_037db8ac();
extern int FUN_037db8d8();
extern int FUN_037db910();
extern int FUN_037db93c();
extern int FUN_037db974();
extern int FUN_037db9a0();
extern int FUN_037e4d10();
extern int FUN_037e4d3c();
extern int FUN_037e4d84();
extern int FUN_037e4de4();
extern int FUN_037e4e10();
extern int FUN_037e4e48();
extern int FUN_037e4e74();
// rom: 0x037dadfc FUN_037dadfc
void FUN_037dadfc(void)
{
    void* msg;
    for (;;) {
        OS_ReceiveMessage(&data_03800b8c, &msg, 1);
        OS_LockMutex(data_03800b74);
        switch (data_03800c8c.cmd) {
        case 0:
            FUN_037db358();
            data_03800b8c.busy = 0;
            FUN_037dadbc(0, 0);
            break;
        case 1:
            FUN_037db39c(data_02fffde8.hour24);
            data_03800b8c.busy = 0;
            FUN_037dadbc(1, 0);
            break;
        case 16:
            FUN_037db4e4(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(16, 0);
            break;
        case 17:
            FUN_037db548(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(17, 0);
            break;
        case 18:
            FUN_037db574((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(18, 0);
            break;
        case 19:
            if (!FUN_037db5d8((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(19, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(19, 0);
            }
            break;
        case 20:
            if (!FUN_037db6b0((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(20, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(20, 0);
            }
            break;
        case 21:
            if (!FUN_037db780((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(21, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(21, 0);
            }
            break;
        case 22:
            FUN_037db848(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(22, 0);
            break;
        case 23:
            FUN_037db8ac((u8*)&data_02fffde8 + 2);
            data_03800b8c.busy = 0;
            FUN_037dadbc(23, 0);
            break;
        case 24:
            FUN_037db910((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(24, 0);
            break;
        case 25:
            FUN_037db974((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(25, 0);
            break;
        case 32:
            FUN_037db510(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(32, 0);
            break;
        case 33:
            FUN_037db574((u8*)&data_02fffde8 + 4);
            FUN_037db510(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(33, 0);
            break;
        case 34:
            FUN_037db5a0((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(34, 0);
            break;
        case 35:
            if (!FUN_037db640((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(35, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(35, 0);
            }
            break;
        case 36:
            if (!FUN_037db714((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(36, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(36, 0);
            }
            break;
        case 37:
            if (!FUN_037db7e0((u8*)&data_02fffde8 + 4)) {
                data_03800b8c.busy = 0;
                FUN_037dadbc(37, 2);
            } else {
                data_03800b8c.busy = 0;
                FUN_037dadbc(37, 0);
            }
            break;
        case 38:
            FUN_037db874(&data_02fffde8);
            data_03800b8c.busy = 0;
            FUN_037dadbc(38, 0);
            break;
        case 39:
            FUN_037db8d8((u8*)&data_02fffde8 + 2);
            data_03800b8c.busy = 0;
            FUN_037dadbc(39, 0);
            break;
        case 40:
            FUN_037db93c((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(40, 0);
            break;
        case 41:
            FUN_037db9a0((u8*)&data_02fffde8 + 4);
            data_03800b8c.busy = 0;
            FUN_037dadbc(41, 0);
            break;
        default:
            switch (data_03800c8c.cmd) {
            case 80:
                FUN_037e4d10((u8*)&data_02fffde8 + 4);
                data_03800b8c.busy = 0;
                FUN_037dadbc(80, 0);
                break;
            case 81:
                FUN_037e4d3c((u8*)&data_02fffde8 + 4);
                data_03800b8c.busy = 0;
                FUN_037dadbc(81, 0);
                break;
            case 82:
                FUN_037e4de4(&data_02fffde8);
                data_03800b8c.busy = 0;
                FUN_037dadbc(82, 0);
                break;
            case 83:
                FUN_037e4e48(&data_02fffde8);
                data_03800b8c.busy = 0;
                FUN_037dadbc(83, 0);
                break;
            case 97:
                FUN_037e4d84((u8*)&data_02fffde8 + 4);
                data_03800b8c.busy = 0;
                FUN_037dadbc(97, 0);
                break;
            case 98:
                FUN_037e4e10(&data_02fffde8);
                data_03800b8c.busy = 0;
                FUN_037dadbc(98, 0);
                break;
            case 99:
                FUN_037e4e74(&data_02fffde8);
                data_03800b8c.busy = 0;
                FUN_037dadbc(99, 0);
                break;
            default:
                data_03800b8c.busy = 0;
                FUN_037dadbc(data_03800c8c.cmd, 1);
                break;
            }
            break;
        }
        FUN_037c57e8(data_03800b74);
    }
}
#endif

#if ARM7_FUNCTION == 6
#define CONTAINER6(p, T, m) ((T*)((char*)(p) - (char*)&((T*)0)->m))
typedef struct Link6 { struct Link6* prev; struct Link6* next; } Link6;
typedef struct { u8 unk0[0x60]; u8 flags; } Dev6;
typedef struct Ent6 {
    Link6 link;
    u8 unk8[4];
    u32 flags;
    u32 state;
    u8 unk14[0x24];
    void (*done)(struct Ent6* e);
    void* buf;
    int status;
    Dev6* dev;
} Ent6;
typedef struct Host6 {
    u8 type;
    u8 unk1[0x27];
    int (*start)(struct Host6* h);
    u8 unk2c[0x24];
    u8 mutex[0x18];
    Link6 list;
    int busy;
    Ent6* cur;
    u8 unk78[0x120];
    u32 x198;
    u8 unk19c[0x14];
    int count;
} Host6;
typedef struct { u8 unk0[0x1c4]; u32 opts; int limit; } Core6;
extern Core6* data_037ff468;
extern void FUN_037d535c(Ent6* e);
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern u32 FUN_037d8348(u32* p, u32 mask);
extern u32 FUN_037d8380(u32* p, u32 mask);
extern u8* FUN_037d502c(void);
extern void FUN_037d4fbc(void* buf);
extern void FUN_037d4b6c(Link6* list, Ent6* e);
extern Link6* FUN_037d4e2c(Link6* list);
extern void FUN_037d57a4(Host6* h, int ev);
extern int FUN_037d5144(void* queue);
// rom: 0x037d5370 FUN_037d5370
int FUN_037d5370(Host6* h, Ent6* e)
{
    u8* buf = NULL;
    int wait = 0;
    int r = 1;
    Link6* l;
    e->flags &= ~0x140;
    FUN_037d8348(&e->state, 0x8000);
    if (!(e->flags & 0x1000)) {
        e->done = FUN_037d535c;
        buf = FUN_037d502c();
        if (buf == NULL) {
            r = -7;
            e->status = r;
            wait = 1;
            goto end;
        }
        e->buf = buf;
    }
    if (e->dev != NULL && (e->dev->flags & 1)) {
        e->status = -8;
        r = -34;
        goto check;
    }
    OS_LockMutex(h->mutex);
    if (e->flags & 0x4000000) {
        FUN_037d4b6c(&h->list, e);
    } else {
        e->link.prev = h->list.prev;
        e->link.next = &h->list;
        h->list.prev->next = &e->link;
        h->list.prev = &e->link;
        if (h->busy != 0) {
            FUN_037c57e8(h->mutex);
            r = 3;
            goto check;
        }
        h->busy = 1;
    }
    l = FUN_037d4e2c(&h->list);
    h->cur = l != NULL ? CONTAINER6(l, Ent6, link) : NULL;
    if ((h->type & 0xf) >= 6) {
        h->count++;
        if (h->count > data_037ff468->limit)
            h->cur->flags |= 0x100;
    }
    FUN_037c57e8(h->mutex);
    if (h->cur->flags & 0x80000) {
        r = 0;
        goto check;
    }
    if (data_037ff468->opts & 1) {
        h->cur->flags |= 0x100;
    } else if ((h->type & 0xf) < 6) {
        if (FUN_037d8348(&h->x198, 1))
            h->cur->flags |= 0x100;
    }
    r = h->start(h);
check:
    if (r == -34) {
        wait = 1;
        goto end;
    }
    if (r != 3) {
        if (buf != NULL)
            e->done = NULL;
        else
            r = 3;
        FUN_037d57a4(h, 4);
        goto end;
    }
    if (buf != NULL) {
        int t = FUN_037d5144(buf + 8);
        FUN_037d4fbc(buf);
        buf = NULL;
        if (t < 0) {
            r = -8;
            e->status = r;
        } else {
            r = e->status;
        }
    }
end:
    if (wait) {
        FUN_037d8380(&e->state, 0x8000);
        if (e->flags & 0x1000) {
            e->flags &= ~0x140;
            if (e->done != NULL) {
                FUN_037d8380(&e->state, 0x8000);
                e->done(e);
            } else {
                FUN_037d8380(&e->state, 0x8000);
            }
            r = 3;
        }
    }
    if (buf != NULL)
        FUN_037d4fbc(buf);
    return r;
}
#endif

#if ARM7_FUNCTION == 7
#define VA_START7(ap, last) ((ap) = (char*)(((u32)&(last) & ~3u) + sizeof(last)))
#define VA_ARG7(ap, t) (*(t*)((ap += 4) - 4))
extern int FUN_037df40c(u32 dev, u16 reg, u16 val);
extern int FUN_037de2e4(int bus, u16 a, u16 b, u16 c);
extern int FUN_037df4ac(u32 dev, u16 reg, u16* out);
extern int FUN_037df548(u32 dev, u16 reg, u16* out);
extern int FUN_037df69c(u32 dev, u16 reg, u16 val);
extern void OS_Sleep(u32 ms);
#pragma always_inline on
static inline int Wait7a(u32 dev, u16 reg, u16 mask, u16 val, u16 tries)
{
    u16 v;
    for (;;) {
        if (FUN_037df4ac(dev, reg, &v) && val != (v & mask))
            goto done;
        if (--tries == 0)
            break;
        OS_Sleep(1);
    }
    return 0;
done:
    return 1;
}
static inline int Wait7b(u32 dev, u16 reg, u16 mask, u16 val, u16 tries)
{
    u16 v;
    for (;;) {
        if (FUN_037df4ac(dev, reg, &v) && val == (v & mask))
            goto done;
        if (--tries == 0)
            break;
        OS_Sleep(1);
    }
    return 0;
done:
    return 1;
}
static inline int Wait7c(u32 dev, u16 reg, u16 val, u16 tries)
{
    u16 v;
    for (;;) {
        if (FUN_037df548(dev, reg, &v) && v != val)
            goto done;
        if (--tries == 0)
            break;
        OS_Sleep(1);
    }
    return 0;
done:
    return 1;
}
static inline int Wait7d(u32 dev, u16 reg, u16 val, u16 tries)
{
    u16 v;
    for (;;) {
        if (FUN_037df548(dev, reg, &v) && v == val)
            goto done;
        if (--tries == 0)
            break;
        OS_Sleep(1);
    }
    return 0;
done:
    return 1;
}
// rom: 0x037df0d0 FUN_037df0d0
int FUN_037df0d0(int op, ...)
{
    char* ap;
    switch (op) {
    case 0: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 n = VA_ARG7(ap, u16);
        const u16* regs = VA_ARG7(ap, const u16*);
        const u16* vals = VA_ARG7(ap, const u16*);
        int i;
        for (i = 0; i < n; i++) {
            if (!FUN_037df40c(dev, regs[i], vals[i]))
                return 0;
        }
        return 1;
    }
    case 1: {
        VA_START7(ap, op);
        u32 mask = VA_ARG7(ap, u32);
        u16 a = VA_ARG7(ap, u16);
        u16 b = VA_ARG7(ap, u16);
        int r0 = (mask & 1) ? FUN_037de2e4(0, a, b, b) : 1;
        int r1 = (mask & 2) ? FUN_037de2e4(1, a, b, b) : 1;
        return r0 & r1;
    }
    case 2: {
        VA_START7(ap, op);
        u32 mask = VA_ARG7(ap, u32);
        u16 a = VA_ARG7(ap, u16);
        u16 b = VA_ARG7(ap, u16);
        int r0 = (mask & 1) ? FUN_037de2e4(0, a, 0, b) : 1;
        int r1 = (mask & 2) ? FUN_037de2e4(1, a, 0, b) : 1;
        return r0 & r1;
    }
    case 3: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 reg = VA_ARG7(ap, u16);
        u16 mask = VA_ARG7(ap, u16);
        u16 val = VA_ARG7(ap, u16);
        u16 tries = VA_ARG7(ap, u16);
        return Wait7a(dev, reg, mask, val, tries);
    }
    case 4: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 reg = VA_ARG7(ap, u16);
        u16 mask = VA_ARG7(ap, u16);
        u16 val = VA_ARG7(ap, u16);
        u16 tries = VA_ARG7(ap, u16);
        return Wait7b(dev, reg, mask, val, tries);
    }
    case 5: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 reg = VA_ARG7(ap, u16);
        u16 val = VA_ARG7(ap, u16);
        u16 tries = VA_ARG7(ap, u16);
        return Wait7c(dev, reg, val, tries);
    }
    case 6: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 reg = VA_ARG7(ap, u16);
        u16 val = VA_ARG7(ap, u16);
        u16 tries = VA_ARG7(ap, u16);
        return Wait7d(dev, reg, val, tries);
    }
    case 7: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 reg = VA_ARG7(ap, u16);
        u16 val = VA_ARG7(ap, u16);
        return FUN_037df69c(dev, reg, val);
    }
    case 8: {
        VA_START7(ap, op);
        u32 dev = VA_ARG7(ap, u32);
        u16 n = VA_ARG7(ap, u16);
        const u16* regs = VA_ARG7(ap, const u16*);
        const u16* vals = VA_ARG7(ap, const u16*);
        int i;
        for (i = 0; i < n; i++) {
            if (!FUN_037df69c(dev, regs[i], vals[i]))
                return 0;
        }
        return 1;
    }
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 8
typedef struct Link8 { struct Link8* next; struct Link8* prev; } Link8;
typedef struct {
    u8 unk0[0x30];
    u8 lock[0x18c];
    Link8* list;
    u32 activeMask;
} Drv8;
typedef struct {
    u32 unk0;
    u8 node[0x16];
    u8 index;
} Dev8;
extern Drv8* data_037ff468;
extern void FUN_037d801c(Dev8* dev);
extern void FUN_037d4db4(Dev8* dev);
extern int FUN_037d4b3c(void* lock);
extern void FUN_037d4c9c(void* node);
extern int FUN_037d4b8c(void* lock);
extern void FUN_037d486c(Dev8* dev);
extern void OS_Sleep(u32 ms);
#pragma always_inline on
static inline int ListEmpty8(Link8* list)
{
    int empty = 0;
    if (list->next == list && list->prev == list)
        empty = 1;
    return empty;
}
// rom: 0x037d4bdc FUN_037d4bdc
int FUN_037d4bdc(Dev8* dev)
{
    int result;
    FUN_037d801c(dev);
    FUN_037d4db4(dev);
    while (!ListEmpty8(data_037ff468->list))
        OS_Sleep(250);
    result = FUN_037d4b3c(data_037ff468->lock);
    if (result >= 0) {
        data_037ff468->activeMask &= ~(1 << dev->index);
        FUN_037d4c9c(dev->node);
        result = FUN_037d4b8c(data_037ff468->lock);
        if (result >= 0) {
            FUN_037d486c(dev);
            return result;
        }
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037de788 I2C_WriteRegisters
#define REG_I2C_DATA (*(vu8*)0x04004500)
#define REG_I2C_CNT (*(vu8*)0x04004501)
extern int I2Ci_SelectDevice(int dev);
extern int I2Ci_WriteRegisterIndex(int reg);
extern void I2Ci_WaitBusy(void);
extern int I2Ci_WaitAck(void);
extern void FUN_037de47c(int last);
int I2C_WriteRegisters(int dev, int reg, const u8* buf, u32 n)
{
    int retry;
    u8 c;
    const u8* p;
    u32 i;
    for (retry = 0; retry < 8; retry++) {
        if (I2Ci_SelectDevice(dev) && I2Ci_WriteRegisterIndex(reg)) {
            p = buf;
            i = 0;
            for (; i < n - 1; i++) {
                c = *p;
                p++;
                I2Ci_WaitBusy();
                REG_I2C_DATA = c;
                REG_I2C_CNT = 0xc0;
                if (!I2Ci_WaitAck())
                    break;
            }
            if (i == n - 1) {
                c = *p;
                I2Ci_WaitBusy();
                REG_I2C_DATA = c;
                FUN_037de47c(0);
                if (I2Ci_WaitAck())
                    return 1;
            }
        }
        REG_I2C_CNT = 0xc5;
    }
    return 0;
}
#endif
