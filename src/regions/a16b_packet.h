#pragma once
#include "../slot50.h"
struct WirelessPacket {
    unsigned char header[0x14];
    unsigned short name[8];
    unsigned int kind:2, flag2:1, flag1:1, flag200:1, flag400:1, flag1000:1;
    unsigned int attr2:2, attr0:2, attr4:2, value:10, mode:7, reserved:2;
    unsigned int extra;
    unsigned int unk2c;
    unsigned int id;
};
static inline unsigned int PacketSlotHasFlag(const SrcB* slots, const Sel* selected, unsigned int mask)
{
    return (slots[selected->idx].flags & mask) != 0;
}
