#include "native_recovered_network.h"
/* ARM7i functions of build/agents/A7I_16.tsv, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

#if ARM7I_FUNCTION == 0x02f903f4
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
extern u16* ARM7i_Request242_02F8A6D8(void* buf, u16 id);
void ARM7i_02F903F4(u32* args) {
    u8 buf[0x200];
    u16 value = ARM7i_Request242_02F8A6D8(buf, args[1])[2];
    u16* msg;
    if (value != 0) {
        msg = func_037dd618();
        msg[0] = 0x24;
        msg[1] = 1;
        msg[2] = 0x242;
        msg[3] = value;
    } else {
        msg = func_037dd618();
        msg[0] = 0x24;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f956d8
extern int func_037c7798(void* a, void* b, u32 size);
u8* ARM7i_02F956D8(void* key, u8* p, u32 len) {
    u8* end = p + len;
    for (;;) {
        if (p + *(u16*)p > end) return 0;
        if (func_037c7798(p + 4, key, 6) == 0 || *(u16*)p == 0) break;
        p += *(u16*)p;
    }
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5344
extern int func_02fb9cf8(int key);
extern u8* func_02fb5318(int s, int c);
int ARM7i_Has65_02FB5344(int c)
{
    return func_02fb5318(func_02fb9cf8(0x65), c) != 0 ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7b6c
struct ARM7iTimer { u32 count; u32 state; u32 current; u32 next; u32 pending; };
void ARM7i_Tick_02FB7B6C(struct ARM7iTimer* t)
{
    u32 next;
    if (t->count == 0)
        return;
    t->count--;
    if (t->pending != 0 && t->state == 0) {
        next = t->next;
        t->next = t->pending;
        t->pending = 0;
        t->state = 15;
        t->current = next;
        return;
    }
    next = t->next;
    if (next != 0 && t->state == 0) {
        t->pending = 0;
        t->next = 0;
        t->state = 15;
        t->current = next;
        return;
    }
    if (t->state != 0)
        t->state--;
}
#endif

#if ARM7I_FUNCTION == 0x02fb802c
extern int ARM7i_AllSpaces(const u8* s, int n);
int ARM7i_IsDot_02FB802C(const u8* s)
{
    if (s[0] == '.') {
        if (s[1] == 0 || ARM7i_AllSpaces(s + 1, 10) != 0)
            return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9188
extern int ARM7i_Test_02FB9698(void* p);
extern void func_02fbe3f0(int code);
extern u32 func_02fba890(void* a, void* b);
extern int func_02fb29dc(void* a, u32 n);
int ARM7i_Resolve_02FB9188(void** p)
{
    u32 n;
    if (ARM7i_Test_02FB9698(p) == 0) {
        func_02fbe3f0(0x67);
        return 0;
    }
    if (p[5] == 0) {
        n = func_02fba890(p[0], p[1]);
        if (n < 2 || n > F32(p[0], 0x38)) {
            func_02fbe3f0(0x65);
            return 0;
        }
        return func_02fb29dc(p[0], n);
    }
    return (int)p[2];
}
#endif

#if ARM7I_FUNCTION == 0x02fb9cf8
extern u8 data_02fcb938[];
extern int ARM7i_Lookup_02FB9CD4(void* table, int key);
int ARM7i_LookupB938_02FB9CF8(int key)
{
    return ARM7i_Lookup_02FB9CD4(data_02fcb938, key);
}
#endif

#if ARM7I_FUNCTION == 0x02fbd2a0
extern int func_02fb702c(u32 a, u32 b, u8* c, int d, int e);
int ARM7i_Func_02FBD2A0(u8* p)
{
    return func_02fb702c(F32(FPTR(p, 0x14), 0x34), F32(p, 0x18), p + 0x1c, 1, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbf214
extern int ARM7i_02FB70E4(u32 a, u32 b, u8* c, u16 d, int e);
int ARM7i_Func_02FBF214(u8* p, int value)
{
    return ARM7i_02FB70E4(F32(FPTR(p, 0x14), 0x34), F32(p, 0x18), p + 0x1c, (u16)value, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc0d30
extern u32 data_037fb490[];
void ARM7i_Reset_02FC0D30(void)
{
    data_037fb490[1] = 0;
    data_037fb490[2] = -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3294
void func_02fc2edc(vu16* reg, u16 bits);
void func_02fc2258(void);
void ARM7i_Setup4900_02FC3294(void) {
    *(vu16*)0x04004900 = *(vu16*)0x04004900 & ~0x1800;
    func_02fc2edc((vu16*)0x04004822, 0x200);
    func_02fc2edc((vu16*)0x04004822, 0x100);
    func_02fc2258();
}
#endif

#if ARM7I_FUNCTION == 0x02fc4a98
u16 ARM7i_SwapBytes_02FC4A98(const u16* p) {
    u16 v = *p;
    return (u16)(((v & 0xff) << 8) | ((v & 0xff00) >> 8));
}
#endif

#if ARM7I_FUNCTION == 0x02fc546c
struct Hooks1608 { void (*f0)(void); void (*f4)(void); };
extern struct Hooks1608 data_02fe1608;
void func_02fc5498(void);
void ARM7i_Run_02FC546C(void) {
    func_02fc5498();
    if (data_02fe1608.f4) data_02fe1608.f4();
}
#endif

#if ARM7I_FUNCTION == 0x02fc9d80
extern u32 data_02fe4a14;
extern int func_02fca128(u32 flags);
int ARM7i_02FC9D80(void)
{
    data_02fe4a14 = 0;
    return func_02fca128(0x200020);
}
#endif

#if ARM7I_FUNCTION == 0x02fca4d4
extern int func_02fca364(u32 a, int b);
int ARM7i_02FCA4D4(u32 a)
{
    return func_02fca364(a, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fca4e4
extern int func_02fca364(u32 a, int b);
int ARM7i_02FCA4E4(int unused, u32 index)
{
    return func_02fca364(index << 5, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc510
extern int func_02fcc420(int a, int b, int c, int d);
int ARM7i_Veneer_02FCC510(int a, int b, int c, int d)
{
    return func_02fcc420(a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc708
void ARM7i_Write4_02FCC708(const u32* src)
{
    volatile u32* dst = (volatile u32*)0x04004420;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
#endif

#if ARM7I_FUNCTION == 0x02f8d854
extern u8 data_037e543c[];
extern int func_037c6c14(void* p);
int ARM7i_02F8D854(void)
{
    return func_037c6c14(data_037e543c);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b194
extern int ARM7i_02F96044(u16 id);
int ARM7i_02F9B194(u8* req, u16* reply)
{
    reply[1] = 1;
    return ARM7i_02F96044(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f8b638
void ARM7i_02F8B638(u32 v)
{
    v ^= *(vu16*)0x02ffff98 << 1;
    *(vu16*)0x02ffff98 = v ^ (v >> 16);
}
#endif

#if ARM7I_FUNCTION == 0x02f98ca4
extern u8* data_0380fff4;
void ARM7i_02F98CA4(int i, u16 v)
{
    F16((u8*)F32(data_0380fff4, 0x31c) + i * 28, 12) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02f98ef8
extern u8* data_0380fff4;
u16 ARM7i_02F98EF8(int i)
{
    return F16((u8*)F32(data_0380fff4, 0x31c) + i * 28, 14);
}
#endif

#if ARM7I_FUNCTION == 0x02f98d24
extern u8* data_0380fff4;
void ARM7i_02F98D24(int i)
{
    u8* e = (u8*)F32(data_0380fff4, 0x31c) + i * 28;
    F16(e, 24) = F16(e, 26);
}
#endif

#if ARM7I_FUNCTION == 0x02f9aee0
extern u8* data_0380fff4;
extern void func_037c7448(int value, void* dst, u32 size);
void ARM7i_02F9AEE0(void)
{
    func_037c7448(0, data_0380fff4 + 0x404, 32);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b9cc
extern u8* data_0380fff4;
int ARM7i_02F9B9CC(void* req, u16* reply)
{
    reply[1] = 2;
    reply[3] = F16(data_0380fff4 + 0x300, 0x32);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97078
extern u8* data_0380fff4;
extern void func_02f970a4(void);
extern void func_037c74b4(int value, void* dst, u32 size);
void ARM7i_02F97078(void)
{
    func_02f970a4();
    func_037c74b4(0, data_0380fff4 + 0x540, 0xb4);
}
#endif

#if ARM7I_FUNCTION == 0x02f97be0
void ARM7i_02F97BE0(u32 addr, u32 b)
{
    if (addr & 1) {
        u16* p = (u16*)(addr - 1);
        *p = (*p & 0xff) | (b << 8);
    } else {
        u16* p = (u16*)addr;
        *p = (*p & 0xff00) | (b & 0xff);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc9684
extern void func_037ddd70(u32 a, u32 b);
extern void func_037ddd54(u32 a, u32 b, u32 c);
void ARM7i_02FC9684(u32* p)
{
    func_037ddd70(p[4], p[5]);
    func_037ddd54(p[4], p[6], p[7]);
    p[1] = 0;
}
#endif


#if ARM7I_FUNCTION == 0x02fbaa3c
extern u32* func_02fbc188(void* a, u32 b, int c);
int ARM7i_02FBAA3C(void* a, u32 index, u32* value)
{
    u32* table = func_02fbc188(a, index, 1);
    if (table == 0)
        return 0;
    table[index & 0x7f] = *value;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fca4f8
extern u8 data_02fe5d04[];
extern u8 data_02fe7da8[];
extern void func_02fca3d0(void);
extern void func_037c4d20(void* a, void (*b)(void), int c, void* d, u32 e, u32 f);
void ARM7i_02FCA4F8(u32 prio)
{
    func_037c4d20(data_02fe5d04, func_02fca3d0, 0, data_02fe7da8, 0x2000, prio);
}
#endif

#if ARM7I_FUNCTION == 0x02f97dac
void ARM7i_02F97DAC(void)
{
    vu16* r = (vu16*)0x04808004;
    int n;
    r[0] = 0;
    for (n = 16; n != 0; n--) {
        u16 v = *(vu16*)0x04808214;
        if (v == 0 || v == 9)
            return;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9ba60
extern u8* data_0380fff4;
struct B3a { u16 lo:3; u16 bit3:1; u16 rest:12; };
int ARM7i_02F9BA60(void* req, u16* reply)
{
    reply[1] = 2;
    if (F16(data_0380fff4, 0x34c) < 16)
        return 1;
    reply[3] = ((struct B3a*)(data_0380fff4 + 0x33a))->bit3;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe514
extern u8* data_02fdcd00;
int ARM7i_02FBE514(int i)
{
    if (i < 0 || i > 25 || F32(data_02fdcd00 + i * 4, 0x2e4) == 0)
        return 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b13c
extern u8* data_0380fff4;
extern int func_02f95fd4(u16 id);
int ARM7i_02F9B13C(u8* req, u16* reply)
{
    int r = 1;
    reply[1] = 1;
    if (F16(data_0380fff4 + 0x300, 0x4c) <= 32)
        r = func_02f95fd4(F16(req, 0x10));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b9f4
extern u16 func_02f974bc(int reg);
int ARM7i_02F9B9F4(void* req, u16* reply)
{
    reply[1] = 4;
    reply[3] = func_02f974bc(0x13);
    reply[4] = func_02f974bc(0x35);
    reply[5] = func_02f974bc(0x2e);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd6fc
extern void func_037c5540(u32 a, u32 b, int c);
void ARM7i_02FCD6FC(u32 a, u32 b)
{
    if ((b & 0x2000000) >> 25)
        func_037c5540(a, ((u16)b << 16) | (u16)((b & 0x1e00000) >> 21), 1);
    else
        func_037c5540(a, b & ~0xff000000, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8bb30
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
void ARM7i_02F8BB30(u16 a, u16 b, int flag)
{
    u16* msg = func_037dd618();
    msg[0] = flag != 0 ? 38 : 10;
    msg[1] = 1;
    msg[4] = 4;
    msg[2] = a;
    msg[3] = b;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f97f2c
extern u8* data_0380fff4;
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 old);
extern void func_037c072c(int a, int b);
void ARM7i_02F97F2C(int bits)
{
    u32 old = func_037c43d4(0x1000000);
    F16(data_0380fff4, 0x3f4) |= (u16)bits;
    func_037c4364(old);
    func_037c072c(2, 21);
}
#endif

#if ARM7I_FUNCTION == 0x02fc10fc
extern void func_037c75d4(void* p, int v, u32 n);
void ARM7i_02FC10FC(u8* p)
{
    func_037c75d4(p, 0, 0x44);
    F32(p, 0x34) = 0;
    F16(p, 0x2e) = 0;
    F16(p, 0x30) = 0;
    F16(p, 0x32) = 0;
    F32(p, 0x38) = 0;
    F16(p, 0x3c) = 32;
    F16(p, 0x3e) = 0x40ea;
}
#endif

#if ARM7I_FUNCTION == 0x030417f8
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
struct QNode { struct QNode* next; };
struct Queue { struct QNode* head; struct QNode* tail; u8 mutex[1]; };
void ARM7i_030417F8(struct Queue* q, struct QNode* n)
{
    func_037c5794(q->mutex);
    if (q->head == 0) {
        n->next = 0;
        q->tail = n;
        q->head = n;
    } else {
        n->next = 0;
        q->tail->next = n;
        q->tail = n;
    }
    func_037c57e8(q->mutex);
}
#endif

#if ARM7I_FUNCTION == 0x02f9ccbc
extern void func_02f9d8fc(void);
extern void func_02f9d96c(void);
extern void func_02f9d9c0(void);
int ARM7i_02F9CCBC(u8* req, u16* reply)
{
    reply[1] = 1;
    if (F16(req, 0x10) & 1) func_02f9d8fc();
    if (F16(req, 0x10) & 2) func_02f9d96c();
    if (F16(req, 0x10) & 4) func_02f9d9c0();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbabec
extern void func_02fbab4c(u16* out, u32 v);
extern int func_02fbabc8(u16* a, u16* b);
int ARM7i_02FBABEC(u32 a, u32 b)
{
    u16 x, y;
    func_02fbab4c(&x, a);
    func_02fbab4c(&y, b);
    return func_02fbabc8(&x, &y) != 0 ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6540
extern u8 data_02fe1718;
int ARM7i_02FC6540(void)
{
    u8 i;
    u8 count = 1;
    u8 b = data_02fe1718;
    for (i = 0; i < 7; i++)
        count += (b >> i) & 1;
    return (b & 0x80) == ((count << 7) & 0x80);
}
#endif

#if ARM7I_FUNCTION == 0x02fbfb40
extern void func_02fbe3f0(int code);
int ARM7i_02FBFB40(u8* p)
{
    if (p != 0) {
        u32 n = F32(p, 0x28);
        if (n == 8) return 32;
        if (n == 4) return 16;
        if (n == 3) return 12;
        func_02fbe3f0(0x3c);
        return -1;
    }
    return -1;
}
#endif


#if ARM7I_FUNCTION == 0x02fbd434
extern u8* data_02fdcd00;
extern void func_02fbc81c(u32 m);
extern void func_02fbc828(u32 m);
extern int func_02fbd7d0(int a, void* b);
int ARM7i_02FBD434(void)
{
    int r;
    func_02fbc81c(F32(data_02fdcd00, 0x358));
    r = func_02fbd7d0(0, data_02fdcd00 + 0x2a8);
    if (r != 0)
        F32(data_02fdcd00, 0x2c0)++;
    func_02fbc828(F32(data_02fdcd00, 0x358));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ad68
extern u8* data_0380fff4;
extern u8* func_037c0a00(void* pool, int n);
extern void func_037c0ed8(void* pool, u8* buf);
extern void ARM7i_02F97F2C(int bits);
int ARM7i_02F9AD68(void)
{
    u8* buf = func_037c0a00(data_0380fff4 + 0x188, 16);
    if (buf == 0) {
        ARM7i_02F97F2C(1);
        return 0;
    }
    F16(buf, 12) = 0x8c;
    F16(buf, 14) = 0;
    func_037c0ed8(data_0380fff4 + 0x188, buf);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb15fc
extern u32 data_030440b0;
extern void func_02fadb94(u32 h, u32 dst, u32 n, u32 src);
void ARM7i_02FB15FC(u32 src, u32 dst, u32 n)
{
    u32 off = 0;
    while (n != 0) {
        u32 chunk = 0x200;
        if (n <= 0x200) chunk = n;
        func_02fadb94(data_030440b0, dst + off, chunk, src + off);
        n -= chunk;
        off += chunk;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fada54
extern int func_02fad93c(void* a, u32* b, u32 c);
int ARM7i_02FADA54(void* a, u32 b, u32 c, u32 n)
{
    int r = 0;
    u32 i;
    for (i = 0; i < n; i += 4) {
        r = func_02fad93c(a, &b, c + i);
        if (r != 0)
            break;
        b += 4;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7ca0
extern void func_02fc6a40(u8* dst, const u8* src, u32 n);
extern int func_02fc7764(u8* key, int a, int b, u8* p);
extern int func_02fbc564(void);
void ARM7i_02FC7CA0(u8* p)
{
    u8 buf[32];
    func_02fc6a40(buf, p + 16, 16);
    if (func_02fc7764(buf, 0, 0, p) != 0) {
        if (func_02fbc564() != 0)
            F32(p, 4) = 0;
        else
            F32(p, 4) = 1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02face2c
extern int func_02fabcec(u8* p);
extern int ARM7i_02FAE330(u8* p);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACE2C(u8* p)
{
    int result;
    if (F32(p, 0x34) == 0) {
        result = -1;
    } else {
        func_037c5794(p + 0x44);
        func_02fabcec(p);
        result = ARM7i_02FAE330(FPTR(p, 0));
        F32(p, 0x38) = 0;
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif


#if ARM7I_FUNCTION == 0x03040bb8
struct Link { struct Link* next; struct Link* prev; };
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void* ARM7i_03040BB8(u8* q)
{
    struct Link* node;
    struct Link* result;
    func_037c5794(q);
    node = ((struct Link*)(q + 0x44))->prev;
    result = 0;
    if (node != (struct Link*)(q + 0x44)) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = node;
        node->next = node;
        result = node;
    }
    result = result == 0 ? 0 : result;
    func_037c57e8(q);
    return result;
}
#endif



#if ARM7I_FUNCTION == 0x02fae684
extern u8* func_03041430(int n);
extern void func_03041614(u8* p, int n);
extern u8* func_0304177c(u8* p);
extern void func_037c75d4(void* p, int v, u32 n);
extern int func_03042624(u32 a, u8* p, int cmd, int d);
int ARM7i_02FAE684(u32 a, u8 v)
{
    u8* p = func_03041430(1);
    u8* buf;
    if (p == 0)
        return 2;
    func_03041614(p, 1);
    buf = func_0304177c(p);
    func_037c75d4(buf, 0, 1);
    *buf = v;
    return func_03042624(a, p, 13, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fae7d0
extern u8* func_03041430(int n);
extern void func_03041614(u8* p, int n);
extern u8* func_0304177c(u8* p);
extern void func_037c75d4(void* p, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042624(u32 a, u8* p, int cmd, int d);
int ARM7i_02FAE7D0(u32 a, const void* src)
{
    u8* p = func_03041430(16);
    u8* buf;
    if (p == 0)
        return 2;
    func_03041614(p, 16);
    buf = func_0304177c(p);
    func_037c75d4(buf, 0, 16);
    func_037c7668(src, buf, 16);
    return func_03042624(a, p, 24, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4088
extern u8* data_02fcc1cc;
extern void func_03043bb4(void* reg, u16 v);
extern void func_02fc3bb8(int n);
extern void func_02fc49bc(u32 a, int b, int c);
u16 ARM7i_02FC4088(void)
{
    func_03043bb4((void*)0x04004804, 0);
    func_03043bb4((void*)0x04004806, F16(data_02fcc1cc, 0x2c));
    func_02fc3bb8(7);
    func_02fc49bc(0xf9ff0008, 0, 0);
    return F32(data_02fcc1cc, 0x34);
}
#endif


#if ARM7I_FUNCTION == 0x02fc69c4
struct Blk { u32 size:25; u32 x:4; u32 a:1; u32 b:1; u32 c:1; };
extern u8 data_02fe178c[];
extern u8 data_02fe172c[];
void ARM7i_02FC69C4(struct Blk* b)
{
    u8* h = data_02fe172c;
    if ((u8*)b < data_02fe178c)
        return;
    if ((u8*)b >= h + 0x32e0)
        return;
    F32(h, 0x32e4)--;
    b->a = 0;
    b->b = 0;
    b->c = 0;
    b->size = (b->size + 8) & 0x1ffffff;
}
#endif

#if ARM7I_FUNCTION == 0x02fca630
extern u8* func_02fca158(int n);
extern void func_037c7ba4(void* dst, const void* src, u32 n);
extern void func_02fca530(u8* dst, u32 a, int n);
extern int ARM7i_02FCA4D4(u8* p);
extern void func_02fca27c(u8* p);
extern void func_02fca1a4(u8* p);
u32 ARM7i_02FCA630(u32 a, const void* key)
{
    u8* p = func_02fca158(14);
    u32 r;
    F32(p, 16) = 0;
    func_037c7ba4(p + 20, key, 16);
    F8(p, 35) = 0;
    func_02fca530(p + 36, a, 0x116);
    ARM7i_02FCA4D4(p);
    func_02fca27c(p);
    r = F32(p, 16);
    func_02fca1a4(p);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0a6c
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern void func_037c5540(void* q, u32 msg, int block);
extern void func_037c55cc(void* q, u32* msg, int block);
struct Msg0A6C { u32 a; u32 b; u32 c; u32 pad[2]; u32 e; u32 code; u32 d; };
u32 ARM7i_02FC0A6C(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 reply;
    struct Msg0A6C m;
    if (b == 0)
        return 0x200;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.e = e;
    m.code = 70;
    reply = (u32)&m;
    func_037c5540(data_02fdd344, reply, 1);
    func_037c55cc(data_02fdd364, &reply, 1);
    return reply;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7af0
extern void func_02fc6a40(u8* dst, const u8* src, u32 n);
extern u8* func_02fc7764(u8* key, int a, int b, u8* p);
extern int func_02fb2a54(u8* a, u8* b, u32 c, u32 d, u32 e);
void ARM7i_02FC7AF0(u8* p)
{
    u8 buf[32];
    u8* k;
    func_02fc6a40(buf, p + 16, 16);
    k = func_02fc7764(buf, 0, 4, p);
    if (k != 0) {
        if (func_02fb2a54(k, p + 0x2c, F32(p, 0x20), F32(p, 0x24), F32(p, 0x28)) == 0)
            F32(p, 4) = 1;
        else
            F32(p, 4) = 0;
    }
}
#endif




#if ARM7I_FUNCTION == 0x02fa42c4
extern u8* func_02fa2124(int n);
extern void func_02fa2314(u8* p, u32 a, int n);
extern void func_02fa2230(u8* dst, const void* src, int n);
extern void func_02fa4260(void);
extern void func_02fa34c0(int a, void (*cb)(void), u8* p, int d);
u8* ARM7i_02FA42C4(u32 a, const void* mac, u32 unused, u32 d, u32 e, u32 f)
{
    u8* p = func_02fa2124(40);
    if (p == 0)
        return 0;
    func_02fa2314(p, a, 17);
    F32(p, 24) = d;
    F32(p, 28) = e;
    F32(p, 32) = f;
    func_02fa2230(p + 17, mac, 6);
    F32(p, 36) = 1;
    func_02fa34c0(1, func_02fa4260, p, 0);
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fc4940
extern void func_02fc2edc(vu16* reg, u16 bits);
extern int func_02fc4bc8(u16 v, u16 bits);
void ARM7i_02FC4940(void)
{
    func_02fc2edc((vu16*)0x04004822, 0x807f);
    func_02fc2edc((vu16*)0x04004820, 4);
    if (func_02fc4bc8(*(vu16*)0x04004822, 0x100) == 0)
        func_02fc2edc((vu16*)0x04004822, 0x100);
    if (func_02fc4bc8(*(vu16*)0x04004822, 0x200) == 0)
        func_02fc2edc((vu16*)0x04004822, 0x200);
}
#endif

#if ARM7I_FUNCTION == 0x02fc3a2c
extern int func_02fc4bc8(u16 v, u16 bits);
extern void (*data_02fdd298)(void);
extern u8 data_02fdd468[];
extern void ARM7i_02FC10FC(u8* p);
int ARM7i_02FC3A2C(u16 v, int force)
{
    if (force == 1 || (func_02fc4bc8(*(vu16*)0x04004820, 8) == 0 && func_02fc4bc8(v, 8) == 1)) {
        if (data_02fdd298)
            data_02fdd298();
        ARM7i_02FC10FC(data_02fdd468);
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03040294
extern void func_03040000(void);
extern int func_03040108(u8* ctx, u8* slot, u8* req);
int ARM7i_03040294(u8* ctx, u8* req)
{
    u8* slot = ctx + F32(req, 28) * 0x70;
    int err = 0;
    if (F32(ctx + 0x1000, 0x13c) & 2) {
        err = 16;
    } else {
        F32(req, 40) = (u32)func_03040000;
        F32(req, 44) = (u32)ctx;
        if (func_03040108(ctx, slot, req) == 1)
            err = 22;
    }
    if (err != 0) {
        F32(req, 32) = err;
        F32(req, 40) = 0;
        ((void (*)(u32, u8*))F32(slot, 80))(F32(slot, 76), req);
    }
    return err;
}
#endif

#if ARM7I_FUNCTION == 0x02f8cf08
extern u8 data_02fce79c[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 old);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
void ARM7i_02F8CF08(u32* p)
{
    u8* s = FPTR(data_02fce79c, 0x550);
    u32 addr = p[1];
    u16 len = p[2];
    u32 old = func_037c6ec0();
    u16* msg;
    F32(s, 0xb0) = addr;
    F16(s, 0xb8) = len;
    F32(s, 0xb4) = addr + len;
    F16(s, 0xae) = 0;
    F32(s, 0xa8) = 0;
    F16(s, 0xac) = 0;
    F32(s, 24) = 0;
    F16(s, 0) = 11;
    msg = func_037dd618();
    msg[0] = 17;
    msg[1] = 0;
    msg[2] = 14;
    func_037dd5cc(msg);
    F32(s, 16) = 1;
    func_037c6ed4(old);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1fb0
extern u8 data_030412a4[];
extern void func_02fb1ea0(void);
extern void func_02fb0714(u32 a, u8* b, void* c, void (*d)(void), u16* tbl, int n);
extern void func_037c75d4(void* p, int v, u32 n);
int ARM7i_02FB1FB0(u32 a, u8* b)
{
    u16 tbl[5];
    func_037c75d4(b, 0, 12);
    tbl[0] = 0x100;
    tbl[1] = 0x104;
    tbl[2] = 0x103;
    tbl[3] = 0x101;
    tbl[4] = 0x102;
    func_02fb0714(a, b, data_030412a4, func_02fb1ea0, tbl, 5);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ddd4
extern u8* data_0380fff4;
extern u8* func_037c0c10(u8* e);
extern void func_02f98a6c(u8* p);
extern void func_02f9cd08(u8* list, u8* e);
void ARM7i_02F9DDD4(int idx, int flag)
{
    u8* e = FPTR(data_0380fff4 + idx * 12, 0x194);
    u8* next;
    if (e == (u8*)-1)
        return;
    do {
        next = func_037c0c10(e);
        if (idx != 2)
            func_02f98a6c(e + 16);
        F16(e, 24) = 2;
        if (flag)
            func_02f9cd08(data_0380fff4 + 0x194 + idx * 12, e);
        e = next;
    } while (next != (u8*)-1);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5f50
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern u8*** func_02fb6440(const void* path, int mode);
extern int func_02fb6758(u8*** h);
extern int func_02fb62f4(u8*** h, u32 b, u32 c);
extern void func_02fb6b28(u32 m);
int ARM7i_02FB5F50(const void* path, u32 b, u32 c)
{
    u8*** h;
    u8* vol;
    int r;
    if (data_02fdcd00 == 0)
        return -1;
    func_02fbe3f0(0);
    h = func_02fb6440(path, 0);
    if (h == 0)
        return -1;
    vol = **h;
    if (func_02fb6758(h) == 0)
        r = -1;
    else
        r = func_02fb62f4(h, b, c);
    func_02fb6b28(F32(vol, 0x34));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9374
extern u8* data_02fdcd00;
extern void func_02fbc81c(u32 m);
extern void func_02fbc828(u32 m);
u8* ARM7i_02FB9374(u32 a, u32 b, u32 c)
{
    u8* e;
    func_02fbc81c(F32(data_02fdcd00, 0x358));
    for (e = FPTR(data_02fdcd00, 0x2d8); e != 0; e = FPTR(e, 0x40)) {
        if (F32(e, 0x34) == a && F32(e, 0x38) == b && F32(e, 0x3c) == c) {
            F32(e, 0x24)++;
            func_02fbc828(F32(data_02fdcd00, 0x358));
            return e;
        }
    }
    func_02fbc828(F32(data_02fdcd00, 0x358));
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fad93c
extern int func_03040fe0(u32 h, int reg, void* buf, int n, int t, int f);
int ARM7i_02FAD93C(u32 h, u8* a, void* b)
{
    int r = func_03040fe0(h, 0x47d, a + 1, 3, 0x25a, 0);
    if (r != 0)
        return r;
    r = func_03040fe0(h, 0x47c, a, 1, 0x25a, 0);
    if (r != 0)
        return r;
    return func_03040fe0(h, 0x474, b, 4, 0x259, 0);
}
#endif


#if ARM7I_FUNCTION == 0x02fc0fc0
extern u8 data_02fcc1c4[];
extern u8 data_02fdd2e0[];
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_02fc1060(u8* dst, const u8* src, u32 n);
extern void func_037c74c8(void* a, const void* b, u32 n);
extern void func_037c75d4(void* p, int v, u32 n);
extern void func_02fcd5c0(void);
extern void func_02fcc7f4(void);
extern void func_02fcd5e0(void);
void ARM7i_02FC0FC0(void)
{
    u8 key[16];
    u8 out[20];
    func_037c7668((void*)F32(data_02fcc1c4, 8), key, 16);
    func_02fc1060(out, key, 16);
    func_037c74c8(out, data_02fdd2e0, 16);
    func_037c75d4(out, 0, 20);
    func_037c75d4(key, 0, 16);
    func_02fcd5c0();
    func_02fcc7f4();
    *(vu32*)0x040044fc = 0xe1a00005;
    func_02fcd5e0();
}
#endif


#if ARM7I_FUNCTION == 0x02f8d868
extern u8 data_02fce79c[];
extern u32 data_037e543c[];
extern void func_037c6c14(void* alarm);
extern void func_037c6a74(void* alarm, int a, int b, void (*cb)(void), int d);
extern void func_02f8dc30(void);
extern void func_02f8d910(void);
void ARM7i_02F8D868(void)
{
    u8* s = FPTR(data_02fce79c, 0x550);
    u32* alarm = data_037e543c;
    if (F16(s, 0xe6) == 1) {
        if (alarm[0] != 0)
            func_037c6c14(data_037e543c);
        func_037c6a74(data_037e543c, 0xcb, 0x107, func_02f8dc30, 3);
    } else if (F16(s, 0xe6) == 2) {
        F32(s, 28) = 0;
        if (alarm[0] != 0)
            func_037c6c14(data_037e543c);
        func_037c6a74(data_037e543c, 200, 0x107, func_02f8d910, 1);
        F32(s, 0xd8) = 0;
    }
}
#endif


#if ARM7I_FUNCTION == 0x02fb3c50
struct G410c { u8 pad[0x1c8]; u32 slot[50]; u32 count; u32 n; };
extern struct G410c data_02fd410c;
u32 ARM7i_02FB3C50(u8* p)
{
    int i;
    u32 v;
    data_02fd410c.n = 0;
    for (i = 0; i < (int)data_02fd410c.count; i++) {
        v = data_02fd410c.slot[i];
        if (v < 2 || v > F32(p, 0x38))
            v = 0;
        while (v != 0 && v != (u32)-1) {
            data_02fd410c.n++;
            v = ((u32 (*)(u8*, u32))F32(FPTR(p, 0x570), 4))(p, v);
        }
    }
    return data_02fd410c.n;
}
#endif

#if ARM7I_FUNCTION == 0x02f9e4e4
extern u8* data_0380fff4;
extern u8* func_037c0a00(void* pool, int n);
extern void ARM7i_02F97F2C(int bits);
extern void func_02f9ed5c(u8* dst, const void* src);
extern int func_02f9ee10(u8* p);
extern int func_02f9ee80(u8* p);
u8* ARM7i_02F9E4E4(const void* src)
{
    u8* g = data_0380fff4;
    u8* s = g + 0x344;
    u8* buf = func_037c0a00(g + 0x188, 0x5e);
    int n;
    if (buf == 0) {
        ARM7i_02F97F2C(2);
        return buf;
    }
    F16(buf, 12) = 0xffff;
    func_02f9ed5c(buf + 16, src);
    F16(buf, 60) = F16(s, 0x7c);
    F16(buf, 62) = F16(s, 0x70);
    n = func_02f9ee10(buf + 64);
    F16(buf, 22) = n + func_02f9ee80(buf + 64 + n) + 4;
    F16(buf, 34) = F16(buf, 22) + 28;
    F16(buf, 36) = 0;
    return buf + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3dc4
extern int func_037c7798(const void* a, const void* b, u32 n);
extern int func_037c7ca0(void* a, void* b);
extern void func_02fa3c7c(u8* out, int t, const void* d, u32 n, int z);
extern int func_02fa3d0c(void* a, u8* b);
int ARM7i_02FA3DC4(const void* a, u32 len, void* hash, const void* d, u32 dlen, void* key)
{
    u8 buf[68];
    if (hash == 0 && (dlen != len || func_037c7798(d, a, dlen) != 0))
        return 0;
    if (hash != 0) {
        if (key != 0)
            return func_037c7ca0(hash, key) == 0;
        func_02fa3c7c(buf, 0x41, d, dlen, 0);
        return func_02fa3d0c(hash, buf);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5604
int ARM7i_02FB5604(const u8* list, const u8* name)
{
    if (list == 0 || name == 0)
        return 0;
    while (*list != 0) {
        const u8* n = name;
        u8 c, d;
        while ((c = *list) != 0 && (d = *n) != 0 && c == d) {
            list++;
            n++;
        }
        if ((c == 0 || c == ',') && *n == 0)
            return 1;
        while (*list != 0 && *list != ',')
            list++;
        while (*list == ',')
            list++;
        if (*list == 0)
            break;
    }
    return 0;
}
#endif


#if ARM7I_FUNCTION == 0x02f8ad50
extern u8 data_02fce79c[];
extern u8 data_02fcd79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
extern u16* ARM7i_Request301_02F8A7FC(void* buf);
extern void func_037cd8a0(void);
extern void func_037c886c(int a);
extern void func_037c513c(int a);
void ARM7i_02F8AD50(void)
{
    u8 buf[0x200];
    u16* s = (u16*)FPTR(data_02fce79c, 0x550);
    u8* w = data_02fcd79c;
    u16* msg;
    u16 v;
    if (*s != 2) {
        msg = func_037dd618();
        msg[0] = 2;
        msg[1] = 3;
    } else if ((v = ARM7i_Request301_02F8A7FC(buf)[2]) != 0) {
        msg = func_037dd618();
        msg[0] = 2;
        msg[1] = 1;
        msg[2] = 0x301;
        msg[3] = v;
    } else {
        *s = 1;
        func_037cd8a0();
        func_037c886c(0);
        func_037c513c(5);
        *s = 0;
        F32(w + 0x1000, 0x590) = 0;
        msg = func_037dd618();
        msg[0] = 2;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02fc3114
extern u32 data_02fdd2d4;
extern u32 data_037fc4b0;
extern u32 data_02fdd2cc;
extern u32 data_02fdd2a4;
extern u8 data_02fdd304[];
extern u32 _u32_div_f(u32 a, u32 b);
extern void func_02fc2f5c(u16* out, vu16* reg);
extern void func_02fc21e0(u32 v);
extern void func_02fc4aec(int v);
extern void func_02fc3208(int v);
extern void func_037c5540(void* q, u32 msg, int block);
void ARM7i_02FC3114(u32* p)
{
    u16 t;
    u32 div = (data_02fdd2d4 & 0x80) ? 100 : 250;
    u32 q;
    u16 now;
    func_02fc2f5c(&t, (vu16*)0x04004908);
    q = p[0] / div;
    now = t;
    if (data_037fc4b0 - now >= q) {
        data_037fc4b0 = now;
        func_02fc21e0(p[0]);
    } else {
        func_02fc4aec(0x100);
        if (data_02fdd2cc == 0)
            func_02fc3208(1);
        if (data_02fdd2a4 != 0)
            func_037c5540(data_02fdd304, 0, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb4b70
extern int func_02fb6800(u32* h);
extern int func_02fb8f00(u32 a, int b, int c);
extern u8* ARM7i_02FB288C(u32 dev);
int ARM7i_02FB4B70(u32* h)
{
    int ok;
    u32 dev;
    u8* d;
    if (func_02fb6800(h) == 0)
        return 0;
    ok = 1;
    if (h[5] != 0) {
        if (func_02fb8f00(h[0], 1, 1) != 0) {
            u8** pv = (u8**)h[0];
            u8* vol;
            h[5] = 0;
            vol = *pv;
            if (((int (*)(u32))F32(FPTR(vol, 0x570), 16))(F32(vol, 0x34)) == 0)
                ok = 0;
        } else {
            ok = 0;
        }
    }
    dev = F32(*(u8**)h[0], 0x34);
    d = ARM7i_02FB288C(dev);
    if (d != 0 && F32(d, 0x4d0) != 0) {
        if (((int (*)(u32, int, int))F32(d, 0x4d0))(dev, 7, 0) != 0)
            ok = 0;
    }
    return ok;
}
#endif

#if ARM7I_FUNCTION == 0x02fbf5f0
extern u8* func_02fb89c0(u32 a);
extern void func_02fbe3f0(int code);
extern int func_02fb91f8(u8* e);
extern int func_02fbe40c(void);
extern int func_02fc044c(u8* e, u32 b, u32 c, u32 d, u32 f);
extern void func_02fb95e0(u8* e);
u8* ARM7i_02FBF5F0(u8* e, u32 a, u32 b, u32 c, u32 d, u32 f)
{
    int created = 0;
    if (e == 0) {
        created = 1;
        e = func_02fb89c0(a);
        if (e == 0)
            return 0;
    } else if ((s32)++F32(e, 16) >= 16) {
        func_02fbe3f0(0);
        if (func_02fb91f8(e) == 0) {
            if (func_02fbe40c() == 0)
                func_02fbe3f0(6);
            return 0;
        }
        F32(e, 16) = 0;
    }
    if (func_02fc044c(e, b, c, d, f) != 0)
        return e;
    if (created)
        func_02fb95e0(e);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb21c0
struct Stat { u32 dev; u32 ino; u32 mode; u32 nlink; u32 rdev; u32 size; u16 t0; u16 t1; u16 t2; u16 t3; u16 t4; u16 t5; u32 blksize; u32 blocks; u8 attr; };
void ARM7i_02FB21C0(u8* e, struct Stat* st)
{
    st->dev = F32(FPTR(e, 0x34), 0x34);
    st->ino = 0;
    st->mode = 0;
    st->attr = e[11];
    st->mode |= 0x80;
    if (!(st->attr & 1))
        st->mode |= 0x100;
    if (st->attr & 0x10)
        st->mode |= 0x4000;
    if (!(st->attr & 0x18))
        st->mode |= 0x8000;
    st->nlink = 1;
    st->rdev = st->dev;
    st->size = F32(e, 28);
    st->t0 = F16(e, 18);
    st->t1 = 0;
    st->t2 = F16(e, 24);
    st->t3 = F16(e, 22);
    st->t4 = F16(e, 16);
    st->t5 = F16(e, 14);
    st->blksize = F32(FPTR(e, 0x34), 0x20);
    st->blocks = (F32(e, 28) + 0x1ff) >> 9;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd634
extern void func_037c55cc(void* q, u32* msg, int block);
void ARM7i_02FCD634(void* q, u8* dst, u32 n)
{
    u32 msg;
    u32 i;
    for (i = 0; n - i >= 3; i += 3) {
        u8* p;
        func_037c55cc(q, &msg, 1);
        p = dst + i;
        dst[i] = msg >> 16;
        p[1] = msg >> 8;
        p[2] = msg;
    }
    if (n - i == 2) {
        func_037c55cc(q, &msg, 1);
        dst[i] = msg >> 16;
        dst[i + 1] = msg >> 8;
    } else if (n - i == 1) {
        func_037c55cc(q, &msg, 1);
        dst[i] = msg >> 16;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fbb85c
extern void func_02fbe3f0(int code);
extern u32 func_02fbbe98(u8* vol, u32 cl);
extern int func_02fbe40c(void);
extern u32 func_02fbb76c(u8* vol, u32 cl);
extern int func_02fbbbf0(u8* vol, u32 cl, u32 r);
u32 ARM7i_02FBB85C(u8* vol, u32 cl)
{
    int n;
    u32 next;
    u32 r;
    if (cl < 2 || cl > F32(vol, 0x38)) {
        func_02fbe3f0(0x65);
        return 0;
    }
    n = 0;
    next = func_02fbbe98(vol, cl);
    while (next != (u32)-1 && ++n < 0x1000) {
        if (next == 0)
            return 0;
        cl = next;
        next = func_02fbbe98(vol, cl);
    }
    if (func_02fbe40c() != 0)
        return 0;
    if (n == 0x1000) {
        func_02fbe3f0(0x65);
        return 0;
    }
    r = func_02fbb76c(vol, cl);
    if (r == 0)
        return 0;
    if (func_02fbbbf0(vol, cl, r) == 0)
        r = 0;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc33f8
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8* data_02fcc1cc;
extern u8 data_02fdd324[];
extern void func_02fc30e8(void);
extern void ARM7i_Setup4900_02FC3294(void);
extern void func_037c74e0(volatile void* src, volatile void* dst, u32 n);
extern void func_037c5540(void* q, void (*msg)(void), int block);
void ARM7i_02FC33F8(void)
{
    int timeout = 0;
    u32 i;
    if (data_037fc4b8 == 1)
        ARM7i_Setup4900_02FC3294();
    for (i = 0; i < (data_037fc4bc >> 6); i++) {
        while ((*(vu32*)0x04004400 & 0x3e0) < 0x200) {
            if (timeout++ > 0x10000) {
                F32(data_02fcc1cc, 0x34) |= 0x100;
                return;
            }
        }
        func_037c74e0((vu32*)0x0400440c, (vu32*)0x0400490c, 64);
    }
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, func_02fc30e8, 0);
    }
}
#endif


#if ARM7I_FUNCTION == 0x02fa4184
extern u8* data_02fcbba0;
extern void ARM7i_Nop_02FA23A0(void);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void ARM7i_Copy_02FA2230(void* dst, const void* src, u32 n);
extern void ARM7i_Request_02F90C18(int cmd, void* msg);
struct Eth { u8 dst[6]; u8 src[6]; u16 type; u8 payload[1]; };
struct Msg4184 { u16 a; u16 len; u8* frame; u8 mac[6]; u8 pad[2]; void (*cb)(void); };
int ARM7i_02FA4184(u8* p, const void* mac, int type, const void* data, u32 len)
{
    u16 be;
    struct Msg4184 msg;
    struct Eth* fr;
    if (p == 0)
        return -1;
    be = ((u32)(type << 24) >> 16) | ((type >> 8) & 0xff);
    fr = (struct Eth*)(data_02fcbba0 + 0x1280);
    func_037c7668(mac, fr->dst, 6);
    func_037c7668(p + 17, fr->src, 6);
    func_037c7668(&be, &fr->type, 2);
    ARM7i_Copy_02FA2230(((struct Eth*)(data_02fcbba0 + 0x1280))->payload, data, len);
    msg.frame = data_02fcbba0 + 0x1280;
    msg.cb = ARM7i_Nop_02FA23A0;
    msg.len = len + 14;
    ARM7i_Copy_02FA2230(msg.mac, mac, 6);
    ARM7i_Request_02F90C18(27, &msg);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fabc10
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void ARM7i_02FAC7F8(u8* p, u16 cmd, void* data, u32 len, void* pkt);
extern void func_02faf048(u8* a, u32 b, int c);
extern void func_02fb1318(u8* t, u32 ms, int c);
void ARM7i_02FABC10(u8* p)
{
    if (F32(p, 0x4cc) != 0)
        return;
    if (F32(p, 0x440) == 1 || F32(p, 0x34) == 0)
        return;
    if (F32(p, 0x488) != 0)
        F32(p, 0x48c)++;
    else
        F32(p, 0x48c) = 0;
    if (F32(p, 0x48c) > F32(p, 0x490)) {
        u32 v;
        F32(p, 0x48c) = 0;
        F32(p, 0x484) = 0;
        v = 0x60;
        ARM7i_02FAC7F8(p, 0x100d, &v, 4, 0);
        return;
    }
    F32(p, 0x484)++;
    func_037c5794(p + 0x44);
    func_02faf048(FPTR(p, 0), F32(p, 0x484), 0);
    func_037c57e8(p + 0x44);
    F32(p, 0x488) = 1;
    func_02fb1318(p + 0x44c, F32(p, 0x480) * 1000, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fcca20
extern u32 data_02fe7dc0;
extern u32 data_02fe7dc4;
extern u32 data_02fcc958;
extern u32 data_02fe7dc8;
extern u16 data_02fe7db8;
extern u16 data_02fe7dbc;
extern u8 data_02fe7e14[];
extern void ARM7i_02FCCA04(void);
extern void func_02fcc820(u16 ch, u32 a, u32 n, void (*cb)(void), int e);
extern void ARM7i_02FCC844(u16 ch, u32 a, u32 n, void (*cb)(void), int e);
extern void ARM7i_02FCC8A8(u32 a, u32 b, u32 c, void (*cb)(void), u32 e);
extern void func_037c5540(void* q, u32 msg, int block);
void ARM7i_02FCCA20(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    u32 n = (b + c) & ~15;
    u32 m = c & ~31;
    u32 nb = (b + 15) >> 4;
    u32 nc = (c + 15) >> 4;
    data_02fe7dc0 = b + c;
    data_02fe7dc4 = c;
    data_02fcc958 = a;
    data_02fe7dc8 = d;
    if (n != 0)
        func_02fcc820(data_02fe7db8, a, n, ARM7i_02FCCA04, 11);
    else
        func_037c5540(data_02fe7e14, 11, 1);
    if (m != 0)
        ARM7i_02FCC844(data_02fe7dbc, d, m, 0, 0);
    ARM7i_02FCC8A8(e, nb, nc, ARM7i_02FCCA04, f);
}
#endif

#if ARM7I_FUNCTION == 0x02fac7f8
struct Drv409c { u8 pad[0x20]; u32 w20; u8 pad2[0x30]; void (*rx)(u8* p, u8* pkt); };
extern struct Drv409c data_0304409c;
extern u8* func_03041430(u32 n);
extern void func_03041614(u8* p, u32 n);
extern u8* func_0304177c(u8* p);
extern void func_03041628(u8* p, u32 n);
extern void func_03041668(u8* p);
extern void func_037c7668(const void* src, void* dst, u32 n);
void ARM7i_02FAC7F8(u8* p, u16 cmd, const void* data, u32 len, u8* pkt)
{
    if (pkt == 0) {
        pkt = func_03041430(len);
        if (pkt == 0)
            return;
        func_03041614(pkt, len);
        func_037c7668(data, func_0304177c(pkt), len);
    }
    func_03041628(pkt, 2);
    func_037c7668(&cmd, func_0304177c(pkt), 2);
    if (data_0304409c.w20 != 0 && cmd == 0x100a) {
        data_0304409c.w20 = 0;
        func_03041668(pkt);
        return;
    }
    if (data_0304409c.rx != 0)
        data_0304409c.rx(p, pkt);
    else
        func_03041668(pkt);
}
#endif

#if ARM7I_FUNCTION == 0x03041430
extern u8 data_0304405c[];
extern u8 data_0304407c[];
extern u8 data_03043f7c[];
extern u8 data_03043f5c[];
extern u8 data_0304401c[];
extern u8* func_030417b4(void* pool);
u8* ARM7i_03041430(u32 size)
{
    u8* p = 0;
    if (size <= 0x80) {
        p = func_030417b4(data_0304405c);
        size = 0x80;
    }
    if (p == 0 && size <= 0x100) {
        p = func_030417b4(data_0304407c);
        size = 0x100;
    }
    if (p == 0 && size <= 0x200) {
        p = func_030417b4(data_03043f7c);
        size = 0x200;
    }
    if (p == 0 && size <= 0x400) {
        p = func_030417b4(data_03043f5c);
        size = 0x400;
    }
    if (p == 0 && size <= 0x680) {
        p = func_030417b4(data_0304401c);
        size = 0x680;
    }
    if (p == 0)
        return 0;
    {
        u8* hdr = p + 28;
        u8* data;
        FPTR(p, 20) = hdr;
        data = hdr + 32;
        FPTR(p, 16) = data;
        F32(p, 8) = 0;
        F32(p, 12) = size;
        FPTR(p, 24) = data + size;
    }
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb9f0
extern void func_02fbe3f0(int code);
extern u32 func_02fbbe98(u8* vol, u32 cl);
extern int func_02fbbbf0(u8* vol, u32 cl, u32 r);
int ARM7i_02FBB9F0(u8* vol, u32 cl, u32 min, u32 count)
{
    u32 next;
    u32 n;
    if (count == 0)
        return 1;
    if (cl < 2 || cl > F32(vol, 0x38)) {
        func_02fbe3f0(0x65);
        return 0;
    }
    n = 0;
    next = func_02fbbe98(vol, cl);
    while (cl != (u32)-1) {
        if (next == 0)
            return 0;
        if (n >= count) {
            func_02fbe3f0(0x65);
            return 0;
        }
        if (func_02fbbbf0(vol, cl, 0) != 0) {
            if (cl >= F32(vol, 0x7c) && cl <= F32(vol, 0x80))
                F32(vol, 0x80) = cl;
            F32(vol, 0x84)++;
        } else {
            return 0;
        }
        cl = next;
        n++;
        if (next != (u32)-1)
            next = func_02fbbe98(vol, next);
    }
    if (n >= min)
        return 1;
    func_02fbe3f0(0x65);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0e34
extern int func_03040fe0(u32 h, int reg, void* buf, int n, int t, int f);
extern int ARM7i_Close_02FB0F30(u8* d);
extern void func_037c513c(int ms);
int ARM7i_02FB0E34(u8* d, u32* out, int timeout)
{
    int r;
    int n = timeout / 10;
    u32 st[2];
    for (;;) {
        if (F32(d, 0x3c) != 0) {
            r = ((int (*)(u32, u32*, int))F32(d, 0x3c))(F32(d, 0x2c), st, 0);
            if (r != 0)
                break;
            if (st[0] & 2) {
                *out = st[1];
                break;
            }
        } else {
            r = func_03040fe0(F32(d, 0x2c), 0x400, d + 24, 16, 0x259, 0);
            if (r != 0)
                break;
            if ((d[24] & 1) && (d[29] & 1)) {
                *out = F32(d, 32);
                break;
            }
        }
        if (--n <= 0) {
            r = -1;
            if (d[27] & 1)
                ARM7i_Close_02FB0F30(d);
            break;
        }
        func_037c513c(10);
    }
    return r;
}
#endif


#if ARM7I_FUNCTION == 0x02fc3d68
extern u8* data_02fcc1cc;
extern s16 data_02fe1604;
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 old);
extern void ARM7i_03043BB4(vu16* reg, u32 v);
extern void ARM7i_Start_02FC3BB8(int n);
extern void func_02fc2f5c(u16* out, vu16* reg);
extern void ARM7i_02FC3CA4(void);
u16 ARM7i_02FC3D68(void)
{
    u32 old = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) &= ~0xfeff;
    func_037c6ed4(old);
    while (F32(data_02fcc1cc, 0x34) == 0) {
        ARM7i_03043BB4((vu16*)0x04004804, 0);
        if (data_02fe1604 != 0)
            ARM7i_03043BB4((vu16*)0x04004806, 0x4010);
        else
            ARM7i_03043BB4((vu16*)0x04004806, 0x10);
        ARM7i_Start_02FC3BB8(0x69);
        if (F32(data_02fcc1cc, 0x34) != 0)
            break;
        func_02fc2f5c((u16*)(data_02fcc1cc + 32), (vu16*)0x0400480c);
        func_02fc2f5c((u16*)(data_02fcc1cc + 34), (vu16*)0x0400480e);
        if (F16(data_02fcc1cc, 34) & 0x4000)
            F16(data_02fcc1cc, 48) = 1;
        if (*(vu16*)0x0400480e & 0x8000)
            break;
        ARM7i_02FC3CA4();
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc0bc8
#define IME (*(vu16*)0x04000208)
static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }
extern u16 data_02fe1606;
extern u32 data_02fcc1c0;
extern u16 data_02fdd2a0;
extern u8* data_02fcc1cc;
extern u8 data_02fdd468[];
extern u8 data_02fdd424[];
extern void func_037c70d4(void);
extern void ARM7i_03043BB4(vu16* reg, u16 v);
int ARM7i_02FC0BC8(u16 arg)
{
    union { u16 raw; u8 b[2]; } u;
    u16 ime;
    u.raw = arg;
    if (data_02fe1606 == u.b[0] && data_02fcc1c0 == 0)
        return 0;
    data_02fcc1c0 = 0;
    if (u.b[0] > 1 || u.b[1] > 4 || u.b[1] < 1)
        func_037c70d4();
    ime = SetIme(0);
    data_02fdd2a0 = u.b[1];
    data_02fe1606 = u.b[0];
    F16(data_02fcc1cc, 60) = *(vu16*)0x04004824;
    F16(data_02fcc1cc, 62) = *(vu16*)0x04004828;
    if (data_02fe1606 == 0)
        data_02fcc1cc = data_02fdd468;
    else
        data_02fcc1cc = data_02fdd424;
    *(vu16*)0x04004824 = F16(data_02fcc1cc, 60);
    *(vu16*)0x04004828 = F16(data_02fcc1cc, 62);
    ARM7i_03043BB4((vu16*)0x04004802, arg);
    SetIme(ime);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe44c
extern u32 data_02fcb980[];
extern u8* ARM7i_02FB288C(void* a);
extern int ARM7i_Mode2_02FB6748(u8* v);
extern void func_02fb51e4(u32 a, int b);
extern void func_02fb5200(u32 a, u8* b, int c);
extern void func_02fbac38(u8* buf, int c);
int ARM7i_02FBE44C(void* a, int idx)
{
    u8 buf[20];
    u8* v = ARM7i_02FB288C(a);
    int ro;
    if (F32(v, 0x44) != 0 || ARM7i_Mode2_02FB6748(v) != 0)
        ro = 1;
    else
        ro = 0;
    func_02fb51e4(0x196, 0);
    func_02fb51e4(data_02fcb980[idx], 1);
    func_02fb5200(0x197, v + 16, 1);
    if (ro)
        func_02fb51e4(0x198, 1);
    else
        func_02fb51e4(0x199, 1);
    func_02fbac38(buf, 0x41);
    buf[2] = 0;
    buf[3] = 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa85f0
extern void ARM7i_02FA7CB8(u8* p, int a);
extern void ARM7i_CallOp10_02FA8598(u8* p, int a);
extern void ARM7i_CallOp28_02FA7BD4(u8* p, int a);
extern void ARM7i_CallOps24_02FA85C4(u8* p, int a);
extern void func_02fa6e68(u8* p, int a);
extern void ARM7i_Nop_02FA6154(u32 a, int b);
extern void ARM7i_02FA4340(u32 a);
extern void func_02fa326c(u32 a);
extern void ARM7i_Free_02FA21E0(u32 a);
extern void ARM7i_SetWord104IfPresent_02FA6194(u32 a, int b);
extern void ARM7i_Destroy_02FA6098(u32 a);
extern void func_02fa6a50(u8* p);
extern void ARM7i_02FA370C(void (*cb)(void), u8* p, int c);
extern void func_02fa7048(void);
extern void ARM7i_02FA6C38(void);
extern void ARM7i_RemoveAddress_02FA69E0(u8* p, u8* q);
void ARM7i_02FA85F0(u8* p)
{
    if (F32(p, 0xd4) != 0) {
        ARM7i_02FA7CB8(p, 3);
        ARM7i_CallOp10_02FA8598(p, 0);
        ARM7i_CallOp28_02FA7BD4(p, 0);
        ARM7i_CallOps24_02FA85C4(p, 0);
        func_02fa6e68(p, 0);
    }
    F32(p, 0x130) = 0;
    F32(p, 0x108) = 0;
    ARM7i_Nop_02FA6154(F32(p, 0xec), 0);
    ARM7i_02FA4340(F32(p, 8));
    F32(p, 8) = 0;
    if (F32(p, 12) != 0) {
        ARM7i_02FA4340(F32(p, 12));
        F32(p, 12) = 0;
    }
    if (F32(p, 0xf4) != 0)
        F32(p, 0xf4) = 0;
    if (F32(p, 0x90) != 0) {
        func_02fa326c(F32(p, 0x90));
        F32(p, 0x90) = 0;
    }
    ARM7i_Free_02FA21E0(F32(p, 0x8c));
    F32(p, 0x8c) = 0;
    ARM7i_SetWord104IfPresent_02FA6194(F32(p, 0xec), 0);
    F32(p, 0xf0) = 0;
    ARM7i_Destroy_02FA6098(F32(p, 0xec));
    F32(p, 0xec) = 0;
    func_02fa6a50(p);
    ARM7i_Free_02FA21E0(F32(p, 0xdc));
    F32(p, 0xdc) = 0;
    F32(p, 0xe0) = 0;
    ARM7i_02FA370C(func_02fa7048, p, 0);
    ARM7i_02FA370C(ARM7i_02FA6C38, p, 0);
    ARM7i_RemoveAddress_02FA69E0(p, p + 0x9c);
    if (F32(p, 0xd4) != 0 && F32(FPTR(p, 0xe4), 0x1c) != 0)
        ((void (*)(u32))F32(FPTR(p, 0xe4), 0x1c))(F32(p, 0xd4));
}
#endif

#if ARM7I_FUNCTION == 0x02faad3c
extern u32 data_037fc5ac[];
struct D409c { u8 pad[4]; u32 w4; u32 w8; u8 pad2[4]; u32 w10; u8 pad3[12]; u32 w20; u8 pad4[0x24]; u32 w48; u32 w4c; };
extern struct D409c data_0304409c;
extern u8 data_03043d78[];
extern u8 data_030442ac[];
extern u8 data_03044744[];
extern u32 func_037c5134(u32 ctx);
extern void func_037c5088(u32 ctx, u32 v);
extern void func_037c75d4(void* p, int v, u32 n);
extern void ARM7i_02FABB64(void);
extern void func_02fab2d8(void);
extern void ARM7i_02FAD7E4(void);
extern void ARM7i_02FB10C0(u32 a);
extern void ARM7i_02FADE98(void);
extern void ARM7i_02FB1280(void* t, void (*cb)(void), void* arg);
extern void func_02fb1318(void* t, u32 ms, int c);
extern void ARM7i_02FAF8C4(void* tbl);
struct Tbl3 { void (*a)(void); void (*b)(void); void (*c)(void); };
void ARM7i_02FAAD3C(u32* cfg)
{
    u32 ctx = data_037fc5ac[1];
    u32 old = func_037c5134(ctx);
    struct Tbl3 tbl;
    func_037c5088(ctx, 1);
    data_0304409c.w48 = cfg[0];
    data_0304409c.w4c = cfg[1];
    F32(data_03043d78, 12) = cfg[3];
    data_0304409c.w20 = 0;
    func_037c75d4(&tbl, 0, 12);
    tbl.a = func_02fab2d8;
    tbl.b = ARM7i_02FABB64;
    tbl.c = ARM7i_02FAD7E4;
    ARM7I_02FAA95C();
    func_037c75d4(data_030442ac, 0, 0x53c);
    ARM7i_02FB10C0(cfg[2]);
    ARM7i_02FB1280(data_03044744, ARM7i_02FADE98, data_030442ac);
    func_02fb1318(data_03044744, 2000, 0);
    data_0304409c.w4 = 0;
    data_0304409c.w10 = 0;
    data_0304409c.w8 = 0;
    F32(data_030442ac, 0x52c) = cfg[4];
    F32(data_030442ac, 0x530) = cfg[5];
    ARM7i_02FAF8C4(&tbl);
    func_037c5088(ctx, old);
}
#endif

#if ARM7I_FUNCTION == 0x02fb0054
struct Link { struct Link* next; struct Link* prev; };
extern void ARM7i_Unlink(struct Link* node);
void* ARM7i_02FB0054(struct Link* head)
{
    struct Link* node = head->prev;
    struct Link* result = 0;
    if (node != head) {
        result = node;
        ARM7i_Unlink(node);
    }
    if (result != 0)
        return result;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fab2d8
struct Img02FAB2D8 { u32 kind; u32 index; void* data; u32 len; u32 addr; u32 extra; };
struct Req02FAB2D8 {
    u16 id;
    u16 flags;
    u32 w4;
    u8 b8;
    void* owner;
    void (*cb10)(void);
    void (*cb14)(void);
    u32 w18;
    void (*cb1c)(void);
    void (*cb20)(void);
    u32 w24;
};
struct Dev02FAB2D8 {
    u8* h0;
    u8 pad04[0x28];
    u32 f2c;
    u8 pad30[0xc];
    u32 f3c;
    u32 f40;
    u8 mutex44[0x18];
    u8 obj5c[0x5f];
    u8 bbb;
    u8 fbc[0x108];
    u8 pad1c4[0xc];
    u16 h1d0;
    u8 pad1d2[2];
    u32 f1d4;
    u32 f1d8;
    u32 f1dc;
    u32 f1e0;
    u8 pad1e4[8];
    u8 b1ec;
    u8 b1ed;
    u8 b1ee;
    u8 pad1ef;
    u32 f1f0;
    u32 f1f4;
    u8 pad1f8[0x1c4];
    u8 b3bc;
    u8 pad3bd[3];
    u32 f3c0;
    u8 pad3c4[0x78];
    u8* free43c;
    u32 f440;
    u8 pad444[8];
    u8 obj44c[0x34];
    u32 f480;
    u32 f484;
    u32 f488;
    u32 f48c;
    u32 f490;
    u8 pad494[4];
    u8 obj498[0x34];
    u32 f4cc;
    u8 pad4d0[8];
    u8 obj4d8[0x44];
    u8 obj51c[0x1c];
    u32 f538;
};
struct Ctx02FAB2D8 {
    u32 f0;
    u8 pad4[0x10];
    struct Dev02FAB2D8* dev;
    u8 pad18[0x14];
    u32 f2c;
    u8 pad30[0x18];
    void (*cb48)(struct Dev02FAB2D8* dev, int on);
    int (*cb4c)(struct Dev02FAB2D8* dev, u32 v, u32 version);
    u8 pad50[0xc];
    void (*cb5c)(struct Dev02FAB2D8* dev);
};
struct Hi02FAB2D8 { u32 f0; u32 f4; u32 f8; u32 fc; };
extern struct Ctx02FAB2D8 data_0304409c;
extern struct Img02FAB2D8 data_0304418c[];
extern struct Hi02FAB2D8 data_03043d78;
extern struct Dev02FAB2D8 data_030442ac;
extern u8 data_030447e8[];
extern char data_03043e18[];
extern char data_03043e24[];
extern char data_03043e30[];
extern char data_03043e3c[];
extern char data_03043e48[];
extern void func_037c75d4(void* p, int v, u32 n);
extern void func_037c5770(void* m);
extern void func_037c513c(u32 ms);
extern void ARM7i_02FABCEC(struct Dev02FAB2D8* p);
extern void ARM7i_02FB0FC0(void* p, u32 v);
extern u32 ARM7i_GetWordE6C_02FAFB5C(u32 a);
extern void ARM7i_02FB1280(void* a, void (*cb)(void), void* c);
extern void ARM7i_02FAF270(void);
extern int ARM7i_02FAD93C(u32 h, void* a, void* b);
extern int ARM7i_02FADA54(u32 h, u32 addr, void* out, u32 n);
extern int ARM7i_02FAAEF0(u32 h, u32 v);
extern int ARM7i_02FAF2D0(u32 h, u32* out, void* res);
extern int ARM7i_02FADE44(u32 h);
extern int func_03042af8(u32 h, u32 addr, void* buf, u32 n);
extern int ARM7i_02FAF488(u32 h, u32 addr, u32* out);
extern int ARM7i_02FAF558(u32 h, u32 addr, u32 v);
extern int ARM7i_02FAF3A8(u32 h, u32 addr, u32* io);
extern int ARM7i_Write_02FADBB4(struct Dev02FAB2D8* p, u32 off, void* buf, u32 len, u32 base, u32 extra);
extern int ARM7i_02FB1810(void* p);
extern int ARM7i_02FADC4C(u32 h, u32 a, u32 b);
extern int func_02faf284(u32 h);
extern u8* ARM7i_02FADECC(struct Dev02FAB2D8* p);
extern int func_02fafb70(u32 a);
extern int ARM7i_02FAB1D0(struct Dev02FAB2D8* p, struct Req02FAB2D8* req, const char* name);
extern void ARM7i_02FB1FB0(u32 a, void* b);
extern int ARM7i_02FAFC88(u32 a);
extern void ARM7i_02FADF88(u8* s);
extern int ARM7i_WaitFlags_02FB1058(void* p, u32 mask, int count);
extern int ARM7i_02FADB14(struct Dev02FAB2D8* p);
extern void ARM7i_SetWord1148_02FAFB64(u32 a, struct Dev02FAB2D8* p);
extern void ARM7i_02FB1478(void* p);
extern void func_03041a68(void);
extern void func_03041de4(void);
extern void ARM7i_02FABB98(void);
extern void ARM7i_02FADD94(void);
extern void ARM7i_02FABC10(void);

#pragma always_inline on
static inline int Check(struct Dev02FAB2D8* p)
{
    u32 v20 = 0;
    if (ARM7i_02FADA54(p->f40, data_03043d78.fc + 0x58, &v20, 4) != 0)
        return 0;
    return v20 != 0;
}

static inline int LoadImages(struct Dev02FAB2D8* p)
{
    u32 value = 0;
    u32 i;
    for (i = 0; i <= 3; i++) {
        if (data_0304418c[i].len == 0 && i != 1)
            return -1;
    }
    if (func_03042af8(p->f40, data_0304418c[3].addr, data_0304418c[3].data, data_0304418c[3].len) != 0)
        return -1;
    if (func_03042af8(p->f40, data_0304418c[2].addr, data_0304418c[2].data, data_0304418c[2].len) != 0)
        return -1;
    value = 0;
    if (ARM7i_02FAF3A8(p->f40, data_0304418c[2].addr + 0x400000, &value) != 0)
        return -1;
    if (ARM7i_Write_02FADBB4(p, 0, data_0304418c[0].data, data_0304418c[0].len, data_0304418c[0].addr, data_0304418c[0].extra) != 0)
        return -1;
    value = data_0304418c[1].addr;
    if (func_03042af8(p->f40, value, data_0304418c[1].data, data_0304418c[1].len) != 0)
        return -1;
    if (value != 0) {
        if (func_03042af8(p->f40, data_03043d78.fc + 0x18, &value, 4) != 0)
            return -1;
    }
    for (i = 0; i < 8; i++) {
        if (data_0304418c[i + 4].index == i && data_0304418c[i + 4].kind == 4 && data_0304418c[i + 4].len != 0)
            ARM7i_02FB1810(data_0304418c[i + 4].data);
    }
    return 0;
}

static inline int WaitReady(struct Dev02FAB2D8* p)
{
    u32 word;
    u32 info;
    u32 table;
    u32 ready;
    u32 n = 0;
    do {
        if (ARM7i_02FADA54(p->f40, data_03043d78.fc + 0x58, &ready, 4) != 0 || n > 2000)
            return -1;
        if (ready == 0) {
            n++;
            func_037c513c(1);
        }
    } while (ready == 0);
    if (ARM7i_02FADA54(p->f40, data_03043d78.fc + 0x54, &table, 4) != 0)
        return -1;
    if (ARM7i_02FADA54(p->f40, table, &info, 4) != 0)
        return -1;
    if (info == 0 || info == -1)
        return -1;
    if (ARM7i_02FADA54(p->f40, table + 0x10, &word, 4) != 0)
        return -1;
    if ((u8)(word >> 24) != 0x60)
        return -1;
    return 0;
}

static inline int ConnectServices(struct Dev02FAB2D8* p)
{
    struct Req02FAB2D8 req;
    int r;
    if ((r = func_02fafb70(p->f3c)) != 0)
        return r;
    func_037c75d4(&req, 0, sizeof(req));
    req.cb10 = func_03041a68;
    req.cb14 = func_03041de4;
    req.cb1c = ARM7i_02FABB98;
    req.cb20 = ARM7i_02FADD94;
    req.w24 = 32;
    req.id = 0x100;
    req.w4 = 0;
    req.b8 = 0;
    req.w18 = 0;
    req.owner = p;
    if ((r = ARM7i_02FAB1D0(p, &req, data_03043e18)) != 0)
        return r;
    if (data_03043d78.f4 != 0) {
        req.flags = (req.flags | 4) & 0xfffc;
        req.flags |= (u16)(((u16)data_03043d78.f4 - 1) & 3);
    }
    req.id = 0x101;
    if ((r = ARM7i_02FAB1D0(p, &req, data_03043e24)) != 0)
        return r;
    req.id = 0x102;
    if ((r = ARM7i_02FAB1D0(p, &req, data_03043e30)) != 0)
        return r;
    req.id = 0x103;
    if ((r = ARM7i_02FAB1D0(p, &req, data_03043e3c)) != 0)
        return r;
    req.id = 0x104;
    return ARM7i_02FAB1D0(p, &req, data_03043e48);
}

static inline int Start(struct Dev02FAB2D8* p)
{
    u32 i;
    u8* e;
    if (func_02faf284(p->f40) != 0) {
        ARM7i_02FAF270();
        return -1;
    }
    if (WaitReady(p) < 0)
        return -1;
    if (data_0304409c.f0 == 0) {
        p->f2c = 1;
        p->h0 = ARM7i_02FADECC(p);
        if (p->h0 == 0)
            return -1;
    }
    if (ConnectServices(p) != 0)
        return -1;
    ARM7i_02FB1FB0(p->f3c, p->obj51c);
    p->free43c = 0;
    func_037c75d4(data_030447e8, 0, 0x1540);
    for (i = 0; i < 80; i++) {
        e = data_030447e8 + i * 0x44;
        *(u8**)(e + 0x40) = p->free43c;
        p->free43c = e;
    }
    if (ARM7i_02FAFC88(p->f3c) != 0) {
        if (p->f2c == 1) {
            ARM7i_02FADF88(p->h0);
            p->f2c = 0;
            p->h0 = 0;
        }
        p->free43c = 0;
        return -1;
    }
    if (data_0304409c.f0 == 0) {
        if (ARM7i_WaitFlags_02FB1058(p->obj5c, 1, 20000) != 0)
            return -1;
        ARM7i_02FADB14(p);
    }
    p->b1ee = 1;
    return 0;
}

void ARM7i_02FAB2D8(u32 arg)
{
    struct Dev02FAB2D8* p;
    int ok;
    u32 v34;
    u32 v30 = 0;
    u32 v2c = 0;
    u32 v28;
    u32 v24;
    u32 res[3];
    if (data_0304409c.dev != 0)
        return;
    p = &data_030442ac;
    p->f2c = 0;
    ARM7i_02FABCEC(p);
    p->bbb = 0;
    func_037c75d4(p->fbc, 0, 0x108);
    p->h1d0 = 0;
    p->f1d4 = 5000;
    p->f1d8 = 0x210000b1;
    p->b1ec = 0;
    p->b1ed = 0;
    p->f1f0 = 0;
    p->f1f4 = 0;
    p->b3bc = 0;
    p->f440 = 1;
    p->f4cc = 0;
    func_037c5770(p->mutex44);
    ARM7i_02FB0FC0(p->obj5c, 0);
    p->f3c = arg;
    p->f40 = ARM7i_GetWordE6C_02FAFB5C(arg);
    p->f3c0 = 1;
    ARM7i_02FB1280(p->obj44c, ARM7i_02FABC10, p);
    p->f484 = 0;
    p->f488 = 0;
    p->f48c = 0;
    p->f480 = 0;
    p->f490 = 1;
    data_0304409c.dev = p;
    ARM7i_02FAF270();
    v24 = 0x40ec;
    if (ARM7i_02FAD93C(p->f40, &v24, &v28) != 0)
        return;
    ok = Check(p);
    if (!ok) {
        p->f538 = 1;
    } else {
        ARM7i_02FAAEF0(p->f40, 0x100);
        p->f538 = 0;
    }
    if (ARM7i_02FAF2D0(p->f40, res, p->obj4d8) != 0)
        return;
    p->f1e0 = res[1];
    p->f1dc = res[2];
    if (data_0304409c.cb4c != 0) {
        if (data_0304409c.cb4c(data_0304409c.dev, v28, p->f1e0) != 0)
            return;
        data_0304409c.cb4c = 0;
    }
    if (p->f1e0 < 0x20000188 && p->f538 == 0)
        ARM7i_02FADE44(p->f40);
    if (data_0304409c.f2c != 0) {
        v34 = 1;
        if (func_03042af8(p->f40, data_03043d78.fc + 0x14, &v34, 4) != 0)
            return;
    }
    v34 = 2;
    if (func_03042af8(p->f40, data_03043d78.fc, &v34, 4) != 0)
        return;
    ARM7i_02FAF488(p->f40, 0x180c0, &v2c);
    ARM7i_02FAF558(p->f40, 0x180c0, v2c | 8);
    ARM7i_02FAF488(p->f40, 0x40c4, &v30);
    ARM7i_02FAF558(p->f40, 0x40c4, v30 | 1);
    v34 = 5;
    ARM7i_02FAF558(p->f40, 0x4028, v34);
    v34 = 0;
    ARM7i_02FAF558(p->f40, 0x4020, v34);
    if (p->f538 != 0) {
        if (LoadImages(p) != 0)
            return;
    }
    v30 &= ~1;
    ARM7i_02FAF558(p->f40, 0x40c4, v30);
    ARM7i_02FAF558(p->f40, 0x180c0, v2c);
    if (ARM7i_02FADC4C(p->f40, data_03043d78.f8, 0) != 0)
        return;
    if (data_0304409c.cb5c != 0)
        data_0304409c.cb5c(p);
    if (Start(p) != 0)
        return;
    ARM7i_SetWord1148_02FAFB64(p->f3c, p);
    if (data_0304409c.cb48 != 0) {
        data_0304409c.cb48(data_0304409c.dev, 1);
        ARM7i_02FB1478(p->obj498);
        data_0304409c.cb48 = 0;
    }
}
#pragma always_inline reset
#endif

/* NEAR 0x02fc1688: 1636/1644 bytes; early f34 exit lacks the ROM ldrne tail-dup into the bottom check, prologue zero copies via r0, error-path literal/store order and one r0/r1 swap differ */
#if ARM7I_FUNCTION == 0x02fc1688
#define IME (*(vu16*)0x04000208)
static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }
struct Ctx02FC1688 {
    u8 pad0[0x1e];
    u16 h1e;
    u8 pad20[4];
    u8 f24[8];
    u16 h2c;
    s16 h2e;
    s16 h30;
    s16 h32;
    vu32 f34;
    u32 f38;
};
struct Cur02FC1688 { u8* a; u8* b; struct Ctx02FC1688* ctx; };
struct St02FC1688 { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u8 pad14[0x18]; vu32 f2c; };
extern struct St02FC1688 data_02fdd2a0;
extern struct Cur02FC1688 data_02fcc1c4;
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u32 data_037fc4b0;
extern u32 data_037fc4b4;
extern s16 data_02fe1604;
extern u8 data_02fdd304[];
extern u8 data_02fdd324[];
extern struct Ctx02FC1688 data_02fdd424;
extern u8 data_02fdd3e4[];
extern void (*data_02fe15f8)(void);
extern void ARM7i_02FC37DC(void);
extern void ARM7i_03043BB4(vu16* reg, u32 v);
extern void ARM7i_Call_02FC464C(void);
extern void func_037c513c(u32 ms);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
extern void ARM7i_02FC4634(void);
extern u16 ARM7i_DisableIme_02FC1268(void);
extern void func_037c56fc(void* q, u32 a, u32 b);
extern void ARM7i_02FC21E0(u32 v);
extern void ARM7i_Start_02FC3BB8(int n);
extern void ARM7i_Start_02FC3F3C(void);
extern int ARM7i_02FC3CA4(void);
extern int ARM7i_02FC3D68(void);
extern int ARM7i_02FC3E6C(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_ClearBits34_02FC4B1C(u32 bits);
extern void ARM7i_SetBits34_02FC4AEC(u32 bits);
extern void ARM7i_02FC4218(int n);
extern void ARM7i_02FC3FD4(void);
extern void ARM7i_02FC431C(void);
extern void func_02fc452c(u16 v);
extern void ARM7i_02FC4088(void);
extern void func_02fc4188(void);
extern void ARM7i_02FC3D0C(int n);
extern void ARM7i_02FC4680(int n);
extern void ARM7i_Set_02FC4154(u32 v);
extern void ARM7i_Reset_02FC443C(void);
extern void func_037c55cc(void* q, u32 a, u32 b);
extern void ARM7i_02FC47CC(int n);
extern void ARM7i_02FC2F28(vu16* reg, u32 v);
extern void ARM7i_02FC44B4(void);
extern void func_02fc1cf4(void);
extern void func_037c5540(void* q, u32 a, u32 b);
#define CTX (data_02fcc1c4.ctx)
void ARM7i_02FC1688(void)
{
    int i;
    u16 ime;
    u32 saved;
    for (i = 0; i < 10; i++) {
        data_02fdd2a0.f2c = 1;
        data_02fe1604 = 0;
        CTX->f38 = 0;
        CTX->h2e = 0;
        CTX->h30 = 0;
        CTX->h32 = 0;
        data_02fdd2a0.fc = 0;
        *(vu16*)0x04004900 &= 0xfffd;
        *(vu16*)0x040048d8 = 0;
        ARM7i_03043BB4((vu16*)0x04004824, 0x120);
        ARM7i_Call_02FC464C();
        func_037c513c(1);
        ARM7i_Clear4824Bit8_02FC4664();
        ARM7i_02FC4634();
        ARM7i_Call_02FC464C();
        ime = ARM7i_DisableIme_02FC1268();
        if (data_02fdd2a0.f10 == 0) {
            CTX->f34 = 0;
            func_037c56fc(data_02fdd304, 0, 0);
        }
        SetIme(ime);
        ARM7i_02FC21E0(1500);
        ARM7i_03043BB4((vu16*)0x04004804, 0);
        ARM7i_03043BB4((vu16*)0x04004806, 0);
        ARM7i_Start_02FC3BB8(0);
        if (CTX->f34 == 0) {
            func_037c513c(1);
            ARM7i_Start_02FC3F3C();
            if (data_02fe1604 == 0)
                CTX->f34 = 0;
            while ((CTX->f34 & 0x100) == 0) {
                CTX->h2c = 0;
                if (CTX->h2e == 0) {
                    if (ARM7i_02FC3CA4() == 0) {
                        CTX->h2e = 0;
                        if (ARM7i_02FC3D68() == 0)
                            CTX->h32 = 1;
                        break;
                    }
                    if (CTX->f34 != 8 || CTX != &data_02fdd424)
                        break;
                    CTX->h2e = 1;
                    CTX->f34 = 0;
                }
                if (CTX->h2e != 0) {
                    CTX->h2c = 1;
                    if (ARM7i_02FC3E6C() == 0)
                        break;
                }
            }
            ARM7i_Call67BC_02FC2258();
            if (CTX->f34 != 0) {
                if (CTX->f34 & 0x100) {
                    ARM7i_ClearBits34_02FC4B1C(0x100);
                    ARM7i_SetBits34_02FC4AEC(0x2000);
                }
                CTX->h2e = 0;
                goto error;
            }
            ARM7i_02FC21E0(800);
            ARM7i_02FC4218(1);
            if (CTX->f34 != 0)
                goto error;
            do {
                ARM7i_02FC3FD4();
                if (CTX->f34 != 0)
                    goto error;
            } while (CTX->h2c == 0);
            ARM7i_02FC431C();
            if (CTX->f34 != 0)
                goto error;
            func_02fc452c(*(vu16*)0x04004816);
            if (CTX->f34 != 0)
                goto error;
            ARM7i_02FC4088();
            if (CTX->f34 != 0)
                goto error;
            data_037fc4b8 = 0;
            data_037fc4bc = 0x200;
            func_02fc4188();
            if (CTX->f34 != 0)
                goto error;
            if (CTX->h32 != 0) {
                if (ARM7i_02FC3CA4() != 0)
                    goto error;
                ARM7i_02FC3D0C(0);
            }
            ARM7i_02FC4680(0);
            if (CTX->f34 != 0)
                goto error;
            if (CTX->h32 != 0) {
                ARM7i_Call67BC_02FC2258();
                ime = ARM7i_DisableIme_02FC1268();
                data_02fe15f8 = ARM7i_02FC37DC;
                CTX->f34 = 0;
                saved = data_037fc4bc;
                data_037fc4bc = 8;
                ARM7i_Set_02FC4154(8);
                data_037fc4b8 = 1;
                data_037fc4b0 = 1;
                data_037fc4b4 = (u32)CTX->f24;
                SetIme(ime);
                ARM7i_Call_02FC464C();
                ARM7i_02FC21E0(400);
                if (ARM7i_02FC3CA4() == 0) {
                    data_02fdd2a0.f2c = 0;
                    CTX->f34 = 0;
                    data_02fdd2a0.f4 = 1;
                    ARM7i_Reset_02FC443C();
                    func_037c55cc(data_02fdd304, 0, 1);
                    data_02fdd2a0.f4 = 0;
                    while (data_02fdd2a0.f2c == 0) {
                        if (CTX->f34 != 0)
                            break;
                    }
                }
                ARM7i_Call67BC_02FC2258();
                ime = ARM7i_DisableIme_02FC1268();
                data_037fc4b8 = 0;
                data_037fc4bc = saved;
                ARM7i_Set_02FC4154(saved);
                SetIme(ime);
                ARM7i_Clear4824Bit8_02FC4664();
                (void)CTX->f34;
                if (CTX->f34 != 0)
                    goto error;
                ARM7i_02FC21E0(500);
            }
            ARM7i_Call_02FC464C();
            if (CTX->h2e != 0) {
                if (((CTX->h1e & 0x3c) >> 2) >= 4) {
                    ARM7i_02FC47CC(1);
                    ARM7i_02FC2F28((vu16*)0x04004828, 0x7fff);
                }
            } else {
                ARM7i_02FC4680(1);
                if (CTX->f34 != 0)
                    goto error;
            }
            ARM7i_Call67BC_02FC2258();
            if (CTX->h32 != 0) {
                ime = ARM7i_DisableIme_02FC1268();
                data_02fe15f8 = ARM7i_02FC37DC;
                CTX->f34 = 0;
                saved = data_037fc4bc;
                data_037fc4bc = 0x40;
                ARM7i_Set_02FC4154(0x40);
                data_037fc4b0 = 1;
                data_037fc4b8 = 1;
                data_037fc4b4 = (u32)data_02fdd3e4;
                SetIme(ime);
                ARM7i_Call_02FC464C();
                ARM7i_02FC21E0(4000);
                if (ARM7i_02FC3CA4() == 0) {
                    data_02fdd2a0.f2c = 0;
                    CTX->f34 = 0;
                    data_02fdd2a0.f4 = 1;
                    ARM7i_02FC44B4();
                    func_037c55cc(data_02fdd304, 0, 1);
                    data_02fdd2a0.f4 = 0;
                    while (data_02fdd2a0.f2c == 0) {
                        if (CTX->f34 != 0)
                            break;
                    }
                }
                ARM7i_Call67BC_02FC2258();
                ime = ARM7i_DisableIme_02FC1268();
                data_037fc4b8 = 0;
                data_037fc4bc = saved;
                ARM7i_Set_02FC4154(saved);
                SetIme(ime);
                ARM7i_Clear4824Bit8_02FC4664();
                if ((u16)CTX->f34 != 0)
                    goto error;
                if (*(u16*)(data_02fdd3e4 + 2) & 0xff)
                    CTX->h32 = 0;
            }
            func_02fc1cf4();
            data_037fc4b4 = 0;
            goto next;
        error:
            data_037fc4b4 = 0;
            data_037fc4b8 = 0;
            func_037c5540(data_02fdd324, 0, 0);
            ARM7i_02FC21E0(500);
            saved = CTX->f34;
            CTX->f34 = 0;
            ARM7i_Call_02FC464C();
            func_037c513c(1);
            ARM7i_03043BB4((vu16*)0x04004804, 0);
            ARM7i_03043BB4((vu16*)0x04004806, 0);
            ARM7i_Start_02FC3BB8(0);
            ARM7i_Call67BC_02FC2258();
            func_037c513c(1);
            ARM7i_Clear4824Bit8_02FC4664();
            CTX->f34 = saved;
        }
    next:
        saved = CTX->f34;
        if (saved == 0 || (saved & 0x2100))
            break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa03bc
extern u8* data_0380fff4;
extern int ARM7i_02F9EDA8(u8* addr, u16 id);
extern u32 ARM7i_Get_02F98E78(u32 aid);
extern void func_02f98ad8(u16 aid, u32 state);
extern void ARM7i_02F9AA24(u8* addr, int n);
extern u32 ARM7i_02F98EF8(u32 aid);
extern void ARM7i_02F98D04(u32 aid, u32 seed);
extern int ARM7i_EqualThreeHalfwords(u8* a, u8* b);
extern void ARM7i_02F97A9C(void);
extern void func_037c133c(u32 v);
extern void func_037c072c(u32 a, u32 b);
extern u8* ARM7i_02F9EBB0(u8* addr, u32 len, int flag);
extern void ARM7i_Set5F8_02F97C60(u32 seed);
extern u8 ARM7i_ReadByte_02F97C0C(u8* p);
extern u16 ARM7i_02F97C78(void);
extern void ARM7i_02F9DE60(u8* pkt);
extern void func_037c7460(void* src, void* dst, u32 n);

#pragma always_inline on
static inline int CheckChallenge(u8* f)
{
    u16* p;
    u32 i;
    u32 n;
    if (ARM7i_ReadByte_02F97C0C(f + 0x32) != 16)
        return 0;
    ARM7i_Set5F8_02F97C60(ARM7i_02F98EF8(F16(f, 2)));
    p = (u16*)(f + 0x34);
    n = ARM7i_ReadByte_02F97C0C(f + 0x33);
    for (i = 0; i < n >> 1; i++) {
        if (*p++ != ARM7i_02F97C78())
            return 0;
    }
    if (n & 1) {
        if ((u8)*p != (u8)ARM7i_02F97C78())
            return 0;
    }
    return 1;
}

void ARM7i_02FA03BC(u8* f)
{
    u8* a = data_0380fff4 + 0x344;
    u8* b = data_0380fff4 + 0x404;
    u32 aid;
    int send;
    u16 seq;
    u16 status;
    u8* pkt;
    u16 seed;
    u16* p;
    u32 n;
    u32 i;
    int ok;
    if (F16(data_0380fff4, 0x694) & 8) {
        u16 v = *(vu16*)0x048080b0;
        u8* q = data_0380fff4 + 0x42c;
        if ((v & 1) && F16(q, 0) != 0)
            goto check;
        if ((v & 4) && F16(q, 0x14) != 0)
            goto check;
        if ((v & 8) && F16(q, 0x28) != 0)
            goto check;
        if (!(*(vu16*)0x0480819c & 1)) {
            *(vu16*)0x04808032 = 0;
            *(vu16*)0x04808032 = 0x8000;
            F16(data_0380fff4, 0x4de) = 0;
        }
    }
check:
    if (ARM7i_02F9EDA8(f + 30, 0xb0) != 0)
        return;
    seq = F16(f, 0x2e) + 1;
    aid = F16(f, 2);
    send = 0;
    if (aid == 0) {
        status = 19;
        send = 1;
        goto reply;
    }
    if (F16(a, 12) == 1) {
        if (ARM7i_Get_02F98E78(aid) > 32) {
            func_02f98ad8(aid, 32);
            ARM7i_02F9AA24(f + 30, 1);
        }
        if ((F16(f, 8) & 0x400) && ARM7i_02F98EF8(aid) != 0) {
            send = 1;
            F16(f, 0x2c) = 1;
            status = 15;
            seq = 4;
            ARM7i_02F98D04(aid, 0);
            goto reply;
        }
    }
    switch (F16(f, 0x2c)) {
    case 0:
        if (F16(a, 12) == 1 && F16(data_0380fff4, 0x332) == 1) {
            status = 13;
            send = 1;
        } else if (F16(a, 12) == 1) {
            send = 1;
            if (F16(f, 0x2e) == 1) {
                status = 0;
            } else {
                status = 14;
                seq = 2;
            }
        } else if (F16(a, 12) != 1 && F16(f, 0x2e) == 2 && F16(FPTR(b, 0x18), 0x16) == 0 && ARM7i_EqualThreeHalfwords(FPTR(b, 0x18) + 0x10, f + 30) && F16(b, 0) == 0x31) {
            ARM7i_02F97A9C();
            if (F16(f, 0x30) != 0) {
                F16(FPTR(b, 0x1c), 4) = 12;
                F16(FPTR(b, 0x1c), 6) = F16(f, 0x30);
            } else {
                func_037c133c(0x30);
                F16(FPTR(b, 0x1c), 4) = 0;
                F16(FPTR(b, 0x1c), 6) = 0;
            }
            F16(b, 0) = 0x35;
            func_037c072c(2, 2);
        }
        break;
    case 1:
        if (F16(a, 12) == 1) {
            func_02f98ad8(aid, 32);
            if (F16(f, 0x2e) == 1) {
                pkt = ARM7i_02F9EBB0(f + 30, 0x80, 1);
                if (pkt == 0)
                    break;
                F16(pkt, 0x2c) = F16(f, 0x2c);
                F16(pkt, 0x2e) = seq;
                F16(pkt, 0x30) = 0;
                seed = *(vu16*)0x04808044 + (*(vu16*)0x04808044 << 8);
                if (seed == 0)
                    seed = 1;
                ARM7i_Set5F8_02F97C60(seed);
                ARM7i_02F98D04(aid, seed);
                p = (u16*)(pkt + 0x34);
                n = ARM7i_ReadByte_02F97C0C(pkt + 0x33);
                for (i = 0; i < n; i += 2)
                    *p++ = ARM7i_02F97C78();
                ARM7i_02F9DE60(pkt);
                break;
            }
            if (F16(f, 0x2e) == 3) {
                if (ARM7i_Get_02F98E78(aid) != 32 || ARM7i_02F98EF8(aid) == 0) {
                    status = 1;
                    send = 1;
                    break;
                }
                ok = CheckChallenge(f);
                send = 1;
                if (!ok) {
                    status = 15;
                    ARM7i_02F98D04(aid, 0);
                } else {
                    status = 0;
                    ARM7i_02F98D04(aid, 0);
                }
                break;
            }
            ARM7i_02F98D04(aid, 0);
            status = 14;
            seq = 2;
            send = 1;
            break;
        }
        if (F16(FPTR(b, 0x18), 0x16) != 1 || !ARM7i_EqualThreeHalfwords(FPTR(b, 0x18) + 0x10, f + 30))
            break;
        if (F16(f, 0x2e) == 2) {
            if (F16(b, 0) != 0x31)
                break;
            if (F16(f, 0x30) != 0) {
                ARM7i_02F97A9C();
                F16(b, 0) = 0x35;
                F16(FPTR(b, 0x1c), 4) = 12;
                F16(FPTR(b, 0x1c), 6) = F16(f, 0x30);
                func_037c072c(2, 2);
                func_037c133c(0x20);
                break;
            }
            F16(b, 0) = 0x33;
            if (ARM7i_ReadByte_02F97C0C(f + 0x32) != 16)
                break;
            pkt = ARM7i_02F9EBB0(f + 30, ARM7i_ReadByte_02F97C0C(f + 0x33), 1);
            if (pkt == 0)
                break;
            F16(pkt, 0x14) |= 0x4000;
            func_037c7460(f + 0x2c, pkt + 0x2c, ARM7i_ReadByte_02F97C0C(f + 0x33) + 8);
            F16(pkt, 0x2c) = F16(f, 0x2c);
            F16(pkt, 0x2e) = 3;
            F16(pkt, 0x30) = 0;
            ARM7i_02F9DE60(pkt);
            break;
        }
        if (F16(f, 0x2e) == 4 && F16(b, 0) == 0x33) {
            ARM7i_02F97A9C();
            if (F16(f, 0x30) != 0) {
                F16(FPTR(b, 0x1c), 4) = 12;
                F16(FPTR(b, 0x1c), 6) = F16(f, 0x30);
            } else {
                func_037c133c(0x30);
                F16(FPTR(b, 0x1c), 4) = 0;
                F16(FPTR(b, 0x1c), 6) = 0;
            }
            F16(b, 0) = 0x35;
            func_037c072c(2, 2);
        }
        break;
    default:
        if (F16(a, 12) == 1) {
            status = 13;
            send = 1;
        }
        break;
    }
reply:
    if (send) {
        pkt = ARM7i_02F9EBB0(f + 30, 0, status != 0 ? 1 : 0);
        if (pkt != 0) {
            F16(pkt, 0x2c) = F16(f, 0x2c);
            F16(pkt, 0x2e) = seq;
            F16(pkt, 0x30) = status;
            ARM7i_02F9DE60(pkt);
        }
    }
}
#pragma always_inline reset
#endif

#if ARM7I_FUNCTION == 0x02f91ce0
struct Mac02F91CE0 { u8 b[6]; };
struct Req02F91CE0 {
    u16 h0;
    u16 chans;
    u16 h4;
    u16 h6;
    u32 f8;
    u16 mode;
    u16 ssidlen;
    u16 h10;
    u8 ssid[32];
    u8 bssid[6];
};
struct St02F91CE0 {
    u16 h0;
    u16 h2;
    u32 f4;
    u32 chans;
    u8 mode;
    u8 bcast;
    u8 ssid[32];
    u16 ssidlen;
    u32 f30;
};
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern struct St02F91CE0 data_02fd10b0;
extern const struct Mac02F91CE0 data_02fca7d0;
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern u16* ARM7i_02F90940(void);
extern void ARM7i_02F909A4(u16* msg);
extern void ARM7i_02F90A38(u32 state);
extern int func_037c7798(const void* a, const void* b, u32 n);
extern void func_037c75d4(void* p, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int ARM7i_02FACE7C(u32 h, u32 a, u8 b, u8 len, u8* ssid);
extern u16 ARM7i_02F92028(u32 mask, u16 max, u16* out);
extern int ARM7i_02FACCB0(u32 h, u32 a, u32 band, u32 n, u16* list);
extern int ARM7i_02FAC8E0(u32 h, u32 a, u32 b, u32 c, u16 d, u16 e, u16 f, u8 g, u8 i);
extern int ARM7i_02FACD4C(u32 h, u32 v);
extern int ARM7i_02FACD98(u32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
#pragma always_inline on
static inline void Reply02F91CE0(u8* work)
{
    u16* msg;
    func_037c5794(work + 0x2298);
    msg = ARM7i_02F90940();
    if (msg) {
        msg[0] = 7;
        msg[1] = 3;
        ARM7i_02F909A4(msg);
    }
}
void ARM7i_02F91CE0(struct Req02F91CE0* req)
{
    u16 rates[32];
    u8 ssid[32];
    struct Mac02F91CE0 bcast;
    u8* work = data_02fced30;
    u8* ctx = FPTR(data_02fd0d30, 0x2d4);
    struct St02F91CE0* st = &data_02fd10b0;
    u32 h = F32(ctx, 0x28);
    u16* msg;
    u8 flags = 1;
    u32 band;
    int x;
    u16 n;
    bcast = data_02fca7d0;
    if (F16(ctx, 0x24) != 3 && F16(ctx, 0x24) != 4 && F16(ctx, 0x24) != 5) {
        Reply02F91CE0(work);
        func_037c57e8(work + 0x2298);
        return;
    }
    if (req->chans == 0) {
        Reply02F91CE0(work);
        func_037c57e8(work + 0x2298);
        return;
    }
    st->h0 = 0;
    st->f4 = req->f8;
    st->h2 = req->h4;
    st->chans = req->chans;
    st->mode = req->mode;
    if (func_037c7798(req->bssid, &bcast, 6) == 0)
        st->bcast = 1;
    else
        st->bcast = 0;
    if (req->ssidlen != 0) {
        if (ARM7i_02FACE7C(h, 0, 1, req->ssidlen, req->ssid) == 0)
            goto next;
        goto fail;
    }
    x = 0;
    func_037c75d4(ssid, 0, 32);
    if (req->mode == 1)
        x = 2;
    if (ARM7i_02FACE7C(h, 0, x, 0, ssid) != 0)
        goto fail;
next:
    n = ARM7i_02F92028(req->chans, 32, rates);
    if (st->chans & 0x3fff) {
        band = 2;
        if (st->chans & 0x7fc000)
            band = 3;
    } else if (st->chans & 0x7fc000) {
        band = 1;
    }
    if (ARM7i_02FACCB0(h, 0, band, (u8)n, rates) != 0)
        goto fail;
    if (req->mode == 1)
        flags |= 4;
    if (ARM7i_02FAC8E0(h, 0xffff, 0xffff, 0xffff, req->h6, req->h6, req->h6, 0, flags) != 0)
        goto fail;
    if (req->ssidlen != 0) {
        func_037c7668(req->ssid, st->ssid, req->ssidlen);
        st->ssidlen = req->ssidlen;
        st->f30 = req->h10;
    } else {
        func_037c75d4(st->ssid, 0, 32);
        st->ssidlen = 0;
        st->f30 = 0;
    }
    if (ARM7i_02FACD4C(h, 1) != 0)
        goto fail;
    if (ARM7i_02FACD98(h, 0, 0, 0, 20, 0) == 0)
        return;
fail:
    func_037c5794(work + 0x2298);
    ARM7i_02F90A38(7);
    msg = ARM7i_02F90940();
    if (msg) {
        msg[0] = 7;
        msg[1] = 9;
        *(u32*)(msg + 2) = st->chans;
        msg[5] = st->h0;
        ARM7i_02F909A4(msg);
    }
unlock:
    func_037c57e8(work + 0x2298);
}
#pragma always_inline reset
#endif

/* NEAR 0x02fa1380: 1304/1304 bytes; ROM spills the -1 sentinel to [sp+16] and keeps &data_0380fff4 in r7/frame in r8, here -1 stays in a register so callee-saved assignment differs throughout (~160 words) */
#if ARM7I_FUNCTION == 0x02fa1380
struct Sc02FA1380 { u16 frag : 4; u16 seq : 12; };
struct Key02FA1380 { u16 sa[3]; u16 da[3]; struct Sc02FA1380 sc; u16 pad; };
struct Defrag02FA1380 { u16 state; u16 fragsize; struct Key02FA1380 key; u8* buf; };
extern u8* data_0380fff4;
extern void ARM7i_CopyThreeHalfwords(u16* dst, u8* src);
extern int ARM7i_EqualThreeHalfwords(void* a, void* b);
extern void func_037c7460(void* src, void* dst, u32 n);
extern u8* func_037c0a00(u8* heap, u32 size);
extern void func_037c7358(u32 v);
extern void ARM7i_02F97F2C(u32 v);
extern void func_037c0a98(u8* list, u8* node);
extern void func_037c0b18(u8* heap, u8* list, u8* node);
extern void func_037c072c(u32 a, u32 b);
#define SC(p) (*(struct Sc02FA1380*)(p))
void ARM7i_02FA1380(void)
{
    u8* q = data_0380fff4 + 0x17c;
    u8* frame = FPTR(q, 0x6c);
    struct Key02FA1380 key;
    struct Defrag02FA1380* tab;
    struct Defrag02FA1380* e;
    u8* buf;
    u16 fc;
    u32 i;
    int slot;
    int n;
    u32 len;
    int off;
    u32 total;
    if (frame == (u8*)-1)
        return;
    if (F16(data_0380fff4, 0x34c) != 0x40)
        goto out;
    if (F16(frame, 0x20) > 0x5fc)
        goto out;
    fc = F16(frame, 0x24);
    if (fc & 0x100) {
        ARM7i_CopyThreeHalfwords(key.sa, frame + 0x34);
        if (fc & 0x200)
            goto out;
        ARM7i_CopyThreeHalfwords(key.da, frame + 0x2e);
    } else {
        ARM7i_CopyThreeHalfwords(key.sa, frame + 0x28);
        if (fc & 0x200)
            ARM7i_CopyThreeHalfwords(key.da, frame + 0x34);
        else
            ARM7i_CopyThreeHalfwords(key.da, frame + 0x2e);
    }
    key.sc = SC(frame + 0x3a);
    if ((fc & 0x400) && SC(frame + 0x3a).frag == 0) {
        tab = (struct Defrag02FA1380*)(data_0380fff4 + 0x4e8);
        slot = -1;
        for (i = 0; i < 3; i++) {
            e = &tab[i];
            if (tab[i].state != 0) {
                if (ARM7i_EqualThreeHalfwords(e->key.sa, key.sa) && ARM7i_EqualThreeHalfwords(e->key.da, key.da) && key.sc.seq == e->key.sc.seq) {
                    n = (F16(frame, 0x18) & 0xf0) / 16;
                    len = n - e->key.sc.frag;
                    if (len == 0 || (len & 0x80000000))
                        goto out;
                    buf = tab[i].buf;
                    len = F16(frame, 0x20) - F16(buf, 0x20) - 24;
                    if (len == 0 || (len & 0x80000000))
                        goto out;
                    func_037c7460(frame + 0x3c + F16(buf, 0x20), buf + 0x3c + F16(buf, 0x20), len);
                    F16(buf, 0x20) += len;
                    e->key.sc.frag = n;
                    F32(data_0380fff4, 0x564) += n;
                    goto out;
                }
            } else {
                slot = i;
            }
        }
        if (slot == -1)
            goto out;
        buf = func_037c0a00(data_0380fff4 + 0x188, 0x622);
        if (buf != 0) {
            e = &tab[slot];
            func_037c7460(&key, &e->key, 16);
            tab[slot].state = 5;
            tab[slot].buf = buf;
            func_037c7460(frame + 0x18, buf + 0x18, F16(frame, 0x20) + 12);
            func_037c7358(F32(data_0380fff4, 0x30c));
            total = (F16(buf, 0x18) & 0xf0) / 16;
            e->key.sc.frag = total;
            F32(data_0380fff4, 0x564) += total;
            F16(buf, 0x20) = F16(frame, 0x20) - 24;
            tab[slot].fragsize = F16(buf, 0x20) / total;
        } else {
            ARM7i_02F97F2C(4);
        }
        goto out;
    } else {
        u8* w = data_0380fff4;
        F16(frame, 0x20) -= 24;
        tab = (struct Defrag02FA1380*)(w + 0x4e8);
        for (i = 0; i < 3; i++) {
            e = &tab[i];
            if (tab[i].state == 0)
                continue;
            if (!ARM7i_EqualThreeHalfwords(e->key.sa, key.sa))
                continue;
            if (!ARM7i_EqualThreeHalfwords(e->key.da, key.da))
                continue;
            if (key.sc.seq != e->key.sc.seq)
                continue;
            n = *(u16*)&tab[i].key.sc - *(u16*)&key.sc;
            if (n & 0x80000000)
                goto out;
            off = n * tab[i].fragsize;
            len = F16(frame, 0x20) - off;
            if (len == 0 || (len & 0x80000000))
                goto out;
            break;
        }
        if (i == 3)
            goto out;
        buf = tab[i].buf + 0x10;
        total = F16(buf, 0x10) + len;
        if (total > 0x5e4) {
            func_037c0a98(w + 0x188, buf - 0x10);
            tab[i].state = 0;
            goto out;
        }
        func_037c7460(frame + 0x3c + off, buf + 0x2c + F16(buf, 0x10), len + 1);
        F16(buf, 0x10) = total;
        e = &tab[i];
        {
            int m = (F16(frame, 0x18) & 0xf0) / 16;
            e->key.sc.frag = (u16)(m - n) + e->key.sc.frag;
            F32(data_0380fff4, 0x564) += m;
        }
        if (F16(frame, 0x18) & 0x100)
            goto out;
        e->state = 0;
        F16(buf, 8) = (F16(buf, 8) & ~0xf0) + 0x10;
        F16(buf, 0x10) += 24;
        n = F16(buf, 8) & 0xf;
        if (n != 0) {
            if (n == 8) {
                func_037c0b18(w + 0x188, w + 0x1c4, buf - 0x10);
                func_037c072c(2, 6);
            } else {
                func_037c0a98(w + 0x188, buf - 0x10);
            }
        } else {
            func_037c0b18(w + 0x188, w + 0x1dc, buf - 0x10);
            func_037c072c(1, 7);
        }
    }
out:
    func_037c0a98(q + 0x6c, frame);
    if (F16(q, 0x74) != 0)
        func_037c072c(2, 9);
}
#endif

#if ARM7I_FUNCTION == 0x02fb33ac
struct Walk02FB33AC { u8 pad[0x4c0]; int depth; u32 total; u8 pad4c8[8]; u32 recount; };
struct Stat02FB33AC { u32 verbose; u32 repair; u8 pad8[8]; u32 files; u32 hidden; u32 directories; };
extern struct Walk02FB33AC data_02fd610c;
extern struct Stat02FB33AC data_02fd410c;
extern u8 data_02fd63a4[];
extern u8 data_02fd63be[];
extern void ARM7i_Print_02FB5200(u32 msg, u8* path, int level);
extern int ARM7i_02FB8124(void* dir, int remove);
extern void ARM7i_Free_02FB95E0(u8* p);
extern u32 ARM7i_GetWord14_02FB96C4(u8* dir);
extern int ARM7I_02FB3730(u8* obj, u8* path);
extern u8* ARM7i_02FB8780(u8* ent, u8* dir, u32 a, u32 b, u32 c);
extern void ARM7i_02FBAFD8(u8* dst, u8* name, u8* ext);
extern u8* ARM7i_02FB551C(u8* dst, u8* dir, u8* name);
extern int ARM7i_IsDot_02FB802C(u8* name, u8* ext);
extern int ARM7i_IsDotDot_02FB8070(u8* name, u8* ext);

int ARM7I_02FB33AC(u8* path)
{
    u8 sub[0x20c];
    u8* ent;
    u8* h;
    u8* filename;
    u8* dir;
    if (data_02fd610c.depth > 16) {
        if (data_02fd410c.verbose)
            ARM7i_Print_02FB5200(0xf4, path, 1);
        return 0;
    }
    data_02fd610c.depth++;
    if (data_02fd610c.recount != 0) {
        h = ARM7I_02FB8558(path);
        if (h == 0) {
            if (data_02fd410c.verbose)
                ARM7i_Print_02FB5200(0xf5, path, 1);
            return 0;
        }
        data_02fd610c.total += ARM7i_02FB8124(h, data_02fd410c.repair);
        ARM7i_Free_02FB95E0(h);
    }
    dir = ARM7I_02FB8558(path);
    if (dir == 0) {
        if (data_02fd410c.verbose)
            ARM7i_Print_02FB5200(0xf6, path, 1);
        return 0;
    }
    if (data_02fd410c.verbose && data_02fd610c.recount)
        ARM7i_Print_02FB5200(100, path, 1);
    if (ARM7i_GetWord14_02FB96C4(dir) == 0)
        data_02fd410c.directories++;
    if (ARM7I_02FB3730(dir, path) == 0) {
        ARM7i_Free_02FB95E0(dir);
        if (data_02fd410c.verbose)
            ARM7i_Print_02FB5200(0xf7, path, 1);
        return 0;
    }
    ent = ARM7i_02FB8780(0, dir, 0, 0, 2);
    if (ent != 0) {
        do {
            if (!(FPTR(ent, 4)[11] & 0x18)) {
                ARM7i_02FBAFD8(data_02fd63a4, FPTR(ent, 4), FPTR(ent, 4) + 8);
                filename = data_02fd63be;
                ARM7i_02FB551C(filename, path, data_02fd63a4);
                if (data_02fd410c.verbose && data_02fd610c.recount)
                    ARM7i_Print_02FB5200(0xf8, filename, 1);
                if (FPTR(ent, 4)[11] & 2)
                    data_02fd410c.hidden++;
                else
                    data_02fd410c.files++;
                if (ARM7I_02FB3730(ent, filename) == 0) {
                    ARM7i_Free_02FB95E0(ent);
                    ARM7i_Free_02FB95E0(dir);
                    if (data_02fd410c.verbose)
                        ARM7i_Print_02FB5200(0xf9, filename, 1);
                    return 0;
                }
            }
        } while (ARM7i_02FB8780(ent, dir, 0, 0, 2) != 0);
        ARM7i_Free_02FB95E0(ent);
    }
    ARM7i_Free_02FB95E0(dir);
    dir = ARM7I_02FB8558(path);
    if (dir == 0) {
        if (data_02fd410c.verbose)
            ARM7i_Print_02FB5200(0xfa, path, 1);
        return 0;
    }
    ent = ARM7i_02FB8780(0, dir, 0, 0, 2);
    if (ent != 0) {
        do {
            if ((FPTR(ent, 4)[11] & 0x10) && !ARM7i_IsDot_02FB802C(FPTR(ent, 4), FPTR(ent, 4) + 8) && !ARM7i_IsDotDot_02FB8070(FPTR(ent, 4), FPTR(ent, 4) + 8)) {
                ARM7i_02FBAFD8(data_02fd63a4, FPTR(ent, 4), FPTR(ent, 4) + 8);
                ARM7i_02FB551C(sub, path, data_02fd63a4);
                if (ARM7I_02FB33AC(sub) == 0) {
                    ARM7i_Free_02FB95E0(dir);
                    ARM7i_Free_02FB95E0(ent);
                    return 0;
                }
            }
        } while (ARM7i_02FB8780(ent, dir, 0, 0, 2) != 0);
        ARM7i_Free_02FB95E0(ent);
    }
    ARM7i_Free_02FB95E0(dir);
    data_02fd610c.depth--;
    return 1;
}
#endif

/* NEAR 0x02fbdbdc: 840/840 bytes; identical modulo a 6-register rotation (ROM r4=idx r5=e r6=flags r7=blk r8=dev sb=cache) plus one cmp operand order in the hash-tag check */
#if ARM7I_FUNCTION == 0x02fbdbdc
struct Ent02FBDBDC {
    struct Ent02FBDBDC* next;
    struct Ent02FBDBDC* prev;
    struct Ent02FBDBDC* hnext;
    u32 state;
    u32 blk;
    u8 data[4];
};
struct Lru02FBDBDC {
    u32 hits;
    u32 found;
    u32 loads;
    u32 flushes;
    struct Ent02FBDBDC* used;
    struct Ent02FBDBDC* dirty;
    struct Ent02FBDBDC* free;
    u8 pad1c[0x14];
    u32 mask;
    u32* tags;
    u8** ptrs;
    struct Ent02FBDBDC** chains;
};
struct Cache02FBDBDC { u8 buf[0x400]; struct Lru02FBDBDC lru; };
extern struct Ent02FBDBDC* ARM7i_02FBE038(struct Lru02FBDBDC* lru, u32 blk);
extern void ARM7i_Requeue_02FBE06C(struct Lru02FBDBDC* lru, struct Ent02FBDBDC* e);
extern void ARM7i_02FBE0C8(struct Lru02FBDBDC* lru);
extern int ARM7i_02FBD2D0(u8* dev, struct Ent02FBDBDC* e, int copy);
extern int ARM7i_02FBE40C(void);
extern void ARM7i_Set_02FBE3F0(u32 code);
extern int ARM7i_02FB6EBC(u32 drv, u32 blk, u8* buf, u32 n, u32 flag);
u8* ARM7i_02FBDBDC(u8* dev, u32 blk, u32 flags)
{
    struct Cache02FBDBDC* c = (struct Cache02FBDBDC*)(dev + 0x128);
    u32 idx = blk & c->lru.mask;
    u32 tag = c->lru.tags[idx];
    struct Ent02FBDBDC* e;
    struct Ent02FBDBDC* p;
    u32 t;
    u32 i;
    if ((tag & 0x0fffffff) == blk) {
        c->lru.hits++;
        if (flags)
            c->lru.tags[idx] |= flags;
        return c->lru.ptrs[idx];
    }
    if ((tag & 0xc0000000) == 0x80000000) {
        e = ARM7i_02FBE038(&c->lru, tag & 0x0fffffff);
        if (e)
            ARM7i_Requeue_02FBE06C(&c->lru, e);
        c->lru.tags[idx] = 0;
    }
    e = ARM7i_02FBE038(&c->lru, blk);
    if (e) {
        c->lru.found++;
        if (e->state == 2)
            blk |= 0x40000000;
        if (flags)
            blk |= flags;
        c->lru.tags[idx] = blk;
        c->lru.ptrs[idx] = e->data;
        return e->data;
    }
    if (c->lru.free == 0) {
        ARM7i_02FBE0C8(&c->lru);
        e = c->lru.used;
        if (e == 0) {
            e = c->lru.dirty;
            while (e != 0 && e->next != 0)
                e = e->next;
            if (e != 0) {
                c->lru.flushes++;
                if (ARM7i_02FBD2D0(dev, e, 0) == 0) {
                fail:
                    if (ARM7i_02FBE40C() == 0)
                        ARM7i_Set_02FBE3F0(0x49);
                    return 0;
                }
                if (dev[0x62] >= 2 && ARM7i_02FBD2D0(dev, e, 1) == 0)
                    goto fail;
                if (e->next)
                    e->next->prev = e->prev;
                if (e->prev)
                    e->prev->next = e->next;
                if (e == c->lru.dirty)
                    c->lru.dirty = e->next;
                c->lru.flushes++;
            }
        } else {
            while (e != 0 && e->next != 0)
                e = e->next;
            if (e != 0) {
                if (e->next)
                    e->next->prev = e->prev;
                if (e->prev)
                    e->prev->next = e->next;
                if (e == c->lru.used)
                    c->lru.used = e->next;
            }
        }
        if (e != 0) {
            t = e->blk;
            i = t & c->lru.mask;
            if ((c->lru.tags[i] & 0x0fffffff) == t)
                c->lru.tags[i] = 0;
            p = c->lru.chains[i];
            if (e == p) {
                c->lru.chains[i] = e->hnext;
            } else {
                while (p != 0) {
                    if (p->hnext == e) {
                        p->hnext = e->hnext;
                        break;
                    }
                    p = p->hnext;
                }
            }
            e->next = c->lru.free;
            c->lru.free = e;
        }
    } else {
        c->lru.loads++;
    }
    e = c->lru.free;
    if (e == 0) {
        ARM7i_Set_02FBE3F0(0x70);
        return 0;
    }
    if (ARM7i_02FB6EBC(F32(dev, 0x34), blk, e->data, 1, 0) != 0) {
    c->lru.loads++;
    c->lru.free = e->next;
    e->state = 3;
    e->blk = blk;
    if (c->lru.used)
        c->lru.used->prev = e;
    e->prev = 0;
    e->next = c->lru.used;
    c->lru.used = e;
    e->hnext = c->lru.chains[idx];
    c->lru.chains[idx] = e;
    if (flags)
        blk |= flags;
    c->lru.tags[idx] = blk;
    c->lru.ptrs[idx] = e->data;
    return e->data;
    }
    if (ARM7i_02FBE40C() == 0)
        ARM7i_Set_02FBE3F0(0x47);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03043748
#define IME (*(vu16*)0x04000208)
static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }
struct Ctx03043748 {
    u8 pad0[0x30];
    s16 h30;
    s16 h32;
    vu32 f34;
    u32 f38;
};
struct Cur03043748 { u8* a; u8* b; struct Ctx03043748* ctx; };
struct St03043748 { u32 f0; vu32 f4; u32 f8; u32 fc; u32 f10; u8 pad14[0x18]; vu32 f2c; u32 f30; u32 f34; };
extern struct St03043748 data_02fdd2a0;
extern struct Cur03043748 data_02fcc1c4;
extern u32 data_037fc4b0;
extern u32 data_037fc4b4;
extern vu32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u16 data_02fe1606;
extern u8 data_02fdd304[];
extern u16 ARM7i_DisableIme_02FC1268(void);
extern void func_037c56fc(void* q, u32 a, u32 b);
extern void ARM7i_Set4808_02FC4AB8(u32 v);
extern int ARM7i_02FC2374(u32 cmd);
extern void ARM7i_SetBits34_02FC4AEC(u32 bits);
extern void ARM7i_02FC3208(int n);
extern void ARM7i_Call_02FC464C(void);
extern void ARM7i_02FC21E0(u32 v);
extern void func_037c74e0(vu32* src, vu32* dst, u32 n);
extern void func_037c7580(u32 src, vu32* dst, u32 n);
extern void ARM7i_03043C7C(u32 t);
extern void ARM7i_02FC30E8(int n);
extern void func_037c55cc(void* q, u32 a, u32 b);
extern void ARM7i_Setup4804_02FC43FC(void);
extern void ARM7i_02FC49BC(u32 cmd, u32 a, u32 b);
extern void func_02fc2288(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
u32 ARM7i_03043748(u32 buf, u32 count, u32 timeout)
{
    u16 ime;
    u32 cmd;
    int r;
    u32 i;
    struct Ctx03043748* ctx;
    ime = ARM7i_DisableIme_02FC1268();
    data_037fc4b4 = buf;
    data_02fdd2a0.f2c = 0;
    if (data_02fdd2a0.f10 == 0) {
        data_02fcc1c4.ctx->f34 = 0;
        data_037fc4b0 = count;
        data_037fc4b8 = count;
        func_037c56fc(data_02fdd304, 0, 0);
    }
    ARM7i_Set4808_02FC4AB8(data_037fc4b8);
    SetIme(ime);
    if (data_02fe1606 == 0)
        cmd = 0x400;
    else if (data_02fe1606 == 1)
        cmd = 0x401;
    r = ARM7i_02FC2374(cmd);
    if (r != 1)
        data_02fcc1c4.ctx->f34 &= ~0x40;
    else
        ARM7i_SetBits34_02FC4AEC(0x40);
    if (r != 0) {
        ARM7i_02FC3208(0);
        return 0x40;
    }
    ARM7i_Call_02FC464C();
    ARM7i_02FC21E0(4000);
    if (*(vu16*)0x04004900 & 2) {
        if (data_02fdd2a0.f8 != 0) {
            data_037fc4b8--;
            for (i = 0; i < data_037fc4bc >> 6; i++) {
                ctx = data_02fcc1c4.ctx;
                while ((*(vu32*)0x04004400 & 0x3e0) < 0x200) {
                    if (ctx->f34 & 0x180)
                        goto done;
                }
                func_037c74e0((vu32*)0x0400440c, (vu32*)0x0400490c, 64);
            }
        } else {
            data_037fc4b8--;
            func_037c7580(data_037fc4b4, (vu32*)0x0400490c, data_037fc4bc);
            if (!(data_02fdd2a0.f34 & 0x40))
                data_037fc4b4 += 0x200;
        }
    }
    data_02fdd2a0.f4 = 1;
    if (data_037fc4b8 == 0) {
        if (data_02fcc1c4.ctx->h30)
            ARM7i_03043C7C(timeout);
        else
            ARM7i_03043C7C(timeout * data_037fc4bc);
        ARM7i_02FC30E8(0);
    } else {
        if (data_02fcc1c4.ctx->h30)
            ARM7i_03043C7C(timeout);
        else
            ARM7i_03043C7C(timeout * data_037fc4bc);
    }
    func_037c55cc(data_02fdd304, 0, 1);
    data_02fdd2a0.f4 = 0;
    ctx = data_02fcc1c4.ctx;
    while (data_02fdd2a0.f2c == 0 && ctx->f34 == 0)
        ;
    if (ctx->f34 != 0) {
        func_02fc2288();
    } else {
        ARM7i_Setup4804_02FC43FC();
        ARM7i_02FC49BC(0xf9ff0008, 0, 0);
        if (((data_02fcc1c4.ctx->f38 & 0x1e00) >> 1) != 0x400) {
            ARM7i_SetBits34_02FC4AEC(0x800);
            func_02fc2288();
        }
    }
done:
    ARM7i_Call67BC_02FC2258();
    ime = ARM7i_DisableIme_02FC1268();
    data_037fc4b8 = 0;
    SetIme(ime);
    ARM7i_Clear4824Bit8_02FC4664();
    return data_02fcc1c4.ctx->f34;
}
#endif

struct Bpb02FB9910 {
    u8 oem[8];
    u8 b8;
    u8 spc;
    u16 reserved;
    u8 nfats;
    u8 pad0d[3];
    u32 f10;
    u32 hidden;
    u16 h18;
    u8 media;
    u8 pad1b;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u8 drive;
    u8 pad23;
    u32 serial;
    u8 label[12];
};
#if ARM7I_FUNCTION == 0x02fb9e28
extern int ARM7i_02FB6BBC(int drive);
extern int ARM7i_02FBD434(void);
extern void ARM7i_Release_02FBD48C(u32 *block);
extern u8 *ARM7i_FillBytes(u8 *dst, u8 c, u32 size);
extern void ARM7i_02FB53AC(u8 *dst, const u8 *src, int size);
extern u8 *ARM7i_WriteLittle16(u8 *dst, int value);
extern u8 *ARM7i_WriteLittle32(u8 *dst, u32 value);
extern int ARM7i_Set_02FBE3F0(u32 error);
extern int ARM7i_02FB6F84(u32 drive, u32 sector, u32 src, void *count, int flags);

int ARM7I_02FB9E28(int drive, struct Bpb02FB9910 *g, int flags)
{
    u8 *block, *bytes;
    u32 sector;
    u32 total, clusters;
    u16 i;
    u16 j;
    int bits;
    u32 start;
    if (flags)
        ARM7i_02FB6BBC(drive);
    int result = 0;
    block = (u8 *)ARM7i_02FBD434();
    if (!block)
        return 0;
    sector = (u32)block + 0x1c;
    bytes = (u8 *)sector;
    ARM7i_FillBytes(bytes, 0, 512);
    bytes[0] = 0xe9;
    bytes[1] = 0;
    bytes[2] = 0;
    ARM7i_02FB53AC(bytes + 3, g->oem, 8);
    ARM7i_WriteLittle16(bytes + 11, 512);
    bytes[13] = g->spc;
    ARM7i_WriteLittle16(bytes + 14, g->reserved);
    ARM7i_WriteLittle16(bytes + 17, g->h18);
    start = (u32)g->h20;
    start *= g->h1c;
    total = start * g->h1e - g->hidden;
    ARM7i_WriteLittle16(bytes + 19, total > 0xffff ? 0 : (u16)total);
    bytes[21] = g->media;
    ARM7i_WriteLittle16(bytes + 24, g->h1c);
    ARM7i_WriteLittle16(bytes + 26, g->h1e);
    ARM7i_WriteLittle32(bytes + 28, g->hidden);
    bytes[16] = g->nfats;
    ARM7i_WriteLittle16(bytes + 22, (u16)g->f10);
    if (total > 0xffff)
        ARM7i_WriteLittle32(bytes + 32, total);
    else
        ARM7i_WriteLittle32(bytes + 32, 0);
    bytes[36] = g->drive;
    bytes[38] = 0x29;
    ARM7i_WriteLittle32(bytes + 39, g->serial);
    ARM7i_02FB53AC(bytes + 43, g->label, 11);
    ARM7i_WriteLittle16(bytes + 510, 0xaa55);
    clusters = total - g->nfats * g->f10 - g->reserved;
    total = g->h18;
    clusters = (clusters - (total >> 4)) / g->spc;
    if (clusters > 0xffff) {
        ARM7i_Set_02FBE3F0(9);
        goto done;
    }
    bits = 0xff7 > (u16)clusters ? 3 : 4;
    if ((int)(clusters * bits) > (int)(g->f10 << 10)) {
        ARM7i_Set_02FBE3F0(9);
        goto done;
    }
    if ((int)total % 16) {
        ARM7i_Set_02FBE3F0(9);
        goto done;
    }
    if (!ARM7i_02FB6F84(drive, g->hidden, sector, (void *)1, flags))
        goto done;
    for (i = 0; i < g->nfats; i++) {
        ARM7i_FillBytes(bytes, 0, 512);
        bytes[0] = g->media;
        bytes[1] = 0xff;
        bytes[2] = 0xff;
        if (bits == 4)
            bytes[3] = 0xff;
        start = g->hidden + g->reserved + i * g->f10;
        for (j = 0; j < g->f10; j++) {
            if (!ARM7i_02FB6F84(drive, start, sector, (void *)1, flags))
                goto done;
            start++;
            ARM7i_FillBytes(bytes, 0, 512);
        }
    }
    start = g->hidden + g->reserved + g->nfats * g->f10;
    ARM7i_FillBytes(bytes, 0, 512);
    for (i = 0; i < (int)((u32)g->h18 >> 4); i++) {
        if (!ARM7i_02FB6F84(drive, start, sector, (void *)1, flags))
            goto done;
        start++;
    }
    result = 1;
done:
    ARM7i_Release_02FBD48C((u32 *)block);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9910
struct Geo02FB9910 { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; struct Bpb02FB9910 bpb; };
extern u8* data_02fdcd00;
extern void ARM7i_Set_02FBE3F0(u32 code);
extern int ARM7i_Open_02FB5478(u8* path);
extern u8* ARM7i_02FB288C(int idx);
extern void ARM7i_02FB2910(int idx);
extern int func_02fb9e28(int idx, struct Bpb02FB9910* bpb, int flag);
extern int func_02fba3d4(int idx, struct Bpb02FB9910* bpb, int flag);
extern int func_02fb2558(int idx, u8* v);
extern void ARM7i_Geometry_02FB9C54(u32 size, int* perCluster, int* rootEntries);
extern u16 ARM7i_02FB9BBC(u32 base, u32 shift, u32 count, u32 flag, u32 total, u32* type);
extern u8* ARM7i_LookupB938_02FB9CF8(u32 id);
extern int ARM7i_StrCopy_02FB5370(u8* dst, u8* src);
int ARM7i_02FB9910(u8* path, struct Geo02FB9910* geo)
{
    struct Bpb02FB9910 bpb;
    int root;
    int spc;
    u32 type;
    u8* v;
    int flag = 1;
    int idx;
    u32 total = 0;
    u16 heads = 0;
    int r;
    u16 rsv;
    if (data_02fdcd00 == 0)
        return 0;
    ARM7i_Set_02FBE3F0(0);
    idx = ARM7i_Open_02FB5478(path);
    if (idx < 0 || geo == 0) {
        ARM7i_Set_02FBE3F0(11);
        return 0;
    }
    v = ARM7i_02FB288C(idx);
    if (v == 0 || !(F32(v, 0x4b0) & 1)) {
        ARM7i_Set_02FBE3F0(11);
        return 0;
    }
    ARM7i_02FB2910(idx);
    if (geo->f10 != 0) {
        if (geo->bpb.h20 * geo->bpb.h1e * geo->bpb.h1c / geo->bpb.spc > 0xffff)
            return func_02fba3d4(idx, &geo->bpb, flag);
        return func_02fb9e28(idx, &geo->bpb, flag);
    }
    r = 0;
    if (F32(v, 0x4b0) & 2) {
        r = func_02fb2558(idx, v);
        if (r == 0) {
            total = F32(v, 0x90);
            heads = total / (geo->f0 * geo->f8);
            flag = 0;
        } else if (r != -2 || F32(v, 0x4b4) != 0) {
            return 0;
        }
    }
    if (!(F32(v, 0x4b0) & 2) || r == -2) {
        total = geo->f4 * geo->f0;
        total *= geo->f8;
        heads = geo->f4;
        flag = 1;
    }
    ARM7i_Geometry_02FB9C54(total, &spc, &root);
    if (spc == -1) {
        ARM7i_Set_02FBE3F0(54);
        return 0;
    }
    rsv = ARM7i_02FB9BBC(1, (u16)spc, 2, (u16)(root / 16), total, &type);
    ARM7i_StrCopy_02FB5370(bpb.oem, ARM7i_LookupB938_02FB9CF8(0x6a));
    bpb.drive = idx;
    bpb.serial = 0x12345678;
    ARM7i_StrCopy_02FB5370(bpb.label, ARM7i_LookupB938_02FB9CF8(0x69));
    bpb.spc = spc;
    bpb.nfats = 2;
    bpb.h1c = geo->f8;
    bpb.h1e = geo->f0;
    bpb.h20 = heads;
    if (type == 8) {
        bpb.reserved = 32;
        if (F32(v, 0x4b0) & 2)
            bpb.hidden = F32(v, 0x8c);
        else
            bpb.hidden = 0;
        bpb.f10 = 0;
        bpb.h18 = 0;
        bpb.media = 0xf8;
        return func_02fba3d4(idx, &bpb, flag);
    }
    if (F32(v, 0x4b0) & 2)
        bpb.hidden = F32(v, 0x8c);
    else
        bpb.hidden = 0;
    bpb.reserved = 1;
    bpb.f10 = rsv;
    bpb.h18 = root;
    bpb.media = 0xf8;
    return func_02fb9e28(idx, &bpb, flag);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc97c
extern u8* data_02fdcd00;
extern void ARM7i_Set_02FBE3F0(u32 code);
extern int ARM7i_LockPath_02FB6A34(u8* path);
extern u8* ARM7i_02FB28C0(int vol);
extern int ARM7i_02FB7BF0(u8* dir, u8* base, u8* name, u8* path);
extern int ARM7i_IsDot_02FB802C(u8* base, u8* name);
extern int ARM7i_IsDotDot_02FB8070(u8* base, u8* name);
extern int ARM7i_Test_02FB9698(u8* obj);
extern u8* ARM7i_02FB8780(u8* ent, u8* dir, u8* base, u8* name, u32 mode);
extern u32 ARM7i_02FBE40C(void);
extern int func_02fb8de0(u8* ent);
extern void ARM7i_Free_02FB95E0(u8* p);
extern int ARM7i_Unlock_02FB6B70(int vol);
int ARM7i_02FBC97C(u8* path)
{
    u8 name[8];
    u8* dir;
    u8* ent;
    u8* sub;
    int ret;
    u8* v;
    u32 err;
    int vol;
    if (data_02fdcd00 == 0)
        return 0;
    sub = 0;
    dir = 0;
    ent = 0;
    ARM7i_Set_02FBE3F0(0);
    ret = 0;
    err = 0;
    vol = ARM7i_LockPath_02FB6A34(path);
    if (vol < 0)
        return 0;
    v = ARM7i_02FB28C0(vol);
    if (ARM7i_02FB7BF0(v + 0x98, v + 0x2a4, name, path) == 0) {
        err = 10;
        goto out;
    }
    if (ARM7i_IsDot_02FB802C(v + 0x2a4, name) || ARM7i_IsDotDot_02FB8070(v + 0x2a4, name)) {
        err = 1;
        goto out;
    }
    dir = ARM7I_02FB8558(v + 0x98);
    if (dir == 0)
        goto out;
    if (ARM7i_Test_02FB9698(dir) == 0) {
        err = 1;
        goto out;
    }
    ent = ARM7i_02FB8780(0, dir, v + 0x2a4, name, 0);
    if (ent == 0)
        goto out;
    if (ARM7i_Test_02FB9698(ent) == 0 || (s32)F32(FPTR(ent, 4), 0x24) > 1 || (FPTR(ent, 4)[11] & 1) != 0) {
        err = 1;
        goto out;
    }
    sub = ARM7i_02FB8780(0, ent, 0, 0, 2);
    if (sub != 0) {
        do {
            if (!ARM7i_IsDot_02FB802C(FPTR(sub, 4), FPTR(sub, 4) + 8) && !ARM7i_IsDotDot_02FB8070(FPTR(sub, 4), FPTR(sub, 4) + 8)) {
                err = 1;
                ret = 0;
                goto out;
            }
        } while (ARM7i_02FB8780(sub, ent, 0, 0, 2) != 0);
    }
    err = ARM7i_02FBE40C();
    if (err == 0 || err == 6) {
        err = 0;
        ARM7i_Set_02FBE3F0(err);
        ret = func_02fb8de0(ent);
    } else if (err == 101) {
        err = 0;
        func_02fb8de0(ent);
        ret = err;
    } else {
        ret = 0;
    }
out:
    if (sub)
        ARM7i_Free_02FB95E0(sub);
    if (ent)
        ARM7i_Free_02FB95E0(ent);
    if (dir)
        ARM7i_Free_02FB95E0(dir);
    if (err)
        ARM7i_Set_02FBE3F0(err);
    if (v != 0 && F32(v, 0x4d0) != 0)
        ((void (*)(int, int, int))F32(v, 0x4d0))(vol, 7, 0);
    if (ARM7i_Unlock_02FB6B70(vol) == 0)
        ret = 0;
    return ret;
}
#endif

/* NEAR 0x02fb606c: 668/648 bytes; ROM keeps the return flag in r7 and recomputes off>>shift after ARM7i_ReadSplitIndex, here the flag is spilled and the shift result kept in a callee-saved register */
#if ARM7I_FUNCTION == 0x02fb606c
struct Ops02FB606C { u8 pad[0x1c]; u32 (*walk)(u8* vol, u32 cl, u32* next, u32 n, u32* end); };
struct Open02FB606C { u8* vol; u8* ent; };
struct File02FB606C {
    struct Open02FB606C* open;
    u32 f4;
    u32 pos;
    u32 cluster;
    u32 sector;
    u8 pad14[8];
    u32 atend;
    u32 f20;
    u32 f24;
    u32 f28;
};
extern int func_02fbf820(struct File02FB606C* f, u32 off, u32* out);
extern void func_02fbf898(struct File02FB606C* f, u32 off, u32 a, u32 b, u32* c);
extern void func_037c70d4(void);
extern u32 ARM7i_ReadSplitIndex(u8* vol, u8* ent);
extern u32 ARM7i_02FB29DC(u8* vol, u32 cl);
extern void ARM7i_Set_02FBE3F0(u32 code);
int ARM7i_02FB606C(struct File02FB606C* f, u32 off, u32* out, int whence)
{
    u8* vol = f->open->vol;
    u32 err = 0;
    int ret;
    u32 atend;
    u32 cl;
    u32 n;
    u32 r;
    u32 next;
    u32 end;
    u32 size;
    if (F32(f->open->ent, 0x1c) == 0) {
        *out = 0;
        ret = 1;
        goto done;
    }
    *out = f->pos;
    ret = 0;
    if (whence == 0) {
    } else if (whence == 1) {
        off = f->pos + off;
        if (off < f->pos)
            off = 0xffffffff;
    } else if (whence == 3) {
        if (f->pos >= off) {
            off = f->pos - off;
        } else {
            err = 9;
            goto done;
        }
    } else if (whence == 2) {
        if (F32(f->open->ent, 0x1c) >= off) {
            off = F32(f->open->ent, 0x1c) - off;
        } else {
            err = 9;
            goto done;
        }
    } else {
        err = 9;
        goto done;
    }
    size = F32(f->open->ent, 0x1c);
    if (off > size) {
        err = 9;
        goto done;
    }
    if (off == size) {
        u32 a;
        off = size;
        a = (size + F32(vol, 0x24)) & ~F32(vol, 0x24);
        if (a < size)
            a = -1;
        atend = (size >= a) ? 1 : 0;
    } else {
        atend = 0;
    }
    n = F32(vol, 0x5c) + 9;
    if (f->f28 != 0) {
        if (func_02fbf820(f, off, &next) != 0)
            goto set;
        if (off < f->pos) {
            func_02fbf898(f, off, f->f28, f->f24, &f->f20);
            if (func_02fbf820(f, off, &next) == 0)
                func_037c70d4();
            goto set;
        }
    }
    cl = f->cluster;
    if (off >= f->pos) {
        if ((off >> n) >= (f->pos >> n))
            n = (off >> n) - (f->pos >> n);
        else
            n = 0;
    } else if ((off >> n) == (f->pos >> n)) {
        n = 0;
    } else {
        cl = ARM7i_ReadSplitIndex(vol, f->open->ent);
        n = off >> n;
    }
    next = cl;
    ret = 0;
    while (n != 0) {
        end = 0;
        r = ((struct Ops02FB606C*)FPTR(vol, 0x570))->walk(vol, cl, &next, n, &end);
        if (r == 0)
            goto done;
        if (atend == 0 && cl == next) {
            err = 101;
            goto done;
        }
        n -= r;
        if (n != 0 && end != 0) {
            err = 101;
            ret = 0;
            goto done;
        }
        cl = next;
    }
set:
    f->cluster = next;
    f->sector = ARM7i_02FB29DC(vol, next);
    f->pos = off;
    f->atend = atend;
    *out = off;
    ret = 1;
done:
    if (err != 0)
        ARM7i_Set_02FBE3F0(err);
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02f9cd40
typedef unsigned long long u64;
struct List02F9CD40 { u8* head; u32 f4; u16 count; u16 pad; };
struct Txq02F9CD40 { u16 busy; u16 sent; u16 dropped; u16 pad; u8* desc; u8* frame; void (*done)(u8* frame, int ok); };
extern u8* data_0380fff4;
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 old);
extern u8* func_037c0c10(u8* node);
extern int ARM7i_02F9D0C4(u8* frame);
extern u32 ARM7i_Get_02F98E78(u32 aid);
extern int ARM7i_02F98E98(u32 aid);
extern void ARM7i_02F9CD08(struct List02F9CD40* list, u8* node);
extern void ARM7i_02F98A6C(u8* frame);
extern void ARM7i_Set354_02F96BCC(u32 v);
extern void ARM7i_02F9CF68(u8* desc, u8* node);
extern u32 ARM7i_02F98F84(u32 aid);
void ARM7I_02F9CD40(u32 q)
{
    u8* cur;
    u8* ap;
    u8* stats;
    struct Txq02F9CD40* txq;
    struct List02F9CD40* list;
    u8* node;
    u8* frame;
    u32 aid;
    u8* w = data_0380fff4;
    u32 old;
    u8* desc;
    u64 fc;
    u32 len;
    vu16* reg;
    list = (struct List02F9CD40*)(w + 0x194) + q;
    stats = w + 0x42c;
    txq = (struct Txq02F9CD40*)stats + q;
    ap = w + 0x344;
    if (list->count == 0)
        return;
    old = func_037c43d4(0x1000000);
    if (txq->busy != 0) {
        func_037c4364(old);
        return;
    }
    node = list->head;
again:
    {
        if (node == (u8*)-1) {
            func_037c4364(old);
            return;
        }
        cur = node;
        node = func_037c0c10(cur);
        frame = cur + 16;
        aid = F16(frame, 2);
        if (ARM7i_02F9D0C4(frame) != 0) {
            F16(stats, 0xae)++;
            F16(frame, 8) = 2;
            txq->dropped++;
            txq->done(frame, 0);
            goto again;
        }
        if (q == 0 || (q == 1 && ARM7i_Get_02F98E78(aid) == 64)) {
            if (ARM7i_02F98E98(aid) == 0)
                goto again;
            if (ARM7i_Get_02F98E78(aid) != 64) {
                F16(frame, 8) = 2;
                ARM7i_02F9CD08(list, frame - 16);
                ARM7i_02F98A6C(frame);
                goto again;
            }
        }
        txq->busy = 1;
        txq->sent++;
        txq->frame = frame;
        desc = txq->desc;
        if (F16(ap, 16) == 0)
            ARM7i_Set354_02F96BCC(2);
        ARM7i_02F9CF68(desc, cur);
        if (F16(ap, 12) == 1) {
            if ((aid == 0 && list->count > 1) || (aid != 0 && ARM7i_02F98F84(aid) > 1))
                F16(desc, 12) |= 0x2000;
        }
        fc = F16(frame, 20);
        reg = (vu16*)0x048080a0 + q * 2;
        len = ((u32)desc & 0x3fff) >> 1;
        if (((u32)fc & 0xc) == 4)
            *reg = (u16)len | 0xa000;
        else if (((u32)fc & 0xfc) == 0x50)
            *reg = (u16)len | 0x9000;
        else
            *reg = (u16)len | 0x8000;
        func_037c4364(old);
        return;
    }
}
#endif
