#include "../region.h"

extern "C" void Mode2_UpdateTimer(...);


extern "C" void data_020d4470(...);

extern "C" void Mode2_TimerDigits(...);

extern "C" void Msg_ShakeHp(...);

extern "C" void F_02076858(...);

extern "C" void Mode2_ActorState7(...);

extern "C" void data_021036a8(...);

extern "C" void Pad_SetBlend(...);

extern "C" void Cls_0211c6e0_setup(...);

extern "C" void Msg_ClearCounters(...);

extern "C" void data_020ce4d0(...);

extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" void Cls_0211c6e0_buildEnts(...);

extern "C" void Msg_Update(...);

extern "C" void MM06_SlotInit(...);

extern "C" void WmManager_instance(...);

extern "C" void En_fxTable(...);

extern "C" void Ring_Update(...);

extern "C" void MM06_EntityTick(...);

extern "C" void Ctx_SweepActors(...);

extern "C" void a5_sound(...);

extern "C" void MM06_SetAnim(...);

extern "C" void Rand32(...);
// Main mode 2 ("in-game") carved unit 0x020483F8..0x02048DE8 (+ .data 0x02103664): PTR_Mode2
// entries 10 and 11 plus the face-field helper.  Out-of-extent handlers live in
// src/regions/w7_s6_mode2_x.cpp, src/regions/r11_f.cpp and src/regions/r11_i.cpp; the sibling
// carved unit 0x02048DE8..0x02048FA0 is src/state/m_Mode2InGame.cpp.
//
// The state block is the same one the sibling names `g_stageInfo` at 0x0212C7C8 and the
// per-stage record table `g_stageRec` at 0x0212CEB0 with a 0x94-byte stride; the sub-state
// counter is g_mode500 (0x0212C500) and 0x0212C4DC is the mode-2 phase counter.
//
// rom: 0x020483f8 Mode2_StagePhase7Way
// rom: 0x02048948 Mode2_StageResult
// rom: 0x02048cb8 Mode2_FaceFieldAdvance

#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

// g_entTick: +0 frame counter, +2 phase countdown, +0x12 selected player.
struct M2Tick { u16 frame; u16 timer; u8 pad4[0xe]; u8 sel; };
extern "C" M2Tick g_entTick;
// En_table: 0x94-byte per-player records.
struct M2Ent { u8 pad0[0xc]; u8 f0c; u8 pad0d[0x2b]; u8 f38; u8 pad39[0x5b]; };
extern "C" M2Ent En_table[];
extern "C" u8* En_spawnKind86(u8 kind);
extern "C" int _Z11Game_IsBusyv(void* ctx);

extern "C" {
/* Mode2_StagePhase7Way compares the low/high halfwords with the stage
 * countdown:35 builds/shuffles the four-word cue row and dispatches the
 * start cue;25 dispatches the actor-count-minus-one row cues. Packing preserves original
 * global identity, four-byte alignment and complete original objects. */
enum {
    STAGE_CUE_ROW_COUNTDOWN = 35,
    STAGE_REMAINING_CUES_COUNTDOWN = 25
};
u32 data_02103664 = STAGE_CUE_ROW_COUNTDOWN |
    (STAGE_REMAINING_CUES_COUNTDOWN << 16); // 0x02103664
extern u8  g_0212C7C8[];   // 0x0212C7C8  per-stage state block
extern u32* g_0212CEB0;    // 0x0212CEB0  0x94-byte per-stage records
extern u8  g_0212C5EC[];   // 0x0212C5EC  per-slot byte table
extern u8  g_0212C5AC;     // 0x0212C5AC  "still busy" flag
extern u8  g_0212C4DC;     // 0x0212C4DC  phase counter
extern u8  g_0212C4B8;     // 0x0212C4B8
extern u8  g_mode500;      // 0x0212C500  sub-state index
extern u16 g_0212C510;     // 0x0212C510
extern u16 g_0212C514;     // 0x0212C514
extern u16 g_0212C520;     // 0x0212C520
extern u16 g_0212C540;     // 0x0212C540
extern u16 g_0212C54C;     // 0x0212C54C
extern u16 g_0212C558;     // 0x0212C558
extern u32 g_0212C550;     // 0x0212C550
extern u32 g_0212C554;     // 0x0212C554
extern u16 g_0212C584[];   // 0x0212C584  4 live counters
extern u16 g_0212C58C[];   // 0x0212C58C  4 shadow counters
extern u8  g_0212C5BC[];   // 0x0212C5BC
extern u8  g_0212C7F0[];   // 0x0212C7F0  8-byte-stride per-actor table
extern u8  g_0212C858[];   // 0x0212C858
extern u8  g_0212C820[];   // 0x0212C820
extern u8  g_0212C9A8;     // 0x0212C9A8
extern u8  g_0212C9EC[];   // 0x0212C9EC
extern u8  g_0212C618;     // 0x0212C618
extern u32 g_0212C648;     // 0x0212C648
extern u32 g_0212CED8[];   // 0x0212CED8  0x94-stride table
extern u32 g_0212C564;     // 0x0212C564  indirect call target slot
extern u8  g_02134CB0[];   // 0x02134CB0  0x20-stride per-player records
extern u8  g_021361A0[];   // 0x021361A0
extern u8  g_021036A8[];   // 0x021036A8  2 bytes per facing direction
extern u32 g_02103DA4[];   // 0x02103DA4  4-byte-stride pointer table
extern u32 g_021036C8[];   // 0x021036C8
extern u32 g_0210371C[];   // 0x0210371C
extern u32 g_021036DC[];   // 0x021036DC
extern u32 g_021036F8[];   // 0x021036F8
}

// callees
extern "C" int  func_0208fe8(void);        // 0x0208FE8
extern "C" int  func_02028fe8(void);       // 0x02028FE8
extern "C" void func_0202a60c(void);       // 0x0202A60C
extern "C" u32  func_0202a754(int a, u32 b);
extern "C" void func_0202a5f4(void);
extern "C" void func_02029a50(void* p, u32 n);
extern "C" void func_02029a44(s32 v);
extern "C" void func_02029b38(int n);
extern "C" void func_02029d0c(int a, int b);
extern "C" void func_02029fe8(int n);
extern "C" void func_0202b5d4(int a, int b);
extern "C" void func_0202b828(int a, int b, int c, int d);
extern "C" void func_020827a8(int n);
extern "C" void func_02053924(void);
extern "C" void func_02054a44(void);
extern "C" void func_02054b64(void);
extern "C" void func_0205483c(void);
extern "C" void func_02053958(void);
extern "C" void func_02053980(void);
extern "C" void func_0204a048(void);
extern "C" void func_0204a0b4(void);
extern "C" void func_0204bb9c(void);
extern "C" void func_0204bbb8(void);
extern "C" void func_0204cdd8(void);
extern "C" void func_0204e58c(void);
extern "C" void func_0204e5d4(void);
extern "C" void func_0204e70c(void);
extern "C" void func_0204e958(void);
extern "C" void func_0204bbc0(void);
extern "C" void func_0204bbb0(void);
extern "C" void func_02036250(void);
extern "C" void func_0203708(void);        // 0x020370C8? see note
extern "C" void func_02021a10(void);
extern "C" void func_02021fb0(void);
extern "C" void func_02023940(void);
extern "C" void func_02023b50(void);
extern "C" void func_020247b8(void);
extern "C" void func_02024880(void);
extern "C" void func_020264f4(void);
extern "C" void func_02026b98(void);
extern "C" void func_0202809c(void);
extern "C" void func_02027dc4(void);
extern "C" void func_0202903c(void);
extern "C" void func_020363c(void);
extern "C" void func_0203728(void);
extern "C" void func_02039650(void);
extern "C" void func_020210c8(void* p, s32 v);
extern "C" void func_0209650(void);
extern "C" int  func_02096e8(int n);
extern "C" void func_0200db54(int n);
extern "C" void* GetGlobalContext(void);   // 0x0208DA4C
extern "C" int  func_0208de54(void);        // 0x0208DE54
extern "C" int  func_02093b5c(void);        // 0x02093B5C
extern "C" int  func_02093bbc(void);
extern "C" void func_02076fe0(u32 id);
extern "C" void func_02076f40(int id);
extern "C" void func_02015af8(const void* s, void* d, u32 n);
extern "C" void func_02015ae4(void* d, const void* s, u32 n);
extern "C" void func_02015b10(void* d, u32 v, u32 n);
extern "C" void func_02080ed4(void);
extern "C" int  func_02080e0c(void);
extern "C" int  func_0208078(int n);
extern "C" int  func_02080d0(void);
extern "C" int  func_0208455c(void);
extern "C" void func_0207c334(void);
extern "C" void func_0207c26c(void);
extern "C" void func_02056f0c(void);
extern "C" void func_02054d30(void);
extern "C" void func_02054788(int n);
extern "C" void func_0206090(void);
extern "C" void func_020610c(int n);
extern "C" void func_0205f18(void);
extern "C" void func_02062fcc(void);
extern "C" void func_02072554(int n);
extern "C" void func_02076858(int a, int b, int c);
extern "C" void func_02076898(int a, int b, int c);
extern "C" void func_0208309c(void);
extern "C" void func_020830ec(void);
extern "C" void func_02083fb8(void);
extern "C" void func_02099c8(void);
extern "C" void func_0209a00(void);
extern "C" void func_0204a048b(void);
int Mode2_FaceBlocked(void);    // 0x02048DE8, src/state/m_Mode2InGame.cpp

// --- mode-2 sub-state 10 and 11 ----------------------------------------------------------
// 0x020483F8 is the 7-way transition switch on the phase counter g_0212C4DC that drives
// the stage load/clear/reveal sequence; 0x02048948 is the 4-way stage-result switch on the
// same counter.  Both share the tail that bumps the halfword at g_0212C5BC[0] and calls
// through the slot at g_0212C564, then runs the common subsystem teardown.
//
// The state block the phases read is g_0212C7C8 (st[] above): st[0] actor count, st[1] stage
// id, st[2] a mode byte, st[3] a variant byte, st[4] a level byte, st[0x1c]/st[0x20] word
// slots, st[0x24] a flag byte, st[0x4f] an object byte, st[0x6e] a phase byte.
// g_0212C5BC is a small per-stage block whose halfword at +0 is the transition timer and
// whose halfword at +2 is a countdown; byte +0x12 selects a sprite.  g_0212CEB0 is the
// 0x94-byte stage-record table; each record's u32 at +0x28 is the object pointer.

extern "C" {
extern u32 g_0212C564;     // 0x0212C564  indirect call target slot
extern u8  g_0212C5AC;     // 0x0212C5AC  "still busy" flag
extern u16 g_02103664[];   // 0x02103664  3 halfwords: the live countdown, +2 its mirror
extern u32 g_020D4470[];   // 0x020D4470  the 16-byte row copied to the stack each frame
extern u32 g_0216EFAC[];   // 0x0216EFAC  the 4-word live row
extern u32 g_0216EFA8[];   // 0x0216EFA8  +0x10 is the OAM argument
extern u8  g_0212C4C8[];   // 0x0212C4C8
extern u8  g_0212C4F8;     // 0x0212C4F8
extern u32 g_020CE4D0[];   // 0x020CE4D0  +0x2A halfword copied into the window block
extern u32 g_0212C75C[];   // 0x0212C75C  BG/VRAM control shadow
extern u32 g_021355A0;     // 0x021355A0  scroll/BG-offset register shadow
extern u32 g_05000000;     // 0x05000000  first VRAM bank base
extern u32 g_06100000;   // 0x06100000
extern u32 g_800B01A0;     // 0x800B01A0
extern u32 g_80040000;     // 0x80040000
extern u8  g_0212CEBC[];   // 0x0212CEBC  0x94-stride byte table
extern u8  g_0212CEE8[];   // 0x0212CEE8  0x94-stride byte table
}
extern "C" u32  func_0208da4c(void);          // 0x0208DA4C  GetGlobalContext
extern "C" int  func_0208de54(void);          // 0x0208DE54
extern "C" void func_020482e4(void);          // 0x020482E4  Mode2_UpdateTimer
extern "C" u16  func_02048378(void);          // 0x02048378  Mode2_TimerDigits
extern "C" void func_0204625c(u32 a, u32 b);  // 0x0204625C
extern "C" void func_0209e26c(void* p, u32 v);// 0x0209E26C
extern "C" void func_0209eb70(void* p);       // 0x0209EB70
extern "C" void func_0209eb7c(void* p);       // 0x0209EB7C
extern "C" void func_02082ee0(u32 n);         // 0x02082EE0
extern "C" void func_02080e58(void);          // 0x02080E58
extern "C" void func_0202a700(void);          // 0x0202A700
extern "C" int  func_02049454(void);          // 0x02049454  Mode2_ActorState7
extern "C" void func_020260c8(u32 obj, s32 v);// 0x020260C8
extern "C" int  mode2_rand3(s32 n);           // 0x0200DB54  returns a partner index
extern "C" u32* mode2_sprite(u32 n);          // 0x02072554  returns the sprite block
extern "C" void func_02049a00(void);          // 0x02049A00
extern "C" void Mode2_FaceFieldAdvance(void); // 0x02048CB8, defined after StageResult

// 0x020483F8: the 7-way stage-transition phase machine.  Most phases begin by decrementing
// the countdown at g_0212C5BC[2] and bailing out unless it has just expired, which is what
// spaces the phases one frame apart.  Phase 1 also rebuilds the 4-word live row from the
// constant table at 0x020D4470 and, when there is more than one actor, Fisher-Yates shuffles
// it into 0x0216EFAC so the per-actor OAM order changes every frame.
// rom: 0x020483f8 Mode2_StagePhase7Way
extern "C" asm void Mode2_StagePhase7Way(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x10
    mov r0, #0
 ldr r5, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
 ldr r7, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
 ldr r2, =REGW(0x212c584, 0x212c564, 0x212c644)
    mov r1, #5
    mov r4, r0
_L2048418:
    mov r6, r0, lsl #1
    strh r4, [r7, r6]
    ldrh r3, [r7, r6]
    add r0, r0, #1
    and r0, r0, #0xff
    strh r3, [r2, r6]
    cmp r0, #4
    ldr r6, =g_entTick
    blo _L2048418
 ldr r7, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r2, [r7]
    cmp r2, #6
    addls pc, pc, r2, lsl #2
    b _L20488d4
    b _L204846c
    b _L204848c
    b _L20485d8
    b _L204872c
    b _L2048764
    b _L20487bc
    b _L20487ec
_L204846c:
 ldr r0, =REGW(0x212c540, 0x212c520, 0x212c600)
    add r1, r2, #1
    mov r3, #1
    mov r2, #0x3c
    strh r3, [r0]
    strh r2, [r6, #2]
    strb r1, [r7]
    b _L20488d4
_L204848c:
    ldrh r1, [r6, #2]
    sub r0, r1, #1
    strh r0, [r6, #2]
    cmp r1, #0
    bne _L20484dc
    ldrb r0, [r5, #2]
    mov r1, #0x3c
    strh r1, [r6, #2]
    cmp r0, #0
    beq _L20484c8
    ldrb r0, [r5, #4]
    cmp r0, #0
    moveq r0, #3
    streqb r0, [r7]
    beq _L20484dc
_L20484c8:
    bl Mode2_UpdateTimer
 ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
_L20484dc:
    ldr r4, =data_02103664
    ldr r0, =data_020d4470
    ldrh r8, [r6, #2]
    ldrh r7, [r4]
    add sb, sp, #0
    ldmia r0, {r0, r1, r2, r3}
    stmia sb, {r0, r1, r2, r3}
    cmp r8, r7
    bne _L2048590
 ldr r1, =REGW(0x216efac, 0x216ef8c, 0x216f06c)
    mov r3, #0
_L2048508:
    ldr r2, [sb, r3, lsl #2]
    add r0, r3, #1
    str r2, [r1, r3, lsl #2]
    and r3, r0, #0xff
    cmp r3, #4
    blo _L2048508
    ldrb r0, [r5]
    cmp r0, #4
    beq _L2048580
    sub r0, r0, #1
    cmp r0, #0
    mov r8, #0
    ble _L2048580
 ldr r7, =REGW(0x216efac, 0x216ef8c, 0x216f06c)
    add r4, sp, #0
_L2048544:
 dcd REGW(0xfa00f004, 0xfa00effc, 0xfa00efeb) // blx Rand32
    rsb r1, r8, #3
    bl func_0200db54
    add r0, r8, r1
    and sb, r0, #0xff
    ldrb r0, [r5]
    ldr r3, [r7, sb, lsl #2]
    add r1, r8, #1
    ldr r2, [r4, r8, lsl #2]
    str r3, [r7, r8, lsl #2]
    and r8, r1, #0xff
    sub r0, r0, #1
    str r2, [r7, sb, lsl #2]
    cmp r8, r0
    blt _L2048544
_L2048580:
 ldr r0, =REGW(0x216efa8, 0x216ef88, 0x216f068)
    ldr r0, [r0, #0x10]
    bl a5_sound
    b _L20488d4
_L2048590:
    ldrh r0, [r4, #2]
    cmp r8, r0
    bne _L20488d4
    ldrb r0, [r5]
    mov r4, #0
    sub r0, r0, #1
    cmp r0, #0
    ble _L20488d4
 ldr r7, =REGW(0x216efac, 0x216ef8c, 0x216f06c)
_L20485b4:
    ldr r0, [r7, r4, lsl #2]
    bl a5_sound
    ldrb r0, [r5]
    add r1, r4, #1
    and r4, r1, #0xff
    sub r0, r0, #1
    cmp r4, r0
    blt _L20485b4
    b _L20488d4
_L20485d8:
    ldrh r1, [r6, #2]
    sub r0, r1, #1
    strh r0, [r6, #2]
    cmp r1, #0
    bne _L20488d4
    bl Mode2_TimerDigits
    mov r2, #0x3c
    ldrb r1, [r5, #0x24]
    mov r7, r0
    strh r2, [r6, #2]
    orr r0, r1, #0x80
    strb r0, [r5, #0x24]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L204865c
    ldrb r0, [r5]
    cmp r0, #0
    bls _L2048670
    mov r0, r7, lsl #0x10
    ldr r7, =En_table
    mov r8, r0, asr #0x10
    mov sb, #0x94
_L2048634:
    mla r0, r4, sb, r7
    ldr r0, [r0, #0x28]
    mov r1, r8
    bl Msg_ShakeHp
    add r1, r4, #1
    ldrb r0, [r5]
    and r4, r1, #0xff
    cmp r4, r0
    blo _L2048634
    b _L2048670
_L204865c:
    ldr r0, =En_table
    mov r1, r7, lsl #0x10
    ldr r0, [r0, #0x28]
    mov r1, r1, asr #0x10
    bl Msg_ShakeHp
_L2048670:
    ldrb r0, [r5, #0x24]
    and r0, r0, #0x7f
    strb r0, [r5, #0x24]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L2048718
    ldrb r1, [r5, #2]
    cmp r1, #0
    beq _L20486a8
    ldrb r0, [r5, #0x4f]
    cmp r0, #0x4f
    bne _L20486a8
    b _L2048708
_L20486a8:
    ldrb r0, [r5, #3]
    cmp r0, #2
    bne _L20486c4
    ldrb r0, [r5, #4]
    cmp r0, #0xb
    bhs _L20486c4
    b _L2048708
_L20486c4:
    ldrb r0, [r5, #5]
    cmp r0, #0
    cmpeq r1, #0
    bne _L20486e8
    ldrb r0, [r5, #1]
    cmp r0, #5
    cmpne r0, #6
    beq _L20486e8
    b _L2048708
_L20486e8:
    ldrb r0, [r5, #1]
    add r0, r0, #0xfb
    and r0, r0, #0xff
    cmp r0, #1
    bhi _L2048718
    ldrb r0, [r5, #4]
    cmp r0, #2
    bhs _L2048718
_L2048708:
    mov r1, #0
    mov r2, r1
    mov r0, #0x51
    bl F_02076858
_L2048718:
 ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
    b _L20488d4
_L204872c:
    ldrh r1, [r6, #2]
    sub r0, r1, #1
    strh r0, [r6, #2]
    cmp r1, #0
    bne _L20488d4
    mov r0, #3
    strb r0, [r5, #0x6e]
    ldrb r0, [r5, #1]
    add r1, r2, #1
    strb r1, [r7]
    cmp r0, #5
    bne _L20488d4
    bl func_02049a00
    b _L20488d4
_L2048764:
    ldrb r0, [r5, #0x6e]
    cmp r0, #4
    bne _L20488d4
    mov r0, #0x1a
    bl a5_sound
    ldrb r0, [r5]
    cmp r0, #0
    bls _L20487b8
    ldr r3, =En_table
    mov r0, #0x94
_L204878c:
    mla r1, r4, r0, r3
    ldr r2, [r1, #0x28]
    cmp r2, #0
    ldrne r1, [r2, #0x1c]
    bicne r1, r1, #3
    strne r1, [r2, #0x1c]
    add r2, r4, #1
    ldrb r1, [r5]
    and r4, r2, #0xff
    cmp r4, r1
    blo _L204878c
_L20487b8:
    b _L2048718
_L20487bc:
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldrb r0, [r0]
    cmp r0, #0
    bne _L20488d4
    strb r1, [r5, #0x6e]
    mov r0, #1
    mov r1, #8
    bl Pad_SetBlend
    ldrb r0, [r7]
    add r0, r0, #1
    strb r0, [r7]
    b _L20488d4
_L20487ec:
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mov r8, #6
    ldrb r0, [r0]
    cmp r0, #0
    bne _L20488d4
    ldr r1, [r5, #0x20]
    ldr r0, [r5, #0x1c]
    add r0, r1, r0
    str r0, [r5, #0x20]
    ldrb r0, [r5, #0x4f]
    cmp r0, #0x80
    bne _L2048830
    mov r8, #5
    mov r0, r8
    bl func_02082ee0
    mov r0, r8
    b _L20488b4
_L2048830:
    bl Mode2_ActorState7
    cmp r0, #0
    ldreq r0, =g_mode500
    moveq r1, #1
    streqb r1, [r0]
    streqb r4, [r7]
    beq _L20488b8
    ldrb r0, [r5, #7]
    cmp r0, #2
    beq _L2048864
    ldrb r0, [r5, #2]
    cmp r0, #0
    beq _L204886c
_L2048864:
    mov r0, #6
    b _L20488a8
_L204886c:
    ldrb r0, [r5, #1]
    cmp r0, #5
    blo _L20488a4
    add r0, r0, #0xfb
    and r0, r0, #0xff
    cmp r0, #1
    bhi _L2048894
    bl Mode2_FaceFieldAdvance
    mov r0, r8
    b _L20488a8
_L2048894:
    mov r8, #5
    mov r0, r8
    bl func_02082ee0
    b _L20488b0
_L20488a4:
    mov r0, #4
_L20488a8:
    bl func_02082ee0
    mov r8, #5
_L20488b0:
    mov r0, #5
_L20488b4:
    bl func_020827a8
_L20488b8:
    mov r0, r8
    bl func_020827a8
    bl func_0204bb9c
    bl func_0204bbb8
    bl func_0202a700
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L20488d4:
    ldrh r1, [r6]
 ldr r0, =REGW(0x212c564, 0x212c544, 0x212c624)
    add r1, r1, #1
    ldr r0, [r0]
    strh r1, [r6]
    blx r0
    bl func_02056f0c
    bl Ring_Update
 dcd REGW(0xfa00e9e8, 0xfa00e9e0, 0xfa00e9cf) // blx func_0208309c
    bl Msg_Update
    bl func_02080ed4
    bl MM06_EntityTick
 dcd REGW(0xfa00e9f8, 0xfa00e9f0, 0xfa00e9df) // blx func_020830ec
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// 0x02048948: the stage-result reveal.  Phase 0 steps the face classifier once per frame and
// advances the countdown; phase 1 builds the reveal window and the two-player OAM; phase 2
// tears the window down; phase 3 releases the graphics state.
extern "C" u16 data_0212c58c[4];   // edge flags, cleared every frame
extern "C" u16 g_0212c584[4];
extern "C" u8 data_0212c4c8;
extern "C" u8 data_0212c4f8;
// rom: 0x02048948 Mode2_StageResult
// Stage-result screen: 0 fade-out, 1 load and spawn result actors, 2 hold, 3 exit to mode 5.
extern "C" void Mode2_StageResult(void)
{
    u8* ctx = (u8*)GetGlobalContext();
    data_0212c58c[0] = data_0212c58c[1] = data_0212c58c[2] = data_0212c58c[3] = 0;
    g_0212c584[0] = g_0212c584[1] = g_0212c584[2] = g_0212c584[3] = 0;
    g_entTick.frame++;
    switch (g_0212C4DC) {
    case 0:
        g_entTick.sel &= 3;
        if (g_entTick.timer-- == 0) {
            Pad_SetBlend(1, 8);
            func_020827a8(8);
            g_0212C4DC++;
        }
        ((void (*)(void))g_0212C564)();
        func_02056f0c();
        Ring_Update();
        func_0208309c();
        Msg_Update();
        func_020830ec();
        func_02080ed4();
        return;
    case 1:
        Cls_0211c6e0_setup(ctx + 0x1f8, data_0212c4c8);
        if (g_0212C5AC != 0)
            return;
        func_0202a60c();
        *(u16*)0x05000000 = 0;
        *(u16*)&g_021355A0 = 0;
        func_0204bb9c();
        func_0204bbb8();
        func_02080e58();
        Msg_ClearCounters();
        func_0204a048();
        func_02015b10(0, 0x06001000, 0x800);
        func_02029b38(2);
        func_02029b38(0x15);
        func_02029fe8(0x1b);
        *(u16*)0x05000000 = 0;
        *(u16*)&g_021355A0 = 0;
        ((u16*)g_0212C75C)[0] = 0x1240;
        ((u16*)g_0212C75C)[10] = *(u16*)((u8*)data_020ce4d0 + 0x2a);
        ((u16*)g_0212C75C)[12] = 0;
        ((u16*)g_0212C75C)[11] = ((u16*)g_0212C75C)[12];
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
            for (int i = 0; i < 2; i++) {
                u8* actor = En_spawnKind86((u8)i);
                *(u32*)(actor + 0x1c) = ((*(u32*)(actor + 0x1c) & ~3) | 2) & ~0xc0000000;
                *(u16*)(actor + 0x32) = i * 0x14 + 0x76;
                *(u16*)(actor + 0x36) = (i << 4) + 0x98;
                En_table[i].f0c = 6;
                En_table[i].f38 = 1;
            }
        } else {
            u8* actor = En_spawnKind86(g_entTick.sel);
            *(u32*)(actor + 0x1c) = ((*(u32*)(actor + 0x1c) & ~3) | 2) & ~0xc0000000;
            *(u16*)(actor + 0x32) = 0x80;
            *(u16*)(actor + 0x36) = 0xa0;
            En_table[g_entTick.sel].f0c = 6;
            En_table[g_entTick.sel].f38 = 1;
        }
        func_0209eb70(ctx + 0x1f8);
        Cls_0211c6e0_buildEnts(ctx + 0x1f8);
        g_entTick.timer = 0x1e0;
        g_0212C4DC++;
        data_0212c4f8 = 0;
        a5_sound(0x800b01a0);
        Pad_SetBlend(0, 8);
        return;
    case 2:
        func_02029b38(2);
        func_02029b38(0x15);
        Cls_0211c6e0_setup(ctx + 0x1f8, data_0212c4c8);
        ((void (*)(void))g_0212C564)();
        func_020830ec();
        func_02080ed4();
        if (g_0212C5AC == 0) {
            g_entTick.timer--;
            if (g_entTick.timer == 0) {
                Pad_SetBlend(3, 8);
                g_0212C4DC++;
            }
        }
        return;
    case 3:
        if (g_0212C5AC != 0)
            return;
        a5_sound(0x80040000);
        func_0202a60c();
        func_0204bb9c();
        func_0204bbb8();
        func_02082ee0(5);
        return;
    }
}

// 0x02048CB8: advance the per-actor "face field" counters.  st[1]==5 raises the low two
// bits of st[0x90] one step at a time and, when all three bits reach 3, sets flag 1 on
// every actor; st[1]==6 instead ORs in one of bits 4..6 and, when bits 4..6 are all set
// and the counter wrapped, sets flag 2 on every actor.
// rom: 0x02048cb8 Mode2_FaceFieldAdvance
struct M2Act { u32 flags; u32 pad; };
struct M2Stage { u8 count; u8 stage; u8 pad02[0x26]; M2Act act[4]; u8 f48; u8 pad49[0x47]; u8 f90; };
extern "C" M2Stage data_0212c7c8;
extern "C" void Mode2_FaceFieldAdvance(void)
{
    if (data_0212c7c8.stage == 5) {
        u8 n = data_0212c7c8.f48 % 3 + 1;
        if ((u8)(data_0212c7c8.f90 & 3) < n)
            data_0212c7c8.f90 = (u8)(data_0212c7c8.f90 & 0xfc) | n;
        if ((data_0212c7c8.f90 & 3) == 3 && n == 3) {
            for (int i = 0; i < data_0212c7c8.count; i++)
                data_0212c7c8.act[i].flags |= 1;
        }
        return;
    }
    if (data_0212c7c8.stage == 6) {
        s32 m = data_0212c7c8.f48 % 3;
        data_0212c7c8.f90 |= (u8)(1 << (m + 4));
        if ((data_0212c7c8.f90 & 0xf0) == 0x70 && m + 1 == 3) {
            for (int i = 0; i < data_0212c7c8.count; i++)
                data_0212c7c8.act[i].flags |= 2;
        }
    }
}

