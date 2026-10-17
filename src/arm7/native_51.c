/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

typedef struct {
    vu8 a, b, c, d;
} SyncBytes;

extern void FUN_037c4638(int count);
extern void FUN_037c4564(int mode, SyncBytes* p);
extern u32 data_037fc58c;

#if ARM7_FUNCTION == 1
// rom: 0x037c4564 FUN_037c4564
void FUN_037c4564(int mode, SyncBytes* p)
{
    if (mode == 0) {
        int i = 0;
        p->c = 0;
        do {
            p->a = (i & 15) | 0x80;
            while (p->a != p->b && p->c == 0)
                FUN_037c4638(0x400);
            i++;
        } while (p->c == 0);
        p->d = 1;
    } else {
        int n = 0;
        p->b = 0;
        while (n < 0x300) {
            if (p->b != p->a) {
                p->b = p->a;
                n += p->b;
            } else {
                FUN_037c4638(0x400);
            }
        }
        p->d = 0;
        p->c = 1;
        while (p->d == 0)
            FUN_037c4638(0x400);
    }
}
#endif
