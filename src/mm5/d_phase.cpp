// Slice d of the main-mode-5 cluster: the two "long timer" phase machines, the wireless-role
// dispatcher, the "a player joined" handshake, the cursor/scroll animator, the file-slot icon
// installer and the player-entity spawner.
//
// Data recovered here:
//   0x020DC66C  u32[4]  0x0207A3E4's per-frame wait table (copied onto the stack)
//   0x020DC690  u32[7]  0x0207A790's per-frame wait table
//   0x020DC67C  u16[10] 0x0207AD60's cursor-delta table (copied pair-swapped onto the stack)
//   0x0212C648            block: +0x20 s16 cursor, +0x22 s16 smoothed cursor, +0x00 object ptr
//   0x0212C75C            BG block: +0x16/+0x18/+0x22/+0x24/+0x2E/+0x30 u16 scroll outputs
//   0x021349C0            widget block: +0x04/+0x06 u16 timers, +0x0A u8, +0x20/+0x26 u16
//   0x021350B0            0x50-byte file-icon record array
//   0x0212CEB0..0x0212CEDC  0x94-stride player-entity tables
//
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "../region.h"
#include "d_cursor_anim.h"
#include "d_leave_prompt.h"

extern "C" void func_0202a39c(...);


// 0x0212CEB0: the 0x94-byte per-player records (En_table); +0x28 is dsd's En_fxTable.
struct Ent5;
struct Player94 {
    u8 pad0[2];
    u8 f2;             // +0x02 bit 0x20: joined as a late entrant
    u8 pad3;
    u8 f4;             // +0x04
    u8 pad5[0xa];
    u8 fF;             // +0x0F
    u8 pad10[0x18];
    Ent5* fx;          // +0x28 the template entity
    Ent5* ent;         // +0x2C the live entity
    u8 pad30[0xe];
    u8 colour : 2;     // +0x3E
    u8 : 6;
    u8 pad3f[0x55];
};
extern "C" Player94 En_table[];

extern "C" void func_0207b400(...);

extern "C" void func_0207b190(...);

typedef void (*Ent5Fn)(u8*);
extern "C" const Ent5Fn data_020dc71c[];   // 0x020DC71C  per-state handlers
extern "C" u8 data_0212c4b8;               // 0x0212C4B8
extern "C" int Func_020857c8(u8*);         // 0x020857C8  thumb
extern "C" const u8 data_020dc707[];


extern "C" const u8 data_020dc704[];



extern "C" void Ent_Free(...);

// 8-byte per-file record at 0x0212C7F0 and the 0x50-byte icon record it seeds.
struct Rec8 { u32 w; u8 b4, b5; u16 h6; };
struct Icon50 { u32 w; u8 b4, b5; u16 h6; u8 pad[0x40]; u8 tail[8]; };
extern "C" u8 Slot50_table[];
extern "C" u8 g_02171df8[];
extern "C" u8 data_0212c7f0[];
extern "C" u8 data_0212c858[];

extern "C" void func_02015af8(const void*, void*, u32);

extern "C" int func_020a7410(u8);

extern "C" void data_020dc67c(...);

extern "C" void func_020a22cc(...);

extern "C" void _Z20FileIcon_LoadPalettev(...);

extern "C" void func_020a1d20(...);

extern "C" void _Z15FileIcon_Createiiii(...);

extern "C" int func_0207aeec(int arg);

extern "C" void func_02082ee0(...);

extern "C" void Pad_SetBlend(...);

extern "C" void func_0209b9cc(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void GetWirelessSession(...);

extern "C" void Game_MgrCheck(...);

extern "C" void func_02090ecc(...);

extern "C" void wifi_PowerOffReset(...);

extern "C" void func_0202a60c(...);

extern "C" void func_0204a048(...);

extern "C" void func_0204a0b4(...);

extern "C" void Msg_ResetAll(...);

extern "C" void _Z19Screen3_SetVariant2v(...);

extern "C" void func_020827a8(...);

extern "C" const u32 data_020dc690[];

extern "C" void func_0204bbb8(...);

extern "C" void func_0204bb9c(...);

extern "C" const u32 data_020dc66c[];

extern "C" void func_02028fe8(...);

extern "C" void a5_sound(...);

extern "C" void F_02076858(...);

extern "C" void func_0207822c(...);

extern "C" void func_0207ad60(void);


extern "C" void func_0202903c(...);

// ---- symbols mm5.h does not declare, or declares with an unusable signature ----------------
extern "C" void func_0207822C(int, int);      // 0x0207822C
extern "C" u8*  g_0212C9A8;       // 0x0212C9A8  name-entry state block
extern "C" u8*  g_0212C7F6;       // 0x0212C7F6  u16 field at +6 of the per-file flag record
extern "C" u8*  g_021350B0;       // 0x021350B0  0x50-stride icon record array
extern "C" u8*  g_0212C858;       // 0x0212C858  4 bytes copied into icon+0x48
extern "C" u8   d_020DC704[];     // 0x020DC704
extern "C" u8   d_020DC707[];     // 0x020DC707
extern "C" const u32 tab_020DC66C[4]; // 0x020DC66C
extern "C" u8*  g_0212C5AC_blk;
// Named objects (not pointers) for the blocks this file STORES into.  mwcc will not CSE a
// load across a store whose destination is reached through a pointer or a literal, but it
// will across a store to a named object -- so the store destinations are spelled as objects.
extern "C" u8  g_obj_0212C9A8[];  // 0x0212C9A8  name-entry state block
extern "C" u16 g_blk_021349C0[];  // 0x021349C0  widget/timer block, u16-indexed
extern "C" u8  g_obj_0212C648[];  // 0x0212C648  cursor block
extern "C" u16 g_u16_0212C58C[];  // 0x0212C58C  4 u16, fanned out by 0x0207abb4
extern "C" u8  g_obj_02171D58[];  // 0x02171D58  widget block (W_TICK lives at +0x18)    // 0x0212C5AC  byte +0 is a flag, +0xC is a word
extern "C" const u32 tab_020DC690[7]; // 0x020DC690
extern "C" const u16 tab_020DC67C[10];// 0x020DC67C

extern "C" int  f_02028FE8(void);  // 0x02028FE8  (mm5.h declares it void; callers test it)
extern "C" void func_02076FE0(u32); // 0x02076FE0
extern "C" void func_02076858(int, int, u8); // 0x02076858
extern "C" void func_02078394(void);// 0x02078394
extern "C" void func_02079068(void);// 0x02079068
extern "C" void func_020783D8_3(int, int, int); // 0x020783D8 (3-arg form)
extern "C" void func_0204BE88_0(void);           // 0x0204BE88
extern "C" int  f_0202A39C(void);  // 0x0202A39C  returns the block it hands out
extern "C" void func_0204625C_4(int, int, void*, int); // 0x0204625C

// ---- local field shorthands ------------------------------------------------------------------
#define CUR_TBL  (g_blk_021349C0[0])      // g_021349C0[0]
#define CUR_SUB  (g_blk_021349C0[2])  // g_021349C0[2]
#define CUR_STEP (g_blk_021349C0[3])  // g_021349C0[3]
#define CUR_FLAG (g_021349C0[10])
#define CUR_OBJ  (g_blk_021349C0[0x10])
#define CUR_ORG  (g_blk_021349C0[0x13])

#define CUR_X    (*(s16*)g_0212C648)      // 0x0212C648+0x00 cursor
#define CUR_Y    (*(s16*)(g_0212C648+0x20))
#define CUR_YS   (*(s16*)(g_0212C648+0x22))
#define W_TICK   (*(s32*)(g_obj_02171D58+0x18))

// 0x0212C75C scroll outputs
#define BG_16 (*(vu16*)((u8*)&g_0212C75C + 0x16))
#define BG_18 (*(vu16*)((u8*)&g_0212C75C + 0x18))
#define BG_22 (*(vu16*)((u8*)&g_0212C75C + 0x22))
#define BG_24 (*(vu16*)((u8*)&g_0212C75C + 0x24))
#define BG_2E (*(vu16*)((u8*)&g_0212C75C + 0x2E))
#define BG_30 (*(vu16*)((u8*)&g_0212C75C + 0x30))

// ---- the player entity, as far as this cluster touches it ------------------------------------
struct Ent5 {
    /* 0x00 */ u8  pad00[10];
    /* 0x0A */ u8  id;
    /* 0x0B */ u8  state;
    /* 0x0C */ u8  pad0C[8];
    /* 0x14 */ u8  slot;
    /* 0x15 */ u8  pad15[6];
    /* 0x1B */ u8  half;
    /* 0x1C */ u32 flags;
    /* 0x20 */ u8  face;
    /* 0x21 */ u8  pad21[7];
    /* 0x28 */ u16 f28;
    /* 0x2A */ u8  f2a;
    /* 0x2B */ u8  pad2B[5];
    /* 0x30 */ u8  pad30[6];
    /* 0x36 */ u8  f36;
    /* 0x37 */ u8  pad37[5];
    /* 0x3C */ u8  f3c;
    /* 0x3D */ u8  f3d;
    /* 0x3E */ u8  f3e;
    /* 0x3F */ u8  f3f;
    /* 0x40 */ u8  f40;
    /* 0x41 */ u8  f41;
    /* 0x42 */ u8  f42;
    /* 0x43 */ u8  f43;
    /* 0x44 */ u8  f44;
    /* 0x45 */ u8  f45;
    /* 0x46 */ u8  f46;
    /* 0x47 */ u8  pad47;
    /* 0x48 */ u32 f48;
    /* 0x4C */ u8  pad4C[16];
    /* 0x5C */ u16 f5c;
    /* 0x5E */ u8  pad5E[18];
    /* 0x70 */ u8  f70;
};

// Wait tables at 0x020DC66C / 0x020DC690, typed as structs so the copies compile to the
// ROM's `ldm`/`stm` block moves rather than counted loops.
struct Wait4 { u32 e[4]; };
struct Wait11 { u32 e[11]; };

extern "C" u8 g_0212c9a8[];
// 0x021349C0 widget/timer block: +4/+6 u16 timers, +0xA u8 flag
struct Blk49c0 { u8 pad0[4]; u16 h4; u16 h6; u8 pad8[2]; u8 b10; };
extern "C" Blk49c0 g_021349c0;
extern "C" u8 data_0212c4dc;
extern "C" void (*g_0212c564)(void);
extern "C" void func_020830ec(void);

// rom: 0x0207a3e4 func_0207a3e4 (Name5_Intro_Phase)
extern "C" u8 data_0212c504;
extern "C" u8 data_02171d58[];
extern "C" u8 g_0212c648[];
// Map screen cutscene that reveals area 5 (sub-mode 7): the BGM stops, the map flickers in, objects
// pop up one step at a time, the new background is shown with a message, then the map restarts.
// g_021349c0.h4 counts the frames of the phase, g_021349c0.h6 the steps inside it.
extern "C" void func_0207a3e4(void)
{
    enum {
        PHASE_START,
        PHASE_FIRST_OBJECT,
        PHASE_PAUSE,
        PHASE_NEXT_OBJECT,
        PHASE_SHOW_AREA,
        PHASE_MESSAGE
    };
    enum {
        AREA4_SHOWN = 0x800,        // progress flag: area 4 is already on the map
        MAP_OBJ = 0x46,             // object kind of everything drawn on the map
        BG_SIZE = 0x2000,
        BG_PLAIN = 0x1c4,           // map backgrounds, by which of areas 4 and 5 are on them
        BG_AREA4 = 0x1c5,
        BG_AREA5 = 0x1c7,
        BG_AREAS_4_5 = 0x1c8,
        SND_STOP_BGM = 0x80020000,
        SHAKE_FRAMES = 9            // starting index into func_0207ad60's scroll offsets
    };
    Wait4 stepWaits = *(const Wait4*)data_020dc66c;
    if (((int (*)(void))func_02028fe8)() == 0) return;
    func_02029650();
    *(u32*)(g_0212c9a8 + 0x3c) = 1;
    func_02079068();
    switch (data_0212c4dc) {
    case PHASE_START:
        if (g_021349c0.h4 == 0) {
            ((void (*)(u32))a5_sound)(SND_STOP_BGM);
            ((void (*)(u32))a5_sound)(0x22a);
        }
        if (*(u32*)(data_0212c7f0 + data_0212c504 * 8) & AREA4_SHOWN) func_02078638(BG_AREA4, BG_SIZE);
        else func_02078638(BG_PLAIN, BG_SIZE);
        g_021349c0.h6++;
        if (g_021349c0.h6 > 2) {
            g_021349c0.h6 = 0;
            g_021349c0.h4++;
        }
        if (g_021349c0.h4 > 6) {
            // The ROM reads the phase byte before clearing both timers.
            u8 phase = *(volatile u8*)&data_0212c4dc;
            g_021349c0.h4 = 0;
            g_021349c0.h6 = 0;
            data_0212c4dc = phase + 1;
        }
        break;
    case PHASE_FIRST_OBJECT:
        g_021349c0.h4++;
        if (g_021349c0.h4 == 30) {
            g_021349c0.h4 = 0;
            data_0212c4dc++;
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x18, 0);
            *(s32*)(data_02171d58 + 0x18) = SHAKE_FRAMES;
        }
        break;
    case PHASE_PAUSE:
        g_021349c0.h4++;
        if (g_021349c0.h4 == 9) {
            g_021349c0.h4 = 0;
            data_0212c4dc++;
        }
        break;
    case PHASE_NEXT_OBJECT:
        g_021349c0.h4++;
        if (g_021349c0.h4 != stepWaits.e[g_021349c0.h6]) break;
        g_021349c0.h4 = 0;
        if (g_021349c0.h6 >= 2) {
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x19, 0);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x19, 1);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x19, 2);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x19, 3);
        }
        // Both arms bump the step first; mwcc hoists the increment above the branch.
        if (g_021349c0.h6 == 3) {
            g_021349c0.h6++;
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x18, (u8)g_021349c0.h6);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x19, 7);
            *(s32*)(data_02171d58 + 0x18) = SHAKE_FRAMES;
            g_021349c0.h4 = 0;
            data_0212c4dc = PHASE_SHOW_AREA;
        } else {
            g_021349c0.h6++;
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 0x18, (u8)g_021349c0.h6);
            *(s32*)(data_02171d58 + 0x18) = SHAKE_FRAMES;
            data_0212c4dc = PHASE_PAUSE;
        }
        break;
    case PHASE_SHOW_AREA:
        g_021349c0.h4++;
        if (g_021349c0.h4 == 10) {
            if (*(u32*)(data_0212c7f0 + data_0212c504 * 8) & AREA4_SHOWN) func_02078638(BG_AREAS_4_5, BG_SIZE);
            else func_02078638(BG_AREA5, BG_SIZE);
        }
        if (g_021349c0.h4 == 120) {
            g_021349c0.h4 = 0;
            data_0212c4dc = PHASE_MESSAGE;
            // Rec8::h6 of the current player picks the message.
            if (*(u16*)(data_0212c7f0 + 6 + data_0212c504 * 8) >= 5) ((void (*)(int, int))func_0207822c)(2, 0);
            else ((void (*)(int, int))func_0207822c)(8, 0);
        }
        break;
    case PHASE_MESSAGE:
        g_021349c0.h4++;
        if (g_021349c0.h4 != 240) break;
        func_02078394();
        g_021349c0.h4 = 0;
        if (g_021349c0.b10 != 0) {
            // Area 6 is open too: put its objects back.
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 2, 0);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 3, 0);
            ((void (*)(int, int, int))F_02076858)(MAP_OBJ, 4, 0);
        }
        func_02078F6C(0);
        break;
    }
    *(u16*)(g_0212c648 + 0x20) = 8;
    func_0207ad60();
    g_0212c564();
    func_020830ec();
    func_0202903c();
}

// rom: 0x0207a790 func_0207a790 (Name5_Confirm_Phase)
extern "C" void func_0207a790(void)
{
    Wait11 w = *(const Wait11*)data_020dc690;
    if (((int (*)(void))func_02028fe8)() == 0) return;
    func_02029650();
    *(u32*)(g_0212c9a8 + 0x3c) = 1;
    func_02079068();
    switch (data_0212c4dc) {
    case 0:
        ((void (*)(int, int))func_0207822c)(g_021349c0.h6 & 0xff, 0);
        data_0212c4dc++;
        break;
    case 1:
        (g_021349c0.h4)++;
        if (g_021349c0.h4 != w.e[g_021349c0.h6]) break;
        func_02078394();
        func_0204bbb8();
        func_0204bb9c();
        if (g_021349c0.b10 != 0) {
            ((void (*)(int, int, int))F_02076858)(0x46, 2, 0);
            ((void (*)(int, int, int))F_02076858)(0x46, 3, 0);
            ((void (*)(int, int, int))F_02076858)(0x46, 4, 0);
        }
        if (g_021349c0.h6 == 0) func_02078F6C(0); else func_02078F6C(1);
        break;
    }
    g_0212c564();
    func_020830ec();
    func_0202903c();
}

// rom: 0x0207a8e4 func_0207a8e4 (Name5_Wireless_Phase)
// 0x02171D58 viewed as an object: +0 "session ended" flag, +4 u16 frame counter.  The struct
// symbol lets mwcc keep the block base in a register for the whole function, as the ROM does.
struct WirelessBlk { u8 ended; u8 pad1[3]; u16 frames; };
extern "C" WirelessBlk g_wirelessBlk;
// Map screen state that saves the file and leaves the map (sub-mode 10 of main mode 5): it saves, showing a
// message for two seconds if that fails, fades out, closes the wireless session if there is one, and then
// goes to the next main mode. data_0212c4dc is the phase, g_021349c0.h4 counts the frames of a phase.
extern "C" void func_0207a8e4(void)
{
    enum {
        PHASE_SAVE,
        PHASE_START_FADE,
        PHASE_FADE_OUT,
        PHASE_LEAVE,
        PHASE_SAVE_FAILED = 100
    };
    enum {
        SAVE_OK = 0,
        SAVE_FATAL_3 = 3,               // both send the game to MAIN_MODE_SAVE_ERROR
        SAVE_FATAL_4 = 4,
        MSG_SAVE_FAILED = 0xb,
        MSG_FRAMES = 120,
        FADE_FRAMES = 60,               // upper limit, counted once the fade itself is done
        MAIN_MODE_LOCAL = 7,            // no wireless session was closed
        MAIN_MODE_SAVE_ERROR = 0xb,
        MAIN_MODE_AFTER_WIRELESS = 0xc,
        BACKDROP_COLOR = 0x6739
    };
    enum {                              // WirelessSessionState
        WIRELESS_OFF = 0,
        WIRELESS_CLOSING = 3,
        WIRELESS_HOSTING = 8,
        WIRELESS_JOINED = 11,
        WIRELESS_RESETTING = 13,
        WIRELESS_FATAL_ERROR = 15
    };
    s32 saveResult;
    void *session;
    s32 sessionState;
    switch (data_0212c4dc) {
    case PHASE_SAVE:
        saveResult = func_0207aeec(data_0212c504);
        if (saveResult == SAVE_OK) {
            data_0212c4dc++;
            return;
        }
        if (saveResult == SAVE_FATAL_3 || saveResult == SAVE_FATAL_4) {
            ((void (*)(int))func_02082ee0)(MAIN_MODE_SAVE_ERROR);
            return;
        }
        ((void (*)(int, int))func_0207822c)(MSG_SAVE_FAILED, 0);
        data_0212c4dc = PHASE_SAVE_FAILED;
        g_021349c0.h4 = MSG_FRAMES;
        break;
    case PHASE_START_FADE:
        g_021349c0.h4 = 0;
        *(s32 *)(&g_0212C5AC + 0xc) = -1;
        ((void (*)(int, int))Pad_SetBlend)(3, 8);
        ((void (*)(int))func_0209b9cc)(0x888);
        g_wirelessBlk.frames = 0;
        data_0212c4dc++;
        break;
    case PHASE_FADE_OUT:
        if (((int (*)(void))func_02028fe8)() != 0 && g_021349c0.h4 < FADE_FRAMES) {
            if (g_wirelessBlk.frames == 8) {
                *(u16 *)((u8 *)&g_0212C75C + 0x68) = 0;
                *(u16 *)((u8 *)&g_0212C75C + 0x66) = 0;
            }
            g_wirelessBlk.frames++;
            if (g_0212C5AC != 0)        // still fading
                return;
            func_02029650();
            func_0202903c();
            g_021349c0.h4++;
            return;
        }
        data_0212c4dc++;
        break;
    case PHASE_LEAVE:
        GetGlobalContext();
        if (((int (*)(void))_Z11Game_IsBusyv)() != 0) {
            session = ((void *(*)(void))GetWirelessSession)();
            sessionState = ((s32 (*)(void *))Game_MgrCheck)(session);
            if (((int (*)(void *))func_02090ecc)(session) != 0)     // a request is in progress
                return;
            g_wirelessBlk.ended = 1;
            // 0x0212C4D4 is written through its address so that the flag clear below stays
            // ahead of the g_wirelessBlk.ended reload, as in the ROM.
            switch (sessionState) {
            case WIRELESS_OFF:
                break;
            case WIRELESS_CLOSING:
            case WIRELESS_RESETTING:
            case WIRELESS_FATAL_ERROR:
                return;
            case WIRELESS_HOSTING:
                ((void (*)(void *))wifi_PowerOffReset)(session);
                *(u8 *)REGW(0x0212c4d4, 0x0212c4b4, 0x0212c594) = 1;
                return;
            case WIRELESS_JOINED:
                *(u8 *)REGW(0x0212c4d4, 0x0212c4b4, 0x0212c594) = 1;
                return;
            default:
                ((void (*)(void *))wifi_PowerOffReset)(session);
                *(u8 *)REGW(0x0212c4d4, 0x0212c4b4, 0x0212c594) = 1;
                return;
            }
        }
        ((void (*)(void))func_0202a60c)();
        *(vu16 *)0x5000000 = BACKDROP_COLOR;
        g_021355A0 = BACKDROP_COLOR;
        ((void (*)(void))func_0204a048)();
        ((void (*)(void))func_0204a0b4)();
        ((void (*)(void))Msg_ResetAll)();
        *(u8 *)REGW(0x0212c4d4, 0x0212c4b4, 0x0212c594) = 0;
        if (g_wirelessBlk.ended == 0) {
            ((void (*)(int))func_02082ee0)(MAIN_MODE_LOCAL);
            ((void (*)(void))_Z19Screen3_SetVariant2v)();
            ((void (*)(int))func_020827a8)(3);
            data_0212c4dc = 1;          // the new mode starts in its phase 1
            return;
        }
        ((void (*)(int))func_02082ee0)(MAIN_MODE_AFTER_WIRELESS);
        break;
    case PHASE_SAVE_FAILED:
        g_021349c0.h4--;
        if (g_021349c0.h4 != 0)
            return;
        func_02078394();                // take the message down
        data_0212c4dc = PHASE_START_FADE;
        break;
    }
}

// rom: 0x0207abb4 func_0207abb4 (Name5_Join_Phase)
// 0x02171D7C: the join handshake object polled by func_020a1d20; +4 is the "accepted" flag.
struct JoinState { u8 pad0[4]; s8 accepted; };
extern "C" JoinState data_02171d7c;
extern "C" u16 g_0212c58c[4];
extern "C" u8 data_0212c504;
// Map screen state after Start is pressed: asks whether to leave the map, and once more to be sure. "No" to
// the first question or cancelling it goes back to the map, to the second one asks the first again. After
// two times yes the music fades out and the game is saved. The first player's keys count for everyone.
extern "C" void func_0207abb4(void)
{
    if (Keys_FrameReady() == 0)
        return;
    Keys_Update();
    gKeysPressed[1] = gKeysPressed[0];
    gKeysPressed[2] = gKeysPressed[0];
    gKeysPressed[3] = gKeysPressed[0];
    Prompt_Update(&gMapPrompt);
    GetGlobalContext();
    if (Game_IsWireless() == 0 || gLocalPlayer == 0)
        Prompt_LoadPalette();
    Map_UpdateScroll();
    g_0212c564();
    func_020830ec();
    Keys_Send();
    switch (gLeaveStep) {
    case LEAVE_STEP_ASK:
        if (Prompt_GetResult(&gMapPrompt) == PROMPT_CANCELLED) {
            gMapState = MAP_STATE_PLAY;
            return;
        }
        if (Prompt_GetResult(&gMapPrompt) != PROMPT_PICKED)
            return;
        if (gMapPrompt.cursor == LEAVE_CHOICE_NO) {
            gMapState = MAP_STATE_PLAY;
            return;
        }
        GetGlobalContext();
        if (Game_IsWireless() != 0)
            Prompt_Open(MSG_CONFIRM_LEAVE_WIRELESS, 4, 0);
        else
            Prompt_Open(MSG_CONFIRM_LEAVE_LOCAL, 6, 0);
        gLeaveStep = LEAVE_STEP_CONFIRM;
        break;
    case LEAVE_STEP_CONFIRM:
        if (Prompt_GetResult(&gMapPrompt) == PROMPT_CANCELLED) {
            Prompt_Open(MSG_ASK_LEAVE, 6, 0);
            gLeaveStep = LEAVE_STEP_ASK;
            return;
        }
        if (Prompt_GetResult(&gMapPrompt) != PROMPT_PICKED)
            return;
        if (gMapPrompt.cursor == LEAVE_CHOICE_NO) {
            Prompt_Open(MSG_ASK_LEAVE, 6, 0);
            gLeaveStep = LEAVE_STEP_ASK;
            return;
        }
        gMapState = MAP_STATE_SAVE_AND_LEAVE;
        gLeaveStep = 0;
        a5_sound(SOUND_BGM_FADE_OUT);
        break;
    }
}

// rom: 0x0207ad60 func_0207ad60 (Name5_CursorAnimate)
extern "C" u8 g_0212c75c[];
extern "C" void func_0207ad60(void)
{
    struct Layer { u16 control, x, y, pad6; u8* tiles; };
    struct Display {
        u8 pad00[8]; Layer bg[4];
        inline void SetY(int v) { u16 y = bg[3].y = v; bg[2].y = y; bg[1].y = y; }
    };
#define DISPLAY ((Display*)g_0212c75c)
#define CURSOR ((DPhaseCursorState*)g_0212c648)
#define TICKS ((DPhaseTickState*)data_02171d58)
    DPhaseCursorObject* obj = CURSOR->object;
    if (obj == 0) return;
    s16 target = obj->x - 0x78;
    if (target < -8) target = -8;
    if (target > 8) target = 8;
    int cursor = CURSOR->cursor;
    if (cursor != target && cursor - 1 != target && cursor + 1 != target)
        CURSOR->cursor = cursor < target ? cursor + 1 : cursor - 1;
    if (CURSOR->cursor == 6 && ((DPhaseWidgetState*)&g_021349c0)->object) CURSOR->cursor = 7;
    u16 x = DISPLAY->bg[3].x = CURSOR->cursor;
    DISPLAY->bg[2].x = x;
    DISPLAY->bg[1].x = x;
    DISPLAY->bg[1].x = x - ((DPhaseWidgetState*)&g_021349c0)->origin;
    target = obj->y - 0x48;
    if (target < -8) target = -8;
    if (target > -8) target = -8;
    int smooth = CURSOR->smooth;
    if (smooth != target) {
        if (smooth < target) smooth++;
        else smooth--;
        CURSOR->smooth = smooth;
    }
    DISPLAY->SetY(CURSOR->smooth);
    DPhaseDeltas deltas = *(const DPhaseDeltas*)data_020dc67c;
    int tick = TICKS->tick;
    if (tick == 0) return;
    u16 delta = deltas.values[tick--];
    u16 y = DISPLAY->bg[3].y + delta;
    TICKS->tick = tick;
    DISPLAY->SetY(y);
}

// rom: 0x0207aeec func_0207aeec (Name5_SlotInstallIcon)
// The per-file record at 0x0212C7F0 has an 8-byte stride, which the ROM shows twice: as an
// indexed load `ldr r3,[r2,r0,lsl #3]` for the leading word and as a materialised
// `add ip,r2,r0,lsl #3` for the byte and halfword fields.  The record base is computed ONCE
// in the ROM and used for all three reads, so it must be bound to a single local -- spelling
// the address expression twice leaves the base with only two uses.
// The final call is Mem_Copy(dst, src, n): four bytes out of the record's +0x48 field into
// the per-slot table at 0x0212C858.
extern "C" int func_0207aeec(int arg)
{
    Icon50* icon = &((Icon50*)Slot50_table)[g_02171df8[4]];
    Rec8* rec = &((Rec8*)data_0212c7f0)[arg];
    icon->w = ((Rec8*)data_0212c7f0)[arg].w;
    icon->b5 = rec->b5;
    icon->h6 = rec->h6;
    func_02015af8(data_0212c858 + arg * 4, icon->tail, 4);
    return func_020a7410(g_02171df8[4]);
}
// rom: 0x0207af58 func_0207af58 (IndirectCall_fn_020857c8_0207af58)
extern "C" int func_0207af58(u8* e)
{
    if (data_0212c4b8 == 0)
        data_020dc71c[e[0x14]](e);
    return Func_020857c8(e);
}

// Ent5::flags as the ROM's bitfield code reads it.
struct Ent5Flags { u32 b0 : 2; u32 : 4; u32 b6 : 2; u32 : 8; u32 b16 : 4; u32 : 12; };
#define E5F(e) (*(Ent5Flags*)&(e)->flags)
extern "C" void L_0208ab14(Ent5* e, Ent5* fx);   // 0x0208AB14 (Thumb)
extern "C" int  L_02085620(const u8* tbl);       // 0x02085620 (Thumb)
extern "C" void L_02085f98(Ent5* fx, int v);     // 0x02085F98 (Thumb)
extern "C" void List_Insert(Ent5* e);            // 0x02084180 (Thumb)

// Weapon_Start, the first tick of the weapon a player takes out: put it in the player's hands and start its attack, a
// slam or a swing (the player shouts), both stronger with a better sword. It goes away at once if the player isn't
// attacking any more.
extern "C" void func_0207af94(Ent5Actor* weapon)
{
    Ent5Actor* player = gEnt5Players[weapon->id].actor;
    if (gEnt5Players[weapon->id].weaponState == 0 && !(gEnt5Players[weapon->id].action & PLAYER_SLAMMING))
        goto free;
    gEnt5Players[weapon->id].weapon = weapon;
    gEnt5Players[weapon->id].f0f &= 2;
    weapon->visible = 1;
    weapon->palette = WEAPON_PALETTE;
    weapon->spriteBank = WEAPON_SPRITE_BANK;
    weapon->pushForce = WEAPON_PUSH_FORCE;
    weapon->collision = (player->collision + 1) | 0x20;
    weapon->f5c = player->f5c;
    weapon->hitBox = ((Ent5HitBox* (*)(int))Mem_AllocScratch)(sizeof(Ent5HitBox));
    weapon->attackType = ATTACK_SWING;
    weapon->f3f = 3;
    weapon->hit = weapon->hitCooldown = weapon->knockbackFrames = 0;
    weapon->state++;            // WEAPON_SWING
    weapon->f20 = player->f20;
    weapon->f1c_6 = player->f1c_6;
    weapon->direction = player->direction & 0xe;
    L_0208ab14((Ent5*)weapon, (Ent5*)player);
    if (gEnt5Players[weapon->id].action & PLAYER_SLAMMING) {
        weapon->collision &= 0x7f;
        weapon->f0b = 2;
        weapon->damage = gEnt5Players[weapon->id].swordLevel * 2 + 8;
        weapon->attackType = ATTACK_SLAM;
        weapon->state++;        // WEAPON_SLAM
        ((void (*)(Ent5Actor*))Weapon_TickSlam)(weapon);
    } else {
        weapon->damage = gEnt5Players[weapon->id].swordLevel * 2 + 4;
        ((void (*)(Ent5Actor*))Weapon_TickSwing)(weapon);
        Ent_PlaySfxAt((Ent5*)gEnt5Players[weapon->id].actor, gSwingVoices[Rand_PickWeighted(gSwingVoiceChances)]);
    }
    List_Insert((Ent5*)weapon);
    return;
free:
    ((void (*)(Ent5Actor*))Ent_Free)(weapon);
}
