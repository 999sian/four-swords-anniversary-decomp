// Slice c of the main-mode-5 cluster: 0x02079370, 0x02079B74, 0x02079C24, 0x02079CC0,
// 0x02079DCC.  These are the per-frame update of the file-select screen, the wireless
// scan / retry pair, the "leave main mode 5" teardown, and the 14-case presentation
// state machine that drives the screen.
//
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "../region.h"

extern "C" void _Z15FileIcon_Createiiii(...);

extern "C" void L_020845b0(...);

extern "C" void Scroll_Update(...);

extern "C" void func_02078c80(...);

extern "C" int Wireless_StartScan(void);
extern "C" void Actor_SpawnSlot58(...);

extern "C" void Msg_ClearBank(...);

extern "C" void Wireless_RetryTick(void);
extern "C" void a5_sound(...);

extern "C" void F_02076858(...);

extern "C" void G2x_SetBlendAlpha_(...);

extern "C" void func_02078394(...);

extern "C" void func_02028fe8(...);

extern "C" void func_0205b6f0(...);

extern "C" void func_0202a60c(...);

extern "C" void func_0204bbb8(...);

extern "C" void func_0204bb9c(...);

extern "C" void func_0202809c(...);

extern "C" void Actor_ClearSlotFlags(...);

extern "C" void func_020827a8(...);

extern "C" void func_0207ad60(...);

extern "C" void func_020830ec(...);

extern "C" void func_0202903c(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void func_0207aeec(...);

extern "C" void func_02082ee0(...);

extern "C" void func_0207822c(...);

// ---- externals not declared in mm5.h -------------------------------------------------
extern "C" u8  MM5_NAME[];     // 0x0212C9A8  name-entry state block
extern "C" void func_02076858(int, int, int);                // 0x02076858  (objectId, param, value)

extern "C" void func_0207822C(int, int);                     // 0x0207822C
extern "C" void func_0208093C(void);                         // 0x0208093C


// mm5.h guesses a few arities / return types wrongly for the callees this slice uses, and
// mwcc will not let a C++ cast repair a function-pointer type, so those few symbols are
// redeclared here under an `_x` name.  Only the ROM address matters for codegen.
extern "C" int  func_02028FE8_x(void);                      // 0x02028FE8
extern "C" int  func_0205B6F0_x(void);                      // 0x0205B6F0                       // 0x02028FE8
extern "C" void func_02079068(void);                         // 0x02079068
extern "C" void func_020783D8_x(int, int, int);             // 0x020783D8
extern "C" int  func_020506D8_x(int, int);                  // 0x020506D8
extern "C" void func_020130D0_x(int, int, int, int);        // 0x020130D0
// mm5.h types a few of these as pointer *variables*; the ROM uses each of them as a direct
// base address, so they are redeclared here with the shape the disassembly shows.
extern "C" u16  MM5_BG[];      // 0x021349C0  BG/tile descriptor block (u16 array)
extern "C" u8 MM5_UI[]; // 0x02171D58 UI/widget block
extern "C" u8   MM5_NAMES[];   // 0x02116720  tile-bank name table
extern "C" u8   MM5_FA0[];     // 0x02150FA0  second tile page
extern "C" u16 MM5_SCR[]; // 0x021355A0 scroll register shadow
extern "C" u8   MM5_BGB[];    // 0x021349C0  same block, byte view
extern "C" u32  MM5_REC32[];   // 0x0212C7C8  per-file record array, word view
#define MM5_SCR2 (*(u16*)0x05000000) // second scroll register shadow
// volatile so the compiler cannot CSE the two ctx->0xCB0 reads into one (the ROM reloads)
#define REC_SET(i, v) (*(volatile u8*)(MM5_REC32 + (i)) = (v))
extern "C" int Wireless_StartScan(void);

// ---- views of the globals this slice indexes -----------------------------------------
#define CTX_SEL() (((u8*)GetGlobalContext())[0xCB0])   // global context + 0xCB0
#define BG_D   MM5_BG
#define PHASE  g_0212C4DC                               // 0x0212C4DC main-mode-5 phase byte
#define FLAGS0 MM5_REC32[10]                           // 0x0212C7F0 == fileRecords + 0x28
#define UI_REC (*(u32*)(MM5_UI + 16))                  // 0x02171D58 + 0x10
#define UI_A   (*(u32*)(MM5_UI +  8))                  // 0x02171D58 + 0x08
#define NEXT(state) ((*g_0212C564), CTX_SEL() = (state))

// ------------------------------------------------------------------------------------------
// 0x02079370 -- the per-frame update of the file-select screen.
// ------------------------------------------------------------------------------------------
// rom: 0x02079370 Name5_Update
asm void Name5_Update(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r8, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    ldr r5, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    ldr r7, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    ldr r6, =g_mode500
    ldr r4, =REGW(0x021349c0, 0x021349a0, 0x02134a80)
    mov sb, #0
    bl func_02028fe8
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    bl func_02029650
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L2079420
    ldrb r2, [r7]
    mov r1, sb
    cmp r2, #0
    ble _L207940c
    ldr r0, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
    mov r10, #8
    mov ip, r4
    mov r3, #0x34
_L20793cc:
    mla r11, r1, r3, r0
    ldr r11, [r11, #0xa4]
    cmp r11, #1
    bne _L2079400
    str r10, [ip, #0x20]
    bl func_02079008
    bl func_0207ad60
    ldr r0, =REGW(0x0212c564, 0x0212c544, 0x0212c624)
    ldr r0, [r0]
    blx r0
    dcd REGW(0xfa00273c, 0xfa002734, 0xfa002723) // blx func_020830ec
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079400:
    add r1, r1, #1
    cmp r1, r2
    blt _L20793cc
_L207940c:
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldrb r0, [r0]
    cmp r0, #0
    bne _L2079420
    bl func_02079068
_L2079420:
    ldr r0, =REGW(0x0212c58c, 0x0212c56c, 0x0212c64c)
    ldrh r0, [r0]
    tst r0, #8
    beq _L207947c
    mov r0, #0x3e
    bl a5_sound
    ldr r0, =0x901
    mov r2, sb
    mov r1, #6
    bl _Z15FileIcon_Createiiii
    bl func_0207ad60
    ldr r0, =REGW(0x0212c564, 0x0212c544, 0x0212c624)
    ldr r0, [r0]
    blx r0
    dcd REGW(0xfa002723, 0xfa00271b, 0xfa00270a) // blx func_020830ec
    bl func_0202903c
    mov r0, #9
    strb r0, [r6]
    strb sb, [r5]
    bl GetGlobalContext
    ldrb r0, [r0, #0xcb0]
    bl func_02078A90
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L207947c:
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldrb r2, [r0]
    ldr r0, [r8, r2, lsl #3]
    tst r0, #0x100000
    bne _L20794c4
    tst r0, #0x40000
    mov r10, #3
    ldr r1, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    beq _L20794c4
    orr r0, r0, #0x100000
    strh sb, [r4, #4]
    mov r3, #8
    strb sb, [r1]
    strh r10, [r4, #6]
    strb r3, [r6]
    str r0, [r8, r2, lsl #3]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20794c4:
    tst r0, #0x200000
    mov r10, #6
    bne _L2079508
    tst r0, #0x80000
    mov r1, #3
    ldr r3, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L2079508
    ldr r0, [r3, r2, lsl #3]
    strh sb, [r4, #4]
    orr r0, r0, #0x200000
    mov r7, #8
    str r0, [r3, r2, lsl #3]
    strb sb, [r5]
    strh r1, [r4, #6]
    strb r7, [r6]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079508:
    tst r0, #0x10000
    bne _L2079548
    tst r0, #0x2000
    mov r3, #8
    ldr r1, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L2079548
    ldr r0, [r1, r2, lsl #3]
    strh sb, [r4, #4]
    orr r0, r0, #0x10000
    mov r7, #4
    str r0, [r1, r2, lsl #3]
    strb sb, [r5]
    strh r7, [r4, #6]
    strb r3, [r6]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079548:
    tst r0, #0x20000
    bne _L2079588
    tst r0, #0x4000
    mov r3, #8
    ldr r1, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L2079588
    ldr r0, [r1, r2, lsl #3]
    strh sb, [r4, #4]
    orr r0, r0, #0x20000
    mov r7, #4
    str r0, [r1, r2, lsl #3]
    strb sb, [r5]
    strh r7, [r4, #6]
    strb r3, [r6]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079588:
    tst r0, #0x10
    bne _L20795c8
    tst r0, #1
    ldr r3, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    mov r1, #6
    beq _L20795c8
    ldr r0, [r3, r2, lsl #3]
    strh sb, [r4, #4]
    orr r0, r0, #0x10
    mov r7, #8
    str r0, [r3, r2, lsl #3]
    strb sb, [r5]
    strh r1, [r4, #6]
    strb r7, [r6]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20795c8:
    tst r0, #0x20
    bne _L2079608
    tst r0, #2
    mov r3, #8
    ldr r1, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L2079608
    ldr r0, [r1, r2, lsl #3]
    strh sb, [r4, #4]
    orr r0, r0, #0x20
    mov r7, #7
    str r0, [r1, r2, lsl #3]
    strb sb, [r5]
    strh r7, [r4, #6]
    strb r3, [r6]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079608:
    tst r0, #0x800
    mov r8, #1
    bne _L2079664
    tst r0, #0x400
    ldr r11, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L2079664
    bl func_0204bbb8
    bl func_0204bb9c
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    strh sb, [r4, #4]
    ldrb r2, [r0]
    strb sb, [r5]
    strh sb, [r4, #6]
    ldr r0, [r11, r2, lsl #3]
    strb r10, [r6]
    orr r1, r0, #0xc00
    str r1, [r11, r2, lsl #3]
    ldr r0, =0x6404000
    ldr r1, =REGW(0x02150fa0, 0x02150f80, 0x02151060)
    mov r2, #0x4000
    dcd REGW(0xfa002bd4, 0xfa002bcc, 0xfa002bbb) // blx L_020845b0
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2079664:
    tst r0, #0x8000
    bne _L20796c4
    tst r0, #0x1000
    ldr r11, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    beq _L20796c4
    bl func_0204bbb8
    bl func_0204bb9c
    ldr r1, =REGW(0x02150fa0, 0x02150f80, 0x02151060)
    mov r2, #7
    strh sb, [r4, #4]
    strb r2, [r6]
    ldr r0, =0x6404000
    add r1, r1, #0x4000
    mov r2, #0x4000
    strb sb, [r5]
    strh sb, [r4, #6]
    dcd REGW(0xfa002bc1, 0xfa002bb9, 0xfa002ba8) // blx L_020845b0
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldrb r1, [r0]
    ldr r0, [r11, r1, lsl #3]
    orr r0, r0, #0x9000
    str r0, [r11, r1, lsl #3]
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20796c4:
    ldr r0, [r4, #0x20]
    cmp r0, #0
    subne r0, r0, #1
    strne r0, [r4, #0x20]
    bne _L2079b10
    ldr r11, =REGW(0x02171d58, 0x02171d38, 0x02171e18)
    mvn r5, #0
    ldr r0, [r11, #0x10]
    cmp r0, r5
    beq _L207970c
    add r0, r0, #1
    str r0, [r11, #0x10]
    cmp r0, #0xc
    bne _L207970c
    bl GetGlobalContext
    ldrb r0, [r0, #0xcb0]
    bl func_02078A90
    str r5, [r11, #0x10]
_L207970c:
    bl GetGlobalContext
    add r0, r0, #0xc00
    ldr r1, =REGW(0x02171d58, 0x02171d38, 0x02171e18)
    ldrsb r11, [r0, #0xb0]
    ldr r0, [r1, #8]
    mvn r5, #0
    bl Scroll_Update
    cmp r0, #0
    beq _L20797b4
    ldr r0, =REGW(0x0212c58c, 0x0212c56c, 0x0212c64c)
    ldrh r0, [r0]
    ands r2, r0, #0x40
    beq _L207974c
    tst r0, #0x10
    movne r5, #1
    bne _L20797b4
_L207974c:
    ands r1, r0, #0x80
    beq _L2079760
    tst r0, #0x10
    movne r5, #3
    bne _L20797b4
_L2079760:
    cmp r1, #0
    beq _L2079774
    tst r0, #0x20
    movne r5, #5
    bne _L20797b4
_L2079774:
    cmp r2, #0
    beq _L2079788
    tst r0, #0x20
    movne r5, #7
    bne _L20797b4
_L2079788:
    cmp r2, #0
    movne r5, #0
    bne _L20797b4
    tst r0, #0x10
    movne r5, #2
    bne _L20797b4
    cmp r1, #0
    movne r5, #4
    bne _L20797b4
    tst r0, #0x20
    movne r5, #6
_L20797b4:
    bl GetGlobalContext
    ldrb r0, [r0, #0xcb0]
    cmp r0, #6
    addls pc, pc, r0, lsl #2
    b _L2079a3c
    b _L20797e4
    b _L2079834
    b _L20798d4
    b _L2079914
    b _L2079978
    b _L20799c8
    b _L2079a00
_L20797e4:
    cmp r5, #0
    beq _L20797fc
    cmp r5, #6
    cmpne r5, #7
    beq _L2079830
    b _L2079a3c
_L20797fc:
    ldr r0, [r7, #0x28]
    tst r0, #0x1000
    beq _L2079814
_L2079808:
    bl GetGlobalContext
    mov r1, #5
    b _L20799a8
_L2079814:
    ldrb r0, [r4, #0xa]
    cmp r0, #0
    beq _L207982c
_L2079820:
    bl GetGlobalContext
    strb r10, [r0, #0xcb0]
    b _L2079a3c
_L207982c:
    b _L2079a34
_L2079830:
    b _L2079a34
_L2079834:
    cmp r5, #6
    mov r8, #3
    addls pc, pc, r5, lsl #2
    b _L2079a3c
    b _L2079860
    b _L2079888
    b _L20798b4
    b _L20798d0
    b _L20798d0
    b _L2079a3c
    b _L2079864
_L2079860:
    b _L2079a34
_L2079864:
    ldr r0, [r7, #0x28]
    tst r0, #0x400
    beq _L207987c
_L2079870:
    bl GetGlobalContext
    mov r1, #4
    b _L20799a8
_L207987c:
    bl GetGlobalContext
    mov r1, #2
    b _L20799a8
_L2079888:
    ldr r0, [r7, #0x28]
    mov r5, #5
    tst r0, #0x1000
    beq _L20798a4
    bl GetGlobalContext
    strb r5, [r0, #0xcb0]
    b _L2079a3c
_L20798a4:
    ldrb r0, [r4, #0xa]
    cmp r0, #0
    beq _L2079a3c
    b _L2079820
_L20798b4:
    ldr r0, [r7, #0x28]
    tst r0, #0x1000
    beq _L20798c4
    b _L2079808
_L20798c4:
    bl GetGlobalContext
    strb sb, [r0, #0xcb0]
    b _L2079a3c
_L20798d0:
    b _L20798c4
_L20798d4:
    cmp r5, #0
    mov r10, #4
    mov r4, #3
    beq _L20798f4
    cmp r5, #1
    cmpne r5, #2
    beq _L2079900
    b _L2079a3c
_L20798f4:
    bl GetGlobalContext
    strb r4, [r0, #0xcb0]
    b _L2079a3c
_L2079900:
    ldr r0, [r7, #0x28]
    tst r0, #0x400
    beq _L2079910
    b _L2079820
_L2079910:
    b _L2079a34
_L2079914:
    cmp r5, #6
    addls pc, pc, r5, lsl #2
    b _L2079a3c
    b _L2079a3c
    b _L2079a3c
    b _L207993c
    b _L2079960
    b _L2079974
    b _L2079974
    b _L2079974
_L207993c:
    ldrb r0, [r4, #0xa]
    cmp r0, #0
    beq _L207994c
    b _L2079820
_L207994c:
    ldr r0, [r7, #0x28]
    tst r0, #0x400
    beq _L207995c
    b _L2079870
_L207995c:
    b _L2079a34
_L2079960:
    ldr r0, [r7, #0x28]
    tst r0, #0x400
    beq _L2079970
    b _L2079870
_L2079970:
    b _L2079a34
_L2079974:
    b _L207987c
_L2079978:
    cmp r5, #6
    addls pc, pc, r5, lsl #2
    b _L2079a3c
    b _L20799a0
    b _L20799b0
    b _L20799c0
    b _L20799c0
    b _L20799c0
    b _L2079a3c
    b _L20799c4
_L20799a0:
    bl GetGlobalContext
    mov r1, #3
_L20799a8:
    strb r1, [r0, #0xcb0]
    b _L2079a3c
_L20799b0:
    ldrb r0, [r4, #0xa]
    cmp r0, #0
    beq _L2079a3c
    b _L2079820
_L20799c0:
    b _L2079a34
_L20799c4:
    b _L207987c
_L20799c8:
    cmp r5, #0
    beq _L20799e4
    cmp r5, #4
    beq _L20799f8
    cmp r5, #6
    beq _L20799fc
    b _L2079a3c
_L20799e4:
    ldrb r0, [r4, #0xa]
    cmp r0, #0
    beq _L20799f4
    b _L2079820
_L20799f4:
    b _L20799a0
_L20799f8:
    b _L20798c4
_L20799fc:
    b _L2079a34
_L2079a00:
    cmp r5, #4
    mov r4, #5
    beq _L2079a20
    cmp r5, #5
    beq _L2079a34
    cmp r5, #6
    bne _L2079a3c
    b _L20799a0
_L2079a20:
    ldr r0, [r7, #0x28]
    tst r0, #0x1000
    beq _L2079a30
    b _L20798f4
_L2079a30:
    b _L20798c4
_L2079a34:
    bl GetGlobalContext
    strb r8, [r0, #0xcb0]
_L2079a3c:
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L2079a64
    ldr r0, [r7, #0x28]
    tst r0, #0x100
    bne _L2079a64
    bl GetGlobalContext
    strb sb, [r0, #0xcb0]
    b _L2079a8c
_L2079a64:
    bl GetGlobalContext
    ldrb r0, [r0, #0xcb0]
    cmp r11, r0
    beq _L2079a8c
    bl GetGlobalContext
    ldrb r0, [r0, #0xcb0]
    mov r1, #0
    bl func_02078c80
    mov r0, #0x3d
    bl a5_sound
_L2079a8c:
    ldr r0, =REGW(0x0212c58c, 0x0212c56c, 0x0212c64c)
    ldrh r0, [r0]
    tst r0, #1
    beq _L2079b0c
    ldr r0, =REGW(0x02171d58, 0x02171d38, 0x02171e18)
    ldrsb r0, [r0, #1]
    cmp r0, #0
    bne _L2079b0c
    ldr r0, =REGW(0x02134900, 0x021348e0, 0x021349c0)
    str sb, [r0]
    bl Wireless_StartScan
    cmp r0, #0
    bne _L2079b0c
    ldr r0, =0x80010000
    bl a5_sound
    mov r0, #0x3e
    bl a5_sound
    mov r0, #0x4d
    bl a5_sound
    ldr r1, =0x3fff
    ldr r0, =REGW(0x0212c75c, 0x0212c73c, 0x0212c81c)
    strh r1, [r0, #0x66]
    bl Actor_ClearSlotFlags
    ldr r0, =REGW(0x0212c648, 0x0212c628, 0x0212c708)
    mov r1, sb
    ldr r0, [r0]
    bl Actor_SpawnSlot58
    ldrb r1, [r6]
    mov r0, #5
    add r1, r1, #1
    strb r1, [r6]
    bl Msg_ClearBank
_L2079b0c:
    bl Wireless_RetryTick
_L2079b10:
    bl func_0207ad60
    ldr r0, =REGW(0x0212c564, 0x0212c544, 0x0212c624)
    ldr r0, [r0]
    blx r0
    dcd REGW(0xfa002571, 0xfa002569, 0xfa002558) // blx func_020830ec
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// ------------------------------------------------------------------------------------------
// 0x02079B74 -- kick off one wireless scan; returns the number of players found.
// ------------------------------------------------------------------------------------------
// The wireless retry state lives in the UI block at 0x02171D58: +1 active flag, +2 frame timer.
struct Mm5Ui { s8 b0; s8 active; s8 timer; };
extern "C" Mm5Ui data_02171d58;
extern "C" u32 g_0212c7c8[];
extern "C" u32 data_02134900;
// rom: 0x02079b74 Wireless_StartScan
extern "C" int Wireless_StartScan(void)
{
    int n = 0;
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)() == 0 && CTX_SEL() == 0 && !(g_0212c7c8[10] & 0x100)) {
        g_0212c7c8[10] |= 0x100;
        data_02134900 = 1;
        n = ((int (*)(int))func_0207aeec)(0);
        if (n == 0)
            return n;
        if ((unsigned)(n - 3) <= 1) {
            func_02082ee0(0xb);
        } else {
            func_0207822c(0xb, 0);
            data_02171d58.active = 1;
            data_02171d58.timer = 0x78;
            g_0212c7c8[10] &= ~0x100;
        }
    }
    return n;
}

// ------------------------------------------------------------------------------------------
// 0x02079C24 -- count the wireless retry timer down, restart the link when it runs out.
// ------------------------------------------------------------------------------------------
// rom: 0x02079c24 Wireless_RetryTick
extern "C" void Wireless_RetryTick(void)
{
    if (data_02171d58.active == 0)
        return;
    if (--data_02171d58.timer != 0)
        return;
    func_02078394();
    a5_sound(0x80010000);
    a5_sound(0x3e);
    a5_sound(0x4d);
    (&g_0212C75C)[0x33] = 0x3fff;
    Actor_ClearSlotFlags();
    Actor_SpawnSlot58(g_0212C648, 0);
    g_mode500++;
    Msg_ClearBank(5);
}

// ------------------------------------------------------------------------------------------
// 0x02079CC0 -- leave main mode 5 for another mode once the fade-out has finished.
// ------------------------------------------------------------------------------------------
extern "C" u8 g_layoutBlock[];
extern "C" void (*g_0212c564)(void);
extern "C" u8 data_021349c0[];
// rom: 0x02079cc0 MainMode_SwitchAway
void MainMode_SwitchAway(void)
{
    if (((int (*)(void))func_02028fe8)() == 0)
        return;
    func_02029650();
    if (((int (*)(void))func_0205b6f0)() != 0) {
        func_0202a60c();
        MM5_SCR2 = 0;
        g_021355A0 = 0;
        func_0204bbb8();
        func_0204bb9c();
        func_0202809c();
        Actor_ClearSlotFlags();
        MM5_SCR2 = 0;
        g_021355A0 = 0;
        ((u8*)g_0212c7c8)[1] = g_layoutBlock[CTX_SEL()];
        ((u8*)g_0212c7c8)[2] = CTX_SEL() == 0;
        if (((u8*)g_0212c7c8)[1] == 2 && data_021349c0[0xa] >= 1)
            func_02082ee0(3);
        else if (((u8*)g_0212c7c8)[1] == 5 || ((u8*)g_0212c7c8)[1] == 6)
            func_02082ee0(3);
        else
            func_02082ee0(2);
        if (g_mainMode != 3)
            func_020827a8(6);
    }
    func_0207ad60();
    g_0212c564();
    func_020830ec();
    func_0202903c();
}

// ------------------------------------------------------------------------------------------
// 0x02079DCC -- the 14-case presentation state machine (phases 0..13 of the file-select
// screen).  Every case ticks one or two frame counters in 0x021349C0 and, on overflow,
// fires a burst of object commands through func_02076858 before advancing PHASE.
// ------------------------------------------------------------------------------------------
// rom: 0x02079dcc Name5_PhaseMachine
asm void Name5_PhaseMachine(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r7, =REGW(0x021349c0, 0x021349a0, 0x02134a80)
    mov r4, #0x46
    mov r5, #0
    bl func_02028fe8
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    bl func_02029650
    ldr r0, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
    mov r6, #1
    str r6, [r0, #0x3c]
    bl func_02079068
    ldr r8, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    ldrb r0, [r8]
    cmp r0, #0xd
    addls pc, pc, r0, lsl #2
    b _L207a3a8
    b _L2079e48
    b _L2079eec
    b _L2079ef0
    b _L2079f14
    b _L2079f70
    b _L2079fc8
    b _L2079fe0
    b _L207a024
    b _L207a0a8
    b _L207a168
    b _L207a1fc
    b _L207a298
    b _L207a2ec
    b _L207a348
_L2079e48:
    ldrh r0, [r7, #4]
    cmp r0, #0
    bne _L2079e64
    ldr r0, =0x80020000
    bl a5_sound
    rsb r0, r6, #0x22c
    bl a5_sound
_L2079e64:
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldr r1, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    ldrb r0, [r0]
    ldr r0, [r1, r0, lsl #3]
    mov r1, #0x2000
    tst r0, #0x8000
    beq _L2079e88
    ldr r0, =0x1c7
    b _L2079e8c
_L2079e88:
    mov r0, #0x1c4
_L2079e8c:
    bl func_02078638
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #2
    strhih r5, [r7, #6]
    ldrhih r0, [r7, #4]
    addhi r0, r0, #1
    strhih r0, [r7, #4]
    ldrh r0, [r7, #4]
    cmp r0, #7
    bls _L207a3a8
    mov r2, r5
    mov r0, #0x46
    mov r1, #0x1a
    bl F_02076858
    ldr r0, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    strh r5, [r7, #4]
    ldrb r1, [r0]
    strh r5, [r7, #6]
_L2079ee0:
    add r1, r1, #1
_L2079ee4:
    strb r1, [r0]
    b _L207a3a8
_L2079eec:
    b _L2079ef0
_L2079ef0:
    ldrh r1, [r7, #4]
    add r1, r1, #1
    strh r1, [r7, #4]
    ldrh r1, [r7, #4]
    cmp r1, #0x1e
    addeq r0, r0, #1
    streqh r5, [r7, #4]
    streqb r0, [r8]
    b _L207a3a8
_L2079f14:
    ldrh r1, [r7, #4]
    add r1, r1, #1
    strh r1, [r7, #4]
    ldrh r1, [r7, #4]
    cmp r1, #0x1e
    bls _L207a3a8
    mov r1, #0x14
    strh r1, [r7, #4]
    ldrh r1, [r7, #6]
    cmp r1, #2
    strhih r5, [r7, #4]
    addhi r0, r0, #1
    strhih r5, [r7, #6]
    strhib r0, [r8]
    bhi _L207a3a8
    add r0, r1, #1
    strh r0, [r7, #6]
    ldrh r2, [r7, #6]
    mov r0, r4
    mov r1, #0x1b
    and r2, r2, #0xff
    bl F_02076858
    b _L207a3a8
_L2079f70:
    ldrh r1, [r7, #4]
    add r1, r1, #1
    strh r1, [r7, #4]
    ldrh r1, [r7, #4]
    cmp r1, #0xa
    bls _L207a3a8
    strh r5, [r7, #4]
    ldrh r1, [r7, #6]
    cmp r1, #2
    strhih r5, [r7, #4]
    addhi r0, r0, #1
    strhih r5, [r7, #6]
    strhib r0, [r8]
    bhi _L207a3a8
    add r0, r1, #1
    strh r0, [r7, #6]
    ldrh r2, [r7, #6]
    mov r0, r4
    mov r1, #0x1b
    and r2, r2, #0xff
    bl F_02076858
    b _L207a3a8
_L2079fc8:
    ldrh r1, [r7, #4]
    add r1, r1, #1
    strh r1, [r7, #4]
    ldrh r1, [r7, #4]
    cmp r1, #0x1e
    b _L207a010
_L2079fe0:
    ldrh r1, [r7, #4]
    add r1, r1, #1
    strh r1, [r7, #4]
    ldrh r1, [r7, #4]
    cmp r1, #8
    bls _L207a3a8
    ldrh r1, [r7, #6]
    add r1, r1, #1
    strh r1, [r7, #6]
    strh r5, [r7, #4]
    ldrh r1, [r7, #6]
    cmp r1, #5
_L207a010:
    strhih r5, [r7, #4]
    addhi r0, r0, #1
    strhih r5, [r7, #6]
    strhib r0, [r8]
    b _L207a3a8
_L207a024:
    ldrh r0, [r7, #4]
    add r0, r0, #1
    strh r0, [r7, #4]
    ldrh r0, [r7, #4]
    cmp r0, #8
    bls _L207a3a8
    mov r0, r4
    mov r2, r5
    mov r1, #0x1c
    bl F_02076858
    mov r0, r4
    mov r2, r5
    mov r1, #0x1f
    bl F_02076858
    mov r6, #0x1d
    mov r0, r4
    mov r1, r6
    mov r2, r5
    bl F_02076858
    mov r1, r6
    mov r0, r4
    mov r2, #3
    bl F_02076858
    mov r0, r4
    mov r1, #0x1e
    mov r2, r5
_L207a08c:
    bl F_02076858
    strh r5, [r7, #4]
    ldrb r0, [r8]
    strh r5, [r7, #6]
_L207a09c:
    add r0, r0, #1
    strb r0, [r8]
    b _L207a3a8
_L207a0a8:
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    mov r1, r0, lsr #0x1f
    rsb r0, r1, r0, lsl #29
    adds r0, r1, r0, ror #29
    bne _L207a0e0
    ldrh r0, [r7, #4]
    add r0, r0, #1
    strh r0, [r7, #4]
    ldrh r0, [r7, #4]
    cmp r0, #5
    strhih r5, [r7, #4]
_L207a0e0:
    mov r8, #0x1d
    mov r0, r4
    mov r1, r8
    mov r2, r5
    bl F_02076858
    ldrh r0, [r7, #6]
    cmp r0, #0x1e
    blo _L207a3a8
    mov r6, #1
    mov r0, r4
    mov r2, r6
    mov r1, #0x1c
    bl F_02076858
    mov r0, r4
    mov r2, r6
    mov r1, #0x1f
    bl F_02076858
    mov r0, r4
    mov r1, r8
    mov r2, r6
    bl F_02076858
    mov r1, r8
    mov r0, r4
    mov r2, #4
    bl F_02076858
    mov r0, r4
    mov r2, r6
    mov r1, #0x1e
    bl F_02076858
    strh r5, [r7, #4]
    strh r5, [r7, #6]
    ldr r0, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    ldrb r1, [r0]
    b _L2079ee0
_L207a168:
    mov sb, #0x1d
    mov r0, r4
    mov r1, sb
    mov r2, r5
    strh r5, [r7, #4]
    bl F_02076858
    mov r0, r4
    mov r1, sb
    mov r2, r6
    bl F_02076858
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #0x1e
    blo _L207a3a8
    mov r6, #2
    mov r0, r4
    mov r2, r6
    mov r1, #0x1c
    bl F_02076858
    mov r0, r4
    mov r2, r6
    mov r1, #0x1f
    bl F_02076858
    mov r0, r4
    mov r1, sb
    mov r2, r6
    bl F_02076858
    mov r1, sb
    mov r0, r4
    mov r2, #5
    bl F_02076858
    mov r0, r4
    mov r2, r6
    mov r1, #0x1e
    b _L207a08c
_L207a1fc:
    mov r8, #0x1d
    mov r2, r5
    mov r0, r4
    mov r1, r8
    strh r2, [r7, #4]
    bl F_02076858
    mov r0, r4
    mov r1, r8
    mov r2, r6
    bl F_02076858
    mov r0, r4
    mov r1, r8
    mov r2, #2
    bl F_02076858
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #0x1e
    bls _L207a3a8
    ldr r0, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldr r1, =REGW(0x0212c7f0, 0x0212c7d0, 0x0212c8b0)
    ldrb r0, [r0]
    ldr r0, [r1, r0, lsl #3]
    ands r0, r0, #0x8000
    bne _L207a26c
    add r0, r8, #0x1a8
    b _L207a278
_L207a26c:
    cmp r0, #0
    beq _L207a280
    mov r0, #0x1c8
_L207a278:
    mov r1, #0x2000
    bl func_02078638
_L207a280:
    ldr r0, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    strh r5, [r7, #4]
    ldrb r1, [r0]
    strh r5, [r7, #6]
    add r1, r1, #1
    b _L2079ee4
_L207a298:
    mov r1, #0x10
    str r1, [sp]
    ldrh r3, [r7, #6]
    ldr r0, =0x4000050
    mov r2, #0xe
    rsb r3, r3, #0x10
    bl G2x_SetBlendAlpha_
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #0x10
    blo _L207a3a8
    mov r2, r5
    mov r0, r4
    mov r1, #0x20
    bl F_02076858
    strh r5, [r7, #4]
    ldrb r0, [r8]
    strh r5, [r7, #6]
    b _L207a09c
_L207a2ec:
    mov r1, #0x10
    ldr r0, =0x4000050
    mov r3, r5
    mov r2, #0xe
    str r1, [sp]
    bl G2x_SetBlendAlpha_
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #0x3c
    blo _L207a3a8
    ldrb r0, [r8]
    strh r5, [r7, #4]
    strh r5, [r7, #6]
    add r0, r0, #1
    strb r0, [r8]
    bl func_0204bbb8
    bl func_0204bb9c
    mov r0, r6
    mov r1, r5
    bl func_0207822c
    b _L207a3a8
_L207a348:
    ldrh r0, [r7, #6]
    add r0, r0, #1
    strh r0, [r7, #6]
    ldrh r0, [r7, #6]
    cmp r0, #0xf0
    blo _L207a3a8
    bl func_02078394
    ldrb r0, [r7, #0xa]
    cmp r0, #0
    beq _L207a3a0
    mov r0, r4
    mov r2, r5
    mov r1, #2
    bl F_02076858
    mov r0, r4
    mov r2, r5
    mov r1, #3
    bl F_02076858
    mov r0, r4
    mov r2, r5
    mov r1, #4
    bl F_02076858
_L207a3a0:
    mov r0, #0
    bl func_02078F6C
_L207a3a8:
    ldr r0, =REGW(0x0212c564, 0x0212c544, 0x0212c624)
    ldr r0, [r0]
    blx r0
    dcd REGW(0xfa00234c, 0xfa002344, 0xfa002333) // blx func_020830ec
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}
