#include "native_recovered_network.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#if ARM7I_FUNCTION == 0x02fbc5c0
extern u8* data_02fdcd00;
extern void func_02fbe3f0(u32 error);
extern int func_02fb6a34(const u8 *path);
extern void func_02fb95e0(u8* entry);
extern void func_02fb6b28(u32 handle);
int ARM7i_02FBC5C0(const u8 *path, u8* out)
{
    int result = 0;
    int handle;
    u8* entry;
    if (data_02fdcd00 == 0)
        return 0;
    func_02fbe3f0(0);
    handle = func_02fb6a34(path);
    if (handle < 0)
        return 0;
    entry = ARM7I_02FB8558(path);
    if (entry != 0) {
        if (*(u32*)(entry + 20) != 0)
            *out = 16;
        else
            *out = *(u8*)(*(u32*)(entry + 4) + 11);
        func_02fb95e0(entry);
        result = 1;
    }
    func_02fb6b28(handle);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe550
struct List02FBE550 { struct List02FBE550* next; u8 pad4[0x14]; u32 used; u8 pad1c[4]; };
struct Node02FBE550 { u8 pad0[0x40]; struct Node02FBE550* next; u8 pad44[4]; u32 used; u8 pad4c[0x18]; };
struct File02FBE550 { u8 pad0[0x18]; u32 used; u8 pad1c[0x10]; };
struct Vol02FBE550 { u8 pad0[0x528]; u8 lru[0x40]; u8* pool; u8 pad56c[8]; };
struct Ctx02FBE550 {
    int nvol;
    u32 f04;
    u32 f08;
    int nfile;
    int nlist;
    int nnode;
    u32 f18;
    u32 a1c[26];
    u32 a84[26];
    struct Vol02FBE550* vols;
    u32 ff0;
    u32 ff4;
    struct File02FBE550* files;
    struct List02FBE550* listpool;
    struct Node02FBE550* nodepool;
    u32 a104[26];
    u32 a16c[26];
    u32 a1d4[26];
    u32 a23c[26];
    u32 f2a4;
    u8 pool[0x34];
    struct Node02FBE550* nodes;
    struct List02FBE550* list;
};
extern struct Ctx02FBE550* data_02fdcd00;
extern int ARM7i_02FBE1E0(void);
extern void func_02fb53ec(void* dst, int value, u32 size);
extern int ARM7i_02FBD9E4(u8* pool, u32 a, u32 b, u32 c, u32 d);
extern int ARM7i_02FBDF24(u8* lru, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
int ARM7i_02FBE550(void)
{
    int i;
    u32 sz;
    int j;
    struct Vol02FBE550* v;
    struct List02FBE550* e;
    struct Node02FBE550* n;
    if (ARM7i_02FBE1E0() == 0)
        return 0;
    sz = sizeof(struct Vol02FBE550);
    sz *= data_02fdcd00->nvol;
    func_02fb53ec(data_02fdcd00->vols, 0, sz);
    if (ARM7i_02FBD9E4(data_02fdcd00->pool, data_02fdcd00->f04, data_02fdcd00->ff0, data_02fdcd00->f08, data_02fdcd00->ff4) == 0)
        return 0;
    v = data_02fdcd00->vols;
    for (i = 0; i < data_02fdcd00->nvol; i++, v++) {
        v->pool = data_02fdcd00->pool;
        if (ARM7i_02FBDF24(v->lru, data_02fdcd00->a1c[i], data_02fdcd00->a104[i], data_02fdcd00->a84[i],
                          data_02fdcd00->a16c[i], data_02fdcd00->a1d4[i], data_02fdcd00->a23c[i]) == 0)
            return 0;
    }
    data_02fdcd00->list = data_02fdcd00->listpool;
    j = 1;
    data_02fdcd00->list->used = j;
    i = 0;
    if (i < data_02fdcd00->nlist - 1) {
        for (; i < data_02fdcd00->nlist - 1; i++, j++) {
            e = &data_02fdcd00->list[j];
            e->used = 1;
            data_02fdcd00->list[i].next = e;
        }
    }
    data_02fdcd00->list[data_02fdcd00->nlist - 1].next = 0;
    data_02fdcd00->nodes = data_02fdcd00->nodepool;
    n = data_02fdcd00->nodes;
    for (i = 0; i < data_02fdcd00->nnode - 1; i++) {
        n->used = 1;
        n++;
        data_02fdcd00->nodes->next = n;
        data_02fdcd00->nodes++;
        data_02fdcd00->nodes->next = 0;
    }
    for (i = 0; i < data_02fdcd00->nfile; i++)
        data_02fdcd00->files[i].used = 1;
    data_02fdcd00->nodes = data_02fdcd00->nodepool;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd908
extern u8* data_02fdcd00;
extern u32 func_02fb29dc(u8* vol, u32 cluster);
extern void func_02fbc81c(u32 lock);
extern void func_02fbc828(u32 lock);
extern u8* func_02fbd734(u8* vol, u32 sector);
extern void func_02fbd368(u8* entry);
void ARM7i_02FBD908(u8* vol, u32 cluster)
{
    int i;
    u32 sector;
    u8* entry;
    if (cluster < 2 || cluster > *(u32*)(vol + 0x38))
        return;
    while (cluster != 0xffffffff) {
        sector = func_02fb29dc(vol, cluster);
        if (sector != 0) {
            i = 0;
            if (i < *(u8*)(vol + 0x58)) {
                for (; i < *(u8*)(vol + 0x58); i++, sector++) {
                    func_02fbc81c(*(u32*)(data_02fdcd00 + 0x358));
                    entry = func_02fbd734(vol, sector);
                    if (entry != 0)
                        (*(u32*)(entry + 16))++;
                    func_02fbc828(*(u32*)(data_02fdcd00 + 0x358));
                    if (entry != 0)
                        func_02fbd368(entry);
                }
            }
        }
        cluster = (*(u32 (**)(u8*, u32))(*(u32*)(vol + 0x570) + 4))(vol, cluster);
        if (cluster == 0)
            break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb8848
extern u8* data_02fdcd00;
extern int func_02fb9698(void);
extern u32 func_02fba890(u8* vol, u32 cl);
extern u32* func_02fb9104(u8* vol);
extern u32* func_02fb9404(void);
extern void func_02fb954c(u32 h);
extern void func_02fbe754(u32* d);
extern void func_02fbe3f0(u32 err);
extern u32 func_02fb29dc(u8* vol, u32 cl);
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
    if (cl < 2 || cl > *(u32*)(vol + 0x38)) {
        if (d != 0) {
            func_02fb954c(d[1]);
            func_02fbe754(d);
        }
        func_02fbe3f0(101);
        return 0;
    }
    c = func_02fb29dc(vol, cl);
    d[0] = (u32)vol;
    d[2] = c;
    d[3] = c;
    d[4] = 0;
    d[5] = 0;
    e = func_030435f0(vol, c);
    d[7] = (u32)e;
    if (e != 0) {
        func_02fbc81c(*(u32*)(data_02fdcd00 + 0x358));
        ARM7i_CopyEntry_02FB9604(d[1], e + 28);
        func_02fbc828(*(u32*)(data_02fdcd00 + 0x358));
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

#if ARM7I_FUNCTION == 0x02fbc490
extern u16* func_02fbc188(u8* vol, u32 index, int write);
int ARM7i_02FBC490(u8* vol)
{
    int i;
    u16* p;
    u32 count;
    u32 c;
    u32 k;
    count = 0;
    p = func_02fbc188(vol, 2, 0);
    if (p == 0)
        return 0;
    for (i = 2, p += 2; i < 256; i++, p++) {
        if (*p == 0)
            count++;
    }
    c = 256;
    for (;;) {
        p = func_02fbc188(vol, c, 0);
        if (p == 0)
            return 0;
        c += 256;
        if (c > *(u32*)(vol + 0x38))
            break;
        for (i = 0; i < 256; i++, p++) {
            if (*p == 0)
                count++;
        }
    }
    k = c - 256;
    while (k++ <= *(u32*)(vol + 0x38)) {
        if (*p == 0)
            count++;
        p++;
    }
    *(u32*)(vol + 0x84) = count;
    return 1;
}
#endif
