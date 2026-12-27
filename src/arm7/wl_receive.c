typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;

typedef struct WlNode { struct WlNode* prev; struct WlNode* next; u16 owner; u16 magic; } WlNode;
typedef struct { WlNode* head; WlNode* tail; u16 count; u16 id; } WlList;
typedef struct { u16 low : 10; u16 moreFragments : 1; u16 high : 5; } FrameControl;
typedef struct { u16 fragment : 4; u16 sequence : 12; } SequenceControl;

#define WL_WORK (*(u8**)0x0380fff4)
#define RX_READ_CURSOR (*(vu16*)0x0480805a)
#define HALF(p, off) (*(u16*)((p) + (off)))
#define WORD(p, off) (*(u32*)((p) + (off)))

extern void FUN_02f970a4(void);
extern void FUN_02f97f2c(int flags);
extern void FUN_037c072c(int priority, int task);
extern int FUN_037c0a98(WlList* list, WlNode* node);
extern int FUN_037c0b18(WlList* from, WlList* to, WlNode* node);
extern u32 FUN_037c27d8(u32 addr);
extern void* FUN_037c2f00(const void* data, u32 size);
extern int arm7_arm_02f9f230(void* packet);
extern int arm7_arm_02f9f56c(void* packet);
extern void arm7_arm_02f9f3c0(void* packet);
extern void arm7_arm_02f9f640(void* packet);

#if ARM7_FUNCTION == 1
typedef struct { u16 low : 7; u16 flag : 1; u16 high : 8; } WlStatus;
#define W_REG(addr) (*(vu16*)(addr))
#define RX_WRITE_CURSOR W_REG(0x04808054)

extern u32 FUN_037c2800(void);
extern void OS_CancelAlarm(void* alarm);
extern void OS_SetAlarm(void* alarm, u64 tick, void (*handler)(void*), void* arg);

// rom: 0x037c1d58 FUN_037c1d58
void FUN_037c1d58(void)
{
    u32 flags;
    u8* work = WL_WORK;
    u32 off;
    u32 check;
    u32 next;
    u8* ring;
    u8* rx;
    u32 addr;

    flags = HALF(work, 0x694);
    ring = work + 0x344;
    rx = work + 0x4dc;
    W_REG(0x04808010) = 1;
    if (!HALF(ring, 12))
        RX_READ_CURSOR = RX_WRITE_CURSOR;
    check = flags & 1;
    for (;;) {
        u32 cur = HALF(rx, 4);
        u32 end = RX_WRITE_CURSOR;
        u32 lo, hi, lo2, hi2, stamp;
        u32 time, length, delay;
        u32 nextAddr;
        u16 rate;
        u32 len;

        if (cur == end)
            break;
        /* Use the second clock sample if the low half wrapped. */
        lo = W_REG(0x048080f8);
        hi = W_REG(0x048080fa);
        lo2 = W_REG(0x048080f8);
        hi2 = W_REG(0x048080fa);
        stamp = lo > lo2 ? (lo2 >> 4) | (hi2 << 12) : (lo >> 4) | (hi << 12);
        if (cur >= 0x8c6 && cur <= 0x8ef)
            FUN_02f970a4();

        off = cur * 2;
        addr = 0x04804000 + off;
        next = FUN_037c27d8(addr + 2);
        time = FUN_037c27d8(next + 2);
        length = FUN_037c27d8(time + 4);
        delay = FUN_037c27d8(addr + 14);
        *(u16*)addr |= (u16)((*(u16*)next << 1) & 0x400);
        *(u16*)time = stamp;
        len = *(u16*)length;

        /* Cursors count halfwords; each frame starts on a word boundary. */
        cur = (((cur << 1) + len + 15) >> 2) << 1;
        if (cur >= 0xfb0)
            cur -= (u32)HALF(ring, 0x9a) >> 1;
        if (len > 0x92c) {
            cur = end;
            *(u16*)addr = 0xffff;
            HALF(ring, 0xb4)++;
        } else if (check && cur != end) {
            u16 state = *(u16*)(0x04804000 + cur * 2);
            nextAddr = 0x04804000 + cur * 2;
            if (nextAddr < 0x04805f5a)
                rate = *(u16*)(nextAddr + 6) & 0xff;
            else
                rate = *(u16*)(nextAddr - HALF(ring, 0x9a) + 6);
            if ((state & 0x7c00) || (rate != 10 && rate != 20) || len > 0xfff) {
                HALF(ring, 0xb4)++;
                *(u16*)addr = 0xffff;
                HALF(rx, 4) = (u16)end;
                *(u16*)next = (u16)end;
                break;
            }
        }

        if ((*(u16*)addr & 15) == 12) {
            u32 control = *(u16*)FUN_037c27d8(addr + 12);
            u32 seq = *(u16*)FUN_037c27d8(addr + 34);
            if (HALF(rx, 0) == seq && (control & 0x800)) {
                WORD(WL_WORK, 0x580)++;
                *(u16*)addr = 0xffff;
            } else if (!((WlStatus*)(WL_WORK + 0x33a))->flag && HALF(WL_WORK, 0x34c) == 0x40) {
                if (W_REG(0x04808028) && ((W_REG(0x04808098) & 0x8000) || !(W_REG(0x04808094) & 0x8000))) {
                    OS_CancelAlarm(WL_WORK + 0x664);
                    OS_SetAlarm(WL_WORK + 0x664, (((u64)*(u16*)delay * 0x82ea) >> 6) / 1000,
                                (void (*)(void*))0x02f96fb8, 0);
                } else {
                    W_REG(0x04805f7e) = 0xffff;
                    W_REG(0x0480824c) = 0xffff;
                    W_REG(0x0480824e) = 0xffff;
                    seq = 0xffff;
                    *(u16*)addr = 0xffff;
                }
            }
            HALF(rx, 0) = seq;
            if ((u16)FUN_037c2800() & 1)
                WORD(WL_WORK, 0x5ac)++;
        } else if ((*(u16*)addr & 15) == 13) {
            if (!((WlStatus*)(WL_WORK + 0x33a))->flag && HALF(WL_WORK, 0x34c) == 0x40 &&
                (!W_REG(0x04808028) || !(W_REG(0x04808098) & 0x8000)))
                *(u16*)addr = 0xffff;
        }
        HALF(rx, 4) = (u16)cur;
        *(u16*)next = (u16)cur;
    }
    if (check) {
        u16 end = RX_WRITE_CURSOR;
        u16 status = FUN_037c2800();
        if (status && end == RX_WRITE_CURSOR) {
            if (status & 2)
                FUN_02f97f2c(0x80);
            else if (status & 1)
                FUN_02f97f2c(0x100);
        }
    }
    if (RX_READ_CURSOR != RX_WRITE_CURSOR)
        FUN_037c072c(0, 15);
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c2a70 FUN_037c2a70
void FUN_037c2a70(void)
{
    WlList* queues = (WlList*)(WL_WORK + 0x188);
    u8* rx = WL_WORK + 0x4dc;
    for (;;) {
        u32 cur;
        u16 next;
        int release;
        u32 addr;

        cur = RX_READ_CURSOR;
        if (cur == HALF(rx, 4))
            break;
        if (cur >= 0x8c6)
            FUN_02f970a4();
        addr = 0x04804000 + cur * 2;
        next = *(u16*)FUN_037c27d8(addr + 2);
        if (*(u16*)addr == 0xffff) {
            RX_READ_CURSOR = next;
            continue;
        }

        u8* packet = FUN_037c2f00((void*)addr, *(u16*)FUN_037c27d8(addr + 8));
        RX_READ_CURSOR = next;
        if (!packet) {
            if ((*(u16*)addr & 15) == 12)
                FUN_02f97f2c(16);
            else
                FUN_02f97f2c(8);
            continue;
        }
        if ((HALF(WL_WORK, 0x694) & 8) && (HALF(packet, 0x14) & 0x4000))
            HALF(rx, 2) = 0;

        /* The list node precedes the packet by 16 bytes. Queued packets transfer ownership. */
        release = 1;
        if (HALF(packet, 8) & 0x200) {
            if (((FrameControl*)(packet + 0x14))->moreFragments == 1 ||
                ((SequenceControl*)(packet + 0x2a))->fragment) {
                release = 0;
                FUN_037c0b18(queues, queues + 8, (WlNode*)(packet - 16));
                FUN_037c072c(2, 9);
            }
        } else {
            switch (HALF(packet, 8) & 15) {
            case 8:
                if ((HALF(packet, 0x14) & 15) == 8) {
                    release = 0;
                    FUN_037c0b18(queues, queues + 5, (WlNode*)(packet - 16));
                    FUN_037c072c(2, 6);
                }
                break;
            case 1:
                if (HALF(packet, 0x14) == 0x80)
                    arm7_arm_02f9f640(packet);
                break;
            case 0:
                if (!(HALF(packet, 0x14) & 15)) {
                    release = 0;
                    FUN_037c0b18(queues, queues + 7, (WlNode*)(packet - 16));
                    FUN_037c072c(1, 7);
                }
                break;
            case 5:
                if ((HALF(packet, 0x14) & 0xe7ff) == 0xa4) {
                    release = 0;
                    FUN_037c0b18(queues, queues + 7, (WlNode*)(packet - 16));
                    FUN_037c072c(1, 7);
                }
                break;
            case 14:
            case 15:
                if ((HALF(packet, 0x14) & 0xe7bf) == 0x118)
                    arm7_arm_02f9f3c0(packet);
                break;
            case 12:
                if ((HALF(packet, 0x14) & 0xe7ff) == 0x228) {
                    if (HALF(WL_WORK, 0x354) == 0)
                        *(vu16*)0x0480803c = 1;
                    WORD(WL_WORK, 0x5b0)++;
                    release = arm7_arm_02f9f230(packet);
                }
                break;
            case 13:
                if ((HALF(packet, 0x14) & 0xe7ff) == 0x218) {
                    WORD(WL_WORK, 0x5b4)++;
                    release = arm7_arm_02f9f56c(packet);
                }
                break;
            }
        }
        if (release)
            FUN_037c0a98(queues, (WlNode*)(packet - 16));
        if (HALF(WL_WORK, 0x694) & 1) {
            u32 i;
            for (i = 0; i < 7; i++) {
                if (addr >= 0x04805f60)
                    addr -= HALF(WL_WORK, 0x3de);
                *(u16*)addr = 0xffff;
                addr += 2;
            }
        }
    }
}
#endif
