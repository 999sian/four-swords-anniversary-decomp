/* ARM7i slice A7I_48 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))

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
        for (i = 0; i < 11 && ((u8*)data_02fcc1f4)[i * sizeof(struct Ent02FCC1F4)] != 0; i++) {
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
    for (i = 0; i < 11 && ((u8*)tbl)[i * sizeof(struct Ent02FC6DDC)] != 0; i++) {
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

#if ARM7I_FUNCTION == 0x02fc8e1c
struct Ent02FC8E1C { u8 drive; u8 kind : 3; u8 type : 2; u8 rest : 3; u8 pad[82]; };
extern struct Ent02FC8E1C* func_02fc6b74(void);
extern int func_02fc8dd8(u8 drive);
#pragma optimization_level 3
void ARM7i_02FC8E1C(u32* out)
{
    struct Ent02FC8E1C* tbl;
    int i;
    int n;
    tbl = func_02fc6b74();
    out[1] = 0;
    for (i = 0; tbl[i].drive != 0; i++)
        ;
    n = i;
    while (--i >= 0) {
        u8 d = tbl[i].drive;
        if (tbl[i].kind != 0 && tbl[i].type == 1 && func_02fc8dd8(d) == 0)
            out[1] = 1;
    }
    i = n;
    while (--i >= 0) {
        u8 d = tbl[i].drive;
        if (tbl[i].kind != 0 && tbl[i].type == 0 && func_02fc8dd8(d) == 0)
            out[1] = 1;
    }
    i = n;
    while (--i >= 0) {
        u8 d = tbl[i].drive;
        if (tbl[i].kind == 0 && tbl[i].type == 1 && func_02fc8dd8(d) == 0)
            out[1] = 1;
    }
    while (--n >= 0) {
        u8 d = tbl[n].drive;
        if (tbl[n].kind == 0 && tbl[n].type == 0 && func_02fc8dd8(d) == 0)
            out[1] = 1;
    }
}
#pragma optimization_level reset
#endif

#if ARM7I_FUNCTION == 0x0304003c
struct Pkt0304003C { u8 pad0[0x10]; u8* data; u32 pad14; u32 len; u32 f1c; s32 result; u32 pad24; u32 f28; };
extern s32 func_03040fe0(u32 a, u32 b, u8* data, u32 size, u32 code, struct Pkt0304003C* pkt);
s32 ARM7i_0304003C(u8* obj, struct Pkt0304003C* pkt, u8 type)
{
    u8* hdr;
    int restore;
    int sync;
    s32 ret;
    u32 size;
    hdr = pkt->data -= 6;
    hdr[2] = (u8)pkt->len;
    hdr[3] = (u8)((u16)pkt->len >> 8);
    hdr[1] = type;
    hdr[0] = (u8)pkt->f1c;
    restore = 0;
    if (pkt->f28 == 0)
        restore = 1;
    size = pkt->len + 6;
    if (pkt->f28 == 0)
        sync = 1;
    else
        sync = 0;
    size = (size + F32(obj, 0xe74)) & ~F32(obj, 0xe74);
    ret = func_03040fe0(F32(obj, 0xe6c), F32(obj, 0xe78), pkt->data, size, sync ? 0x29a : 0x2aa, sync ? 0 : pkt);
    if (sync)
        pkt->result = ret;
    if (restore)
        pkt->data += 6;
    return ret;
}
#endif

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
#pragma opt_common_subs off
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
#pragma opt_common_subs reset
#endif

#if ARM7I_FUNCTION == 0x02fc8928
struct File02FC8928 { u32 lo : 25; u32 drive : 4; u32 hi : 3; u32 handle; u32 flags; };
struct Info02FC8928 { u32 dev; u32 pad4[4]; u32 size; u32 rest[6]; };
struct Dev02FC8928 { u8 pad0[0x56]; u16 f56; u8 f58; u8 pad59[0x84 - 0x59]; u32 f84; };
struct Req02FC8928 { u32 f0; u32 status; u32 f8; u32 fc; u32 handle; u32 size; };
extern struct File02FC8928* func_02fc6ff4(u32 handle, int mode, u32* status);
extern int func_02fb2038(u32 handle, struct Info02FC8928* info);
extern int func_02fc70a0(int ok, u32 drive, int code, u32* status);
extern void func_02fb5fdc(u32 handle, u32 value, u32* saved, int restore);
extern int func_02fb4850(u32 handle, u32 size);
extern struct Dev02FC8928* func_02fb28c0(u32 dev);
extern void func_02fc6d10(u32 drive);
extern int func_02fbcc28(u32 handle, u32 count, u32* done, int a, int b);
extern int func_02fbe40c(void);
extern void func_02fc6d98(u32 drive);
void ARM7i_02FC8928(struct Req02FC8928* req)
{
    struct Info02FC8928 info;
    u32 saved;
    u32 remain;
    struct File02FC8928* f;
    u32 cur;
    u32 size;
    u32 pos;
    struct Dev02FC8928* dev;
    f = func_02fc6ff4(req->handle, 2, &req->status);
    if (f == 0)
        return;
    if (f->flags & 0x10) {
        req->status = 8;
        return;
    }
    if (req->size > 0x80000000) {
        req->status = 5;
        return;
    }
    if (func_02fc70a0(func_02fb2038(f->handle, &info) == 0 ? 1 : 0, f->drive, 5, &req->status) == 0)
        return;
    size = req->size;
    saved = 0;
    cur = info.size;
    func_02fb5fdc(f->handle, saved, &saved, 1);
    if (saved > size)
        saved = size;
    if (cur > size) {
        func_02fc70a0(func_02fb4850(f->handle, size), f->drive, 5, &req->status);
    } else {
        dev = func_02fb28c0(info.dev);
        if (dev == 0) {
            req->status = 10;
        } else if (dev->f84 * dev->f56 * dev->f58 < size - cur) {
            req->status = 6;
        } else {
            remain = size - cur;
            pos = cur;
            func_02fc6d10(f->drive);
            while (pos < size) {
                if (func_02fbcc28(f->handle, remain, &remain, 0, 1) != 0) {
                    pos += remain;
                    remain = size - pos;
                } else if (func_02fbe40c() != 0) {
                    func_02fc70a0(0, f->drive, 5, &req->status);
                    break;
                }
            }
            if (pos < size)
                func_02fb4850(f->handle, cur);
            func_02fc6d98(f->drive);
        }
    }
    func_02fb5fdc(f->handle, saved, &saved, 0);
}
#endif

#if ARM7I_FUNCTION == 0x03040fe0
struct Desc03040FE0 {
    u32 pad0[2];
    u32 cmd;
    u32 ctrl;
    u32 pad10;
    u8 b14;
    u8 pad15[0x26 - 0x15];
    u16 blocks;
    u16 blksize;
    u16 pad2a;
    void* data;
    u32 pad30[2];
    void (*done)(void);
    void* arg;
};
struct Node03040FE0 { struct Node03040FE0* next; struct Desc03040FE0* desc; void* user; };
struct Dev03040FE0 { u8 pad0[0x10]; int (*submit)(struct Dev03040FE0* dev, struct Desc03040FE0* d); u8 pad14[0x48 - 0x14]; u8 port; };
struct Pool03040FE0 { struct Node03040FE0* free; u8 pad4[0x58]; void (*notify)(void* user, int ret); };
extern struct Pool03040FE0 data_03046d90;
extern u8 data_03046d94[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_03041200(void);
int ARM7i_03040FE0(struct Dev03040FE0** dev, u32 addr, void* data, u32 size, u32 flags, void* user)
{
    int ret;
    struct Node03040FE0* n;
    struct Desc03040FE0* d;
    u32 dir;
    u32 multi;
    u32 mode;
    u32 count;
    ret = 0;
    func_037c5794(data_03046d94);
    n = data_03046d90.free;
    if (n != 0)
        data_03046d90.free = n->next;
    func_037c57e8(data_03046d94);
    if (n == 0) {
        ret = 22;
        goto out;
    }
    d = n->desc;
    n->user = user;
    d->data = data;
    if (flags & 0x10) {
        d->ctrl = 0x4009;
        d->arg = 0;
        d->done = 0;
    } else if (flags & 0x20) {
        d->ctrl = 0x5009;
        d->arg = n;
        d->done = func_03041200;
    } else {
        ret = 14;
        goto out;
    }
    if (flags & 8) {
        d->b14 = 0x35;
    } else {
        ret = 14;
        goto out;
    }
    if (flags & 0x80) {
        d->blksize = 0x80;
        d->blocks = size >> 7;
        count = d->blocks;
        multi = 1;
    } else if (flags & 0x40) {
        d->blksize = size;
        d->blocks = 1;
        count = d->blksize;
        multi = 0;
    } else {
        ret = 14;
        goto out;
    }
    if (addr >= 0x800 && addr <= 0x27ff)
        addr += 0x800 - size;
    if (flags & 2) {
        dir = 1;
        d->ctrl |= 0x8000;
    } else if (flags & 1) {
        dir = 0;
    } else {
        ret = 14;
        goto out;
    }
    if (flags & 0x100) {
        mode = 0;
    } else if (flags & 0x200) {
        mode = 1;
    } else {
        ret = 14;
        goto out;
    }
    d->cmd = ((dir & 1) << 31) | (((*dev)->port & 7) << 28) | ((multi & 1) << 27) | ((mode & 1) << 26) | ((addr & 0x1ffff) << 9) | (count & 0x1ff);
    if ((*dev)->submit(*dev, d) < 0)
        ret = -1;
out:
    if ((ret != 0 || (flags & 0x10)) && n != 0) {
        func_037c5794(data_03046d94);
        n->next = data_03046d90.free;
        data_03046d90.free = n;
        func_037c57e8(data_03046d94);
    }
    if (ret != 0 && (flags & 0x20))
        data_03046d90.notify(user, ret);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x030435f0
struct Ent030435F0 { struct Ent030435F0* next; struct Ent030435F0* prev; u32 f8; u32 state; u32 refs; u8* owner; u32 index; u8 data[4]; };
struct Cache030435F0 { u32 hits; u32 misses; struct Ent030435F0* head; };
struct Glob030435F0 { u8 pad[0x358]; void* mutex; };
extern struct Glob030435F0* data_02fdcd00;
extern void func_02fbc81c(void* mutex);
extern void func_02fbc828(void* mutex);
extern struct Ent030435F0* func_02fbd734(u8* obj, u32 index);
extern struct Ent030435F0* func_02fbd7d0(u8* obj, struct Cache030435F0* cache);
extern int func_02fb6ebc(u32 dev, u32 index, void* buf, u32 count, u32 flags);
extern void func_02fbd6c4(struct Cache030435F0* cache, struct Ent030435F0* e);
extern int func_02fbe40c(void);
extern void func_02fbe3f0(u32 code);
extern void func_02fbd368(struct Ent030435F0* e);
#define CACHE(obj) ((struct Cache030435F0*)FPTR(obj, 0x568))
struct Ent030435F0* ARM7i_030435F0(u8* obj, u32 index)
{
    struct Ent030435F0* e;
    struct Cache030435F0* cache;
    if (obj == 0 || index >= F32(obj, 0x68))
        return 0;
    func_02fbc81c(data_02fdcd00->mutex);
    e = func_02fbd734(obj, index);
    if (e != 0) {
        CACHE(obj)->hits++;
        e->refs++;
        func_02fbc828(data_02fdcd00->mutex);
    } else {
        CACHE(obj)->misses++;
        e = func_02fbd7d0(obj, CACHE(obj));
        func_02fbc828(data_02fdcd00->mutex);
        if (e != 0) {
            if (func_02fb6ebc(F32(obj, 0x34), index, e->data, 1, 0) != 0) {
                cache = CACHE(obj);
                e->refs = 1;
                e->state = 3;
                e->index = index;
                e->owner = obj;
                func_02fbc81c(data_02fdcd00->mutex);
                e->prev = 0;
                e->next = cache->head;
                if (cache->head != 0)
                    cache->head->prev = e;
                cache->head = e;
                func_02fbd6c4(cache, e);
                func_02fbc828(data_02fdcd00->mutex);
            } else {
                if (func_02fbe40c() == 0)
                    func_02fbe3f0(70);
                func_02fbd368(e);
                e = 0;
            }
        }
    }
    return e;
}
#endif

#if ARM7I_FUNCTION == 0x030412a4
struct Buf030412A4 { struct Buf030412A4* next; struct Buf030412A4* link; u16 kind; u16 pad; u32 x0c; u32 flags; s32 lim20; s32 min24; s32 lim28; s32 used; s32 pend; s32 need; };
struct Pool030412A4 { u32 x0; s32 free; struct Buf030412A4* list; };
extern void ARM7i_Gap_02FB1F88(struct Pool030412A4* pool, struct Buf030412A4* buf, s32 limit);
void ARM7i_030412A4(struct Pool030412A4* pool, struct Buf030412A4* item, u32 mode)
{
    s32 want;
    switch (mode) {
    case 0: {
        struct Buf030412A4* p;
        for (p = item; p != 0; p = p->next) {
            if (p->pend > 0) {
                p->used += p->pend;
                p->pend = 0;
                if (p->used > p->lim28)
                    ARM7i_Gap_02FB1F88(pool, p, p->lim28);
                if (p->used > p->lim20)
                    ARM7i_Gap_02FB1F88(pool, p, p->lim20);
            }
        }
        break;
    }
    case 1:
        for (; item != 0; item = item->next) {
            if (item->kind != 256 && !(item->flags & 0x80000000))
                ARM7i_Gap_02FB1F88(pool, item, 0);
        }
        break;
    case 2:
        want = 0;
        if (item->kind != 256) {
            s32 free;
            s32 need;
            need = item->need;
            free = pool->free;
            want = need * 2;
            if (free < need * 2) {
                want = need;
                if (free <= need)
                    want = free;
            }
            if (want < need) {
                struct Buf030412A4* n;
                for (n = pool->list; n != item; n = n->link) {
                    s32 v = n->lim28 - (need - free);
                    if (v >= n->min24) {
                        ARM7i_Gap_02FB1F88(pool, n, v);
                        need = item->need;
                        free = pool->free;
                        if (free >= need)
                            break;
                    }
                }
                if (free <= need)
                    need = free;
                want = need;
            }
        }
        if (want != 0) {
            item->used += want;
            item->lim28 += want;
            pool->free -= want;
        }
        break;
    case 3:
        break;
    }
}
#endif
