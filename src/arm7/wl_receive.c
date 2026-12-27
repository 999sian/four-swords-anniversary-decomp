typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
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
