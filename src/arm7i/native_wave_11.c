/* ARM7i functions of partition 11, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

#define REG32(a) (*(volatile u32*)(a))
#define REG16(a) (*(volatile u16*)(a))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define WORK (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02fbc810
extern int func_02fb5180(int a, int b, int c, int d);
int ARM7i_02FBC810(int a, int b, int c, int d)
{
    return func_02fb5180(a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc81c
extern int func_037c5794(int a, int b, int c, int d);
int ARM7i_02FBC81C(int a, int b, int c, int d)
{
    return func_037c5794(a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe40c
extern u8* func_02fbe230(void);
u32 ARM7i_02FBE40C(void)
{
    return F32(func_02fbe230(), 4);
}
#endif

#if ARM7I_FUNCTION == 0x03041dd0
extern int func_03041648(int a, int b);
int ARM7i_03041DD0(int unused, int a)
{
    return func_03041648(a, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b1f8
extern int func_02f96224(u32 a);
int ARM7i_02F9B1F8(u8* a, u8* b)
{
    F16(b, 2) = 1;
    return func_02f96224(F16(a, 16));
}
#endif

#if ARM7I_FUNCTION == 0x02fc4634
extern int func_02fc2edc(u32 reg, u32 mask);
int ARM7i_02FC4634(void)
{
    return func_02fc2edc(0x04004824, 0x200);
}
#endif

#if ARM7I_FUNCTION == 0x02fb51e4
extern int func_02fb9cf8(int a);
extern int func_02fb5254(int a, int b);
int ARM7i_02FB51E4(int a, int b)
{
    return func_02fb5254(func_02fb9cf8(a), b);
}
#endif

#if ARM7I_FUNCTION == 0x02fcca04
extern u8 data_02fe7e14[];
extern int func_037c5540(void* p, int a, int b);
int ARM7i_02FCCA04(int a)
{
    return func_037c5540(data_02fe7e14, a, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f98d04
extern u8* data_0380fff4;
void ARM7i_02F98D04(int i, u16 v)
{
    F16((u8*)F32(data_0380fff4, 0x31c) + i * 28, 14) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02f98f84
extern u8* data_0380fff4;
u16 ARM7i_02F98F84(int i)
{
    return F16((u8*)F32(data_0380fff4, 0x31c) + i * 28, 22);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc7d4
void ARM7i_02FCC7D4(u32 v)
{
    REG32(0x04004400) = (REG32(0x04004400) & ~0x0c000000) | (v << 26) | 0x01000000;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc844
extern int func_037dde30(int a, int b, int c, int d, int e, void* f);
extern u8 data_02fcbac0[];
int ARM7i_02FCC844(int a, int b, int c, int d, int e)
{
    return func_037dde30(a, b, c, d, e, data_02fcbac0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb7540
void ARM7i_02FB7540(u8* p, int n)
{
    if (n == 0)
        return;
    while (n != 0) {
        *p = 0xe5;
        p -= 32;
        n--;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9b838
extern u8* data_0380fff4;
int ARM7i_02F9B838(void* unused, u16* out)
{
    out[1] = 2;
    out[3] = F16(data_0380fff4, 0x330);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bc7c
extern u8* data_0380fff4;
int ARM7i_02F9BC7C(void* unused, u16* out)
{
    out[1] = 2;
    out[3] = F16(data_0380fff4, 0x3b4);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc9dc
#pragma optimization_level 2
void ARM7i_02FCC9DC(u32* a, const u32* b)
{
    u32 i = 0;
    while (i < 4) {
        a[i] ^= b[i];
        i++;
    }
}
#pragma optimization_level reset
#endif

#if ARM7I_FUNCTION == 0x02f9a904
extern u8* data_0380fff4;
extern int func_037c072c(int a, int b);
int ARM7i_02F9A904(void)
{
    F16(data_0380fff4, 0x404) = 0x83;
    return func_037c072c(2, 5);
}
#endif

#if ARM7I_FUNCTION == 0x02fb91f8
extern u32 func_02fb9224(u32 a, u32 b);
int ARM7i_02FB91F8(u32* s)
{
    u32 r = func_02fb9224(s[0], s[3]);
    if (r != 0) {
        s[3] = r;
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc7f4
static inline int Busy(void)
{
    return (REG32(0x04004400) & 0x2000000) ? 1 : 0;
}
void ARM7i_02FCC7F4(void)
{
    while (Busy())
        ;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b99c
extern u8* data_0380fff4;
struct Bits33A { u16 low:2; u16 bit2:1; };
int ARM7i_02F9B99C(void* unused, u16* out)
{
    out[1] = 2;
    out[3] = ((struct Bits33A*)(data_0380fff4 + 0x33a))->bit2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2fc8
extern u16 func_02fc2f10(void);
extern u32 data_02fdd2b0;
void ARM7i_02FC2FC8(void)
{
    u16 v = func_02fc2f10();
    u16 old;
    data_02fdd2b0 = 1;
    old = REG16(0x04000208);
    REG16(0x04000208) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02f8b2fc
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8B2FC(u16 a, u16 b)
{
    u16* msg = func_037dd618();
    msg[0] = 9;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8df64
extern u8 data_02fce79c[];
extern void func_02f8e56c(u16 a);
void ARM7i_02F8DF64(u32* p)
{
    if (*(u16*)F32(data_02fce79c, 0x550) == 9)
        func_02f8e56c((u16)p[1]);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc320
extern int func_02fbc220(void* a);
extern int func_02fbc3bc(void* a);
int ARM7i_02FBC320(void* a)
{
    if (func_02fbc220(a) && func_02fbc3bc(a))
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2f28
extern u16 func_02fc2f10(void);
void ARM7i_02FC2F28(u16* p, u16 mask)
{
    u16 v = func_02fc2f10();
    u16 old;
    *p &= mask;
    old = REG16(0x04000208);
    REG16(0x04000208) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02f9cd08
extern int func_037c0ed8(void* a, u8* s);
int ARM7i_02F9CD08(void* a, u8* s)
{
    u8* q = s + F16(s, 14) * 2;
    F16(s, 12) = F16(q, 16);
    F16(q, 18) = 2;
    F16(q, 20) = 0;
    F16(q, 22) = F16(s, 24);
    return func_037c0ed8(a, s);
}
#endif

#if ARM7I_FUNCTION == 0x02fbd68c
extern int func_02fbd2a0(void);
extern u32 func_02fbe40c(void);
extern void func_02fbe3f0(int err);
int ARM7i_02FBD68C(void)
{
    if (func_02fbd2a0() == 0) {
        if (func_02fbe40c() == 0)
            func_02fbe3f0(0x48);
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bb74
extern u8* data_0380fff4;
struct Bit8_33A { u16 low:8; u16 bit8:1; };
int ARM7i_02F9BB74(void* unused, u16* out)
{
    out[1] = 2;
    if (F16(data_0380fff4, 0x34c) < 16)
        return 1;
    out[3] = ((struct Bit8_33A*)(data_0380fff4 + 0x33a))->bit8;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc95c
extern u32 data_02fe7dcc[];
extern int func_037c7668(int a, u32* buf, int b);
#pragma optimization_level 2
int ARM7i_02FCC95C(int a, int b)
{
    u32 i = 0;
    while (i < 4) {
        data_02fe7dcc[i] = 0;
        i++;
    }
    return func_037c7668(a, data_02fe7dcc, b);
}
#pragma optimization_level reset
#endif

#if ARM7I_FUNCTION == 0x02f96a9c
extern u8* data_0380fff4;
extern void func_02f96adc(void);
int ARM7i_02F96A9C(const u16* p)
{
    u8* w = data_0380fff4;
    u16* q = (u16*)(w + 0x3a4);
    F16(w, 0x3a4) = p[0];
    q[1] = p[1] | p[0];
    func_02f96adc();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b3fc
extern u8* data_0380fff4;
extern int func_02f962f4(u16 a, u16 b);
int ARM7i_02F9B3FC(u8* req, u16* out)
{
    out[1] = 1;
    if (F16(data_0380fff4, 0x34c) < 16)
        return 1;
    return func_02f962f4(F16(req, 16), F16(req, 18));
}
#endif

#if ARM7I_FUNCTION == 0x02fb53ac
extern void func_02fb53ec(u8* dst, int c, int n);
void ARM7i_02FB53AC(u8* dst, const u8* src, int n)
{
    func_02fb53ec(dst, ' ', n);
    while (n-- != 0) {
        if (*src != 0)
            *dst++ = *src++;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fcd5f4
extern int func_037c7a18(int a, u32 cmd, int c);
void ARM7i_02FCD5F4(int a, u32 b, u32 c)
{
    u32 cmd = ((b << 21) & 0x1e00000) | 0x2000000 | (u16)c;
    while (func_037c7a18(a, cmd, 0) < 0)
        ;
}
#endif

#if ARM7I_FUNCTION == 0x02f8c8b0
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8C8B0(u16 a, u16 b, u16 c, u16 d)
{
    u16* msg = func_037dd618();
    msg[0] = 0x25;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    msg[4] = c;
    msg[5] = d;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f97b9c
extern void func_037c7460(const void* src, void* dst, u32 n);
void ARM7i_02F97B9C(u8* dst, const void* src, const void* src2, u32 n2)
{
    func_037c7460(src, dst, 0x24);
    if (n2 != 0)
        func_037c7460(src2, dst + 0x28, (n2 + 1) & ~1);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc644
extern u8* data_02fdcd00;
extern u8* func_02fbe230(void);
u32 ARM7i_02FBC644(void)
{
    if (data_02fdcd00 == 0)
        return 0;
    if (F32(func_02fbe230(), 16) == 0)
        return F32(data_02fdcd00, 0x35c);
    return F32(func_02fbe230(), 12);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1010
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void func_037c4f60(void* q);
void ARM7i_02FB1010(u8* s, u32 mask)
{
    int e = func_037c6ec0();
    while ((F32(s, 16) & mask) == 0)
        func_037c4f60(s + 8);
    F32(s, 16) &= ~mask;
    func_037c6ed4(e);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2810
extern void* data_02fe15f8;
extern void func_02fc3754(void);
extern int func_03043748(int a, int b, int c);
void ARM7i_02FC2810(int a, int b, int c)
{
    REG16(0x04004900) &= 0xfffd;
    REG16(0x040048d8) = 0;
    data_02fe15f8 = (void*)func_02fc3754;
    func_03043748(a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fadf28
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_02fac250(u32 a, int b);
void ARM7i_02FADF28(u8* s)
{
    u8 i;
    if (s == 0)
        return;
    func_037c5794(s + 0x2c);
    F32(s, 4) = 0;
    s[16] = 0;
    for (i = 0; i < 4; i++)
        F16(s + i * 2, 8) = 0;
    func_037c57e8(s + 0x2c);
    func_02fac250(F32(s, 20), 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fc68f0
struct Entry_02FE178C { u32 id:25; u32 pad:4; u32 used:1; u32 pad2:2; u8 rest[0x64c]; };
struct Table_02FE172C { u8 pad[0x60]; struct Entry_02FE178C entries[8]; };
extern struct Table_02FE172C data_02fe172c;
extern struct Entry_02FE178C data_02fe178c[8];
struct Entry_02FE178C* ARM7i_02FC68F0(u32 id)
{
    struct Entry_02FE178C* result = 0;
    if (id != 0) {
        u32 key = id - 1;
        u32 slot = key & 7;
        struct Table_02FE172C* t = &data_02fe172c;
        if (key == data_02fe178c[slot].id && t->entries[slot].used)
            result = &t->entries[slot];
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f95330
u16 ARM7i_02F95330(u32 ch)
{
    if (ch == 14)
        return 0x9b4;
    if (ch < 14)
        return 0x967 + ch * 5;
    if (ch < 27)
        return 0x9d0 + (ch - 15) * 20;
    return 0x1388 + ch * 5;
}
#endif

#if ARM7I_FUNCTION == 0x02fadecc
extern u8* func_02fb0f88(u32 size);
extern void func_037c75d4(void* p, int c, u32 n);
extern void func_037c5770(void* m);
extern void func_02fadf28(u8* s);
u8* ARM7i_02FADECC(u32 owner)
{
    u8* s = func_02fb0f88(0x48);
    if (s == 0)
        return 0;
    func_037c75d4(s, 0, 0x48);
    func_037c5770(s + 0x2c);
    F32(s, 20) = owner;
    func_02fadf28(s);
    s[38] = 1;
    s[39] = 2;
    return s;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd30c
extern u8* data_02fdcd00;
extern void func_02fbc81c(u32 m);
extern void func_02fbc828(u32 m);
void ARM7i_02FBD30C(u8* s)
{
    if (s == 0)
        return;
    switch (F32(s, 12)) {
    case 2:
    case 3:
        func_02fbc81c(F32(data_02fdcd00, 0x358));
        if (F32(s, 16) != 0)
            F32(s, 16)--;
        func_02fbc828(F32(data_02fdcd00, 0x358));
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f994fc
extern int func_037c5540(u32 q, u32 msg, int flags);
extern void func_037c0944(void* list, u32 item);
void ARM7i_02F994FC(void)
{
    u32 item = F32(WORK, 0x1f4);
    while (item != (u32)-1) {
        if (func_037c5540(F32(WORK, 0x304), item, 0) == 0)
            break;
        func_037c0944(WORK + 0x1f4, item);
        item = F32(WORK, 0x1f4);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb9458
extern u8* data_02fdcd00;
extern void func_02fbe754(u8* e);
void ARM7i_02FB9458(u32 key)
{
    int i = 0;
    u8* e = (u8*)F32(data_02fdcd00, 0xfc);
    if ((int)F32(data_02fdcd00, 16) > 0) {
        for (; i < (int)F32(data_02fdcd00, 16); i++, e += 32) {
            if (F32(e, 0) == key)
                func_02fbe754(e);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8d75c
extern u8* func_02f8a858(u8* buf);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D75C(void)
{
    u8 buf[512];
    u16* msg;
    u16 value = F16(func_02f8a858(buf), 4);
    if (value != 0) {
        msg = func_037dd618();
        msg[0] = 0x1f;
        msg[1] = 1;
        msg[2] = 0x305;
        msg[3] = value;
    } else {
        msg = func_037dd618();
        msg[0] = 0x1f;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f90940
struct G_02FCED30 { u8 pad[0x22d0]; u8* lock; };
extern struct G_02FCED30 data_02fced30;
extern u8 data_02fd0d30[];
extern void func_02f881fc(u32 ticks);
u32 ARM7i_02F90940(void)
{
    struct G_02FCED30* g = &data_02fced30;
    u8* lock;
    if (F32(data_02fd0d30, 0x2d0) == 0)
        return 0;
    while ((lock = g->lock)[0] & 1)
        func_02f881fc(0x100);
    lock[0] |= 1;
    return F32(g->lock, 4);
}
#endif

#if ARM7I_FUNCTION == 0x02fc358c
extern u32 data_037fc4b4;
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8 data_02fdd324[];
extern void func_02fc30e8(void);
extern void func_037e4eac(u32 reg, u32 a, u32 b);
extern int func_037c5540(void* q, void* msg, int flags);
void ARM7i_02FC358C(void)
{
    func_037e4eac(0x0400490c, data_037fc4b4, data_037fc4bc);
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, (void*)func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb0674
struct Node_02FB0674 { struct Node_02FB0674* next; u32 pad[4]; u32 f20, f24, f28, f32; u32 pad2[3]; int f48; };
void ARM7i_02FB0674(void* unused, struct Node_02FB0674* list, int total)
{
    struct Node_02FB0674* n = list;
    int count = 0;
    int share;
    while (n != 0) {
        n = n->next;
        count++;
    }
    share = total / count;
    for (; list != 0; list = list->next) {
        if (share < list->f48)
            break;
        list->f24 = list->f48;
        list->f20 = 0xffff;
        list->f32 = share;
        list->f28 = share;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f944a8
extern u8 data_02fced30[];
extern u32* func_02f94580(int a);
extern int func_037c5540(void* q, void* msg, int flags);
int ARM7i_02F944A8(int a, u32 b)
{
    u8* g = data_02fced30;
    u32* m = func_02f94580(a);
    if (m == 0)
        return -1;
    m[0] = 2;
    m[1] = b;
    m[2] = 0;
    if (func_037c5540(g + 0x21f8, m, 0) == 0)
        func_037c5540(g + 0x35f4, m, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbb420
extern char data_02fdd16c[];
extern void func_02fb5370(char* dst, const u8* src);
char* ARM7i_02FBB420(const u8* s)
{
    int i;
    if (s[1] != 0) {
        func_02fb5370(data_02fdd16c, s);
        return data_02fdd16c;
    }
    i = 0;
    for (;; s += 2) {
        if (s[1] == 0) {
            if (s[0] == 0)
                break;
            data_02fdd16c[i++] = s[0];
        }
    }
    data_02fdd16c[i] = 0;
    return data_02fdd16c;
}
#endif

#if ARM7I_FUNCTION == 0x02fca57c
extern u8* func_02fca158(int a);
extern void func_037c7ba4(void* dst, const void* src, u32 n);
extern void func_02fca4d4(u8* e);
extern void func_02fca27c(u8* e);
extern void func_02fca1a4(u8* e);
int ARM7i_02FCA57C(const void* key, u32 b, u32 c)
{
    u8* e;
    int result = 0;
    e = func_02fca158(0);
    F32(e, 16) = b;
    F32(e, 20) = c;
    func_037c7ba4(e + 24, key, 16);
    e[39] = 0;
    func_02fca4d4(e);
    func_02fca27c(e);
    if (F32(e, 4) == 0)
        result = 1;
    func_02fca1a4(e);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8fcd4
extern u8 data_02fce79c[];
struct G_02FCD79C { u8 pad[0x1590]; u32 f1590; };
extern struct G_02FCD79C data_02fcd79c;
extern void func_037cd8a0(int a);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8FCD4(void)
{
    struct G_02FCD79C* g = &data_02fcd79c;
    u16* state = (u16*)F32(data_02fce79c, 0x550);
    u16* msg;
    if (*state != 1) {
        msg = func_037dd618();
        msg[0] = 4;
        msg[1] = 3;
    } else {
        func_037cd8a0(1);
        *state = 0;
        g->f1590 = 0;
        msg = func_037dd618();
        msg[0] = 4;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02fa2ed4
extern u8* data_02fcbba0;
extern void func_02fa258c(void);
extern int func_02f90c18(int cmd, void* req);
extern int func_037c55cc(void* q, void* msg, int flags);
extern void func_02fa3574(int a);
extern void func_02fa21e0(void* a);
void ARM7i_02FA2ED4(void* a)
{
    struct { u32 result; void (*callback)(void); } req;
    void* msg;
    req.callback = func_02fa258c;
    if (func_02f90c18(29, &req) == 1)
        func_037c55cc(data_02fcbba0 + 0x2078, &msg, 1);
    func_02fa3574(2);
    if (a != 0)
        func_02fa21e0(a);
}
#endif

#if ARM7I_FUNCTION == 0x02fbb928
extern u32 func_02fbe40c(void);
extern void func_02fbe3f0(u32 err);
extern int func_02fbbbf0(u8* s, u32 v, int c);
int ARM7i_02FBB928(u8* s, u32 v)
{
    u32 err = func_02fbe40c();
    if (func_02fbbbf0(s, v, 0) != 0) {
        if (v >= F32(s, 124) && v <= F32(s, 128))
            F32(s, 128) = v;
        F32(s, 132)++;
        return 1;
    }
    func_02fbe3f0(err);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2038
extern u8* data_02fdcd00;
extern void func_02fbe3f0(u32 err);
extern u8** func_02fb6440(int a, int b);
extern void func_02fb21c0(u32 a, int b);
extern void func_02fb6b28(u32 a);
int ARM7i_02FB2038(int a, int b)
{
    u8** h;
    if (data_02fdcd00 == 0)
        return -1;
    func_02fbe3f0(0);
    h = func_02fb6440(a, 0);
    if (h == 0)
        return -1;
    func_02fb21c0(F32(*h, 4), b);
    func_02fb6b28(F32((u8*)F32(*h, 0), 0x34));
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0dfc
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern int func_037c5540(void* q, void* msg, int flags);
extern int func_037c55cc(void* q, void* msg, int flags);
u32 ARM7i_02FC0DFC(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    void* reply;
    struct { u32 a, b, c, pad0, pad1, e, cmd, d; } msg;
    if (b == 0)
        return 0x200;
    msg.a = a;
    msg.b = b;
    msg.c = c;
    msg.d = d;
    msg.e = e;
    msg.cmd = 0xa5;
    reply = &msg;
    func_037c5540(data_02fdd344, reply, 1);
    func_037c55cc(data_02fdd364, &reply, 1);
    return (u32)reply;
}
#endif

#if ARM7I_FUNCTION == 0x02f9de78
extern u16 func_02f9879c(u8* p);
extern void func_02f989e0(u8* s);
extern void func_037c0b18(void* a, void* b, void* c);
void ARM7i_02F9DE78(u8* s)
{
    F16(s, 2) = func_02f9879c(s + 24);
    if (F16(s, 2) == 0xff)
        F16(s, 2) = 0;
    F16(s, 4) = F32(WORK, 0x3ec);
    if (F16(s, 20) & 0x4000)
        F16(s, 18) += 8;
    func_02f989e0(s);
    func_037c0b18(WORK + 0x188, WORK + 0x1a0, s - 16);
}
#endif

#if ARM7I_FUNCTION == 0x02fabb98
extern u32 data_0304409c;
int ARM7i_02FABB98(u8* s, u32 idx)
{
    int result = 0;
    int flag = 0;
    if (data_0304409c != 0)
        flag = 1;
    else if (idx == F32(s, 0x50c))
        F32(s, 0x528) = 1;
    else if (s[0xb4] == 2)
        flag = 1;
    else if ((s + (s + idx)[0x501])[0x4fc] < s[0x500])
        result = 1;
    if (flag)
        F32(s, 0x510) = 1;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc36dc
extern u32 data_037fc4b4;
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8 data_02fdd324[];
extern void func_02fc30e8(void);
extern void func_02fc3294(void);
extern void func_037c74e0(u32 a, u32 reg, u32 b);
extern int func_037c5540(void* q, void* msg, int flags);
void ARM7i_02FC36DC(void)
{
    if (data_037fc4b8 == 1)
        func_02fc3294();
    func_037c74e0(data_037fc4b4, 0x0400490c, data_037fc4bc);
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, (void*)func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fafc88
extern void* func_03042890(u8* s, void* list);
extern void func_03040abc(u8* s, void* m);
extern int func_02fb031c(u8* s);
extern int func_02fb0974(void* p);
extern void func_02fafd04(u8* s);
typedef void (*Callback_02FAFC88)(u32 a, u32 b, u32 c);
int ARM7i_02FAFC88(u8* s)
{
    void* m;
    int r;
    for (;;) {
        m = func_03042890(s, s + 0xddc);
        if (m == 0)
            break;
        func_03040abc(s, m);
    }
    ((Callback_02FAFC88)F32(s, 0xde8))(F32(s, 0xdec), *(u32*)F32(s, 0xdd0), F32(s, 0xdf0));
    r = func_02fb031c(s);
    if (r == 0) {
        r = func_02fb0974(s + 0xe40);
        if (r != 0)
            func_02fafd04(s);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fae2b0
extern void* func_03041430(u32 size);
extern void func_03041614(void* p, u32 size);
extern u8* func_0304177c(void* p);
extern void func_037c75d4(void* p, int c, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042624(int a, void* p, int b, int c);
int ARM7i_02FAE2B0(int a, const void* addr, u16 v)
{
    u8* q;
    void* p = func_03041430(8);
    if (p == 0)
        return 2;
    func_03041614(p, 8);
    q = func_0304177c(p);
    func_037c75d4(q, 0, 8);
    *(u16*)q = v;
    if (addr != 0)
        func_037c7668(addr, q + 2, 6);
    return func_03042624(a, p, 2, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc5d0
extern void func_02fcc434(void* ctx, const void* key, u32 keylen);
extern void func_02fcc510(void* ctx, const void* data, u32 len);
extern void func_02fcc51c(void* ctx, void* out);
void ARM7i_02FCC5D0(void* out, const void* data, u32 len, const void* key, u32 keylen)
{
    u8 ctx[168];
    if (out == 0)
        return;
    if (len != 0 && data == 0)
        return;
    if (keylen != 0 && key == 0)
        return;
    func_02fcc434(ctx, key, keylen);
    if (len != 0 && data != 0)
        func_02fcc510(ctx, data, len);
    func_02fcc51c(ctx, out);
}
#endif

#if ARM7I_FUNCTION == 0x02f97d2c
int ARM7i_02F97D2C(u8* s)
{
    u16* tag;
    u8* p = (u8*)F32(s, 8);
    tag = (u16*)(p - 4);
    if (tag[0] == 0xb6b8 && tag[1] == 0x1d46)
        return 0;
    F16(p, 10) = 1;
    tag[0] = 0xb6b8;
    tag[1] = 0x1d46;
    p = (u8*)F32(s, 8);
    F16(p, 12) = 0xb6b8;
    F16(p, 14) = 0x1d46;
    F16(WORK, 0x3fa)++;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6208
extern u8 data_02fe1718[];
extern void func_037cc774(u32 m);
extern void func_037cc7d8(u32 m);
extern int func_02fc6370(int a);
extern void func_037da230(int reg, int len, s32* out);
int ARM7i_02FC6208(s32* out)
{
    func_037cc774(F32(data_02fe1718, 4));
    if (func_02fc6370(10) == 1) {
        *out = 0;
        func_037da230(0x20, 2, out);
        *out <<= 3;
        func_037cc7d8(F32(data_02fe1718, 4));
    } else {
        func_037cc7d8(F32(data_02fe1718, 4));
        return 0;
    }
    *out += -2561;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02faffcc
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern u8* func_02faff28(void* q);
typedef void (*Handler_02FAFFCC)(u32 arg, u8* m);
void ARM7i_02FAFFCC(u8* s)
{
    u8* e;
    int i;
    for (i = 1; i < 9; i++) {
        e = s + i * 0x70;
        if (*(u16*)e != 0) {
            for (;;) {
                u8* m;
                func_037c5794(s + 0xe10);
                m = func_02faff28(e + 12);
                if (m == 0)
                    break;
                func_037c57e8(s + 0xe10);
                F32(m, 32) = 16;
                F32(m, 24) = 0;
                ((Handler_02FAFFCC)F32(e, 84))(F32(e, 76), m);
            }
            func_037c57e8(s + 0xe10);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc6d10
struct Entry_02FC6D10 { u8 f0; u8 kind:3; u8 rest:5; u8 pad[82]; };
extern u32 data_02fe4a14[];
extern struct Entry_02FC6D10* func_02fc6b74(void);
extern int func_037e4a90(int a);
extern void func_02fc2fc8(void);
extern void func_02fc2ff8(void);
void ARM7i_02FC6D10(u32 index, u32 size)
{
    u32 on;
    if (index < 11 && func_02fc6b74()[index].kind == 0 && data_02fe4a14[0] == 0)
        data_02fe4a14[2] = on = 1;
    else if (size >= 0x200000)
        data_02fe4a14[2] = on = 1;
    else
        data_02fe4a14[2] = on = 0;
    if (on == 1 && func_037e4a90(0) != 0)
        func_02fc2fc8();
    else
        func_02fc2ff8();
}
#endif

#if ARM7I_FUNCTION == 0x02fb9078
extern void func_02fbac84(u8* dst, const u8* src, u32 n);
extern void func_02fb5394(u8* dst, const u8* src, u32 n);
void ARM7i_02FB9078(u8* dst, const u8* src)
{
    func_02fbac84(dst, src, 8);
    func_02fbac84(dst + 8, src + 8, 3);
    dst[11] = src[11];
    if (src[0] == 0xe5)
        dst[0] = 5;
    if (src[0] == 0xff)
        dst[0] = 0xe5;
    func_02fb5394(dst + 12, src + 12, 8);
    F16(dst, 22) = F16(src, 22);
    F16(dst, 24) = F16(src, 24);
    F16(dst, 26) = F16(src, 26);
    F16(dst, 20) = F16(src, 20);
    F32(dst, 28) = F32(src, 28);
}
#endif

#if ARM7I_FUNCTION == 0x02f9deec
extern u16 func_02f97470(void);
void ARM7i_02F9DEEC(void)
{
    u8* w = WORK;
    u8* q = w + 0x454;
    F16(q, 2)++;
    if (F16(w, 0x454) != 0) {
        F16((u8*)F32(q, 8), 4) = 0;
        return;
    }
    F16(q, 0) = 1;
    F16((u8*)F32(q, 8), 0) = 0;
    F16((u8*)F32(q, 8), 4) = 0;
    F16((u8*)F32(q, 8), 8) = func_02f97470();
    *(volatile u16*)0x048080a8 = (u16)((F32(q, 8) & 0x3fff) >> 1) | 0x8000;
}
#endif

#if ARM7I_FUNCTION == 0x02fac8e0
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_02fae434(u32 h, int a, int b, int c, u16 d, u16 e, u16 f, u8 g, u8 i, int j);
int ARM7i_02FAC8E0(u8* s, int a, int b, int c, u16 d, u16 e, u16 f, u8 g, u8 i)
{
    int r;
    if (F32(s, 52) == 0) {
        r = -1;
    } else {
        func_037c5794(s + 0x44);
        r = func_02fae434(F32(s, 0), a, b, c, d, e, f, g, i, 0);
        func_037c57e8(s + 0x44);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fad190
struct Slot_0304418C { u32 type, sub, a, b, c, d; };
extern struct Slot_0304418C data_0304418c[];
int ARM7i_02FAD190(int unused, u32 type, u32 sub, u32 a, u32 b, u32 c, u32 d)
{
    if (type > 4)
        return -1;
    if (type == 4 && sub >= 8)
        return -1;
    if (type == 4) {
        type += sub;
        data_0304418c[type].type = 4;
    } else {
        data_0304418c[type].type = type;
    }
    data_0304418c[type].sub = sub;
    data_0304418c[type].a = a;
    data_0304418c[type].b = b;
    data_0304418c[type].c = c;
    data_0304418c[type].d = d;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc32d4
extern u32 data_037fc4b8;
extern u32 data_037fc4bc;
extern u8* data_02fcc1cc;
extern void func_037c74e0(u32 src, u32 dst, u32 n);
void ARM7i_02FC32D4(void)
{
    int timeout = 0;
    u32 i;
    for (i = 0; i < data_037fc4bc / 64; i++) {
        while (REG32(0x04004400) & 0x1f) {
            if (timeout++ > 0x10000) {
                F32(data_02fcc1cc, 0x34) |= 0x100;
                return;
            }
        }
        func_037c74e0(0x0400490c, 0x04004408, 64);
    }
    data_037fc4b8--;
}
#endif

#if ARM7I_FUNCTION == 0x02faccb0
extern u8 data_0304409c[];
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_02faef2c(u32 h, int a, int b, s8 c, u32 d);
int ARM7i_02FACCB0(u8* s, int a, int b, int c, u32 d)
{
    int r;
    if (F32(s, 52) == 0) {
        r = -1;
    } else if (s[0x3bd] == 2 && (b == 1 || b == 3)) {
        r = -1;
    } else {
        func_037c5794(s + 0x44);
        if (a == 0)
            F32(data_0304409c, 32) = 1;
        else
            F32(data_0304409c, 32) = 0;
        r = func_02faef2c(F32(s, 0), 0, b, c, d);
        func_037c57e8(s + 0x44);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f92028
struct Channels_02FCA7D8 { u8 ch[33]; };
extern const struct Channels_02FCA7D8 data_02fca7d8;
extern void func_037c75d4(void* p, int c, u32 n);
extern u16 func_02f95330(u32 ch);
u16 ARM7i_02F92028(u32 mask, u16 max, u16* out)
{
    struct Channels_02FCA7D8 table = data_02fca7d8;
    u32 i;
    u16 n = 0;
    func_037c75d4(out, n, max << 1);
    for (i = 0; i < 33; i++) {
        if ((mask >> i) & 1) {
            out[n] = func_02f95330(table.ch[i]);
            n++;
            if (n >= max)
                break;
        }
    }
    return n;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0974
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03040fe0(u32 h, u32 a, void* buf, u32 len, u32 b, u32 c);
extern void func_02fb1dac(u32 h);
int ARM7i_02FB0974(u8* s)
{
    u8 buf[4];
    int r;
    func_037c5794(s);
    s[40] = 0xd0;
    if (F32(s, 60) == 0)
        s[40] |= 1;
    else
        s[40] &= ~1;
    s[41] = 0;
    s[42] = 3;
    s[43] = 1;
    func_037c7668(s + 40, buf, 4);
    func_037c57e8(s);
    r = func_03040fe0(F32(s, 44), 0x418, buf, 4, 0x25a, 0);
    func_02fb1dac(F32(s, 44));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9d9c0
extern int func_037c43d4(u32 mask);
extern void func_037c4364(int e);
extern void func_02f9da64(int a);
extern void func_02f9ddd4(int a, int b);
void ARM7i_02F9D9C0(void)
{
    u8* q = WORK + 0x42c;
    int e = func_037c43d4(0x1000000);
    if (F16(WORK, 0x350) == 1) {
        *(volatile u16*)0x048080b4 = 9;
        if (F16(q, 40) != 0)
            func_02f9da64(2);
        func_02f9ddd4(2, 1);
    } else {
        *(volatile u16*)0x048080b4 = 1;
    }
    if (F16(q, 0) != 0)
        func_02f9da64(0);
    func_02f9ddd4(0, 1);
    func_037c4364(e);
}
#endif

#if ARM7I_FUNCTION == 0x02fb3170
struct Node_02FD65E0 { u8 data[0x20c]; struct Node_02FD65E0* next; };
extern u8 data_02fd610c[];
extern u8 data_02fd43a4[];
extern u8 data_02fd4140[];
extern u8 data_02fd42d4[];
struct Pool_02FD410C { u8 pad[48]; struct Node_02FD65E0* head; };
extern struct Pool_02FD410C data_02fd410c;
extern struct Node_02FD65E0 data_02fd65e0[];
extern void func_02fb53ec(void* dst, int c, u32 n);
int ARM7i_02FB3170(void)
{
    int i;
    F32(data_02fd610c, 0x4c0) = 0;
    func_02fb53ec(data_02fd43a4, 0, 0x2000);
    func_02fb53ec(data_02fd4140, 0, 400);
    func_02fb53ec(data_02fd42d4, 0, 200);
    data_02fd410c.head = data_02fd65e0;
    for (i = 0; i < 49; i++) {
        data_02fd410c.head->next = data_02fd410c.head + 1;
        data_02fd410c.head = data_02fd410c.head + 1;
    }
    data_02fd410c.head->next = 0;
    data_02fd410c.head = data_02fd65e0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f8ffd0
extern u8 data_02fce79c[];
extern u8* func_02f8a7fc(u8* buf);
extern void func_037c886c(int a);
extern void func_037c513c(int a);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8FFD0(void)
{
    u8 buf[512];
    u16* state = (u16*)F32(data_02fce79c, 0x550);
    u16* msg;
    u8* p;
    if (*state != 2) {
        msg = func_037dd618();
        msg[0] = 6;
        msg[1] = 3;
    } else {
        p = func_02f8a7fc(buf);
        if (F16(p, 4) != 0) {
            msg = func_037dd618();
            msg[0] = 6;
            msg[1] = 1;
            msg[2] = 0x301;
            msg[3] = F16(p, 4);
        } else {
            func_037c886c(0);
            func_037c513c(5);
            *state = 1;
            msg = func_037dd618();
            msg[0] = 6;
            msg[1] = 0;
        }
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe134
struct Node_02FBE134 { struct Node_02FBE134* next; struct Node_02FBE134* prev; u32 pad[2]; u32 key; };
void ARM7i_02FBE134(u8* s)
{
    struct Node_02FBE134* node;
    struct Node_02FBE134* prev;
    struct Node_02FBE134* head;
    struct Node_02FBE134* cur;
    struct Node_02FBE134* rest;
    head = *(struct Node_02FBE134**)(s + 20);
    rest = head->next;
    if (rest != 0) {
        head->next = 0;
        head->prev = 0;
        rest->prev = 0;
    }
    while (rest != 0) {
        node = rest;
        rest = rest->next;
        prev = 0;
        cur = head;
        node->next = 0;
        for (; cur != 0 && cur->key < node->key; cur = cur->next)
            prev = cur;
        if (prev != 0) {
            if (prev->next != 0)
                prev->next->prev = node;
            node->prev = prev;
            node->next = prev->next;
            prev->next = node;
        } else {
            if (head != 0)
                head->prev = node;
            node->prev = 0;
            node->next = head;
            head = node;
        }
    }
    *(struct Node_02FBE134**)(s + 20) = head;
}
#endif

#if ARM7I_FUNCTION == 0x02f98d48
extern int func_037c43d4(u32 mask);
extern void func_037c4364(int e);
extern void func_02f96de4(void);
u32 ARM7i_02F98D48(int idx)
{
    u8* q = WORK + 0x530;
    u32 i;
    int e = func_037c43d4(0x1000000);
    u32 bit;
    for (i = 1, bit = 2; i < 16; i++, bit <<= 1) {
        if ((F16(q, 14) & bit) == 0) {
            F16(q, 14) |= (u16)bit;
            F16(q, 12)++;
            if (F16(q, 12) == 1)
                func_02f96de4();
            F16((u8*)F32(WORK, 0x31c) + idx * 28, 2) = i;
            func_037c4364(e);
            return i;
        }
    }
    func_037c4364(e);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9dc4c
extern u32 func_02f9879c(u16* p);
extern void func_02f9db54(u32 ch);
extern int func_02f98e78(u32 ch);
extern void func_02f98ad8(u16 ch, int a);
extern void func_02f9d8fc(void);
void ARM7i_02F9DC4C(u16* p)
{
    u8* w = WORK;
    if (*p & 1) {
        u32 i = 1;
        if (F16(w, 0x322) > 1) {
            for (; i < F16(WORK, 0x322); i++)
                func_02f9db54(i);
        }
    } else {
        u32 ch = func_02f9879c(p);
        if (ch != 0xff)
            func_02f9db54(ch);
        if (F16(WORK, 0x32e) == 1 && func_02f98e78(ch) == 64) {
            func_02f98ad8(ch, 32);
            func_02f9d8fc();
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f92de0
extern u8 data_02fced30[];
extern u8 data_02fd2648[];
extern int func_037c55cc(void* q, void* msg, int flags);
extern void func_037c5518(void* q, void* buf, int count);
extern void func_037c5794(void* m);
extern void func_037c57e8(void* m);
extern int func_02f90a8c(int a);
extern u8* func_02f90940(void);
extern void func_02f909a4(void);
void ARM7i_02F92DE0(u8* req)
{
    u8* g = data_02fced30;
    u16 id = F32(req, 4);
    u32 off = id * 0x120;
    u8* q = data_02fd2648;
    u8* p;
    void* msg;
    while (func_037c55cc(q + off, &msg, 0) != 0)
        ;
    func_037c5518(q + off, g + 0x3938 + off, 1);
    func_037c5794(g + 0x22b0);
    if (func_02f90a8c(12) == 1) {
        p = func_02f90940();
        if (p != 0) {
            F16(p, 0) = 12;
            F16(p, 2) = 0;
            F32(p, 12) = 0;
            F32(p, 8) = 0;
            F16(p, 4) = id;
            func_02f909a4();
        }
    }
    func_037c57e8(g + 0x22b0);
}
#endif

#if ARM7I_FUNCTION == 0x03042624
extern void func_02fae964(u8* s);
extern int func_03041628(void* m, int n);
extern u16* func_0304177c(void* m);
extern void func_03041d88(u8* s, void* m, int a);
extern u32 func_02fadce8(u32 a, int b);
extern void func_030426dc(u32 a, void* m, u32 b);
int ARM7i_03042624(u8* s, void* m, u16 type, int mode)
{
    u32 ctx = F32(s, 68);
    if (mode >= 4)
        return 14;
    if (mode == 1 || mode == 3)
        func_02fae964(s);
    if (func_03041628(m, 2) != 0)
        return 2;
    *func_0304177c(m) = type;
    if (type == 38) {
        func_03041d88(s, m, 3);
        ctx = func_02fadce8(F32(s, 20), 0);
    }
    func_030426dc(F32(s, 20), m, ctx);
    if ((u32)(mode - 2) <= 1)
        func_02fae964(s);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f8da60
extern u8 data_02fce79c[];
extern u8 data_037e543c[];
extern void func_02f8db20(void);
extern void func_037c6a74(void* alarm, s16 a, u32 b, void (*cb)(void), int c);
void ARM7i_02F8DA60(void)
{
    int i;
    int line = REG16(0x04000006);
    u8* st = (u8*)F32(data_02fce79c, 0x550);
    if (line >= 208 && line < 210 && F32(st, 0xd8) >= 127) {
        for (i = 1; i < 7; i++) {
            if (*(volatile u32*)(st + 0xd8) < i * 63 + 127)
                break;
        }
        REG16(0x04000006) = line + (1 - i);
        F32(st, 0xd8) -= i * 63;
    }
    if (F32(st, 0xd8) >= 127)
        F32(st, 0x1c) = 0;
    func_037c6a74(data_037e543c, *(s16*)(st + 66), 0x107, func_02f8db20, 4);
}
#endif

#if ARM7I_FUNCTION == 0x02fba8c4
extern u32 func_02fb5700(const u8* p);
extern u16 func_02fb572c(const u8* p);
extern void func_02fb5394(u8* dst, const u8* src, u32 n);
extern int func_02fb6ebc(void* a, u16 b, u8* raw, int c, int d);
int ARM7i_02FBA8C4(void* a, u8* e, u8* raw)
{
    if (F16(e, 18) == 0) {
        F32(e, 40) = func_02fb5700(raw + 36);
        F16(e, 64) = func_02fb572c(raw + 40);
        F16(e, 66) = func_02fb572c(raw + 42);
        F32(e, 68) = func_02fb5700(raw + 44);
        F16(e, 72) = func_02fb572c(raw + 48);
        F16(e, 74) = func_02fb572c(raw + 50);
        func_02fb5394(e + 52, raw + 71, 11);
        if (func_02fb6ebc(a, F16(e, 72), raw, 1, 0) == 0)
            return 0;
        F32(e, 76) = func_02fb5700(raw + 488);
        F32(e, 80) = func_02fb5700(raw + 492);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f93a48
struct Msg_02F93A48 { u16 type; u16 code; u16 arg; };
typedef void (*Callback_02F93A48)(struct Msg_02F93A48* msg);
struct G_02FCED30 { u8 pad[0x22ec]; Callback_02F93A48 cb; };
extern u8 data_02fd0d30[];
extern struct G_02FCED30 data_02fced30;
extern int func_02fac8e0(u32 h, int a, int b, int c, u16 d, u16 e, u16 f, u8 g, u8 i);
extern int func_02face2c(u32 h);
extern void func_02f90a38(int a);
void ARM7i_02F93A48(u32* req)
{
    struct Msg_02F93A48 msg;
    struct G_02FCED30* g = &data_02fced30;
    u32 h = F32((u8*)F32(data_02fd0d30, 0x2d4), 40);
    F32(data_02fd0d30, 0x2ec) = req[1];
    if (func_02fac8e0(h, 0xffff, 0xffff, 0xffff, 200, 200, 200, 0, 1) != 0 || func_02face2c(h) != 0) {
        Callback_02F93A48 cb = g->cb;
        if (cb != 0) {
            msg.type = 29;
            msg.code = 9;
            msg.arg = 0;
            if (cb != 0)
                cb(&msg);
            g->cb = 0;
        }
        func_02f90a38(29);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb6bbc
typedef int (*Op_02FB6BBC)(int a, int b, int c);
extern u8* func_02fb288c(int a);
extern void func_02fbe3f0(u32 err);
int ARM7i_02FB6BBC(int a)
{
    int zero = 0;
    u8* d = func_02fb288c(a);
    int r;
    if (d == 0 || (F32(d, 0x4b0) & 1) == 0) {
        func_02fbe3f0(52);
        return 0;
    }
    r = zero;
    if (F32(d, 0x4b0) & 0x40) {
        r = ((Op_02FB6BBC)F32(d, 0x4d0))(a, zero, zero);
        if (r == 3)
            r = ((Op_02FB6BBC)F32(d, 0x4d0))(a, zero, zero);
    }
    if (r == 0)
        return 1;
    if (r == 1)
        func_02fbe3f0(53);
    else if (r == 2)
        func_02fbe3f0(54);
    else
        func_02fbe3f0(51);
    if (F32(d, 0) != 0)
        F32(d, 4) = 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8780
extern u8* func_02fb89c0(int b);
extern void func_02fbe3f0(u32 err);
extern int func_02fb91f8(u8* h);
extern u32 func_02fbe40c(void);
extern int func_03042d6c(u8* h, int c, int d, int e);
extern void func_02fb954c(u32 a);
extern void func_02fbe754(u8* h);
u8* ARM7i_02FB8780(u8* h, int b, int c, int d, int e)
{
    int allocated = 0;
    if (h == 0) {
        allocated = 1;
        h = func_02fb89c0(b);
        if (h == 0)
            return 0;
    } else if (++*(s32*)(h + 16) >= 16) {
        func_02fbe3f0(0);
        if (func_02fb91f8(h) == 0) {
            if (func_02fbe40c() == 0)
                func_02fbe3f0(6);
            return 0;
        }
        F32(h, 16) = 0;
    }
    if (func_03042d6c(h, c, d, e) != 0)
        return h;
    if (allocated && h != 0) {
        func_02fb954c(F32(h, 4));
        func_02fbe754(h);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3e6c
extern u8* data_02fcc1cc;
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void func_03043bb4(u32 reg, u32 v);
extern void func_02fc3bb8(int a);
extern void func_02fc2f5c(void* dst, u32 reg);
u16 ARM7i_02FC3E6C(void)
{
    int e = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) &= 0xffff0100;
    func_037c6ed4(e);
    while (F32(data_02fcc1cc, 0x34) == 0) {
        func_03043bb4(0x04004804, 0);
        func_03043bb4(0x04004806, 16);
        func_02fc3bb8(1);
        if (F32(data_02fcc1cc, 0x34) != 0)
            continue;
        func_02fc2f5c(data_02fcc1cc + 32, 0x0400480c);
        func_02fc2f5c(data_02fcc1cc + 34, 0x0400480e);
        if (REG16(0x0400480e) & 0x8000)
            break;
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fa370c
extern u8 data_02fd40cc[];
extern u8* data_02fcbba0;
extern void func_037c67bc(void* a);
extern void func_02fa21e0(u8* e);
int ARM7i_02FA370C(u32 id, u32 a, u32 b)
{
    u8* cur;
    u8* prev;
    u8* next;
    int count;
    count = 0;
    prev = 0;
    cur = (u8*)F32(data_02fd40cc, 20);
    while (cur != 0) {
        next = (u8*)F32(cur, 20);
        if (F32(cur, 16) == id && (F32(cur, 8) == a || a == (u32)-1) && (F32(cur, 12) == b || b == (u32)-1)) {
            if (prev == 0)
                F32(data_02fd40cc, 20) = (u32)next;
            else
                F32(prev, 20) = (u32)next;
            if (cur == (u8*)F32(data_02fd40cc, 0)) {
                func_037c67bc(data_02fcbba0 + 0x2260);
                F32(data_02fd40cc, 0) = 0;
            }
            func_02fa21e0(cur);
            count++;
        } else {
            prev = cur;
        }
        cur = next;
    }
    return count;
}
#endif

#if ARM7I_FUNCTION == 0x02fa315c
struct Item_02FA315C { u32 f0; struct Item_02FA315C* chain; u32 f8; s32 key; };
struct Set_02FA315C { u32 f0; struct Item_02FA315C** items; s32 count; };
extern struct Item_02FA315C** func_02fa2194(void* p, u32 size);
extern void func_02fa2250(void* dst, const void* src, u32 n);
int ARM7i_02FA315C(struct Set_02FA315C* set, struct Item_02FA315C* item)
{
    s32 i;
    struct Item_02FA315C** items;
    struct Item_02FA315C* e;
    s32 n;
    n = set->count;
    for (i = 0; i < n; i++) {
        e = set->items[i];
        if (e->key == item->key) {
            for (; e->chain != 0; e = e->chain)
                ;
            e->chain = item;
            return 0;
        }
    }
    items = func_02fa2194(set->items, (n + 1) * 4);
    if (items == 0)
        return -1;
    n = set->count;
    for (i = 0; i < n; i++) {
        if (items[i]->key < item->key)
            break;
    }
    func_02fa2250(&items[i + 1], &items[i], (n - i) * 4);
    items[i] = item;
    set->items = items;
    set->count++;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0ee4
extern u32 data_02fe1610;
extern u32 data_037fb490[];
extern u8 data_037fb49c[];
extern int func_02fc0d70(u32 a, u32 b, u32 c, u32 d);
extern int func_02fc2c24(int a, int b, u32* req);
int ARM7i_02FC0EE4(int a, int b, u32* req)
{
    u32 save;
    u32 len;
    int r;
    if (func_02fc0d70(req[0], req[1], req[2], req[7]) != 0)
        return 0;
    len = req[1];
    if (len > 8 || (req[7] == 1024 && req[2] > data_02fe1610 - 8))
        return func_02fc2c24(a, b, req);
    save = req[0];
    req[1] = 8;
    req[0] = (u32)data_037fb49c;
    r = func_02fc2c24(a, b, req);
    if (r != 0)
        return r;
    data_037fb490[0] = req[7];
    data_037fb490[1] = 1;
    data_037fb490[2] = req[2];
    return func_02fc0d70(save, len, req[2], req[7]) == 0 ? 4 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf3a8
extern u32 data_03045d2c;
struct Req_03045D54 { u32 len; u32 value; u32 data; };
extern struct Req_03045D54 data_03045d54;
extern void func_037c75d4(void* p, int c, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042a1c(int a, void* buf, u32 n);
extern int func_02faf868(int a, void* buf, u32 n);
int ARM7i_02FAF3A8(int a, u32 value, void* io)
{
    u32 len;
    func_037c75d4(&data_03045d54, 0, 12);
    if (data_03045d2c != 0)
        return -1;
    len = 4;
    func_037c7668(&len, &data_03045d54.len, 4);
    func_037c7668(&value, &data_03045d54.value, 4);
    func_037c7668(io, &data_03045d54.data, 4);
    if (func_03042a1c(a, &data_03045d54, 12) != 0)
        return -1;
    if (func_02faf868(a, &data_03045d54, 4) != 0)
        return -1;
    func_037c7668(&data_03045d54.len, io, 4);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fae6ec
extern void* func_03041430(u32 size);
extern void func_03041614(void* p, u32 size);
extern u8* func_0304177c(void* p);
extern void func_037c75d4(void* p, int c, u32 n);
extern void func_037c7668(const void* src, void* dst, u32 n);
extern int func_03042624(int a, void* p, u16 type, int mode);
int ARM7i_02FAE6EC(int a, u32 kind, u8 b, u8 c, u8 len, const void* key, const void* data, u8 d, int mode)
{
    void* m;
    u8* q;
    if (kind > 3 || len > 32 || data == 0)
        return 14;
    if (b != 2 && key == 0)
        return 14;
    m = func_03041430(45);
    if (m == 0)
        return 2;
    func_03041614(m, 45);
    q = func_0304177c(m);
    func_037c75d4(q, 0, 45);
    q[0] = kind;
    q[1] = b;
    q[2] = c;
    q[3] = len;
    func_037c7668(data, q + 12, len);
    if (key != 0)
        func_037c7668(key, q + 4, 8);
    q[44] = d;
    return func_03042624(a, m, 22, mode);
}
#endif

#if ARM7I_FUNCTION == 0x02f9a38c
extern u8* func_02f9ebb0(u8* p, int a, int b);
extern int func_037c072c(int a, int b);
extern void func_02f9de60(void);
extern void func_02f9a474(void);
extern void func_02f979c4(u16 a, void (*cb)(void));
extern void func_02f9dac8(int a);
extern void func_02f9da64(int a);
extern void func_02f9ddd4(int a, int b);
extern void func_02f9a950(void);
void ARM7i_02F9A38C(void)
{
    u8* q = WORK + 0x404;
    u8* p;
    switch (F16(q, 0)) {
    case 48:
        p = func_02f9ebb0((u8*)F32(q, 24) + 16, 0, 0);
        if (p == 0) {
            F16((u8*)F32(q, 28), 4) = 8;
            F16(q, 0) = 53;
            func_037c072c(2, 2);
        } else {
            F16(p, 44) = F16((u8*)F32(q, 24), 22);
            F16(p, 46) = 1;
            F16(p, 48) = 0;
            F16(q, 0) = 49;
            func_02f9de60();
            func_02f979c4(F16((u8*)F32(q, 24), 24), func_02f9a474);
        }
        break;
    case 53:
        func_02f9dac8(1);
        func_02f9da64(1);
        func_02f9ddd4(1, 0);
        F16(q, 0) = 0;
        func_02f9a950();
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb1a84
struct Param_02FB1A84 { u32 f0; u16 flags; u16 f6; u32 f8; };
struct Entry_03046F68 { u32 f0; u32 id; u32 f8; };
typedef void (*Method_02FB1A84)(u8* obj, u32 id);
extern u32 data_03044108;
extern struct Entry_03046F68 data_03046f68[];
extern u32 data_03046d90;
extern u8 data_03046df4[];
extern void func_037d97ec(u32 obj, u32 cmd, void* buf, u32 len);
extern void func_037c75d4(void* p, int c, u32 n);
extern void func_037d8198(void* msg);
void ARM7i_02FB1A84(u8** s)
{
    if (s != 0) {
        u32 i;
        func_037d97ec((u32)s[0], 27, 0, 0);
        if (data_03044108 != 0) {
            struct Param_02FB1A84 param;
            func_037c75d4(&param, 0, 12);
            param.flags = F16((u8*)F32(s[0], 52), 160) & 0xfff0;
            param.flags |= 3;
            func_037d97ec((u32)s[0], 0xe004, &param, 12);
        }
        for (i = 0; i < 32; i++)
            ((Method_02FB1A84)F32(s[0], 28))(s[0], data_03046f68[i].id);
        data_03046d90 = 0;
    } else {
        func_037d8198(data_03046df4);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fca3d0
typedef void (*Handler_02FCA3D0)(u32* req);
extern u32* volatile data_02fe5d00;
extern Handler_02FCA3D0 data_02fcb9a4[];
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void func_037c4f60(void* q);
extern void func_037c87a8(u32 a, u32 b);
extern void func_02fc6ddc(u32 a);
extern void func_02fca1d0(u32* req);
extern void func_02fca128(u32* req);
void ARM7i_02FCA3D0(void)
{
    int done = 0;
    u32* last = 0;
    u32* req;
    int e;
    for (;;) {
        e = func_037c6ec0();
        while (data_02fe5d00 == 0)
            func_037c4f60(0);
        req = data_02fe5d00;
        data_02fe5d00 = (u32*)req[3];
        func_037c6ed4(e);
        if (req[0] == 0x80000000) {
            if (req[2] & 1) {
                func_037c87a8(req[4], req[5]);
                last = req;
                func_02fc6ddc(req[6]);
            } else {
                req[1] = 0;
                done = 1;
                func_02fca1d0(req);
            }
            if (done && last) {
                last[1] = 0;
                func_02fca128(last);
            }
            continue;
        }
        if (req[0] >= 33) {
            req[1] = 4;
        } else if (data_02fcb9a4[req[0]] == 0) {
            req[1] = 4;
        } else {
            data_02fcb9a4[req[0]](req);
        }
        if ((req[2] & 1) == 0)
            func_02fca1d0(req);
        else
            func_02fca128(req);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fba16c
extern int func_02fb9d10(u8* v, u8* bpb);
extern u32 _u32_div_f(u32 a, u32 b);
int ARM7i_02FBA16C(u8* v, u8* bpb)
{
    u16 count;
    if (F16(v, 100) != 0)
        return func_02fb9d10(v, bpb);
    count = F16(bpb, 24);
    F32(v, 112) = count;
    v[98] = bpb[16];
    if (count == 0)
        F32(v, 112) = F32(bpb, 40);
    if (F16(bpb, 64) & 0x80) {
        F32(v, 60) = (F16(bpb, 64) & 15) * F32(v, 112) + F16(bpb, 14);
        v[98] = 1;
    } else {
        F32(v, 60) = F16(bpb, 14);
    }
    F32(v, 48) = F32(v, 112) * v[98] + F32(v, 60);
    F32(v, 44) = (F32(bpb, 68) - 2) * v[88] + F32(v, 48);
    F32(v, 56) = (F32(v, 104) - F32(v, 48)) / v[88] + 1;
    if (F32(v, 56) > (F32(v, 112) << 7) - 1)
        F32(v, 56) = (F32(v, 112) << 7) - 1;
    F32(v, 132) = F32(bpb, 76);
    F32(v, 124) = F32(bpb, 80);
    if (F32(v, 124) < 2 || F32(v, 124) >= F32(v, 56))
        F32(v, 124) = 2;
    F32(v, 128) = F32(v, 124);
    F16(v, 136) = F16(bpb, 72);
    F32(v, 40) = 8;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f92144
u8* ARM7i_02F92144(u16* frame, u8 id)
{
    u16 len = *frame;
    u8* p = (u8*)frame + 64;
    u8* end = p + len - 64;
    while (p[0] != id && p + p[1] + 2 <= end)
        p += p[1] + 2;
    return p[0] == id ? p : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f954b0
u8* ARM7i_02F954B0(u8 id, u32 len, u8* buf)
{
    u8* p = buf + 12;
    u8* end = buf + len;
    while (p[0] != id && p + p[1] + 2 <= end)
        p += p[1] + 2;
    if (p[0] == id)
        return p;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2a08
u32 ARM7i_02FB2A08(u8* v, u32 pos)
{
    u32 mask = F32(v, 36);
    u32 end = pos + mask;
    if (end > pos)
        return (end & ~mask) >> (F32(v, 92) + 9);
    end = mask + (pos - F32(v, 32));
    return ((end & ~mask) >> (F32(v, 92) + 9)) + 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc10b0
extern void func_02fcc688(void);
extern void func_02fcc7f4(void);
extern void func_02fcc7d4(u32 v);
extern void func_02fc106c(int a);
void ARM7i_02FC10B0(int a, u32 b)
{
    func_02fcc688();
    func_02fcc7f4();
    func_02fcc7d4(3);
    func_02fcc7f4();
    func_02fc106c(a);
    REG32(0x04004404) = b << 21;
    REG32(0x04004400) = 0xa000cc00;
}
#endif

#if ARM7I_FUNCTION == 0x02f96f40
extern void func_037c33f0(void);
extern void func_02f9db54(u16 ch);
extern void func_02f98ad8(u16 ch, int a);
void ARM7i_02F96F40(void)
{
    u8* q = WORK + 0x344;
    F16(q, 106) = 0;
    func_037c33f0();
    *(volatile u16*)0x0480802a = 0;
    if (F16(q, 136) != 0) {
        func_02f9db54(F16(q, 136));
        func_02f98ad8(F16(q, 136), 32);
        F16(q, 136) = 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fafb08
typedef void (*Free_0304639C)(u32 p);
extern u8 data_0304639c[];
extern void func_02fb1a84(u32 a);
extern void func_02fb0fa4(u8* s);
int ARM7i_02FAFB08(u8* h)
{
    u8* s;
    if (h == 0)
        return 0;
    s = (u8*)F32(h, 64);
    if (F32(s, 0x1148) != 0)
        ((Free_0304639C)F32(data_0304639c, 4))(F32(s, 0x1148));
    func_02fb1a84(F32(s, 0xe6c));
    func_02fb0fa4(s);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc730
#pragma opt_propagation off
void ARM7i_02FCC730(u32 mode, const u32* key)
{
    volatile u32* reg = (volatile u32*)0x04004400;
    u32 flag = 0;
    u32 v = reg[0];
    if (key != 0)
        flag = 0x100000;
    reg[0] = (((v & ~0x100000) | flag) & ~0x70000) | (mode << 16);
    if (key != 0) {
        reg[12] = key[0];
        reg[13] = key[1];
        reg[14] = key[2];
        reg[15] = key[3];
    }
}
#pragma opt_propagation reset
#endif

#if ARM7I_FUNCTION == 0x03043cf8
extern u8* data_02fcc1cc;
extern void func_02fc4b50(void);
extern void func_02fc2f28(volatile u16* reg, u16 mask);
extern void func_03043bb4(u32 reg, u16 v);
extern void func_03043be0(int cmd);
union CardAddress { u32 value; u16 halves[2]; };
u16 ARM7i_03043CF8(union CardAddress cmd)
{
    func_02fc4b50();
    if ((REG16(0x04004900) & 2) == 0)
        func_02fc2f28((volatile u16*)0x04004822, 0xfeff);
    func_03043bb4(0x04004804, cmd.halves[0]);
    func_03043bb4(0x04004806, cmd.halves[1]);
    func_03043be0(18);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02f8cdb8
extern u8 data_02fce79c[];
extern int func_037c6ec0(void);
extern void func_037c6ed4(int e);
extern void func_02f8f17c(int a, u32 b);
extern void func_02f8d854(void);
extern void func_02f88674(void);
extern u8* func_02f8a680(u8* buf, int a);
extern u8* func_02f8a348(u8* buf, int a);
extern void func_02f8ced4(u32 cmd, u16 result);
extern void func_02f8f4c4(u32 a);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8CDB8(void)
{
    u8 buf[512];
    int stopped;
    u16* msg;
    int e;
    u16* st;
    u16 result;
    st = (u16*)F32(data_02fce79c, 0x550);
    stopped = 0;
    if (st[0] != 9 && st[0] != 10) {
        msg = func_037dd618();
        msg[0] = 16;
        msg[1] = 3;
    } else {
        e = func_037c6ec0();
        if (F32(st, 12) == 1) {
            func_02f8f17c(0, 0xffff);
            stopped = 1;
        }
        F32(st, 12) = 0;
        func_02f8d854();
        func_02f88674();
        if (st[0] == 10)
            st[0] = 8;
        else if (st[0] == 9)
            st[0] = 7;
        func_037c6ed4(e);
        result = F16(func_02f8a680(buf, 0), 4);
        if (result != 0) {
            func_02f8ced4(0x216, result);
            return;
        }
        result = F16(func_02f8a348(buf, 7), 4);
        if (result != 0) {
            func_02f8ced4(0x104, result);
            return;
        }
        if (stopped)
            func_02f8f4c4(0xffff);
        msg = func_037dd618();
        msg[0] = 16;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d46c
typedef unsigned long long u64;
typedef signed long long s64;
extern u8 data_02fce79c[];
extern u8* func_02f8a56c(u8* buf, u16 a, u16 b, u16 c);
extern u64 func_037c6408(void);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D46C(u32* req)
{
    u8 buf[512];
    u16 interval = req[4];
    u8* st = (u8*)F32(data_02fce79c, 0x550);
    u16 result = F16(func_02f8a56c(buf, req[1], req[2], req[3]), 4);
    u16* msg;
    if (result != 0) {
        msg = func_037dd618();
        msg[0] = 29;
        msg[1] = 1;
        msg[2] = 0x211;
        msg[3] = result;
    } else {
        u64 now;
        int i;
        if (interval != 0xffff) {
            u64 ticks;
            if (interval == 0)
                ticks = 1;
            else
                ticks = (u64)((s64)(interval * 100) * 0x82ea) >> 6;
            *(u64*)(st + 0x7b8) = ticks;
        } else {
            *(u64*)(st + 0x7b8) = 0;
        }
        now = func_037c6408() | 1;
        for (i = 0; i < 16; i++)
            ((u64*)(st + 0x738))[i] = now;
        msg = func_037dd618();
        msg[0] = 29;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02fb68bc
extern int func_02fb6800(u8*** h, u32 id);
extern void func_02fbd48c(u8* e);
extern u8* func_02fbd434(void);
extern int func_02fb6ebc(u32 a, u32 b, u8* c, int d, int e);
extern u32 func_02fbe40c(void);
extern void func_02fbe3f0(u32 err);
int ARM7i_02FB68BC(u8*** h, u32 id)
{
    u8* cur = (u8*)F32(h[0][1], 44);
    u8* owner;
    u32 was;
    if (cur != 0) {
        if (F32(cur, 24) == id)
            return 1;
        if (func_02fb6800(h, F32(cur, 24)) == 0) {
            F32(h[0][1], 44) = 0;
            func_02fbd48c(cur);
            return 0;
        }
        F32(h[0][1], 44) = 0;
        func_02fbd48c(cur);
    }
    if (id != 0) {
    cur = func_02fbd434();
    if (cur == 0)
        return 0;
    F32(cur, 24) = id;
    owner = h[0][0];
    F32(cur, 20) = (u32)owner;
    was = F32(owner, 0x4b0);
    F32(owner, 0x4b0) = was | 32;
    was &= 32;
    if (func_02fb6ebc(F32((u8*)F32(cur, 20), 52), F32(cur, 24), cur + 28, 1, 0) == 0) {
        if (was == 0)
            F32((u8*)F32(cur, 20), 0x4b0) &= ~32;
        if (func_02fbe40c() == 0)
            func_02fbe3f0(70);
        F32(h[0][1], 44) = 0;
        func_02fbd48c(cur);
        return 0;
    }
    if (was == 0)
        F32((u8*)F32(cur, 20), 0x4b0) &= ~32;
    F32(h[0][1], 44) = (u32)cur;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd3a8
struct Flags_02FFE1B4 { u32 low:7; u32 b7:1; u32 mid:2; u32 b10:1; u32 high:21; };
extern u16 data_02fe7db8;
extern u16 data_02fe7dbc;
extern u8 data_02fe7dfc[];
extern u8 data_02fcc40c[];
extern u8 data_02fe7e14[];
extern u8 data_02fe7ed8[];
extern u8 data_02fe7e34[];
extern u8 data_02fe7fd8[];
extern void func_02fcc688(void);
extern void func_037c5770(void* m);
extern int func_037c7798(const void* a, const void* b, u32 n);
extern void func_037c5518(void* q, void* buf, int count);
extern void func_02fccc1c(void* arg);
extern void func_037c4d20(void* thread, void (*fn)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void func_037c5030(void* thread);
extern void func_037c78c0(void);
extern void func_02fcd388(void);
extern void func_037c79a8(int a, void (*fn)(void));
extern void func_02fcc69c(void);
extern void func_037c4228(u32 mask, void (*fn)(void));
extern void func_037c439c(u32 mask);
void ARM7i_02FCD3A8(u16 a, u16 b, u32 prio)
{
    u8* hw = (u8*)0x02ffe000;
    int enable;
    data_02fe7db8 = a;
    data_02fe7dbc = b;
    func_02fcc688();
    func_037c5770(data_02fe7dfc);
    enable = 1;
    if (((struct Flags_02FFE1B4*)(hw + 0x1b4))->b7 || ((struct Flags_02FFE1B4*)(hw + 0x1b4))->b10) {
        enable = 0;
    } else if (F32(hw, 0x234) & 1) {
        if (func_037c7798(hw + 0x231, data_02fcc40c, 3) == 0)
            enable = 0;
    }
    if (enable) {
        REG32(0x04004470) = 0;
        REG32(0x04004474) = 0;
        REG32(0x04004478) = 0;
        REG32(0x0400447c) = 0;
    }
    func_037c5518(data_02fe7e14, data_02fe7ed8, 64);
    func_037c4d20(data_02fe7e34, func_02fccc1c, 0, (void*)((u32)data_02fe7fd8 + 0x238), 0x238, prio);
    func_037c5030(data_02fe7e34);
    func_037c78c0();
    func_037c79a8(19, func_02fcd388);
    func_037c4228(0x1000, func_02fcc69c);
    REG32(0x0380fff8) &= ~0x1000;
    func_037c439c(0x1000);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6d04
typedef int (*Op_02FB6D04)(u32 a, int b, int c);
extern void func_02fb2910(u32 h);
extern int func_02fb22b8(u32 h);
extern int func_02fb6748(u8* s);
extern void func_02fbe3f0(u32 err);
extern void func_02fbe44c(u32 h, u32 err, int c);
int ARM7i_02FB6D04(u8* s, int a, int b, int notify)
{
    int r;
    u32 err;
    if (a != 0 && F32(s, 0) != 0 && F32(s, 4) != 0)
        func_02fb2910(F32(s, 52));
    if (F32(s, 0x4b0) & 0x40)
        r = ((Op_02FB6D04)F32(s, 0x4d0))(F32(s, 52), 0, 0);
    else
        r = 0;
    err = 0;
    if (r == 0) {
        if (F32(s, 0) != 0 || b != 0)
            goto ok;
        if (a != 0) {
            if (func_02fb22b8(F32(s, 52)) != 0)
                goto ok;
            err = 1;
        } else {
            func_02fbe3f0(50);
        }
    } else if (r == 3) {
        if (F32(s, 0) != 0 && (F32(s, 68) != 0 || func_02fb6748(s) != 0)) {
            func_02fbe3f0(50);
            err = 4;
        } else if (a != 0) {
            func_02fb2910(F32(s, 52));
            if (func_02fb22b8(F32(s, 52)) != 0)
                goto ok;
            err = 1;
        } else {
            func_02fbe3f0(50);
            err = 4;
        }
    } else if (r == 1) {
        func_02fbe3f0(53);
        err = 2;
    } else if (r == 2) {
        func_02fbe3f0(54);
        err = 3;
    } else {
        func_02fbe3f0(51);
        err = 5;
    }
    goto tail;
ok:
    return 1;
tail:
    if (err != 0 && notify != 0)
        func_02fbe44c(F32(s, 52), err, 0);
    F32(s, 4) = 1;
    return 0;
}
#endif
