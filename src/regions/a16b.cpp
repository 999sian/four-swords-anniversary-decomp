#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

// Script actor driven by the opcode table at data_021049e4.
struct ScrAct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u16 f8;
    u16 fa;
    u8* fc;
    u16* f10;
};

// 20-byte actor record, 8 slots at g_02134d30.
struct Rec {
    u32 a, b, c;
    u8* obj;
    u32 e;
};

struct Lo5 {
    u8 v : 5;
    u8 hi : 3;
};

struct G217d384 {
    u8 a, b, c;
    Lo5 f3;
    Lo5 f4;
};

struct Cam {
    u8 pad[0x18];
    u16 x;
    u16 y;
};

struct Ent {
    u8 pad[0x32];
    s16 x;
    u16 p34;
    s16 y;
    u8 pad2[0x10];
    s8* off;
};

extern "C" Rec g_02134d30[8];
extern "C" G217d384 g_0217D384;
extern "C" Cam g_cam;

// Power/wireless state block at data_0216fb38 (0x1b8 bytes).
struct Pw {
    u8 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fa, fb;
    u8 padc[8];
    u32 f14, f18;
    void* f1c;
    void* f20;
    void* f24;
    void* f28;
    void* f2c;
};

struct Ctl {
    u32 a : 2;
    u32 b : 1;
    u32 c : 29;
};

struct Ob {
    u8 pad[0xa];
    u8 f0a;
    u8 pad1[0x11];
    Ctl f1c;
    u8 pad2[0xa];
    u8 f2a;
    u8 f2b;
};

// 0x94-byte entity table entries.
struct EnT {
    u8 pad[0xd];
    u8 f0d;
    u8 rest[0x94 - 0xe];
};

extern "C" Pw data_0216fb38;
extern "C" u16 data_02171e3c[];
extern "C" u16 data_020d7d7c[];
extern "C" u16 data_0216f82c[];
extern "C" u8 data_0216fb68[], data_0216fb84[], data_0216fba0[], data_0216fc10[], data_0216fc80[];
extern "C" EnT En_table[];
extern "C" {
void func_0204ebdc(u16* p);
void func_0204ec38(u32* lo, u32* hi);
void func_0204eca4(u8* dst, int code);
unsigned int func_0204ecf8(void);
void func_0204ed00(void);
void func_0204edc4(void);
void func_0204ee08(void);
void func_0204ee64(void);
void func_0204f1c0(void);
u16 func_0204f4a8(u8* a);
void func_0204f694(void);
void func_0204f7ac(void);
void func_0204f978(void);
u8 func_0204f994(int a, int b, int c);
void func_0204fa20(int i);
void func_0204fa60(u8* obj, u16 v);
void func_0204fa70(void* self, unsigned int value);
int func_0204fa78(ScrAct* s);
unsigned int func_0204fae4(void);
int func_0204faec(ScrAct* s);
int func_0204fb08(ScrAct* s);
int func_0204fb24(ScrAct* s);
int func_0204fb80(ScrAct* s);
int func_0204fbb0(ScrAct* s);
int func_0204fbfc(ScrAct* s);
int func_0204fc18(ScrAct* s);
int func_0204fc34(ScrAct* s);
int func_0204fc6c(ScrAct* s);
int func_0204fca8(ScrAct* s);
int func_0204fcc8(ScrAct* s);
unsigned int func_0204fcec(void);
int func_0204fcf4(ScrAct* s);
int func_0204fd20(ScrAct* s);
void func_0204fd40(u8* p);
u16 func_0204fd90(Ent* e);
u8 L_02086078(void* a, void* b);   // Thumb F_02086078 (|1 alias for the tail call)
void Ent_InheritDir(void* a, void* b);
u8 func_0204fdfc(Ent* a, Ent* b, s8 dx, s8 dy);
// +0x1C ctrl word: bits 30-31 "lane", mirrored into bits 14-15.
struct EntLane { u32 lo : 14; u32 shadow : 2; u32 mid : 14; u32 lane : 2; };
struct EntL { u8 pad[0x1c]; EntLane c; u8 pad2[0x12]; s16 x; u16 p34; s16 y; u8 pad3[0x18]; u16 f50; };
u32 func_0204fe54(EntL* e);
u32 func_0204ff68(EntL* e);
u8 func_02050200(Ob* o);
u8 func_02050280(Ob* o);
s16 func_020502e0(s16 a, s16 b);
s16 func_020502f8(s32 a, s32 b);
void Ent_RecalcBox(u8* src, u8* dst);

extern "C" void Slot50_table(...);
extern "C" void* GetGlobalContext(void);

extern "C" void Cls_0211b0cc__vptr_user14(...);
extern "C" void wcscpy(...);
extern "C" u32 func_0209200c(void*);

extern "C" int func_020922d0(void*);
extern "C" void _Z9Panel_Geti(...);
extern "C" u32 func_02092168(void*);

extern "C" void _Z18Plate_SetLowNibblejPj(...);
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" int func_020921b0(void*);

extern "C" void func_02015ae4(int v, void* dst, u32 size);
extern "C" void _Z15Plate_PickGlyphjPj(...);
extern "C" void func_02015af8(const void* src, void* dst, u32 size);
extern "C" u32* func_02092100(void*, int);

extern "C" u8* F_02076858(int, int, int);
extern "C" int Game_MgrCheck(void*);
extern "C" int func_02091e7c(void*);
extern "C" int _Z8GrpA_GetiPj(int, void*);
extern "C" void Ent_Free(...);
extern "C" u32 En_sharedState;
extern "C" u32 L_02083c8c(s16 x, s16 y, u32 mask);

extern "C" void lbl_0208ae78(...);
extern "C" void func_02021a94(u16, u8*, u32);
extern "C" void wifi_Reset(void*);
extern "C" void Cls_0211b0cc__vptr_user12(...);
extern "C" void func_02015d0c(void* src, void* dst, u32 size);
extern "C" void* GetWirelessSession(void);
extern "C" void MIi_CpuClear16(u16 v, void* dst, u32 size);
extern "C" int (*data_021049e4[])(ScrAct*);
extern "C" void Calls_fn_02015af8(...);
extern "C" void a5_sound(...);
extern "C" u32 g_entSlots[];
extern "C" void func_02049eb8(...);
extern "C" const s16 data_020d7e58[];
extern "C" void F_02086080(...);
extern "C" u32 L_02083e54(u32 tile);
extern "C" u8 g_0212c7c8[];
extern "C" s32 a5_alloc(s32, s32);
extern "C" void L_0208ae78(...);

// rom: 0x204ebdc func_0204ebdc
void func_0204ebdc(u16* p)
{
    u8* o = F_02076858(0xf, 2, 0);
    if (o == 0)
        return;
    *(u16*)(o + 0x32) = ((*p & 0x3f) << 4) | 8;
    *(u16*)(o + 0x36) = ((*p & 0xfc0) >> 2) | 8;
    *(u16*)(o + 0x50) = *p & 0xc000;
    L_0208ae78(o);
}

// rom: 0x204ec38 func_0204ec38
void func_0204ec38(u32* lo, u32* hi)
{
    hi--;
    while (*(u16*)hi == 0 && hi > lo)
        hi--;
    while (lo < hi) {
        if (*(u16*)lo == 0) {
            *lo = *hi;
            *hi = 0;
            while (*(u16*)hi == 0 && hi > lo)
                hi--;
        }
        lo++;
    }
}

// rom: 0x204eca4 func_0204eca4
void func_0204eca4(u8* dst, int code)
{
    int i;
    for (i = 0; i < 4; i++)
        if (code == data_020d7d7c[i])
            func_02021a94(data_0216f82c[i], dst, 0x4000);
}

// rom: 0x204ecf8 func_0204ecf8
unsigned int func_0204ecf8(void)
{ return 0; }

// rom: 0x204ed00 func_0204ed00
void func_0204ed00(void)
{
    void* w = GetWirelessSession();
    data_02171e3c[0xf] = 0;
    data_02171e3c[4] = 0x2000;
    *(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04) |= 0x4003;
    *(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04) |= 8;
    func_02015ae4(0, &data_0216fb38, 0x1b8);
    data_0216fb38.f14 = 0xd;
    data_0216fb38.f18 = 0xd;
    data_0216fb38.f1c = data_0216fb68;
    data_0216fb38.f20 = data_0216fb84;
    data_0216fb38.f24 = data_0216fba0;
    data_0216fb38.f28 = data_0216fc10;
    data_0216fb38.f2c = data_0216fc80;
    if ((u32)(Game_MgrCheck(w) - 14) > 1)
        return;
    wifi_Reset(w);
}

// rom: 0x204edc4 func_0204edc4
void func_0204edc4(void)
{
    void* w = GetWirelessSession();
    if (data_0216fb38.f0 != 0)
        data_0216fb38.f6 = 1;
    if ((u32)(Game_MgrCheck(w) - 14) <= 1)
        wifi_Reset(w);
}

// rom: 0x204ee08 func_0204ee08
void func_0204ee08(void)
{
    void* w = GetWirelessSession();
    data_02171e3c[4] = 0x2003;
    *(volatile u32*)0x400010c = 0x6e8b;
    data_0216fb38.f6 = 0;
    if (Game_MgrCheck(w) < 2)
        return;
    wifi_Reset(w);
}

// rom: 0x204ee64 func_0204ee64
asm void func_0204ee64(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x14
    mov r4, r0
    str r1, [sp]
    ldr r8, [pc, #0x320]
    mov r6, #0
    mov r5, #1
    bl GetWirelessSession
    mov r7, r0
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L204efcc
    ldr r0, [pc, #0x300]
    ldrb r1, [r8, #1]
    ldrh r3, [r0, #8]
    ldrh r2, [r0, #0xa]
    ldr r0, [pc, #0x2f4]
    strh r3, [sp, #0x10]
    strb r6, [r0]
    strh r2, [sp, #0x12]
    cmp r1, #0
    beq _L204eed4
    cmp r1, #1
    beq _L204ef30
    cmp r1, #2
    beq _L204ef54
    b _L204ef5c
_L204eed4:
    ldr r0, [r8, #0x18]
    cmp r0, #0xd
    bne _L204ef2c
    ldrh r1, [sp, #0x10]
    mov r0, r1, lsl #0x1c
    movs r0, r0, lsr #0x1f
    beq _L204ef5c
    mov r0, r1, lsl #0x18
    movs r0, r0, lsr #0x1f
    bne _L204ef5c
    mov r0, r1, lsl #0x1d
    movs r0, r0, lsr #0x1f
    bne _L204ef2c
    ldr r6, [pc, #0x298]
    ldr r2, [pc, #0x298]
    ldrh r3, [r6]
    ldr r1, [pc, #0x294]
    mov r0, #8
    bic r3, r3, #0x4000
    strh r3, [r6]
    str r2, [r1]
    strb r0, [r8]
_L204ef2c:
    strb r5, [r8, #1]
_L204ef30:
    ldrb r0, [r8, #2]
    cmp r0, #0
    beq _L204ef54
    ldrb r0, [r8, #8]
    cmp r0, #8
    addlo r0, r0, #1
    strlob r0, [r8, #8]
    movhs r0, #2
    strhsb r0, [r8, #1]
_L204ef54:
    mov r0, r4
    bl func_0204f4a8
_L204ef5c:
    ldrh r0, [sp, #0x10]
    ldrb r1, [r8, #0xb]
    mov r3, #1
    mov r0, r0, lsl #0x1a
    add r1, r1, #1
    strb r1, [r8, #0xb]
    mov r0, r0, lsr #0x1e
    cmp r0, #4
    ldrb r0, [r8, #7]
    movlo r3, #0
    mov r4, #1
    cmp r0, #0
    ldrb r0, [r8]
    moveq r4, #0
    mov r5, #1
    cmp r0, #8
    ldrb r0, [r8, #3]
    movne r5, #0
    ldrb r1, [r8, #2]
    orr r0, r0, r5, lsl #7
    ldrb r2, [r8, #8]
    orr r0, r0, r1, lsl #8
    orr r0, r0, r4, lsl #12
    mov r1, r2, asr #3
    orr r0, r0, r3, lsl #13
    add sp, sp, #0x14
    orr r0, r0, r1, lsl #15
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204efcc:
    mov r0, r7
    bl Game_MgrCheck
    cmp r0, #8
    bne _L204f138
    mov r0, r4
    bl func_0204f4a8
    mov r1, r0, lsl #0x10
    mov r1, r1, lsr #0x10
    str r1, [sp, #0xc]
    mov r1, r6
    mov r0, r7
    str r1, [sp, #8]
    bl Cls_0211b0cc__vptr_user14
    mov r10, r0
    mov r0, r7
    bl func_020922d0
    ldr r1, [pc, #0x1a0]
    mov r2, r5, lsl r0
    ldr r1, [r1]
    sub r2, r2, #1
    mov r0, r1, lsl #0x1c
    mov r0, r0, lsr #0x1c
    mov r1, r0, lsl #0x10
    mov r0, r2, lsl #0x10
    mov sb, r1, lsr #0x10
    mov r0, r0, lsr #0x10
    cmp sb, r10
    str r0, [sp, #4]
    beq _L204f0ac
    ldr r8, [sp, #8]
    ldr r4, [pc, #0x16c]
    mov r11, r6
_L204f04c:
    tst sb, r5, lsl r8
    movne r0, r5
    moveq r0, r11
    tst r10, r5, lsl r8
    movne r1, r5
    moveq r1, r6
    cmp r0, #0
    bne _L204f084
    cmp r1, #0
    beq _L204f084
    mov r0, r8
    mov r1, r4
    bl _Z18Plate_SetLowNibblejPj
    b _L204f0a0
_L204f084:
    cmp r0, #0
    beq _L204f0a0
    cmp r1, #0
    bne _L204f0a0
    mov r0, r8
    mov r1, r4
    bl _Z15Plate_PickGlyphjPj
_L204f0a0:
    add r8, r8, #1
    cmp r8, #4
    blt _L204f04c
_L204f0ac:
    mov r0, r7
    bl func_02091e7c
    cmp r0, #0
    bne _L204f104
    ldr r1, [pc, #0xf0]
    mov r0, r7
    ldr r2, [r1]
    bic r2, r2, #0x80
    str r2, [r1]
    bl func_020922d0
    ldr r1, [pc, #0xe0]
    ldrb r1, [r1]
    cmp r1, r0
    beq _L204f114
    ldr r0, [sp]
    cmp r0, #0
    bne _L204f114
    mov r0, r7
    bl wifi_Reset
    mov r0, #0x1000
    str r0, [sp, #8]
    b _L204f114
_L204f104:
    ldr r0, [pc, #0xa8]
    ldr r1, [r0]
    orr r1, r1, #0x80
    str r1, [r0]
_L204f114:
    ldr r0, [sp, #0xc]
    orr r1, r0, #0x80
    ldr r0, [sp, #4]
    orr r1, r1, r0, lsl #8
    ldr r0, [sp, #8]
    add sp, sp, #0x14
    orr r0, r0, r1
    orr r0, r0, #0x8000
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204f138:
    cmp r0, #0xb
    bne _L204f174
    mov r0, r7
    bl func_020922d0
    mov r0, r5, lsl r0
    sub r1, r0, #1
    mov r0, r4
    mov r4, r1, lsl #0x10
    bl func_0204f4a8
    mov r0, r0, lsl #0x10
    mov r1, r4, lsr #8
    orr r0, r1, r0, lsr #16
    add sp, sp, #0x14
    orr r0, r0, #0x8000
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204f174:
    ldr r1, [pc, #0x38]
    mov r0, #0x1000
    ldr r2, [r1]
    bic r2, r2, #0xf
    bic r2, r2, #0x70
    bic r2, r2, #0x80
    and r2, r2, #0xff
    str r2, [r1]
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
 dcd REGW(0x0216fb38, 0x0216fb18, 0x0216fbf8)
 dcd REGW(0x02171e3c, 0x02171e1c, 0x02171efc)
 dcd REGW(0x0212c4d4, 0x0212c4b4, 0x0212c594)
 dcd REGW(0x02171e44, 0x02171e24, 0x02171f04)
    dcd 0x6e8b
    dcd 0x400010c
 dcd REGW(0x0216fb34, 0x0216fb14, 0x0216fbf4)
 dcd REGW(0x0216fb34, 0x0216fb14, 0x0216fbf4)
 dcd REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
}

// rom: 0x204f1c0 func_0204f1c0
asm void func_0204f1c0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r8, r0
    mov r5, #1
    bl GetWirelessSession
    mov r6, r0
    bl GetGlobalContext
    ldr r4, =REGW(0x02171df8, 0x02171dd8, 0x02171eb8)
    ldr sb, =Slot50_table
    mov r7, r0
    ldrb r1, [r4, #4]
    mov r10, #0x50
    add r0, r8, #0x14
    mla r2, r1, r10, sb
    add r1, r2, #8
    bl wcscpy
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldrb r0, [r0]
    bl _Z9Panel_Geti
    ldr r1, [r8, #0x24]
    and r0, r0, #3
    bic r1, r1, #3
    orr r0, r1, r0
    str r0, [r8, #0x24]
    ldrb r0, [r4, #4]
    ldr r1, [r8, #0x24]
    mov r3, #0x50
    smulbb r0, r0, r10
    ldr r0, [sb, r0]
    bic r1, r1, #4
    tst r0, #2
    movne r0, r5
    moveq r0, #0
    mov r0, r0, lsl #0x1f
    orr r0, r1, r0, lsr #29
    str r0, [r8, #0x24]
    ldrb r1, [r4, #4]
    ldr r2, [r8, #0x24]
    ldr r0, =Slot50_table
    smulbb r1, r1, r3
    ldr r1, [r0, r1]
    bic r2, r2, #8
    tst r1, #1
    movne r1, #1
    moveq r1, #0
    mov r1, r1, lsl #0x1f
    orr r1, r2, r1, lsr #28
    str r1, [r8, #0x24]
    ldrb r1, [r4, #4]
    ldr r11, =0xff801fff
    ldr lr, =REGW(0x021350f8, 0x021350d8, 0x021351b8)
    mul r2, r1, r3
    ldr r1, [r0, r2]
    ldr r2, [r8, #0x24]
    tst r1, #0x200
    movne r1, #1
    moveq r1, #0
    mov r1, r1, lsl #0x1f
    bic r2, r2, #0x10
    orr r1, r2, r1, lsr #27
    str r1, [r8, #0x24]
    ldrb r1, [r4, #4]
    ldr ip, =REGW(0x021350c8, 0x021350a8, 0x02135188)
    mul r2, r1, r3
    ldr r1, [r0, r2]
    ldr r2, [r8, #0x24]
    tst r1, #0x400
    movne r1, #1
    moveq r1, #0
    mov r1, r1, lsl #0x1f
    bic r2, r2, #0x20
    orr r1, r2, r1, lsr #26
    str r1, [r8, #0x24]
    ldrb r1, [r4, #4]
    mul r2, r1, r3
    ldr r0, [r0, r2]
    ldr r1, [r8, #0x24]
    tst r0, #0x1000
    movne r0, #1
    moveq r0, #0
    mov r0, r0, lsl #0x1f
    bic r1, r1, #0x40
    orr sb, r1, r0, lsr #25
    str sb, [r8, #0x24]
    ldrb r0, [r4, #4]
    ldr r2, =REGW(0x021350b5, 0x02135095, 0x02135175)
    mul r1, r0, r3
    ldrb r0, [r2, r1]
    bic r1, sb, #0x180
    ldr sb, =REGW(0x021350b6, 0x02135096, 0x02135176)
    mov r0, r0, asr #2
    mov r0, r0, lsl #0x1e
    orr r0, r1, r0, lsr #23
    str r0, [r8, #0x24]
    ldrb r1, [r4, #4]
    bic r0, r0, #0x600
    mul r10, r1, r3
    ldrb r1, [r2, r10]
    mov r1, r1, lsl #0x1e
    orr r0, r0, r1, lsr #21
    str r0, [r8, #0x24]
    bic r1, r0, #0x1800
    ldrb r10, [r4, #4]
    mov r0, r7
    mul r7, r10, r3
    ldrb r2, [r2, r7]
    mov r2, r2, asr #4
    mov r2, r2, lsl #0x1e
    orr r1, r1, r2, lsr #19
    str r1, [r8, #0x24]
    ldrb r2, [r4, #4]
    and r1, r1, r11
    mul r7, r2, r3
    ldrh r2, [sb, r7]
    mov r2, r2, lsl #0x16
    orr r2, r1, r2, lsr #9
    str r2, [r8, #0x24]
    ldrb r1, [r4, #4]
    bic r7, r2, #0x3f800000
    mul r2, r1, r3
    ldrb r1, [lr, r2]
    mov r1, r1, lsl #0x19
    orr r1, r7, r1, lsr #2
    bic r1, r1, #0xc0000000
    str r1, [r8, #0x24]
    ldrb r1, [r4, #4]
    mul r2, r1, r3
    ldr r1, [ip, r2]
    str r1, [r8, #0x28]
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L204f448
    ldr r6, =REGW(0x0216fb38, 0x0216fb18, 0x0216fbf8)
    mov r4, #0
    ldrb r2, [r6, #0xb]
    ldr r1, [r6, #0x1c]
    mov r0, r8
    strb r2, [r1]
    ldrb r7, [r6, #2]
    ldrb r3, [r6, #3]
    ldr r1, [r6, #0x1c]
    mov r2, #0x14
    eor r3, r7, r3
    strb r3, [r1, #1]
    ldr r1, [r6, #0x1c]
    strh r4, [r1, #2]
    ldr r1, [r6, #0x1c]
    add r1, r1, #4
    bl func_02015af8
    ldr r2, [r6, #0x1c]
    mov r1, r4
_L204f418:
    mov r0, r1, lsl #1
    ldrh r0, [r2, r0]
    add r1, r1, #1
    cmp r1, #0xc
    add r4, r4, r0
    blo _L204f418
    mvn r0, r4
    sub r1, r0, #0xe
    ldr r0, =REGW(0x0216fb38, 0x0216fb18, 0x0216fbf8)
    strh r1, [r2, #2]
    strb r5, [r0, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204f448:
    mov r0, r6
    bl Game_MgrCheck
    cmp r0, #8
    beq _L204f460
    cmp r0, #0xb
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204f460:
    cmp r0, #8
    ldreq r0, =REGW(0x0216fb34, 0x0216fb14, 0x0216fbf4)
    mov r1, r8
    ldreq r0, [r0]
    streq r0, [r8, #0x30]
    mov r0, r6
    bl Cls_0211b0cc__vptr_user12
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x204f4a8 func_0204f4a8
// Collects the wireless rows into `buf`.  Not busy: swap the two row tables under IME-off, then for
// each of the four 28-byte rows whose 12 halfwords sum to -15 (a complete row) copy its payload to
// buf + row * 20, mark it in f3 and clear the table row.  Busy: when the session is in state 8 or 11,
// pull each pending port's payload into buf and return a mask of the slots used.
#define REG_IME (*(volatile u16*)0x04000208)
u16 func_0204f4a8(u8* buf)
{
    unsigned int (*stub)(void) = func_0204ecf8;
    void* w = GetWirelessSession();
    int i;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        u8 pending;
        void* t;
        volatile u32 dummy = 0;
        stub();
        REG_IME;
        REG_IME = 0;
        t = data_0216fb38.f2c;
        data_0216fb38.f2c = data_0216fb38.f28;
        data_0216fb38.f28 = t;
        pending = data_0216fb38.f5;
        data_0216fb38.f5 = 0;
        REG_IME;
        REG_IME = 1;
        data_0216fb38.f3 = 0;
        if (pending) {
            for (i = 0; i < 4; i++) {
                u16* row = (u16*)((u8*)data_0216fb38.f2c + ((i * 28) & ~1));
                int sum = 0;
                u32 j;
                for (j = 0; j < 12; j++)
                    sum += row[j];
                if ((s16)sum == -15) {
                    func_02015af8(row + 2, buf + i * 20, 20);
                    data_0216fb38.f3 |= (u8)(1 << i);
                }
                func_02015ae4(0, row + 2, 20);
            }
        }
        data_0216fb38.f2 |= data_0216fb38.f3;
        return data_0216fb38.f3;
    }
    {
        int state = Game_MgrCheck(w);
        if (state == 8 || state == 11) {
            u32 size;
            u16 res;
            int port;
            u32* src;
            int slot;
            u32 mask;
            size = func_0209200c(w);
            mask = func_02092168(w);
            res = 0;
            if (func_020921b0(w) != 0)
                return 0;
            for (port = 0; port < 4; port++) {
                if (mask & (1 << port)) {
                    src = func_02092100(w, port);
                    if (src != 0) {
                        slot = 0;
                        if (port != 0)
                            slot = _Z8GrpA_GetiPj(port, buf + 0x30);
                        func_02015d0c(src, buf + slot * 0x34, size);
                        res |= (u16)(1 << slot);
                    }
                }
            }
            return res;
        }
    }
    return 0;
}

// rom: 0x204f694 func_0204f694
asm void func_0204f694(void)
{
    stmfd sp!, {r4, lr}
    bl GetWirelessSession
    add r0, r0, #0x1000
    ldr r0, [r0, #0xc9c]
    cmp r0, #0
    ldmnefd sp!, {r4, pc}
    ldr r1, =REGW(0x0216fb38, 0x0216fb18, 0x0216fbf8)
    ldrb r0, [r1]
    cmp r0, #0
    beq _L204f748
    ldrb r0, [r1, #4]
    cmp r0, #0
    ldrneb r0, [r1, #1]
    cmpne r0, #0
    ldrneb r0, [r1, #6]
    cmpne r0, #0
    ldmeqfd sp!, {r4, pc}
    mvn r0, #0
    str r0, [r1, #0x18]
    ldr r0, =REGW(0x02171e3c, 0x02171e1c, 0x02171efc)
    ldr r4, [r1, #0x28]
    ldr r2, [r1, #0x24]
    ldrh r3, [r0, #8]
    str r2, [r1, #0x28]
    str r4, [r1, #0x24]
    mov ip, r3, lsl #0x19
    ldr r2, =0xfefe
    ldr r4, [r1, #0x20]
    ldr lr, [r1, #0x1c]
    ldr r3, =REGW(0x02171e44, 0x02171e24, 0x02171f04)
    str lr, [r1, #0x20]
    strh r2, [r0, #0xa]
    ldrh r0, [r3]
    str r4, [r1, #0x1c]
    mov lr, #0
    orr r2, r0, #0x80
    strb lr, [r1, #4]
    str lr, [r1, #0x14]
    mov ip, ip, lsr #0x1f
    strb ip, [r1, #7]
    ldr r0, =0x400010e
    strh r2, [r3]
    mov r1, #0xc0
    strh r1, [r0]
    ldmia sp!, {r4, pc}
_L204f748:
    ldrb r0, [r1, #9]
    cmp r0, #4
    addlo r0, r0, #1
    strlob r0, [r1, #9]
    ldmlofd sp!, {r4, pc}
    ldr r3, =0x4000208
    ldr r0, =0x2fe0000
    ldrh r1, [r3]
    mov r1, #0
    add r0, r0, #0x3000
    strh r1, [r3]
    ldr r2, [r0, #0xff8]
    mov r1, #1
    orr r2, r2, #0x80
    str r2, [r0, #0xff8]
    ldrh r0, [r3]
    strh r1, [r3]
    ldmia sp!, {r4, pc}
}
// rom: 0x204f7ac func_0204f7ac
// Per-frame wireless poll: snapshot the four halfwords at data_02171e3c, record status bit 6, and when
// the snapshot says 0xfefe with the frame counter (f18) past 11 swap the double-buffered tables and
// set the DTCM flag under IME-off.  Then feed the next table halfword to the register at +10, advance
// the f14 / f18 counters (f14 clamps at 13, f18 at 12), store the snapshot into the current row column
// and re-arm the timer register when still running.
// The register at +10 is written through a volatile pointer, which makes mwcc reload f14 afterwards.
union WSnap { unsigned long long q; u16 h[4]; };
void func_0204f7ac(void)
{
    u32 zero = 0;
    WSnap snap;
    u8* wm = (u8*)GetWirelessSession();
    int i;
    if (*(u32*)(wm + 0x1c9c) != 0)
        return;
    snap.q = *(unsigned long long*)data_02171e3c;
    data_0216fb38.f7 = (u8)(((u32)data_02171e3c[4] << 25) >> 31);
    if (snap.h[0] == 0xfefe && (s32)data_0216fb38.f18 > 11) {
        void* t;
        data_0216fb38.f18 = 0xffffffff;
        t = data_0216fb38.f28;
        data_0216fb38.f28 = data_0216fb38.f24;
        data_0216fb38.f24 = t;
        if (data_0216fb38.f4 != 0) {
            t = data_0216fb38.f20;
            data_0216fb38.f20 = data_0216fb38.f1c;
            data_0216fb38.f1c = t;
            data_0216fb38.f4 = 0;
            data_0216fb38.f14 = 0;
        }
        {
            u8* dtcm = (u8*)0x02fe0000;
            *(volatile u16*)0x04000208;
            *(volatile u16*)0x04000208 = 0;
            *(volatile u32*)(dtcm + 0x3ff8) |= 0x80;
            *(volatile u16*)0x04000208;
            *(volatile u16*)0x04000208 = 1;
        }
    }
    if ((s32)data_0216fb38.f14 <= 11)
        ((volatile u16*)data_02171e3c)[5] = ((u16*)data_0216fb38.f20)[data_0216fb38.f14];
    if ((s32)data_0216fb38.f14 < 13)
        data_0216fb38.f14++;
    if ((s32)data_0216fb38.f18 >= 0) {
        for (i = 0; i < 4; i++)
            *(u16*)((u8*)data_0216fb38.f24 + ((i * 28) & ~1) + data_0216fb38.f18 * 2) = snap.h[i];
        if ((s32)data_0216fb38.f18 == 11)
            data_0216fb38.f5 = 1;
    }
    if ((s32)data_0216fb38.f18 < 12)
        data_0216fb38.f18++;
    if (data_0216fb38.f0 != 0)
        *(volatile u16*)0x0400010e = 0;
    if ((s32)data_0216fb38.f14 < 13 && data_0216fb38.f0 != 0) {
        *(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04) |= 0x80;
        *(volatile u16*)0x0400010e = 0xc0;
    }
    data_0216fb38.f9 = 0;
}

// rom: 0x204f978 func_0204f978
void func_0204f978(void)
{
    MIi_CpuClear16(0, g_02134d30, 0xa0);
}

// rom: 0x204f994 func_0204f994
u8 func_0204f994(int a, int b, int c)
{
    Rec* rec = g_02134d30;
    u8 i = 0;
    for (; rec < g_02134d30 + 8; rec++, i++) {
        if (rec->obj == 0) {
            u8* o = F_02076858(a, b, c);
            if (o != 0) {
                MIi_CpuClear16(0, rec, 0x14);
                rec->obj = o;
                *(Rec**)(o + 0x60) = rec;
                return i;
            }
        }
    }
    return 0xff;
}

// rom: 0x204fa20 func_0204fa20
void func_0204fa20(int i)
{
    if (g_02134d30[i].obj != 0)
        Ent_Free(g_02134d30[i].obj);
    MIi_CpuClear16(0, &g_02134d30[i], 0x14);
}

// rom: 0x204fa60 func_0204fa60
void func_0204fa60(u8* obj, u16 v)
{
    u16* p = *(u16**)(obj + 0x60);
    if (p != 0)
        *p = v;
}

// rom: 0x204fa70 func_0204fa70
void func_0204fa70(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 16) = value; }

// rom: 0x204fa78 func_0204fa78
int func_0204fa78(ScrAct* s)
{
    if (s->f10 == 0 || *s->f10 == 0xffff)
        return 1;
    if (s->f8 != 0) {
        s->f8--;
        return 0;
    }
    while (data_021049e4[*s->f10](s) != 0)
        ;
    return 0;
}

// rom: 0x204fae4 func_0204fae4
unsigned int func_0204fae4(void)
{ return 0; }

// rom: 0x204faec func_0204faec
int func_0204faec(ScrAct* s)
{
    s->f4 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fb08 func_0204fb08
int func_0204fb08(ScrAct* s)
{
    s->f0 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fb24 func_0204fb24
int func_0204fb24(ScrAct* s)
{
    u16* c;
    Calls_fn_02015af8(s->f10[1]);
    g_0217D384.f3.v = 1;
    c = s->f10;
    g_0217D384.f4.v = (u8)c[2];
    s->f10 = c + 3;
    return 0;
}

// rom: 0x204fb80 func_0204fb80
int func_0204fb80(ScrAct* s)
{
    a5_sound((s->f10[1] << 16) | s->f10[2]);
    s->f10 += 3;
    return 1;
}

// rom: 0x204fbb0 func_0204fbb0
int func_0204fbb0(ScrAct* s)
{
    u16* c;
    s->f4 = 3;
    c = s->f10;
    s->f5 = c[1];
    s->fc[0x2b] = c[2];
    s->f6 = s->fc[0x2b];
    *(u32*)(s->fc + 0xc) = s->f10[3];
    s->f10 += 4;
    return 0;
}

// rom: 0x204fbfc func_0204fbfc
int func_0204fbfc(ScrAct* s)
{
    if (s->f2 == 0)
        s->f10 += 1;
    return 0;
}

// rom: 0x204fc18 func_0204fc18
int func_0204fc18(ScrAct* s)
{
    s->f8 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fc34 func_0204fc34
int func_0204fc34(ScrAct* s)
{
    if (En_sharedState & g_entSlots[s->f10[1]])
        s->f10 += 2;
    return 0;
}

// rom: 0x204fc6c func_0204fc6c
int func_0204fc6c(ScrAct* s)
{
    En_sharedState |= g_entSlots[s->f10[1]];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fca8 func_0204fca8
int func_0204fca8(ScrAct* s)
{
    func_0204fa70(s, (s->f10[1] << 16) | s->f10[2]);
    return 0;
}

// rom: 0x204fcc8 func_0204fcc8
int func_0204fcc8(ScrAct* s)
{
    s->fc[0x2a] = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fcec func_0204fcec
unsigned int func_0204fcec(void)
{ return 0; }

// rom: 0x204fcf4 func_0204fcf4
int func_0204fcf4(ScrAct* s)
{
    u32 v = (u8)(*(u8*)REGW(0x217d384, 0x217d364, 0x217d444) & 0x7f);
    if (v == 0 || v == 6)
        s->f10 += 1;
    return 0;
}

// rom: 0x204fd20 func_0204fd20
int func_0204fd20(ScrAct* s)
{
    func_02049eb8(s);
    s->f10 += 1;
    return 0;
}

// rom: 0x204fd40 func_0204fd40
void func_0204fd40(u8* p)
{
    u32 a = p[0x2b];
    if (a & 0x80)
        return;
    *(s32*)(p + 0x30) += *(s32*)(p + 0xc) * data_020d7e58[a * 8];
    *(s32*)(p + 0x34) -= *(s32*)(p + 0xc) * data_020d7e58[a * 8 + 0x40];

}

// rom: 0x204fd90 func_0204fd90
u16 func_0204fd90(Ent* e)
{
    s8* off = e->off;
    u32 x = (u16)(e->x + off[0] - g_cam.x);
    u32 y = (u16)(e->y + off[1] - g_cam.y);
    return ((x >> 4) & 0x3f) + ((y << 2) & 0xfc0);
}

// rom: 0x204fdf0 Ent_InheritDir
void Ent_InheritDir(void* a, void* b)
{
    L_02086078(a, b);
}

// rom: 0x204fdfc func_0204fdfc
// Built unoptimized: values stay in r4-r7, the s8 args are reloaded from their stack homes.
#pragma optimization_level 0
u8 func_0204fdfc(Ent* a, Ent* b, s8 dx, s8 dy)
{
    s16 x = b->x + dx;
    s16 y = b->y + dy;
    return ((u8 (*)(s16, s16, s16, s16))F_02086080)(a->x, a->y, x, y);
}
#pragma optimization_level reset

// rom: 0x204fe54 func_0204fe54
u32 func_0204fe54(EntL* e)
{
    if (!(e->f50 & 0x8000)) {
        u32 t = L_02083c8c(e->x, e->y - 4, 0x8000);
        if (t != 0) {
            if (t != 0x4a2) {
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 1;
            }
        } else {
            u32 t2 = L_02083c8c(e->x, e->y + 0x10, 0x4000);
            if (L_02083e54(t2) == 0x4009 || (t2 >= 0x109 && t2 <= 0x10c)) {
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 0;
            }
            e->c.lane = 1;
            e->c.shadow = e->c.lane;
            return 0;
        }
    }
    return 0;
}

// rom: 0x204ff68 func_0204ff68
u32 func_0204ff68(EntL* e)
{
    if (!(e->f50 & 0x8000)) {
        int t;
        if (L_02083c8c(e->x, e->y - 4, 0x8000) != 0) {
            e->c.lane = 2;
            e->c.shadow = e->c.lane;
            return 1;
        }
        if (g_0212c7c8[1] == 5) {
            t = L_02083c8c(e->x, e->y, e->f50);
            if (t == 0x264 || t == 0x273) {
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 1;
            }
            switch ((int)L_02083c8c(e->x, e->y - 4, e->f50)) {
            case 0x210: case 0x21f: case 0x2e2: case 0x3cf: case 0x3d8: case 0x40b: case 0x414:
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 1;
            }
            e->c.lane = 1;
            e->c.shadow = e->c.lane;
            return 0;
        }
        switch ((int)L_02083c8c(e->x, e->y - 4, e->f50)) {
        case 0x210: case 0x21f: case 0x264: case 0x273: case 0x2e2: case 0x3cf: case 0x3d8: case 0x40b: case 0x414:
            e->c.lane = 2;
            e->c.shadow = e->c.lane;
            return 1;
        }
        e->c.lane = 1;
        e->c.shadow = e->c.lane;
        return 0;
    }
    return 0;
}

// rom: 0x2050200 func_02050200
u8 func_02050200(Ob* o)
{
    u8 v = En_table[o->f0a].f0d;
    u8 d;
    if (v == 0xff)
        return o->f2a;
    d = (v & 0x1c) >> 2;
    if (d & 1) {
        u8 cur = o->f2a;
        if (((d + 1 - cur) & 4) == 0)
            return cur;
    }
    o->f1c.b = d > 4;
    o->f2a = d & 6;
    return d & 6;
}

// rom: 0x2050280 func_02050280
u8 func_02050280(Ob* o)
{
    u8 c = o->f2b;
    u8 n = o->f2a;
    if (!(c & 0x80)) {
        s32 d = (c & 0x1c) >> 2;
        if ((d & 1) && ((d - n + 1) & 4) == 0)
            return n;
        n = (c >> 2) & 0x7e;
        o->f2a = n;
        if (n <= 4)
            *(u32*)&o->f1c &= ~4;
        else
            *(u32*)&o->f1c |= 4;
    }
    return n;
}

// rom: 0x20502e0 func_020502e0
s16 func_020502e0(s16 a, s16 b)
{
    return (s16)((a * b) / 256);
}

// rom: 0x20502f8 func_020502f8
s16 func_020502f8(s32 a, s32 b)
{
    if (b == 0)
        return 0;
    return (s16)a5_alloc(a << 8, b);
}

// rom: 0x205031c Ent_RecalcBox
void Ent_RecalcBox(u8* src, u8* dst)
{
    *(u32*)(dst + 0x30) = *(u32*)(src + 0x30);
    *(u32*)(dst + 0x34) = *(u32*)(src + 0x34);
    *(u32*)(dst + 0x38) = *(u32*)(src + 0x38);
    *(u16*)(dst + 0x50) = *(u16*)(src + 0x50);
    dst[0x52] = src[0x52];
    L_0208ae78(dst);
}
}