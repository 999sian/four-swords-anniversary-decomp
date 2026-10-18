#define EXTERN_C_DECL extern "C"

#include "region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" void _Z12Spawn_reseedv(...);
#define REGW_DATA(addr) (REGW((addr), (addr) - 0x20, (addr) + 0xc0))
#define DATA8(addr) (*(u8*)REGW_DATA(addr))


extern "C" u32 func_020811c0(void);
extern "C" u8* GetEntryField(int a, int b);

extern "C" void func_0200db54(...);
extern "C" void GetGlobalContext(...);

struct EnSlot { u8* ent; u8 pad[0x90]; };
extern "C" EnSlot En_fxTable[];
extern "C" int _Z11Game_IsBusyv(void);

extern "C" u8 g_entTick[];
extern "C" u32 func_0208455c(void);
extern "C" u8 g_021348ec;
extern "C" u8 data_021348e0;
extern "C" u16 data_0212c540;
extern "C" u16 g_0212c584[];
extern "C" u16 g_off_a[];
struct SpawnSlot { u16 x; s16 y; u8 ang; u8 b5; u8 b6; u8 b7; };
struct SpawnCtl {
    u8 state;      // 0x00
    u8 kind;       // 0x01
    u8 pad2[2];
    u8 shape4;     // 0x04
    u8 shape5;     // 0x05
    u8 count;      // 0x06
    u8 delay7;     // 0x07
    u16 timer;     // 0x08
    u8 padA[6];
    u8* target;    // 0x10
    u16* table;    // 0x14
    SpawnSlot slots[8]; // 0x18 (0x02134B60)
};
extern "C" SpawnCtl g_02134b48;
struct ObjLink { struct ObjLink* prev; struct ObjLink* next; u8 type; u8 sub; };
struct ObjHead { ObjLink* prev; ObjLink* next; };
extern "C" ObjHead data_0212c6b0[];
extern "C" ObjHead g_0212c6f0[];
extern "C" int func_020438b4(int pass);
extern "C" u8 g_0212c7c8[];

extern "C" void (*data_020d413c[])(void);
struct SpawnShape { u16 w[8]; };
extern "C" SpawnShape data_020f279c[];


// rom: 0x204370c Tail_fn_02044324

extern "C" void func_0204370c(void)
{
    DATA8(0x21348ec) = 1;
    _Z12Spawn_reseedv();
}

// rom: 0x2043728 Dispatch_12
extern "C" void func_02043728(void)
{
    if (g_entTick[0x12] != 0)
        return;
    data_020d413c[g_02134b48.state]();
}

// rom: 0x2043760 Spawn_pick
extern "C" u32 Rand32(void);
extern "C" void func_02043760(void)
{
    SpawnCtl* p;
    u16 t;
    if (g_021348ec == 0)
        return;
    p = &g_02134b48;
    p->timer--;
    t = p->timer;
    if (t == 0) {
        if (func_020811c0() >= 8 && data_021348e0 <= 4) {
            int ok;
            GetGlobalContext();
            if (_Z11Game_IsBusyv()) {
                p->target = En_fxTable[(Rand32() % g_0212c7c8[0]) & 3].ent;
            } else {
                int r = (Rand32() % g_0212c7c8[0]) & 3;
                if (g_0212c584[r] & 0x1000)
                    r ^= 1;
                g_02134b48.target = En_fxTable[r].ent;
            }
            ok = 1;
            if (func_020438b4(1) == 0)
                ok = func_020438b4(0);
            if (ok) {
                g_02134b48.state++;
                return;
            }
            _Z12Spawn_reseedv();
            return;
        }
        _Z12Spawn_reseedv();
    } else if (t == 1) {
        data_021348e0 = 0;
        data_0212c540 |= 4;
    }
}

// rom: 0x20438b4 Spawn_try
asm void Spawn_try(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r2, =REGW_DATA(0x2134b48)
    mov r1, #4
    ldr r5, [r2, #0x10]
    mov r7, r0
    bl GetEntryField
    movs r4, r0
    moveq r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L2043904
    ldrb r1, [r5, #0xa]
    ldr r0, =REGW_DATA(0x212c584)
    mov r1, r1, lsl #1
    ldrh r0, [r0, r1]
    tst r0, #0x1000
    movne r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2043904:
    ldrb r6, [r4]
    cmp r6, #0xff
    beq _L20439d8
    ldr r0, =REGW_DATA(0x213492c)
    ldr ip, =g_0212c7c8
    add r1, r0, r7, lsl #2
    mov r2, r7, lsl #2
    ldrb r7, [ip, #6]
    ldrh r0, [r0, r2]
    ldrh r1, [r1, #2]
    ldrsh r2, [r5, #0x32]
    ldrsh r3, [r5, #0x36]
    ldrb r5, [ip, #1]
    ldrb ip, [ip, #3]
    sub lr, r7, #1
_L2043940:
    ldrb r7, [r4, #1]
    add r6, r0, r6, lsl #4
    mov r6, r6, lsl #0x10
    add r7, r1, r7, lsl #4
    mov r6, r6, lsr #0x10
    mov r7, r7, lsl #0x10
    mov r6, r6, lsl #0x10
    mov r7, r7, lsr #0x10
    sub r6, r2, r6, asr #16
    mov r7, r7, lsl #0x10
    mov r6, r6, lsl #0x10
    sub r7, r3, r7, asr #16
    mov r7, r7, lsl #0x10
    ldrb r8, [r4, #2]
    mov r10, r6, lsr #0x10
    ldrb sb, [r4, #3]
    mov r6, r8, lsl #0x14
    cmp r10, r6, lsr #16
    mov r7, r7, lsr #0x10
    mov r6, sb, lsl #0x14
    cmplo r7, r6, lsr #16
    bhs _L20439cc
    mov r6, ip
    cmp r5, #2
    movne r6, lr
    add r6, r4, r6
    ldrb r6, [r6, #4]
    cmp r6, #0
    beq _L20439cc
    ldr r1, =data_020f279c
    ldr r0, =REGW_DATA(0x2134b48)
    add r1, r1, r6, lsl #4
    str r1, [r0, #0x14]
    mov r0, #1
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L20439cc:
    ldrb r6, [r4, #8]!
    cmp r6, #0xff
    bne _L2043940
_L20439d8:
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x20439f4 Spawn_shape
extern "C" void func_020439f4(void)
{
    u8 i = (func_0208455c() & 3) * 2;
    g_02134b48.shape4 = g_02134b48.table[i];
    g_02134b48.shape5 = g_02134b48.table[i + 1];
    g_02134b48.count = (g_02134b48.table[i + 1] & 0x700) >> 8;
    g_02134b48.kind = (g_02134b48.table[i + 1] & 0xf000) >> 12;
    g_02134b48.delay7 = (func_0208455c() & 1) + 3;
    {
        ObjHead* h;
        int n = 0;
        for (h = data_0212c6b0; h < g_0212c6f0; h++) {
            ObjLink* o;
            for (o = h->next; o != (ObjLink*)h; o = o->next) {
                if (o->type == 3 && o->sub == g_02134b48.shape4) {
                    if (n++ > 8) {
                        _Z12Spawn_reseedv();
                        return;
                    }
                }
            }
        }
    }
    {
        SpawnCtl* p = &g_02134b48;
        u8* t = p->target;
        u8 k;
        u8 a = func_0208455c() & 0x1c;
        for (k = 0; k < g_02134b48.count; k++) {
            SpawnSlot* e = &g_02134b48.slots[k];
            e->x = *(u16*)(t + 0x32);
            e->y = *(s16*)(t + 0x36);
            e->ang = a;
            e->b5 = 0;
            e->b6 = 0;
            a = (a + 4) & 0x1c;
        }
    }
    g_02134b48.state++;
    g_02134b48.timer = g_02134b48.delay7;
}
