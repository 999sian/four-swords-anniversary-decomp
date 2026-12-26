#include "../region.h"
#include "s6_mode2_phase.h"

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
#pragma optimization_level 4
#pragma opt_propagation on
extern "C" unsigned short data_0212c58c[4];
extern "C" unsigned short g_0212c584[4];
#pragma opt_loop_invariants off
extern "C" void Mode2_StagePhase7Way(void)
{
    s16 amount;
    u8 i;
    u8 j = 0;
    M2TransitionState* st = (M2TransitionState*)g_0212C7C8;
    u8 nextMode = 5;
    do {
        data_0212c58c[j] = 0;
        g_0212c584[j] = data_0212c58c[j];
        j++;
    } while (j < 4);
    i = 0;
    switch (g_0212C4DC) {
    case 0:
        g_0212C540 = 1;
        g_entTick.timer = 60;
        g_0212C4DC++;
        break;
    case 1: {
        if (g_entTick.timer-- == 0) {
            g_entTick.timer = 60;
            if (st->mode && !st->level) g_0212C4DC = 3;
            else { Mode2_UpdateTimer(); g_0212C4DC++; }
        }
        M2CueRow row = *(M2CueRow*)data_020d4470;
        u16 timer = g_entTick.timer;
        if (timer == ((u16*)&data_02103664)[0]) {
            {
                u32 cue;
                u32* cues = g_0216EFA8 + 1;
                u8 j = 0;
                do { cue = row.cue[j]; cues[j] = cue; j++; } while (j < 4);
            }
            if (st->count != 4) {
                u32* cues;
                u8 j = 0;
                if (j < st->count - 1) {
                    cues = g_0216EFA8 + 1;
                    do {
                    u8 k = j + (u32)(((unsigned long long (*)(u32,u32))func_0200db54)(
                        ((u32 (*)(void))Rand32)(), 3 - j) >> 32);
                    u32 cue = row.cue[j];
                    cues[j] = cues[k];
                    cues[k] = cue;
                    j++;
                    } while (j < st->count - 1);
                }
            }
            a5_sound(g_0216EFA8[4]);
        } else if (timer == ((u16*)&data_02103664)[1]) {
            u8 j = 0;
            if (j < st->count - 1) {
                u32* cues = g_0216EFA8 + 1;
                do { a5_sound(cues[j]); j++; } while (j < st->count - 1);
            }
        }
        break;
    }
    case 2:
        if (g_entTick.timer-- == 0) {
            u16 digits = ((u16 (*)(void))Mode2_TimerDigits)();
            ((volatile M2Tick*)&g_entTick)->timer = 60;
            ((volatile M2TransitionState*)st)->flags |= 0x80;
            if (_Z11Game_IsBusyv(GetGlobalContext())) {
                if (i < st->count) {
                    amount = (s16)digits;
                    do {
                        Msg_ShakeHp(((M2PhaseRecord*)En_table)[i].actor, amount);
                        ++i;
                    } while (i < st->count);
                }
            } else Msg_ShakeHp(((M2PhaseRecord*)En_table)[0].actor, (s16)digits);
            st->flags &= 0x7f;
            if (_Z11Game_IsBusyv(GetGlobalContext())) {
                if (st->mode && ((volatile M2TransitionState*)st)->object == 0x4f)
                    F_02076858(0x51, 0, 0);
                else if (st->variant == 2 && st->level < 11)
                    F_02076858(0x51, 0, 0);
                else if (!st->f05 && !st->mode && st->stage != 5 && st->stage != 6)
                    F_02076858(0x51, 0, 0);
                else if ((u8)(st->stage + 0xfb) <= 1 && st->level < 2)
                    F_02076858(0x51, 0, 0);
            }
            g_0212C4DC++;
        }
        break;
    case 3:
        if (g_entTick.timer-- == 0) {
            ((volatile M2TransitionState*)st)->phase = 3;
            g_0212C4DC++;
            if (((volatile M2TransitionState*)st)->stage == 5) func_02049a00();
        }
        break;
    case 4:
        if (((volatile M2TransitionState*)st)->phase == 4) {
            a5_sound(0x1a);
            for (; i < st->count; i++) {
                M2PhaseActor* actor = ((M2PhaseRecord*)En_table)[i].actor;
                if (actor) actor->flags &= ~3;
            }
            g_0212C4DC++;
        }
        break;
    case 5:
        if (!g_0212C5AC) {
            ((volatile M2TransitionState*)st)->phase = nextMode;
            Pad_SetBlend(1, 8);
            g_0212C4DC++;
        }
        break;
    case 6: {
        u8 mode = 6;
        if (g_0212C5AC) break;
        ((volatile M2TransitionState*)st)->total += ((volatile M2TransitionState*)st)->score;
        if (((volatile M2TransitionState*)st)->object == 0x80) {
            mode = 5;
            func_02082ee0(mode);
            func_020827a8(mode);
        } else if (!((int (*)(void))Mode2_ActorState7)()) {
            g_mode500 = 1;
            g_0212C4DC = i;
        } else {
            if (st->f07 == 2 || st->mode) { func_02082ee0(6); mode = 5; }
            else if (st->stage >= 5) {
                if ((u8)(st->stage + 0xfb) <= 1) {
                    Mode2_FaceFieldAdvance();
                    func_02082ee0(mode);
                    mode = 5;
                } else {
                    mode = 5;
                    func_02082ee0(mode);
                }
            } else { func_02082ee0(4); mode = 5; }
            func_020827a8(5);
        }
        func_020827a8(mode);
        func_0204bb9c();
        func_0204bbb8();
        func_0202a700();
        return;
    }
    }
    g_entTick.frame++;
    ((void (*)(void))g_0212C564)();
    func_02056f0c();
    Ring_Update();
    func_0208309c();
    Msg_Update();
    func_02080ed4();
    MM06_EntityTick();
    func_020830ec();
}
#pragma opt_loop_invariants reset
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

