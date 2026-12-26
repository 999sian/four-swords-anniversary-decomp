#pragma once
struct DrvNetInput { unsigned char pad[0x44]; unsigned char state, ready; unsigned short keys[5]; unsigned int frame; };
struct DrvNetPacket { unsigned char state, ready; unsigned short keys, history[4]; unsigned int frame; unsigned char pad10[0x14]; unsigned int panel; };
struct DrvNetWireless { unsigned char slot, client; unsigned char pad2[0x12]; unsigned short keys, clear; };
struct DrvNetFlags { unsigned char pad[0x11]; unsigned char busy, pad12, locked; };
struct DrvNetActorInput { unsigned char pad[0x28]; unsigned int node; unsigned char pad2c[0x10]; unsigned char inputFlag; unsigned char rest[0x94-0x3d]; };
extern "C" unsigned char data_0217d384[];
struct DrvNetActive { unsigned char on : 7; unsigned char hi : 1; };
extern "C" unsigned char data_0212c514[];
extern "C" unsigned char data_0212ca54[];
extern "C" unsigned char data_0212c4e4[];
extern "C" unsigned char data_0212c5bc[];
extern "C" unsigned char data_0212ceb0[];
extern "C" unsigned char data_0212c58c[];
extern "C" unsigned char data_0212cf44[];
extern "C" unsigned char data_0212c648[];
extern "C" unsigned char data_02134cd0[];
extern "C" unsigned short data_0212c510;
struct DrvNetActorFlag { unsigned char inputFlag; unsigned char rest[0x93]; };
struct DrvNetActorNode { unsigned int node; unsigned char rest[0x90]; };
extern "C" unsigned char data_0212ceec[];
extern "C" unsigned char data_0212ced8[];
static inline unsigned int DrvNet_ExtBit(void) { return (unsigned char)(data_0217d384[0] & 127) ? 0x1000 : 0; }
extern "C" unsigned char data_0212c504;
// The extension bit for a link-state byte (bit 12 when its low seven bits are set).
static inline unsigned int DrvNet_ExtOf(const unsigned char* state) { return (unsigned char)(*state & 127) ? 0x1000 : 0; }
static inline int DrvNet_IsIdle(const unsigned char* state) { return (unsigned char)(*state & 127) == 0; }
// Push this frame's local pad word into the local player's ring and copy the last five into the input record.
static inline void DrvNet_PushLocalKeys(volatile DrvNetInput* input, unsigned short (*rings)[16], unsigned int frame)
{
    unsigned int ext = (unsigned char)(data_0217d384[0] & 127) ? 0x1000 : 0;
    unsigned char me = data_0212c504;
    rings[me][frame & 15] = *(unsigned short*)data_0212c514 | ext;
    input->keys[0] = rings[me][frame & 15];
    input->keys[1] = rings[me][(frame - 1) & 15];
    input->keys[2] = rings[me][(frame - 2) & 15];
    input->keys[3] = rings[me][(frame - 3) & 15];
    input->keys[4] = rings[me][(frame - 4) & 15];
}
// The same push, with the link-state byte and the frame counter passed in.
static inline void DrvNet_PushKeysAt(volatile DrvNetInput* input, unsigned short (*rings)[16], const unsigned char* active, const unsigned int* counter)
{
    unsigned int ext = (unsigned char)(*active & 127) ? 0x1000 : 0;
    unsigned char me = data_0212c504;
    unsigned short keys = *(unsigned short*)data_0212c514;
    unsigned int frame = *counter;
    rings[me][frame & 15] = keys | ext;
    input->keys[0] = rings[me][frame & 15];
    input->keys[1] = rings[me][(frame - 1) & 15];
    input->keys[2] = rings[me][(frame - 2) & 15];
    input->keys[3] = rings[me][(frame - 3) & 15];
    input->keys[4] = rings[me][(frame - 4) & 15];
}
// No wireless link: send the last four frames of player 1's ring with no local keys.
static inline void DrvNet_SendIdle(volatile DrvNetPacket* packet, volatile DrvNetInput* input, unsigned int frame)
{
    packet->history[1] = ((unsigned short*)data_02134cd0)[(frame - 2) & 15];
    packet->history[0] = ((unsigned short*)data_02134cd0)[(frame - 1) & 15];
    packet->history[2] = ((unsigned short*)data_02134cd0)[(frame - 3) & 15];
    packet->history[3] = ((unsigned short*)data_02134cd0)[(frame - 4) & 15];
    packet->state = input->state;
    packet->ready = 1;
    packet->frame = frame;
    packet->keys = 0;
}
extern "C" unsigned char data_0212c500[];
extern "C" void _Z13SetTileCursoriii(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void _Z9Panel_Geti(...);
extern "C" void* GetGlobalContext(...);
extern "C" unsigned char* WmManager_instance(...);
extern "C" int func_020296e8(unsigned int mask);
extern "C" void Link_Cancel(...);
extern "C" void func_02099620(...);
extern "C" void Rule_MarkRemove(...);
extern "C" void func_02093c48(...);
extern "C" void func_02093ef4(...);
extern "C" void func_02015af8(...);
struct DrvNetPad { unsigned short held; };
extern "C" unsigned char data_0212c9ec[];
extern "C" unsigned char data_0212c9b8[];

