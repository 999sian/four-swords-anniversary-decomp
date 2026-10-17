/* ARM7 native C, slice A7_21 (derived from ROM disassembly). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define WL_WORK (*(u8**)0x0380fff4)

#if ARM7_FUNCTION == 1
extern void FUN_02f97a24(u16 time, void (*callback)(void));
extern void FUN_037c2770(void);
extern void FUN_037c072c(int prio, int id);
// rom: 0x037c2230 FUN_037c2230
void FUN_037c2230(int enable)
{
    u8* sub = WL_WORK + 0x2c + 0x400;
    *(vu16*)0x04808010 = 0x1000;
    if (*(u16*)(sub + 0x3c) == 0)
        return;
    if ((*(u16*)(WL_WORK + 0x694) & 0x10) && enable) {
        u16 b = *(vu16*)0x048080b6;
        u16 a = *(vu16*)0x04808214;
        if ((a == 3 || a == 5) && b == 0) {
            int n = 0;
            u8* info = *(u8**)(sub + 0x44);
            u16 v = *(u16*)(info + 2);
            while (v) {
                n += v & 1;
                v >>= 1;
            }
            FUN_02f97a24(n * (*(u16*)(info + 36) + 10) + 192 + (*(u16*)(info + 10) << 2), FUN_037c2770);
            (*(u16*)(WL_WORK + 0x400))++;
            return;
        }
    }
    FUN_037c072c(0, 16);
}
#endif

#if ARM7_FUNCTION == 2
extern void FUN_02f97f2c(int flags);
// rom: 0x037c2324 FUN_037c2324
void FUN_037c2324(void)
{
    u8* work = WL_WORK;
    u8* sub;
    u16 a;
    u16 b;

    *(vu16*)0x04808010 = 0x80;
    sub = work + 0x2c + 0x400;
    if (*(u16*)(WL_WORK + 0x694) & 0x20) {
        a = *(vu16*)0x04808214 & 0xff;
        b = *(vu16*)0x04808268;
        if (a >= 3 && a <= 5 && b >= ((*(u32*)(sub + 0x58) >> 1) & 0xfff)
            && b <= ((*(u32*)(sub + 0x30) >> 1) & 0xfff)) {
            *(vu16*)0x04808244 |= 0x80;
            *(vu16*)0x04808244 &= 0xff7f;
        }
    }
    if (*(vu16*)0x04808000 != 0x1440 && (*(vu16*)0x0480819c & 0x42) == 0x42) {
        u16 v = *(vu16*)0x048082b8;
        if (v != 0) {
            u32 i = 0;
            while (v == *(vu16*)0x048082b8) {
                if (i++ > 1000) {
                    FUN_02f97f2c(64);
                    break;
                }
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 3
typedef struct {
    u8 unk0[0x64];
    u16 settings;
    u8 unk66[0xa];
    u16 count;
    u16 crc;
    u8 extVersion;
    u8 extLanguage;
    u16 extLanguages;
    u8 unk78[0x86];
    u16 extCrc;
} UserInfoBlock;
extern int FUN_037c047c(void);
extern int FUN_037c04b8(void);
extern u16 FUN_037c0644(u32 start, const void* data, u32 size);
// rom: 0x037c04e0 FUN_037c04e0
int FUN_037c04e0(UserInfoBlock* blocks)
{
    int bit = 1;
    u16 i;
    int valid = 0;

    if (FUN_037c047c()) {
        int mask = FUN_037c04b8();
        for (i = 0; i < 2; i++) {
            UserInfoBlock* block = &blocks[i];
            u16 c = FUN_037c0644(0xffff, block, 0x70);
            if (c == blocks[i].crc && blocks[i].count < 0x80) {
                c = FUN_037c0644(0xffff, &block->extVersion, 0x8a);
                if (c == blocks[i].extCrc) {
                    if ((bit << blocks[i].extLanguage) & blocks[i].extLanguages) {
                        if (mask & blocks[i].extLanguages)
                            block->settings = (block->settings & ~7) | (blocks[i].extLanguage & 7);
                        valid |= bit << i;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            u16 c = FUN_037c0644(0xffff, &blocks[i], 0x70);
            if (c == blocks[i].crc && blocks[i].count < 0x80)
                valid |= bit << i;
        }
    }
    switch (valid) {
    case 1:
    case 2:
        return valid;
    case 3:
        return ((blocks[0].count + 1) & 0x7f) == blocks[1].count ? 2 : 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 4
extern u16* FUN_037c27d8(u16* addr);
// rom: 0x037c2434 FUN_037c2434
void FUN_037c2434(void)
{
    u32 i;
    u8* ring;
    u8* sub;
    u16 rx;
    u8* work = WL_WORK;
    u16* p;
    u16 d;
    int start;

    *(vu16*)0x04808010 = 0x40;
    ring = work + 0x344;
    sub = work + 0x2c + 0x400;
    if (!(*(u16*)(WL_WORK + 0x694) & 0x20))
        return;
    if (*(u16*)(sub + 0xa4) != 0xffff || (*(vu16*)0x0480819c & 3) != 3)
        return;
    if (*(vu16*)0x04808268 < (int)(((u32)*(vu16*)0x04808050 >> 1) & 0xfff))
        return;
    rx = *(vu16*)0x04808054;
    p = FUN_037c27d8((u16*)(0x04804000 + rx * 2) + 4);
    p = FUN_037c27d8(p + 2);
    if ((*p & 0xe7ff) != 0x228)
        return;
    p = FUN_037c27d8(p + 1);
    start = *(vu16*)0x048080f8 - 0x10000;
    for (;;) {
        d = *(vu16*)0x04808268 - rx;
        if (d & 0x8000)
            d += *(u16*)(ring + 0x9a) >> 1;
        if (d > 14)
            break;
        if ((u16)(*(vu16*)0x048080f8 - start) > 64)
            goto end;
    }
    p += 4;
    for (i = 0; i < 3; i++) {
        p = FUN_037c27d8(p);
        if (*p++ != ((u16*)(ring + 0x64))[i])
            return;
    }
    p = FUN_037c27d8(p + 5);
    for (;;) {
        d = *(vu16*)0x04808268 - rx;
        if (d & 0x8000)
            d += *(u16*)(ring + 0x9a) >> 1;
        if (d > 20)
            break;
        if ((u16)(*(vu16*)0x048080f8 - start) > 112)
            goto end;
    }
    if (*p & (1 << *(vu16*)0x04808028))
        return;
    *(u16*)(sub + 0xa4) = *(vu16*)0x04808098;
    *(vu16*)0x048080b4 = 0x40;
    (*(u16*)(ring + 0xbe))++;
    while ((*(vu16*)0x0480819c & 3) == 3) {
    }
    *(vu16*)0x04808244 |= 0x40;
    *(vu16*)0x04808244 &= 0xffbf;
    *(vu16*)0x04808228 = 8;
    *(vu16*)0x04808228 = 0;
    sub = WL_WORK + 0x2c + 0x400;
    if (*(u16*)(sub + 0xa4) != 0xffff) {
        u16 saved = *(vu16*)0x04808094;
        *(vu16*)0x04808094 = *(u16*)(sub + 0xa4);
        *(vu16*)0x04808030 |= 0x80;
        *(vu16*)0x04808094 = saved;
        *(u16*)(sub + 0xa4) = 0xffff;
    }
end:
    ;
}
#endif


#if ARM7_FUNCTION == 6
typedef unsigned long long u64;
#define R16(a) (*(vu16*)(a))
typedef union { u16 h[4]; u64 v; } Tsf;
extern void FUN_037c12a0(void);
extern void FUN_02f97c28(int seed, int v);
extern void FUN_02f99388(void);
extern void FUN_02fa1a48(void);
extern void FUN_037c2f70(void);
extern void FUN_037c323c(void);
extern void FUN_037c133c(u16 mask);
extern void FUN_02f9df7c(void);
extern void FUN_02f96d94(void);
extern void FUN_02f96bcc(int x);
extern void FUN_037c3350(void);
typedef struct {
    u8 unk0[0x1e];
    u16 unk1e_0 : 2;
    u16 enable : 1;
    u16 unk1e_3 : 13;
} WlCfg;
// rom: 0x037c0f5c FUN_037c0f5c
void FUN_037c0f5c(void)
{
    u8* work = WL_WORK;
    u8* ring = work + 0x344;
    WlCfg* cfg = (WlCfg*)(work + 0x31c);
    u64 tsf;
    u16* t;
    u32 interval;

    FUN_037c12a0();
    FUN_02f97c28(R16(0x04808044) + (R16(0x04808044) << 8), R16(0x04808044));
    *(u16*)(ring + 0x7c) = 1;
    if (cfg->enable == 1)
        *(u16*)(ring + 0x7c) |= 0x20;
    if (*(u16*)((u8*)cfg + 0x18) != 0)
        *(u16*)(ring + 0x7c) |= 0x10;
    *(u16*)(ring + 0x12) = 0;
    R16(0x04808032) = 0x8000;
    R16(0x04808134) = 0xffff;
    R16(0x0480802a) = 0;
    R16(0x04808028) = 0;
    R16(0x04808038) = 15;
    FUN_02f99388();
    FUN_02fa1a48();
    FUN_037c2f70();
    FUN_037c323c();
    R16(0x04808030) = 0x8000;
    R16(0x04808010) = 0xffff;
    R16(0x048081ae) = 0x1fff;
    if (*(u16*)(WL_WORK + 0x694) & 8)
        R16(0x048081aa) = 0x400;
    else
        R16(0x048081aa) = 0;
    R16(0x04808008) = 0;
    R16(0x0480800a) = 0;
    switch (*(u16*)(ring + 0xc)) {
    case 0:
        R16(0x04808012) = 0x3f;
        R16(0x048080d0) = 0xffff;
        R16(0x048080e0) = 8;
        R16(0x04808008) = 0;
        R16(0x0480800a) = 0;
        R16(0x048080e8) = 0;
        R16(0x04808004) = 1;
        break;
    case 1:
        R16(0x04808012) = 0x703f;
        R16(0x048081ae) = 0x1fff;
        R16(0x048080d0) = 0x301;
        R16(0x048080e0) = 13;
        R16(0x04808008) = 0xe000;
        R16(0x04808004) = 1;
        t = (u16*)&tsf;
        t[0] = R16(0x048080f8);
        t[1] = R16(0x048080fa);
        t[2] = R16(0x048080fc);
        t[3] = R16(0x048080fe);
        interval = *(u16*)(ring + 0x6e) << 10;
        tsf = tsf / interval + 1;
        tsf *= interval;
        R16(0x048080f6) = t[3];
        R16(0x048080f4) = t[2];
        R16(0x048080f2) = t[1];
        R16(0x048080f0) = t[0] | 1;
        R16(0x048080e8) = 1;
        R16(0x048080ea) = 1;
        FUN_037c133c(0x40);
        FUN_02f9df7c();
        R16(0x048080ae) = 2;
        break;
    case 2:
        R16(0x04808012) = 0xe0bf;
        if (*(u16*)(WL_WORK + 0x694) & 0x20) {
            R16(0x04808012) |= 0x40;
            R16(0x048081aa) |= 0x68;
        }
        if (*(u16*)(ring + 0x64) & 1)
            R16(0x048080d0) = 0x581;
        else
            R16(0x048080d0) = 0x181;
        R16(0x048080e0) = 11;
        R16(0x04808004) = 1;
        R16(0x048080e8) = 1;
        R16(0x048080ea) = 1;
        FUN_037c133c(0x20);
        break;
    case 3:
        R16(0x04808010) = 0xffff;
        R16(0x04808012) = 0xc03f;
        if (*(u16*)(ring + 0x64) & 1)
            R16(0x048080d0) = 0x401;
        else
            R16(0x048080d0) = 1;
        R16(0x048080e0) = 11;
        R16(0x04808004) = 1;
        R16(0x048080e8) = 1;
        R16(0x048080ea) = 1;
        R16(0x04808048) = 0;
        FUN_037c133c(0x20);
        break;
    case 4:
        R16(0x04808012) = 0;
        R16(0x048081ae) = 0;
        R16(0x04808004) = 1;
        FUN_037c133c(0x20);
        break;
    }
    R16(0x04808048) = 0;
    FUN_02f96d94();
    R16(0x048080ae) = 2;
    if (*(u16*)(ring + 0xe) == 1)
        FUN_02f96bcc(2);
    FUN_037c3350();
}
#endif

