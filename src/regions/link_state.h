#pragma once
// Finding out who takes part in link play. The game still works like on the GBA: it goes through the
// MultiSio library's calls and status flags, which now run on local wireless.

struct LinkPacket {                     // what the consoles send each other every frame
    unsigned char  command;             // +0x00  LinkCommand
    unsigned char  ready;               // +0x01  the sender has seen the same players for a while
    unsigned short data;                // +0x02
    unsigned char  pad04[0x30];
};
struct LinkState {                      // g_0212c9a8, 0x148 bytes
    unsigned char  mode;                // +0x00
    unsigned char  step;                // +0x01  LinkStep in func_02028280
    unsigned char  timer;               // +0x02
    unsigned char  players;             // +0x03  one bit per player, and LINK_PLAYERS_AGREED
    unsigned char  pad04[0x0c];
    LinkPacket     send;                // +0x10
    unsigned char  pad44[0x34];
    LinkPacket     received[4];         // +0x78  by player
};

enum LinkStep {
    LINK_STEP_WAIT_CONNECTION,
    LINK_STEP_START_DELAY,
    LINK_STEP_START,
    LINK_STEP_STARTED_DELAY,
    LINK_STEP_AGREE_ON_PLAYERS,
    LINK_STEP_DONE
};
enum LinkCommand {
    LINK_CMD_CONNECTING = 0x20,
    LINK_CMD_PLAYERS = 0x21
};
enum {
    LINK_DELAY = 20,                    // frames
    LINK_PLAYER_MASK = 0xf,
    LINK_2_PLAYERS = 0x3,
    LINK_3_PLAYERS = 0x7,
    LINK_4_PLAYERS = 0xf,
    LINK_PLAYERS_AGREED = 0x40
};
// gMultiSioStatusFlags
enum {
    MULTI_SIO_RECV_ID_MASK = 0xf,       // a packet came in from these players
    MULTI_SIO_CONNECTED_ID0 = 0x100
};

// LinkState's fields as elements of the byte array the game's code uses: through the struct, the compiler
// keeps values in registers that the original loads again.
#define gLinkStep            g_0212c9a8[1]
#define gLinkTimer           g_0212c9a8[2]
#define gLinkPlayers         g_0212c9a8[3]
#define gLinkSendCommand     g_0212c9a8[0x10]
#define gLinkSendReady       g_0212c9a8[0x11]
#define gLinkSendData        (*(u16*)(g_0212c9a8 + 0x12))
#define LINK_RECEIVED_COMMAND(player) g_0212c9a8[0x78 + (player) * 0x34]
#define LINK_RECEIVED_READY(player)   g_0212c9a8[0x79 + (player) * 0x34]

#define gMultiSioStatusFlags data_0212c530
#define gLocalPlayer         data_0212c504
#define MultiSioStart        func_0204edc4
#define Link_AllPlayersSent  func_02029828      // (command): in this frame's packets
#define Link_RestartOnError  func_020281b0
#define Link_RestartIfPlayersChanged func_02028240
#define Game_IsWireless      _Z11Game_IsBusyv   // (context): players on several consoles

// Exchanging the players' progress (func_020284fc). The packets hold it from +0x04 on.
struct LinkProgress { unsigned int lo; unsigned int hi; };      // progress bits, FileFlag in the mm5 code
struct LinkProgressPacket {
    unsigned char  command;             // +0x00  LINK_CMD_PROGRESS
    unsigned char  pad01[3];
    LinkProgress   progress;            // +0x04
    unsigned char  pad0c[0x18];
    unsigned int   unk24_0 : 23;        // +0x24
    unsigned int   mode : 7;            // SrcB::mode of the sender's file
    unsigned int   unk24_30 : 2;
    unsigned char  pad28[0xc];
};
struct LinkProgressState {              // LinkState with those packets
    unsigned char      pad00[3];
    unsigned char      players;         // +0x03
    unsigned char      pad04[0x0c];
    LinkProgressPacket send;            // +0x10
    unsigned char      pad44[0x34];
    LinkProgressPacket received[4];     // +0x78  by player
};
struct SaveFileProgress { LinkProgress progress; unsigned char rest[0x48]; };   // the start of a save file, SrcB
struct SaveFileMode { unsigned char mode; unsigned char rest[0x4f]; };          // the same files from +0x48
struct SaveFileSelection { unsigned char pad00[4]; unsigned char file; };
typedef char LinkProgressPacket_size_check[sizeof(LinkProgressPacket) == 0x34 ? 1 : -1];

enum { LINK_CMD_PROGRESS = 0x30 };
enum { LINK_PLAYER_0 = 1, LINK_PLAYER_1 = 2, LINK_PLAYER_2 = 4, LINK_PLAYER_3 = 8 };    // LinkState::players
enum LinkResult {                       // for Link_EndMode; 0 while a mode is running
    LINK_RESULT_DONE = 1,
    LINK_RESULT_NO_PLAYERS = 5
};
#define gLinkProgress        ((LinkProgressState*)g_0212c9a8)
#define gSaveFiles           ((SaveFileProgress*)g_021350b0)
#define gSaveFileModes       ((SaveFileMode*)(data_021350dc + 0x1c))
#define gSaveFileSelection   ((SaveFileSelection*)g_02171df8)
#define Link_EndMode         func_020280ac      // (result)
#define Link_CheckConnection func_02029968      // (command): the link error screen if the others stop answering
#define Player_SetProgress   func_020284d4      // (player, progress lo, hi, mode)
