#include "native_recovered_network.h"
/* ARM7i slice 54 functions, derived from ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;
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

#if ARM7I_FUNCTION == 0x02fbf820
int ARM7i_02FBF820(u8* object, u32 offset, u32* output)
{
    u8* layout;
    u32 start;
    u32 end;
    int result;
    u32 position;
    u32 unit;
    layout = **(u8***)object;
    position = offset >> (F32(layout, 0x5c) + 9);
    unit = F32(layout, 0x28);
    start = F32(object, 0x20);
    if (unit == 8)
        end = start + (F32(object, 0x24) >> 2);
    else
        end = start + (F32(object, 0x24) >> 1);
    if (position >= start && position < end) {
        result = 1;
        if (unit == 8)
            *output = ((u32*)FPTR(object, 0x28))[position - start];
        else
            *output = ((u16*)FPTR(object, 0x28))[position - start];
    } else {
        result = 0;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe950
extern u8* func_02fb288c(int drive);
extern void func_02fbe904(const char* fmt, ...);
extern void func_02fb53ec(void* dst, int value, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern char data_02fcc0b4[], data_02fcc0cc[], data_02fcc0dc[], data_02fcc0f0[], data_02fcc104[], data_02fcc11c[], data_02fcc130[];
struct Geometry02FBE950 { u32 f0, f4, f8, f12, f16; u8 pad[52]; };
/* Device control dispatcher; each request logs its DEVCTL_* name (strings at 0x02fcc0b4..0x02fcc130). */
int ARM7i_02FBE950(int drive, int cmd, void* out)
{
    struct Geometry02FBE950 geom;
    u8* dev;
    dev = func_02fb288c(drive);
    switch (cmd) {
    case 5: /* DEVCTL_GET_GEOMETRY */
        func_02fbe904(data_02fcc0b4);
        func_02fb53ec(&geom, 0, 72);
        geom.f12 = 0; geom.f0 = 0; geom.f4 = 0; geom.f8 = 0; geom.f16 = 0;
        func_037c7668(&geom, out, 72);
        return -1;
    case 4: /* DEVCTL_FORMAT */
        func_02fbe904(data_02fcc0cc);
        break;
    case 6:
        F32(dev, 0x4b0) &= ~0x80;
        break;
    case 0: /* DEVCTL_CHECKSTATUS */
        func_02fbe904(data_02fcc0dc);
        return (F32(dev, 0x4b0) & 0x40) ? 1 : 0;
    case 1: /* DEVCTL_WARMSTART */
        func_02fbe904(data_02fcc0f0);
        F32(dev, 0x4b0) |= 0x40;
        F32(dev, 0x4b4) = 0;
        return 0;
    case 2: /* DEVCTL_POWER_RESTORE */
        func_02fbe904(data_02fcc104);
        break;
    case 3: /* DEVCTL_POWER_LOSS */
        func_02fbe904(data_02fcc11c);
        break;
    default: /* DEVCTL_unknown */
        func_02fbe904(data_02fcc130);
        break;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbeb24
extern u8* func_02fb288c(int drive);
extern void func_02fb53ec(void* dst, int value, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_02fb5fdc(void* handle, int a, u32* out, int b);
extern u32 func_037c3bc8(u32 num, u32 den);
extern u8* data_02fdd230[];
extern u32 data_02fcc14c[];
struct Geo { u16 heads; u16 cylinders; u16 spt; u16 pad; u32 sectors; u32 total; };
extern struct Geo data_02fdd220;
struct Info { u32 heads, cylinders, spt, total, f16; u8 pad[52]; };
int ARM7i_02FBEB24(int drive, int cmd, void* out)
{
    struct Info info;
    u32 b, a;
    u8* dev;
    s32 mb;
    u32 n;
    u32 spt; u32 heads; u32 t; u32 cyl; u32 total;
    dev = func_02fb288c(drive);
    switch (cmd) {
    case 5:
        func_02fb53ec(&info, 0, 72);
        func_02fb5fdc(data_02fdd230[drive], 0, &a, 0);
        func_02fb5fdc(data_02fdd230[drive], 0, &b, 2);
        func_02fb5fdc(data_02fdd230[drive], 0, &a, 0);
        n = b >> 9;
        data_02fdd220.sectors = n;
        mb = n >> 11;
        for (;;) {
            if (mb <= 2) { data_02fdd220.heads = 2; data_02fdd220.spt = 16; break; }
            if (mb <= 16) { data_02fdd220.heads = 2; data_02fdd220.spt = 32; break; }
            if (mb <= 32) { data_02fdd220.heads = 4; data_02fdd220.spt = 32; break; }
            if (mb <= 128) { data_02fdd220.heads = 8; data_02fdd220.spt = 32; break; }
            if (mb <= 256) { data_02fdd220.heads = 16; data_02fdd220.spt = 32; break; }
            if (mb <= 504) { data_02fdd220.heads = 16; data_02fdd220.spt = 63; break; }
            if (mb <= 1008) { data_02fdd220.heads = 32; data_02fdd220.spt = 63; break; }
            if (mb <= 2016) { data_02fdd220.heads = 64; data_02fdd220.spt = 63; break; }
            if (mb <= 2048) { data_02fdd220.heads = 128; data_02fdd220.spt = 63; break; }
            if (mb <= 4032) { data_02fdd220.heads = 128; data_02fdd220.spt = 63; break; }
            if (mb <= 32768) { data_02fdd220.heads = 255; data_02fdd220.spt = 63; break; }
        }
        spt = data_02fdd220.spt; heads = data_02fdd220.heads;
        t = heads * spt;
        data_02fdd220.cylinders = func_037c3bc8(n, t);
        cyl = data_02fdd220.cylinders;
        total = cyl * t;
        data_02fdd220.total = total;
        info.total = total;
        info.heads = heads; info.cylinders = cyl; info.spt = spt; info.f16 = 0;
        func_037c7668(&info, out, 72);
        return 0;
    case 4:
        return 0;
    case 6:
        F32(dev, 0x4b0) &= ~0x80;
        return 0;
    case 0:
        if (!(F32(dev, 0x4b0) & 0x40))
            return 0;
        if (data_02fcc14c[drive] != 0) {
            data_02fcc14c[drive] = 0;
            F32(dev, 0x4b0) |= 0x80;
            return 3;
        }
        F32(dev, 0x4b0) |= 0x80;
        return 0;
    case 1:
        F32(dev, 0x4b0) |= 0x41;
        return 0;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbfb94
extern u8* data_02fdcd00;
extern int func_02fb54a8(int* drive, u8* path);
extern int func_02fb6a34(u8* path);
extern void func_02fbe3f0(int code);
extern u8* func_02fb28c0(int drive);
extern int func_02fb7bf0(u8* a, u8* b, u32* name, u8* path);
extern int func_02fb9698(u8* d);
extern u8* func_02fb8780(int a, u8* d, u8* name, u32* info, int b);
extern int func_02fb96c4(u8* e);
extern int func_02fb9680(u8* d);
extern u32 func_02fba890(u32 a, u32 b);
extern u8* func_02fbffe8(u8* d, u8* name, u32* info, int attr, u32 cluster);
extern u8* func_02fb8a4c(u8* d, u8* name, u32* info, int attr, u32 cluster);
extern int func_02fb8f00(u8* n, int a, int b);
extern void func_02fba8ac(u32 a, u32 b, int c);
extern int func_02fb8de0(u8* e);
extern void func_02fb95e0(u8* e);
extern int func_02fbe40c(void);
extern int func_02fb6b70(int drive);
int ARM7i_02FBFB94(u8* src, u8* dst)
{
    int drive;
    u32 info;
    int drive2;
    u8* dev;
    u8* ent;
    u8* srcDir;
    u8* newEnt;
    u8* dstDir;
    int err;
    int result;
    if (data_02fdcd00 == 0)
        return 0;
    err = 0;
    if (!func_02fb54a8(&drive, src) || !func_02fb54a8(&drive2, dst) || drive != drive2) {
        func_02fbe3f0(11);
        return 0;
    }
    drive = func_02fb6a34(src);
    if (drive < 0)
        return err;
    func_02fbe3f0(0);
    ent = 0;
    srcDir = 0;
    newEnt = 0;
    dstDir = 0;
    result = 0;
    dev = func_02fb28c0(drive);
    do {
        if (!func_02fb7bf0(dev + 0x98, dev + 0x2a4, &info, src)) {
            err = 10;
            break;
        }
        srcDir = ARM7I_02FB8558(dev + 0x98);
        if (srcDir == 0)
            break;
        if (!func_02fb9698(srcDir)) {
            err = 6;
            break;
        }
        ent = func_02fb8780(0, srcDir, dev + 0x2a4, &info, 0);
        if (ent == 0)
            break;
        if (func_02fb96c4(ent) != 0 || S32(FPTR(ent, 4), 0x24) > 1 || (F8(FPTR(ent, 4), 11) & 9)) {
            err = 1;
            break;
        }
        newEnt = ARM7I_02FB8558(dst);
        if (newEnt != 0) {
            err = 3;
            break;
        }
        func_02fbe3f0(0);
        if (!func_02fb7bf0(dev + 0x98, dev + 0x2a4, &info, dst)) {
            err = 10;
            break;
        }
        dstDir = ARM7I_02FB8558(dev + 0x98);
        if (dstDir == 0 || !func_02fb9698(dstDir) || func_02fb9680(dstDir)) {
            err = 10;
            break;
        }
        {
            u32 cluster = func_02fba890(F32(ent, 0), F32(ent, 4));
            int attr = F8(FPTR(ent, 4), 11);
            if (attr & 0x10)
                newEnt = func_02fbffe8(dstDir, dev + 0x2a4, &info, attr, cluster);
            else
                newEnt = func_02fb8a4c(dstDir, dev + 0x2a4, &info, attr, cluster);
        }
        if (newEnt == 0)
            break;
        F8(FPTR(newEnt, 4), 11) = F8(FPTR(ent, 4), 11);
        F16(FPTR(newEnt, 4), 22) = F16(FPTR(ent, 4), 22);
        F16(FPTR(newEnt, 4), 24) = F16(FPTR(ent, 4), 24);
        F32(FPTR(newEnt, 4), 28) = F32(FPTR(ent, 4), 28);
        if (!func_02fb8f00(newEnt, 0, 0))
            break;
        func_02fba8ac(F32(ent, 0), F32(ent, 4), 0);
        if (func_02fb8de0(ent)) {
            err = 0;
            result = 1;
        }
    } while (0);
    if (srcDir)
        func_02fb95e0(srcDir);
    if (ent)
        func_02fb95e0(ent);
    if (dstDir)
        func_02fb95e0(dstDir);
    if (newEnt)
        func_02fb95e0(newEnt);
    if (err != 0 && func_02fbe40c() == 0)
        func_02fbe3f0(err);
    if (func_02fb6b70(drive) == 0)
        result = 0;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fbffe8
struct Ops02FBFFE8 { u8 pad0[8]; int (*release)(u8* vol, u32 cluster); u8 pad1[4]; int (*flush)(u32 drive); };
struct Vol02FBFFE8 { u8 pad0[0x34]; u32 drive; u8 pad1[0x570 - 0x38]; struct Ops02FBFFE8* ops; };
extern void func_02fbe3f0(int code);
extern int func_02fbae04(u8* path, u8* info);
extern u32 func_02fba2a4(u8* vol, u8* dir);
extern int func_02fb2810(u8* vol, u32 cluster);
extern u32* func_02fb9404(void);
extern u32 func_02fb29dc(u8* vol, u32 cluster);
extern u8* func_030435f0(u8* vol, u32 sector);
extern u8* func_02fbd4ec(u8* vol, u32 sector);
extern void func_02fb95e0(void* h);
extern void func_02fbc848(u16* dt);
extern void func_02fb8fec(u8* out, const u8* name, const u8* ext, u8 attr, u32 cluster, u32 size, u16* dt);
extern void func_02fb9078(u8* dst, const u8* src);
extern u32 func_02fb9188(u8* dir);
extern u32 func_02fba274(u8* vol, u32* h);
extern int func_02fbd68c(u8* buf);
extern void func_02fbd368(u8* buf);
extern void func_02fbd30c(u8* buf);
extern int func_02fb7184(u32* h, u8* dir, u8 attr, u32 cluster, u8* path, u8* info);
u32* ARM7i_02FBFFE8(u8* dir, u8* path, u8* info, u8 attr, u32 given)
{
    u32* h;
    u8* buf;
    u32 cluster;
    struct Vol02FBFFE8* vol;
    int ok;
    u32 isDir;
    u8 entry[100];
    u16 dt[2];
    u8 name[4];
    u8 ext[4];
    ok = 1;
    if (dir == 0 || F32(dir, 0) == 0) {
        func_02fbe3f0(103);
        return 0;
    }
    if (!func_02fbae04(path, info)) {
        func_02fbe3f0(10);
        return 0;
    }
    vol = (struct Vol02FBFFE8*)F32(dir, 0);
    cluster = given;
    isDir = attr & 0x10;
    if (isDir && given == 0) {
        cluster = func_02fba2a4((u8*)vol, dir);
        if (cluster == 0) {
            ok = 0;
        } else if (func_02fb2810((u8*)vol, cluster) == 0) {
            vol->ops->release((u8*)vol, cluster);
            ok = 0;
        }
    }
    if (!ok)
        return 0;
    h = func_02fb9404();
    if (h == 0)
        return 0;
    h[0] = F32(dir, 0);
    if (isDir) {
        if (given != 0) {
            buf = func_030435f0((u8*)vol, func_02fb29dc((u8*)vol, given));
            if (buf == 0) {
                func_02fb95e0(h);
                return 0;
            }
        } else {
            buf = func_02fbd4ec((u8*)vol, func_02fb29dc((u8*)vol, cluster));
            if (buf == 0) {
                func_02fb95e0(h);
                vol->ops->release((u8*)vol, cluster);
                return 0;
            }
        }
        name[0] = '.';
        name[1] = 0;
        ext[0] = 0;
        func_02fbc848(dt);
        func_02fb8fec(entry, name, ext, 16, cluster, 0, dt);
        func_02fb9078(buf + 28, entry);
        h[2] = func_02fb9188(dir);
        {
            u32 parent = func_02fba274((u8*)vol, h);
            name[0] = '.';
            name[1] = '.';
            name[2] = 0;
            ext[0] = 0;
            func_02fb8fec(entry, name, ext, 16, parent, 0, dt);
        }
        func_02fb9078(buf + 60, entry);
        if (func_02fbd68c(buf) == 0) {
            func_02fbd368(buf);
            func_02fb95e0(h);
            if (given == 0)
                vol->ops->release((u8*)vol, cluster);
            return 0;
        }
        func_02fbd30c(buf);
        if (!func_02fb7184(h, dir, attr, cluster, path, info)) {
            if (cluster != 0 && given == 0)
                vol->ops->release((u8*)vol, cluster);
            func_02fb95e0(h);
            return 0;
        }
    }
    if (vol->ops->flush(vol->drive) == 0) {
        func_02fb95e0(h);
        return 0;
    }
    return h;
}
#endif

#if ARM7I_FUNCTION == 0x02fc044c
struct Lfn02FC044C { u32 count; u32 index; u32 h0; u32 h1; u32 h2; u8 sum; };
struct Buf02FC044C { u8 hdr[24]; u32 f24; u8 data[16][32]; };
struct Ctx02FC044C { u32 vol; u8* entry; u32 f8; u32 sector; s32 index; u32 f14; u32 f18; struct Buf02FC044C* buf; };
extern int func_02fbe3f0(u32 v);
extern struct Buf02FC044C* func_02fbd434(void);
extern void func_02fb7b04(struct Lfn02FC044C* l);
extern struct Buf02FC044C* func_030435f0(u32 vol, u32 sector);
extern void func_02fb7b20(struct Lfn02FC044C* l, u32 sector, s32 index);
extern u8* func_02fb79bc(u32 vol, struct Lfn02FC044C* l, u8* out);
extern int func_030430cc(u8* pat, u8* name, int wild);
extern u8 func_02fb74fc(const u8* e);
extern void func_02fbafd8(u16* dst, const u8* name, const u8* ext);
extern int func_02fb7e18(u8* pat, u16* name, int wild);
extern u8* func_02fb9374(u32 vol, u32 b, s32 c);
extern void func_02fb954c(u8* e);
extern u8* func_02fb9448(void);
extern void func_02fb9604(u8* dst, u8* src);
extern void func_02fb92f4(u8* node, u32 a, u32 b, s32 c);
extern void func_02fbd48c(struct Buf02FC044C* b);
extern void func_02fbd30c(struct Buf02FC044C* b);
extern int func_02fb91f8(struct Ctx02FC044C* c);
extern int func_02fbe40c(void);

int ARM7i_02FC044C(struct Ctx02FC044C* ctx, u8* pat, int unused, int mode, int useLfn)
{
    u16 name[13];
    struct Lfn02FC044C lfn;
    struct Buf02FC044C* buf;
    u8* e;
    struct Buf02FC044C* tmp;
    u32 ord;
    int wild;
    int found;
    u8* node;

    wild = 0;

    func_02fbe3f0(0);
    tmp = func_02fbd434();
    if (tmp == 0)
        return 0;
    func_02fb7b04(&lfn);
    if (mode == 1)
        wild = 1;
    buf = func_030435f0(ctx->vol, ctx->sector);
    ctx->buf = buf;
    ord = 0;
    while (buf != 0) {
        for (e = buf->data[ctx->index]; ctx->index < 16; ctx->index++, e += 32) {
            u32 c = e[0];
            if (c == 0) {
                func_02fbe3f0(6);
                goto fail;
            }
            if (c == 0xe5) {
                func_02fb7b04(&lfn);
                continue;
            }
            if (e[11] == 0x0f) {
                if (c & 0x40) {
                    func_02fb7b20(&lfn, ctx->sector, ctx->index);
                    ord = e[0];
                    lfn.sum = e[13];
                    continue;
                }
                if (lfn.count == 0)
                    continue;
                if ((c & 0x3f) == (ord & 0x3f) - 1 && e[13] == lfn.sum) {
                    ord = c;
                    func_02fb7b20(&lfn, ctx->sector, ctx->index);
                    continue;
                }
                ord = 0;
                func_02fb7b04(&lfn);
                continue;
            }
            if (lfn.count != 0) {
                if (mode == 2) {
                    found = 1;
                } else if (mode == 3) {
                    found = 0;
                } else {
                    u8* lname = useLfn ? func_02fb79bc(ctx->vol, &lfn, tmp->data[0]) : 0;
                    if (lname == 0)
                        found = 0;
                    else
                        found = func_030430cc(pat, lname, wild);
                }
            } else {
                found = 0;
            }
            if (found) {
                found = func_02fb74fc(e) == lfn.sum ? 1 : 0;
            } else if (mode == 2) {
                found = 1;
            } else if (mode == 3) {
                if (e[0] == '.' && e[1] == '.')
                    found = 1;
            } else {
                func_02fbafd8(name, e, e + 8);
                found = func_02fb7e18(pat, name, wild);
            }
            if (found && (e[11] & 8) && mode != 2 && mode != 1)
                found = 0;
            if (found) {
                node = func_02fb9374(ctx->vol, buf->f24, ctx->index);
                if (node != 0) {
                    func_02fb954c(ctx->entry);
                    ctx->entry = node;
                    goto done;
                }
                node = func_02fb9448();
                if (node == 0)
                    goto fail;
                func_02fb954c(ctx->entry);
                ctx->entry = node;
                func_02fb9604(node, e);
                func_02fb92f4(ctx->entry, ctx->vol, ctx->sector, ctx->index);
                if (lfn.count != 0) {
                    if (func_02fb74fc(e) != lfn.sum)
                        func_02fb7b04(&lfn);
                    *(struct Lfn02FC044C*)(ctx->entry + 76) = lfn;
                } else {
                    func_02fb7b04((struct Lfn02FC044C*)(ctx->entry + 76));
                }
                goto done;
            fail:
                func_02fbd48c(tmp);
                func_02fbd30c(buf);
                return 0;
            done:
                func_02fbd48c(tmp);
                func_02fbd30c(buf);
                return 1;
            }
            func_02fb7b04(&lfn);
        }
        func_02fbd30c(buf);
        if (!func_02fb91f8(ctx))
            break;
        ctx->index = 0;
        buf = func_030435f0(ctx->vol, ctx->sector);
        ctx->buf = buf;
    }
    if (func_02fbe40c() == 0)
        func_02fbe3f0(6);
    func_02fbd48c(tmp);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03043354
struct Pwr03043354 { u16 status; u16 pad; u32 f4; u32 counter; };
extern struct Pwr03043354 data_02fe15f4;
extern u8 data_02fdd324[];
extern u8 data_02fdd304[];
extern void (*data_02fdd29c)(void);
extern u32 data_02fdd2a4;
extern u32 data_02fdd2b0;
extern u32 data_037fc4b8;
extern u16 data_02fcc1c4;
extern void func_037c6eac(void);
extern u16 ARM7i_Gap_02FC3A14(void);
extern u16 func_02fc2f10(void);
extern u16 func_02fc2f8c(u32 reg, u32 mask);
extern int func_02fc4bc8(u16 v, u32 mask);
extern int func_02fc3a2c(u16 status, int on);
extern int func_02fc3aac(u16 status, int on);
extern void func_02fc3208(int v);
extern void func_02fc4aec(u32 bits);
extern void func_02fc38bc(u16 status);
extern int func_037c5540(void* q, void* msg, int flags);
extern int func_037c55cc(void* q, void* msg, int flags);
void ARM7i_03043354(void)
{
    u32 msg;
    u16 status;
    u16 ime;
    func_037c6eac();
    ARM7i_Gap_02FC3A14();
    for (;;) {
        data_02fe15f4.counter++;
        func_037c55cc(data_02fdd324, &msg, 1);
        if (REG32(0x0380ffc0) & 0x100)
            REG32(0x0380ffc0) &= ~0x100;
        func_02fc2f10();
        status = func_02fc2f8c(0x0400481c, 24);
        if (func_02fc4bc8(data_02fe15f4.status, 32) != 0) {
            if (func_02fc4bc8(status, 32) != 0) {
                if (func_02fc3a2c(status, 0) != 0 && data_02fdd29c != 0)
                    data_02fdd29c();
            } else {
                func_02fc3a2c(status, 1);
                if (func_02fc3aac(status, 0) != 0)
                    func_02fc3a2c(status, 1);
            }
        } else if (func_02fc4bc8(status, 32) != 0) {
            if (data_02fdd29c != 0)
                data_02fdd29c();
            if (func_02fc3a2c(status, 0) != 0 && data_02fdd29c != 0)
                data_02fdd29c();
        } else {
            if (func_02fc3aac(status, 0) != 0)
                func_02fc3a2c(status, 1);
        }
        data_02fe15f4.status = status;
        ARM7i_Gap_02FC3A14();
        if (data_02fdd2b0 != 0) {
            ime = func_02fc2f10();
            func_02fc3208(0);
            func_02fc4aec(0x80);
            data_037fc4b8 = 0;
            {
                u16 old = REG16(0x04000208);
                REG16(0x04000208) = ime;
            }
            if (func_02fc4bc8(REG16(0x0400481e), 0x4000) == 1)
                func_02fc3208(1);
            func_037c5540(data_02fdd304, 0, 1);
        }
        if (REG16(0x04004900) & 2) {
            status = REG16(0x0400481c);
            if (func_02fc4bc8(status, 4) != 0 && (data_037fc4b8 == 0 || data_02fcc1c4 != 0xff)) {
                data_037fc4b8 = 0;
                REG32(0x0380ffc0) &= ~0x100;
                func_02fc38bc(status);
                if (data_02fdd2a4 != 0)
                    func_037c5540(data_02fdd304, 0, 1);
            } else {
                func_02fc38bc(status);
            }
        } else {
            func_02fc38bc(REG16(0x0400481c));
            if (data_02fdd2a4 != 0)
                func_037c5540(data_02fdd304, 0, 1);
        }
    }
}
#endif
