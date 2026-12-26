#include "native_recovered_network.h"
/* ARM7i partition 14 (build/agents/A7I_14.tsv), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FP(p, off) (*(void**)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define REG32(a) (*(volatile u32*)(a))
#define REG16(a) (*(volatile u16*)(a))
#define IME (*(vu16*)0x04000208)
/* ARM7 shared-area pointer (fixed hardware-mapped address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }

extern u8 data_02fd0d30[];
extern u8 data_02fd1d30[];
extern u8* data_02fdcd00;

#if ARM7I_FUNCTION == 0x02f94368
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F94368(u32 a, u32 b) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 0;
    msg[1] = a;
    msg[2] = b;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95ca8
extern void func_037c7448(u32 value, void* dst, u32 size);
void ARM7i_02F95CA8(u32 a, u32 b) {
    u32 saved = F32(SHARED_PTR, 0x3e0);
    func_037c7448(0, SHARED_PTR + 0x31c, 0x28);
    func_037c7448(0, SHARED_PTR + 0x344, 0xc0);
    F32(SHARED_PTR, 0x31c) = a;
    F16(SHARED_PTR + 0x300, 0x20) = (u16)b;
    F16(SHARED_PTR + 0x300, 0x22) = (u16)b;
    F32(SHARED_PTR, 0x3e0) = saved;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5200
extern int func_02fb9cf8(int key);
extern void* func_02fbb420(int a);
extern void func_02fbc844(const void* p);
extern void func_02fb5254(int a, int flags);
void ARM7i_Print_02FB5200(int key, int a, int flags)
{
    func_02fbc844(func_02fbb420(func_02fb9cf8(key)));
    func_02fb5254(a, flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fb522c
extern int func_02fb5294(int a, u8* buf);
extern void func_02fb5254(int a, int flags);
void ARM7i_Print_02FB522C(int a, int flags)
{
    u8 buf[16];
    func_02fb5254(func_02fb5294(a, buf), flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5478
extern int func_02fb5404(void* p);
extern int func_02fbe514(int a);
int ARM7i_Open_02FB5478(void* p)
{
    int result = func_02fb5404(p);
    if (result < 0 || func_02fbe514(result) == 0)
        return -1;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb62f4
extern void func_02fbe3f0(int code);
extern int func_02fb606c(void* file, int offset, int* out, int whence);
int ARM7i_Seek_02FB62F4(void* file, int offset, int whence)
{
    int result;
    if (whence == 0) {
        if (offset < 0) {
            func_02fbe3f0(9);
            return -1;
        }
    } else if (whence == 1) {
        if (offset < 0) {
            offset = -offset;
            whence = 3;
        }
    } else if (whence == 2) {
        if (offset <= 0) {
            offset = -offset;
        } else {
            func_02fbe3f0(9);
            return -1;
        }
    }
    if (func_02fb606c(file, offset, &result, whence) != 0)
        return result;
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6b70
extern u8* data_02fdcd00;
extern void* func_02fb288c(int index);
extern void func_02fb2910(int index);
extern void func_02fbc828(void* lock);
int ARM7i_Unlock_02FB6B70(int index)
{
    void* p = func_02fb288c(index);
    if (p != 0 && F32(p, 4) != 0)
        func_02fb2910(index);
    func_02fbc828(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6c80
extern void* func_02fb288c(int index);
extern void func_02fbe3f0(int code);
extern int func_02fb6d04(void* p, int a, int b, int c);
int ARM7i_Call6D04_02FB6C80(int index)
{
    void* p = func_02fb288c(index);
    if (p == 0 || !(F32(p, 0x4b0) & 1)) {
        func_02fbe3f0(0x34);
        return 0;
    }
    return func_02fb6d04(p, 1, 0, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fb7e18
extern int func_030435c8(u8* s, int c);
extern int func_030430cc(void* a, u8* s, int b);
int ARM7i_Call30CC_02FB7E18(void* a, u8* s, int b)
{
    u8 c;
    int result;
    if (func_030435c8(s, 0xe5) != 0)
        return 0;
    c = *s;
    if (c == 5)
        *s = 0xe5;
    result = func_030430cc(a, s, b);
    *s = c;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb80bc
extern int func_02fb7564(void* a, void* b);
struct ARM7iPair { void* a; u8* b; };
int ARM7i_Call7564_02FB80BC(struct ARM7iPair* p)
{
    return func_02fb7564(p->a, p->b + 0x4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb80d4
extern int func_02fb7b04(void* p);
int ARM7i_ClearAt4C_02FB80D4(u8* p)
{
    return func_02fb7b04(p + 0x4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb9604
extern void func_02fb5394(void* dst, const void* src, u32 size);
void ARM7i_CopyEntry_02FB9604(u8* dst, u8* src)
{
    func_02fb5394(dst, src, 8);
    if (dst[0] == 5)
        dst[0] = 0xe5;
    func_02fb5394(dst + 8, src + 8, 3);
    dst[11] = src[11];
    func_02fb5394(dst + 12, src + 12, 8);
    F16(dst, 22) = F16(src, 22);
    F16(dst, 24) = F16(src, 24);
    F16(dst, 20) = F16(src, 20);
    F16(dst, 26) = F16(src, 26);
    F32(dst, 28) = F32(src, 28);
}
#endif

#if ARM7I_FUNCTION == 0x02fb9c54
void ARM7i_Geometry_02FB9C54(u32 size, u32* perCluster, u32* rootEntries)
{
    u32 cluster;
    u32 root;
    if (size <= 1000) {
        cluster = 1;
        root = 32;
    } else {
        root = 512;
        if (size <= 0x2800)
            cluster = 4;
        else if (size <= 0x8000)
            cluster = 8;
        else if (size <= 0x40000)
            cluster = 4;
        else if (size <= 0x80000)
            cluster = 8;
        else if (size <= 0x100000)
            cluster = 16;
        else if (size <= 0x1000000)
            cluster = 8;
        else if (size <= 0x2000000)
            cluster = 16;
        else if (size <= 0x4000000)
            cluster = 32;
        else
            cluster = 64;
    }
    *perCluster = cluster;
    *rootEntries = root;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc7dc
extern void func_02fbac38(u8* p, int c);
void ARM7i_SetDrivePrefix_02FBC7DC(u8* p, int drive)
{
    func_02fbac38(p, (u8)(drive + 'A'));
    func_02fbac38(p + 2, ':');
    p[4] = 0;
    p[5] = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd6c4
void ARM7i_HashInsert_02FBD6C4(u8* table, u8* node)
{
    u32 index = F32(node, 0x18) & F32(table, 0x28);
    F32(node, 8) = ((u32*)FPTR(table, 0x2c))[index];
    ((u8**)FPTR(table, 0x2c))[index] = node;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe420
extern void func_02fb51e4(int a, int b);
extern void func_02fb522c(void* x, int b);
void ARM7i_Func_02FBE420(void* x)
{
    func_02fb51e4(0x7d2, 0);
    func_02fb522c(x, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fc0908
extern u32 data_02fdd298[];
int ARM7i_SetIfFree1_02FC0908(u32 value)
{
    if (data_02fdd298[1] == 0) {
        data_02fdd298[1] = value;
        return 0;
    }
    return 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fc4aec
u32 func_037c6ec0(void);
void func_037c6ed4(u32 state);
extern u8* data_02fcc1cc;
void ARM7i_SetBits34_02FC4AEC(u32 bits) {
    u32 state = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) |= bits;
    func_037c6ed4(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4b1c
u32 func_037c6ec0(void);
void func_037c6ed4(u32 state);
extern u8* data_02fcc1cc;
void ARM7i_ClearBits34_02FC4B1C(u32 bits) {
    u32 state = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) &= ~bits;
    func_037c6ed4(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fc6318
extern u8 data_02fe1718[];
void func_02fc628c(void);
int ARM7i_IsFlag10_02FC6318(void) {
    if (F32(data_02fe1718, 0xc) == 0) func_02fc628c();
    return (data_02fe1718[0] & 0x10) ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc68e0
extern u8 data_02fe472c[];
u32 ARM7i_Get2E0_02FC68E0(void) { return F32(data_02fe472c, 0x2e0); }
#endif

#if ARM7I_FUNCTION == 0x02fcd5c0
extern u8 data_02fe7dfc[];
extern void func_037c5794(void* p);
extern void func_02fcc90c(void);
extern void func_02fcc7f4(void);
void ARM7i_02FCD5C0(void)
{
    func_037c5794(data_02fe7dfc);
    func_02fcc90c();
    func_02fcc7f4();
}
#endif

#if ARM7I_FUNCTION == 0x03041840
struct ARM7iNode { u8 pad[0x40]; struct ARM7iNode* next; };
struct ARM7iNode* ARM7i_PopFree_03041840(u8* owner)
{
    struct ARM7iNode* node = *(struct ARM7iNode**)(owner + 0x43c);
    if (node != 0)
        *(struct ARM7iNode**)(owner + 0x43c) = node->next;
    return node;
}
#endif

#if ARM7I_FUNCTION == 0x03043bb4
extern u16 func_02fc2f10(void);
void ARM7i_03043BB4(u16* out, u16 value)
{
    u16 ime = func_02fc2f10();
    *out = value;
    (void)REG16(0x04000208);
    REG16(0x04000208) = ime;
}
#endif

#if ARM7I_FUNCTION == 0x02f8d448
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D448(void) {
    u16* msg = func_037dd618();
    msg[0] = 0x1b;
    msg[1] = 4;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d728
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D728(u16 a, u16 b) {
    u16* msg = func_037dd618();
    msg[0] = 0x1e;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f9416c
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037de280(void);
extern u32 func_037de5ec(u32 a, u32 b);
extern void func_037de2b0(void);
u32 ARM7i_02F9416C(u32 value) {
    u32 state = func_037c6ec0();
    u32 result;
    func_037de280();
    result = func_037de5ec(4, value);
    func_037de2b0();
    func_037c6ed4(state);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f96248
extern void func_02f974e0(u32 reg, u32 value);
int ARM7i_02F96248(u32 a, u32 b) {
    if (a > 3) return 5;
    if (b > 0x3f) return 5;
    func_02f974e0(0x13, a);
    func_02f974e0(0x35, b);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96fb8
extern void func_037c33f0(void);
void ARM7i_02F96FB8(void) {
    if (!(REG16(0x04808094) & 0x8000)) func_037c33f0();
}
#endif

#if ARM7I_FUNCTION == 0x02f97a9c
extern void func_037c67bc(void* p);
void ARM7i_02F97A9C(void) {
    func_037c67bc(SHARED_PTR + 0x638);
}
#endif

#if ARM7I_FUNCTION == 0x02f98984
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 state);
extern void func_02f98fa4(u32 a);
extern void func_037c0b18(void* a, void* heap, void* b);
void ARM7i_02F98984(void* a, void* b) {
    u8* heap = SHARED_PTR + 0x1ac;
    u32 state = func_037c43d4(0x1000000);
    if (F16(heap, 8) == 0) func_02f98fa4(0);
    func_037c0b18(a, heap, b);
    func_037c4364(state);
}
#endif

#if ARM7I_FUNCTION == 0x02f98eb8
int ARM7i_02F98EB8(int bit) {
    return (F16(SHARED_PTR + 0x500, 0x32) >> bit) & 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9a24c
extern void func_037c072c(u32 a, u32 b);
void ARM7i_02F9A24C(void) {
    u8* s = SHARED_PTR + 4 + 0x400;
    F16(s, 0xa) += F16(s, 0xc);
    if (F16(s, 0xa) >= F16(FPTR(s, 0x18), 0x4a)) {
        if (F16(s, 6) < 0x10) F16(s, 0) = 0x11;
        else F16(s, 0) = 0x15;
    }
    func_037c072c(2, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f9aff4
extern int func_02f95d24(void* p);
int ARM7i_02F9AFF4(u8* req, u16* out) {
    int result = 1;
    out[1] = 1;
    if (F16(SHARED_PTR + 0x300, 0x4c) == 0x10) result = func_02f95d24(req + 0x10);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b08c
extern int func_02f95df0(u16 v);
int ARM7i_02F9B08C(u8* req, u16* out) {
    u16 v;
    out[1] = 1;
    v = F16(SHARED_PTR + 0x300, 0x4c);
    if (v > 0x20) return 1;
    if (v == 0x20 && F16(SHARED_PTR + 0x300, 0x56) != 0) return 1;
    return func_02f95df0(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b0dc
extern int func_02f95e6c(u16 v);
int ARM7i_02F9B0DC(u8* req, u16* out) {
    out[1] = 1;
    return func_02f95e6c(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b124
extern int func_02f95f78(void* p);
int ARM7i_02F9B124(u8* req, u16* out) {
    out[1] = 1;
    return func_02f95f78(req + 0x10);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b210
extern int func_02f96248(u16 a, u16 b);
extern void func_02f974e0(u32 reg, u32 value);
int ARM7i_02F9B210(u8* req, u16* out) {
    int r;
    out[1] = 1;
    if (F16(req, 0x14) > 0x3f) return 5;
    r = func_02f96248(F16(req, 0x10), F16(req, 0x12));
    if (r == 0) func_02f974e0(0x2e, F16(req, 0x14));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b4bc
extern int func_02f96450(u16 v);
int ARM7i_02F9B4BC(u8* req, u16* out) {
    int result = 1;
    out[1] = 1;
    if (F16(SHARED_PTR + 0x300, 0x4c) >= 0x10) result = func_02f96450(F16(req, 0x10));
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b570
extern int func_02f96660(u16 v);
int ARM7i_02F9B570(u8* req, u16* out) {
    out[1] = 1;
    if (F16(SHARED_PTR + 0x300, 0x2e) != 1) return 0xb;
    return func_02f96660(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b910
int ARM7i_02F9B910(void* req, u16* out) {
    out[1] = 2;
    out[3] = F16(SHARED_PTR + 0x300, 0xc2);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9cc5c
extern void func_02f989e0(void* e);
extern void func_037c0b18(void* a, void* heap, void* b);
extern void func_02f9cd40(u32 a);
int ARM7i_02F9CC5C(u8* req, u16* out) {
    out[1] = 1;
    F16(req, 0xc) = 0xffff;
    F16(req, 0x12) = 0;
    F16(req, 0x22) = F16(req, 0x16);
    func_02f989e0(req + 0x10);
    func_037c0b18(SHARED_PTR + 0x200, SHARED_PTR + 0x194, req);
    func_02f9cd40(0);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa33a4
extern int func_037c7ca0(void* a, void* b);
extern void func_02fa3378(u8* n);
int ARM7i_02FA33A4(u8* owner, void* key) {
    u8* n = FPTR(owner, 0x44);
    u8* prev = 0;
    while (n) {
        if (func_037c7ca0(FP(n, 0), key) == 0) {
            if (prev) FPTR(prev, 0xc) = FPTR(n, 0xc);
            else FPTR(owner, 0x44) = FPTR(n, 0xc);
            func_02fa3378(n);
            return 0;
        }
        prev = n;
        n = FPTR(n, 0xc);
    }
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fad860
extern u8 data_0304409c[];
extern void func_02fb0fd4(void* p, u32 size);
void ARM7i_02FAD860(u32 a, u32 b) {
    u8* ctx = data_0304409c;
    u8* p = FPTR(ctx, 0x14);
    F32(ctx, 0x40) = a;
    F32(ctx, 0x44) = b;
    F32(ctx, 4) = 1;
    func_02fb0fd4(p + 0x5c, 0x800);
}
#endif

#if ARM7I_FUNCTION == 0x02fade44
struct Pair02FADE44 { u32 a; u32 b; };
extern struct Pair02FADE44 data_03043da0[];
extern int func_02fad9d0(void* a, u32* x, u32* y);
extern void func_037c513c(u32 n);
int ARM7i_02FADE44(void* a) {
    int i;
    struct Pair02FADE44* t = data_03043da0;
    for (i = 0; i < 15; i++) {
        if (func_02fad9d0(a, &t[i].a, &t[i].b)) return -1;
    }
    func_037c513c(0x14);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf048
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u32* func_0304177c(void* buf);
extern int func_02fae138(void* a, void* buf, u32 flags, u32 d);
int ARM7i_02FAF048(void* a, u32 b, u32 c) {
    u32 size = 8;
    void* buf = func_03041430(size);
    u32* p;
    if (buf == 0) return 2;
    func_03041614(buf, size);
    p = func_0304177c(buf);
    p[0] = b;
    p[1] = c;
    return func_02fae138(a, buf, size + 0x2000, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb17b8
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_02fb16b0(u8* p);
int ARM7i_02FB17B8(u8* p) {
    u32 count;
    u32 i = 0;
    int off = 0;
    int n;
    func_037c7668(p, &count, 4);
    off += 4;
    for (; i < count; i++) {
        n = func_02fb16b0(p + off);
        if (n == -1) return -1;
        off += n;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fba2a4
extern int func_02fb96c4(u32* b);
extern u32 func_02fba890(u32 a, u32 b);
extern int func_02fbb76c(u8* a, u32 v);
int ARM7i_02FBA2A4(u8* a, u32* b) {
    u32 v;
    if (F32(a, 0x28) != 8 && func_02fb96c4(b) != 0) v = 0;
    else v = func_02fba890(b[0], b[1]);
    return func_02fbb76c(a, v);
}
#endif

#if ARM7I_FUNCTION == 0x02fbac48
void ARM7i_02FBAC48(u8* dst, u8* src) {
    while (src[0] != 0 || src[1] != 0) {
        if (src[1] == 0) *dst++ = src[0];
        else *dst++ = '_';
        src += 2;
    }
    *dst = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc1d0
extern u16* func_02fbc188(void* a, u32 b, int write);
int ARM7i_02FBC1D0(void* a, u32 index, u16* value, int write) {
    u16* t = func_02fbc188(a, index, write);
    u8 i;
    if (t == 0) return 0;
    i = index;
    if (write) t[i] = *value;
    else *value = t[i];
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbdf24
extern void func_02fbdf64(u8* p);
int ARM7i_02FBDF24(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    F32(p, 0x1c) = b;
    F32(p, 0x38) = e;
    F32(p, 0x34) = f;
    F32(p, 0x3c) = d;
    F32(p, 0x2c) = c;
    F32(p, 0x30) = c - 1;
    F32(p, 0x20) = a;
    func_02fbdf64(p);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc540c
extern void* data_02fdd298;
extern u32 data_02fdd29c;
extern u8 data_02fe1608[];
extern void func_02fc546c(void);
extern int func_02fc0948(u32 a, u32 b, void* c);

int ARM7i_02FC540C(u16* out) {
    int r;
    if (data_02fdd298 != (void*)func_02fc546c) FP(data_02fe1608, 4) = data_02fdd298;
    r = func_02fc0948(1, data_02fdd29c, (void*)func_02fc546c);
    if (r == 0) *out = 1;
    else *out = 0xff;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6f58
extern int func_02fc6fbc(int idx);
struct Ent6F58 { u8 a, b; u8 mode : 3; u8 rest : 5; u8 pad[0x51]; };
extern struct Ent6F58* func_02fc6b74(void);
int ARM7i_02FC6F58(int idx, u32 mask, int* err) {
    int ok = 0;
    u32 m;
    if (func_02fc6fbc(idx)) {
        *err = 9;
    } else {
        m = func_02fc6b74()[idx].mode;
        if (m == 0) m = 6;
        if ((mask & m) != mask) *err = 8;
        else ok = 1;
    }
    return ok;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8060
extern void* func_02fc7764(void* a, u32* out, u32 n, void* p);
extern void func_02fc6d10(u32 h, u32 b);
extern void* func_02fbfe74(void* r);
extern void func_02fc70a0(void* a, u32 h, u32 c, void* d);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC8060(u8* p) {
    u32 h;
    void* r = func_02fc7764(p + 0x20, &h, 2, p);
    if (r) {
        func_02fc6d10(h, 0);
        func_02fc70a0(func_02fbfe74(r), h, 0, p + 4);
        func_02fc6d98(h);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc8dd8
extern int func_02fc6fbc(u16 c);
extern int func_02fb4ca8(u16* path);
int ARM7i_02FC8DD8(u16 c) {
    u16 path[4];
    if (func_02fc6fbc(c)) return 1;
    path[0] = c;
    path[1] = ':';
    path[2] = '/';
    path[3] = 0;
    return func_02fb4ca8(path);
}
#endif

#if ARM7I_FUNCTION == 0x02fca158
extern void func_037c5794(void* m);
extern u8 data_02fe4ca0[];
extern u8 data_02fe4ccc[];

u8* ARM7i_02FCA158(u32 type) {
    u8* cmd = 0;
    if (cmd == 0) {
        func_037c5794(data_02fe4ccc);
        cmd = FPTR(data_02fe4ca0, 0x44);
        F32(cmd, 8) = 0;
    }
    F32(cmd, 0) = type;
    F32(cmd, 4) = 2;
    F32(cmd, 0xc) = 0;
    return cmd;
}
#endif

#if ARM7I_FUNCTION == 0x02fca5e8
extern u8* func_02fca158(u32 type);
extern void func_02fca4d4(void);
extern void func_02fca27c(u8* cmd);
extern void func_02fca1a4(u8* cmd);
int ARM7i_02FCA5E8(u32 a) {
    u8* cmd = func_02fca158(0xf);
    int ok;
    F32(cmd, 0x10) = a;
    func_02fca4d4();
    func_02fca27c(cmd);
    ok = 1;
    if (F32(cmd, 4) != 0) ok = 0;
    func_02fca1a4(cmd);
    return ok;
}
#endif

#if ARM7I_FUNCTION == 0x03040b7c
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
void ARM7i_03040B7C(u8* list, u8* node) {
    func_037c5794(list);
    FPTR(node, 0) = FPTR(list, 0x44);
    FPTR(node, 4) = list + 0x44;
    FPTR(FPTR(list, 0x44), 4) = node;
    FPTR(list, 0x44) = node;
    func_037c57e8(list);
}
#endif

#if ARM7I_FUNCTION == 0x02f986d8
extern void func_02f9d8b4(u16* p);
int ARM7i_02F986D8(u16* p) {
    int r = 0;
    if (p[0] == 2) {
        if ((((F32(p, 8) & 0x3fff) >> 1) | 0x8000) != REG16(0x04808094)) {
            p[0] = 1;
            r |= 1;
        }
    }
    if (p[0] == 1 && (*(u16*)FP(p, 8) & 1)) {
        func_02f9d8b4(p);
        r |= 2;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f989e0
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 state);
extern void func_02f98fa4(u32 a);
struct E89 { u8 pad[0x16]; u16 cnt; u16 a; u16 b; };
void ARM7i_02F989E0(u8* e) {
    u32 state; u16 idx; struct E89* t;
    idx = F16(e, 2);
    t = &((struct E89*)FPTR(SHARED_PTR, 0x31c))[idx];
    state = func_037c43d4(0x1000000);
    if (F16(SHARED_PTR + 0x300, 0x50) == 1 && t->cnt == 0) func_02f98fa4(idx);
    t->cnt++;
    func_037c4364(state);
    if (!(F16(SHARED_PTR + 0x500, 0x38) & (1 << idx))) t->a = t->b;
}
#endif

#if ARM7I_FUNCTION == 0x02f99388
extern void func_037c7448(u32 value, void* dst, u32 size);
void ARM7i_02F99388(void) {
    u8* s = SHARED_PTR;
    u8* tbl = FPTR(s, 0x31c);
    u16 n = F16(s + 0x300, 0x22);
    u16* q = (u16*)(s + 0x530);
    u32 i;
    for (i = 1; i < n; i++) func_037c7448(0, tbl + i * 0x1c, 0x1a);
    q[0] = 1;
    q[1] = 0;
    q[2] = 1;
    q[3] = 0xfffe;
    q[6] = 0;
    q[4] = 0;
    q[7] = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9c344
void ARM7i_02F9C344(void) {
    if (F16(SHARED_PTR + 0x300, 0x5c)) {
        REG16(0x04804000) = 0;
        REG16(0x04804004) = 0;
        REG16(0x048080a0) |= 0x8000;
    } else {
        REG16(0x048080ac) = 1;
        REG16(0x04808004) = 0;
        REG16(0x04808012) = 2;
        REG16(0x04808010) = 0xffff;
        REG16(0x04808194) = 0;
        REG16(0x04808040) = 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9d8fc
struct Flags8FC { u16 lo : 7; u16 bit7 : 1; u16 hi : 8; };
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 state);
extern void func_02f96fb8(u32 a);
void ARM7i_02F9D8FC(void) {
    u8* p = SHARED_PTR + 0x2c + 0x400;
    u32 state = func_037c43d4(0x1000000);
    if (!((struct Flags8FC*)(SHARED_PTR + 0x33a))->bit7) func_02f96fb8(0);
    REG16(0x048080b4) = 0xc0;
    F16(p, 0x50) = 0;
    F16(p, 0x64) = 0;
    func_037c4364(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fa1898
struct Timer1898 { u16 count; u8 pad[0x12]; void* item; };
extern void func_037c0a98(void* heap, void* item);
void ARM7i_02FA1898(void) {
    struct Timer1898* t = (struct Timer1898*)(SHARED_PTR + 0xe8 + 0x400);
    u32 i;
    for (i = 0; i < 3; i++) {
        if (t[i].count) {
            t[i].count--;
            if (t[i].count == 0) func_037c0a98(SHARED_PTR + 0x188, t[i].item);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb2910
extern u32* func_02fb28c0(int idx);
extern void func_02fbe33c(int idx);
extern void func_02fb6714(void* p);
extern void func_02fb94b8(void* p);
extern void func_02fb9458(void* p);
extern void func_02fbd5f8(void* p);
extern void func_02fbdf64(void* p);
int ARM7i_02FB2910(int idx) {
    u32* p = func_02fb28c0(idx);
    if (p == 0) return 0;
    if (p[0]) {
        func_02fbe33c(idx);
        func_02fb6714(p);
        func_02fb94b8(p);
        func_02fb9458(p);
        func_02fbd5f8(p);
        func_02fbdf64((u8*)p + 0x528);
    }
    p[0] = 0;
    p[1] = 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6540
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb53ec(void* p, u32 v, u32 n);
extern int func_02fbe500(void);
int ARM7i_02FB6540(void) {
    u8* e;
    int i;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    e = FPTR(data_02fdcd00, 0xf8);
    for (i = 0; i < func_02fbe500(); i++, e += 0x2c) {
        if (F32(e, 0x18) != 0) {
            func_02fb53ec(e, 0, 0x2c);
            func_02fbc828(FP(data_02fdcd00, 0x358));
            return i;
        }
    }
    func_02fbc828(FP(data_02fdcd00, 0x358));
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fba2ec
extern int func_02fb96c4(u32* b);
extern void func_02fbe3f0(int code);
extern u32 func_02fba890(u8* a, u32 b);
extern u32 func_02fb2980(u8* a, u32 b);
extern int func_02fbb85c(u8* a, u32 v);
int ARM7i_02FBA2EC(u8* a, u32* b) {
    u32 v;
    if (F32(a, 0x28) != 8 && func_02fb96c4(b) != 0) {
        func_02fbe3f0(7);
        return 0;
    }
    v = func_02fba890(a, b[1]);
    if (F32(a, 0x28) == 8 && v == 0) v = func_02fb2980(a, F32(a, 0x2c));
    return func_02fbb85c(a, v);
}
#endif

#if ARM7I_FUNCTION == 0x02fc37dc
extern u32 data_037fc4b4;
extern u32 data_037fc4bc;
extern u32 data_037fc4b8;
extern u8 data_02fdd324[];
extern void func_037c7498(u32 dst, u32 a, u32 b);
extern int func_037c5540(void* queue, void* msg, u32 flags);
void ARM7i_02FC37DC(void) {
    func_037c7498(0x04004830, data_037fc4b4, data_037fc4bc);
    data_037fc4b8--;
    *(u32*)0x0380ffc0 |= 0x100;
    func_037c5540(data_02fdd324, 0, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc3aac
extern int func_02fc4bc8(u32 a, u32 b);
extern void (*data_02fdd29c)(void);
int ARM7i_02FC3AAC(u32 a, int b) {
    if (b == 1 || (func_02fc4bc8(REG16(0x04004820), 0x10) == 0 && func_02fc4bc8(a, 0x10) == 1)) {
        if (data_02fdd29c) data_02fdd29c();
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3b20
extern void func_02fc2f28(u32 reg, u32 mask);
extern void func_02fc2edc(u32 reg, u32 v);
extern u8* data_02fcc1cc;
void ARM7i_02FC3B20(int set) {
    func_02fc2f28(0x040048e0, 0xfffe);
    func_02fc2edc(0x040048e0, 1);
    func_02fc2f28(0x04004808, 0xfffe);
    if (set) {
        REG16(0x04004824) = F16(data_02fcc1cc, 0x3c);
        REG16(0x04004828) = F16(data_02fcc1cc, 0x3e);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc4b50
extern void func_02fc2f8c(u32 reg, u32 bits);
extern void func_02fc2f28(u32 reg, u32 mask);
void ARM7i_02FC4B50(void) {
    func_02fc2f8c(0x0400481e, 0x807f);
    func_02fc2f8c(0x0400481c, 5);
    func_02fc2f8c(0x0400481e, 0x100);
    func_02fc2f8c(0x0400481e, 0x200);
    func_02fc2f28(0x04004808, 0xfffe);
    func_02fc2f28(0x04004822, 0x7f80);
    func_02fc2f28(0x04004820, 0xfffb);
}
#endif

#if ARM7I_FUNCTION == 0x02fc6370
extern void func_037da1c8(u32* st);
extern void func_037da88c(void);
extern void func_037c513c(u32 n);
int ARM7i_02FC6370(u16 n) {
    volatile u16 count = 0;
    u32 st;
    int r = 0;
    for (;;) {
        func_037da1c8(&st);
        if (st & 0x20) func_037da88c();
        if (!(st & 1)) { r = 1; break; }
        if (count++ == n) break;
        func_037c513c(1);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7fdc
extern void* func_02fc7764(void* a, u32* out, u32 n, void* p);
extern void func_02fc6d10(u32 h, u32 b);
extern void* func_02fbfb94(void* a, void* b);
extern void func_02fc70a0(void* a, u32 h, u32 c, void* d);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC7FDC(u8* p) {
    u32 h;
    void* a = func_02fc7764(p + 0x10, &h, 2, p);
    void* b = func_02fc7764(p + 0x23c, 0, 2, p);
    if (a && b) {
        func_02fc6d10(h, 0);
        func_02fc70a0(func_02fbfb94(a, b), h, 2, p + 4);
        func_02fc6d98(h);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8ae0c
extern u8 data_02fce79c[];
extern void func_037c7668(const void* src, void* dst, u32 size);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
extern u8* func_02f8a5d0(u8* buf, u16 id);
void ARM7i_02F8AE0C(u8* req) {
    u8 buf[0x200];
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* msg;
    u16 x;
    func_037c7668(FP(req, 4), w + 0xe8, 0x40);
    if (!((1 << F16(w + 0x100, 0x1a)) & F16(w + 0x100, 0xf4))) {
        msg = func_037dd618();
        msg[0] = 7;
        msg[1] = 6;
    } else {
        x = F16(func_02f8a5d0(buf, F16(w, 0xf8)), 4);
        if (x) {
            msg = func_037dd618();
            msg[0] = 7;
            msg[1] = 1;
            msg[2] = 0x212;
            msg[3] = x;
        } else {
            msg = func_037dd618();
            msg[0] = 7;
            msg[1] = 0;
        }
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f96e58
extern void func_02f97be0(u8* p, u8 v);
extern u8 func_02f97c0c(u8* p);
extern void func_037c7460(const void* src, void* dst, u32 n);
int ARM7i_02F96E58(u32 len, u8* src) {
    u8* s = SHARED_PTR + 0x344;
    u8* dst;
    u32 i;
    if (len > 0x80) return 4;
    if (len) {
        if (F16(s, 0xa2) & 1) {
            dst = FPTR(s, 0x9c);
            func_02f97be0(dst, 0xff);
            dst++;
            for (i = 0; i < len; i++) {
                func_02f97be0(dst, func_02f97c0c(src));
                dst++;
                src++;
            }
        } else {
            func_037c7460(src, FP(s, 0x9c), len + 1);
        }
    }
    F16(s, 0xa0) = len;
    F16(s, 0xa4) = 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f973bc
extern u8 func_02f97c0c(u8* p);
extern u16 data_02fcaa34[];
void ARM7i_02F973BC(u8* ie, u16* out) {
    u32 i;
    u32 n;
    u8 b;
    u32 k;
    u16 bit;
    out[0] = 0;
    out[1] = 0;
    n = func_02f97c0c(ie + 1);
    for (i = 0; i < n; i++) {
        b = func_02f97c0c(ie + 2 + i);
        k = (b & 0x7f) - 1;
        if (k < 0x78 && data_02fcaa34[k] != 0xff) {
            bit = 1 << data_02fcaa34[k];
            out[1] |= bit;
            if (b & 0x80) out[0] |= bit;
        } else {
            out[1] |= 0x8000;
            if (b & 0x80) out[0] |= 0x8000;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9879c
extern int func_02f9736c(u8* a, u16* b);
u32 ARM7i_02F9879C(u16* p) {
    u8* e;
    u32 i;
    u32 count;
    if (p[0] & 1) return 0;
    if (F16(SHARED_PTR + 0x500, 0x30) > 1) {
        count = 0;
        e = FPTR(SHARED_PTR, 0x31c) + 0x1c;
        for (i = 1; i < F16(SHARED_PTR + 0x300, 0x22); i++, e += 0x1c) {
            if (F16(e, 0)) {
                if (func_02f9736c(e + 4, p)) return i;
                if (++count >= F16(SHARED_PTR + 0x500, 0x30)) break;
            }
        }
    }
    return 0xff;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ebb0
extern int func_02f9e438(void* a, u16 len);
extern u8* func_037c0a00(void* heap, u32 size);
extern void func_02f97f2c(u32 code);
extern void func_02f9ed5c(u8* p, void* a);
extern void func_02f97be0(u8* p, u8 v);
u8* ARM7i_02F9EBB0(void* a, u16 len, int check) {
    u8* buf;
    if (check && !func_02f9e438(a, len)) return 0;
    buf = func_037c0a00(SHARED_PTR + 0x188, len + 0x3d);
    if (!buf) {
        func_02f97f2c(2);
        return buf;
    }
    F16(buf, 0xc) = 0xffff;
    func_02f9ed5c(buf + 0x10, a);
    if (len) {
        func_02f97be0(buf + 0x42, 0x10);
        func_02f97be0(buf + 0x43, len);
        len += 2;
    }
    F16(buf, 0x16) = len + 6;
    F16(buf, 0x22) = F16(buf, 0x16) + 0x1c;
    F16(buf, 0x24) = 0xb0;
    return buf + 0x10;
}
#endif

#if ARM7I_FUNCTION == 0x02fa4420
extern u8 data_02fcafb4[];
extern u8 data_02fcafb0[];
extern u8 data_02fcafac[];
extern u8 data_02fcafa8[];
extern u8 data_02fcafa4[];
extern int func_037c7798(const void* a, const void* b, u32 n);
int ARM7i_02FA4420(const u8* oui) {
    if (func_037c7798(oui, data_02fcafb4, 4) == 0) return 1;
    if (func_037c7798(oui, data_02fcafb0, 4) == 0) return 2;
    if (func_037c7798(oui, data_02fcafac, 4) == 0) return 8;
    if (func_037c7798(oui, data_02fcafa8, 4) == 0) return 0x10;
    if (func_037c7798(oui, data_02fcafa4, 4) == 0) return 4;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf8c4
extern u32 data_03043e90;
extern u8 data_0304639c[];
extern void func_02faf978(void);
extern void func_02fafb08(void);
extern void func_03040c10(void);
extern void func_03040d7c(void);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_02fb18a0(u8* info);
int ARM7i_02FAF8C4(const void* cfg) {
    u8 info[0x24];
    if (data_03043e90 == 0) return 0;
    func_037c75d4(data_0304639c, 0, 0xc);
    func_037c7668(cfg, data_0304639c, 0xc);
    func_037c75d4(info, 0, 0x24);
    FP(info, 8) = (void*)func_02faf978;
    FP(info, 0xc) = (void*)func_02fafb08;
    FP(info, 0x1c) = (void*)func_03040c10;
    FP(info, 0x20) = (void*)func_03040d7c;
    func_02fb18a0(info);
    data_03043e90 = 0;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb10c0
extern u8 data_03043f3c[];
extern u8 data_030463e0[];
extern u8 data_030463b8[];
extern u8 data_030463c8[];
extern u8 data_03046408[];
extern u8 data_03046460[];
extern u8 data_03046d04[];
extern void func_02fb11e4(void* arg);
extern void func_037c5518(void* q, void* buf, u32 n);
extern void func_037c5770(void* m);
extern void func_037c4d20(void* th, void (*fn)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* th);
void ARM7i_02FB10C0(u32 prio) {
    func_037c5518(data_030463e0, FP(data_03043f3c, 4), 0x10);
    F32(data_030463b8, 0xc) = 0;
    F32(data_030463b8, 8) = 0;
    func_037c5770(data_030463c8);
    F32(data_030463b8, 0x4c) = 0;
    F32(data_030463b8, 0x48) = 0;
    func_037c5770(data_03046408);
    data_030463b8[0] = 0;
    func_037c4d20(data_03046460, func_02fb11e4, 0, data_03046d04, 0x800, prio);
    func_037c5030(data_03046460);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1810
extern void* data_030440b0;
extern u32 data_03046d04;
extern int func_02fadb80(void* h);
extern void func_037c513c(u32 n);
extern int func_02fb17b8(u8* p);

int ARM7i_02FB1810(u8* p) {
    void* h = data_030440b0;
    int n = 0;
    int r;
    while (func_02fadb80(h) < 0) {
        if (data_03046d04 == 0) data_03046d04 = 1;
        if (++n > 50) { r = -1; goto done; }
        func_037c513c(100);
    }
    r = 0;
done:
    if (r != 0) return -1;
    return -(func_02fb17b8(p + 8) != 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb702c
extern u8* func_02fb288c(void* a);
extern int func_02fb6cc4(u8* p, int e);
extern int func_02fb6e84(u8* p);
typedef int (*Io702C)(void* a, u32 b, u32 c, u32 d, u32 e);
int ARM7i_02FB702C(void* a, u32 b, u32 c, u32 d, int e) {
    u8* p = func_02fb288c(a);
    if ((F32(p, 0x4b0) & 2) && e == 0) b += F32(p, 0x8c);
    for (;;) {
        if (!func_02fb6cc4(p, e)) return 0;
        if (((Io702C)FP(p, 0x4cc))(a, b, c, d, 0)) return 1;
        if (func_02fb6cc4(p, e)) return 0;
        if (func_02fb6e84(p) != 2) return 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbaaac
extern int func_02fb6ab8(u32 h);
extern u8* func_02fb28c0(u32 h);
extern void func_02fb6b28(u32 h);
extern void func_02fb95e0(void* p);
extern void func_02fb53ec(void* p, u32 v, u32 n);
void ARM7i_02FBAAAC(u8* p) {
    if (data_02fdcd00 == 0 || p == 0 || FP(p, 0x644) == 0) return;
    if (!func_02fb6ab8(F32(p, 0x228))) return;
    if (F32(p, 0x22c) != F32(func_02fb28c0(F32(p, 0x228)), 8)) {
        func_02fb6b28(F32(p, 0x228));
        return;
    }
    if (FP(p, 0x640)) func_02fb95e0(FP(p, 0x640));
    if (FP(p, 0x644)) func_02fb95e0(FP(p, 0x644));
    func_02fb6b28(F32(p, 0x228));
    func_02fb53ec(p, 0, 0x648);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc748
extern int func_02fb6bbc(u32 a);
extern int func_02fb97a8(void* b, u8* tmp);
extern int func_02fb986c(void* b, u8* tmp);
extern int func_02fb9910(void* b, u8* tmp);

int ARM7i_02FBC748(u8* a, void* b) {
    u8 tmp[0x48];
    if (func_02fb6bbc(F32(a, 0x34)) == 0) return -1;
    if (func_02fb97a8(b, tmp) == 0) return -1;
    if (func_02fb986c(b, tmp) == 0) return -1;
    if (func_02fb97a8(b, tmp) == 0) return -1;
    if (func_02fb9910(b, tmp) == 0) return -1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc336c
extern u32 data_037fc4bc;
extern u32 data_037fc4b8;
extern u16 data_02fcc1c6;
extern u8* data_02fcc1cc;
extern void func_037ddd18(u16 v);
void ARM7i_02FC336C(void) {
    int tries = 0;
    u32 i;
    for (i = 0; i < data_037fc4bc >> 6; i++) {
        while (REG32(0x04004400) & 0x1f) {
            if (tries++ > 0x10000) {
                F32(data_02fcc1cc, 0x34) |= 0x100;
                return;
            }
        }
        func_037ddd18(data_02fcc1c6);
    }
    data_037fc4b8--;
}
#endif

#if ARM7I_FUNCTION == 0x02fc79b4
extern void func_02fc6a40(u8* dst, u8* src, u32 n);
extern void* func_02fc7764(void* a, u32* out, u32 n, void* p);
extern u8* func_02fc6b74(void);
extern void func_02fc7868(int drive);
void ARM7i_02FC79B4(u8* p) {
    u32 idx;
    u8 path[0x20];
    int c;
    func_02fc6a40(path, p + 0x10, 0x10);
    if (!func_02fc7764(path, &idx, 0, p)) return;
    c = func_02fc6b74()[idx * 0x54];
    if (c >= 'A' && c <= 'Z') c -= 'A';
    else if (c >= 'a' && c <= 'z') c -= 'a';
    if (ARM7I_02FBEFC0(c) == 0) {
        F32(p, 4) = 1;
        return;
    }
    func_02fc7868(c);
    F32(p, 4) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa1f6c
extern u8 data_02fd40c8;
extern u8* data_02fcbba0;
extern u8 data_02fcbba4[];
extern u8 data_02fcbbcc[];
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_02fa2288(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_037c5540(void* queue, u32 msg, u32 flags);
int ARM7i_02FA1F6C(void) {
    u8* info[6];
    int r;
    if (data_02fd40c8 == 0) return 1;
    r = 0;
    func_037c75d4(data_02fcbba0 + 4, 0, 0x7c);
    func_02fa2288(info, 0, 0x18);
    info[0] = data_02fcbba4;
    info[4] = data_02fcbba4;
    func_037c7668(data_02fcbbcc, data_02fcbba0 + 0x20a0, 0x11);
    func_037c7668(data_02fcbba4, data_02fcbba0 + 0x20b1, 7);
    if (func_037c5540(data_02fcbba0 + 0x1234, 9, 0) == 0) r = 1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fae368
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042624(void* a, void* buf, u32 c, u32 d);
int ARM7i_02FAE368(void* a, u32 type, u32 b, u32 c, u32 d, u32 e, u32 n, const void* data) {
    void* buf;
    s8 size;
    u8* p;
    size = 0x14;
    if (type != 0 && type != 1) return 0xe;
    if (n) {
        if (n > 0x20) return 0xe;
        size += (n - 1) * 2;
    }
    buf = func_03041430(size);
    if (buf == 0) return 2;
    func_03041614(buf, size);
    p = func_0304177c(buf);
    p[0x10] = type;
    F32(p, 0) = b;
    F32(p, 4) = c;
    F32(p, 8) = d;
    F32(p, 0xc) = e;
    p[0x11] = n;
    if (n) func_037c7668(data, p + 0x12, n * 2);
    return func_03042624(a, buf, 7, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faed44
extern int func_02faee98(void* a, int x);
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern int func_03042624(void* a, void* buf, u32 c, u32 d);
int ARM7i_02FAED44(void* a, int x, int y, int z) {
    int ix = -1;
    int iy;
    int iz;
    void* buf;
    u8* p;
    if (x != -1) {
        ix = func_02faee98(a, x);
        if (ix == 0xe) return 0xe;
    }
    iy = -1;
    if (y != -1) {
        iy = func_02faee98(a, y);
        if (iy == 0xe) return 0xe;
    }
    iz = -1;
    if (z != -1) {
        iz = func_02faee98(a, z);
        if (iz == 0xe) return 0xe;
    }
    buf = func_03041430(3);
    if (buf == 0) return 2;
    func_03041614(buf, 3);
    p = func_0304177c(buf);
    func_037c75d4(p, 0, 3);
    p[0] = ix;
    p[1] = iy;
    p[2] = iz;
    return func_03042624(a, buf, 0xf000, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf2d0
extern u32 data_03045d2c;
extern int func_03042a1c(void* a, u32* v, u32 n);
extern int func_02faf868(void* a, u32* out, u32 n);
int ARM7i_02FAF2D0(void* a, u32* out, u32* res) {
    u32 v;
    if (data_03045d2c) return -1;
    v = 8;
    if (func_03042a1c(a, &v, 4)) return -1;
    if (func_02faf868(a, out + 1, 4)) return -1;
    if (out[1] == (u32)-1) {
        if (func_02faf868(a, out, 4)) return -1;
        if (func_02faf868(a, out + 1, 8)) return -1;
        *res = 1;
    } else {
        out[0] = 4;
        out[2] = 1;
        *res = 0;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf608
extern u8 data_03045d6c[];
extern u32 data_03045d2c;
extern u8 data_03045d70[];
extern u8 data_03045d74[];
extern u8 data_03045d78[];
extern u8 data_03045d7c[];
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042a1c(void* dev, void* buf, u32 len);
extern int func_02faf868(void* dev, u32* out, u32 n);
int ARM7i_02FAF608(void* dev, u32 a, u32 b, u32 c, u32 d, u32* out) {
    u32 cmd;
    int r = 0;
    func_037c75d4(data_03045d6c, 0, 0x14);
    if (data_03045d2c) return -1;
    cmd = 9;
    func_037c7668(&cmd, data_03045d6c, 4);
    func_037c7668(&a, data_03045d70, 4);
    func_037c7668(&b, data_03045d74, 4);
    func_037c7668(&c, data_03045d78, 4);
    func_037c7668(&d, data_03045d7c, 4);
    if (func_03042a1c(dev, data_03045d6c, 0x14)) return -1;
    if (func_02faf868(dev, out, 4)) r = -1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb30a0
extern u32 data_02fd410c;
extern void func_02fb51e4(int a, int b);
extern void func_02fb522c(u32 x, int b);
extern void func_02fb5200(int key, void* a, int flags);
void ARM7i_02FB30A0(u8* p) {
    int i;
    u8* n;
    int cnt;
    for (i = 0; i < (int)F32(p, 0x1c4); i++) {
        if (data_02fd410c) {
            func_02fb51e4(0xf0, 0);
            func_02fb522c(F32(p + i * 8, 0x34), 1);
        }
        cnt = 0;
        n = FPTR(p + i * 8, 0x38);
        while (n) {
            if (data_02fd410c) func_02fb5200(0xf1, n, 1);
            n = FPTR(n, 0x20c);
            cnt++;
        }
        if (data_02fd410c) {
            if (cnt == 0) func_02fb51e4(0xf2, 1);
            else if (cnt == 1) func_02fb51e4(0xf3, 1);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbc848
struct RtcDate48 { u32 year : 8; u32 month : 5; u32 : 3; u32 day : 6; u32 : 2; u32 week : 3; u32 : 5; };
struct RtcTime48 { u32 hour : 6; u32 : 2; u32 min : 7; u32 : 1; u32 sec : 7; u32 : 9; };
struct Rtc48 { struct RtcDate48 date; struct RtcTime48 time; };
extern void func_037dab68(void);
extern void func_037db4e4(struct Rtc48* t);
extern void func_037dabec(void);
extern int func_02fbc90c(u32 bcd);
u16* ARM7i_02FBC848(u16* out) {
    struct Rtc48 t;
    u16 hour, min, sec, year, mon, day;
    func_037dab68();
    func_037db4e4(&t);
    func_037dabec();
    hour = func_02fbc90c(t.time.hour);
    min = func_02fbc90c(t.time.min);
    sec = func_02fbc90c(t.time.sec) >> 1;
    year = func_02fbc90c(t.date.year) + 1940;
    mon = func_02fbc90c(t.date.month);
    day = func_02fbc90c(t.date.day);
    out[1] = (hour << 11) | (min << 5) | sec;
    out[0] = (year << 9) | (mon << 5) | day;
    return out;
}
#endif

#if ARM7I_FUNCTION == 0x02fbdf64
extern void func_02fb53ec(void* p, u32 v, u32 n);
void ARM7i_02FBDF64(u8* p) {
    int i;
    u8* e;
    F32(p, 0xc) = 0;
    F32(p, 8) = 0;
    F32(p, 4) = 0;
    F32(p, 0) = 0;
    func_02fb53ec(FP(p, 0x3c), 0, F32(p, 0x2c) * 4);
    func_02fb53ec(FP(p, 0x38), 0, F32(p, 0x2c) * 4);
    func_02fb53ec(FP(p, 0x34), 0, F32(p, 0x2c) * 4);
    e = FPTR(p, 0x1c);
    F32(p, 0x10) = 0;
    F32(p, 0x14) = 0;
    FPTR(p, 0x18) = e;
    if ((int)F32(p, 0x20) - 1 > 0)
    for (i = 0; i < (int)F32(p, 0x20) - 1; i++) {
        func_02fb53ec(e, 0, 0x214);
        FPTR(e, 0) = e + 0x214;
        e = e + 0x214;
    }
    func_02fb53ec(e, 0, 0x214);
    FPTR(e, 0) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc431c
extern u8* data_02fcc1cc;
extern void func_03043bb4(u32 reg, u16 v);
extern void func_02fc3bb8(u32 a);
extern void func_02fc2f5c(void* src, u32 reg);
u16 ARM7i_02FC431C(void) {
    func_03043bb4(0x04004804, 0);
    func_03043bb4(0x04004806, F16(data_02fcc1cc, 0x2c));
    func_02fc3bb8(9);
    if (F32(data_02fcc1cc, 0x34) == 0) {
        func_02fc2f5c(data_02fcc1cc + 0x10, 0x0400480c);
        func_02fc2f5c(data_02fcc1cc + 0x12, 0x0400480e);
        func_02fc2f5c(data_02fcc1cc + 0x14, 0x04004810);
        func_02fc2f5c(data_02fcc1cc + 0x16, 0x04004812);
        func_02fc2f5c(data_02fcc1cc + 0x18, 0x04004814);
        func_02fc2f5c(data_02fcc1cc + 0x1a, 0x04004816);
        func_02fc2f5c(data_02fcc1cc + 0x1c, 0x04004818);
        func_02fc2f5c(data_02fcc1cc + 0x1e, 0x0400481a);
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x03040abc
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_02fb0e08(void* ev, u32 a);
int ARM7i_03040ABC(u8* ctx, u8* item) {
    u8* q;
    int wake;
    int r;
    u32 fl;
    wake = 0;
    r = 0;
    if (F32(ctx + 0x1000, 0x13c) & 2) {
        r = 0x10;
    } else {
        q = ctx + F32(item, 0x1c) * 0x70;
        func_037c5794(ctx + 0xe10);
        FP(item, 0) = FP(q, 0xc);
        FP(item, 4) = q + 0xc;
        FP(FP(q, 0xc), 4) = item;
        FP(q, 0xc) = item;
        fl = F32(ctx + 0x1000, 0x13c);
        if ((fl & 1) && F32(ctx + 0x1000, 0x140) == F32(item, 0x1c)) {
            F32(ctx + 0x1000, 0x13c) = fl & ~1;
            F32(ctx + 0x1000, 0x140) = 9;
            wake = 1;
        }
        func_037c57e8(ctx + 0xe10);
        if (wake && !(F32(ctx + 0x1000, 0x13c) & 2)) func_02fb0e08(ctx + 0xe40, 0);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f99cf0
extern u8* func_02f9e468(u8* p, u16 len);
extern void func_02f98984(void* heap, void* p);
extern void func_02f9cd40(u32 a);
extern void func_02f9dc4c(u8* p);
extern void func_02f9de60(u8* buf);
int ARM7i_02F99CF0(u8* req, u16* out) {
    u8* s;
    u16 st;
    u8* buf;
    s = SHARED_PTR + 4 + 0x400;
    out[1] = 1;
    st = F16(SHARED_PTR + 0x300, 0x2e);
    if (st == 0) return 0xb;
    if (st != 1 && (F16(req, 0x10) & 1)) return 5;
    if (F16(SHARED_PTR + 0x300, 0x4c) != 0x40) return 1;
    buf = func_02f9e468(req + 0x10, F16(req, 0x16));
    if (buf == 0) return 8;
    FP(s, 0x18) = req;
    FP(s, 0x1c) = out;
    FP(s, 4) = buf;
    F16(s, 0) = 0x71;
    if (F16(req, 0x10) & 1) {
        F16(buf, 4) = F32(SHARED_PTR, 0x3ec);
        func_02f98984(SHARED_PTR + 0x188, buf - 0x10);
        if (!(F16(SHARED_PTR + 0x500, 0x32) & ~F16(SHARED_PTR + 0x500, 0x36))) func_02f9cd40(2);
    } else {
        func_02f9dc4c(req + 0x10);
        func_02f9de60(buf);
    }
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fa67f4
extern u8 data_02fcbd20[];
extern void func_037c3dac(u8* mac, u32 n);
extern void func_02fa2230(void* dst, const void* src, u32 n);
extern int func_02fa6768(u8* a, u32 type, void* c, u32 d, u32 e, u8* mac, u32 maclen, u8* key, u32 keylen);
int ARM7i_02FA67F4(u8* a, u8* b) {
    u8 mac[6];
    u8 key[0x20];
    u32 keylen = 6;
    u32 type;
    func_037c3dac(mac, keylen);
    if (F32(b, 0xd0) != 1) return -1;
    if (F32(b, 0x48) == 0) return -1;
    switch (F32(a, 0xc4)) {
    case 0x10:
        keylen = 0x10;
        func_02fa2230(key, b + 0x28, keylen);
        type = 3;
        break;
    case 8:
        func_02fa2230(key, b + 0x28, 0x18);
        func_02fa2230(key + 0x18, b + 0x38, 8);
        keylen = 0x20;
        type = 2;
        break;
    default:
        return -1;
    }
    return func_02fa6768(a, type, data_02fcbd20, 0, 1, mac, 6, key, keylen);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6610
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fbe500(void);
extern int func_02fb4b70(u8* e);
extern void func_02fb95e0(void* p);
int ARM7i_02FB6610(u32 owner, int mode) {
    u8* e;
    void* p;
    int i;
    int count;
    count = 0;
    for (i = 0; i < func_02fbe500(); i++) {
        func_02fbc81c(FP(data_02fdcd00, 0x358));
        e = FPTR(data_02fdcd00, 0xf8) + i * 0x2c;
        if (e != 0 && F32(e, 0x18) == 0 && FP(e, 0) != 0 && *(u32*)FP(e, 0) == owner) {
            func_02fbc828(FP(data_02fdcd00, 0x358));
            if (mode == 1 && !func_02fb4b70(e)) return -1;
            if (mode == 2 && F32(e, 0x14) != 0) count++;
            if (mode == 3) {
                func_02fbc81c(FP(data_02fdcd00, 0x358));
                p = FP(e, 0);
                FP(e, 0) = 0;
                func_02fbc828(FP(data_02fdcd00, 0x358));
                if (p) func_02fb95e0(p);
            }
        } else {
            func_02fbc828(FP(data_02fdcd00, 0x358));
        }
    }
    return count;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8f00
extern void func_02fbe3f0(int code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fbc848(u16* dt);
extern u8* func_030435f0(void* a, u32 b);
extern void func_02fb9078(u8* dst, void* src);
extern int func_02fbd68c(u8* b);
extern void func_02fbd30c(u8* b);
extern void func_02fbd368(u8* b);
int ARM7i_02FB8F00(u8* f, int setAttr, int setTime) {
    int idx = F32(f, 0x10);
    u16 dt[2];
    u8* b;
    if (idx >= 16 || idx < 0) {
        func_02fbe3f0(0x67);
        goto fail;
    }
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    if (setAttr) FPTR(f, 4)[0xb] |= 0x20;
    if (setTime) {
        func_02fbc848(dt);
        F16(FP(f, 4), 0x16) = dt[1];
        F16(FP(f, 4), 0x18) = dt[0];
    }
    func_02fbc828(FP(data_02fdcd00, 0x358));
    b = func_030435f0(FP(f, 0), F32(f, 0xc));
    FPTR(f, 0x1c) = b;
    if (b) {
        func_02fb9078(b + 0x1c + idx * 32, FP(f, 4));
        if (func_02fbd68c(b) == 0) {
            func_02fbd368(b);
            goto fail;
        }
        func_02fbd30c(b);
        return 1;
    }
fail:
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbae04
extern int func_030435c8(u8* s, int c);
extern void func_02fbac48(u8* dst, u8* src);
extern int func_02fb56b4(u8* s);
extern int func_02fb8000(u8 c);
int ARM7i_02FBAE04(u8* name) {
    u8 drv[8];
    u8 tmp[0x10];
    int n = 0;
    u8* s = name;
    u8* d = tmp;
    int len;
    while (s[0] != 0 || s[1] != 0) {
        if (func_030435c8(s, '.')) break;
        n++;
        d[0] = s[0];
        d[1] = s[1];
        d += 2;
        d[0] = 0;
        d[1] = 0;
        s += 2;
        if (n > 4) break;
    }
    if (n != 0 && n <= 4) {
        func_02fbac48(drv, tmp);
        if (func_02fb56b4(drv)) return 0;
    }
    if (name[1] == 0 && name[0] == ' ') return 0;
    name += 2;
    for (len = 1; name[0] != 0 || name[1] != 0; name += 2, len++) {
        if (name[1] == 0 && func_02fb8000(name[0])) return 0;
    }
    return len > 0xff ? 0 : 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd4ec
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern u8* func_02fbd734(u8* vol, u32 sector);
extern u8* func_02fbd7d0(u8* vol, void* list);
extern void func_02fbd6c4(u8* list, u8* b);
extern void func_02fb53ec(void* p, u32 v, u32 n);
u8* ARM7i_02FBD4EC(u8* vol, u32 sector) {
    u8* b;
    u8* list;
    if (vol == 0 || sector >= F32(vol, 0x68)) return 0;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    b = func_02fbd734(vol, sector);
    if (b) {
        F32(b, 0x10)++;
        func_02fbc828(FP(data_02fdcd00, 0x358));
    } else {
        b = func_02fbd7d0(vol, FP(vol, 0x568));
        func_02fbc828(FP(data_02fdcd00, 0x358));
        if (b) {
            list = FPTR(vol, 0x568);
            F32(b, 0x10) = 1;
            F32(b, 0xc) = 3;
            F32(b, 0x18) = sector;
            FPTR(b, 0x14) = vol;
            func_02fbc81c(FP(data_02fdcd00, 0x358));
            FP(b, 4) = 0;
            FP(b, 0) = FP(list, 8);
            if (FP(list, 8)) FP(FP(list, 8), 4) = b;
            FPTR(list, 8) = b;
            func_02fbd6c4(list, b);
            func_02fbc828(FP(data_02fdcd00, 0x358));
        }
    }
    if (b) func_02fb53ec(b + 0x1c, 0, 0x200);
    return b;
}
#endif

#if ARM7I_FUNCTION == 0x02f8f028
extern u8 data_02fce79c[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
int ARM7i_02F8F028(u16 mask, u32 slot, u16 flags, u16 b, u32 ptr, u16 len, u32 x, u32 y) {
    u8* ents;
    u16* q;
    u16 id;
    u16* e;
    u8* w;
    w = FPTR(data_02fce79c, 0x550);
    q = (u16*)(w + 0x30c + 0x400) + slot * 2;
    ents = w + 0x2f8;
    if (len == 0) return 6;
    if (len + ((flags & 8) ? 2 : 0) > 0x204) return 6;
    func_037c5794(w + 0x31c + 0x400);
    id = F16(w + 0x600, 0xf8);
    if (F32(w, 0xc) == 0) {
        func_037c57e8(w + 0x31c + 0x400);
        return 0xf;
    }
    if (id == 0xffff) {
        func_037c57e8(w + 0x31c + 0x400);
        return 0xa;
    }
    e = (u16*)(ents + id * 32);
    F16(w + 0x600, 0xf8) = e[0];
    if (F16(w + 0x600, 0xfa) == id) F16(w + 0x600, 0xfa) = 0xffff;
    e[1] = flags;
    e[2] = b;
    e[3] = b & mask;
    e[4] = 0;
    e[5] = 0;
    F32(e, 0x14) = ptr;
    e[7] = len;
    F32(e, 0x18) = x;
    F32(e, 0x1c) = y;
    e[0] = 0xffff;
    e[8] = 0xffff;
    e[9] = F16(w + 0x700, 0xca);
    if (q[1] == 0xffff) q[0] = id;
    else F16(ents, q[1] * 32) = id;
    q[1] = id;
    func_037c57e8(w + 0x31c + 0x400);
    return 2;
}
#endif

#if ARM7I_FUNCTION == 0x02f98844
struct Tbl844 { u8* ents; u16 pad; u16 count; };
extern int func_02f9736c(u8* a, u16* b);
extern void func_02f9940c(u32 idx, u16* p);
u32 ARM7i_02F98844(u16* p) {
    struct Tbl844* tbl = (struct Tbl844*)(SHARED_PTR + 0x31c);
    u8* e;
    u32 idx;
    u32 count;
    u32 free;
    u32 best;
    u32 n;
    u32 i;
    if (p[0] & 1) return 0;
    idx = 1;
    if (F16(SHARED_PTR + 0x500, 0x30) > 1) {
        free = 0;
        count = 0;
        e = tbl->ents + 0x1c;
        for (; idx < tbl->count; idx++, e += 0x1c) {
            if (F16(e, 0)) {
                if (func_02f9736c(e + 4, p)) return idx;
                if (++count >= F16(SHARED_PTR + 0x500, 0x30)) break;
            } else if (free == 0) {
                free = idx;
            }
        }
        if (free) idx = free;
    }
    if (idx >= F16(SHARED_PTR + 0x300, 0x22)) {
        e = tbl->ents;
        n = tbl->count;
        best = 0x10000;
        i = 1;
        idx = 0;
        for (; i < n; i++) {
            if (F16(e + i * 0x1c, 0) < 0x30 && F16(e + i * 0x1c, 0x16) == 0 && best > F16(e + i * 0x1c, 0x18)) {
                best = F16(e + i * 0x1c, 0x18);
                idx = i;
            }
        }
        if (idx == 0) return 0xff;
    }
    func_02f9940c(idx, p);
    return idx;
}
#endif

#if ARM7I_FUNCTION == 0x02fae18c
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_02faf10c(u8* a, u8 b);
extern int func_03042624(void* a, void* buf, u32 c, u32 d);
int ARM7i_02FAE18C(u8* a, u8 b, u8 c, u8 d, u32 e, u8 f, u32 g, u8 h, u32 len, const void* src, const void* mac, u16 x, u32 y) {
    void* buf;
    u8* p;
    if (e == 1 && g != 1) return 0xe;
    if (e != 1 && g == 1) return 0xe;
    buf = func_03041430(0x34);
    if (buf == 0) return 2;
    func_03041614(buf, 0x34);
    p = func_0304177c(buf);
    func_037c75d4(p, 0, 0x34);
    func_037c7668(src, p + 8, len);
    p[7] = len;
    p[0] = b;
    p[1] = c;
    p[2] = d;
    p[3] = e;
    p[4] = f;
    p[5] = g;
    p[6] = h;
    F16(p, 0x28) = x;
    F32(p, 0x30) = y;
    if (mac) func_037c7668(mac, p + 0x2a, 6);
    if (func_02faf10c(a, a[0x28])) return -1;
    return func_03042624(a, buf, 1, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb07c0
extern void func_02fb1e8c(u32 a, void* d);
extern void func_037c5770(void* m);
extern int func_02fb1a10(void* dev, u32 a, void* out, u32 n);
extern void func_03040b7c(u8* d, u8* e);
extern int func_02fb0908(u8* d);
int ARM7i_02FB07C0(u8* d) {
    u32 info1[4];
    u32 info2[4];
    int err;
    int i;
    u8* e;
    u32 n;
    func_02fb1e8c(F32(d, 0x2c), d);
    FPTR(d, 0x44) = d + 0x44;
    FPTR(d, 0x48) = d + 0x44;
    func_037c5770(d);
    err = func_02fb1a10(FP(d, 0x2c), 2, info1, 0x10);
    if (err == 0) {
        for (i = 0; i < 8; i++) {
            e = d + 0x4c + i * 0x54;
            FPTR(e, 8) = d;
            FPTR(e, 0x10) = d + 0x80 + i * 0x54;
            FPTR(e, 0xc) = d + 0x80 + i * 0x54;
            F32(e, 0x14) = 0x20;
            F32(e, 0x1c) = 0;
            func_03040b7c(d, e);
        }
        F32(d, 0x38) = info1[0];
        err = func_02fb1a10(FP(d, 0x2c), 1, info2, 0x10);
        if (err == 0) {
            n = info2[1];
            F32(d, 0x30) = n;
            F32(d, 0x34) = n - 1;
            F32(d, 0x3c) = 0;
            func_02fb1a10(FP(d, 0x2c), 3, d + 0x3c, 4);
            F32(d, 0x2f4) = 1;
            func_02fb1a10(FP(d, 0x2c), 4, d + 0x2f4, 4);
            F32(d, 0x2f8) = 0;
            func_02fb1a10(FP(d, 0x2c), 5, d + 0x2f8, 4);
            err = func_02fb0908(d);
        }
    }
    if (err) func_02fb1e8c(F32(d, 0x2c), 0);
    return err;
}
#endif

#if ARM7I_FUNCTION == 0x02fbf3f8
extern void func_02fbe3f0(int code);
extern int func_02fbe40c(void);
extern int func_02fb6ab8(u32 h);
extern u8* func_02fb28c0(u32 h);
extern void func_02fb6b28(u32 h);
extern u8* func_02fbf5f0(void* a, void* b, u8* c, u8* d, u32 e, u32 f);
extern void func_02fbf51c(u8* p, u8* out, u32 arg);
extern void func_02fb954c(void* p);
int ARM7i_02FBF3F8(u8* p, u8* out, u32 arg) {
    u8* e;
    if (data_02fdcd00 == 0) return 0;
    if (p == 0 || FP(p, 0x644) == 0) {
        func_02fbe3f0(9);
        return 0;
    }
    if (!func_02fb6ab8(F32(p, 0x228))) return 0;
    if (F32(p, 0x22c) != F32(func_02fb28c0(F32(p, 0x228)), 8)) {
        func_02fbe3f0(9);
        func_02fb6b28(F32(p, 0x228));
        return 0;
    }
    func_02fbe3f0(0);
    e = func_02fbf5f0(FP(p, 0x640), FP(p, 0x644), p + 0x230, p + 0x430, 1, 0);
    if (e) {
        FPTR(p, 0x640) = e;
        *out = FPTR(e, 4)[0xc];
        func_02fbf51c(p, out, arg);
        func_02fb954c(FP(FP(p, 0x640), 4));
        FP(FP(p, 0x640), 4) = 0;
        func_02fb6b28(F32(p, 0x228));
        return 1;
    }
    if (func_02fbe40c() == 6) func_02fbe3f0(0);
    func_02fb6b28(F32(p, 0x228));
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7b64
extern void func_02fc6a40(u8* dst, u8* src, u32 n);
extern void* func_02fc7764(void* a, u32* out, u32 n, void* p);
extern void func_02fc6d10(u32 h, u32 b);
extern u32 func_02fb6a34(void* r);
extern u8* func_02fb28c0(u32 h);
extern void func_02fc70a0(void* a, u32 h, u32 c, void* d);
extern u32 func_02fc68e0(void);
extern u32 func_02fc6a30(void);
extern u32 func_02fbfb40(u8* v);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC7B64(u8* req) {
    u32 h;
    u8 path[0x20];
    void* r;
    u8* v;
    long long csize;
    u16 bps;
    u32 n1;
    u32 n2;
    func_02fc6a40(path, req + 0x10, 0x10);
    r = func_02fc7764(path, &h, 0, req);
    if (r == 0) return;
    func_02fc6d10(h, 0);
    v = func_02fb28c0(func_02fb6a34(r));
    if (v == 0) {
        F32(req, 0x40) = 0;
        F32(req, 0x44) = 0;
        F32(req, 0x48) = 0;
        F32(req, 0x4c) = 0;
        F32(req, 0x20) = 0;
        F32(req, 0x24) = 0;
        F32(req, 0x28) = 0;
        F32(req, 0x2c) = 0;
        F32(req, 0x30) = 0;
        F32(req, 0x34) = 0;
        F32(req, 0x38) = 0;
        F32(req, 0x3c) = 0;
        F32(req, 0x50) = 0;
        func_02fc70a0(0, h, 3, req + 4);
    } else {
        bps = F16(v, 0x56);
        csize = bps * v[0x58];
        F32(req, 0x40) = bps;
        F32(req, 0x44) = v[0x58];
        n1 = F32(v, 0x38) - 1;
        F32(req, 0x48) = n1;
        n2 = F32(v, 0x84);
        F32(req, 0x4c) = n2;
        *(long long*)(req + 0x20) = n1 * csize;
        *(long long*)(req + 0x28) = n2 * csize;
        F32(req, 0x30) = 8;
        F32(req, 0x34) = func_02fc68e0();
        F32(req, 0x38) = 8;
        F32(req, 0x3c) = func_02fc6a30();
        F32(req, 0x50) = func_02fbfb40(v);
        F32(req, 4) = 0;
    }
    func_02fc6d98(h);
}
#endif

#if ARM7I_FUNCTION == 0x02f9556c
extern u8* func_02f954b0(u32 id, u32 len, void* ie);
void ARM7i_02F9556C(u16* basic, u16* all, void* ie, u32 len) {
    u32 id = 1;
    u8* p;
    u8 n;
    u8 i;
    int rate;
    int isBasic;
    u16 bit;
    *basic = *all = 0;
    for (;;) {
        p = func_02f954b0(id, len, ie);
        n = p[1];
        for (i = 0; i < n; i++) {
            rate = p[2 + i];
            isBasic = 0;
            bit = 0;
            if (rate & 0x80) {
                rate &= 0x7f;
                isBasic = 1;
            }
            switch (rate) {
            case 2: bit = 1; break;
            case 4: bit = 2; break;
            case 0xb: bit = 4; break;
            case 0xc: bit = 8; break;
            case 0x12: bit = 0x10; break;
            case 0x16: bit = 0x20; break;
            case 0x18: bit = 0x40; break;
            case 0x24: bit = 0x80; break;
            case 0x30: bit = 0x100; break;
            case 0x48: bit = 0x200; break;
            case 0x60: bit = 0x400; break;
            case 0x6c: bit = 0x800; break;
            }
            if (isBasic == 1) *basic |= bit;
            *all |= bit;
        }
        if (id != 1) break;
        id = 0x32;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fae964
struct Ent964 { u8 port; u8 pad[3]; void* buf; };
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void* func_03041430(u32 size);
extern void func_03041614(void* buf, u32 size);
extern u8* func_0304177c(void* buf);
extern void func_03041668(void* buf);
extern int func_03042624(void* a, void* buf, u32 c, u32 d);
extern u32 func_02fadce8(u32 a, u8 port);
extern int func_02fae914(u8* ctx, void* buf, u32 c);
int ARM7i_02FAE964(u8* ctx) {
    struct Ent964 ents[4];
    u8 i;
    void* cmd;
    u8 n;
    int err;
    u8* p;
    n = 0;
    err = 0;
    func_037c75d4(ents, 0, 0x20);
    func_037c5794(ctx + 0x2c);
    for (i = 0; i < 4; i++) {
        if (ctx[0x10] & (1 << i)) {
            n++;
            ents[n - 1].port = i;
        }
    }
    func_037c57e8(ctx + 0x2c);
    cmd = func_03041430(1);
    if (cmd == 0) {
        err = 2;
    } else {
        func_03041614(cmd, 1);
        p = func_0304177c(cmd);
        func_037c75d4(p, 0, 1);
        p[0] = ctx[0x10];
        for (i = 0; i < n; i++) {
            ents[i].buf = func_03041430(0);
            if (ents[i].buf == 0) {
                err = 2;
                break;
            }
        }
        if (err == 0) {
            err = func_03042624(ctx, cmd, 4, 0);
            if (err == 0) {
                cmd = 0;
                for (i = 0; i < n; i++) {
                    err = func_02fae914(ctx, ents[i].buf, func_02fadce8(F32(ctx, 0x14), ents[i].port));
                    if (err) break;
                    ents[i].buf = 0;
                }
            }
        }
    }
    if (cmd) func_03041668(cmd);
    for (i = 0; i < n; i++) {
        if (ents[i].buf) func_03041668(ents[i].buf);
    }
    return err;
}
#endif

#if ARM7I_FUNCTION == 0x02fbf6b4
extern void func_02fbe3f0(int code);
extern u8* func_02fb6440(void* h, u32 a);
extern void func_02fb6b28(u32 h);
extern int func_02fbe500(void);
extern int func_02fbf898(u8* fd, u32 a, u32 pos, u32 b, u32* out);
int ARM7i_02FBF6B4(void* h, u32 pos, u32 b) {
    int r = 0;
    u8* fd;
    u8* vol;
    int i;
    u8* e;
    int found;
    u32 out;
    func_02fbe3f0(0);
    fd = func_02fb6440(h, 0);
    if (fd == 0) {
        func_02fbe3f0(9);
        return r;
    }
    vol = *(u8**)FP(fd, 0);
    if (pos == 0) {
        F32(fd, 0x20) = -1;
        F32(fd, 0x24) = 0;
        F32(fd, 0x28) = 0;
        func_02fb6b28(F32(vol, 0x34));
        return 1;
    }
    if (pos & 3) {
        func_02fbe3f0(9);
    } else {
        found = 0;
        func_02fbe3f0(0);
        e = FPTR(data_02fdcd00, 0xf8);
        for (i = 0; i < func_02fbe500(); i++, e += 0x2c) {
            if (F32(e, 0x18) == 0 && FP(e, 0) != 0 && F32(e, 0x28) == pos) {
                found = 1;
                break;
            }
        }
        if (found == 1) func_02fbe3f0(9);
        if (found == 1) {
            func_02fbe3f0(9);
            func_02fb6b28(F32(vol, 0x34));
            return 0;
        }
        if (F16(fd, 4) & 3) {
            func_02fbe3f0(0xa);
            func_02fb6b28(F32(vol, 0x34));
            return 0;
        }
        if (func_02fbf898(fd, F32(fd, 8), pos, b, &out) == 1) {
            r = 1;
            F32(fd, 0x20) = out;
            F32(fd, 0x24) = b;
            F32(fd, 0x28) = pos;
        }
    }
    func_02fb6b28(F32(vol, 0x34));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc38bc
extern u16 data_037fc49c;
extern u16 data_037fc4a8;
extern u16 data_037fc4ac;
extern u16 data_037fc4a0;
extern u16 data_037fc4a4;
extern u8* data_02fcc1cc;
extern u32 data_02fdd2cc;
extern void func_02fc2f5c(void* dst, u32 reg);
extern void func_02fc2edc(u32 reg, u32 v);
extern void func_02fc2f8c(u32 reg, u32 bits);
extern void func_02fc2f28(u32 reg, u32 mask);
extern void func_02fc49bc(u32 a, u32 b, u32 c);
extern void func_02fc2258(void);
extern void func_02fc4940(void);
void ARM7i_02FC38BC(u32 flags) {
    u16 st;
    func_02fc2f5c(&data_037fc49c, 0x0400481c);
    func_02fc2f5c(&data_037fc4a8, 0x04004820);
    func_02fc2f5c(&data_037fc4ac, 0x0400481e);
    func_02fc2f5c(&data_037fc4a0, 0x04004822);
    data_037fc4a4 = data_037fc4ac & ~data_037fc4a0;
    st = data_037fc4a4;
    F32(data_02fcc1cc, 0x34) |= st & 0x3f;
    if (st & 0x8000) F32(data_02fcc1cc, 0x34) |= 0x4000;
    if (st & 0x40) F32(data_02fcc1cc, 0x34) |= 8;
    if (F32(data_02fcc1cc, 0x34)) func_02fc2edc(0x04004822, 0x807f);
    if (flags & 4) {
        func_02fc49bc(0xf9ff0008, 0, 0);
        func_02fc2edc(0x04004820, 4);
        func_02fc2f8c(0x0400481c, 4);
        func_02fc2f28(0x04004808, 0xfffe);
        func_02fc2258();
        func_02fc4940();
        if (data_02fdd2cc == 0) data_02fdd2cc = 1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc8394
struct H394 { u32 lo : 25; u32 slot : 4; u32 hi : 3; u32 file; };
extern struct H394* func_02fc6ff4(u32 a, u32 b, void* c);
extern u8* func_02fb6440(u32 h, u32 a);
extern void func_02fc6d10(u32 h, u32 b);
extern int func_02fb5b0c(u32 h, u8* buf, int n);
extern int func_02fbe40c(void);
extern void func_02fc70a0(u32 a, u32 h, u32 c, void* d);
extern void func_02fb6b28(u32 h);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC8394(u8* req) {
    struct H394* h;
    int ok;
    u8* fd;
    u32 vol;
    u8* buf;
    u32 done;
    int n;
    u32 lim;
    int r;
    h = func_02fc6ff4(F32(req, 0x10), 4, req + 4);
    if (h != 0) {
        ok = 0;
        fd = func_02fb6440(h->file, 0);
        if (fd != 0) {
            vol = F32(*(u8**)FP(fd, 0), 0x34);
            if (!(F32(fd, 8) & 3)) ok = 1;
            buf = FPTR(req, 0x14);
            done = 0;
            func_02fc6d10(h->slot, F32(req, 0x18));
            F32(req, 4) = 0;
            while (done < F32(req, 0x18)) {
                n = F32(req, 0x18) - done;
                if (!ok) {
                    lim = 0x3ff - (F32(fd, 8) & 0x1ff);
                    if (n > lim) n = lim;
                }
                r = func_02fb5b0c(h->file, buf + done, n);
                done += r;
                if (r != n) {
                    func_02fc70a0((n >= 0 && func_02fbe40c() == 0) ? 1 : 0, h->slot, 5, req + 4);
                    break;
                }
            }
            func_02fb6b28(vol);
            func_02fc6d98(h->slot);
            if (r == -1) F32(req, 0x18) = -1;
            else F32(req, 0x18) = done;
        } else {
            func_02fc70a0(fd != 0, h->slot, 5, req + 4);
            F32(req, 0x18) = -1;
        }
    } else {
        F32(req, 0x18) = -1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x03040108
typedef int (*Cb108)(u32 a, u32 b);
typedef void (*Notify108)(u32 a, void* b, u32 c);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_03042094(void* list, u8* pkt);
extern u8* func_02fb0054(void* list);
extern void func_0304003c(u8* ctx, u8* pkt, u32 flags);
int ARM7i_03040108(u8* ctx, u8* ch, u8* pkt) {
    u8* list;
    u8* p;
    u32 len;
    u32 align;
    int blocks;
    u32 flags;
    if (pkt && (int)(F32(ch, 0x68) + 1) >= (int)F32(ch, 0x64) && FP(ch, 0x5c)) {
        if (((Cb108)FP(ch, 0x5c))(F32(ch, 0x4c), F32(pkt, 0x1c)) == 1) return 1;
    }
    func_037c5794(ctx + 0xe28);
    if (pkt) {
        func_03042094(ch + 4, pkt);
        F32(ch, 0x68)++;
    }
    list = ch + 4;
    for (;;) {
        if (FPTR(ch, 4) == list && FPTR(ch, 8) == list) break;
        p = FPTR(ch, 8);
        len = F32(p, 0x18);
        align = F32(ctx, 0xdf4);
        flags = 0;
        blocks = (len + 6) / align;
        if ((len + 6) % align) blocks++;
        if ((int)F32(ch, 0x34) < blocks) {
            if (F32(p, 0x1c) == 0) break;
            F32(ch, 0x3c) = blocks - F32(ch, 0x34);
            ((Notify108)FP(ctx, 0xde4))(F32(ctx, 0xdec), ch + 0x14, 2);
            F32(ch, 0x3c) = 0;
            if ((int)F32(ch, 0x34) < blocks) break;
        }
        F32(ch, 0x34) -= blocks;
        if ((int)F32(ch, 0x34) < (int)F32(ch, 0x44)) flags |= 1;
        p = func_02fb0054(list);
        F32(ch, 0x68)--;
        func_037c57e8(ctx + 0xe28);
        func_0304003c(ctx, p, flags);
        func_037c5794(ctx + 0xe28);
    }
    func_037c57e8(ctx + 0xe28);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x030430cc
extern int func_030435c8(u8* s, int c);
extern void func_02fbac38(u8* p, int c);
extern int func_02fbabc8(u8* a, u8* b);
extern int func_02fbabec(u8* a, u8* b);
int ARM7i_030430CC(u8* pat, u8* name, int wild) {
    u8 star[4];
    int r = 0;
    if (wild && func_030435c8(pat, '*') && func_030435c8(pat + 2, '.') && func_030435c8(pat + 4, '*') && pat[6] == 0 && pat[7] == 0) {
        pat = star;
        func_02fbac38(star, '*');
        star[2] = 0;
        star[3] = 0;
    }
    if (wild && func_030435c8(pat, '*') && pat[2] == 0 && pat[3] == 0) return 1;
    while (pat[0] != 0 || pat[1] != 0) {
        if (func_030435c8(pat, '*') && wild) {
            if (pat[2] == 0 && pat[3] == 0) return 1;
            while (r == 0 && (name[0] != 0 || name[1] != 0)) {
                r += ARM7i_030430CC(pat + 2, name, 1);
                name += 2;
            }
            return r;
        }
        if (!func_02fbabc8(pat, name)) {
            if (!func_030435c8(pat, '?') || !wild) {
                if (!func_02fbabec(pat, name)) return 0;
            }
        }
        name += 2;
        pat += 2;
    }
    return (name[0] == 0 && name[1] == 0) ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbede4
typedef int (*Cb_EDE4)(u32 idx, u32 a, u32 b);
extern u32 data_02fcc148;
extern u8* data_02fdd218;
extern int data_02fdd21c;
extern u32 data_02fcc14c[];
extern int func_02fbe910(u32 idx, u32 a, u32 b);
extern void func_02fbc688(void);
extern u8* func_02fb288c(int idx);
extern void func_02fb5370(void* dst, const void* src);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fbc7dc(u8* p, int drive);
extern int func_02fbc748(u8* a, void* b);
int ARM7i_02FBEDE4(int idx, u8* src, const void* name) {
    u8* v;
    u8 drv[8];
    if (data_02fcc148) {
        func_02fbc688();
        data_02fcc148 = 0;
    }
    v = func_02fb288c(idx);
    if (v == 0) {
        v = data_02fdd218;
    } else if (FP(v, 0x4cc) != (void*)func_02fbe910 && FP(v, 0x4cc) != 0) {
        return 0;
    }
    if (++data_02fdd21c > *(int*)data_02fdcd00) return 0;
    F32(v, 0x34) = idx;
    FP(v, 0x4cc) = FP(src, 0x4cc);
    FP(v, 0x4d0) = FP(src, 0x4d0);
    func_02fb5370(v + 0x4d8, name);
    F32(v, 0x4a8) = F32(src, 0x4a8);
    F32(v, 0x4ac) = F32(src, 0x4ac);
    F32(v, 0x4b0) = F32(src, 0x4b0) | 0xc0;
    F32(v, 0x4b4) = F32(src, 0x4b4);
    F32(v, 0x4b8) = F32(src, 0x4b8);
    F32(v, 0x4c4) = F32(src, 0x4c4);
    F32(v, 0x4c8) = F32(src, 0x4c8);
    data_02fcc14c[idx] = 1;
    if (FP(v, 0x4cc)) {
        FPTR(data_02fdcd00 + F32(v, 0x34) * 4, 0x2e4) = v;
        if (((Cb_EDE4)FP(v, 0x4d0))(F32(v, 0x34), 1, 0)) FPTR(data_02fdcd00 + F32(v, 0x34) * 4, 0x2e4) = 0;
        F32(data_02fdcd00, 0x35c) = F32(v, 0x34);
    }
    if ((F32(v, 0x4b0) & 1) && (F32(v, 0x4b0) & 0x100)) {
        func_02fbc81c(FP(FP(data_02fdcd00 + F32(v, 0x34) * 4, 0x2e4), 0x4d4));
        func_02fbc7dc(drv, F32(v, 0x34));
        func_02fbc748(v, drv);
        func_02fbc828(FP(FP(data_02fdcd00 + F32(v, 0x34) * 4, 0x2e4), 0x4d4));
    }
    if (v == data_02fdd218) data_02fdd218 += 0x574;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb031c
struct Packet031C {
    void *next, *prev, *owner, *buffer;
    u16* data;
    u32 capacity, length, flags;
    int result;
    u16 type, reserved;
    void* callback;
};
extern struct Packet031C* func_02fb03ac(u8* context);
extern void func_037c75d4(void* dst, int value, u32 size);
extern int ARM7i_0304003C(u8* context, struct Packet031C* packet, u8 type);
extern void ARM7i_030428F4(u8* context, struct Packet031C* packet, void* head);
int ARM7I_02FB031C(u8* context)
{
    struct Packet031C* packet;
    int status;
    u16* data;
    packet = func_02fb03ac(context);
    if (!packet) {
        status = 2;
        goto done;
    }
    data = packet->data;
    func_037c75d4(data, 0, sizeof(*data));
    *data = 4;
    packet->owner = 0;
    packet->data = data;
    packet->length = sizeof(*data);
    packet->flags = 0;
    packet->type = 1;
    packet->callback = 0;
    status = ARM7i_0304003C(context, packet, 0);
done:
    if (packet)
        ARM7i_030428F4(context, packet, context + 0xdd4);
    return status;
}
#endif
#if ARM7I_FUNCTION == 0x02fb03d4
struct Cfg3D4 { u32 w[6]; };
extern u8* func_02fb03ac(u8* ctx);
extern void func_037c75d4(void* dst, u32 v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_0304003c(u8* ctx, u8* pkt, u32 port);
extern int func_02fafe2c(u8* ctx, u8** out);
extern void func_030428f4(u8* ctx, u8* pkt, void* pool);
int ARM7i_02FB03D4(u8* ctx, u16* req, u8* out) {
    u8* resp;
    u8* pkt;
    int port;
    int err;
    u8 n;
    u8* ch;
    int mtu;
    u8* h;
    resp = 0;
    port = 0;
    pkt = 0;
    if (req[0] == 1) {
        mtu = 0x100;
    } else {
        pkt = func_02fb03ac(ctx);
        if (pkt == 0) {
            err = 2;
            goto done;
        }
        h = FPTR(pkt, 0x10);
        func_037c75d4(h, 0, 8);
        F16(h, 0) = 2;
        F16(h, 2) = req[0];
        F16(h, 4) = req[1];
        if (FP(req, 4) != 0 && ((u8*)req)[8] <= 0x80) {
            func_037c7668(FP(req, 4), h + 8, ((u8*)req)[8]);
            h[6] = ((u8*)req)[8];
        }
        F32(pkt, 8) = 0;
        FPTR(pkt, 0x10) = h;
        F32(pkt, 0x18) = h[6] + 8;
        F32(pkt, 0x1c) = 0;
        F16(pkt, 0x24) = 1;
        F32(pkt, 0x28) = 0;
        err = func_0304003c(ctx, pkt, 0);
        if (err) goto done;
        err = func_02fafe2c(ctx, &resp);
        if (err) goto done;
        h = FPTR(resp, 0x10);
        if (F16(h, 0) != 3 || F32(resp, 0x18) < 10) {
            err = 0x13;
            goto done;
        }
        out[0x10] = h[4];
        if (h[4] != 0) {
            err = 0x13;
            goto done;
        }
        port = h[5];
        mtu = F16(h, 6);
        if (FP(out, 0) != 0 && (n = h[8]) != 0 && n <= 0x80) {
            if ((int)out[4] <= (int)n) n = out[4];
            func_037c7668(h + 10, FP(out, 0), n);
            out[5] = n;
        }
    }
    err = 0x13;
    if (port >= 9) goto done;
    if (mtu == 0) goto done;
    ch = ctx + port * 0x70;
    if (F16(ch, 0) != 0) goto done;
    F32(out, 8) = port;
    F32(out, 0xc) = mtu;
    F16(ch, 0) = req[0];
    F32(ch, 0x64) = F32(req, 0x24);
    F32(ch, 0x6c) = mtu;
    *(struct Cfg3D4*)(ch + 0x4c) = *(struct Cfg3D4*)(req + 6);
    FPTR(ch, 0xc) = ch + 0xc;
    FPTR(ch, 0x10) = ch + 0xc;
    FPTR(ch, 4) = ch + 4;
    FPTR(ch, 8) = ch + 4;
    F16(ch, 0x1c) = req[0];
    FPTR(ch, 0x48) = ch;
    F32(ch, 0x20) = port;
    F32(ch, 0x40) = F32(ctx, 0xdf4);
    F32(ch, 0x44) = mtu / (int)F32(ctx, 0xdf4);
    if (F32(ch, 0x44) == 0) F32(ch, 0x44) = 1;
    err = 0;
done:
    if (pkt) func_030428f4(ctx, pkt, ctx + 0xdd4);
    if (resp) {
        F32(resp, 0x10) = F32(resp, 0xc);
        func_030428f4(ctx, resp, ctx + 0xddc);
    }
    return err;
}
#endif
