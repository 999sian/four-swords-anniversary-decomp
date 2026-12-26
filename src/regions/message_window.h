#pragma once
// The window a message is typed out in, character by character (the Win functions in s6_ent2.cpp). It
// draws on a text surface (Cls_0211ed28 in a5_class_0211c6e0.cpp) that points back to it at +0x38 and
// sets pauseFrames, pageState and the like as it meets the message's commands.

// MessageWindow::kind
enum { MSGWIN_BANNER = 2 };

struct MessageInterp;
struct MessageCommandObj;               // one command or run of characters: WinMsgOp in s6_ent2.cpp

struct MessageWindow {
    void*          surface;             // +0x00
    MessageInterp* interp;              // +0x04
    void*          messageContext;      // +0x08
    unsigned char  pad0c;
    unsigned char  voice;               // +0x0d  0 = types without a sound
    unsigned char  textSpeed : 4;       // +0x0e  index into gFramesPerChar
    unsigned char  unk0e_4 : 4;
    unsigned char  pad0f[3];
    unsigned short messageId;           // +0x12
    unsigned char  pad14[0x11];
    unsigned char  kind;                // +0x25
    unsigned char  pad26[0xa];
    short          command;             // +0x30  the command being typed
    short          commandPos;          // +0x32  and the character in it
    unsigned char  tileRows[4][30];     // +0x34
    unsigned char  padac[0x25];
    unsigned char  state;               // +0xd1
    unsigned char  pageState;           // +0xd2  not 0: typing waits
    unsigned char  padd3[7];
    signed char    charDelay;           // +0xda  the next character is due when it reaches 0
    unsigned char  paddb[2];
    unsigned char  pauseFrames;         // +0xdd  a pause in the message
    signed char    soundDelay;          // +0xde  until the typing sound can play again
    unsigned char  paddf[8];
    unsigned char  fastForward;         // +0xe7  A was held: twice the characters, five times as often
};
typedef char MessageWindow_command_check[((unsigned int)&((MessageWindow*)0)->command == 0x30) ? 1 : -1];
typedef char MessageWindow_state_check[((unsigned int)&((MessageWindow*)0)->state == 0xd1) ? 1 : -1];
typedef char MessageWindow_charDelay_check[((unsigned int)&((MessageWindow*)0)->charDelay == 0xda) ? 1 : -1];
typedef char MessageWindow_fastForward_check[((unsigned int)&((MessageWindow*)0)->fastForward == 0xe7) ? 1 : -1];

// The part of KmsgInterp (s3_Kmsg.h) that typing needs
struct MessageInterp {
    unsigned char       pad00[0x20];
    MessageCommandObj** commands;       // +0x20
    int                 commandCount;   // +0x24
};

enum { MSGWIN_KEY_A = 1 };              // gPlayerKeys

// g_entTick[0x11]: a player's number, valid if the top bit is set. Banners stop for that player.
enum { BANNER_HOLD_INDEX = 0x11, BANNER_HOLD_SET = 0x80, BANNER_HOLD_PLAYER = 3 };

#define gFramesPerChar          ((signed char*)(void*)data_020d7c18)   // 5, 3, 1
#define gPlayerKeys             g_0212c58c
#define gLocalPlayer            g_0212c504
#define TextSurface_ClearDrawn  func_020a0624    // (surface)
#define TextSurface_HasDrawn    ((int (*)(void*))func_020a0630)    // was a character drawn since?
#define Message_CanFastForward  WinHideCheck
