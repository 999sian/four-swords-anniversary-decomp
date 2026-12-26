// Mode2_ActorUpdate's per-frame player check (0x02047e34): include after the Mode2 types
// in g_02045b74.cpp.
#ifndef G_02045B74_PLAYERS_H
#define G_02045B74_PLAYERS_H

static inline void Mode2_UpdatePlayers(void)
{
    unsigned char player;
    const Mode2Camera* camera;
    ((volatile Mode2Record*)((Mode2Record*)En_table))[0].bits.remote = 0;
    ((volatile Mode2Record*)((Mode2Record*)En_table))[1].bits.remote = 0;
    player = ((unsigned char*(*)())WmManager_instance)()[0];
    int offset = (short)player * (short)sizeof(Mode2Fx);
    camera = (const Mode2Camera*)REGW(0x212c648,0x212c628,0x212c708);
    if (camera->actor == ((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor) {
        short dx = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor->x - camera->x - 0x80);
        dx = (short)(dx * 2);
        short dy = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor->y - camera->y - 0x60);
        dy = (short)(dy * 2);
        if (dx >= 0x120 || dy >= 0xe0) {
            data_0212c584[player] |= 0x1000;
            MM06_SlotInit(player);
            ((Mode2Record*)(offset + (unsigned int)En_table))->bits.state |= 1;
        }
    }
    if (((unsigned char*(*)())WmManager_instance)()[1]) {
        unsigned char other = ((unsigned char*(*)())WmManager_instance)()[0] ^ 1;
        data_0212c584[other] |= 0x1000;
        mode2::En_fxTable[other].actor->flag3d = 0xfe;
        ((Mode2Record*)En_table)[other].bits.remote = 1;
    }
    if (((Mode2Record*)En_table)[0].bits.state && (data_0212c584[0] & 0x1000)) data_0212c584[0] &= 0x170c;
}

static inline void Mode2_CheckPlayer(unsigned char player)
{
int offset = (short)player * (short)sizeof(Mode2Fx);
const Mode2Camera* camera = (const Mode2Camera*)REGW(0x212c648,0x212c628,0x212c708);
if (camera->actor == ((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor) {
short dx = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor->x - camera->x - 0x80);
dx = (short)(dx * 2);
short dy = (short)((int(*)(int))func_02029a44)(((Mode2Fx*)(offset + (unsigned int)mode2::En_fxTable))->actor->y - camera->y - 0x60);
dy = (short)(dy * 2);
if (dx >= 0x120 || dy >= 0xe0) {
data_0212c584[player] |= 0x1000;
MM06_SlotInit(player);
((Mode2Record*)(offset + (unsigned int)En_table))->bits.state |= 1;
}
}
}

static inline void Mode2_RefreshSlot(int i)
{
if (data_0212c584[i] & 0x1000) {
MM06_SlotInit(i);
if (((Mode2Record*)En_table)[i].bits.state == 0) ((Mode2Record*)En_table)[i].anim = 0x2d;
}
}

#endif
