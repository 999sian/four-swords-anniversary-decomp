typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#if ARM7_FUNCTION == 1
extern u32 data_037e54e8;
extern const u16 data_037dc018[], data_037dc010[], data_037dc702[], data_037dc6b6[];
extern int FUN_037df0d0(int op, ...);
extern int FUN_037df458(u32, int, int);
extern int FUN_037df740(u32);
extern int FUN_037df808(u32);
extern int FUN_037df898(u32);
extern int FUN_037dfaa4(u32);
extern int FUN_037dfb1c(u32);
extern int FUN_037dfbfc(u32);
extern int FUN_037dfcd8(u32);
extern int FUN_037dfd14(u32);
extern int FUN_037e1dac(u32, int);
extern int FUN_037e2050(u32, int);

#pragma always_inline on
static inline int Prepare(u32 mask)
{
    int ok = FUN_037df458(mask & ~data_037e54e8, 22, 32) ? 1 : 0;
    if (ok) {
        int b = (mask & 2) ? FUN_037dfaa4(2) : 1;
        ok = b ? 1 : 0;
    }
    return ok ? 1 : 0;
}

static inline int Mode1(u32 mask)
{
    int ok = 0;
    if (!FUN_037df458(mask & ~data_037e54e8, 22, 32))
        ok = 0;
    else if (FUN_037df898(mask))
        ok = 1;
    return ok ? 1 : 0;
}

static inline int Mode2(u32 mask)
{
    int result = FUN_037dfd14(mask);
    int ok = 0;
    if (result && FUN_037e1dac(mask, 0) && FUN_037dfcd8(mask) &&
        FUN_037e2050(mask, 1) && FUN_037df740(mask) && FUN_037dfbfc(mask))
        ok = 1;
    return ok ? 1 : 0;
}

static inline int Mode3(u32 mask)
{
    int ok = 0;
    int r;
    if (FUN_037df0d0(0, mask, 4, data_037dc010, data_037dc018))
        ok = 1;
    if (!ok)
        r = 0;
    else if (!FUN_037e1dac(mask, 2))
        r = 0;
    else if (!FUN_037dfcd8(mask))
        r = 0;
    else if (!FUN_037dfb1c(mask))
        r = 0;
    else if (!FUN_037e2050(mask, -1))
        r = 0;
    else if (!FUN_037df740(mask))
        r = 0;
    else
        r = 1;
    return r ? 1 : 0;
}

static inline int Mode4(u32 mask)
{
    int r;
    if (!FUN_037dfd14(mask))
        r = 0;
    else if (!FUN_037e1dac(mask, 2))
        r = 0;
    else if (!(FUN_037df0d0(8, mask, 38, data_037dc6b6, data_037dc702) ? 1 : 0))
        r = 0;
    else if (!FUN_037dfb1c(mask))
        r = 0;
    else if (!FUN_037e2050(mask, 2))
        r = 0;
    else if (!FUN_037df740(mask))
        r = 0;
    else
        r = 1;
    return r ? 1 : 0;
}

// rom: 0x037e151c FUN_037e151c
int FUN_037e151c(u32 mask, u32 mode)
{
    switch (mode) {
    case 0: {
        int ok = Prepare(mask);
        if (ok)
            ok = FUN_037df808(mask) ? 1 : 0;
        ok = ok ? 1 : 0;
        return ok ? 1 : ok;
    }
    case 1:
        return Mode1(mask);
    case 2: {
        int ok = Prepare(mask);
        if (ok)
            ok = Mode2(mask);
        ok = ok ? 1 : 0;
        return ok ? 1 : ok;
    }
    case 3: {
        int ok = Prepare(mask);
        if (ok)
            ok = Mode3(mask);
        ok = ok ? 1 : 0;
        return ok ? 1 : ok;
    }
    case 4: {
        int ok = Prepare(mask);
        if (ok)
            ok = Mode4(mask);
        ok = ok ? 1 : 0;
        return ok ? 1 : ok;
    }
    }
    return 0;
}
#pragma always_inline reset
#endif

#if ARM7_FUNCTION == 2
typedef struct { u8 reg, len; } Pair;
typedef struct {
    u32 mask;
    u8 values[12], defaults[12];
    u8 index, mode, previous, next, enabled, dirty;
} Channel;
typedef struct {
    u8 stack[0x200], thread[0xa4], queue[0x20];
    void *messages[4];
    u8 alarm[3][0x2c];
    Channel channels[2];
    u8 tail[8];
} Camera;
extern Camera *data_037e5514;
extern struct { u16 pending, irqDepth; void *current; } data_037fc5ac;
extern void *FUN_037c5ca4(int, int, u32);
extern void OS_Terminate(void);
extern void OS_InitMessageQueue(void *, void **, int);
extern u32 OS_GetThreadPriority(void *);
extern void OS_CreateThread(void *, void (*)(void *), void *, void *, u32, u32);
extern void OS_WakeupThreadDirect(void *);
extern void OS_CreateAlarm(void *);
extern void OS_CancelAlarm(void *);
extern u64 OS_GetTick(void);
extern void OS_SetPeriodicAlarm(void *, u64, u64, void (*)(void *), void *);
extern void FUN_037e2ee4(void *);
extern int FUN_037e2ec0(void);
extern void MI_CpuCopy8(const void *, void *, u32);
extern int FUN_037e24c0(u32, int, const u8 *, int);
extern int FUN_037e2670(u32, const Pair *, const u8 *, int);
extern int FUN_037e3730(u32);
extern const u8 data_037dcab4[], data_037dcaf0[], data_037dcac0[], data_037dcacc[];
extern const u8 data_037dce5f[], data_037dcb0a[], data_037dca62[], data_037dca40[];
extern const Pair data_037dcc37[], data_037dcb2f[], data_037dca8a[], data_037dca84[];

#pragma always_inline on
static inline int WritePairs(u32 mask, const Pair *p, const u8 *buf, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (!FUN_037e24c0(mask, p[i].reg, buf, p[i].len))
            return 0;
        buf += p[i].len;
    }
    return 1;
}

static inline void ResetChannel(int i, const u8 *values, const u8 *defaults)
{
    data_037e5514->channels[i].mask = 1;
    data_037e5514->channels[i].index = 0;
    data_037e5514->channels[i].mode = 0;
    data_037e5514->channels[i].enabled = 0;
    data_037e5514->channels[i].dirty = 1;
    MI_CpuCopy8(values, data_037e5514->channels[i].values, 12);
    MI_CpuCopy8(defaults, data_037e5514->channels[i].defaults, 12);
}

// rom: 0x037e33d4 FUN_037e33d4
int FUN_037e33d4(u32 mask)
{
    int a, b;
    if (!data_037e5514) {
        data_037e5514 = FUN_037c5ca4(8, -1, sizeof(Camera));
        if (!data_037e5514)
            OS_Terminate();
        OS_InitMessageQueue(data_037e5514->queue, data_037e5514->messages, 4);
        OS_CreateThread(data_037e5514->thread, FUN_037e2ee4, 0, data_037e5514->stack + 0x200, 0x200,
                        OS_GetThreadPriority(data_037fc5ac.current));
        OS_WakeupThreadDirect(data_037e5514->thread);
        OS_CreateAlarm(data_037e5514->alarm[0]);
        OS_CreateAlarm(data_037e5514->alarm[1]);
        OS_CreateAlarm(data_037e5514->alarm[2]);
        data_037e5514->channels[0].previous = data_037e5514->channels[1].previous = 0;
        data_037e5514->channels[0].next = data_037e5514->channels[1].next = 0;
        OS_SetPeriodicAlarm(data_037e5514->alarm[0], OS_GetTick() + 1, 0x4fe752, (void (*)(void *))FUN_037e2ec0, 0);
    }
    OS_CancelAlarm(data_037e5514->alarm[1]);
    OS_CancelAlarm(data_037e5514->alarm[2]);
    if ((mask & 1) != 0)
        ResetChannel(0, data_037dcab4, data_037dcaf0);
    if ((mask & 2) != 0)
        ResetChannel(1, data_037dcac0, data_037dcacc);
    if (WritePairs(mask, data_037dcc37, data_037dce5f, 67)) {
        a = (mask & 1) ? WritePairs(1, data_037dcb2f, data_037dcb0a, 11) : 1;
        b = (mask & 2) ? WritePairs(2, data_037dca8a, data_037dca62, 4) : 1;
        if (a & b)
            return FUN_037e2670(mask, data_037dca84, data_037dca40, 3);
        return 0;
    }
    FUN_037e3730(mask);
    return 0;
}
#pragma always_inline reset
#endif

#if ARM7_FUNCTION == 3
typedef struct { u16 f0, f2, f4; } RegVal;
extern int FUN_037df0d0(int op, ...);
extern int FUN_037df548(u32 dev, u32 reg, u16 *out);
extern int FUN_037df69c(u32 dev, u32 reg, u16 val);
extern int FUN_037dfd54(u32 mask);
extern void OS_Sleep(u32 ms);
extern RegVal *data_037df0b8, *data_037df0bc, *data_037df0c4, *data_037df0cc;
extern u32 data_037e54e0, data_037e54e4, data_037e54e8;
extern const u16 data_037dbf8c[], data_037dbf9c[], data_037dbf98[], data_037dbf9e[];
extern const u16 data_037dbff8[], data_037dbfec[], data_037dc0a8[], data_037dc0d0[];
extern const u16 data_037dbfa4[], data_037dbfd4[], data_037dc2b6[], data_037dc27c[];
extern const u16 data_037dc966[], data_037dc89a[], data_037dc144[], data_037dc12c[];
extern const u16 data_037dbfcc[], data_037dbfdc[], data_037dc102[], data_037dc0f0[];
extern const u16 data_037dc004[], data_037dbff2[], data_037dbfa0[], data_037dbfc0[];
extern const u16 data_037dc1ae[], data_037dc190[], data_037dbfb4[], data_037dbfac[];
extern const u16 data_037dbfd8[], data_037dbfc8[];
extern RegVal data_037dc20c[], data_037dc566[];
extern RegVal *data_037df0c0;
extern RegVal *data_037df0c8;
extern u32 data_037e54d8;
extern u32 data_037e54dc;
extern int FUN_037df960(u32 x);
extern int FUN_037df740(u32 x);
extern int FUN_037dfa60(u32 x);
extern int FUN_037dfae0(u32 x);
extern int FUN_037df898(u32 x);
extern int FUN_037dfaa4(u32 x);
extern int FUN_037df808(u32 x);
#pragma always_inline on
static inline int Init05ecB(u32 x)
{
    u16 v;
    int ok;
    int r;
    if (!FUN_037df0d0(0, x, 1, data_037dbf9c, data_037dbf8c))
        return 0;
    OS_Sleep(1);
    if (!FUN_037df0d0(0, x, 1, data_037dbf9e, data_037dbf98))
        return 0;
    OS_Sleep(1);
    if (!FUN_037df0d0(0, x, 3, data_037dbfec, data_037dbff8))
        return 0;
    if (!FUN_037df0d0(4, x, 24, 0x4000, 0, 1000))
        return 0;
    if (!FUN_037df0d0(3, x, 0x301a, 4, 0, 1000))
        return 0;
    ok = 1;
    if (!FUN_037df0d0(8, x, 5, data_037dc0d0, data_037dc0a8))
        ok = 0;
    r = 0;
    if (!ok)
        return r;
    if (!FUN_037df548(x, 0xa115, &v))
        return r;
    if (!FUN_037df69c(x, 0xa115, v | 2))
        return r;
    OS_Sleep(10);
    if (!FUN_037df0d0(8, x, 2, data_037dbfd4, data_037dbfa4))
        return 0;
    return 1;
}

static inline int Init05ecC(u32 x)
{
    int r;
    if (!FUN_037df960(x))
        r = 0;
    else if (!FUN_037df0d0(8, x, 29, data_037dc27c, data_037dc2b6))
        r = 0;
    else if (!FUN_037df740(x))
        r = 0;
    else
        r = 1;
    return r;
}

static inline int Init05ecD(u32 x)
{
    int r = 0;
    if (FUN_037df0d0(0, x, 102, data_037dc89a, data_037dc966)) {
        int t = FUN_037df0d0(1, x, 0x3210, 8);
        if (t)
            r = 1;
    }
    return r;
}

static inline int Init05ecE2(u32 x)
{
    int r;
    if (!FUN_037df0d0(8, x, 2, data_037dbfdc, data_037dbfcc))
        r = 0;
    else if (!FUN_037df740(x))
        r = 0;
    else if (!FUN_037df0d0(7, x, 0xa207, 12))
        r = 0;
    else
        r = 1;
    return r;
}

static inline int Init05ecE(u32 x)
{
    int r;
    if (!FUN_037df0d0(8, x, 12, data_037dc12c, data_037dc144))
        r = 0;
    else if (!Init05ecE2(x))
        r = 0;
    else
        r = 1;
    return r;
}

static inline int Init05ecF(u32 x)
{
    int t = FUN_037df0d0(8, x, 9, data_037dc0f0, data_037dc102);
    int r = 0;
    if (t) {
        int u = FUN_037df0d0(0, x, 3, data_037dbff2, data_037dc004);
        if (u)
            r = 1;
    }
    return r;
}

static inline int Init05ecG(u32 x)
{
    int r = 0;
    if (FUN_037df0d0(0, x, 2, data_037dbfc0, data_037dbfa0)) {
        int t = FUN_037df0d0(8, x, 15, data_037dc190, data_037dc1ae);
        if (t)
            r = 1;
    }
    return r;
}

static inline int Init05ecI(void)
{
    int r;
    if (!(FUN_037df0d0(8, 2, 2, data_037dbfc8, data_037dbfd8) ? 1 : 0))
        r = 0;
    else if (!FUN_037dfaa4(2))
        r = 0;
    else if (!FUN_037df808(2))
        r = 0;
    else
        r = 1;
    return r;
}

// rom: 0x037e05ec FUN_037e05ec
int FUN_037e05ec(u32 x)
{
    int ok;
    int b;
    int a;
    u32 m1;
    u32 m2;
    int ok1;
    data_037e54e8 &= ~x;
    if (!Init05ecB(x))
        ok = 0;
    else if (!Init05ecC(x))
        ok = 0;
    else if (!Init05ecD(x))
        ok = 0;
    else if (!Init05ecE(x))
        ok = 0;
    else if (!Init05ecF(x))
        ok = 0;
    else if (!FUN_037dfa60(x))
        ok = 0;
    else {
        int g = Init05ecG(x);
        ok = 0;
        if (g)
            ok = 1;
    }
    if (ok) {
        if ((m1 = x & 1) != 0) {
            ok1 = 1;
            if (!FUN_037df0d0(8, 1, 2, data_037dbfac, data_037dbfb4))
                ok1 = 0;
            if (!ok1)
                a = 0;
            else {
                a = 1;
                if (!FUN_037dfae0(1))
                    a = 0;
                else if (!FUN_037df898(1))
                    a = 0;
            }
        } else
            a = 1;
        if ((m2 = x & 2) != 0)
            b = Init05ecI();
        else
            b = 1;
        if (a && m1) {
            data_037e54e8 |= 1;
            data_037e54e4 = 0;
            data_037df0c4 = data_037dc20c;
            data_037df0bc = data_037dc20c;
            data_037df0c0 = data_037dc566;
            data_037e54d8 = 0;
        }
        if (b && m2) {
            data_037e54e8 |= 2;
            data_037e54e0 = 0;
            data_037df0b8 = data_037dc20c;
            data_037df0cc = data_037dc20c;
            data_037df0c8 = data_037dc566;
            data_037e54dc = 0;
        }
        if (a & b) {
            return FUN_037df740(x) && FUN_037dfd54(x);
        }
        return 0;
    } else {
        FUN_037dfd54(x);
        return 0;
    }
}

#pragma always_inline reset
#endif
