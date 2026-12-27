/* ARM7i autoload-1 functions 0x02f9d744..0x02fa4a00, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define S16(p, off) (*(s16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define REG16(addr) (*(volatile u16*)(addr))

/* Work block pointers read through ROM pool words. */
extern u8* data_0380fff4;
extern u8* data_02fcbba0;
#define G data_02fcbba0
struct S40cc { u32 f0; u32 f4; u8 pad8[8]; u8* f10; u8* f14; u8 pad18[4]; u8* f1c; u8 pad20[8]; u32 f28; };
extern struct S40cc data_02fd40cc;

extern void func_037c70d4(void);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7448(u16 value, void* dst, u32 size);
extern int func_037c5540(void* queue, int message, int flags);
extern void func_02fa21e0(void* p);
extern void* func_02fa2230(void* dst, const void* src, u32 size);
extern void* func_02fa2150(u32 size);

#if ARM7I_FUNCTION == 0x02fa20d4
int ARM7i_02FA20D4(void)
{
    func_037c70d4();
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9de60
extern void func_02f9de78(void);
extern void func_02f9cd40(int);
void ARM7i_02F9DE60(void)
{
    func_02f9de78();
    func_02f9cd40(1);
}
#endif

#if ARM7I_FUNCTION == 0x02fa2314
extern void func_037c7ba4(void* dst, const void* src, u32 n);
void* ARM7i_02FA2314(void* dst, const void* src, u32 n)
{
    func_037c7ba4(dst, src, n);
    return dst;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2030
extern void func_02fa8dec(u32);
void ARM7i_02FA2030(void)
{
    func_02fa8dec(F32(G, 0x80));
}
#endif

#if ARM7I_FUNCTION == 0x02fa2f4c
extern void func_02f93b0c(void* p);
void* ARM7i_02FA2F4C(u8* p)
{
    func_02f93b0c(p + 4);
    return p + 4;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2230
void* ARM7i_Copy_02FA2230(void* dst, const void* src, u32 size)
{
    func_037c7668(src, dst, size);
    return dst;
}
#endif

#if ARM7I_FUNCTION == 0x02fa32ec
void ARM7i_02FA32EC(u8* p)
{
    F32(p, 0x5c) = 3;
    F32(p, 0x50) = 24;
    F32(p, 0x54) = 30;
    F32(p, 0x58) = 3;
}
#endif

#if ARM7I_FUNCTION == 0x02fa1a48
void ARM7i_02FA1A48(void)
{
    func_037c7448(0, data_0380fff4 + 0x23c, 200);
}
#endif

#if ARM7I_FUNCTION == 0x02fa4160
int ARM7i_02FA4160(u8* p, void* dst)
{
    func_02fa2230(dst, p + 17, 6);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9dfbc
void ARM7i_02F9DFBC(void)
{
    u8* s = data_0380fff4 + 0xa4;
    REG16(0x04808080) = 0;
    F16(s, 0x400) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa204c
extern void func_037c513c(int);
void ARM7i_02FA204C(int a, int b)
{
    func_037c513c(a * 1000 + b / 1000);
}
#endif

#if ARM7I_FUNCTION == 0x02fa3350
extern void func_02fa33a4(u8* p, u32 v);
void ARM7i_02FA3350(u8* p, u8* node)
{
    func_02fa33a4(p, F32(node, 0));
    FPTR(node, 0xc) = FPTR(p, 0x44);
    FPTR(p, 0x44) = node;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3e70
extern void func_037ce034(u32, u32, u32, u32, u32);
void ARM7i_02FA3E70(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    func_037ce034(e, c, d, a, b);
}
#endif

#if ARM7I_FUNCTION == 0x02fa2124
void* ARM7i_Calloc_02FA2124(u32 size)
{
    void* p = func_02fa2150(size);
    if (p != 0)
        func_037c75d4(p, 0, size);
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3378
void ARM7i_02FA3378(u8* p)
{
    if (p != 0) {
        func_02fa21e0(FPTR(p, 0));
        func_02fa21e0(FPTR(p, 4));
        func_02fa21e0(p);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa4340
extern void func_02fa3574(s32);
void ARM7i_02FA4340(u8* p)
{
    if (p != 0) {
        if (S32(p, 0x24) >= 0)
            func_02fa3574(S32(p, 0x24));
        func_02fa21e0(p);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9d8b4
void ARM7i_02F9D8B4(u8* p)
{
    u32 n = (u8)F16(FPTR(p, 8), 4);
    u8* g = data_0380fff4;
    if (n == 0)
        F32(g, 0x5ac)++;
    else
        F32(g, 0x5a8) += n;
    F16(p, 4)++;
    F16(p, 0) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9df7c
void ARM7i_02F9DF7C(void)
{
    u8* s = data_0380fff4 + 0xa4;
    F16(s, 0x400) = 1;
    REG16(0x04808080) = ((F32(s, 0x408) & 0x3fff) >> 1) | 0x8000;
}
#endif

#if ARM7I_FUNCTION == 0x02f9e438
int ARM7i_02F9E438(void)
{
    u8* g = data_0380fff4;
    return F16(g, 0x1a8) < 24 - F16(g, 0x53c);
}
#endif

#if ARM7I_FUNCTION == 0x02fa1a6c
void ARM7i_02FA1A6C(void)
{
    u8* s = data_0380fff4 + 0x23c;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (F16(s, 0x30) != 0) {
            F16(s, 0x30)--;
            if (F16(s, 0x30) == 0)
                F16(s, 0) = 0;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa1b58
extern void func_037da1c8(void* status);
extern void func_037da88c(void);
void ARM7i_02FA1B58(void)
{
    volatile u32 status[2];
    for (;;) {
        func_037da1c8((void*)status);
        if (status[0] & 0x20)
            func_037da88c();
        else if (!(status[0] & 1))
            break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa20e8
extern void func_037c7014(void* buf);
int ARM7i_02FA20E8(void* dst, u32 size)
{
    u8 buf[32];
    func_037c7014(buf);
    func_037c7668(buf, dst, size);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2150
extern void* func_037c5ca4(u32, u32, u32);
void* ARM7i_Alloc_02FA2150(u32 size)
{
    void* p;
    if (size == 0)
        return 0;
    p = func_037c5ca4(F32(G, 0x122c), F32(G, 0x1230), size);
    if (p == 0)
        func_037c70d4();
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2250
void* ARM7i_02FA2250(void* dst, void* src, u32 size)
{
    func_037c7668(src, dst, size);
    func_037c75d4(src, 0, size);
    return dst;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2288
void* ARM7i_Fill_02FA2288(void* p, u32 value, u32 size)
{
    if (value == 0)
        func_037c75d4(p, 0, size);
    else if (!(value & 0xff00))
        func_037c75d4(p, value & 0xff, size);
    else
        func_037c7448((u16)value, p, size);
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fa22d0
extern u32 func_037c7c80(const char* s);
char* ARM7i_StrDup_02FA22D0(const char* s)
{
    u32 len;
    char* d;
    if (s == 0)
        return 0;
    len = func_037c7c80(s);
    d = func_02fa2150(len + 1);
    if (d != 0)
        func_037c7668(s, d, len + 1);
    return d;
}
#endif

#if ARM7I_FUNCTION == 0x02fa232c
u32 ARM7i_02FA232C(u32 a, u32 b)
{
    F32(G, 0x122c) = a;
    F32(G, 0x1230) = b;
    return F32(G, 0x1230);
}
#endif

#if ARM7I_FUNCTION == 0x02fa235c
void ARM7i_02FA235C(u16* m)
{
    if (func_037c5540(G + 0x2078, m[1] != 0 ? -1 : 1, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fa30d4
void ARM7i_02FA30D4(u16* m)
{
    if (func_037c5540(G + 0x2078, m[1] != 0 ? -1 : 1, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fa3118
void ARM7i_02FA3118(u16* m)
{
    if (func_037c5540(G + 0x2078, m[1] != 0 ? -1 : 1, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fa2abc
int ARM7i_02FA2ABC(int a)
{
    switch (a) {
    case 1:
    case 4:
        return 0;
    case 2:
        return 1;
    case 3:
        return 3;
    default:
        return 7;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa2d0c
int ARM7i_02FA2D0C(int unused, void* dst)
{
    u8* p = FPTR(G, 0x2074);
    if (p != 0)
        func_037c7668(p + 4, dst, 6);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3234
void ARM7i_02FA3234(u8* p)
{
    func_02fa21e0(FPTR(p, 0x10));
    func_02fa21e0(FPTR(p, 0x18));
    func_02fa21e0(FPTR(p, 0x4c));
    func_02fa21e0(FPTR(p, 0xdc));
    func_02fa21e0(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fa3310
extern int func_037c7ca0(const char*, const char*);
u8* ARM7i_02FA3310(u8* p, const char* name)
{
    u8* n;
    for (n = FPTR(p, 0x44); n != 0; n = FPTR(n, 0xc)) {
        if (func_037c7ca0((const char*)FPTR(n, 0), name) == 0)
            return n;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3b70
void ARM7i_02FA3B70(void)
{
    data_02fd40cc.f28 = 1;
    if (func_037c5540(G + 0x1234, 5, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fa3c08
void ARM7i_02FA3C08(void)
{
    F32(G, 0x228c) = 1;
    if (func_037c5540(G + 0x1234, 3, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02f9d744
void ARM7i_02F9D744(u16* p)
{
    u8* g = data_0380fff4;
    F32(g, 0x548) += (u8)p[2];
    if (!(p[0] & 2)) {
        F32(g, 0x540)++;
        F32(g, 0x550)++;
    } else {
        F32(g, 0x544)++;
    }
    F16(data_0380fff4, 0x454) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9d96c
extern u32 func_037c43d4(u32 mask);
extern void func_037c2d7c(void);
extern void func_037c4364(u32 saved);
void ARM7i_02F9D96C(void)
{
    u8* s = data_0380fff4 + 0x42c;
    u32 saved = func_037c43d4(0x1000000);
    REG16(0x048080b4) = 2;
    if (F16(s, 0x3c) != 0)
        func_037c2d7c();
    func_037c4364(saved);
}
#endif

#if ARM7I_FUNCTION == 0x02f9da64
struct Slot { u16 active; u16 pad; u32 w4; u16* src; u8* arg; void (*callback)(u8*, int); };
void ARM7i_02F9DA64(int i)
{
    struct Slot* slot = (struct Slot*)(data_0380fff4 + 0x42c) + i;
    if (slot->active != 0) {
        if (*slot->src == 0)
            F16(slot->arg, 8) = 2;
        else
            F16(slot->arg, 8) = *slot->src;
        slot->callback(slot->arg, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9ed04
extern void func_02f96ff8(void* dst, void* a, void* b);
void ARM7i_02F9ED04(u16 kind)
{
    u16* m = (u16*)FPTR(data_0380fff4, 0x45c);
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[5] = 20;
    m[6] = 164;
    m[7] = kind | 0xc000;
    func_02f96ff8(m + 8, data_0380fff4 + 936, data_0380fff4 + 804);
}
#endif

#if ARM7I_FUNCTION == 0x02f9ed5c
extern u16 func_02f97470(void);
extern void func_02f9702c(void* dst, u32 b, void* c, void* d);
void ARM7i_02F9ED5C(u8* p, u32 b)
{
    u8* g;
    func_037c7448(0, p, 44);
    F16(p, 16) = func_02f97470();
    g = data_0380fff4;
    func_02f9702c(p + 24, b, g + 804, g + 936);
}
#endif

#if ARM7I_FUNCTION == 0x02fa1b90
extern u8 func_02f97c0c(u32 offset);
extern void func_02f97be0(u8* dst, u8 value);
void ARM7i_02FA1B90(u32 offset, int n, u8* dst)
{
    u8* base = FPTR(data_0380fff4, 0x318);
    u32 src;
    if (base != 0) {
        src = (u32)(base + offset) - 42;
        while (n != 0) {
            func_02f97be0(dst++, func_02f97c0c(src++));
            n--;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa1bf0
extern void func_037cc774(void* mutex);
extern void func_037cc7d8(void* mutex);
extern void func_02fa1b58(void);
extern void func_037da230(u32 a, u32 b, u32 c);
void ARM7i_02FA1BF0(u32 a, u32 b, u32 c)
{
    func_037cc774(FPTR(data_0380fff4, 0x314));
    func_02fa1b58();
    func_037da230(a, b, c);
    func_037cc7d8(FPTR(data_0380fff4, 0x314));
}
#endif

#if ARM7I_FUNCTION == 0x02fa2074
typedef unsigned long long u64;
extern u64 func_037c6408(void);
int ARM7i_02FA2074(u32* out)
{
    int ms = (int)((func_037c6408() << 6) / 0x82ea);
    out[1] = ms % 1000 * 1000;
    out[0] = (u32)ms / 1000;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2194
void* ARM7i_Realloc_02FA2194(void* old, u32 size)
{
    void* p = func_02fa2150(size);
    if (p == 0)
        return 0;
    if (old == 0)
        return p;
    func_037c7668(old, p, size);
    func_02fa21e0(old);
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fa21e0
extern void func_037c5db8(u32, u32, void*);
extern int func_037c5fa0(u32, u32);
void ARM7i_Free_02FA21E0(void* p)
{
    if (p != 0) {
        func_037c5db8(F32(G, 0x122c), F32(G, 0x1230), p);
        if (func_037c5fa0(F32(G, 0x122c), F32(G, 0x1230)) == -1)
            func_037c70d4();
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa258c
extern int func_02f90c18(int command, void* request);
void ARM7i_02FA258C(void)
{
    struct { u32 w0; u32 w4; } request;
    request.w4 = 0;
    func_02f90c18(28, &request);
    if (func_037c5540(G + 0x2078, 1, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02fa2d44
u16 ARM7i_02FA2D44(int unused, void* dst)
{
    u8* p = FPTR(G, 0x2074);
    if (p != 0)
        func_037c7668(p + 12, dst, F16(p, 10));
    else
        return 0;
    return F16(FPTR(G, 0x2074), 10);
}
#endif

#if ARM7I_FUNCTION == 0x02fa2d94
extern int func_02f90c18(int command, void* request);
extern void ARM7i_02FA235C(u16* m);
extern void func_037c55cc(void* queue, void* out, int flags);
int ARM7i_02FA2D94(void)
{
    struct { u32 w0; void (*callback)(u16*); } request;
    u32 reply;
    request.callback = ARM7i_02FA235C;
    if (func_02f90c18(29, &request) == 1)
        func_037c55cc(G + 0x2078, &reply, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2de4
extern int func_02f90c18(int command, void* request);
extern void ARM7i_02FA235C(u16* m);
extern void func_037c55cc(void* queue, void* out, int flags);
int ARM7i_02FA2DE4(void)
{
    struct { u32 w0; void (*callback)(u16*); } request;
    u32 reply;
    request.callback = ARM7i_02FA235C;
    if (func_02f90c18(29, &request) == 1)
        func_037c55cc(G + 0x2078, &reply, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2f68
extern int func_02f90c18(int command, void* request);
extern void ARM7i_02FA30D4(u16* m);
extern void func_037c55cc(void* queue, void* out, int flags);
int ARM7i_02FA2F68(int unused, u32 arg)
{
    struct { u32 w0; u32 arg; void (*callback)(u16*); } request;
    u32 reply;
    int result;
    request.arg = arg;
    request.callback = ARM7i_02FA30D4;
    if (func_02f90c18(26, &request) != 1) {
        result = 1;
    } else {
        result = 0;
        func_037c55cc(G + 0x2078, &reply, 1);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fa340c
extern void* func_02fa2124(u32 size);
extern char* func_02fa22d0(const char* s);
u8* ARM7i_02FA340C(const char* a, const char* b)
{
    u8* p = func_02fa2124(72);
    if (p == 0)
        return 0;
    F32(p, 12) = 1;
    F32(p, 16) = 1;
    F32(p, 32) = 1;
    if (a != 0)
        FPTR(p, 24) = (u8*)func_02fa22d0(a);
    if (b != 0)
        FPTR(p, 48) = (u8*)func_02fa22d0(b);
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3470
extern u8 data_02fd40d0[];
extern void func_037c65a8(void* p);
int ARM7i_02FA3470(u32 x)
{
    func_037c75d4(data_02fd40d0, 0, 44);
    data_02fd40cc.f4 = x;
    func_037c65a8(G + 0x2260);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3bb8
void ARM7i_02FA3BB8(void)
{
    struct S40cc* s = &data_02fd40cc;
    u8* n = s->f14;
    while (n != 0) {
        u8* t = n;
        n = FPTR(n, 20);
        func_02fa21e0(t);
    }
    if (s->f10 != 0)
        func_02fa21e0(s->f10);
    if (s->f1c != 0)
        func_02fa21e0(s->f1c);
}
#endif

#if ARM7I_FUNCTION == 0x02fa4260
typedef void (*SendFunc)(u32 ctx, u8* addr, u8* data, u32 size);
void ARM7i_02FA4260(int unused, u8* p)
{
    u8 addr[8];
    func_02fa2230(addr, FPTR(G, 0x1274) + 6, 6);
    ((SendFunc)F32(p, 24))(F32(p, 28), addr, FPTR(G, 0x1274) + 14, F32(G, 0x1278) - 14);
}
#endif
