#pragma once
#include "a16b_packet.h"
extern "C" void Slot50_table(...);
extern "C" unsigned char g_021350b5[], g_021350f8[];
extern "C" unsigned short g_021350b6[];
extern "C" unsigned int g_021350c8[];
static inline void WirelessPacket_CopyFields(WirelessPacket* p, const Sel* sel)
{
    SrcB* slots;
    slots = (SrcB*)Slot50_table;
    short index = sel->idx;
    short stride = 80;
    p->flag1 = (*(u32*)((u8*)slots + index * stride) & 1) ? 1 : 0;
    p->flag200 = (slots[sel->idx].flags & 0x200) ? 1 : 0;
    p->flag400 = (slots[sel->idx].flags & 0x400) ? 1 : 0;
    p->flag1000 = (slots[sel->idx].flags & 0x1000) ? 1 : 0;
    u8* attributes = g_021350b5;
    u16* values = g_021350b6;
    u8* modes = g_021350f8;
    u32* extras = g_021350c8;
    p->attr2 = attributes[sel->idx * 80] >> 2;
    p->attr0 = attributes[sel->idx * 80];
    p->attr4 = attributes[sel->idx * 80] >> 4;
    p->value = *(u16*)((u8*)values + sel->idx * 80);
    p->mode = modes[sel->idx * 80];
    p->reserved = 0;
    p->extra = *(u32*)((u8*)extras + sel->idx * 80);

}
