#pragma once

// a16b.cpp's legacy `void func_0204ee64(void)` declarations predate its real signature
// (see main.cpp: int func_0204ee64(void*, int)): each one becomes the real declaration.

// This code is the GBA SDK's MultiSio link library, kept by the DS port. Without a wireless session it
// still runs on RAM copies of the GBA's serial registers; with one, it uses the session instead.

// The SDK's names for the functions and work area here, and the wireless calls they make.
// MultiSioMain is func_0204ee64.
#define MultiSioRecvDataCheck func_0204f4a8
#define gMultiSio multisio::data_0216fb38
#define gPlayerPlates multisio::data_0216fb34
#define wifi_GetConnectedMask Cls_0211b0cc__vptr_user14 // bit per console, the parent (bit 0) included
#define wifi_GetPlayerCount func_020922d0
#define wifi_IsEntryOpen func_02091e7c // parent only: can more children join?
#define wifi_GetSharedDataSize func_0209200c // of each console's data
#define wifi_GetSharingMask func_02092168 // bit per console whose data is shared
#define wifi_IsWaitingForPeers func_020921b0 // some of this frame's data is late
#define wifi_GetSharedData func_02092100 // what console `aid` sent, or 0
#define PlayerPlates_GetSlot _Z8GrpA_GetiPj // (aid, plates): the console's place in the order the players are listed in

// The serial registers' RAM copy: SIOMULTI0-3, then SIOCNT and SIOMLT_SEND.
#define gSioRegs data_02171e3c
enum { SIO_REG_CNT = 4, SIO_REG_SEND = 5 };
#define REG_SIOCNT_MULTI ((SioMultiCnt*)REGW(0x02171e44, 0x02171e24, 0x02171f04))
#define REG_TIMER3 (*(unsigned int*)0x0400010c)

// SIOCNT in multi-player mode.
struct SioMultiCnt {
    unsigned short baudRate : 2;
    unsigned short si : 1; // 0: parent, 1: child
    unsigned short sd : 1; // 1: every console is ready
    unsigned short id : 2;
    unsigned short error : 1;
    unsigned short enable : 1; // start / busy
    unsigned short data : 6;
    unsigned short ifEnable : 1;
    unsigned short unused : 1;
};
// SIOCNT and SIOMLT_SEND, read together.
struct SioMultiRegs {
    SioMultiCnt cnt;
    unsigned short send;
};

// Work area at data_0216fb38 (0x1b8 bytes with the packet buffers that follow).
struct MultiSioArea {
    unsigned char type;             // SIO_MULTI_PARENT or SIO_MULTI_CHILD
    unsigned char state;            // MULTI_SIO_CHECK_PARENT...
    unsigned char connectedFlags;   // players heard from so far
    unsigned char recvSuccessFlags; // players whose packet arrived this frame
    unsigned char syncSendFlag;     // a packet is ready to send
    unsigned char syncRecvFlag;     // a packet has been received
    unsigned char startFlag;
    unsigned char hardError;
    unsigned char recvAvailableCounter;
    unsigned char idleFrames;       // frames since the last transfer
    unsigned char unk0A;
    unsigned char sendFrameCounter;
    unsigned char unk0C[8];
    unsigned int sendBufCounter;
    unsigned int recvBufCounter;
    void* nextSendBuf;
    void* currentSendBuf;
    void* currentRecvBuf;
    void* lastRecvBuf;
    void* recvCheckBuf;
};

enum {
    MULTI_SIO_PLAYERS_MAX = 4,
    MULTI_SIO_BLOCK_WORDS = 13,  // transfers per packet, when the buffer counters stop
    MULTI_SIO_SYNC_FRAMES = 8,   // frames connected before received data counts as available
    MULTI_SIO_TIMER_COUNT = 0x6e8b
};
// gMultiSio.type
enum { SIO_MULTI_CHILD = 0, SIO_MULTI_PARENT = 8 };
// gMultiSio.state
enum { MULTI_SIO_CHECK_PARENT = 0, MULTI_SIO_CONNECTING = 1, MULTI_SIO_CONNECTED = 2 };
// Game_MgrCheck results.
enum { WIRELESS_PARENT_SHARING = 8, WIRELESS_CHILD_SHARING = 11 };

// Status flags MultiSioMain returns; the low nibble is the players whose data arrived.
enum {
    MULTI_SIO_PARENT = 0x80,
    MULTI_SIO_CONNECTED_SHIFT = 8, // nibble of connected players
    MULTI_SIO_HARD_ERROR = 0x1000,
    MULTI_SIO_RECV_AVAILABLE = 0x8000
};

// gPlayerPlates: who is in the wireless session, and the order they are listed in.
struct PlayerPlates {
    unsigned int players : 4; // bit per console
    unsigned int order : 3;   // which of the player permutations is used
    unsigned int entryOpen : 1;
    unsigned int unk8 : 24;
};

// One packet of the serial link.
struct MultiSioPacket {
    unsigned char frameCounter;
    unsigned char recvErrorFlags;  // connected players whose last packet didn't arrive
    unsigned short checkSum;       // makes the packet's halfwords add up to -15
    unsigned short data[10];
};
enum { MULTI_SIO_PACKET_WORDS = 12, MULTI_SIO_DATA_SIZE = 20 };

// A save slot's record in Slot50_table.
struct SaveSlot {
    unsigned int flags;            // SAVE_SLOT_MEDAL_0...
    unsigned char unk04;
    unsigned char bestKeys;        // best key held for each stage, two bits each
    unsigned short wins;
    unsigned short name[8];
    unsigned int totalRupees;
    unsigned char unk1C[0x2c];
    unsigned char unk48;
    unsigned char unk49[7];
};
// SaveSlot.flags: the medals, in the order the player panel shows them.
enum {
    SAVE_SLOT_MEDAL_0 = 0x2,
    SAVE_SLOT_MEDAL_1 = 0x1,
    SAVE_SLOT_MEDAL_2 = 0x200,
    SAVE_SLOT_MEDAL_3 = 0x400,
    SAVE_SLOT_MEDAL_4 = 0x1000
};

// What each player sends the others every frame; the receivers keep them in g_stageSlots.
struct PlayerSendData {
    unsigned char input[MULTI_SIO_DATA_SIZE]; // the only part the serial link sends
    unsigned short name[8];
    struct {
        unsigned int colour : 2;
        unsigned int medal0 : 1;
        unsigned int medal1 : 1;
        unsigned int medal2 : 1;
        unsigned int medal3 : 1;
        unsigned int medal4 : 1;
        unsigned int bestKey1 : 2; // bits 2-3 of SaveSlot.bestKeys
        unsigned int bestKey0 : 2; // bits 0-1
        unsigned int bestKey2 : 2; // bits 4-5
        unsigned int wins : 10;
        unsigned int unk48 : 7;    // SaveSlot.unk48
        unsigned int unused : 2;
    } info;
    unsigned int totalRupees;
    unsigned int unk2C;
    unsigned int plates;           // the parent's gPlayerPlates
};

// The globals with these types; a16b.cpp declares them with its older ones.
namespace multisio {
extern "C" MultiSioArea data_0216fb38;
extern "C" PlayerPlates data_0216fb34;
}

// Player-plate word at 0x0216fb34: connected-player nibble and the link flag.
struct PlateBits {
    unsigned int players : 4;
    unsigned int f4 : 3;
    unsigned int linked : 1;
    unsigned int f8 : 24;
};

#define func_0204ee64(...) func_0204ee64_legacy(void); extern "C" int func_0204ee64(void* slots, int flag)
