/* ARM7i native wave 2: functions of build/agents/A7I_2.tsv, derived from ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
typedef signed char s8; typedef signed short s16; typedef signed long s32;

/* Byte-offset field views for structures whose layout is only known from ROM accesses. */
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define FP(p, o) (*(void**)((u8*)(p) + (o)))

/* ARM7 shared-area pointer (fixed hardware-mapped address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

extern u8 data_02fd0d30[];
extern u8 data_02fd1d30[];

#if ARM7I_FUNCTION == 0x02f90620
extern int func_02f888a8(void);
int ARM7i_TailCall_02F90620(void) { return func_02f888a8(); }
#endif

#if ARM7I_FUNCTION == 0x02f9062c
extern void func_02f90aac(void);
void ARM7i_TailCall_02F9062C(void) { func_02f90aac(); }
#endif

#if ARM7I_FUNCTION == 0x02f90468
extern void func_02f8c21c(u32 a, u32 b, u32 c);
void ARM7i_02F90468(u32 a) { func_02f8c21c(a, 1, 0); }
#endif

#if ARM7I_FUNCTION == 0x02f95a7c
void* ARM7i_SharedArea18_02F95A7C(void) { return SHARED_PTR + 0x18; }
#endif

#if ARM7I_FUNCTION == 0x02f92fd4
int ARM7i_Is888E_02F92FD4(u32 value) { return value == 0x888e; }
#endif

#if ARM7I_FUNCTION == 0x02f90aac
int ARM7i_02F90AAC(void) { return F32(data_02fd1d30, 0x914) != 0; }
#endif

#if ARM7I_FUNCTION == 0x02f90bfc
extern void func_037c5540(void* a, u32 b, u32 c);
extern u8 data_02fd0e88[];
void ARM7i_02F90BFC(u32 a) { func_037c5540(data_02fd0e88, a, 0); }
#endif

#if ARM7I_FUNCTION == 0x02f94f64
int ARM7i_02F94F64(u32* src) { F32(FP(data_02fd0d30, 0x2d4), 0x2c) = *src; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95f54
int ARM7i_02F95F54(u32 value) {
    if (value > 3) return 5;
    F16(SHARED_PTR + 0x300, 0x36) = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96224
int ARM7i_02F96224(u32 value) {
    if (value > 1) return 5;
    F16(SHARED_PTR + 0x300, 0x32) = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f905d8
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
void ARM7i_02F905D8(void) {
    u16* p = func_037dd618();
    p[0] = 0x29;
    p[1] = 4;
    func_037dd5cc(p);
}
#endif

#if ARM7I_FUNCTION == 0x02f905fc
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
void ARM7i_02F905FC(void) {
    u16* p = func_037dd618();
    p[0] = 0x2a;
    p[1] = 4;
    func_037dd5cc(p);
}
#endif

#if ARM7I_FUNCTION == 0x02f90a8c
int ARM7i_02F90A8C(u32 index) { return *(u8*)(F32(data_02fd0d30, 0x2d4) + index) == 1; }
#endif

#if ARM7I_FUNCTION == 0x02f93a28
extern void func_02f90a38(u32 a);
void ARM7i_02F93A28(u8* a) {
    F32(data_02fd0d30, 0x2e8) = F32(a, 4);
    func_02f90a38(0x1c);
}
#endif

#if ARM7I_FUNCTION == 0x02f95b1c
void ARM7i_02F95B1C(u32* p, u16 value) {
    p[0] = -1;
    p[1] = -1;
    ((u16*)p)[4] = 0;
    ((u16*)p)[5] = value;
}
#endif

#if ARM7I_FUNCTION == 0x02f91ff8
extern void func_02facd4c(u32 a, u32 b);
extern void func_02f90a38(u32 a);
void ARM7i_02F91FF8(u8* a) {
    func_02facd4c(F32(FP(data_02fd0d30, 0x2d4), 0x28), (u8)F32(a, 4));
    func_02f90a38(0x15);
}
#endif

#if ARM7I_FUNCTION == 0x02f93b0c
extern void func_037c7668(void* dst, void* src, u32 size);
int ARM7i_02F93B0C(void* src) {
    func_037c7668((u8*)FP(data_02fd0d30, 0x2d4) + 0x40, src, 6);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95d80
int ARM7i_02F95D80(u16 value) {
    if (value > 0xff) return 5;
    F16(SHARED_PTR + 0x300, 0x2a) = value;
    *(volatile u16*)0x0480802c = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96134
int ARM7i_02F96134(u16* src) {
    u16* dst = (u16*)(SHARED_PTR + 0x384);
    u32 i;
    for (i = 0; i < 16; i++) *dst++ = *src++;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95e6c
extern void func_02f96adc(void);
int ARM7i_02F95E6C(u32 value) {
    if (value > 2) return 5;
    F16(SHARED_PTR + 0x300, 0x30) = value;
    func_02f96adc();
    return 0;
}
#endif

struct SharedFlags33A { u16 bit0 : 1; u16 bit1 : 1; u16 rest : 14; };

#if ARM7I_FUNCTION == 0x02f95fd4
int ARM7i_02F95FD4(u16 value) {
    if (value > 1) return 5;
    ((struct SharedFlags33A*)(SHARED_PTR + 0x33a))->bit0 = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9600c
int ARM7i_02F9600C(u16 value) {
    if (value > 1) return 5;
    ((struct SharedFlags33A*)(SHARED_PTR + 0x33a))->bit1 = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96044
int ARM7i_02F96044(u32 value) {
    if (value > 0xff) return 5;
    F16(SHARED_PTR + 0x300, 0xc4) = 0;
    F16(SHARED_PTR + 0x300, 0xc2) = value;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f91834
extern u32 func_037c6ec0(void);
extern void func_037de280(void);
extern u32 func_037de5ec(u32 a, u32 b);
extern void func_037de2b0(void);
extern void func_037c6ed4(u32 state);
u32 ARM7i_02F91834(u32 a) {
    u32 state = func_037c6ec0();
    u32 result;
    func_037de280();
    result = func_037de5ec(4, a);
    func_037de2b0();
    func_037c6ed4(state);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f95798
extern void func_037cd8a0(u32 a);
extern void func_037cd400(u32 a);
void ARM7i_02F95798(void) {
    *(volatile u16*)0x04000304 &= 0xfffd;
    func_037cd8a0(1);
    func_037cd400(1);
}
#endif

#if ARM7I_FUNCTION == 0x02f95730
int ARM7i_02F95730(int value) {
    if (value < 12) return 0;
    if (value < 17) return 1;
    if (value < 22) return 2;
    return 3;
}
#endif

#if ARM7I_FUNCTION == 0x02f95758
extern u8 data_02fd3154[];
extern u8 data_02fd3164[];
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_02f957d4(u32 a);
void ARM7i_02F95758(u32 a) {
    F32(data_02fd3154, 4) = 0;
    F32(data_02fd3154, 8) = a;
    func_037c75d4(data_02fd3164, 0, 0xa4);
    func_02f957d4(a);
    F8(data_02fd3154, 0) = 3;
}
#endif

#if ARM7I_FUNCTION == 0x02f909a4
extern int func_037c7a18(u32 a, u32 b, u32 c);
extern void func_02f881fc(u32 a);
void ARM7i_02F909A4(u32 a) {
    while (func_037c7a18(0x16, a, 0) < 0) func_02f881fc(0x100);
}
#endif

#if ARM7I_FUNCTION == 0x02f95c68
extern void func_037c0a98(void* list, void* node);
void ARM7i_02F95C68(u8* list) {
    u8* node = FP(list, 0);
    if (F16(list, 8) != 0) {
        while (node != (u8*)-1) {
            u8* next = FP(node, 4);
            func_037c0a98(list, node);
            node = next;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f95db0
int ARM7i_02F95DB0(u32 value) {
    if (!(value & 0x7ffe)) return 5;
    F16(SHARED_PTR + 0x300, 0x2c) = value;
    F32(SHARED_PTR, 0x340) |= 4;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f91870
extern void func_02fad070(void* a, u32 b);
extern void func_02fad744(void* a, u32 b, u32 c, u32 d);
extern void func_02f90a38(u32 a);
void ARM7i_02F91870(void) {
    void* p = FP(FP(data_02fd0d30, 0x2d4), 0x28);
    func_02fad070(p, 0x7f);
    func_02fad744(p, 1, 5, 2);
    func_02f90a38(0x16);
}
#endif

#if ARM7I_FUNCTION == 0x02f945d0
extern u8 data_02f95320[];
extern u8 data_02f95328[];
extern void* data_02fca81c[];
void* ARM7i_02F945D0(u32 id) {
    u16 index = id - 0x1001;
    if (id == 5) return data_02f95320;
    if (id == 6) return data_02f95328;
    if (index >= 24) return 0;
    return data_02fca81c[index];
}
#endif

#if ARM7I_FUNCTION == 0x02f9546c
u16 ARM7i_02F9546C(u8* buf, u32 len) {
    u8* p = buf + 0xc;
    u8* end = buf + len;
    u16 count = 0;
    while (p[1] != 0 && p + p[1] + 2 <= end) {
        p += p[1] + 2;
        count++;
    }
    return count;
}
#endif

#if ARM7I_FUNCTION == 0x02f92144
u8* ARM7i_02F92144(u16* hdr, u32 id) {
    u8* p = (u8*)hdr + 0x40;
    u8* end = p + *hdr - 0x40;
    while (p[0] != id && p + p[1] + 2 <= end) p += p[1] + 2;
    if (p[0] != id) return 0;
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02f954b0
u8* ARM7i_02F954B0(u32 id, u32 len, u8* buf) {
    u8* p = buf + 0xc;
    u8* end = buf + len;
    while (p[0] != id && p + p[1] + 2 <= end) p += p[1] + 2;
    if (p[0] == id) return p;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f92fec
u16 ARM7i_02F92FEC(u8* frame) {
    u16 type = ((frame[0xc] << 8) & 0xff00) | frame[0xd];
    if (type <= 0x5f2) type = ((frame[0x14] << 8) & 0xff00) | frame[0x15];
    return type;
}
#endif

#if ARM7I_FUNCTION == 0x02f95878
extern void func_02f97a9c(void);
extern void func_02f96c0c(void);
extern void func_02f9760c(void);
extern void func_02f95c10(void);
extern void func_02f95a90(void);
extern void func_02f95ca8(u32 a, u16 b);
extern void func_02f9955c(void);
extern void func_02f9aee0(void);
extern void func_02f992ec(void);
extern void func_02f966d8(void);
void ARM7i_02F95878(void) {
    func_02f97a9c();
    func_02f96c0c();
    func_02f9760c();
    func_02f95c10();
    func_02f95a90();
    func_02f95ca8(F32(SHARED_PTR, 0x31c), F16(SHARED_PTR + 0x300, 0x20));
    func_02f9955c();
    func_02f9aee0();
    func_02f992ec();
    func_02f966d8();
}
#endif

#if ARM7I_FUNCTION == 0x02f94580
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern int func_037c55cc(void* queue, u32* out, u32 flags);
extern u8 data_02fd2324[];
u32 ARM7i_02F94580(void) {
    u32 out = 0;
    u32 state = func_037c6ec0();
    if (func_037c55cc(data_02fd2324, &out, 0) == 0) {
        func_037c6ed4(state);
        return 0;
    }
    func_037c6ed4(state);
    return out;
}
#endif

#if ARM7I_FUNCTION == 0x02f95c10
extern void func_02f95c68(void* list);
void ARM7i_02F95C10(void) {
    u8* s = SHARED_PTR;
    func_02f95c68(s + 0x194);
    func_02f95c68(s + 0x1a0);
    func_02f95c68(s + 0x1ac);
    func_02f95c68(s + 0x1b8);
    func_02f95c68(s + 0x1c4);
    func_02f95c68(s + 0x1d0);
    func_02f95c68(s + 0x1dc);
    func_02f95c68(s + 0x1e8);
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

#if ARM7I_FUNCTION == 0x02f95330
u16 ARM7i_02F95330(u32 channel) {
    if (channel == 14) return 2484;
    if (channel < 14) return 2407 + channel * 5;
    if (channel < 27) return 2512 + (channel - 15) * 20;
    return 5000 + channel * 5;
}
#endif

#if ARM7I_FUNCTION == 0x02f95d24
extern void func_02f96fdc(void* dst, void* src);
int ARM7i_02F95D24(u16* addr) {
    if (*addr & 1) return 5;
    func_02f96fdc(SHARED_PTR + 0x324, addr);
    func_02f96fdc((void*)0x04808018, addr);
    F32(SHARED_PTR, 0x340) |= 2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f95f78
extern void func_037c7460(void* dst, void* src, u32 size);
int ARM7i_02F95F78(u8* dst) {
    u8* src = (u8*)0x04805f80;
    func_037c7460(dst, src, 0x14);
    func_037c7460(dst + 0x14, src + 0x20, 0x14);
    func_037c7460(dst + 0x28, src + 0x40, 0x14);
    func_037c7460(dst + 0x3c, src + 0x60, 0x14);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f90940
extern u8 data_02fced30[];
extern void func_02f881fc(u32 a);
struct Work02F90940 { u8 pad[0x22d0]; u8* lock; };
void* ARM7i_02F90940(void) {
    struct Work02F90940* work = (struct Work02F90940*)data_02fced30;
    if (FP(data_02fd0d30, 0x2d0) == 0) return 0;
    while (*work->lock & 1) func_02f881fc(0x100);
    *work->lock |= 1;
    return FP(work->lock, 4);
}
#endif

#if ARM7I_FUNCTION == 0x02f90b98
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern int func_037c55cc(void* queue, u32* out, u32 flags);
extern u8 data_02fd1204[];
u16* ARM7i_02F90B98(u32 value) {
    u16* out = 0;
    u32 state = func_037c6ec0();
    if (func_037c55cc(data_02fd1204, (u32*)&out, 0) == 0) {
        func_037c6ed4(state);
        return 0;
    }
    *out = value | 0x4000;
    func_037c6ed4(state);
    return out;
}
#endif

#if ARM7I_FUNCTION == 0x02f9538c
u8 ARM7i_02F9538C(u16 freq) {
    if (freq == 2484) return 14;
    if (freq < 2484) return (freq - 2407) / 5;
    if (freq < 5000) return (freq - 2512) / 20 + 15;
    return (freq - 5000) / 5;
}
#endif

#if ARM7I_FUNCTION == 0x02f917cc
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037de280(void);
extern void func_037de2b0(void);
extern u32 func_037de324(u32 bus, u32 reg, u32 value);
extern u32 func_02f91834(u32 reg);
void ARM7i_02F917CC(int enable) {
    u32 reg = 0x30;
    u8 mask = 0x10;
    u8 value;
    u32 state;
    u32 newValue;
    func_037de280();
    value = enable ? 0x10 : 0;
    newValue = func_02f91834(reg);
    newValue &= (u8)~mask;
    newValue |= value & mask;
    state = func_037c6ec0();
    func_037de280();
    func_037de324(4, reg, newValue);
    func_037de2b0();
    func_037c6ed4(state);
    func_037de2b0();
}
#endif

#if ARM7I_FUNCTION == 0x02f94100
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern void func_037de280(void);
extern void func_037de2b0(void);
extern u32 func_037de324(u32 bus, u32 reg, u32 value);
extern u32 func_02f9416c(u32 reg);
u32 ARM7i_02F94100(u32 reg, u8 value, u8 mask) {
    u32 state;
    u32 result;
    u32 newValue;
    func_037de280();
    newValue = func_02f9416c(reg);
    newValue &= (u8)~mask;
    newValue |= value & mask;
    state = func_037c6ec0();
    func_037de280();
    result = func_037de324(4, reg, newValue);
    func_037de2b0();
    func_037c6ed4(state);
    func_037de2b0();
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f931ec
extern u8 data_02fced30[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02f90a38(u32 a);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
extern u8 data_02fd0fc8[];
void ARM7i_02F931EC(u8* a) {
    u8* work = data_02fced30;
    u16* msg;
    F32(FP(data_02fd0d30, 0x2d4), 0xa4) = F32(a, 4);
    func_037c5794(data_02fd0fc8);
    func_02f90a38(0xe);
    msg = func_02f90940();
    if (msg) {
        msg[0] = 0xe;
        msg[1] = 0;
        func_02f909a4(msg);
    }
    func_037c57e8(work + 0x2298);
}
#endif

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

#if ARM7I_FUNCTION == 0x02f943d0
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F943D0(u32 unused, u32 a, u32 b) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 1;
    msg[1] = a;
    msg[2] = b;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9443c
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F9443C(u32 unused, u32 a) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 3;
    msg[1] = a;
    msg[2] = 0;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f944a8
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F944A8(u32 unused, u32 a) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 2;
    msg[1] = a;
    msg[2] = 0;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f94514
extern u8 data_02fced30[];
extern u32* func_02f94580(void);
extern int func_037c5540(void* queue, void* msg, u32 flags);
int ARM7i_02F94514(u32 a) {
    u8* work = data_02fced30;
    u32* msg = func_02f94580();
    if (msg == 0) return -1;
    msg[0] = 4;
    msg[1] = a;
    msg[2] = 0;
    if (func_037c5540(work + 0x21f8, msg, 0) == 0) func_037c5540(work + 0x35f4, msg, 1);
    return 0;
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

#if ARM7I_FUNCTION == 0x02f8fcd4
extern u8 data_02fce79c[];
extern u8 data_02fcd79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
extern void func_037cd8a0(u32 a);
void ARM7i_02F8FCD4(void) {
    u8* work = data_02fcd79c;
    u16* state = FP(data_02fce79c, 0x550);
    u16* msg;
    if (*state != 1) {
        msg = func_037dd618();
        msg[0] = 4;
        msg[1] = 3;
    } else {
        func_037cd8a0(1);
        *state = 0;
        F32(work, 0x1590) = 0;
        msg = func_037dd618();
        msg[0] = 4;
        msg[1] = 0;
    }
    func_037dd5cc(msg);
}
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

#if ARM7I_FUNCTION == 0x02f903f4
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* p);
extern u16* func_02f8a6d8(void* buf, u16 id);
void ARM7i_02F903F4(u32* args) {
    u8 buf[0x200];
    u16 value = func_02f8a6d8(buf, args[1])[2];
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

#if ARM7I_FUNCTION == 0x02f92a9c
extern void func_02fac970(void* a, u32 b);
extern void func_02fac8e0(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
extern void func_02face2c(void* a);
extern void func_02f90a38(u32 a);
void ARM7i_02F92A9C(void) {
    void* p = FP(FP(data_02fd0d30, 0x2d4), 0x28);
    func_02fac970(p, 1);
    func_02fac8e0(p, 0xffff, 0xffff, 0xffff, 200, 200, 200, 0, 1);
    func_02face2c(p);
    func_02f90a38(0x14);
}
#endif

#if ARM7I_FUNCTION == 0x02f938b4
extern int func_02fad228(void* a, u32* b);
extern void func_02f90a38(u32 a);
void ARM7i_02F938B4(u32* args) {
    u16 msg[2];
    u32 req[2];
    u16 result;
    void* p = FP(FP(data_02fd0d30, 0x2d4), 0x28);
    F32(data_02fd0d30, 0x2e0) = args[2];
    req[0] = 0xe;
    req[1] = args[1];
    result = 0;
    if (func_02fad228(p, req)) result = 9;
    if (args[2]) {
        msg[0] = 0x1a;
        msg[1] = result;
        ((void (*)(u16*))args[2])(msg);
    }
    func_02f90a38(0x1a);
}
#endif

#if ARM7I_FUNCTION == 0x02f920c8
extern u8 data_02fd10b0[];
extern int func_037c7798(void* a, void* b, u32 size);
u8* ARM7i_02F920C8(u8* p, u32 len, int index) {
    u8* end = p + len;
    u8* base = data_02fd10b0;
    int i;
    for (i = 0; i <= index; i++) {
        u8* next = p + *(u16*)p;
        if (next > end) return 0;
        if (i == index) break;
        p = next;
    }
    if (*(u16*)p != 0 && func_037c7798(p + 0xc, base + 0xe, F32(base, 0x30)) == 0) return p;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f953f0
extern u8* func_02f954b0(u32 id, u32 len, u8* buf);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7668(void* a, void* b, u32 size);
int ARM7i_02F953F0(u8* buf, u16 len, u16* outLen, u8* out) {
    u8* e = func_02f954b0(0, len, buf);
    if (e == 0) return 0;
    func_037c75d4(out, 0, 0x20);
    if (e[1] > 0x20) {
        *outLen = 0;
        return 0;
    }
    func_037c7668(e + 2, out, e[1]);
    *outLen = e[1];
    return 1;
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

#if ARM7I_FUNCTION == 0x02f95df0
extern void func_02f96b5c(u16 a);
int ARM7i_02F95DF0(u32 value) {
    if (value > 3) return 5;
    F16(SHARED_PTR + 0x300, 0x2e) = value;
    F16(SHARED_PTR + 0x300, 0x50) = value;
    *(volatile u16*)0x04808006 = (*(volatile u16*)0x04808006 & 0xfff8) | value;
    func_02f96b5c(F16(SHARED_PTR + 0x300, 0x52));
    F32(SHARED_PTR, 0x340) |= 8;
    return 0;
}
#endif
