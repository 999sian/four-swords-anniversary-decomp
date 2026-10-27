// Slice c of the main-mode-5 cluster: 0x02079370, 0x02079B74, 0x02079C24, 0x02079CC0,
// 0x02079DCC.  These are the per-frame update of the file-select screen, the wireless
// scan / retry pair, the "leave main mode 5" teardown, and the 14-case presentation
// state machine that drives the screen.
//
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "../region.h"
#include "name5_update_state.h"
#include "presentation_views.h"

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
extern "C" void _Z13Actor_Cleanupv(void);
extern "C" void _Z11Actor_EnterP3Acti(...);
extern "C" u32 data_0212c7f0[];
extern "C" u8 data_0212c9a8[];
void Name5_Update(void)
{
    Name5BgState* bg = (Name5BgState*)MM5_BG;
    Name5BgState* busyBg;
    long i;
    Name5FileFlag* flags = (Name5FileFlag*)data_0212c7f0;
    u8* records = (u8*)MM5_REC32;
    int direction;
    s8 oldSelection;
    u32 bits;
    int index;
    if (((int (*)(void))func_02028fe8)() == 0) return;
    func_02029650();
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)()) {
        int count = records[0];
        i = 0;
        if (count > 0) {
            busyBg = bg;
            u32 countdown = 8;
            do {
                if (((Name5Status*)(data_0212c9a8 + i * 0x34))->state == 1) {
                    busyBg->countdown = countdown;
                    func_02079008();
                    func_0207ad60();
                    ((void (*)(void))g_0212C564)();
                    func_020830ec();
                    func_0202903c();
                    return;
                }
                ++i;
            } while (i < count);
        }
        if (g_fileFlagsIdx == 0) func_02079068();
    }
    if (g_0212C58C & 8) {
        a5_sound(0x3e);
        _Z15FileIcon_Createiiii(0x901, 6, 0);
        func_0207ad60();
        ((void (*)(void))g_0212C564)();
        func_020830ec();
        func_0202903c();
        g_mode500 = 9;
        PHASE = 0;
        func_02078A90(CTX_SEL());
        return;
    }
    index = g_fileFlagsIdx;
    bits = flags[index].lo;
    if (!(bits & 1048576) && (bits & 262144)) {
        bg->timer = 0;
        
        PHASE = 0;
        bg->step = 3;
        g_mode500 = 8;
        flags[index].lo = bits | 1048576;
        func_0202903c();
        return;
    }
    if (!(bits & 2097152) && (bits & 524288)) {
        bg->timer = 0;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 2097152;
        PHASE = 0;
        bg->step = 3;
        g_mode500 = 8;
        
        func_0202903c();
        return;
    }
    if (!(bits & 65536) && (bits & 8192)) {
        bg->timer = 0;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 65536;
        PHASE = 0;
        bg->step = 4;
        g_mode500 = 8;
        
        func_0202903c();
        return;
    }
    if (!(bits & 131072) && (bits & 16384)) {
        bg->timer = 0;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 131072;
        PHASE = 0;
        bg->step = 4;
        g_mode500 = 8;
        
        func_0202903c();
        return;
    }
    if (!(bits & 16) && (bits & 1)) {
        bg->timer = 0;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 16;
        PHASE = 0;
        bg->step = 6;
        g_mode500 = 8;
        
        func_0202903c();
        return;
    }
    if (!(bits & 32) && (bits & 2)) {
        bg->timer = 0;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 32;
        PHASE = 0;
        bg->step = 7;
        g_mode500 = 8;
        
        func_0202903c();
        return;
    }
    if (!(bits & 0x800) && (bits & 0x400)) {
        func_0204bbb8(); func_0204bb9c();
        bg->timer = 0;
        index = g_fileFlagsIdx;
        PHASE = 0;
        bg->step = 0;
        g_mode500 = 6;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 0xc00;
        L_020845b0(0x06404000, MM5_FA0, 0x4000);
        func_0202903c(); return;
    }
    if (!(bits & 0x8000) && (bits & 0x1000)) {
        func_0204bbb8(); func_0204bb9c();
        bg->timer = 0;
        g_mode500 = 7;
        PHASE = 0;
        bg->step = 0;
        L_020845b0(0x06404000, MM5_FA0 + 0x4000, 0x4000);
        index = g_fileFlagsIdx;
        ((Name5FileFlag*)data_0212c7f0)[index].lo |= 0x9000;
        func_0202903c(); return;
    }
    if (bg->countdown != 0) {
        --bg->countdown;
    } else {
        if ((int)UI_REC != -1) {
            if (++UI_REC == 12) {
                func_02078A90(CTX_SEL());
                UI_REC = -1;
            }
        }
        oldSelection = (s8)CTX_SEL();
        direction = -1;
        if (((int (*)(u32))Scroll_Update)(UI_A)) {
            u16 keys = g_0212C58C;
            if ((keys & 0x40) && (keys & 0x10)) direction = 1;
            else if ((keys & 0x80) && (keys & 0x10)) direction = 3;
            else if ((keys & 0x80) && (keys & 0x20)) direction = 5;
            else if ((keys & 0x40) && (keys & 0x20)) direction = 7;
            else if (keys & 0x40) direction = 0;
            else if (keys & 0x10) direction = 2;
            else if (keys & 0x80) direction = 4;
            else if (keys & 0x20) direction = 6;
        }
        switch (CTX_SEL()) {
        case 0:
            switch (direction) {
            case 0:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else if (bg->flag) CTX_SEL() = 6;
                else CTX_SEL() = 1;
                break;
            case 6: case 7: CTX_SEL() = 1; break;
            }
            break;
        case 1:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 6:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 2;
                break;
            case 1:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else if (bg->flag) CTX_SEL() = 6;
                break;
            case 2:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else CTX_SEL() = 0;
                break;
            case 3: case 4: CTX_SEL() = 0; break;
            }
            break;
        case 2:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 1: case 2:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            }
            break;
        case 3:
            switch (direction) {
            case 2:
                if (bg->flag) CTX_SEL() = 6;
                else if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            case 3:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            case 4: case 5: case 6: CTX_SEL() = 2; break;
            }
            break;
        case 4:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 1: if (bg->flag) CTX_SEL() = 6; break;
            case 2: case 3: case 4: CTX_SEL() = 1; break;
            case 6: CTX_SEL() = 2; break;
            }
            break;
        case 5:
            switch (direction) {
            case 0: if (bg->flag) CTX_SEL() = 6; else CTX_SEL() = 3; break;
            case 4: CTX_SEL() = 0; break;
            case 6: CTX_SEL() = 1; break;
            }
            break;
        case 6:
            switch (direction) {
            case 4:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else CTX_SEL() = 0;
                break;
            case 5: CTX_SEL() = 1; break;
            case 6: CTX_SEL() = 3; break;
            }
            break;
        }
        GetGlobalContext();
        if (!((int (*)(void))_Z11Game_IsBusyv)() && !(FLAGS0 & 0x100)) {
            CTX_SEL() = 0;
        } else if (oldSelection != CTX_SEL()) {
            func_02078c80(CTX_SEL(), 0);
            a5_sound(0x3d);
        }
        if ((g_0212C58C & 1) && ((s8*)MM5_UI)[1] == 0) {
            *(u32*)REGW(0x02134900, 0x021348e0, 0x021349c0) = 0;
            if (Wireless_StartScan() == 0) {
                a5_sound(0x80010000); a5_sound(0x3e); a5_sound(0x4d);
                (&g_0212C75C)[0x33] = 0x3fff;
                _Z13Actor_Cleanupv();
                _Z11Actor_EnterP3Acti(g_0212C648, 0);
                ++g_mode500;
                Msg_ClearBank(5);
            }
        }
        Wireless_RetryTick();
    }
    func_0207ad60();
    ((void (*)(void))g_0212C564)();
    func_020830ec();
    func_0202903c();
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
#pragma opt_lifetimes on
// rom: 0x02079dcc Name5_PhaseMachine
void Name5_PhaseMachine(void)
{
    AnimationState* state = (AnimationState*)data_021349c0;
    int object = 70;
    int zero = 0;
    u8* phaseAddress;
    unsigned nextPhase;
    if (((int (*)(void))func_02028fe8)() == 0) return;
    func_02029650();
    ((EntryState*)MM5_NAME)->active = 1;
    func_02079068();
    unsigned int phase = PHASE;
    switch (phase) {
    case 0:
        if (state->timer == 0) { a5_sound(0x80020000); a5_sound(0x22b); }
        if (((Mm5Flag*)(g_fileFlagsIdx * sizeof(Mm5Flag) + (u32)&MM5_REC32[10]))->lo & 0x8000)
            func_02078638(0x1c7,0x2000);
        else
            func_02078638(0x1c4,0x2000);
        state->step++;
        if ((u32)state->step > 2) { state->step = zero; state->timer++; }
        if ((u32)state->timer > 7) {
            ((void (*)(int,int,int))F_02076858)(70,26,zero);
            phaseAddress = &PHASE;
            state->timer = zero;
            nextPhase = *phaseAddress;
            state->step = zero;
incrementPhase:
            nextPhase++;
writePhase:
            *phaseAddress = nextPhase;
        }
        break;
    case 1:
        state->timer++;
        if (state->timer == 30) { state->timer = zero; PHASE = phase + 1; }
        break;
    case 2:
        state->timer++;
        if (state->timer == 30) { state->timer = zero; PHASE = phase + 1; }
        break;
    case 3:
        state->timer++;
        if ((u32)state->timer > 30) {
            state->timer = 20;
            u32 step = state->step;
            if (step > 2) {
                state->timer = zero; state->step = zero; PHASE = phase + 1;
            } else {
                state->step = step + 1;
                ((void (*)(int,int,int))F_02076858)(object,27,(u8)state->step);
            }
        }
        break;
    case 4:
        state->timer++;
        if ((u32)state->timer > 10) {
            state->timer = zero;
            u32 step = state->step;
            if (step > 2) {
                state->timer = zero; state->step = zero; PHASE = phase + 1;
            } else {
                state->step = step + 1;
                func_02076858(object,27,(u8)state->step);
            }
        }
        break;
    case 5:
        state->timer++;
        if ((u32)state->timer > 30) {
            state->timer = zero; state->step = zero; PHASE = phase + 1;
        }
        break;
    case 6:
        state->timer++;
        if ((u32)state->timer > 8) {
            state->step++;
            state->timer = zero;
            if ((u32)state->step > 5) {
                state->timer = zero; state->step = zero; PHASE = phase + 1;
            }
        }
        break;
    case 7:
        state->timer++;
        if ((u32)state->timer > 8) {
            ((void (*)(int,int,int))F_02076858)(object,28,zero);
            ((void (*)(int,int,int))F_02076858)(object,31,zero);
            ((void (*)(int,int,int))F_02076858)(object,29,zero);
            ((void (*)(int,int,int))F_02076858)(object,29,3);
            ((void (*)(int,int,int))F_02076858)(object,30,zero);
            state->timer = zero; state->step = zero; PHASE++;
        }
        break;
    case 8:
        state->step++;
        if (state->step % 8 == 0) {
            state->timer++;
            if ((u32)state->timer > 5) state->timer = zero;
        }
        ((void (*)(int,int,int))F_02076858)(object,29,zero);
        if ((u32)state->step >= 30) {
            ((void (*)(int,int,int))F_02076858)(object,28,1);
            ((void (*)(int,int,int))F_02076858)(object,31,1);
            ((void (*)(int,int,int))F_02076858)(object,29,1);
            ((void (*)(int,int,int))F_02076858)(object,29,4);
            ((void (*)(int,int,int))F_02076858)(object,30,1);
            state->timer = zero; state->step = zero;
            phaseAddress = &PHASE; nextPhase = *phaseAddress;
            goto incrementPhase;
        }
        break;
    case 9:
        state->timer = zero;
        ((void (*)(int,int,int))F_02076858)(object,29,zero);
        ((void (*)(int,int,int))F_02076858)(object,29,1);
        state->step++;
        if ((u32)state->step >= 30) {
            ((void (*)(int,int,int))F_02076858)(object,28,2);
            ((void (*)(int,int,int))F_02076858)(object,31,2);
            ((void (*)(int,int,int))F_02076858)(object,29,2);
            ((void (*)(int,int,int))F_02076858)(object,29,5);
            ((void (*)(int,int,int))F_02076858)(object,30,2);
            state->timer = zero; state->step = zero; PHASE++;
        }
        break;
    case 10: {
        state->timer = zero;
        ((void (*)(int,int,int))F_02076858)(object,29,zero);
        ((void (*)(int,int,int))F_02076858)(object,29,1);
        ((void (*)(int,int,int))F_02076858)(object,29,2);
        state->step++;
        if ((u32)state->step > 30) {
            int flags = ((Mm5Flag*)(g_fileFlagsIdx * sizeof(Mm5Flag) + (u32)&MM5_REC32[10]))->lo & 0x8000;
            if (flags == 0) func_02078638(0x1c5,0x2000);
            else if (flags != 0) func_02078638(0x1c8,0x2000);
            u8* const latePhaseAddress = &PHASE;
            state->timer = zero;
            unsigned long latePhase = *latePhaseAddress;
            state->step = zero;
            *latePhaseAddress = latePhase + 1;
        }
        break;
    }
    case 11:
        G2x_SetBlendAlpha_(0x04000050,16,14,16-state->step,16);
        state->step++;
        if ((u32)state->step >= 16) {
            ((void (*)(int,int,int))F_02076858)(object,32,zero);
            state->timer = zero; state->step = zero; PHASE++;
        }
        break;
    case 12:
        ((void (*)(u32, unsigned short, unsigned short, unsigned short, unsigned short))G2x_SetBlendAlpha_)(0x04000050,16,14,zero,16);
        state->step++;
        if ((u32)state->step >= 60) {
            state->timer = zero; state->step = zero; PHASE++;
            func_0204bbb8(); func_0204bb9c(); func_0207822c(1,zero);
        }
        break;
    case 13:
        state->step++;
        if ((u32)state->step >= 240) {
            func_02078394();
            if (state->flag) {
                ((void (*)(int,int,int))F_02076858)(object,2,zero);
                ((void (*)(int,int,int))F_02076858)(object,3,zero);
                ((void (*)(int,int,int))F_02076858)(object,4,zero);
            }
            func_02078F6C(0);
        }
        break;
    }
    g_0212c564();
    func_020830ec();
    func_0202903c();
}
#pragma opt_lifetimes reset

