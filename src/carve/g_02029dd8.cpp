
#include "../region.h"

extern "C" unsigned int func_02029ab8(...);

extern "C" void* GetGlobalContext(...);
extern "C" void MI_UncompressLZ16(...);

extern "C" void MIi_CpuCopyFast(...);
extern "C" void* getDataSize(...);
extern "C" void func_02015ac8(...);
extern "C" unsigned int data_02134928;
extern "C" unsigned char data_021359a0[];
typedef struct ResEnt12 { unsigned int id; unsigned int pad; unsigned int size; } ResEnt12;
typedef struct ResEnt8 { unsigned int id; unsigned int size; } ResEnt8;
extern "C" ResEnt12* data_0210392c[];
extern "C" ResEnt8* data_02117bc4[];
extern "C" unsigned int data_02134904;
extern "C" unsigned int data_02134918;
extern "C" unsigned char data_02135da0[];
extern "C" unsigned char g_021355A0[];
extern "C" unsigned char data_02134890;
typedef struct CopyReq { void* src; void* dst; unsigned int size; } CopyReq;
extern "C" CopyReq data_02134894[];
extern "C" unsigned char g_21348d8;
extern "C" unsigned char data_0212c7c8[];
extern "C" unsigned short data_020cf948[];
extern "C" unsigned char data_020cf924[];
#pragma cplusplus off

// rom: 0x2029dd8 func_02029dd8
void func_02029dd8(void)
{
    unsigned char* src;
    unsigned char* dst;
    unsigned int mask;
    unsigned char i;
    dst = (unsigned char*)0x5000000;
    mask = data_02134904;
    if (mask != 0) {
        src = data_02135da0;
    } else {
        mask = data_02134918;
        src = g_021355A0;
    }
    for (; mask != 0; mask >>= 1) {
        if (mask & 1)
            MIi_CpuCopyFast(src, dst, 0x20);
        src += 0x20;
        dst += 0x20;
    }
    data_02134918 = 0;
    data_02134904 = 0;
    for (i = 0; i < data_02134890; i++) {
        CopyReq* r = &data_02134894[i];
        MIi_CpuCopyFast(r->src, r->dst, r->size);
    }
    data_02134890 = 0;
}

// rom: 0x2029eac func_02029eac
void func_02029eac(void)
{
    unsigned char* src;
    unsigned char* dst;
    unsigned int mask;
    mask = data_02134928;
    src = data_021359a0;
    dst = (unsigned char*)0x5000400;
    for (; mask != 0; mask >>= 1) {
        if (mask & 1)
            MIi_CpuCopyFast(src, dst, 0x20);
        src += 0x20;
        dst += 0x20;
    }
    data_02134928 = 0;
}

// rom: 0x2029f10 func_02029f10
void func_02029f10(void)
{
    unsigned int i;
    unsigned int size;
    ResEnt12* e;
    unsigned int last;
    unsigned int id;
    for (i = 0; i < 0x2b; i++) {
        e = data_0210392c[i];
        if (e != 0) {
            do {
                id = e->id;
                last = (id >> 24) & 0x80;
                if (e->size == 0) {
                    getDataSize(GetGlobalContext(), &size, id & 0xffffff);
                    e->size = size;
                }
                e++;
            } while (last);
        }
    }
}

// rom: 0x2029f7c func_02029f7c
void func_02029f7c(void)
{
    unsigned int i;
    unsigned int size;
    for (i = 0; i < 0x92; i++) {
        ResEnt8* e = data_02117bc4[i];
        if (e != 0) {
            unsigned int id;
            do {
                id = e->id;
                if (e->size == 0) {
                    getDataSize(GetGlobalContext(), &size, id & 0xffffff);
                    e->size = size;
                }
                e++;
            } while (id & 0x80000000);
        }
    }
}

// rom: 0x2029fe8 func_02029fe8
void func_02029fe8(int idx)
{
    ResEnt12* e = data_0210392c[idx];
    do {
        unsigned int k;
        int ok;
        unsigned int id;
        id = e->id;
        ok = 0;
        k = (id >> 24) & 0xf;
        switch (k) {
        case 0xd:
            return;
        case 0xe:
            if (g_21348d8 >= 1)
                ok = 1;
            break;
        case 0xf:
            if (g_21348d8 != 0)
                ok = 1;
            break;
        case 0xa:
            ok = 1;
            break;
        default:
            if (k == g_21348d8)
                ok = 1;
            break;
        }
        if (ok) {
            unsigned int res;
            unsigned int i;
            unsigned int n;
            unsigned int size;
            void* p;
            res = id & 0xffffff;
            n = data_0212c7c8[0x8e];
            if (n >= 6) {
                for (i = 0; i < 0x19; i += 5) {
                    if (res == data_020cf948[i]) {
                        res = data_020cf948[i + n - 5];
                        break;
                    }
                }
            } else {
                res = func_02029ab8((unsigned short)res, data_020cf924, 3);
            }
            p = getDataSize(GetGlobalContext(), &size, res);
            {
                unsigned int dst = e->pad;
                unsigned int sz = e->size;
                if (sz & 0x80000000)
                    MI_UncompressLZ16(p, dst);
                else
                    func_02015ac8(p, dst, sz);
            }
        }
    } while ((e++->id >> 24) & 0x80);
}

// rom: 0x202a128 func_0202a128
void func_0202a128(unsigned short* dst, unsigned short* src, unsigned short w, unsigned short h)
{
    unsigned short i;
    unsigned short skip = (h & 0x8000) ? 0x40 - w : 0x20 - w;
    h &= 0x7fff;
    do {
        for (i = 0; i < w; i++)
            *dst++ = *src++;
        dst += skip;
    } while (--h);
}
