#ifndef G_02045B74_MODE2_H
#define G_02045B74_MODE2_H

#include "region.h"
extern "C" void MM06_SlotInit(...);
extern "C" void En_fxTable(...);
extern "C" void func_02029a44(...);
extern "C" unsigned char En_table[];
extern "C" unsigned short data_0212c584[];

struct Mode2SlotBits { unsigned char low:4; unsigned char state:3; unsigned char remote:1; };
struct Mode2Record {
    unsigned char pad0[0x28];
    void* actor;
    unsigned char pad2c[4];
    unsigned char anim;
    unsigned char pad31[0x5a];
    Mode2SlotBits bits;
    unsigned char pad8c[8];
};
struct Mode2Actor {
    unsigned char pad0[0x32]; short x;
    unsigned short pad34; short y;
    unsigned char pad38[5]; unsigned char flag3d;
};
struct Mode2Camera { Mode2Actor* actor; unsigned char pad4[0x1c]; short x, y; };
struct Mode2Fx { Mode2Actor* actor; unsigned char tail[0x90]; };

static inline void Mode2_CheckOffscreen(unsigned char player)
{
    const Mode2Camera* camera = (const Mode2Camera*)REGW(0x212c648,0x212c628,0x212c708);
    Mode2Fx* fx = (Mode2Fx*)En_fxTable;
    if (camera->actor == fx[player].actor) {
        short dx = (short)((int(*)(int))func_02029a44)(fx[player].actor->x - camera->x - 0x80);
        dx = (short)(dx * 2);
        short dy = (short)((int(*)(int))func_02029a44)(fx[player].actor->y - camera->y - 0x60);
        dy = (short)(dy * 2);
        if (dx >= 0x120 || dy >= 0xe0) {
            data_0212c584[player] |= 0x1000;
            MM06_SlotInit(player);
            ((Mode2Record*)En_table)[player].bits.state |= 1;
        }
    }
}

extern "C" void WmManager_instance(...);
static inline void Mode2_HandlePlayers(Mode2Record* records, unsigned short* keys, const Mode2Camera* camera, Mode2Fx* fx)
{
            ((volatile Mode2Record*)records)[0].bits.remote = 0;
            ((volatile Mode2Record*)records)[1].bits.remote = 0;
            unsigned char player = ((unsigned char*(*)())WmManager_instance)()[0];
            if (camera->actor == fx[player].actor) {
                short dx = (short)((int(*)(int))func_02029a44)(fx[player].actor->x - camera->x - 0x80);
                dx = (short)(dx * 2);
                short dy = (short)((int(*)(int))func_02029a44)(fx[player].actor->y - camera->y - 0x60);
                dy = (short)(dy * 2);
                if (dx >= 0x120 || dy >= 0xe0) {
                    keys[player] |= 0x1000;
                    MM06_SlotInit(player);
                    records[player].bits.state |= 1;
                }
            }
            if (((unsigned char*(*)())WmManager_instance)()[1]) {
                unsigned char other = ((unsigned char*(*)())WmManager_instance)()[0] ^ 1;
                keys[other] |= 0x1000;
                ((Mode2Fx*)En_fxTable)[other].actor->flag3d = 0xfe;
                records[other].bits.remote = 1;
            }
            if (records[0].bits.state && (keys[0] & 0x1000)) keys[0] &= 0x170c;
}

static inline void Mode2_CheckOffscreenOffset(unsigned char player, int offset, const Mode2Camera* camera)
{
    Mode2Fx* fx = (Mode2Fx*)En_fxTable;
    if (camera->actor == ((Mode2Fx*)(offset + (unsigned int)fx))->actor) {
        short dx = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)fx))->actor->x - camera->x - 0x80);
        dx = (short)(dx * 2);
        short dy = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)fx))->actor->y - camera->y - 0x60);
        dy = (short)(dy * 2);
        if (dx >= 0x120 || dy >= 0xe0) {
            data_0212c584[player] |= 0x1000;
            MM06_SlotInit(player);
            ((Mode2Record*)(offset + (unsigned int)En_table))->bits.state |= 1;
        }
    }
}

#endif

