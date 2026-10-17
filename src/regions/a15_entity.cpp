// Carved unit 0x0206A0E4..0x0206AB6C: the EntB handlers (enter / tick / start / enter2) and
// EntB_Spawn, the spawner EntB_Enter2 calls. The handler table at 0x020DA888
// (src/data/w3_data_02.cpp) points at them by their dsd names, so every function here has C
// linkage. The rest of the 0x02069740..0x0206BA64 behaviour cluster is in
// src/regions/w7_a15_entity_x.cpp. ARM->Thumb call sites are the ROM's `blx` words
// (`dcd 0xFA......`): mwldarm does not turn `bl` into `blx` for Thumb targets defined by the dsd
// gap objects.
//
// One 0x94-byte object (`Ent`, see a15_entity.h) is advanced by a state byte at +0x14 that
// selects a handler out of a per-class table; the handler bumps the state and rewrites the
// packed control word at +0x1C (a bitfield container, hence the constant bic/orr pairs), then
// calls one of two update entry points -- 0x020859E0 "load" with a per-state second argument,
// or 0x02085980 "tick" -- and finally 0x0204BE88 ("run the state table") once the global flag
// at 0x021349C8 says the object may advance.
//
// The class table lives at 0x0212CEB0: 148-byte records, four of them, and the same stride
// shows up as a 148-byte multiply all over the block.  0x0212C7C8 holds the live count.
#define EXTERN_C_DECL extern "C"

#include "a15_entity.h"
 #include "../region.h"

// --- callees (dsd names) ------------------------------------------------------------------
EXTERN_C_DECL void  func_0204fd40(Ent*);                    // 0x0204FD40
EXTERN_C_DECL void  Ent_RecalcBox(Ent*, Ent*);              // 0x0205031C
EXTERN_C_DECL void  func_02050390(Ent*, Ent*, s32, s32);    // 0x02050390
EXTERN_C_DECL void  func_02021c28(s32, u16, u16);           // 0x02021C28
EXTERN_C_DECL Ent*  F_02076858(s32, s32, s32);              // 0x02076858
EXTERN_C_DECL void  func_0205747c(s32, s32);                // 0x0205747C
EXTERN_C_DECL void  F_02081088(Ent*, u16);                  // 0x02081088
EXTERN_C_DECL void  EntB_Spawn(Ent* e);                     // 0x0206A964, defined below

// --- literal-pool data (the asm bodies reach each through `ldr rX,=sym`) --------------------
EXTERN_C_DECL const u8   data_020da848[];   // 0x020DA848
EXTERN_C_DECL const u16  data_020da84c[];   // 0x020DA84C
EXTERN_C_DECL const u16  data_020da858[];   // 0x020DA858
EXTERN_C_DECL const u16  data_020da85e[];   // 0x020DA85E
EXTERN_C_DECL const s8   data_020da86a[];   // 0x020DA86A
EXTERN_C_DECL const s8   data_020da872[];   // 0x020DA872
EXTERN_C_DECL const s8   data_020da87c[];   // 0x020DA87C
EXTERN_C_DECL const s16  data_020da89c[];   // 0x020DA89C
EXTERN_C_DECL const u16  data_020da8d4[];   // 0x020DA8D4
EXTERN_C_DECL u8         En_table[];        // 0x0212CEB0 (148-byte class records)
EXTERN_C_DECL void  Ent_PlaySfx(s32);
EXTERN_C_DECL void  L_020847c8(Ent*);
EXTERN_C_DECL void  lbl_0208af0c(Ent*);
EXTERN_C_DECL u32   L_020856cc(Ent*, s32);
EXTERN_C_DECL void  L_02085f98(Ent*, s32);
EXTERN_C_DECL u32   Rand32(void);

// rom: 0x0206a0e4 EntB_Enter
extern "C" asm void EntB_Enter(Ent* e)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r4, r0
    ldrb r1, [r4, #0x5e]
    ldr r2, [r4, #0x1c]
    ldrb r0, [r4, #0xa]
    bic r2, r2, #3
    orr r3, r2, #1
    bic r1, r1, #3
    orr r1, r1, #3
    cmp r0, #0
    bic r0, r3, #0x30
    strb r1, [r4, #0x5e]
    orreq r0, r0, #0x20
    ldrb r1, [r4, #0x2b]
    ldrb r7, [r4, #0xa]
    orrne r0, r0, #0x30
    str r3, [r4, #0x1c]
    mov r2, #0
    str r0, [r4, #0x1c]
    eor r6, r1, #0x10
    and r1, r6, #0xff
    ldr r0, =REGW(0x212c648, 0x0212c628, 0x0212c708)
    strb r2, [r4, #0xb]
    mov r1, r1, asr #2
    add r2, r1, r7, lsl #3
    add r3, r2, #1
    ldrsh r10, [r4, #0x32]
    ldrh sb, [r0, #0x18]
    ldrh r8, [r0, #0x1a]
    add r5, r7, #1
    mov r0, r5, lsl #0x13
    add r1, r10, r0, asr #16
    strh r1, [r4, #0x32]
    ldrsh r11, [r4, #0x36]
    mov r1, #1
    ldr ip, =data_020da89c
    add r0, r11, r0, asr #16
    strh r0, [r4, #0x36]
    sub r0, r11, r8
    mov r8, r0, asr #4
    mov r0, r3, lsl #1
    sub sb, r10, sb
    ldrsh r10, [ip, r0]
    mov r0, r8, lsl #6
    orr r0, r0, sb, asr #4
    mov r11, #0x10
    ldr r3, =data_020da858
    mov r5, r7, lsl #1
    ldrh r5, [r3, r5]
    mov r2, r2, lsl #1
    ldrsh r3, [ip, r2]
    ldrsh lr, [r4, #0x32]
    ldrsh r2, [r4, #0x36]
    mov r0, r0, lsl #0x10
    add r3, lr, r3
    add r2, r2, r10
    str r5, [r4, #0xc]
    mov r5, r0, lsr #0x10
    strb r6, [r4, #0x2b]
    strh r3, [r4, #0x68]
    strh r2, [r4, #0x6a]
    strb r1, [r4, #0x14]
    strb r11, [r4, #0x18]
    cmp r7, #0
    mov r0, r4
    beq _L206a1f4
    mov r1, #0
    b _L206a1f4
_L206a1f4:
    dcd REGW(0xfa006df9, 0xfa006df1, 0xfa006de0)
    ldrb r2, [r4, #0xa]
    ldr r1, =data_020da84c
    mov r0, r4
    mov r2, r2, lsl #1
    ldrh r1, [r1, r2]
    bl F_02081088
    ldrh r2, [r4, #0x50]
    mov r0, r2, asr #0xe
    cmp r0, #2
    ldrb r0, [r4, #0xa]
    beq _L206a4e0
    cmp r0, #0
    beq _L206a240
    cmp r0, #1
    beq _L206a298
    cmp r0, #2
    beq _L206a368
    b _L206a79c
_L206a240:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x32
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x33
    bl func_02021c28
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x34
    bl func_02021c28
    add r0, r5, #0x41
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x35
_L206a294:
    b _L206a798
_L206a298:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x36
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x37
    bl func_02021c28
    add r0, r5, #2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x38
    bl func_02021c28
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x39
    bl func_02021c28
    mov r0, #0x3a
    add r1, r5, #0x41
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x3b
    add r1, r5, #0x42
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x3c
    add r1, r5, #0x80
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x3d
    add r1, r5, #0x81
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    add r0, r5, #0x82
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    ldrh r2, [r4, #0x50]
    mov r0, #0x3e
    b _L206a294
_L206a368:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x3f
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x40
    bl func_02021c28
    add r0, r5, #2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x41
    bl func_02021c28
    add r0, r5, #3
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x42
    bl func_02021c28
    mov r0, #0x43
    add r1, r5, #0x40
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x44
    add r1, r5, #0x41
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x45
    add r1, r5, #0x42
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x46
    add r1, r5, #0x43
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x47
    add r1, r5, #0x80
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x48
    add r1, r5, #0x81
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x49
    add r1, r5, #0x82
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x4a
    add r1, r5, #0x83
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x4b
    add r1, r5, #0xc0
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    add r0, r5, #0xc1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x4c
    bl func_02021c28
    add r0, r5, #0xc2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x4d
    bl func_02021c28
    add r0, r5, #0xc3
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x4e
    b _L206a294
_L206a4e0:
    cmp r0, #0
    beq _L206a4fc
    cmp r0, #1
    beq _L206a554
    cmp r0, #2
    beq _L206a624
    b _L206a79c
_L206a4fc:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x5b
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x5c
    bl func_02021c28
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x5d
    bl func_02021c28
    add r0, r5, #0x41
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x5e
    b _L206a294
_L206a554:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x5f
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x60
    bl func_02021c28
    add r0, r5, #2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x61
    bl func_02021c28
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x62
    bl func_02021c28
    mov r0, #0x63
    add r1, r5, #0x41
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x64
    add r1, r5, #0x42
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x65
    add r1, r5, #0x80
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x66
    add r1, r5, #0x81
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    add r0, r5, #0x82
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    ldrh r2, [r4, #0x50]
    mov r0, #0x67
    b _L206a294
_L206a624:
    mov r0, r5, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, #0x68
    bl func_02021c28
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x69
    bl func_02021c28
    add r0, r5, #2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x6a
    bl func_02021c28
    add r0, r5, #3
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x6b
    bl func_02021c28
    mov r0, #0x6c
    add r1, r5, #0x40
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x6d
    add r1, r5, #0x41
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x6e
    add r1, r5, #0x42
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x6f
    add r1, r5, #0x43
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x70
    add r1, r5, #0x80
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x71
    add r1, r5, #0x81
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x72
    add r1, r5, #0x82
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x73
    add r1, r5, #0x83
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    mov r0, #0x74
    add r1, r5, #0xc0
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ldrh r2, [r4, #0x50]
    bl func_02021c28
    add r0, r5, #0xc1
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x75
    bl func_02021c28
    add r0, r5, #0xc2
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x76
    bl func_02021c28
    add r0, r5, #0xc3
    mov r0, r0, lsl #0x10
    ldrh r2, [r4, #0x50]
    mov r1, r0, lsr #0x10
    mov r0, #0x77
_L206a798:
    bl func_02021c28
_L206a79c:
    mov r0, #0xb
    dcd REGW(0xfa006df6, 0xfa006dee, 0xfa006ddd)
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0206a7b8 EntB_Tick
extern "C" void EntB_Tick(Ent* e) {
    func_0204fd40(e);
    e->f38.w = e->f38.w - 0x8000;
    e->f18 = e->f18 - 1;
    if (e->f18 != 0)
        return;
    u8 st = 2;
    e->f14 = st;
    e->f32 = e->f68.u.a;
    e->f36 = e->f68.u.b;
    e->f38.h.hi = st - 18;
    Ent* p = F_02076858(15, (u8)(e->f0A + 8), 0);
    if (p != 0)
        Ent_RecalcBox(e, p);
}

// rom: 0x0206a830 EntB_Start
extern "C" void EntB_Start(Ent* e)
{
    u8 k;
    if (e->f0B == 0)
        return;
    if (e->f17 & 1)
        En_table[0x39] = 1;
    if (e->f17 & 2)
        En_table[0x39 + 0x94] = 1;
    if (e->f17 & 4)
        En_table[0x39 + 0x94 * 2] = 1;
    if (e->f17 & 8)
        En_table[0x39 + 0x94 * 3] = 1;
    k = e->f0A;
    e->f14 = 3;
    e->f0C = data_020da85e[k];
    e->f2B ^= 0x10;
    e->f10 = 0xc000;
    e->f2E = data_020da848[k];
    Ent_PlaySfx(0xc);
}

// rom: 0x0206a8e4 EntB_Enter2
extern "C" void EntB_Enter2(Ent* e)
{
    L_020847c8(e);
    lbl_0208af0c(e);
    if (!(e->f50 & 0x8000)) {
        e->f1C.f5 = 1;
        e->f1C.f3 = e->f1C.f5;
    }
    if (L_020856cc(e, 0x1000))
        return;
    e->f14 = 4;
    e->f1C.f0 = 0;
    EntB_Spawn(e);
    func_0205747c(0x1e, e->f0A);
}

// rom: 0x0206a964 EntB_Spawn
extern "C" void EntB_Spawn(Ent* e)
{
    s32 zero = 0;
    const s8* tbl;
    s16 n;
    Ent* p;
    switch (e->f0A) {
    case 0:
        p = F_02076858(15, 14, zero);
        if (p)
            Ent_RecalcBox(e, p);
        n = 3;
        tbl = data_020da86a;
        L_02085f98(e, 0x6b);
        break;
    case 1:
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero, 0x80000);
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero, zero - 0x80000);
        n = 4;
        tbl = data_020da872;
        L_02085f98(e, 0x6c);
        break;
    case 2:
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero - 0x100000, zero - 0x100000);
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero - 0x100000, 0x100000);
        p = F_02076858(15, 14, 0);
        if (p)
            func_02050390(e, p, 0x100000, -0x100000);
        p = F_02076858(15, 14, 0);
        if (p)
            func_02050390(e, p, 0x100000, 0x100000);
        n = 5;
        tbl = data_020da87c;
        L_02085f98(e, 0x6d);
        break;
    }
    for (; n >= 0; n--) {
        p = F_02076858(zero, (u8)data_020da8d4[Rand32() & 0x1f], 1);
        if (p) {
            p->f2B = (Rand32() & 0x1f) | 0x80;
            func_02050390(e, p, tbl[n * 2] << 16, tbl[n * 2 + 1] << 16);
        }
    }
}
