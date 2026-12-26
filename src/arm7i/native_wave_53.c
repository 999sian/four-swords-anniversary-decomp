#include "native_recovered_network.h"
/* ARM7i wave 53: FAT-layer functions in autoload 1 (0x02fac000..0x02fbe000), written from the ROM disassembly. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#if ARM7I_FUNCTION == 0x02fb5770
struct Vol5770;
struct VolOps5770 {
    u8 pad0[0x10];
    int (*flush)(u32 handle);
    int (*relink)(struct Vol5770* vol, u32 cluster, u32 a, u32 b);
};
struct Vol5770 {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x34 - 0x24];
    u32 handle;
    u8 pad38[0x5c - 0x38];
    u32 shift;
    u8 pad60[0x570 - 0x60];
    struct VolOps5770* ops;
};
struct Ent5770 {
    u8 pad0[0xb];
    u8 attr;
    u8 pad0c[0x1c - 0xc];
    u32 size;
    u8 pad20[4];
    u32 f24;
    u32 f28;
};
struct File5770 {
    struct Vol5770* vol;
    struct Ent5770* ent;
};
struct Slot5770 {
    struct File5770* file;
    u16 flags;
    u8 pad6[2];
    u32 f8;
    u8 pad0c[0x2c - 0xc];
};
struct Ctx5770 {
    u8 pad0[0xf8];
    struct Slot5770* slots;
};
extern struct Ctx5770* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern int func_02fbe40c(void);
extern int func_02fb6a34(u8* path);
extern int func_02fb6540(int drv);
extern void func_02fb6b28(int drv);
extern int func_02fb6b70(int drv);
extern u8* func_02fb28c0(int drv);
extern int func_02fb7bf0(u8* a, u8* b, u8* out, u8* path);
extern int func_02fb9698(void);
extern int func_02fb9680(void* p);
extern struct File5770* func_02fb8780(u32 z, u8* dir, u8* name, u8* tmp, u32 z2);
extern struct File5770* func_02fb8a4c(u8* dir, u8* name, u8* tmp, u8 create, u32 z);
extern u32 func_02fba890(struct Vol5770* vol, struct Ent5770* ent);
extern void func_02fba8ac(struct Vol5770* vol, struct Ent5770* ent, u32 cluster);
extern int func_02fb8f00(struct File5770* f, int a, int b);
extern int func_02fb6758(struct Slot5770* s);
extern void func_02fb65c4(struct Slot5770* s);
extern void func_02fb95e0(u8* dir);
int ARM7i_02FB5770(u8* path, u32 flags, int mode, u32 unused)
{
    struct Slot5770* fd;
    u8* dir;
    struct File5770* f;
    int rw;
    u8* vol;
    int drv;
    int err;
    u32 create;
    u8 tmp[4];
    u32 first;
    u32 oldsize;
    u32 n;
    int slot;
    if (data_02fdcd00 == 0)
        return -1;
    dir = 0;
    func_02fbe3f0(0);
    rw = 0;
    err = 0;
    if (flags & 3)
        rw = 1;
    drv = func_02fb6a34(path);
    if (drv < 0)
        return -1;
    slot = func_02fb6540(drv);
    if (slot < 0) {
        func_02fb6b28(drv);
        func_02fbe3f0(5);
        return -1;
    }
    fd = data_02fdcd00->slots + slot;
    vol = func_02fb28c0(drv);
    if (func_02fb7bf0(vol + 0x98, vol + 0x2a4, tmp, path) == 0) {
        err = 10;
        goto done;
    }
    dir = ARM7I_02FB8558(vol + 0x98);
    if (dir == 0)
        goto done;
    if (func_02fb9698() == 0 || func_02fb9680(dir) != 0) {
        err = 6;
        goto done;
    }
    f = func_02fb8780(0, dir, vol + 0x2a4, tmp, 0);
    if (f != 0) {
        fd->file = f;
        if (func_02fb9698() != 0 || func_02fb9680(f) != 0) {
            err = 1;
            goto done;
        }
        if ((flags & 0x500) == 0x500) {
            err = 3;
            goto done;
        }
        if (rw && (f->ent->attr & 1)) {
            err = 1;
            goto done;
        }
        if (flags & 0x200) {
            first = func_02fba890(f->vol, f->ent);
            oldsize = f->ent->size;
            n = (oldsize + (f->vol->f20 - 1)) >> (f->vol->shift + 9);
            func_02fba8ac(f->vol, f->ent, 0);
            f->ent->size = 0;
            if (func_02fb8f00(f, 1, 1) == 0) {
                func_02fba8ac(f->vol, f->ent, first);
                f->ent->size = oldsize;
                goto done;
            }
            if (f->vol->ops->relink(f->vol, first, n, n) == 0 && func_02fbe40c() != 0x65)
                goto done;
            if (f->vol->ops->flush(f->vol->handle) == 0)
                goto done;
        }
    } else {
        if (func_02fbe40c() != 6 || !(flags & 0x100))
            goto done;
        func_02fbe3f0(0);
        if (!rw) {
            err = 1;
            goto done;
        }
        create = 0;
        if (mode == 0x80)
            create = 1;
        f = func_02fb8a4c(dir, vol + 0x2a4, tmp, create, 0);
        if (f == 0)
            goto done;
        fd->file = f;
    }
    if (f->ent->f24 == 1)
        f->ent->f28 = 0;
    if (flags & 0x10)
        f->ent->f28 |= 0x10;
    if (rw) {
        f->ent->f28 |= 1;
        if (flags & 0x800)
            f->ent->f28 |= 2;
    }
    if (flags & 4)
        f->ent->f28 |= 4;
    fd->flags = flags;
    fd->f8 = 0;
    if (func_02fb6758(fd) != 0) {
        if (dir != 0)
            func_02fb95e0(dir);
        if (func_02fb6b70(drv) == 0)
            return -1;
        return slot;
    }
done:
    func_02fb65c4(fd);
    if (dir != 0)
        func_02fb95e0(dir);
    if (err != 0)
        func_02fbe3f0(err);
    func_02fb6b70(drv);
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb79bc
struct Ent02FB79BC { u8 raw[32]; };
struct Hist02FB79BC { int count; int index; u32 sector[3]; };
extern u8* func_030435f0(u8* vol, u32 sector);
extern u8* ARM7i_Gap_03042C00(u8* out, int* state, const u8* entry, int count);
extern void func_02fbd30c(u8* buf);
u8* ARM7i_02FB79BC(u8* vol, struct Hist02FB79BC* h, u8* out)
{
    u8* buf;
    u8* q;
    u8* p;
    int second;
    int third;
    int state;
    int first;
    out[0] = 0;
    out[1] = 0;
    if (h->count != 0) {
        buf = func_030435f0(vol, h->sector[0]);
        if (buf != 0) {
            p = buf + 28;
            p += h->index * 32;
            first = h->index + 1;
            if (h->count <= first)
                first = h->count;
            state = 0;
            q = ARM7i_Gap_03042C00(out, &state, p, first);
            func_02fbd30c(buf);
            if (q == 0)
                return 0;
            if (h->sector[1] != 0) {
                buf = func_030435f0(vol, h->sector[1]);
                if (buf != 0) {
                    second = h->count - first;
                    if (second > 16)
                        second = 16;
                    if (second != 0)
                        q = ARM7i_Gap_03042C00(q, &state, buf + 28 + 15 * 32, second);
                    func_02fbd30c(buf);
                    if (q == 0)
                        return 0;
                    if (h->sector[2] != 0) {
                        buf = func_030435f0(vol, h->sector[2]);
                        if (buf != 0) {
                            third = h->count - (second + first);
                            if (third > 16)
                                third = 16;
                            if (third != 0)
                                q = ARM7i_Gap_03042C00(q, &state, buf + 28 + 15 * 32, third);
                            func_02fbd30c(buf);
                            if (q == 0)
                                return 0;
                        }
                    }
                }
            }
        }
    }
    return out;
}
#endif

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
        e = func_02fb8780(0, dir, s, 0, 0);
        done = 0;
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
