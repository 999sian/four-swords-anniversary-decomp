// Group G5 -- 0x0206BA80-0x0206CC9C, the "cog / 8-peg" minigame half of the screen
// state-machine block.  Same idioms as r06dc1c.cpp: bump the state byte, reprogram the
// +0x1C control word, reset the +0x17/+0x18 timers, hand over to the animation library
// (0x02085xxx) and the +0x0C "goto animation" helper (0x020859xx, thumb).
#define EXTERN_C_DECL extern "C"

#include "s10.h"
#include "../region.h"

extern "C" void Ent_Free(...);
extern "C" void a5_sound(...);
extern "C" void Win_Apply(...);

extern "C" void* Func_0204bcc8(void);

extern "C" void Ent_RecalcBox(...);

extern "C" u8 data_020daa83[];
extern "C" void data_020daa0f(...);
extern "C" void WmManager_instance(...);

extern "C" u8 data_020daaac[];
extern "C" void Func_020852f8(...);
extern "C" void L_02085fac(...);
extern "C" void En_fxTable(...);
extern "C" s32 Func_02056f30(u16 a);

extern "C" u8 data_020daa94[];
extern "C" void data_020d7e58(...);
extern "C" u8 data_02115dc4[];
extern "C" void g_entSlots(...);
extern "C" u8 data_020dab6c[];

extern "C" u8 data_020daa0c[];
extern "C" void Ent_PlaySfx(...);
extern "C" u8 data_020dab34[];
extern "C" u32 Ent_InheritDir(void* a, void* b);
extern "C" u32 Pad_BitMask(u8 a);

extern "C" void Obj_SetTile(...);
extern "C" char D_02115db0[];
extern "C" char D_02115dcc[];
extern "C" char D_02115e1c[];
extern "C" char D_020dac94[];
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void g_mode500(...);
extern "C" void Obj_Commit(...);

extern "C" {

// ---------------------------------------------------------------- extra globals
extern ActFn s10g5_020daa9c[];   // 0x020DAA9C  dispatch table, indexed by f15-5
extern ActFn s10g5_020daab4[];  // 0x020DAAB4  mode-0 dispatch table, indexed by f14
extern ActFn s10g5_020daa8c[];  // 0x020DAA8C  mode-1 dispatch table, indexed by f14
extern u16 s10g5_021349a0[];   // 0x021349A0  per-peg halfword log
extern u8  s10g5_0212ced8[];   // 0x0212CED8  per-peg actor pointers, stride 0x94
extern u8  s10g5_0212ced2[];   // 0x0212CED2  per-peg u16 seed, byte stride 0x94
extern u8  s10g5_020daaa4[];    // 0x020DAAA4  s8 step table
extern u8  s10g5_020daa94[];    // 0x020DAA94  s8 pair table
extern u8  s10g5_020daa0c[];    // 0x020DAA0C  u8 lut indexed by f17
extern u8  s10g5_020daa83[];    // 0x020DAA83  collision block (odd -> thumb)
extern u8  s10g5_020daaac[];    // 0x020DAAAC  collision block (odd -> thumb)
extern u32 s10g5_02115dc4[1];     // 0x02115DC4  collision block
extern u8  s10g5_020dab34[12]; // 0x020DAB34  12-byte s16-pair table
extern u8  s10g5_020daa0f[];    // 0x020DAA0F  u8 lut indexed by f0a
extern s16 s10g5_020d7e58[];    // 0x020D7E58  s16 lut indexed by 8*k
extern u8  s10g5_0212cebb[];    // 0x0212CEBB  per-peg flags, stride 0x94
extern u32 s10g5_020cf9b8[];    // 0x020CF9B8  per-player u32 team masks
extern u8  g_0212c504[];        // 0x0212C504
extern u32 data_02134900[];     // 0x02134900
extern u8  g_0212c500[];        // 0x0212C500
extern u16 s10g5_020dab6c[];    // 0x020DAB6C  u16 lut indexed by f70
extern u16 s10g5_0212c648[];    // 0x0212C648  camera box halfwords

// ---------------------------------------------------------------- extra callees
void  func_02076a20(void* p, int a, int b);            // 0x02076A20
void  func_020768d8(void* p);                           // 0x020768D8


typedef struct { u8 b[12]; } S10G5_12;

typedef void (*NoArgFn)(void);
typedef struct { u8 lo : 2; u8 rest : 6; } S10G5Lo2;

void  func_0206bae4(void* p);                           // 0x0206BAE4
void  func_0206c18c(void* p);                           // 0x0206C18C
void  func_0206c328(void* p);                           // 0x0206C328
void  func_0206c1c8(void* p);                           // 0x0206C1C8
int   func_0206cea0(void* p);                           // 0x0206CEA0
void  func_0206cc9c(void* p);                           // 0x0206CC9C

void  func_02050840(void* p);                           // 0x02050840
void  func_0204fd40(void* p);                           // 0x0204FD40
void  func_0205063c(void* a, void* b);                  // 0x0205063C
void* func_0204bcc8(void);                              // 0x0204BCC8
void* func_0204bd00(void);                              // 0x0204BD00
void  func_0204c178(int a, void* b);                    // 0x0204C178
void  func_0205031c(void* a, void* b);                  // 0x0205031C
void  func_02085934(void* p, int a);                    // 0x02085934  thumb
int   func_02083d30(int a, int b, int c);               // 0x02083D30  thumb
void  func_020852f8(void* a, u32 b, u8 c);              // 0x020852F8
u32   func_02086078(void* a, void* b);                  // 0x02086078
void  func_02049f0c(u16 a);                             // 0x02049F0C
void  func_02029b38(int a);                             // 0x02029B38
void  func_020859a0(void* p, int a, int b);             // 0x020859A0  thumb
s32   func_02056f30(u16 a);                             // 0x02056F30
void  func_0206cef8(void* p);                           // 0x0206CEF8
void  L_02089524(void* p);                              // 0x02089524  thumb
void  L_0208ae78(void* p);                              // 0x0208AE78  thumb
extern u16 g_0212c5bc;                                  // 0x0212C5BC
extern s16 g_0212c574[3];                               // 0x0212C574

typedef void (*VoidFn)(void*);
typedef u32 (*U32Fn1)(void*);


// rom: 0x0206ba80 func_0206ba80
void func_0206ba80(void* p)
{
    F(u32, F(void*, p, 0x54), 0x58) = 0;
    func_02085fac(F(int, p, 0x54));
    func_020859e0(p, 0);
    F(u8, p, 0x15)++;
}

// rom: 0x0206bab8 func_0206bab8
void func_0206bab8(void* p)
{
}

// rom: 0x0206babc func_0206babc
void func_0206babc(void* p)
{
    if (F(s16, p, 0x3a) == 0)
        func_0206bae4(p);
    F(u8, F(u32, p, 0x54), 0x17) = 2;
}

// rom: 0x0206bae4 func_0206bae4
void func_0206bae4(void* p)
{
    if (((int (*)(void*))func_02085c28)(p) == 0)
        func_02076a20(p, 0xd, 0);
    F(u32, p, 0x1c) &= ~3u;
    F(u8, p, 0x14) = 3;
    F(u8, p, 0x17) = 0x1e;
}

// rom: 0x0206bb28 func_0206bb28
void func_0206bb28(void* p)
{
    func_0206bae4(p);
}

// rom: 0x0206bb34 func_0206bb34
void func_0206bb34(void* p)
{
    void* o;
    u32 v;
    func_0205031c(F(void*, p, 0x54), p);
    v = 1;
    func_020859e0(p, v);
    if ((F(u16, g_0212c594, 0) & 1) == 0)
        v = 0;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | (v & 3u);
    if (F(u8, p, 0x17)-- != 0)
        return;
    F(void*, F(void*, p, 0x54), 0x58) = p;
    o = F(void*, p, 0x54);
    g_02134954[F(u8, o, 0x52)] |= F(u32, o, 0x7c);
    func_02085fd0(o);
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u8, p, 0x14) = 1;
    F(u8, p, 0x15) = 0;
    F(u8, p, 0x17) = 0xf;
    func_02085f80(0x22d);
}

// rom: 0x0206bbf4 func_0206bbf4
void func_0206bbf4(void* p)
{
    void* o = Alloc_Class(0x39, 0, 0);
    u16 t;
    if (o == 0)
        return;
    t = F(u16, s10g5_0212ced2 + F(u8, p, 0x0a) * 0x94, 0) >> 1;
    F(u16, o, 0x32) = (u16)(((t & 0x3f) << 4) | 8);
    F(u16, o, 0x36) = (u16)(((t & 0xfc0) >> 2) | 8);
    F(u16, o, 0x50) = F(u16, p, 0x50);
}

// rom: 0x0206bc60 func_0206bc60
int func_0206bc60(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115db0);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206bc7c func_0206bc7c
void func_0206bc7c(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000;
    F(u8, p, 0x14)++;
    F(u8, p, 0x17) = 7;
    func_020859e0(p, 0);
}

// rom: 0x0206bcb8 func_0206bcb8
void func_0206bcb8(void* p)
{
    func_02085980(p);
    if (--F(u8, p, 0x17) == 0)
        func_0204be88(p);
}

// rom: 0x0206bce4 func_0206bce4
void func_0206bce4(void* p)
{
    switch (F(u16, p, 0x7e)) {
    case 0:
        s10g5_020daab4[F(u8, p, 0x14)](p);
        func_02085d78(p);
        s10g5_021349a0[F(u8, p, 0x74)] = F(u16, p, 0x7c);
        break;
    case 1:
        s10g5_020daa8c[F(u8, p, 0x14)](p);
        break;
    case 2:
        if (F(u8, p, 0x14) == 0)
            func_0206c18c(p);
        break;
    }
}

// rom: 0x0206bd70 func_0206bd70
asm void func_0206bd70(void* p)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r8, r0
    bl Func_0204bcc8
    movs r7, r0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    bl func_0204bd00
    movs r6, r0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    mov r5, #6
    strb r5, [r7, #8]
    strb r5, [r6, #8]
    mov r0, #0x40
    strb r0, [r7, #9]
    strb r0, [r6, #9]
    ldrb r0, [r8, #0xa]
    mov r4, #1
    mov r2, #2
    strb r0, [r7, #0xa]
    ldrb r3, [r8, #0xa]
    mov r0, r8
    mov r1, r6
    strb r3, [r6, #0xa]
    str r8, [r7, #0x54]
    str r8, [r6, #0x54]
    strh r4, [r7, #0x7e]
    strh r2, [r6, #0x7e]
    bl Ent_RecalcBox
    ldrh r2, [r8, #0x50]
    mov r0, r5
    mov r1, r7
    orr r2, r2, #3
    strh r2, [r6, #0x50]
    bl func_0204c178
    mov r0, r5
    mov r1, r6
    bl func_0204c178
    ldrb r0, [r8, #0xa]
    ldr r1, [r8, #0x1c]
    strb r4, [r8, #0x14]
    tst r0, #1
    ldrne r0, =data_020daa83
    bic r1, r1, #3
    orr r2, r1, #1
    ldreq r0, =data_020daaac
    mov r1, #0x80
    str r0, [r8, #0x48]
    str r2, [r8, #0x1c]
    mov r2, #1
    ldrb r0, [r8, #0xa]
    str r1, [r8, #0xc]
    ldr r4, =data_020daa94
    mov r1, r0, lsl #1
    add r0, r1, #1
    ldrsb r3, [r4, r1]
    ldrsh r5, [r8, #0x32]
    ldrsh r1, [r8, #0x36]
    ldrsb r0, [r4, r0]
    add r3, r5, r3
    strh r3, [r8, #0x32]
    add r0, r1, r0
    strh r0, [r8, #0x36]
    ldrsh r4, [r8, #0x32]
    ldrsh r3, [r8, #0x36]
    mov r0, r8
    mov r1, r7
    strb r2, [r8, #0x1a]
    strh r4, [r8, #0x78]
    strh r3, [r8, #0x7a]
    bl Ent_RecalcBox
    ldrh r1, [r8, #0x50]
    ldr r3, =data_020daa0c
    mov r0, r8
    strh r1, [r7, #0x50]
    ldrb r4, [r8, #0x17]
    ldrb r2, [r8, #0xb]
    ldrb r1, [r8, #0xa]
    ldrb r3, [r3, r4]
    strb r2, [r8, #0x74]
    strh r3, [r8, #0x76]
    dcd REGW(0xfa0066cb, 0xfa0066c3, 0xfa0066b2)
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x0206bec4 func_0206bec4
void func_0206bec4(void* p)
{
    L_02089524(p);
    if (F(u16, p, 0x7c) == 0)
        return;
    F(u8, p, 0x2b) = F(u8, p, 0x0a) << 3;
    func_0204fd40(p);
    func_0206c328(p);
}

// rom: 0x0206befc func_0206befc
void func_0206befc(void* p)
{
    func_02050840(p);
    s10g5_020daa9c[F(u8, p, 0x15) - 5](p);
}

// rom: 0x0206bf28 func_0206bf28
void func_0206bf28(void* p)
{
    void* peg = *(void **)(s10g5_0212ced8 + F(u8, p, 0x0b) * 0x94);
    if (F(u8, p, 0x75) == 0) {
        u8 i = F(u8, peg, 0x2a);
        if (i == F(u8, p, 0x0a) * 2) {
            u16 ux = (u16)(F(s16, p, 0x32) + F(s8, s10g5_020daaa4, i));
            u16 uy = (u16)(F(s16, p, 0x36) + F(s8, s10g5_020daaa4, i + 1));
            int res = func_02083d30((s16)ux, (s16)uy, F(u16, peg, 0x50));
            if (res == 0 || (u8)(res - 15) >= 17) {
                F(s16, peg, 0x32) = (s16)ux;
                F(s16, peg, 0x36) = (s16)uy;
            }
        }
        F(u8, p, 0x75) = 1;
        F(u8, p, 0x18) = 2;
    }
    if (F(u8, peg, 0x2a) >> 1 != F(u8, p, 0x0a))
        return;
    if (F(u8, peg, 0x29) == 0)
        return;
    func_0206c1c8(p);
    if (F(u8, p, 0x75) != 1)
        return;
    F(u8, p, 0x75) = 2;
    func_02085f80(0xa4);
}

// rom: 0x0206c02c func_0206c02c
void func_0206c02c(void* p)
{
    F(u8, p, 0x75) = 0;
    if (F(u16, p, 0x72) == 0) {
        F(u8, p, 0x14)--;
        return;
    }
    L_02089524(p);
    F(u16, p, 0x72)--;
}

// rom: 0x0206c068 func_0206c068
void func_0206c068(void* p)
{
    F(u8, p, 0x14) = 1;
    F(S10G5Lo2, p, 0x5e).lo = 0;
    F(s16, p, 0x36)--;
    func_020859e0(p, (u8)(F(u8, F(void*, p, 0x54), 0x0a) + 8));
    L_0208ae78(p);
}

// rom: 0x0206c0b0 func_0206c0b0
void func_0206c0b0(void* p)
{
    void* o = F(void*, p, 0x54);
    if (F(u16, o, 0x7c) < 8) {
        F(u32, p, 0x1c) &= ~3u;
        return;
    }
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    u16 d = (F(u16, o, 0x7c) - 8) & 7;
    switch (F(u8, p, 0x0a)) {
    case 0: F(s16, p, 0x36) = F(s16, o, 0x36) - d - 0x10; break;
    case 1: F(s16, p, 0x32) = F(s16, o, 0x32) + d + 0x11; break;
    case 2: F(s16, p, 0x36) = F(s16, o, 0x36) + d + 0x10; break;
    case 3: F(s16, p, 0x32) = F(s16, o, 0x32) - d - 0x11; break;
    }
    u16 t = (u16)((F(u16, F(void*, p, 0x54), 0x7c) - 8) >> 4);
    if (t != F(u8, p, 0x2a)) {
        F(u8, p, 0x2a) = t;
        func_020859e0(p, (u8)(F(u8, p, 0x0a) + t * 4 + 8));
    }
}

// rom: 0x0206c18c func_0206c18c
void func_0206c18c(void* p)
{
    F(u8, p, 0x14) = 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    func_020859e0(p, (u8)(F(u8, p, 0x0a) + 4));
    L_0208ae78(p);
}

// rom: 0x0206c1c8 func_0206c1c8
asm void func_0206c1c8(void* p)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov sb, r0
    ldrb r4, [sb, #0xb]
    mov r0, #0x94
    ldrb r5, [sb, #0xa]
    ldr r3, =data_020daa0f
    ldrh r2, [sb, #0x76]
    ldrh r1, [sb, #0x7c]
    smulbb r4, r4, r0
    ldr r0, =En_fxTable
    cmp r2, r1
    ldr r4, [r0, r4]
    ldrb r5, [r3, r5]
    bls _L206c304
    ldr r1, [sb, #0xc]
    mov r0, r4
    mov r2, r5
    ldrsh r6, [r4, #0x32]
    ldrsh r7, [r4, #0x36]
    dcd REGW(0xfa006437, 0xfa00642f, 0xfa00641e)
    ldrsh r1, [r4, #0x32]
    cmp r6, r1
    bne _L206c230
    ldrsh r0, [r4, #0x36]
    cmp r7, r0
    beq _L206c304
_L206c230:
    ldrb r0, [sb, #0xa]
    cmp r0, #3
    addls pc, pc, r0, lsl #2
    b _L206c27c
    b _L206c250
    b _L206c25c
    b _L206c264
    b _L206c270
_L206c250:
    ldrsh r0, [r4, #0x36]
    sub r0, r0, r7
    b _L206c274
_L206c25c:
    sub r0, r6, r1
    b _L206c274
_L206c264:
    ldrsh r0, [r4, #0x36]
    sub r0, r7, r0
    b _L206c274
_L206c270:
    sub r0, r1, r6
_L206c274:
    mov r0, r0, lsl #0x10
    mov r8, r0, asr #0x10
_L206c27c:
    mov r1, r5, lsl #3
    ldr r2, =data_020d7e58
    mov r3, r1, lsl #1
    mov r4, r8, lsl #8
    mov r0, r4, lsl #0x10
    add r1, r1, #0x40
    mov r1, r1, lsl #1
    ldrsh r1, [r2, r1]
    ldrsh r2, [r2, r3]
    ldr r3, [sb, #0x30]
    mov r0, r0, asr #0x10
    mla r3, r0, r2, r3
    smulbb r1, r4, r1
    ldr r2, [sb, #0x34]
    mov r0, sb
    sub r1, r2, r1
    str r3, [sb, #0x30]
    str r1, [sb, #0x34]
    bl func_0206c328
    ldrh r1, [sb, #0x76]
    ldrh r0, [sb, #0x7c]
    cmp r1, r0
    bhi _L206c2e0
    mov r0, #0x12
    b _L206c300
_L206c2e0:
    ldrb r0, [sb, #0x18]
    sub r0, r0, #1
    strb r0, [sb, #0x18]
    tst r0, #0xff
    bne _L206c304
    mov r1, #8
    mov r0, #0x8b
    strb r1, [sb, #0x18]
_L206c300:
    dcd REGW(0xfa00671e, 0xfa006716, 0xfa006705)
_L206c304:
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    moveq r0, #0x258
    streqh r0, [sb, #0x72]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x0206c328 func_0206c328
void func_0206c328(void* p)
{
    switch (F(u8, p, 0x0a)) {
    case 0: F(s16, p, 0x7c) = F(s16, p, 0x36) - F(u16, p, 0x7a); break;
    case 1: F(s16, p, 0x7c) = F(u16, p, 0x78) - F(s16, p, 0x32); break;
    case 2: F(s16, p, 0x7c) = F(u16, p, 0x7a) - F(s16, p, 0x36); break;
    case 3: F(s16, p, 0x7c) = F(s16, p, 0x32) - F(u16, p, 0x78); break;
    }
}

// rom: 0x0206c398 func_0206c398
int func_0206c398(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115dcc);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c3b4 func_0206c3b4
void func_0206c3b4(void* p)
{
    F(u8, p, 0x16) = (F(u8, p, 0x0a) >> 3) & 0x1f;
    F(u8, p, 0x0a) = F(u8, p, 0x0a) & 7;
    if (F(u8, p, 0x0a) & 7) {
        F(u8, p, 0x14) = 1;
    } else {
        F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
        func_02085fac((int)p);
        F(u8, p, 0x14) = 3;
    }
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0x30u) | 0x10;
    F(u8, p, 0x2e) = 4;
    F(s16, p, 0x3a)--;
    F(void*, p, 0x48) = data_02115dc4;
    F(u32, p, 0x60) = Pad_BitMask(F(u8, p, 0x0b));
    F(u16, p, 0x64) = F(u8, p, 0x17);
    if (Game_IsBusy(GetGlobalContext()) == 0) {
        S10G5_12 t = *(S10G5_12*)data_020dab34;
        u32 i;
        for (i = 0; i < 12; i++) {
            if (t.b[i] == F(u8, p, 0x17)) {
                F(u16, p, 0x64) += 500;
                break;
            }
        }
    }
    func_020859e0(p, 0);
}

// rom: 0x0206c4c0 func_0206c4c0
void func_0206c4c0(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u8, p, 0x17) = 20;
    func_020768d8(p);
}

// rom: 0x0206c4e0 func_0206c4e0
void func_0206c4e0(void* p)
{
    if (F(u8, p, 0x0a) == 1) {
        u8 i;
        for (i = 0; i < 4; i++) {
            if (F(u8, g_0212c7c8 + i, 0x5c) != 0) {
                func_0206c4c0(p);
                return;
            }
        }
        return;
    }
    if (F(u8, p, 0x0a) != 2)
        return;
    if (F(u32, p, 0x60) != (F(u32, p, 0x60) & g_02134954[F(u8, p, 0x52)]))
        return;
    func_0206c4c0(p);
}

// rom: 0x0206c558 func_0206c558
void func_0206c558(void* p)
{
    if (--F(u8, p, 0x17) != 0)
        return;
    F(u8, p, 0x14)++;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    func_02085fac((int)p);
}

// rom: 0x0206c594 func_0206c594
void func_0206c594(void* p)
{
    func_02085980(p);
    if (F(u8, p, 0x47) != 0) {
        void* peg;
        void* ctx;
        u32 d;
        ctx = GetGlobalContext();
        if (Game_IsBusy(ctx) == 0 && F(u8, p, 0x47) == 2 && *(u8*)func_02093b5c() == 0) {
            (g_0212ceb0 + 0xb)[(F(u8, p, 0x47) - 1) * 0x94] = 0;
            F(u8, p, 0x47) = 0;
            return;
        }
        peg = *(void**)(s10g5_0212ced8 + (F(u8, p, 0x47) - 1) * 0x94);
        g_02134954[F(u8, p, 0x52)] |= ((u32*)g_020cf9b8)[F(u8, p, 0x16)];
        d = Ent_InheritDir(p, peg);
        if (d & 0xf) {
            if (d < 0x10)
                F(u32, p, 0x1c) |= 4;
            else
                F(u32, p, 0x1c) &= ~4u;
        }
        if (g_0212c504[0] == F(u8, peg, 0x0a) || Game_IsBusy(ctx) == 0) {
            func_02049f0c(F(u16, p, 0x64));
            F(u8, p, 0x18) = 1;
        }
        F(u8, p, 0x47) = 0;
        F(u8, peg, 0x3d) = 0xf8;
        return;
    }
    if (data_02134900[0] == 0)
        return;
    if (g_0212c500[0] == 9 && F(u16, p, 0x64) == 0x292) {
        func_02049f0c(F(u16, p, 0x64));
        data_02134900[0] = 0;
    }
}

// rom: 0x0206c704 func_0206c704
int func_0206c704(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115e1c);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c720 func_0206c720
void func_0206c720(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u8, p, 0x14)++;
    F(u32, p, 0x1c) &= ~0xc000u;
    F(S10G5Lo2, p, 0x5e).lo = 0;
    F(u32, p, 0x1c) &= ~0xc0000000u;
    F(u8, p, 0x17) = 0xfc;
    func_02085cf8(p);
    g_0212c574[0] = g_0212c574[1] = 0x200;
    g_0212c574[2] = 0;
    func_0205063c(g_0212c574, p);
    F(s16, p, 0x3a) = 0x10;
    func_02029b38(0x1b);
    if (F(u8, p, 0x0a) == 0) {
        func_020859a0(p, 0, 3);
        func_02076fe0(0x19);
    } else {
        func_020859e0(p, 0);
    }
}

// rom: 0x0206c7cc func_0206c7cc
void func_0206c7cc(void* p)
{
    if (F(u8, p, 0x0a) == 0)
        func_02085934(p, 3);
    else
        func_02085980(p);
    if (F(u8, p, 0x17) != 0) {
        g_0212c574[0] = g_0212c574[1] = F(u8, p, 0x17) + 0x100;
        g_0212c574[2] = 0;
        func_0205063c(g_0212c574, p);
        F(s16, p, 0x3a) = F(u8, p, 0x17) >> 4;
        F(u8, p, 0x17) -= 4;
        return;
    }
    F(u8, p, 0x14)++;
    F(u8, p, 0x17) = 0x5a;
}

// rom: 0x0206c850 func_0206c850
void func_0206c850(void* p)
{
    if (F(u8, p, 0x17) == 0)
        g_0212c7c8[0x6e] = 4;
    else
        F(u8, p, 0x17)--;
    if (F(u8, p, 0x0a) == 0)
        func_02085934(p, 3);
    else
        func_02085980(p);
}

// rom: 0x0206c894 func_0206c894
int func_0206c894(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_020dac94);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c8b0 func_0206c8b0
asm void func_0206c8b0(void* p)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r4, r0
    ldrb r1, [r4, #0x17]
    mov r0, #0x3c
    ldr r2, [r4, #0x1c]
    smulbb r0, r1, r0
    strh r0, [r4, #0x66]
    bic r0, r2, #3
    orr r5, r0, #1
    ldrh r3, [r4, #0x66]
    mov r2, #0x10
    mov r1, #0
    ldrh r0, [r4, #0x50]
    str r5, [r4, #0x1c]
    strh r3, [r4, #0x64]
    strb r2, [r4, #0x17]
    strb r1, [r4, #0x18]
    bl Func_02056f30
    ldrb lr, [r4, #0xa]
    ldr r3, =REGW(0x212c648, 0x212c628, 0x212c708)
    add r2, r0, #4
    ldrh r0, [r3, #0x18]
    ldrsh r1, [r4, #0x32]
    ldrh r5, [r3, #0x1a]
    mov ip, lr, asr #4
    and r3, ip, #3
    strh r3, [r4, #0x70]
    ldrsh r6, [r4, #0x36]
    ldrh ip, [r4, #0x70]
    sub r1, r1, r0
    sub r3, r6, r5
    mov r5, r3, asr #4
    mov r0, r5, lsl #6
    ldr r3, =data_020dab6c
    mov ip, ip, lsl #1
    ldrh r3, [r3, ip]
    add r2, r2, #0x2000
    orr r0, r0, r1, asr #4
    add r0, r2, r0
    str r0, [r4, #0x74]
    tst lr, #8
    moveq r0, #2
    str r3, [r4, #0xc]
    streqb r0, [r4, #0x14]
    beq _L206c978
    ldrb r0, [r4, #0xb]
    mov r1, #1
    strb r1, [r4, #0x14]
    bl Pad_BitMask
    str r0, [r4, #0x60]
_L206c978:
    ldrb r1, [r4, #0xa]
    mov r0, r4
    and r3, r1, #3
    mov lr, r1, asr #6
    mov ip, r1, asr #2
    eor r2, r3, #2
    mov r1, r3, lsl #2
    and lr, lr, #1
    and ip, ip, #1
    mov r2, r2, lsl #3
    strb r3, [r4, #0xa]
    and r1, r1, #0xff
    strb lr, [r4, #0x68]
    strb ip, [r4, #0x72]
    strb r2, [r4, #0x2b]
    dcd REGW(0xfa006409, 0xfa006401, 0xfa0063f0)
    ldrb r0, [r4, #0xa]
    cmp r0, #3
    addls pc, pc, r0, lsl #2
    ldmia sp!, {r4, r5, r6, pc}
    b _L206c9d8
    b _L206c9f8
    b _L206c9d8
    b _L206c9f8
_L206c9d8:
    ldrsh r2, [r4, #0x32]
    ldrsh r1, [r4, #0x36]
    mov r0, #0x20
    sub r2, r2, #0x10
    strh r2, [r4, #0x78]
    strh r1, [r4, #0x7a]
    strh r0, [r4, #0x7c]
    ldmia sp!, {r4, r5, r6, pc}
_L206c9f8:
    ldrsh r1, [r4, #0x36]
    ldrsh r2, [r4, #0x32]
    mov r0, #0x20
    sub r1, r1, #0x10
    strh r2, [r4, #0x78]
    strh r1, [r4, #0x7a]
    strh r0, [r4, #0x7e]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x0206ca20 func_0206ca20
void func_0206ca20(void* p)
{
    if (func_0206cea0(p)) {
        F(u8, p, 0x14) = 2;
        if (F(u8, p, 0x68) != 0)
            F(u32, p, 0x60) = 0;
    }
}

// rom: 0x0206ca4c func_0206ca4c
void func_0206ca4c(void* p)
{
    if (F(u16, p, 0x64) != 0) {
        F(u16, p, 0x64)--;
        return;
    }
    if (--F(u8, p, 0x17) == 0) {
        F(u8, p, 0x17) = 0x10;
        if (F(u8, p, 0x18) >= F(u16, p, 0x70)) {
            F(u8, p, 0x14) = 3;
            F(u8, p, 0x18) = F(u16, p, 0x70);
        } else {
            func_020859e0(p, (u8)((F(u8, p, 0x0a) << 2) + ++F(u8, p, 0x18)));
        }
    }
    func_02085980(p);
}

// rom: 0x0206cac8 func_0206cac8
void func_0206cac8(void* p)
{
    if ((g_0212c5bc & 0x3f) == 0)
        func_0206cef8(p);
    if (F(u32, p, 0x60) != 0 && func_0206cea0(p) == 0)
        F(u8, p, 0x14) = 4;
    func_0206cc9c(p);
    func_02085980(p);
}

// rom: 0x0206cb1c func_0206cb1c
void func_0206cb1c(void* p)
{
    if (--F(u8, p, 0x17) == 0) {
        F(u8, p, 0x17) = 0x10;
        if (F(u8, p, 0x18) == 0) {
            F(u8, p, 0x14) = 1;
            F(u16, p, 0x64) = F(u16, p, 0x66);
        } else {
            func_020859e0(p, (u8)((F(u8, p, 0x0a) << 2) + --F(u8, p, 0x18)));
        }
    }
    func_02085980(p);
}

// rom: 0x0206cb84 func_0206cb84
void func_0206cb84(void* p)
{
    u8 *q = *(u8 **)((char *)p + 0x74);
    u8 *base = q;
    switch (F(u8, p, 0x0a)) {
    case 0:
        for (;;) {
            u8 v = *(q += 0x40);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7e) = (u32)(q - base) / 4 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7e) >> 4);
        break;
    case 1:
        for (;;) {
            u8 v = *(--q);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7c) = (base - q) * 16 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7c) >> 4);
        break;
    case 2:
        for (;;) {
            u8 v = *(q -= 0x40);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7e) = (u32)(base - q) / 4 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7e) >> 4);
        break;
    case 3:
        for (;;) {
            u8 v = *(++q);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7c) = (q - base) * 16 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7c) >> 4);
        break;
    }
}
}
