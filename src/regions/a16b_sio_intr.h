#pragma once
// What MultiSioIntr (func_0204f7ac in a16b.cpp) uses besides a16b_proto.h.
#include "a16b_proto.h"

enum {
    MULTI_SIO_SYNC_DATA = 0xfefe,       // the parent sends this ahead of every packet
    MULTI_SIO_PACKET_STRIDE = 28,       // room for each player's packet in the receive buffers, in bytes
    SIO_START = 0x80,                   // SIOCNT
    TIMER_START_WITH_INTR = 0xc0,       // TM3CNT_H
    INTR_FLAG_SERIAL = 0x80
};

#define SIOCNT_ERROR(cnt)       (((u32)(cnt) << 25) >> 31)      // bit 6

#define REG_SIOCNT_RAW          (*(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04))  // the RAM copy
#define REG_TIMER3_CNT          (*(volatile u16*)0x0400010e)
#define REG_IME                 (*(volatile u16*)0x04000208)

// The flags that tell a waiting thread which interrupts have happened, near the end of the DTCM
#define DTCM_START              0x02fe0000
#define DTCM_INTR_CHECK(dtcm)   (*(volatile u32*)((dtcm) + 0x3ff8))

#define wifi_GetHeap(session)   (*(u32*)((session) + 0x1c9c))   // 0 while the wireless session isn't set up

// Where the halfword that player `i` sent now belongs in the receive buffer
#define MULTI_SIO_RECV_WORD(i)  \
    (*(u16*)((u8*)gMultiSio.currentRecvBuf + (((i) * MULTI_SIO_PACKET_STRIDE) & ~1) + gMultiSio.recvBufCounter * 2))
