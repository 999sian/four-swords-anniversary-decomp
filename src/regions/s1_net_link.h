#pragma once
// The link-play objects func_0202903c (s1_drv.cpp) works on, with their whole types. Declared this way the
// compiler addresses a member as symbol + offset, as the ROM's literal pool does.
struct NetPacket {                      // what the consoles send each other every frame
    unsigned char  command, ready;
    unsigned short keys;
    unsigned short history[4];          // +0x04  the keys of the last frames
    unsigned int   frame;               // +0x0C
    unsigned char  pad10[0x14];
    unsigned int   panel : 2;           // +0x24
    unsigned int   f24_2 : 30;
    unsigned char  pad28[0xc];
};
struct NetLink {                        // 0x0212c9a8, 0x148 bytes
    unsigned char  pad00[0x10];
    NetPacket      send;                // +0x10
    NetPacket      next;                // +0x44  copied to send at the end of a frame
    NetPacket      received[4];         // +0x78  by player
};
struct NetPlayer {                      // 0x0212ceb0, by player
    unsigned char  pad00[0x28];
    unsigned int   actor;               // +0x28
    unsigned char  pad2c[0x10];
    unsigned char  inputLocked;         // +0x3C
    unsigned char  pad3d[0x57];
};
struct NetFlags { unsigned char pad00[0x11], busy, f12, locked; };  // 0x0212c5bc
namespace netlink {
extern "C" NetLink        g_0212c9a8;
extern "C" NetPlayer      En_table[4];              // 0x0212ceb0
extern "C" NetFlags       g_entTick;                // 0x0212c5bc
extern "C" unsigned short data_02134cb0[4][16];     // the last 16 frames of keys, by player
extern "C" unsigned short data_0212c514;            // keys held on this console
extern "C" unsigned short data_0212c58c[2];
extern "C" unsigned int   data_0212c648;            // the actor the camera follows
extern "C" unsigned char  g_mainMode;               // 0x0212c4e4
extern "C" unsigned char  data_0217d384;
}
#define gNetLink       netlink::g_0212c9a8
#define gNetPlayers    netlink::En_table
#define gNetFlags      netlink::g_entTick
#define gNetKeys       netlink::data_02134cb0
#define gNetPad        netlink::data_0212c514
#define gNetPadPlayer0 netlink::data_0212c58c[0]
#define gNetCamera     netlink::data_0212c648
#define gNetMainMode   netlink::g_mainMode
// The game reads this byte again each time, so it is read as volatile.
#define NET_LINK_STATE ((unsigned char)(*(volatile unsigned char*)&netlink::data_0217d384 & 0x7f))
// Bit 12 of a keys word: set while NET_LINK_STATE isn't 0.
#define NET_STATE_BIT  (NET_LINK_STATE ? 0x1000 : 0)
