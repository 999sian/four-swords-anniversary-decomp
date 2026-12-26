#include "../arm7/network_config.h"
#include "native_recovered_network.h"
/* ARM7i autoload functions (wave 15 slice), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02f8d840
extern u8 data_037e543c[];
extern void func_037c6a60(void* p);
void ARM7i_02F8D840(void) { func_037c6a60(data_037e543c); }
#endif

#if ARM7I_FUNCTION == 0x02f8df98
extern u8* data_02fce79c[];
extern void func_02f8e0ac(void);
void ARM7i_02F8DF98(void)
{
    if (*(u16*)data_02fce79c[0x550 / 4] == 10)
        func_02f8e0ac();
}
#endif

#if ARM7I_FUNCTION == 0x02f96f04
extern u8* data_0380fff4;
struct Flags33a { u16 lo:7; u16 b7:1; u16 hi:8; };
void ARM7i_02F96F04(u16 v)
{
    volatile u16* reg = (volatile u16*)0x0480802a;
    F16(data_0380fff4, 0x3ae) = v;
    *reg = v;
    if (((struct Flags33a*)(data_0380fff4 + 0x33a))->b7)
        reg[-1] = v;
}
#endif

#if ARM7I_FUNCTION == 0x02f9760c
struct RegInit { u16 reg; u16 value; };
extern struct RegInit data_02fca9d0[];
void ARM7i_02F9760C(void)
{
    u32 i;
    for (i = 0; i < 25; i++)
        *(volatile u16*)(data_02fca9d0[i].reg + 0x04808000) = data_02fca9d0[i].value;
}
#endif

#if ARM7I_FUNCTION == 0x02f98750
extern u8 data_037c13e0[];
extern void func_037c4178(u32 mask, void* handler);
extern void func_037c4364(u32 mask);
void ARM7i_02F98750(void)
{
    func_037c4178(0x1000000, data_037c13e0);
    func_037c4364(0x1000000);
}
#endif

#if ARM7I_FUNCTION == 0x02f98778
extern void func_037c4178(u32 mask, void* handler);
extern void func_037c43d4(u32 mask);
void ARM7i_02F98778(void)
{
    func_037c43d4(0x1000000);
    func_037c4178(0x1000000, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f98bbc
extern u8* data_0380fff4;
void ARM7i_02F98BBC(int i, u16 v) { F16(FPTR(data_0380fff4, 0x31c) + i * 28, 10) = v; }
#endif

#if ARM7I_FUNCTION == 0x02f98ed8
extern u8* data_0380fff4;
u8* ARM7i_02F98ED8(int i) { return FPTR(data_0380fff4, 0x31c) + i * 28 + 4; }
#endif

#if ARM7I_FUNCTION == 0x02f9b0f4
extern int func_02f95ea0(u16 v);
int ARM7i_02F9B0F4(u8* req, u16* reply)
{
    reply[1] = 1;
    return func_02f95ea0(F16(req, 16));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b17c
extern int func_02f9600c(u16 v);
int ARM7i_02F9B17C(u8* req, u16* reply)
{
    reply[1] = 1;
    return func_02f9600c(F16(req, 16));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b938
extern u8* data_0380fff4;
int ARM7i_02F9B938(u8* req, u16* reply)
{
    reply[1] = 2;
    reply[3] = F16(data_0380fff4, 0x33c);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b960
extern u8* data_0380fff4;
int ARM7i_02F9B960(u8* req, u16* reply)
{
    u16* dst;
    u16* src;
    u32 i;
    reply[1] = 17;
    dst = reply + 3;
    src = (u16*)(data_0380fff4 + 0x384);
    for (i = 0; i < 16; i++)
        *dst++ = *src++;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fad894
extern u8 data_0304409c[];
extern void func_02fb0fd4(void* p, u32 n);
void ARM7i_02FAD894(u32 a, u32 b)
{
    u8* p = FPTR(data_0304409c, 0x14);
    F32(data_0304409c, 0x38) = a;
    F32(data_0304409c, 0x3c) = b;
    F32(data_0304409c, 0x10) = 1;
    func_02fb0fd4(p + 0x5c, 0x1000);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5318
const u8* ARM7i_02FB5318(const u8* s, int c)
{
    while (s != 0 && *s != 0) {
        if (c == *s)
            return s;
        s++;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6e84
extern int func_02fbe44c(void* p, int a, int b);
int ARM7i_02FB6E84(u32* obj)
{
    int r = func_02fbe44c((void*)obj[13], 5, 0);
    if (r == 1 && obj[0] != 0)
        obj[1] = 1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9680
int ARM7i_02FB9680(u8* obj) { return (F8(FPTR(obj, 4), 11) & 8) ? 1 : 0; }
#endif

#if ARM7I_FUNCTION == 0x02fba274
extern int func_02fb2980(void* obj, u32 v);
int ARM7i_02FBA274(u32* obj, u32* arg)
{
    if (obj[10] == 8 && arg[2] == obj[11])
        return 0;
    return func_02fb2980(obj, arg[2]);
}
#endif

#if ARM7I_FUNCTION == 0x02fba984
int ARM7i_02FBA984(int v)
{
    if (v == 1 || v == 4 || v == 6 || v == 14 || v == 11 || v == 12 || v == 85)
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd2d0
extern int func_02fb702c(void* p, u32 a, void* b, int c, int d);
int ARM7i_02FBD2D0(u32* obj, u32* item, int rel)
{
    u32 off;
    if (rel)
        off = item[4] + obj[28];
    else
        off = item[4];
    return func_02fb702c((void*)obj[13], off, item + 5, 1, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe038
struct HashNode { u32 w0, w4; struct HashNode* next; u32 wc; u32 key; };
struct HashNode* ARM7i_02FBE038(u32* table, u32 key)
{
    struct HashNode* n = ((struct HashNode**)table[15])[key & table[12]];
    while (n != 0) {
        if (n->key == key)
            return n;
        n = n->next;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0928
extern u32 data_02fdd298;
int ARM7i_02FC0928(u32 v)
{
    if (data_02fdd298 == 0) {
        data_02fdd298 = v;
        return 0;
    }
    return 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0d4c
extern u32 data_037fb490[];
void ARM7i_02FC0D4C(u32 v)
{
    if (v == data_037fb490[0]) {
        data_037fb490[1] = 0;
        data_037fb490[2] = (u32)-1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc30e8
extern u32 data_037fc4b8;
extern u8 data_02fdd324[];
extern void func_037c5540(void* queue, void* message, int flags);
void ARM7i_02FC30E8(void)
{
    data_037fc4b8 = 0;
    func_037c5540(data_02fdd324, (void*)ARM7i_02FC30E8, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc6a30
extern u8 data_02fe472c[];
u32 ARM7i_02FC6A30(void) { return F32(data_02fe472c, 0x2e4); }
#endif

#if ARM7I_FUNCTION == 0x02fc6cdc
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02fc31d0(void);
extern u8 data_02fe4a14[];
void ARM7i_02FC6CDC(void)
{
    u32 s = func_037c6ec0();
    if (F32(data_02fe4a14, 8) != 0)
        func_02fc31d0();
    func_037c6ed4(s);
}
#endif

#if ARM7I_FUNCTION == 0x02fc6fbc
struct Entry84 { u8 b0; u8 kind:3; u8 rest:5; u8 pad[82]; };
extern struct Entry84* func_02fc6b74(void);
extern int func_02fc0820(u32 v);
int ARM7i_02FC6FBC(int i)
{
    struct Entry84* base = func_02fc6b74();
    return func_02fc0820(base[i].kind == 0 ? 0x400 : 0x401);
}
#endif

#if ARM7I_FUNCTION == 0x02fc9da4
extern void func_02fca128(u32 v);
void ARM7i_02FC9DA4(void) { func_02fca128(0x00200040); }
#endif

#if ARM7I_FUNCTION == 0x02fca128
extern int func_037c7a18(int a, u32 b, int c);
void ARM7i_02FCA128(u32 v)
{
    while (func_037c7a18(20, v >> 5, 0) < 0)
        ;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc504
extern int func_02fcc414(void);
int ARM7i_02FCC504(void) { return func_02fcc414(); }
#endif

#if ARM7I_FUNCTION == 0x02fcd740
extern int func_02fcd5f4(int cmd, u16 a, u16 b);
int ARM7i_02FCD740(int a, int b) { return func_02fcd5f4(19, a, b); }
#endif

#if ARM7I_FUNCTION == 0x02f8fac0
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
extern void ARM7i_TailCall_02F9062C(void);
extern void func_02f8fb34(u32 a);
void ARM7i_02F8FAC0(u32* args) {
    u32* p = (u32*)args[1];
    u32 arg4;
    u16* msg;
    F32(data_02fce79c, 0x54c) = (u32)p;
    F32(data_02fce79c, 0x550) = args[2];
    p[0] = args[2];
    p[2] = args[3];
    arg4 = args[4];
    if (((int (*)(void))ARM7i_TailCall_02F9062C)()) {
        msg = func_037dd618();
        msg[0] = 0;
        msg[1] = 3;
    } else {
        func_02f8fb34(arg4);
        msg = func_037dd618();
        msg[0] = 3;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f9628c
int ARM7i_02F9628C(u32 value) {
    struct Flags { u16 bit0 : 1; u16 bit1 : 1; u16 bit2 : 1; u16 bit3 : 1; u16 bit4 : 1; u16 bit5 : 1; u16 rest : 10; };
    if (value > 1) return 5;
    ((struct Flags*)(SHARED_PTR + 0x33a))->bit3 = (u16)value;
    *(volatile u16*)0x04808290 = ((struct Flags*)(SHARED_PTR + 0x33a))->bit5 ^ ((struct Flags*)(SHARED_PTR + 0x33a))->bit3;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6a34
extern u8* data_02fdcd00;
extern int func_02fb54a8(int* drive, u8* path);
extern void func_02fbe3f0(int code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb6c80(int index);
int ARM7i_LockPath_02FB6A34(u8* path)
{
    int drive;
    if (func_02fb54a8(&drive, path) != 0) {
        func_02fbc81c(FPTR(FPTR(data_02fdcd00 + drive * 4, 0x2e4), 0x4d4));
        if (func_02fb6c80(drive) != 0)
            return drive;
        func_02fbc828(FPTR(FPTR(data_02fdcd00 + drive * 4, 0x2e4), 0x4d4));
        return -1;
    }
    func_02fbe3f0(11);
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6ab8
extern u8* data_02fdcd00;
extern int func_02fbe514(int index);
extern void func_02fbe3f0(int code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb6c80(int index);
int ARM7i_Lock_02FB6AB8(int index)
{
    if (func_02fbe514(index) == 0) {
        func_02fbe3f0(11);
    } else {
        func_02fbc81c(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
        if (func_02fb6c80(index) != 0)
            return 1;
        func_02fbc828(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb74fc
u8 ARM7i_Checksum_02FB74FC(const u8* name)
{
    u8 i;
    u8 sum;
    sum = i = 0;
    for (; i < 11; i++)
        sum = (((sum & 1) << 7) | ((sum & 0xfe) >> 1)) + name[i];
    return sum;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8070
extern int func_02fb7fd8(const u8* s, int n);
int ARM7i_IsDotDot_02FB8070(const u8* s)
{
    if (s[0] == '.' && s[1] == '.') {
        if (s[2] == 0 || func_02fb7fd8(s + 2, 9) != 0)
            return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96e14
extern void func_037c7460(void* src, void* dst, u32 n);
int ARM7i_02F96E14(u32 n, void* src)
{
    u8* p = SHARED_PTR + 0x344;
    if (n > 128)
        return 4;
    func_037c7460(src, FPTR(p, 0x9c), n + 1);
    F16(p, 0xa0) = n;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9a950
extern void func_037c0ed8(void* list, void* item);
extern void func_037c072c(int a, int b);
void ARM7i_02F9A950(void)
{
    u8* s = SHARED_PTR;
    u8* q = s + 0x17c;
    F16(s + 0x424, 4) &= ~1;
    func_037c0ed8(q + 0x84, FPTR(s, 0x424));
    if (F16(q, 0x8c) != 0)
        func_037c072c(2, 11);
}
#endif

#if ARM7I_FUNCTION == 0x02f9a9ac
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_037c0ed8(void* list, void* item);
extern void func_02f97f2c(int code);
extern void func_02f96fdc(void* dst, void* src);
int ARM7i_02F9A9AC(void* addr, u16 value)
{
    u8* m = func_037c0a00(SHARED_PTR + 0x188, 24);
    if (m == 0) {
        func_02f97f2c(1);
        return 0;
    }
    F16(m, 12) = 0x84;
    F16(m, 14) = 4;
    func_02f96fdc(m + 16, addr);
    F16(m, 22) = value;
    func_037c0ed8(SHARED_PTR + 0x188, m);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b04c
extern int func_02f95db0(u16 v);
int ARM7i_02F9B04C(u8* req, u16* reply)
{
    int r = 1;
    reply[1] = r;
    if (F16(SHARED_PTR + 0x300, 0x4c) == 16)
        r = func_02f95db0(F16(req, 16));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b5ac
extern int func_02f966a4(u16 v);
int ARM7i_02F9B5AC(u8* req, u16* reply)
{
    u16 st;
    reply[1] = 1;
    st = F16(SHARED_PTR + 0x300, 0x2e);
    if (st != 2 && st != 3)
        return 11;
    return func_02f966a4(F16(req, 16));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b5ec
extern int func_02f96e58(u16 n, void* data);
int ARM7i_02F9B5EC(u8* req, u16* reply)
{
    reply[1] = 1;
    if (F16(SHARED_PTR + 0x300, 0x2e) != 1)
        return 11;
    if (F16(req, 14) < (F16(req, 16) + 1) / 2 + 1)
        return 4;
    return func_02f96e58(F16(req, 16), req + 18);
}
#endif

#if ARM7I_FUNCTION == 0x02f9bbe0
int ARM7i_02F9BBE0(u8* req, u16* reply)
{
    u16* dst = reply + 4;
    u16* src;
    u32 i;
    reply[1] = 18;
    reply[3] = F16(SHARED_PTR + 0x300, 0x62);
    src = (u16*)(SHARED_PTR + 0x364);
    for (i = 0; i < 32; i += 2)
        *dst++ = *src++;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6768
typedef int (*Fn02FA6768)(void* ctx, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
int ARM7i_02FA6768(u8* obj, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h)
{
    if (FPTR(FPTR(obj, 0xe4), 0x14) == 0)
        return -1;
    F32(obj, 0x114) = 0;
    return ((Fn02FA6768)FPTR(FPTR(obj, 0xe4), 0x14))(FPTR(obj, 0xd4), a, b, c, d, e, f, g, h);
}
#endif

#if ARM7I_FUNCTION == 0x02fac0a4
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u8 data_03043e54[], data_03043e58[];
extern int func_02fac7f8(void* obj, u32 id, void* data, u32 len, int flags);
int ARM7i_02FAC0A4(void* obj, int unused, int sel)
{
    u8 buf[8];
    func_037c75d4(buf, 0, 8);
    func_037c7668(sel ? data_03043e54 : data_03043e58, buf, 4);
    return func_02fac7f8(obj, 0x1009, buf, 4, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fac790
extern int func_02fac7f8(void* obj, u32 id, void* data, u32 len, int flags);
void ARM7i_02FAC790(u8* obj, u32 value, int set)
{
    if (set == 1)
        func_02fac7f8(obj, 0x3007, &value, 4, 0);
    else if (value == F32(obj, 0x484))
        F32(obj, 0x488) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02face7c
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int func_02fae558(u32 h, u32 a, u32 b, int c, u32 d);
int ARM7i_02FACE7C(u8* obj, u32 a, u32 b, int c, u32 d)
{
    if (F32(obj, 0x34) == 0) {
        c = -1;
    } else {
        func_037c5794(obj + 0x44);
        c = func_02fae558(F32(obj, 0), a, b, c, d);
        func_037c57e8(obj + 0x44);
    }
    return c;
}
#endif

#if ARM7I_FUNCTION == 0x02fae138
extern int func_03041628(void* buf, u32 n);
extern u8* func_0304177c(void* buf);
extern int func_03042624(void* obj, void* buf, int type, u32 flags);
int ARM7i_02FAE138(void* obj, void* buf, u32 value, u32 flags)
{
    if (func_03041628(buf, 4) != 0)
        return 2;
    *(u32*)func_0304177c(buf) = value;
    return func_03042624(obj, buf, 0x2e, flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fae61c
extern void* func_03041430(u32 n);
extern void func_03041614(void* buf, u32 n);
extern u8* func_0304177c(void* buf);
extern void func_037c75d4(void* dst, int v, u32 n);
extern int func_03042624(void* obj, void* buf, int type, u32 flags);
int ARM7i_02FAE61C(u8* obj, u8 value)
{
    void* buf = func_03041430(1);
    u8* p;
    if (buf == 0)
        return 2;
    func_03041614(buf, 1);
    p = func_0304177c(buf);
    func_037c75d4(p, 0, 1);
    *p = value;
    obj[0x26] = value;
    return func_03042624(obj, buf, 18, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02faf868
extern void func_02fb1a10(void* obj, int type, void* out, u32 n);
extern int func_03040fe0(void* obj, u32 a, u32 b, u32 c, u32 d, u32 e);
int ARM7i_02FAF868(void* obj, u32 b, u32 c)
{
    u32 buf[4];
    int r;
    func_02fb1a10(obj, 2, buf, 16);
    r = func_03040fe0(obj, buf[0], b, c, 0x259, 0);
    if (r != 0)
        r = -1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb998
extern u8* func_02fb28c0(void* x);
extern int func_02fba9ac(void* p, u32 v);
extern int func_02fbda9c(void* p);
int ARM7i_02FBB998(void* x)
{
    u8* p = func_02fb28c0(x);
    if (p == 0)
        return 0;
    if (F32(p, 0x44) == 0)
        return 1;
    if (func_02fba9ac(p, F32(p, 0x44)) == 0)
        return 0;
    if (func_02fbda9c(p) != 0) {
        F32(p, 0x44) = 0;
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc188
extern int func_02fbdbdc(void* obj, u32 sector, u32 flags);
int ARM7i_02FBC188(u8* obj, u32 v, int flag)
{
    u32 idx;
    if (F32(obj, 0x28) == 8)
        idx = v >> 7;
    else
        idx = (u16)(v >> 8);
    if (idx >= F32(obj, 0x70))
        return 0;
    return func_02fbdbdc(obj, F32(obj, 0x3c) + idx, flag ? 0x80000000 : 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe1e0
extern u8* data_02fdcd00;
extern u32 func_02fbc810(void);
extern void func_02fb53ec(void* dst, int v, u32 n);
int ARM7i_02FBE1E0(void)
{
    u8* p;
    F32(data_02fdcd00, 0x358) = func_02fbc810();
    p = data_02fdcd00;
    if (F32(p, 0x358) == 0)
        return 0;
    func_02fb53ec(FPTR(p, 0x2a4), 0, F32(p, 0x18) * 124);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe910
extern u8 data_02fcc04c[], data_02fcc080[];
extern void func_02fbe904(void* table, u32 b, u32 d, u32 c);
int ARM7i_02FBE910(u32 a, u32 b, u32 c, u32 d, int sel)
{
    if (sel)
        func_02fbe904(data_02fcc04c, b, d, c);
    else
        func_02fbe904(data_02fcc080, b, d, c);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbed6c
struct Task574 { u8 pad[0x4a8]; u32 f4a8, f4ac, f4b0, f4b4, f4b8, f4bc, f4c0, f4c4, f4c8; void* f4cc; void* f4d0; u8 tail[0x574 - 0x4d4]; };
extern u32 data_02fdd230[];
extern u8 data_02fcc140[];
extern void func_02fbea74(void);
extern void func_02fbeb24(void);
extern void func_02fbede4(int idx, struct Task574* t, void* name, int flag);
void ARM7i_02FBED6C(u32 value, int idx)
{
    struct Task574 t;
    data_02fdd230[idx] = value;
    t.f4cc = func_02fbea74;
    t.f4d0 = func_02fbeb24;
    t.f4a8 = 0;
    t.f4ac = 0;
    t.f4b0 = 1;
    t.f4b4 = 0;
    t.f4b8 = 0;
    t.f4c4 = 0;
    t.f4c8 = 0;
    func_02fbede4(idx, &t, data_02fcc140, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fc54d4
struct Task574 { u8 pad[0x4a8]; u32 f4a8, f4ac, f4b0, f4b4, f4b8, f4bc, f4c0, f4c4, f4c8; void* f4cc; void* f4d0; u8 tail[0x574 - 0x4d4]; };
extern u8 data_02fe1608[];
extern u8 data_02fcc1d0[];
extern void func_02fc4bd8(void);
extern void func_02fc4c58(void);
extern int func_02fbede4(int idx, struct Task574* t, void* name, int flag);
int ARM7i_02FC54D4(int idx)
{
    struct Task574 t;
    int r;
    t.f4cc = func_02fc4bd8;
    t.f4d0 = func_02fc4c58;
    t.f4a8 = 0;
    t.f4ac = 0;
    t.f4b0 = 0;
    t.f4b4 = 0;
    t.f4b8 = 0;
    t.f4c4 = 0;
    t.f4c8 = 0;
    r = func_02fbede4(idx, &t, data_02fcc1d0, 0);
    F32(data_02fe1608, 12) = idx;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbfaec
extern int func_02fb5770(void* x);
extern u32* func_02fb6440(int h, int flags);
extern void func_02fb6b28(u32 v);
int ARM7i_02FBFAEC(void* x)
{
    int h = func_02fb5770(x);
    u32* p;
    if (h >= 0) {
        p = func_02fb6440(h, 0);
        if (p == 0)
            return h;
        p[8] = (u32)-1;
        p[9] = 0;
        p[10] = 0;
        func_02fb6b28(F32(**(u8***)p, 0x34));
    }
    return h;
}
#endif

#if ARM7I_FUNCTION == 0x02fc09f8
struct Msg02FC09F8 { u32 a, b, c, x0c, x10, e, cmd, d; };
extern u8 data_02fdd344[], data_02fdd364[];
extern void func_037c5540(void* queue, void* message, int flags);
extern void func_037c55cc(void* queue, void* out, int flags);
u32 ARM7i_02FC09F8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    void* reply;
    struct Msg02FC09F8 m;
    if (b == 0)
        return 0x200;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.e = e;
    m.cmd = 6;
    reply = &m;
    func_037c5540(data_02fdd344, &m, 1);
    func_037c55cc(data_02fdd364, &reply, 1);
    return (u32)reply;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3ca4
extern u8* data_02fcc1cc;
extern void func_03043bb4(u32 reg, u32 v);
extern void func_02fc3bb8(int v);
extern void func_02fc49bc(u32 a, u32 b, u32 c);
u16 ARM7i_02FC3CA4(void)
{
    func_03043bb4(0x04004804, 0);
    func_03043bb4(0x04004806, F16(data_02fcc1cc, 0x2c));
    func_02fc3bb8(55);
    func_02fc49bc(0xf9bf0008, 32, 0);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc67cc || ARM7I_FUNCTION == 0x02fc681c
struct Slot12 { u32 sequence:25; u32 index:4; u32 used:1; u32 hi:2; u32 a, b; };
extern struct Slot12 data_02fe172c[];
#endif

#if ARM7I_FUNCTION == 0x02fc67cc
struct Slot12* ARM7I_02FC67CC(u32 handle)
{
    struct Slot12* result = 0;
    if (handle) {
        struct Slot12* slots = data_02fe172c;
        u32 sequence = handle - 1;
        u32 index = sequence & 7;
        struct Slot12* slot = slots + index;
        if (slot->sequence == sequence && slot->used)
            result = slots + index;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc681c
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
struct Slot12* ARM7i_02FC681C(void)
{
    struct Slot12* r = 0;
    int i;
    u32 s = func_037c6ec0();
    for (i = 0; i < 8; i++) {
        struct Slot12* e = &data_02fe172c[i];
        if (!e->used) {
            e->used = 1;
            F32(data_02fe172c, 0x32e0)++;
            r = e;
            break;
        }
    }
    func_037c6ed4(s);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6ee8
struct Entry84 { u8 b0; u8 kind:3; u8 rest:5; u8 pad[82]; };
extern struct Entry84* func_02fc6b74(void);
extern int func_02fbcbcc(u16* m);
extern int func_02fc2374(u32 code);
int ARM7i_02FC6EE8(int i)
{
    u32 code;
    int r;
    struct Entry84* e = &func_02fc6b74()[i];
    u16 m[3];
    code = 0x401;
    if (e->kind != 1) code = 0x400;
    m[0] = e->b0;
    m[1] = 58;
    m[2] = 0;
    r = 0;
    if (func_02fbcbcc(m) != 0)
        r = func_02fc2374(code);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6ff4
struct Slot02FC6FF4 { u32 seq:25; u32 idx:4; u32 b29:1; u32 b30:1; u32 b31:1; s32 state; };
extern struct Slot02FC6FF4* func_02fc67cc(void* x);
extern int func_02fc6f58(u32 idx, u32 a, u32* err);
struct Slot02FC6FF4* ARM7i_02FC6FF4(void* x, u32 a, u32* err)
{
    struct Slot02FC6FF4* p = func_02fc67cc(x);
    if (p == 0 || p->state < 0) {
        *err = 5;
        p = 0;
    } else if (func_02fc6f58(p->idx, a, err) == 0) {
        p = 0;
    }
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fca0cc
extern u8 data_02fe4ccc[], data_02fe4ca0[];
extern u32 data_02fcc408;
extern void func_037c5770(void* p);
extern void func_037c78c0(void);
extern void func_037c79a8(int id, void* cb);
extern void func_02fca4e4(void);
void ARM7i_02FCA0CC(void)
{
    func_037c5770(data_02fe4ccc);
    F32(data_02fe4ca0, 0x24) = 0;
    F32(data_02fe4ca0, 0x20) = 0;
    F32(data_02fe4ca0, 0x44) = data_02fcc408;
    F32(data_02fe4ca0, 0x48) = F32(data_02fe4ca0, 0x44) + 0x800;
    F32(data_02fe4ca0, 0x28) = 0;
    func_037c78c0();
    func_037c79a8(20, func_02fca4e4);
}
#endif

#if ARM7I_FUNCTION == 0x02fca530
void ARM7i_02FCA530(u16* dst, const u16* src, int n)
{
    int i;
    for (i = 0; i < n - 1 && src[i] != 0; i++)
        dst[i] = src[i];
    if (n > 0)
        dst[i] = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc69c
extern void (*data_02fe7da8)(u32);
extern u32 data_02fe7dac;
void ARM7i_02FCC69C(void)
{
    *(volatile u32*)0x0380fff8 |= 0x1000;
    if (data_02fe7da8 != 0)
        data_02fe7da8(data_02fe7dac);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc8a8
extern u32 data_02fe7da8;
extern u32 data_02fe7dac;
void ARM7i_02FCC8A8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 w;
    data_02fe7da8 = d;
    data_02fe7dac = e;
    *(volatile u32*)0x04004404 = b | (c << 16);
    w = *(volatile u32*)0x04004400;
    w = (w & ~0x80000000) | 0xc0000000;
    w = (w & ~0x30000000) | (a << 28);
    w = (w & ~0x3000) | 0x2400;
    w = (w & ~0xc000) | 0x4800;
    *(volatile u32*)0x04004400 = w;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc998
void ARM7i_02FCC998(u32* v)
{
    u32 carry = v[3] >> 31;
    v[3] = (v[3] << 1) | (v[2] >> 31);
    v[2] = (v[2] << 1) | (v[1] >> 31);
    v[1] = (v[1] << 1) | (v[0] >> 31);
    v[0] = v[0] << 1;
    if (carry)
        v[0] ^= 0x87;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd568
extern u8 data_02fe7dfc[], data_02fe7dec[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02fcc90c(void);
extern void func_02fcc7f4(void);
extern void func_02fcc7d4(int v);
extern void func_02fcd4f4(void* p, u32 x);
extern void func_02fcd760(void* p, int v);
void ARM7i_02FCD568(u32 x)
{
    func_037c5794(data_02fe7dfc);
    func_02fcc90c();
    func_02fcc7f4();
    func_02fcc7d4(0);
    func_02fcd4f4(data_02fe7dec, x);
    func_037c57e8(data_02fe7dfc);
    func_02fcd760(data_02fe7dec, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f95df0
extern void func_02f96b5c(u16 v);
int ARM7i_02F95DF0(u16 mode)
{
    if (mode > 3)
        return 5;
    F16(SHARED_PTR + 0x300, 0x2e) = mode;
    F16(SHARED_PTR + 0x300, 0x50) = mode;
    *(volatile u16*)0x04808006 = (*(volatile u16*)0x04808006 & 0xfff8) | mode;
    func_02f96b5c(F16(SHARED_PTR + 0x300, 0x52));
    F32(SHARED_PTR, 0x340) |= 8;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9e468
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_02f97f2c(int code);
extern void func_02f9ed5c(void* dst, void* src);
u8* ARM7i_02F9E468(void* addr, u16 value)
{
    u8* m = func_037c0a00(SHARED_PTR + 0x188, 54);
    if (m == 0) {
        func_02f97f2c(2);
        return m;
    }
    F16(m, 12) = 0xffff;
    func_02f9ed5c(m + 16, addr);
    F16(m, 60) = value;
    F16(m, 22) = 2;
    F16(m, 34) = F16(m, 22) + 28;
    F16(m, 36) = 160;
    return m + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fc47cc
extern u8* data_02fcc1cc;
extern void func_03043bb4(u32 reg, u32 v);
extern void func_02fc3bb8(int v);
u16 ARM7i_02FC47CC(int on)
{
    if (*(s16*)(data_02fcc1cc + 0x2e) == 0)
        return 1;
    if (on)
        func_03043bb4(0x04004804, 0x100);
    else
        func_03043bb4(0x04004804, 0);
    func_03043bb4(0x04004806, 0x3b7);
    func_02fc3bb8(0x506);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc108
extern u32 func_02fbbe98(void* a, u32 cur);
u32 ARM7i_02FBC108(void* a, u32 cur, u32* out, u32 max, u32* eof)
{
    u32 n;
    u32 next;
    *out = 0;
    *eof = 0;
    n = 1;
    while (1) {
        next = func_02fbbe98(a, cur);
        if (next == 0)
            return 0;
        if (next == (u32)-1) {
            *eof = 1;
            next = cur;
            break;
        }
        cur++;
        if (next != cur || n >= max)
            break;
        n++;
    }
    *out = next;
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x02fad9d0
extern int func_03040fe0(void* obj, u32 a, u32 b, u32 c, u32 d, u32 e);
int ARM7i_02FAD9D0(void* obj, u32 v, u32 w)
{
    int r = func_03040fe0(obj, 0x474, w, 4, 0x25a, 0);
    if (r != 0)
        return r;
    r = func_03040fe0(obj, 0x479, v + 1, 3, 0x25a, 0);
    if (r != 0)
        return r;
    return func_03040fe0(obj, 0x478, v, 1, 0x25a, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc8114
extern void* func_02fc7764(void* list, u32* out, int n, void* owner);
extern void func_02fc6d10(u32 h, int v);
extern u32 func_02fbfb94(void* a, void* b);
extern void func_02fc70a0(u32 v, u32 h, int n, void* p);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC8114(u8* obj)
{
    u32 h;
    void* a = func_02fc7764(obj + 16, &h, 2, obj);
    void* b = func_02fc7764(obj + 0x23c, 0, 2, obj);
    if (a != 0 && b != 0) {
        func_02fc6d10(h, 0);
        func_02fc70a0(func_02fbfb94(a, b), h, 2, obj + 4);
        func_02fc6d98(h);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9dac8
extern u16 data_02fcaec0[];
extern u32 func_037c43d4(u32 mask);
extern void func_037c4364(u32 s);
void ARM7i_02F9DAC8(int i)
{
    u8* base = SHARED_PTR + 0x42c;
    u8* e = base + i * 20;
    u32 s = func_037c43d4(0x1000000);
    *(volatile u16*)0x048080b4 = data_02fcaec0[i];
    if (*(u16*)e != 0) {
        u8* p = FPTR(e, 12);
        if (!(F16(p, 20) & 0x4000))
            F16(p, 12) = F16(FPTR(e, 8), 4);
        F16(FPTR(e, 12), 42) = F16(FPTR(e, 8), 34);
    }
    func_037c4364(s);
}
#endif

#if ARM7I_FUNCTION == 0x02fb40f4
struct Ent02FB40F4 { u32 key, val; };
struct Tab02FB40F4 { u32 enabled; u8 pad[0x30]; struct Ent02FB40F4 ent[50]; u32 count; };
extern struct Tab02FB40F4 data_02fd410c;
extern void func_02fb51e4(u32 code, int v);
int ARM7i_02FB40F4(u32 key)
{
    u32 n = data_02fd410c.count;
    int i;
    if (n >= 50) {
        if (data_02fd410c.enabled != 0)
            func_02fb51e4(0x105, 1);
        return 0;
    }
    for (i = 0; i < (int)n; i++) {
        if (key == data_02fd410c.ent[i].key)
            return 1;
    }
    data_02fd410c.ent[n].key = key;
    data_02fd410c.count++;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc628c
struct St02FE1718 { u8 state; u8 pad[3]; s32 id; u8 f8[4]; u32 ready; };
extern struct St02FE1718 data_02fe1718;
extern s32 func_037c4858(void);
extern int func_02fc6208(void* p);
extern int func_02fc6468(void* p);
extern void func_02fc64e8(void);
int ARM7i_02FC628C(void)
{
    if (data_02fe1718.ready == 0) {
        data_02fe1718.state = 0;
        data_02fe1718.id = func_037c4858();
        if (data_02fe1718.id == -3)
            return 0;
        if (func_02fc6208(data_02fe1718.f8) == 0)
            return 0;
        if (func_02fc6468(&data_02fe1718) == 0) {
            data_02fe1718.state = 0x40;
            func_02fc64e8();
            return 0;
        }
        data_02fe1718.ready = 1;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5fdc
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern u32* func_02fb6440(int h, int flags);
extern int func_02fb6758(u32* p);
extern int func_02fb606c(u32* p, u32 a, u32 b, u32 c);
extern void func_02fb6b28(u32 v);
int ARM7i_02FB5FDC(int h, u32 a, u32 b, u32 c)
{
    u32* p;
    u8* vol;
    int r;
    if (data_02fdcd00 == 0)
        return 0;
    r = 0;
    func_02fbe3f0(r);
    p = func_02fb6440(h, r);
    if (p == 0)
        return r;
    vol = *(u8**)p[0];
    if (func_02fb6758(p) != 0)
        r = func_02fb606c(p, a, b, c);
    func_02fb6b28(F32(vol, 0x34));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02facd98
extern u8 data_0304409c[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int func_02fae368(u32 h, u32 a, u32 b, int c, u32 d, u32 e, u32 f, u32 g);
int ARM7i_02FACD98(u8* obj, u32 a, u32 b, int c, u32 d, u32 e)
{
    F32(data_0304409c, 0x20) = 0;
    if (c != 0)
        F32(obj, 0x534) = 8;
    if (F32(obj, 0x34) == 0) {
        c = -1;
    } else {
        func_037c5794(obj + 0x44);
        c = func_02fae368(F32(obj, 0), a, b, c, d, e, 0, 0);
        func_037c57e8(obj + 0x44);
    }
    return c;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd5f8
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fbd368(u8* n);
void ARM7i_02FBD5F8(u8* x)
{
    u8* q;
    u8* n;
    int found;
    if (x == 0)
        return;
    q = FPTR(x, 0x568);
    do {
        found = 0;
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        for (n = FPTR(q, 8); n != 0; n = *(u8**)n) {
            if (FPTR(n, 20) == x) {
                func_02fbc828(FPTR(data_02fdcd00, 0x358));
                func_02fbd368(n);
                func_02fbc81c(FPTR(data_02fdcd00, 0x358));
                found = 1;
                break;
            }
        }
        func_02fbc828(FPTR(data_02fdcd00, 0x358));
    } while (found);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1280
struct Job { struct Job* next; void* a; u32 b; u32 c; u32 x10, x14; };
struct Worker { u8 state; u8 pad[0x47]; struct Job* head; struct Job* tail; u8 mutex[0x18]; };
extern struct Worker data_030463b8;
extern void func_02fb11c8(void);
extern void func_037c65a8(void* a);
extern struct Job* func_02fb0f88(u32 size);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void ARM7i_02FB1280(u8* a, u32 b, u32 c)
{
    struct Job* j;
    F32(a, 44) = (u32)func_02fb11c8;
    F32(a, 48) = 0;
    func_037c65a8(a);
    j = func_02fb0f88(24);
    if (j == 0)
        return;
    func_037c75d4(j, 0, 24);
    j->a = a;
    j->b = b;
    j->c = c;
    func_037c5794(data_030463b8.mutex);
    if (data_030463b8.head == 0) {
        j->next = 0;
        data_030463b8.tail = j;
        data_030463b8.head = j;
    } else {
        j->next = 0;
        data_030463b8.tail->next = j;
        data_030463b8.tail = j;
    }
    func_037c57e8(data_030463b8.mutex);
}
#endif

#if ARM7I_FUNCTION == 0x02fad744
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02fb1478(void* t);
extern void func_02fb1318(void* t, u32 ms, int v);
extern int func_02faf1e4(u32 h, u32 n);
int ARM7i_02FAD744(u8* obj, u32 a, u32 b, u32 c)
{
    int r = 0;
    if (F32(obj, 0x34) == 0) {
        r = -1;
    } else {
        func_037c5794(obj + 0x44);
        if (a != 0)
            F32(obj, 0x480) = a;
        if (b != 0)
            F32(obj, 0x490) = b;
        func_02fb1478(obj + 0x44c);
        if (a != 0)
            func_02fb1318(obj + 0x44c, F32(obj, 0x480) * 1000, 0);
        if (c != 0) {
            F32(obj, 0x494) = c;
            r = func_02faf1e4(F32(obj, 0), a * c);
        }
        func_037c57e8(obj + 0x44);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbacf0
extern int func_02fbabc8(const u8* a, const u8* b);
int ARM7i_02FBACF0(const u8* a, const u8* b)
{
    u16 ca, cb;
    while ((a[0] != 0 || a[1] != 0) && (b[0] != 0 || b[1] != 0) && func_02fbabc8(a, b) != 0) {
        a += 2;
        b += 2;
    }
    ca = (u16)(a[0] << 8) + a[1];
    cb = (u16)(b[0] << 8) + b[1];
    if (ca == cb)
        return 0;
    return ca < cb ? -1 : 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb11e4
struct Job2 { struct Job2* next; u32 x4; void (*fn)(u32); u32 arg; };
struct Worker2 { u8 state; u8 pad[7]; struct Job2* head; struct Job2* tail; u8 mutex[0x18]; u8 queue[0x20]; };
extern struct Worker2 data_030463b8;
extern void* data_03043f3c;
extern void func_037c55cc(void* queue, void* out, int flags);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02fb0fa4(struct Job2* j);
void ARM7i_02FB11E4(void)
{
    struct Job2* j;
    while (1) {
        func_037c55cc(data_030463b8.queue, data_03043f3c, 1);
        if (data_030463b8.state == 1)
            break;
        j = data_030463b8.head;
        if (j == 0) {
            j = 0; /* ROM keeps the empty-queue path; the null job is still called */
        } else {
            func_037c5794(data_030463b8.mutex);
            data_030463b8.head = j->next;
            if (data_030463b8.head == 0)
                data_030463b8.tail = data_030463b8.head;
            func_037c57e8(data_030463b8.mutex);
        }
        j->fn(j->arg);
        func_02fb0fa4(j);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8d08c
extern u8 data_02fce79c[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* m);
extern u8* func_02f8a348(void* buf, int n);
void ARM7i_02F8D08C(void)
{
    u8 buf[512];
    u16* st = (u16*)FPTR(data_02fce79c, 0x550);
    u16* m;
    u32 s = func_037c6ec0();
    if (*st != 11) {
        func_037c6ed4(s);
        m = func_037dd618();
        m[0] = 19;
        m[1] = 3;
    } else {
        u16 v;
        F32(st, 16) = 0;
        *st = 8;
        func_037c6ed4(s);
        v = F16(func_02f8a348(buf, 7), 4);
        if (v != 0) {
            m = func_037dd618();
            m[0] = 19;
            m[1] = 1;
            m[2] = 260;
            m[3] = v;
        } else {
            m = func_037dd618();
            m[0] = 19;
            m[1] = 0;
        }
    }
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f995b8
extern void func_02f96b5c(u16 v);
extern void func_02f96bf8(u32 v);
extern void func_02f96bcc(int v);
int ARM7i_02F995B8(u8* req, u16* reply)
{
    reply[1] = 9;
    if (F16(req, 16) > 1)
        return 5;
    if (F16(req, 18) > 1)
        return 5;
    if (F16(req, 20) > 1)
        return 5;
    func_02f96b5c(F16(req, 16));
    if (F16(req, 16) == 1) {
        if (F16(req, 18) == 1)
            func_02f96bf8(0x8001);
        else
            func_02f96bf8(0);
        F16(SHARED_PTR + 0x300, 0x58) = F16(req, 20);
    } else {
        func_02f96bf8(0x8000);
        func_02f96bcc(2);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc51c
extern void func_02fcc5c4(u8* ctx, u8* out);
extern void func_02fcc504(u8* ctx);
extern void func_02fcc510(u8* ctx, const u8* data, u32 len);
void ARM7i_02FCC51C(u8* ctx, u8* out)
{
    u8 pad[64];
    u8 inner[20];
    int i;
    if (ctx == 0 || out == 0)
        return;
    func_02fcc5c4(ctx, inner);
    for (i = 0; i < F32(ctx, 0xa4); i++)
        pad[i] = ctx[100 + i] ^ 0x5c;
    for (; i < 64; i++)
        pad[i] = 0x5c;
    func_02fcc504(ctx);
    func_02fcc510(ctx, pad, 64);
    func_02fcc510(ctx, inner, 20);
    func_02fcc5c4(ctx, out);
}
#endif

#if ARM7I_FUNCTION == 0x02f9c3c0
extern void func_02f96830(u16 a, int b);
extern void func_037c0f5c(void);
extern void func_037c12a0(void);
extern void func_02f96bf8(u32 v);
int ARM7i_02F9C3C0(u8* req, u16* reply)
{
    u8* p = SHARED_PTR + 0x344;
    u16 st;
    reply[1] = 1;
    st = F16(p, 8);
    if ((st & 0xf0) != 0x10)
        return 1;
    switch (F16(req, 16)) {
    case 1:
        if (st != 0x10)
            return 1;
        func_02f96830(F16(req, 18), 1);
        F16(p, 12) = 0;
        func_037c0f5c();
        func_02f96bf8(0x8000);
        F16(p, 8) = 0x11;
        break;
    case 0:
        if (st == 0x11) {
            func_02f96bf8(0);
            func_037c12a0();
        } else {
            return 1;
        }
        F16(p, 8) = 0x10;
        break;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf558
extern u8 data_03045d60[12];
extern u32 data_03045d2c;
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042a1c(void* obj, void* data, u32 len);
int ARM7i_02FAF558(void* obj, u32 a, u32 b)
{
    u32 type;
    int r = 0;
    func_037c75d4(data_03045d60, 0, 12);
    if (data_03045d2c != 0)
        return -1;
    type = 7;
    func_037c7668(&type, data_03045d60, 4);
    func_037c7668(&a, data_03045d60 + 4, 4);
    func_037c7668(&b, data_03045d60 + 8, 4);
    if (func_03042a1c(obj, data_03045d60, 12) != 0)
        r = -1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9e58c
extern u8* func_037c0a00(void* pool, u32 size);
extern void func_02f97f2c(int code);
extern void func_02f9ed5c(void* dst, void* src);
extern void func_02f96fdc(void* dst, void* src);
extern int func_02f9ee10(u8* p);
extern int func_02f9ee80(u8* p);
u8* ARM7i_02F9E58C(void* addr)
{
    u8* s = SHARED_PTR;
    u8* p = s + 0x344;
    u8* m = func_037c0a00(s + 0x188, 100);
    int n;
    if (m == 0) {
        func_02f97f2c(2);
        return m;
    }
    F16(m, 12) = 0xffff;
    func_02f9ed5c(m + 16, addr);
    F16(m, 60) = F16(p, 124);
    F16(m, 62) = F16(p, 112);
    func_02f96fdc(m + 64, p + 130);
    n = func_02f9ee10(m + 70);
    F16(m, 22) = n + func_02f9ee80(m + 70 + n) + 10;
    F16(m, 34) = F16(m, 22) + 28;
    F16(m, 36) = 32;
    return m + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe33c
extern u8* data_02fdcd00;
extern void func_02fb95e0(u32 h);
void ARM7i_02FBE33C(int idx)
{
    int i;
    u32 h;
    if (F32(data_02fdcd00, 24) == 1) {
        h = F32(FPTR(data_02fdcd00, 0x2a4) + idx * 4, 20);
        if (h != 0) {
            func_02fb95e0(h);
            F32(FPTR(data_02fdcd00, 0x2a4) + idx * 4, 20) = 0;
        }
        return;
    }
    for (i = 0; i < (int)F32(data_02fdcd00, 24); i++) {
        u8* t = FPTR(data_02fdcd00, 0x2a4);
        if (F32(t, i * 124) != 0 && (h = F32(t + idx * 4 + i * 124, 20)) != 0) {
            func_02fb95e0(h);
            F32(FPTR(data_02fdcd00, 0x2a4) + idx * 4 + i * 124, 20) = 0;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb84a0
extern u8* data_02fdcd00;
extern u8* func_02fbe230(void);
extern u32 func_02fb9104(u8* obj);
extern u8* func_02fb9404(void);
extern void func_02fb954c(void* p);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb5394(void* dst, u32 src, u32 n);
extern void func_02fbe3f0(int code);
u8* ARM7i_02FB84A0(u8* obj)
{
    u32 h = F32(func_02fbe230() + F32(obj, 52) * 4, 20);
    u8* e;
    if (h == 0) {
        h = func_02fb9104(obj);
        F32(func_02fbe230() + F32(obj, 52) * 4, 20) = h;
    }
    if (h != 0) {
    e = func_02fb9404();
    if (e == 0)
        return 0;
    func_02fb954c(FPTR(e, 4));
    func_02fbc81c(FPTR(data_02fdcd00, 0x358));
    func_02fb5394(e, h, 32);
    F32(FPTR(e, 4), 36)++;
    func_02fbc828(FPTR(data_02fdcd00, 0x358));
    return e;
    }
    func_02fbe3f0(103);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0088
struct Node0088 { struct Node0088* prev; struct Node0088* next; };
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_030420b4(void* n);
extern void func_03042094(void* list, void* n);
extern u8* func_02fb0054(void* list);
void ARM7i_02FB0088(u8* obj, u8* list, u16 id)
{
    struct Node0088 tmp;
    u8* cur;
    u8* n;
    u8* e;
    tmp.prev = &tmp;
    tmp.next = &tmp;
    func_037c5794(obj + 0xe28);
    n = FPTR(list, 8);
    while (n != list + 4) {
        cur = n;
        n = FPTR(cur, 4);
        if (id == 0 || id == F16(cur, 36)) {
            func_030420b4(cur);
            func_03042094(&tmp, cur);
            F32(list, 104)--;
        }
    }
    func_037c57e8(obj + 0xe28);
    while (1) {
        e = func_02fb0054(&tmp);
        if (e == 0)
            break;
        F32(e, 32) = 16;
        F32(e, 40) = 0;
        ((void (*)(u32, u8*))F32(list, 80))(F32(list, 76), e);
    }
}
#endif

#if ARM7I_FUNCTION == 0x030426dc
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern u8* func_03041840(u8* obj);
extern void func_03041668(void* buf);
extern u32 func_0304177c(void* buf);
extern u32 func_03041784(void* buf);
extern void func_03040294(u32 q, void* item);
int ARM7i_030426DC(u8* obj, void* buf, int idx)
{
    u8* e;
    func_037c5794(obj + 68);
    ((u32*)(obj + 4))[idx]++;
    e = func_03041840(obj);
    if (e == 0) {
        ((u32*)(obj + 4))[idx]--;
        func_03041668(buf);
        func_037c57e8(obj + 68);
        return 2;
    }
    func_037c57e8(obj + 68);
    if (e != 0) {
        FPTR(e, 0) = buf;
        F32(e, 4) = 0;
        e[8] = 0;
        FPTR(e, 20) = e;
        F32(e, 28) = func_0304177c(buf);
        F32(e, 36) = func_03041784(buf);
        F32(e, 40) = idx;
        F16(e, 48) = 10;
        func_03040294(F32(obj, 60), e + 12);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe754
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb53ec(void* dst, int v, u32 n);
extern u8* func_02fbe230(void);
extern void func_02fb51e4(u32 code, int v);
extern void func_02fb522c(int a, int b);
u8* ARM7i_02FBE754(u8* item)
{
    u8* r = 0;
    if (item != 0) {
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        if (F32(item, 24) == 0) {
            F32(item, 24) = 1;
            F32(item, 0) = F32(data_02fdcd00, 0x2e0);
            FPTR(data_02fdcd00, 0x2e0) = item;
        }
        func_02fbc828(FPTR(data_02fdcd00, 0x358));
    } else {
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        r = FPTR(data_02fdcd00, 0x2e0);
        if (r != 0) {
            F32(data_02fdcd00, 0x2e0) = F32(r, 0);
            func_02fb53ec(r, 0, 32);
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
        } else {
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
            F32(func_02fbe230(), 4) = 110;
            func_02fb51e4(2002, 0);
            func_02fb522c(10, 1);
        }
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fa24c4
extern u8* data_02fcbba0;
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_037c5540(void* queue, void* message, int flags);
extern void func_037c70d4(void);
void ARM7i_02FA24C4(u8* msg)
{
    u8 hdr[12];
    u8* src;
    F32(data_02fcbba0 + 0x1000, 0x278) = F32(msg, 8);
    src = FPTR(msg, 12);
    func_037c7668(src, hdr, 12);
    func_037c7668(hdr, src + 8, 12);
    F32(data_02fcbba0, 0x1278) -= 8;
    FPTR(data_02fcbba0 + 0x1000, 0x274) = src + 8;
    func_037c7668(FPTR(data_02fcbba0 + 0x1000, 0x274), data_02fcbba0 + 0x1a82, F32(data_02fcbba0 + 0x1000, 0x278));
    FPTR(data_02fcbba0 + 0x1000, 0x274) = data_02fcbba0 + 0x1a82;
    if (func_037c5540(data_02fcbba0 + 0x1234, (void*)1, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fc2374
extern u8 data_02fcc1c4[];
extern u8 data_02fdd468[], data_02fdd424[];
extern int func_02fc4bc8(u16 v, u32 mask);
int ARM7i_02FC2374(u32 code)
{
    u8* p = FPTR(data_02fcc1c4, 8);
    u16 f;
    u16 m;
    if (code == 0x400)
        p = data_02fdd468;
    else if (code == 0x401)
        p = data_02fdd424;
    f = F16(p, 16);
    m = (f & 0x10) + (u16)(f & 0x20);
    if (code == 0x400) {
        if (func_02fc4bc8(*(volatile u16*)0x0400481c, 0x80) == 0 || m != 0)
            return 1;
        return 0;
    } else if (code == 0x401) {
        return func_02fc4bc8(*(volatile u16*)0x040048f6, 1) != 0 || m != 0;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb00c
extern void func_02fb53ec(void* dst, int v, u32 n);
int ARM7i_02FBB00C(u8* name, u8* ext, const u8* src)
{
    int i;
    func_02fb53ec(name, ' ', 8);
    i = 0;
    name[8] = i;
    func_02fb53ec(ext, ' ', 3);
    ext[3] = i;
    if (src[0] == '.') {
        name[0] = '.';
        if (src[1] == '.') {
            name[1] = '.';
            return 1;
        }
        if (src[1] == 0)
            i = 1;
        return i;
    }
    while (*src != 0) {
        if (*src == '.') {
            src++;
            break;
        }
        if (i < 8)
            *name++ = *src;
        i++;
        src++;
    }
    i = 0;
    while (*src != 0) {
        if (i < 3)
            *ext++ = *src;
        i++;
        src++;
    }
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
    if (c < F32(v, 48)) {
        if (c >= F32(v, 44))
            return c + 1 < F32(v, 48) ? c + 1 : 0;
        goto err;
    }
    if (c >= F32(v, 104))
        goto err;
    if (func_02fb29b4(v, c + 1) != 0)
        return c + 1;
    r = func_02fb2980(v, c);
    if (r < 2 || r > F32(v, 56))
        goto err;
    r = ((u32 (*)(u8*, u32))FPTR(FPTR(v, 0x570), 4))(v, r);
    if (r == (u32)-1)
        return 0;
    if (r == 0)
        return 0;
    return func_02fb29dc(v, r);
err:
    func_02fbe3f0(100);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95b38
extern void func_02f95b1c(void* pool, int id);
extern u8* func_037c0a00(void* pool, u32 size);
void ARM7i_02F95B38(u32* cfg)
{
    u8* s = SHARED_PTR;
    u8* p = s + 0x344;
    F32(s, 380) = cfg[0];
    F32(s, 384) = cfg[1];
    F32(s, 388) = cfg[2];
    func_02f95b1c(s + 392, 2);
    func_02f95b1c(s + 404, 3);
    func_02f95b1c(s + 416, 4);
    func_02f95b1c(s + 428, 5);
    func_02f95b1c(s + 440, 6);
    func_02f95b1c(s + 452, 7);
    func_02f95b1c(s + 464, 8);
    func_02f95b1c(s + 476, 9);
    func_02f95b1c(s + 488, 10);
    func_02f95b1c(s + 500, 11);
    func_02f95b1c(s + 512, 12);
    FPTR(p, 156) = func_037c0a00(s + 392, 129) + 12;
    F16(p, 160) = 0;
    F16(p, 164) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f99b58
extern void func_037c133c(u32 v);
extern void func_02f96f40(void);
extern void func_02f9a4b4(void);
int ARM7i_02F99B58(u8* req, u16* reply)
{
    u8* s = SHARED_PTR;
    u8* p = s + 0x344;
    u8* q = s + 4 + 0x400;
    u16 st;
    reply[1] = 3;
    st = F16(s + 0x300, 0x2e);
    if (st != 3 && st != 2)
        return 11;
    if (F16(p, 8) < 0x30)
        return 1;
    if (F16(req, 16) & 1)
        return 5;
    if (F16(req, 22) == 0)
        return 5;
    if (F16(req, 22) > 255)
        return 5;
    if (F16(req, 24) > 2000)
        return 5;
    if (F16(req, 24) < 10)
        return 5;
    func_037c133c(0x30);
    func_02f96f40();
    F16(p, 112) = F16(req, 22);
    F16(p, 114) = F16(req, 22);
    FPTR(q, 24) = req;
    FPTR(q, 28) = (u8*)reply;
    F16(q, 0) = 0x50;
    func_02f9a4b4();
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6368
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern int func_02fbe40c(void);
extern u32* func_02fb6440(int h, int flags);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb4b70(u32* p);
extern void func_02fb65c4(u32* p);
extern int func_02fb6b70(u32 vol);
int ARM7i_02FB6368(int h)
{
    u32* p;
    u32 vol;
    int r;
    if (data_02fdcd00 == 0)
        return -1;
    r = 0;
    func_02fbe3f0(r);
    p = func_02fb6440(h, r);
    if (p == 0) {
        if (func_02fbe40c() != 14)
            return -1;
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        F32(FPTR(data_02fdcd00, 0xf8) + h * 44, 24) = 1;
        func_02fbc828(FPTR(data_02fdcd00, 0x358));
        func_02fbe3f0(r);
        return r;
    }
    vol = F32(*(u8**)p[0], 52);
    if (F16(p, 4) & 3) {
        if (func_02fb4b70(p) == 0)
            r = -1;
    }
    func_02fb65c4(p);
    if (func_02fb6b70(vol) == 0)
        r = -1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fccb04
struct Key16 { u32 w[4]; };
extern u32 data_02fe7dc0;
extern struct Key16 data_02fe7ddc;
extern void* data_02fcc958;
extern void* data_02fe7dc8;
extern u16 data_02fe7db8, data_02fe7dbc;
extern void func_02fcca20(void* src, int a, u32 len, void* dst, int b, int c);
extern void func_02fcc820(u16 ch, void* src, u32 len, int a, int b);
extern void func_02fcc844(u16 ch, void* dst, u32 len, int a, int b);
extern void func_02fcc8a8(u32 a, u32 b, u32 c, void* cb, u32 e);
extern void func_02fcca04(void);
void ARM7i_02FCCB04(struct Key16* key, void* src, u32 len, void* dst)
{
    if (len <= 0xffff0) {
        func_02fcca20(src, 0, len, dst, 2, 12);
        return;
    }
    data_02fe7dc0 = len;
    data_02fe7ddc = *key;
    data_02fcc958 = src;
    data_02fe7dc8 = dst;
    func_02fcc820(data_02fe7db8, src, 0xfffe0, 0, 0);
    func_02fcc844(data_02fe7dbc, dst, 0xfffe0, 0, 0);
    func_02fcc8a8(2, 0, 0xfffe, func_02fcca04, 13);
}
#endif

#if ARM7I_FUNCTION == 0x02fc7dd4
struct St02FC7DD4 { u8 flags; u8 pad; u16 hi; u16 lo; };
extern void* func_02fc7764(void* list, u32* out, int n, void* owner);
extern void func_02fc6d10(u32 h, int v);
extern u32 func_02fbc5c0(void* a, struct St02FC7DD4* st);
extern int func_02fc70a0(u32 v, u32 h, int n, void* p);
extern u32 func_02fc02b8(void* a, u32 flags, u16* ext);
extern void func_02fc6d98(u32 h);
void ARM7i_02FC7DD4(u8* obj)
{
    u32 h;
    struct St02FC7DD4 st;
    void* a = func_02fc7764(obj + 16, &h, 2, obj);
    int big;
    u32 mask;
    if (a == 0)
        return;
    big = 0;
    st.flags = 0;
    func_02fc6d10(h, 0);
    if (func_02fc70a0(func_02fbc5c0(a, &st), h, 3, obj + 4) != 0) {
        if (F32(obj, 0x46c) & 0x1000000)
            big = 1;
        if (big) {
            st.hi = F32(obj, 0x464) >> 16;
            st.lo = F32(obj, 0x464);
        }
        mask = 0xde;
        if (st.flags & 0x10)
            mask |= 0x20;
        mask = (st.flags & mask) | (F32(obj, 0x46c) & ~mask);
        st.flags = mask;
        func_02fc70a0(func_02fc02b8(a, (u8)mask, big ? &st.hi : 0), h, 4, obj + 4);
    }
    func_02fc6d98(h);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7e1c
extern int func_037c7798(const void* a, const void* b, u32 n);
extern int func_02fa65d0(void* ctx, void* data, u32 len);
extern int func_02fa663c(void* ctx, void* data, u32 len);
int ARM7i_02FA7E1C(u8* obj)
{
    u8* tbl = FPTR(obj, 0xdc);
    int r = 0;
    u8* found = 0;
    int i;
    if (tbl == 0)
        return -1;
    for (i = 0; i < F32(obj, 0xe0); i++) {
        u8* e = tbl + i * 164;
        u8* cur = FPTR(obj, 0xbc);
        if (func_037c7798(e, obj + 156, 6) == 0) {
            if (cur == 0 || (F32(cur, 20) == F32(e, 40) && func_037c7798(e + 6, FPTR(cur, 16), F32(cur, 20)) == 0) || F32(cur, 20) == 0) {
                found = e;
                break;
            }
        }
    }
    if (found == 0 || func_02fa65d0(FPTR(obj, 0xec), found + 44, F32(found, 84)) != 0 || func_02fa663c(FPTR(obj, 0xec), found + 88, F32(found, 128)) != 0)
        r = -1;
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe818
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb53ec(void* dst, int v, u32 n);
extern void func_02fbd48c(u32 p);
extern u8* func_02fbe230(void);
extern void func_02fb51e4(u32 code, int v);
extern void func_02fb522c(int a, int b);
u8* ARM7i_02FBE818(u8* item)
{
    u32 pend;
    if (item != 0) {
        pend = 0;
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        if (F32(item, 72) == 0) {
            pend = F32(item, 44);
            F32(item, 44) = 0;
            F32(item, 72) = 1;
            F32(item, 64) = F32(data_02fdcd00, 0x2dc);
            FPTR(data_02fdcd00, 0x2dc) = item;
        }
        func_02fbc828(FPTR(data_02fdcd00, 0x358));
        if (pend != 0)
            func_02fbd48c(pend);
    } else {
        func_02fbc81c(FPTR(data_02fdcd00, 0x358));
        item = FPTR(data_02fdcd00, 0x2dc);
        if (item != 0) {
            F32(data_02fdcd00, 0x2dc) = F32(item, 64);
            func_02fb53ec(item, 0, 100);
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
        } else {
            func_02fbc828(FPTR(data_02fdcd00, 0x358));
            F32(func_02fbe230(), 4) = 110;
            func_02fb51e4(2002, 0);
            func_02fb522c(11, 1);
        }
    }
    return item;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb76c
extern u32 func_02fbb6fc(u8* v, u32 start, u32 end, u32* err);
extern int func_02fbbbc4(u8* v, u32 c);
extern void func_02fbe3f0(int code);
u32 ARM7i_02FBB76C(u8* v, u32 hint)
{
    u32 err;
    u32 c;
    if (hint < 2)
        hint = 2;
    if (hint >= F32(v, 124))
        hint = 2;
    c = func_02fbb6fc(v, hint, F32(v, 124), &err);
    if (err != 0)
        return 0;
    if (c == 0) {
        c = func_02fbb6fc(v, 2, hint, &err);
        if (err != 0)
            return 0;
    }
    if (c == 0) {
        c = func_02fbb6fc(v, F32(v, 124), F32(v, 56) + 1, &err);
        if (err != 0)
            return 0;
    }
    if (c == 0) {
        func_02fbe3f0(7);
        return c;
    }
    if (func_02fbbbc4(v, c) == 0)
        return 0;
    F32(v, 132)--;
    return c;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3604
struct Timer02FA3604 { s32 sec; s32 usec; u32 a; u32 b; u32 c; struct Timer02FA3604* next; };
extern struct Timer02FA3604 data_02fd40cc;
extern struct Timer02FA3604* func_02fa2150(u32 size);
extern void func_02fa2074(struct Timer02FA3604* t);
int ARM7i_02FA3604(s32 sec, s32 usec, u32 c, u32 a, u32 b)
{
    struct Timer02FA3604* t = func_02fa2150(24);
    struct Timer02FA3604* prev;
    struct Timer02FA3604* cur;
    if (t == 0)
        return -1;
    func_02fa2074(t);
    t->sec += sec;
    t->usec += usec;
    while (t->usec >= 1000000) {
        t->sec++;
        t->usec -= 1000000;
    }
    t->a = a;
    t->b = b;
    t->c = c;
    t->next = 0;
    if (data_02fd40cc.next == 0) {
        data_02fd40cc.next = t;
        return 0;
    }
    prev = 0;
    for (cur = data_02fd40cc.next; cur != 0; cur = cur->next) {
        if (t->sec < cur->sec)
            break;
        if (t->sec == cur->sec && t->usec < cur->usec)
            break;
        prev = cur;
    }
    if (prev == 0) {
        prev = &data_02fd40cc;
        t->next = data_02fd40cc.next;
    } else {
        t->next = prev->next;
    }
    prev->next = t;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f90844
extern u8 data_02fced30[];
extern void func_02f92e98(u32* msg);
extern int func_037c5668(void* q, void* msg, int flags);
extern int func_037c5540(void* q, void* msg, int flags);
extern int func_037c583c(void* mutex);
extern void func_037c57e8(void* mutex);
extern u16* func_02f90940(void);
extern void func_02f90a38(u16 v);
extern void func_02f909a4(u16* m);
void ARM7i_02F90844(u32 unused, u32* msg, int flag)
{
    u8* w = data_02fced30;
    u16* m;
    u16 t0, t2;
    int r;
    if (flag != 0)
        return;
    t0 = msg[0];
    t2 = msg[2];
    if (t0 == 10 && t2 == 0) {
        func_02f92e98(msg);
        *(u16*)msg |= 0x8000;
        return;
    }
    if ((u16)msg[0] == 4 && msg[1] == 1)
        r = func_037c5668(w + 0x2158, msg, 0);
    else
        r = func_037c5540(w + 0x2158, msg, 0);
    if (r != 0)
        return;
    if (F32(w, 0x22d0) == 0)
        return;
    if (func_037c583c(w + 0x2298) == 0)
        return;
    m = func_02f90940();
    if (m != 0) {
        m[0] = *(u16*)msg;
        m[1] = 6;
        func_02f90a38(m[0]);
        func_02f909a4(m);
    }
    func_037c57e8(w + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02fa1d14
extern u8 data_02fd40c8;
extern u8* data_02fcbba0;
extern void func_02fa2030(void);
extern void func_02fa232c(u32 a, u32 b, u32 c);
extern void func_037c5518(void* q, void* buf, int n);
extern void func_02fa2288(void* dst, int v, u32 n);
extern void* func_02fa8ca4(void* cfg);
extern void func_037c4d20(void* thread, void* fn, void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
int ARM7i_02FA1D14(u32* p)
{
    u8 buf[40];
    u8* w;
    data_02fd40c8 = 1;
    func_02fa232c(p[1], p[2], 0x30000);
    func_037c5518(data_02fcbba0 + 0x1234, data_02fcbba0 + 0x1254, 8);
    if (p[0] != 0)
        F32(data_02fcbba0, 0) = p[0];
    func_02fa2288(buf, 0, 40);
    F32(buf, 16) = 1;
    FPTR(data_02fcbba0, 128) = func_02fa8ca4(buf);
    w = data_02fcbba0;
    if (FPTR(w, 128) == 0)
        return 1;
    func_037c4d20(w + 132, func_02fa2030, 0, w + 0x1128, 0x1000, F32(w, 0));
    F32(data_02fcbba0 + 0x1000, 0x228) = 1;
    func_037c5030(data_02fcbba0 + 132);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x03042af8
extern u8 data_03046190[524];
extern u32 data_03045d2c;
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042a1c(void* obj, void* data, u32 len);
int ARM7i_03042AF8(void* obj, u32 id, u8* data, u32 len)
{
    u32 chunk;
    u32 type = 3;
    u32 rem;
    func_037c75d4(data_03046190, 0, 524);
    if (data_03045d2c != 0)
        return -1;
    for (rem = len; rem != 0; rem -= chunk) {
        chunk = rem > 500 ? 500 : rem;
        func_037c7668(&type, data_03046190, 4);
        func_037c7668(&id, data_03046190 + 4, 4);
        func_037c7668(&chunk, data_03046190 + 8, 4);
        func_037c7668(data + (len - rem), data_03046190 + 12, chunk);
        if (func_03042a1c(obj, data_03046190, 12 + chunk) != 0)
            return -1;
        id += chunk;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3b3c
struct Tab02FB3B3C {
    u32 enabled;
    u8 pad04[0x30];
    struct { u32 key, val; } ent[50];
    u32 count;
    u32 chain[50];
    u32 nchain;
    u32 pad294;
    u8 bitmap[0x2230];
    u32 lo;
    u32 hi;
};
extern struct Tab02FB3B3C data_02fd410c;
extern void func_02fb51e4(u32 code, int v);
int ARM7i_02FB3B3C(u8* vol, u32 c)
{
    u32 start = c;
    int found = 0;
    int i;
    while (c != 0 && c != (u32)-1) {
        if (!found) {
            for (i = 0; i < (int)data_02fd410c.nchain; i++) {
                if (c == data_02fd410c.chain[i]) {
                    found = 1;
                    data_02fd410c.chain[i] = start;
                    break;
                }
            }
        }
        if (data_02fd410c.lo <= c && c < data_02fd410c.hi) {
            u32 d = c - data_02fd410c.lo;
            data_02fd410c.bitmap[d >> 3] |= (u8)(1 << (d & 7));
        }
        c = ((u32 (*)(u8*, u32))FPTR(FPTR(vol, 0x570), 4))(vol, c);
    }
    if (!found)
        data_02fd410c.chain[data_02fd410c.nchain++] = start;
    if (data_02fd410c.nchain >= 50) {
        if (data_02fd410c.enabled != 0)
            func_02fb51e4(254, 1);
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fafb70
extern int func_02fafe2c(u8* obj, u8** rec);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void ARM7i_Nop_02FB0298(void);
extern void ARM7i_Complete_02FB029C(u8* obj, u8* packet);
extern int ARM7i_02FB03D4(u8* obj, u16* req, u8* out);
extern void func_030428f4(u8* obj, u8* rec, void* list);
struct Config02FAFB70 {
    u16 type;
    u8 pad[10];
    u8* obj;
    void (*notify)(void);
    void (*complete)(u8*, u8*);
    u32 word18, word1c, word20, limit;
};
int ARM7I_02FAFB70(u8* obj)
{
    u8* rec = 0;
    struct Config02FAFB70 cfg;
    u32 st[5];
    u16* d;
    int r = func_02fafe2c(obj, &rec);
    if (r != 0)
        goto out;
    d = (u16*)FPTR(rec, 16);
    if (d[0] != 1 || F32(rec, 24) < 8) {
        r = 19;
        goto out;
    }
    if (d[1] == 0 || d[2] == 0) {
        r = 19;
        goto out;
    }
    F32(obj, 0xdf0) = d[1];
    F32(obj, 0xdf4) = d[2];
    func_037c75d4(&cfg, 0, sizeof(cfg));
    func_037c75d4(st, 0, sizeof(st));
    cfg.notify = ARM7i_Nop_02FB0298;
    cfg.complete = ARM7i_Complete_02FB029C;
    cfg.obj = obj;
    cfg.word18 = 0;
    cfg.word1c = 0;
    cfg.limit = 8;
    cfg.type = 1;
    r = ARM7i_02FB03D4(obj, &cfg.type, (u8*)st);
out:
    if (rec != 0) {
        F32(rec, 16) = F32(rec, 12);
        func_030428f4(obj, rec, obj + 0xddc);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6e68
extern u8 data_02fcbd20[];
extern int func_02fa6768(u8* obj, u32 a, void* key, u32 idx, u32 d, u32 e, u32 f, u32 g, u32 h);
extern void func_02fa6f88(u8* obj, void* key, u32 a, u32 b);
void ARM7i_02FA6E68(u8* obj, u8* key)
{
    u8* def = data_02fcbd20;
    if (F32(obj, 276) != 0)
        return;
    func_02fa6768(obj, 0, def, 0, 0, 0, 0, 0, 0);
    func_02fa6768(obj, 0, def, 1, 0, 0, 0, 0, 0);
    func_02fa6768(obj, 0, def, 2, 0, 0, 0, 0, 0);
    func_02fa6768(obj, 0, def, 3, 0, 0, 0, 0, 0);
    if (key != 0) {
        func_02fa6768(obj, 0, key, 0, 0, 0, 0, 0, 0);
        func_02fa6f88(obj, key, 0, 1);
    }
    F32(obj, 276) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f919c0
extern u8 data_02fced30[];
extern void func_02faae5c(void);
extern int func_037d8f8c(void);
extern void func_037d82c4(void);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02f90a38(u16 v);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* m);
extern void func_02f917cc(int v);
extern void func_037c513c(int v);
void ARM7i_02F919C0(u32* msg)
{
    u8* w;
    u16 a = msg[1];
    u16 b = msg[2];
    u16* m;
    w = data_02fced30;
    func_02faae5c();
    if (func_037d8f8c() != 1) {
        func_037c5794(w + 0x2298);
        func_02f90a38(23);
        func_02f90a38(a);
        m = func_02f90940();
        if (m != 0) {
            m[0] = a;
            m[1] = 10;
            func_02f909a4(m);
        }
        func_037c57e8(w + 0x2298);
        return;
    }
    func_037d82c4();
    if (a == 19 && b != 0 && b == 7) {
        func_02f917cc(0);
        func_037c513c(1);
        func_02f917cc(1);
    }
    func_037c5794(w + 0x2298);
    F16(FPTR(w + 0x2000, 0x2d4), 36) = 1;
    F32(w + 0x3000, 0x914) = 0;
    func_02f90a38(23);
    func_02f90a38(a);
    m = func_02f90940();
    if (m != 0) {
        m[0] = a;
        m[1] = b;
        func_02f909a4(m);
    }
    func_037c57e8(w + 0x2298);
    F32(FPTR(w + 0x2000, 0x2d0), 4) = 0;
    F32(w + 0x2000, 0x2d0) = 0;
    F32(w + 0x2000, 0x2d4) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f99660
extern int func_02f97c0c(u8* p);
extern int func_02f9739c(int c);
extern void func_02f96490(u8* p);
extern void func_02f964f8(u16 n, u8* p);
extern void func_037c072c(int a, int b);
int ARM7i_02F99660(u8* req, u16* reply)
{
    u8* s = SHARED_PTR;
    u8* q = s + 4 + 0x400;
    u16 st;
    u32 i;
    int c;
    F16(q, 4) = reply[1] - 3;
    reply[1] = 3;
    st = F16(s + 0x300, 0x2e);
    if (st != 1 && st != 3 && st != 2)
        return 11;
    if (F16(SHARED_PTR + 0x300, 0x4c) < 32)
        return 1;
    if (F16(req, 22) > 32)
        return 5;
    if (F16(req, 56) > 1)
        return 5;
    if (func_02f97c0c(req + 58) == 0)
        return 5;
    if (F16(req, 74) > 1000)
        return 5;
    if (F16(req, 74) < 10)
        return 5;
    if (F16(req, 76) > 16)
        return 5;
    for (i = 0; i < 16; i++) {
        c = func_02f97c0c(req + 58 + i);
        if (c == 0)
            break;
        if (func_02f9739c(c) == 0)
            return 5;
    }
    func_02f96490(req + 16);
    func_02f964f8(F16(req, 22), req + 24);
    FPTR(q, 24) = req;
    FPTR(q, 28) = (u8*)reply;
    F16(q, 0) = 16;
    func_037c072c(2, 0);
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3fac
struct Name02FB3FAC { u8 data[524]; struct Name02FB3FAC* next; };
struct Tab02FB3FAC {
    u32 enabled;
    u8 pad04[0x2c];
    struct Name02FB3FAC* free;
    struct { u32 key; struct Name02FB3FAC* names; } ent[50];
    u32 count;
};
extern struct Tab02FB3FAC data_02fd410c;
extern int func_02fb96c4(u32* h);
extern u32 func_02fba890(u32 a, u32 b);
extern int func_02fbacf0(void* a, void* b);
extern void func_02fbad90(void* dst, void* src);
extern void func_02fb51e4(u32 code, int v);
int ARM7i_02FB3FAC(u32* h, void* name)
{
    u32 c;
    int i;
    struct Name02FB3FAC* n;
    if (func_02fb96c4(h) != 0)
        return 1;
    c = func_02fba890(h[0], h[1]);
    if (c < 2 || c > F32(h[0], 56))
        c = 0;
    while (c != 0 && c != (u32)-1) {
        if (c < 2 || c > F32(h[0], 56))
            break;
        for (i = 0; i < (int)data_02fd410c.count; i++) {
            if (c != data_02fd410c.ent[i].key)
                continue;
            for (n = data_02fd410c.ent[i].names; n != 0; n = n->next) {
                if (func_02fbacf0(n, name) == 0)
                    break;
            }
            if (n != 0)
                continue;
            n = data_02fd410c.free;
            if (n == 0) {
                if (data_02fd410c.enabled != 0)
                    func_02fb51e4(260, 1);
                return 0;
            }
            data_02fd410c.free = n->next;
            n->next = data_02fd410c.ent[i].names;
            data_02fd410c.ent[i].names = n;
            func_02fbad90(n, name);
        }
        c = ((u32 (*)(u32, u32))FPTR(FPTR(h[0], 0x570), 4))(h[0], c);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9cf68
extern void func_02f970a4(void);
extern void func_02f97b9c(u8* dst, u8* hdr, void* data, u16 len);
extern void func_02f97b38(u8* dst, u8* hdr, u32 len);
extern void func_02f97b58(u8* dst, u8* hdr, void* data, u16 len);
void ARM7i_02F9CF68(u8* dst, u8* src)
{
    if (F16(src, 36) & 0x4000) {
        if (F16(SHARED_PTR + 0x300, 0x50) == 3)
            func_02f970a4();
        if (F16(src, 12) == 0xffff)
            func_02f97b9c(dst, src + 24, src + 60, F16(src, 22));
        else
            func_02f97b9c(dst, src + 24, FPTR(src, 60), F16(src, 22));
        F16(dst, 36) = *(volatile u16*)0x04808044 + (*(volatile u16*)0x04808044 << 8);
        F16(dst, 38) = (*(volatile u16*)0x04808044 & 0xff) | (F16(SHARED_PTR + 0x300, 0x36) << 14);
        if (F16(SHARED_PTR + 0x600, 0x94) & 8) {
            u16* p = (u16*)(((u32)(dst + 12 + F16(src, 34)) - 7) & ~1);
            p[0] = 0;
            p[1] = 0;
        }
    } else {
        if (F16(src, 12) == 0xffff)
            func_02f97b38(dst, src + 24, F16(src, 22) + 36);
        else
            func_02f97b58(dst, src + 24, FPTR(src, 60), F16(src, 22));
    }
    if (F16(SHARED_PTR + 0x600, 0x94) & 4) {
        u16* p = (u16*)(((u32)(dst + 12 + F16(src, 34)) - 1) & ~3);
        p[0] = 0xb6b8;
        p[1] = 0x1d46;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9d144
struct Fc02F9D144 { u16 lo:8; u16 b8:1; u16 mid:5; u16 b14:1; u16 b15:1; };
extern void func_02f98a6c(void);
extern void func_02f9cd08(u8* list, u8* hdr);
extern int func_02f98eb8(u16 v);
extern void func_02f98c34(u16 v);
extern void func_02f9cd40(int v);
extern int func_02f98f84(u16 v);
extern void func_02f96bcc(int v);
void ARM7i_02F9D144(u8* frame, int flag)
{
    u8* s = SHARED_PTR;
    u8* a = s + 404;
    u8* b = s + 836;
    u8* hdr = frame - 16;
    func_02f98a6c();
    if (!(F16(frame, 8) & 2)) {
        u16 v;
        F32(s, 0x540)++;
        if (((struct Fc02F9D144*)(frame + 20))->b8)
            v = F16(frame, 36);
        else
            v = F16(frame, 24);
        if (v & 1)
            F32(s, 0x554)++;
        else
            F32(s, 0x550)++;
    } else {
        F32(s, 0x544)++;
    }
    if (((struct Fc02F9D144*)(frame + 20))->b14)
        F32(s, 0x558)++;
    func_02f9cd08(a, hdr);
    F16(SHARED_PTR + 0x400, 44) = 0;
    if (func_02f98eb8(F16(frame, 2)) != 0 && !(F16(frame, 20) & 0x2000))
        func_02f98c34(F16(frame, 2));
    if (flag == 0)
        return;
    if (F16(a, 8) != 0) {
        func_02f9cd40(0);
        return;
    }
    if ((u16)(F16(b, 12) - 2) > 1)
        return;
    if (F16(b, 8) != 0x40)
        return;
    if (F16(b, 14) == 0)
        return;
    if (func_02f98f84(F16(b, 136)) != 0 || F16(b, 142) != 0)
        return;
    func_02f96bcc(1);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2674
extern u16 data_02fcc1c4;
extern void* data_02fe15f8;
extern u32 data_037fc4bc;
extern u8 data_02fdd2a0[];
extern void func_02fc30e8(void);
extern void func_02fc36dc(void);
extern void func_02fc3664(void);
extern void func_02fc3848(void);
extern void func_037ddc7c(u16 ch);
extern void func_037ddd80(u16 ch, u32 v);
extern void func_037ddd70(u16 ch, u32 v);
extern void func_037ddbf4(u16 ch, void* src, volatile void* dst, u32 size, void* cb, void* arg, u32 flags);
extern void func_037ddb24(u16 ch, void* src, volatile void* dst, u32 size, void* cb, void* arg, u32 flags);
extern void func_03043748(u8* buf, u32 n, u32 c);
void ARM7i_02FC2674(u8* buf, u32 n, u32 c)
{
    u16 dma = data_02fcc1c4;
    if (dma == 0xff && n > 1)
        *(volatile u16*)0x04004900 = (*(volatile u16*)0x04004900 & ~0x800) | 0x1000;
    else
        *(volatile u16*)0x04004900 = *(volatile u16*)0x04004900 & ~0x1800;
    *(volatile u16*)0x04004904 = data_037fc4bc;
    *(volatile u16*)0x04004908 = n;
    *(volatile u16*)0x04004900 |= 2 | 0x400;
    *(volatile u16*)0x040048d8 = 2;
    if (n > 1) {
        if (data_02fcc1c4 != 0xff) {
            func_037ddc7c(data_02fcc1c4);
            func_037ddd80(data_02fcc1c4, 128);
            func_037ddd70(data_02fcc1c4, 0x70000);
            if (F32(data_02fdd2a0, 52) & 0x40)
                func_037ddbf4(data_02fcc1c4, buf, (volatile void*)0x0400490c, data_037fc4bc * (n - 1), func_02fc30e8, 0, 0x8000000);
            else
                func_037ddb24(data_02fcc1c4, buf + data_037fc4bc, (volatile void*)0x0400490c, data_037fc4bc * (n - 1), func_02fc30e8, 0, 0x8000000);
        } else {
            if (F32(data_02fdd2a0, 52) & 0x40)
                data_02fe15f8 = (void*)func_02fc36dc;
            else
                data_02fe15f8 = (void*)func_02fc3664;
        }
    } else {
        data_02fe15f8 = (void*)func_02fc3848;
    }
    func_03043748(buf, n, c);
}
#endif

#if ARM7I_FUNCTION == 0x02f8fb34
extern u8 data_02fce79c[];
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02f8d854(void);
extern void func_02f88674(void);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_02f8878c(void);
extern void func_02f8f4c4(u32 v);
extern void func_037c7448(u32 v, void* dst, u32 n);
extern void func_02f89c60(void);
extern void func_037c5770(void* p);
extern void func_02f8d840(void);
extern void func_037cd8a0(int v);
void ARM7i_02F8FB34(u32 flags)
{
    u8* cfg;
    int reset;
    u32 s;
    u8* st;
    int i;
    st = FPTR(data_02fce79c, 0x550);
    cfg = FPTR(data_02fce79c, 0x54c);
    reset = 0;
    s = func_037c6ec0();
    if (F32(st, 12) == 1) {
        F32(st, 12) = 0;
        reset = 1;
        func_02f8d854();
        func_02f88674();
    }
    F16(st, 0x182) = 0;
    F16(st, 134) = 0;
    F32(st, 20) = 0;
    F32(st, 16) = 0;
    F32(st, 28) = 0;
    F16(st, 206) = 0;
    F16(st, 194) = 0;
    F16(st, 88) = 1;
    F16(st, 90) = 1;
    F16(st, 92) = 6;
    F16(st, 152) = 0;
    F16(st, 146) = 0;
    F16(st, 148) = 0;
    F16(st, 154) = 0;
    F16(st, 156) = 0;
    F16(st, 0x7c0) = F16(st, 88);
    F16(st, 0x7c2) = F16(st, 90);
    F16(st, 0x7c4) = F16(st, 92);
    F16(st, 0x7ca) = F16(st, 152);
    F16(st, 0x7c6) = F16(st, 146);
    F16(st, 0x7c8) = F16(st, 148);
    F16(st, 0x7cc) = F16(st, 154);
    F32(st, 408) = 0;
    F16(st, 0x196) = 0;
    func_037c75d4(st + 412, 0, 80);
    func_02f8878c();
    F16(st, 64) = 260;
    F16(st, 66) = 240;
    F16(st, 68) = 1000;
    F16(st, 70) = 0;
    F32(st, 72) = 523;
    F32(st, 76) = 0;
    F32(st, 80) = 0;
    F32(st, 84) = 0;
    F16(st, 198) = 0;
    F16(st, 0x1ee) = 1;
    F32(st, 200) = flags;
    func_037c6ed4(s);
    if (reset)
        func_02f8f4c4(0xffff);
    for (i = 0; i < 32; i++)
        F32(cfg + i * 16, 208) = 0x8000;
    func_037c7448(1, st + 504, 256);
    func_02f89c60();
    func_037c5770(st + 0x71c);
    func_02f8d840();
    F32(data_02fce79c, 0x590) = 1;
    if (!(flags & 2))
        func_037cd8a0(15);
    F16(st, 0) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f93cf8
struct Cfg02F93CF8 { void* cb1; void* cb2; u32 w; u32 x, y, z; };
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern u8* data_02fffdfc;
extern int func_02face2c(u32 h);
extern void func_02faae5c(void);
extern int func_02fab1a0(u32 h);
extern int func_037d8f8c(void);
extern void func_037d82c4(void);
extern int func_037d82d0(Arm7NetworkConfig x, unsigned int unused);
extern int func_037d8e94(u32 a, u32 b);
extern void func_02f94368(void);
extern void func_02f941a8(void);
extern void func_02f9443c(void);
extern void func_02faad3c(struct Cfg02F93CF8* c);
extern void func_02fad168(int a, void* cb);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02f90a38(u16 v);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* m);
void ARM7i_02F93CF8(void)
{
    u8* w = data_02fced30;
    u32 h = F32(FPTR(data_02fd0d30, 724), 40);
    u16 err;
    u16* m;
    Arm7NetworkConfig x;
    struct Cfg02F93CF8 cfg;
    if (func_02face2c(h) != 0) {
        err = 9;
        goto fail;
    }
    func_02faae5c();
    if (func_02fab1a0(h) != 0) {
        err = 9;
        goto fail;
    }
    if (func_037d8f8c() != 1) {
        err = 10;
        goto fail;
    }
    func_037d82c4();
    err = 3;
    x.arena = F32(w, 0);
    x.heap = F32(w, 4);
    x.clock = F32(w, 8);
    x.receiver_priority = F32(w, 8);
    x.priority = F32(w, 8);
    if (func_037d82d0(x, err) != 1) {
        err = 10;
        goto fail;
    }
    if (func_037d8e94(err, F32(w + 0x2000, 0x2c8)) != 1) {
        err = 10;
        goto fail;
    }
    cfg.w = F32(w, 8);
    cfg.cb1 = func_02f94368;
    cfg.cb2 = func_02f941a8;
    cfg.x = F32(data_02fffdfc, 484);
    cfg.y = F32(data_02fffdfc, 488);
    cfg.z = F32(data_02fffdfc, 492);
    func_02faad3c(&cfg);
    func_02fad168(0, func_02f9443c);
    return;
fail:
    func_037c5794(w + 0x2298);
    func_02f90a38(1);
    m = func_02f90940();
    if (m != 0) {
        m[0] = 1;
        m[1] = err;
        func_02f909a4(m);
    }
    func_037c57e8(w + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02fc1534
extern u8 data_02fcc1c4[];
extern u32 data_037fc4bc;
extern u8 data_02fdd468[], data_02fdd424[];
extern int func_02fc4bc8(u16 v, u32 mask);
extern void func_02fc0bc8(u32 code);
extern u32 func_02fc1688(void);
extern int func_02fc1144(u8* p);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern void func_02fc0fc0(void);
extern void func_02fc2258(void);
extern void func_02fc4664(void);
u32 ARM7i_02FC1534(u32 mask)
{
    u8* p;
    u8* dst;
    u32 r;
    u32 v;
    if (mask & 1) {
        if (func_02fc4bc8(*(volatile u16*)0x0400481c, 32) != 0) {
            func_02fc0bc8(0x400);
            F32(FPTR(data_02fcc1c4, 8), 52) = func_02fc1688();
        }
    }
    if (mask & 2) {
        func_02fc0bc8(0x401);
        if (func_02fc1144(FPTR(data_02fcc1c4, 8)) == 0)
            goto tail;
        p = FPTR(data_02fcc1c4, 4);
        if (p == 0 || F16(p, 66) != 1 || func_02fc1144(p) != 0) {
            F32(FPTR(data_02fcc1c4, 8), 52) = func_02fc1688();
        } else {
            r = 512;
            data_037fc4bc = r;
            p = FPTR(data_02fcc1c4, 4);
            if (p != 0) {
                switch (F16(p, 66)) {
                case 0:
                    dst = data_02fdd468;
                    break;
                case 1:
                    dst = data_02fdd424;
                    break;
                default:
                    goto check;
                }
                func_037c7668(p, dst, 68);
                r = 0;
                if (FPTR(data_02fcc1c4, 8) == dst) {
                    *(volatile u16*)0x04004824 = F16(FPTR(data_02fcc1c4, 8), 60);
                    *(volatile u16*)0x04004828 = F16(FPTR(data_02fcc1c4, 8), 62);
                }
            }
check:
            if (r != 0) {
                v = 0x200;
                goto store;
            }
        }
        func_02fc0fc0();
    }
tail:
    func_02fc2258();
    func_02fc4664();
    v = F32(FPTR(data_02fcc1c4, 8), 52);
store:
    F32(FPTR(data_02fcc1c4, 8), 52) = v;
    return F32(FPTR(data_02fcc1c4, 8), 52);
}
#endif

#if ARM7I_FUNCTION == 0x02fbf248
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern int func_02fbe40c(void);
extern void func_02fb53ec(void* dst, int v, u32 n);
extern int func_02fb6a34(u8* path);
extern u8* func_02fb28c0(int drv);
extern int func_02fb7bf0(void* a, void* b, u32* cl, u8* path);
extern void func_02fb6b28(int drv);
extern void func_02fb5394(void* dst, const void* src, u32 n);
extern int func_02fb9698(u32 h);
extern u8* func_02fb8780(int a, u32 h, void* name, u32* cl, int b);
extern void func_02fbf51c(u8* ctx, u8* attr, u32 mode);
extern void func_02fb954c(void* p);
extern void func_02fb95e0(u32 h);
int ARM7i_02FBF248(u8* ctx, u8* attr, u8* path, u32 mode)
{
    u32 cl;
    int drv;
    u8* vol;
    if (data_02fdcd00 == 0)
        return 0;
    func_02fbe3f0(0);
    func_02fb53ec(ctx, 0, 0x648);
    drv = func_02fb6a34(path);
    if (drv < 0)
        return 0;
    vol = func_02fb28c0(drv);
    if (func_02fb7bf0(vol + 152, vol + 676, &cl, path) == 0) {
        func_02fb6b28(drv);
        func_02fbe3f0(10);
        return 0;
    }
    func_02fb5394(ctx + 560, vol + 676, 512);
    func_02fb5394(ctx + 1072, &cl, 4);
    func_02fb5394(ctx + 1076, vol + 152, 524);
    FPTR(ctx, 1604) = ARM7I_02FB8558(vol + 152);
    if (F32(ctx, 1604) != 0) {
        if (func_02fb9698(F32(ctx, 1604)) != 0) {
            FPTR(ctx, 1600) = func_02fb8780(0, F32(ctx, 1604), vol + 676, &cl, 1);
            if (FPTR(ctx, 1600) != 0) {
                *attr = F8(FPTR(FPTR(ctx, 1600), 4), 12);
                func_02fbf51c(ctx, attr, mode);
                F32(ctx, 552) = drv;
                func_02fb954c(FPTR(FPTR(ctx, 1600), 4));
                F32(FPTR(ctx, 1600), 4) = 0;
                F32(ctx, 556) = F32(vol, 8);
                func_02fb6b28(drv);
                return 1;
            }
            if (func_02fbe40c() == 6)
                func_02fbe3f0(0);
        } else {
            func_02fbe3f0(102);
        }
    }
    if (F32(ctx, 1604) != 0)
        func_02fb95e0(F32(ctx, 1604));
    func_02fb53ec(ctx, 0, 0x648);
    func_02fb6b28(drv);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x030412a4
struct Buf030412A4 { struct Buf030412A4* next; struct Buf030412A4* link; u16 kind; u16 pad; u32 x0c; u32 flags; s32 lim20; s32 min24; s32 lim28; s32 used; s32 pend; s32 need; };
struct Pool030412A4 { u32 x0; s32 free; struct Buf030412A4* list; };
extern void ARM7i_Gap_02FB1F88(struct Pool030412A4* obj, struct Buf030412A4* n, s32 v);
void ARM7i_030412A4(struct Pool030412A4* obj, struct Buf030412A4* item, u32 mode)
{
    s32 want = 0;
    switch (mode) {
    case 0:
        for (; item != 0; item = item->next) {
            if (item->pend > 0) {
                item->used += item->pend;
                item->pend = 0;
                if (item->used > item->lim28)
                    ARM7i_Gap_02FB1F88(obj, item, item->lim28);
                if (item->used > item->lim20)
                    ARM7i_Gap_02FB1F88(obj, item, item->lim20);
            }
        }
        break;
    case 1:
        for (; item != 0; item = item->next) {
            if (item->kind != 256 && !(item->flags & 0x80000000))
                ARM7i_Gap_02FB1F88(obj, item, want);
        }
        break;
    case 2:
        if (item->kind != 256) {
            s32 need = item->need;
            s32 free = obj->free;
            want = need * 2;
            if (free < need * 2) {
                want = need;
                if (free <= need)
                    want = free;
            }
            if (want < need) {
                struct Buf030412A4* n;
                for (n = obj->list; n != item; n = n->link) {
                    s32 v = n->lim28 - (need - free);
                    if (v >= n->min24) {
                        ARM7i_Gap_02FB1F88(obj, n, v);
                        need = item->need;
                        free = obj->free;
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
            obj->free -= want;
        }
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8b144
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* m);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern u8* func_02f89f78(void* buf, u8* mac, int n);
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 s);
extern void func_02f8c7a8(int a, u16 id, u8* mac);
extern u8* func_02f89d28(void* buf, int v);
extern void func_02f8b2fc(u32 code);
extern u8* func_02f8a814(void* buf);
extern void func_037c75d4(void* dst, int v, u32 n);
extern void func_02f8878c(void);
void ARM7i_02F8B144(void)
{
    u8 mac[8];
    u8 buf[512];
    u8* st = FPTR(data_02fce79c, 0x550);
    u16* m;
    int i;
    int j;
    u32 s;
    if (F16(st, 0) != 7) {
        m = func_037dd618();
        m[0] = 9;
        m[1] = 3;
        func_037dd5cc(m);
        return;
    }
    F16(st, 246) = 0;
    for (i = 1; i < 16; i++) {
        if (F16(st, 0x182) & (1 << i)) {
            func_037c7668(st + 296 + (i - 1) * 6, mac, 6);
            for (j = 0; j < 2; j++) {
                u16 r = F16(func_02f89f78(buf, mac, 3), 4);
                if (r == 0)
                    break;
                if (r != 7 && r != 12)
                    break;
            }
            s = func_037c6ec0();
            if (F16(st, 0x182) & (1 << i)) {
                F16(st, 0x182) &= (u16)~(1 << i);
                F16(st, 134) &= (u16)~(1 << i);
                F32(st + i * 8, 1848) = 0;
                F32(st + i * 8, 1852) = 0;
                func_037c6ed4(s);
                func_02f8c7a8(1, i, mac);
            } else {
                func_037c6ed4(s);
            }
        }
    }
    if (F16(func_02f89d28(buf, 1), 4) != 0) {
        func_02f8b2fc(0);
        return;
    }
    F16(st, 194) = 0;
    F16(st, 0) = 3;
    if (F16(func_02f8a814(buf), 4) != 0) {
        func_02f8b2fc(0x302);
        return;
    }
    F16(st, 0) = 2;
    F32(st, 408) = 0;
    F16(st, 0x196) = 0;
    func_037c75d4(st + 412, 0, 80);
    func_02f8878c();
    m = func_037dd618();
    m[0] = 9;
    m[1] = 0;
    func_037dd5cc(m);
}
#endif
