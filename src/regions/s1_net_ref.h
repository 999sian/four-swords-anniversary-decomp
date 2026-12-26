// The link-input globals of func_0202903c (s1_drv.cpp), reached through symbols declared as functions:
// mwcc then assumes that a store through one of them can change any other, as the ROM's code does.
#pragma once
#include "s1_net_input.h"
namespace netref {
extern "C" void data_0217d384(...);
extern "C" void data_0212c504(...);
extern "C" void data_0212c514(...);
extern "C" void data_0212c538(...);
extern "C" void data_0212c5bc(...);
extern "C" void data_02134cb0(...);
extern "C" void data_02134cd0(...);
extern "C" void g_0212c9a8(...);
extern "C" void data_0212ca54(...);
extern "C" void data_0212ceb0(...);
extern "C" void data_0212cf44(...);
extern "C" void data_0212ced8(...);
extern "C" void data_0212ceec(...);
extern "C" void data_0212c648(...);
extern "C" void data_0212c4e4(...);
extern "C" void data_0212c500(...);
extern "C" void data_0212c58c(...);
extern "C" void data_0212c510(...);
extern "C" void data_0212c9ec(...);
extern "C" void data_0212c9b8(...);
}
#define NET_STATE    ((unsigned char*)netref::data_0217d384)            // link-state byte
#define NET_ME       ((unsigned char*)netref::data_0212c504)            // this console's player
#define NET_PAD      ((unsigned short*)netref::data_0212c514)           // keys held here
#define NET_FRAME    ((unsigned int*)netref::data_0212c538)             // frame counter
#define NET_FLAGS    ((DrvNetFlags*)netref::data_0212c5bc)
#define NET_RINGS    ((unsigned short (*)[16])netref::data_02134cb0)    // last 16 frames of keys, per player
#define NET_HISTORY  ((unsigned short*)netref::data_02134cd0)           // player 1's ring
#define NET_INPUT    ((DrvNetInput*)netref::g_0212c9a8)
#define NET_PACKET   ((DrvNetPacket*)netref::data_0212ca54)
#define NET_ACTORS   ((DrvNetActorInput*)netref::data_0212ceb0)
#define NET_LINKS    ((unsigned char*)netref::data_0212cf44)
#define NET_NODES    ((DrvNetActorNode*)netref::data_0212ced8)
#define NET_INFLAGS  ((DrvNetActorFlag*)netref::data_0212ceec)
#define NET_CURRENT  ((unsigned int*)netref::data_0212c648)
#define NET_MODE     ((unsigned char*)netref::data_0212c4e4)
#define NET_SUBMODE  ((unsigned char*)netref::data_0212c500)
#define NET_HELD     ((DrvNetPad*)netref::data_0212c58c)
#define NET_SETTING  ((unsigned short*)netref::data_0212c510)
#define NET_COPY_DST ((unsigned char*)netref::data_0212c9ec)
#define NET_COPY_SRC ((unsigned char*)netref::data_0212c9b8)
// Bit 12 is set while the link is busy
static inline unsigned int Net_Ext(void) { return (unsigned char)(*NET_STATE & 127) ? 0x1000 : 0; }
