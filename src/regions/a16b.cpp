#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

// Script actor driven by the opcode table at data_021049e4.
struct ScrAct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u16 f8;
    u16 fa;
    u8* fc;
    u16* f10;
};

// 20-byte actor record, 8 slots at g_02134d30.
struct Rec {
    u32 a, b, c;
    u8* obj;
    u32 e;
};

struct Lo5 {
    u8 v : 5;
    u8 hi : 3;
};

struct G217d384 {
    u8 a, b, c;
    Lo5 f3;
    Lo5 f4;
};

struct Cam {
    u8 pad[0x18];
    u16 x;
    u16 y;
};

struct Ent {
    u8 pad[0x32];
    s16 x;
    u16 p34;
    s16 y;
    u8 pad2[0x10];
    s8* off;
};

extern "C" Rec g_02134d30[8];
extern "C" G217d384 g_0217D384;
extern "C" Cam g_cam;

// Power/wireless state block at data_0216fb38 (0x1b8 bytes).
struct Pw {
    u8 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fa, fb;
    u8 padc[8];
    u32 f14, f18;
    void* f1c;
    void* f20;
    void* f24;
    void* f28;
    void* f2c;
};

struct Ctl {
    u32 a : 2;
    u32 b : 1;
    u32 c : 29;
};

struct Ob {
    u8 pad[0xa];
    u8 f0a;
    u8 pad1[0x11];
    Ctl f1c;
    u8 pad2[0xa];
    u8 f2a;
    u8 f2b;
};

// 0x94-byte entity table entries.
struct EnT {
    u8 pad[0xd];
    u8 f0d;
    u8 rest[0x94 - 0xe];
};

extern "C" Pw data_0216fb38;
extern "C" u16 data_02171e3c[];
extern "C" u16 data_020d7d7c[];
extern "C" u16 data_0216f82c[];
extern "C" u8 data_0216fb68[], data_0216fb84[], data_0216fba0[], data_0216fc10[], data_0216fc80[];
extern "C" EnT En_table[];
extern "C" {
void func_0204ebdc(u16* p);
void func_0204ec38(u32* lo, u32* hi);
void func_0204eca4(u16 tile, u32 code);
unsigned int func_0204ecf8(void);
void func_0204ed00(void);
void func_0204edc4(void);
void func_0204ee08(void);
#include "a16b_proto.h"
#include "ent_overhead.h"
#include "a16b_sio_intr.h"
#include "a16b_area_ro.h"
#undef func_0204ee64
extern "C" int func_0204ee64(void* slots, int flag);
u16 func_0204f4a8(u8* a);
void func_0204f694(void);
void func_0204f7ac(void);
void func_0204f978(void);
u8 func_0204f994(int a, int b, int c);
void func_0204fa20(int i);
void func_0204fa60(u8* obj, u16 v);
void func_0204fa70(void* self, unsigned int value);
int func_0204fa78(ScrAct* s);
unsigned int func_0204fae4(void);
int func_0204faec(ScrAct* s);
int func_0204fb08(ScrAct* s);
int func_0204fb24(ScrAct* s);
int func_0204fb80(ScrAct* s);
int func_0204fbb0(ScrAct* s);
int func_0204fbfc(ScrAct* s);
int func_0204fc18(ScrAct* s);
int func_0204fc34(ScrAct* s);
int func_0204fc6c(ScrAct* s);
int func_0204fca8(ScrAct* s);
int func_0204fcc8(ScrAct* s);
unsigned int func_0204fcec(void);
int func_0204fcf4(ScrAct* s);
int func_0204fd20(ScrAct* s);
void func_0204fd40(u8* p);
u16 func_0204fd90(Ent* e);
u8 L_02086078(void* a, void* b);   // Thumb F_02086078 (|1 alias for the tail call)
void Ent_InheritDir(void* a, void* b);
u8 func_0204fdfc(Ent* a, Ent* b, s8 dx, s8 dy);
// +0x1C ctrl word: bits 30-31 "lane", mirrored into bits 14-15.
struct EntLane { u32 lo : 14; u32 shadow : 2; u32 mid : 14; u32 lane : 2; };
struct EntL { u8 pad[0x1c]; EntLane c; u8 pad2[0x12]; s16 x; u16 p34; s16 y; u8 pad3[0x18]; u16 f50; };
u32 func_0204fe54(EntL* e);
u32 func_0204ff68(EntL* e);
u8 func_02050200(Ob* o);
u8 func_02050280(Ob* o);
s16 func_020502e0(s16 a, s16 b);
s16 func_020502f8(s32 a, s32 b);
void Ent_RecalcBox(u8* src, u8* dst);

extern "C" u8 Slot50_table[];
extern "C" void* GetGlobalContext(void);

extern "C" void Cls_0211b0cc__vptr_user14(...);
extern "C" u16* wcscpy(u16*, const u16*);
extern "C" u32 func_0209200c(void*);

extern "C" int func_020922d0(void*);
extern "C" int _Z9Panel_Geti(int);
extern "C" u32 func_02092168(void*);

extern "C" void _Z18Plate_SetLowNibblejPj(...);
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" int func_020921b0(void*);

extern "C" void func_02015ae4(int v, void* dst, u32 size);
extern "C" void _Z15Plate_PickGlyphjPj(...);
extern "C" void func_02015af8(const void* src, void* dst, u32 size);
extern "C" u32* func_02092100(void*, int);

extern "C" u8* F_02076858(int, int, int);
extern "C" int Game_MgrCheck(void*);
extern "C" int func_02091e7c(void*);
extern "C" int _Z8GrpA_GetiPj(int, void*);
extern "C" void Ent_Free(...);
extern "C" u32 En_sharedState;
extern "C" u32 L_02083c8c(s16 x, s16 y, u32 mask);

extern "C" void lbl_0208ae78(...);
extern "C" void func_02021a94(u32, u32, int);
extern "C" void wifi_Reset(void*);
extern "C" void Cls_0211b0cc__vptr_user12(...);
extern "C" void func_02015d0c(void* src, void* dst, u32 size);
extern "C" void* GetWirelessSession(void);
extern "C" void MIi_CpuClear16(u16 v, void* dst, u32 size);
extern "C" int (*data_021049e4[])(ScrAct*);
extern "C" void Calls_fn_02015af8(...);
extern "C" void a5_sound(...);
extern "C" u32 g_entSlots[];
extern "C" void func_02049eb8(...);
extern "C" const s16 data_020d7e58[];
extern "C" void F_02086080(...);
extern "C" u32 L_02083e54(u32 tile);
extern "C" u8 g_0212c7c8[];
extern "C" s32 a5_alloc(s32, s32);
extern "C" void L_0208ae78(...);

// rom: 0x204ebdc func_0204ebdc
void func_0204ebdc(u16* p)
{
    u8* o = F_02076858(0xf, 2, 0);
    if (o == 0)
        return;
    *(u16*)(o + 0x32) = ((*p & 0x3f) << 4) | 8;
    *(u16*)(o + 0x36) = ((*p & 0xfc0) >> 2) | 8;
    *(u16*)(o + 0x50) = *p & 0xc000;
    L_0208ae78(o);
}

// rom: 0x204ec38 func_0204ec38
void func_0204ec38(u32* lo, u32* hi)
{
    hi--;
    while (*(u16*)hi == 0 && hi > lo)
        hi--;
    while (lo < hi) {
        if (*(u16*)lo == 0) {
            *lo = *hi;
            *hi = 0;
            while (*(u16*)hi == 0 && hi > lo)
                hi--;
        }
        lo++;
    }
}

// rom: 0x204eca4 func_0204eca4
void func_0204eca4(u16 tile, u32 code)
{
    int i;
    for (i = 0; i < 4; i++)
        if (code == data_020d7d7c[i])
            func_02021a94(data_0216f82c[i], tile, 0x4000);
}

// rom: 0x204ecf8 func_0204ecf8
unsigned int func_0204ecf8(void)
{ return 0; }

// rom: 0x204ed00 func_0204ed00
void func_0204ed00(void)
{
    void* w = GetWirelessSession();
    data_02171e3c[0xf] = 0;
    data_02171e3c[4] = 0x2000;
    *(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04) |= 0x4003;
    *(volatile u16*)REGW(0x02171e44, 0x02171e24, 0x02171f04) |= 8;
    func_02015ae4(0, &data_0216fb38, 0x1b8);
    data_0216fb38.f14 = 0xd;
    data_0216fb38.f18 = 0xd;
    data_0216fb38.f1c = data_0216fb68;
    data_0216fb38.f20 = data_0216fb84;
    data_0216fb38.f24 = data_0216fba0;
    data_0216fb38.f28 = data_0216fc10;
    data_0216fb38.f2c = data_0216fc80;
    if ((u32)(Game_MgrCheck(w) - 14) > 1)
        return;
    wifi_Reset(w);
}

// rom: 0x204edc4 func_0204edc4
void func_0204edc4(void)
{
    void* w = GetWirelessSession();
    if (data_0216fb38.f0 != 0)
        data_0216fb38.f6 = 1;
    if ((u32)(Game_MgrCheck(w) - 14) <= 1)
        wifi_Reset(w);
}

// rom: 0x204ee08 func_0204ee08
void func_0204ee08(void)
{
    void* w = GetWirelessSession();
    data_02171e3c[4] = 0x2003;
    *(volatile u32*)0x400010c = 0x6e8b;
    data_0216fb38.f6 = 0;
    if (Game_MgrCheck(w) < 2)
        return;
    wifi_Reset(w);
}

// rom: 0x204ee64 func_0204ee64
extern "C" PlateBits data_0216fb34;
// MultiSioMain: exchanges the players' data for this frame, storing what arrived in `slots`, and
// returns the link status flags (MULTI_SIO_...). With a wireless session it also keeps the player
// plates up to date, and resets the link when a player is lost, unless `keepOnPlayerLoss` is set.
extern "C" int func_0204ee64(void* slots, int keepOnPlayerLoss)
{
    u32 zero = 0;
    u32 one = 1;
    void* session = GetWirelessSession();
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        extern u8 g_mainBootFlag;
        SioMultiRegs sio;
        g_mainBootFlag = 0;
        sio = *(SioMultiRegs*)&gSioRegs[SIO_REG_CNT];
        switch (gMultiSio.state) {
        case MULTI_SIO_CHECK_PARENT:
            if (gMultiSio.recvBufCounter == MULTI_SIO_BLOCK_WORDS) {
                if (!sio.cnt.sd || sio.cnt.enable) break;
                if (!sio.cnt.si) {
                    // The parent starts the transfers, from its timer.
                    REG_SIOCNT_MULTI->ifEnable = 0;
                    REG_TIMER3 = MULTI_SIO_TIMER_COUNT;
                    gMultiSio.type = SIO_MULTI_PARENT;
                }
            }
            gMultiSio.state = MULTI_SIO_CONNECTING;
            // fall through
        case MULTI_SIO_CONNECTING:
            if (gMultiSio.connectedFlags) {
                if (gMultiSio.recvAvailableCounter < MULTI_SIO_SYNC_FRAMES) gMultiSio.recvAvailableCounter++;
                else gMultiSio.state = MULTI_SIO_CONNECTED;
            }
            // fall through
        case MULTI_SIO_CONNECTED:
            ((int (*)(u8*))MultiSioRecvDataCheck)((u8*)slots);
            break;
        }
        gMultiSio.sendFrameCounter++;
        bool badId = sio.cnt.id >= MULTI_SIO_PLAYERS_MAX;
        bool hardError = gMultiSio.hardError != 0;
        bool isParent = gMultiSio.type == SIO_MULTI_PARENT;
        return gMultiSio.recvSuccessFlags | (isParent << 7) | (gMultiSio.connectedFlags << MULTI_SIO_CONNECTED_SHIFT) |
               (hardError << 12) | (badId << 13) | ((gMultiSio.recvAvailableCounter >> 3) << 15);
    }
    int state = Game_MgrCheck(session);
    if (state == WIRELESS_PARENT_SHARING) {
        u32 received = (u16)((int (*)(u8*))MultiSioRecvDataCheck)((u8*)slots);
        u32 error = zero;
        int i;
        register s32 connected = ((s32 (*)(void*))wifi_GetConnectedMask)(session);
        u16 playerMask = (one << wifi_GetPlayerCount(session)) - 1;
        register u16 plates = gPlayerPlates.players;
        if (plates != connected) {
            for (i = error; i < MULTI_SIO_PLAYERS_MAX; i++) {
                int hadPlayer = (plates & (one << i)) ? one : zero;
                int hasPlayer = (connected & (one << i)) ? one : zero;
                // Add the player's plate, or remove it.
                if (hadPlayer == 0 && hasPlayer != 0) _Z18Plate_SetLowNibblejPj(i, (u32*)REGW(0x0216fb34, 0x0216fb14, 0x0216fbf4));
                else if (hadPlayer != 0 && hasPlayer == 0) _Z15Plate_PickGlyphjPj(i, (u32*)REGW(0x0216fb34, 0x0216fb14, 0x0216fbf4));
            }
        }
        if (wifi_IsEntryOpen(session) == 0) {
            gPlayerPlates.entryOpen = 0;
            // g_0212c7c8[0] is the game's player count.
            if (g_0212c7c8[0] != wifi_GetPlayerCount(session) && keepOnPlayerLoss == 0) {
                wifi_Reset(session);
                error = MULTI_SIO_HARD_ERROR;
            }
        } else {
            gPlayerPlates.entryOpen = 1;
        }
        return error | (received | MULTI_SIO_PARENT | (playerMask << MULTI_SIO_CONNECTED_SHIFT)) | MULTI_SIO_RECV_AVAILABLE;
    }
    if (state == WIRELESS_CHILD_SHARING) {
        u16 playerMask = (one << wifi_GetPlayerCount(session)) - 1;
        u16 received = ((int (*)(u8*))MultiSioRecvDataCheck)((u8*)slots);
        return (u32)(playerMask << MULTI_SIO_CONNECTED_SHIFT) | received | MULTI_SIO_RECV_AVAILABLE;
    }
    PlayerPlates* plates = &gPlayerPlates;
    plates->players = 0;
    plates->order = 0;
    plates->entryOpen = 0;
    plates->unk8 = 0;
    return MULTI_SIO_HARD_ERROR;
}

// rom: 0x204f1c0 func_0204f1c0
extern "C" u8 g_02171df8[];
struct StageTailSlot { u32 flags; u8 pad4, b5; u16 h6; u16 name[8]; u32 extra; u8 pad1[0x2c]; u8 mode; u8 pad2[7]; };
struct StageTailBits { u32 panel:2, b2:1, b3:1, b4:1, b5:1, b6:1, a:2, b:2, c:2, score:10, mode:7, reserved:2; };
struct StageTailRecord { u8 pad[0x14]; u16 name[8]; StageTailBits bits; u32 extra, pad2, plate; };
// MultiSioSendDataSet: fills in the selected save slot's part of this player's data and sends all of it to
// the other players: the first 20 bytes in a serial packet, or everything through the wireless session.
void func_0204f1c0(PlayerSendData* self)
{
    void* session = GetWirelessSession();
    void* context = GetGlobalContext();
    // selection[4] is the selected save slot; it is read again for each field.
    volatile u8* selection = g_02171df8;
    wcscpy(self->name, ((SaveSlot*)Slot50_table)[selection[4]].name);
    self->info.colour = _Z9Panel_Geti(*(u8*)REGW(0x0212c504,0x0212c4e4,0x0212c5c4)); // this player's number
    self->info.medal0 = (((SaveSlot*)Slot50_table)[selection[4]].flags & SAVE_SLOT_MEDAL_0) != 0;
    self->info.medal1 = (((SaveSlot*)Slot50_table)[selection[4]].flags & SAVE_SLOT_MEDAL_1) != 0;
    self->info.medal2 = (((SaveSlot*)Slot50_table)[selection[4]].flags & SAVE_SLOT_MEDAL_2) != 0;
    self->info.medal3 = (((SaveSlot*)Slot50_table)[selection[4]].flags & SAVE_SLOT_MEDAL_3) != 0;
    self->info.medal4 = (((SaveSlot*)Slot50_table)[selection[4]].flags & SAVE_SLOT_MEDAL_4) != 0;
    // SaveSlot's bestKeys, wins, unk48 and totalRupees, by offset: indexing the struct compiles differently.
    self->info.bestKey1 = *(u8*)((u8*)Slot50_table + 5 + selection[4]*0x50) >> 2;
    self->info.bestKey0 = *(u8*)((u8*)Slot50_table + 5 + selection[4]*0x50);
    self->info.bestKey2 = *(u8*)((u8*)Slot50_table + 5 + selection[4]*0x50) >> 4;
    self->info.wins = *(u16*)((u8*)Slot50_table + 6 + selection[4]*0x50);
    self->info.unk48 = *(u8*)((u8*)Slot50_table + 0x48 + selection[4]*0x50);
    self->info.unused = 0;
    self->totalRupees = *(u32*)((u8*)Slot50_table + 0x18 + selection[4]*0x50);
    if (_Z11Game_IsBusyv(context) == 0) {
        int sum = 0; u32 i;
        ((MultiSioPacket*)gMultiSio.nextSendBuf)->frameCounter = gMultiSio.sendFrameCounter;
        ((MultiSioPacket*)gMultiSio.nextSendBuf)->recvErrorFlags = gMultiSio.connectedFlags ^ gMultiSio.recvSuccessFlags;
        ((MultiSioPacket*)gMultiSio.nextSendBuf)->checkSum = 0;
        func_02015af8(self, (u8*)gMultiSio.nextSendBuf + 4, MULTI_SIO_DATA_SIZE);
        u16* words = (u16*)gMultiSio.nextSendBuf;
        for (i = 0; i < MULTI_SIO_PACKET_WORDS; i++) sum += words[i];
        words[1] = ~sum - 14; // checkSum
        gMultiSio.syncSendFlag = 1;
    } else {
        int state = Game_MgrCheck(session);
        if (state == WIRELESS_PARENT_SHARING || state == WIRELESS_CHILD_SHARING) {
            if (state == WIRELESS_PARENT_SHARING) self->plates = *(u32*)&gPlayerPlates;
            Cls_0211b0cc__vptr_user12(session, self);
        }
    }
}

// rom: 0x204f4a8 func_0204f4a8
// Collects the wireless rows into `buf`.  Not busy: swap the two row tables under IME-off, then for
// each of the four 28-byte rows whose 12 halfwords sum to -15 (a complete row) copy its payload to
// buf + row * 20, mark it in f3 and clear the table row.  Busy: when the session is in state 8 or 11,
// pull each pending port's payload into buf and return a mask of the slots used.
#define REG_IME (*(volatile u16*)0x04000208)
// MultiSioRecvDataCheck: stores the data the players sent in `slots` and returns whose arrived, a bit per slot.
// Over the serial link, that's the last received packets with a correct checksum, 20 bytes per player. With a
// wireless session, it's each console's PlayerSendData, in the order the players are listed in.
u16 func_0204f4a8(u8* slots)
{
    unsigned int (*stub)(void) = func_0204ecf8;     // does nothing here
    void* session = GetWirelessSession();
    int i;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        u8 received;
        void* checkBuf;
        volatile u32 unused = 0;
        stub();
        // Take the last received packets, with interrupts off.
        REG_IME;
        REG_IME = 0;
        checkBuf = gMultiSio.recvCheckBuf;
        gMultiSio.recvCheckBuf = gMultiSio.lastRecvBuf;
        gMultiSio.lastRecvBuf = checkBuf;
        received = gMultiSio.syncRecvFlag;
        gMultiSio.syncRecvFlag = 0;
        REG_IME;
        REG_IME = 1;
        gMultiSio.recvSuccessFlags = 0;
        if (received) {
            for (i = 0; i < MULTI_SIO_PLAYERS_MAX; i++) {
                // A MultiSioPacket; each has room for 14 halfwords.
                u16* words = (u16*)((u8*)gMultiSio.recvCheckBuf + ((i * 28) & ~1));
                int sum = 0;
                u32 j;
                for (j = 0; j < MULTI_SIO_PACKET_WORDS; j++)
                    sum += words[j];
                if ((s16)sum == -15) {
                    func_02015af8(words + 2, slots + i * MULTI_SIO_DATA_SIZE, MULTI_SIO_DATA_SIZE);
                    gMultiSio.recvSuccessFlags |= (u8)(1 << i);
                }
                func_02015ae4(0, words + 2, MULTI_SIO_DATA_SIZE);
            }
        }
        gMultiSio.connectedFlags |= gMultiSio.recvSuccessFlags;
        return gMultiSio.recvSuccessFlags;
    }
    {
        int state = Game_MgrCheck(session);
        if (state == WIRELESS_PARENT_SHARING || state == WIRELESS_CHILD_SHARING) {
            u32 size;
            u16 receivedSlots;
            int aid;
            u32* data;
            int slot;
            u32 sharingMask;
            size = wifi_GetSharedDataSize(session);
            sharingMask = wifi_GetSharingMask(session);
            receivedSlots = 0;
            if (wifi_IsWaitingForPeers(session) != 0)
                return 0;
            for (aid = 0; aid < MULTI_SIO_PLAYERS_MAX; aid++) {
                if (sharingMask & (1 << aid)) {
                    data = wifi_GetSharedData(session, aid);
                    if (data != 0) {
                        // The parent (0) is always first, and its data says where the others go.
                        slot = 0;
                        if (aid != 0)
                            slot = PlayerPlates_GetSlot(aid, &((PlayerSendData*)slots)->plates);
                        func_02015d0c(data, slots + slot * sizeof(PlayerSendData), size);
                        receivedSlots |= (u16)(1 << slot);
                    }
                }
            }
            return receivedSlots;
        }
    }
    return 0;
}

// rom: 0x204f694 func_0204f694
void func_0204f694(void)
{
 if(wifi_GetHeap((u8*)GetWirelessSession()))return;
 if(SIO_AREA_BYTES(u8,type)){
 if(!SIO_AREA_BYTES(u8,syncSendFlag)||!SIO_AREA_BYTES(u8,state)||!SIO_AREA_BYTES(u8,startFlag))return;
 SIO_AREA_BYTES(u32,recvBufCounter)=-1;
 void* swap=SIO_AREA_BYTES(void*,lastRecvBuf);
 SIO_AREA_BYTES(void*,lastRecvBuf)=SIO_AREA_BYTES(void*,currentRecvBuf);
 u32 cnt=((volatile u16*)gSioRegs)[SIO_REG_CNT];
 SIO_AREA_BYTES(void* volatile,currentRecvBuf)=swap;
 cnt<<=25;
 ((volatile u16*)gSioRegs)[SIO_REG_SEND]=MULTI_SIO_SYNC_DATA;
 void* next=SIO_AREA_BYTES(void*,nextSendBuf);
 swap=SIO_AREA_BYTES(void*,currentSendBuf);
 SIO_AREA_BYTES(void*,currentSendBuf)=next;
 SIO_AREA_BYTES(void*,nextSendBuf)=swap;
 SIO_AREA_BYTES(u8,syncSendFlag)=0;
 SIO_AREA_BYTES(u32,sendBufCounter)=0;
 SIO_AREA_BYTES(u8,hardError)=cnt>>31;
 SIO_COPY(cnt)|=SIO_START;
 REG_TIMER3_CNT=TIMER_START_WITH_INTR;
 }else if(SIO_AREA_BYTES(u8,idleFrames)<4){SIO_AREA_BYTES(u8,idleFrames)=SIO_AREA_BYTES(u8,idleFrames)+1;}else{
 u8* dtcm=(u8*)DTCM_START;REG_IME;REG_IME=0;DTCM_INTR_CHECK(dtcm)|=INTR_FLAG_SERIAL;REG_IME;REG_IME=1;
 }
}
// rom: 0x204f7ac func_0204f7ac
// Per-frame wireless poll: snapshot the four halfwords at data_02171e3c, record status bit 6, and when
// the snapshot says 0xfefe with the frame counter (f18) past 11 swap the double-buffered tables and
// set the DTCM flag under IME-off.  Then feed the next table halfword to the register at +10, advance
// the f14 / f18 counters (f14 clamps at 13, f18 at 12), store the snapshot into the current row column
// and re-arm the timer register when still running.
// The register at +10 is written through a volatile pointer, which makes mwcc reload f14 afterwards.
union WSnap { unsigned long long q; u16 h[4]; };
// MultiSioIntr: one transfer of the serial link. Stores the halfword every player sent and puts out the next one of
// this console's packet. The parent's sync halfword starts a new packet: the buffers are swapped then. Without a
// wireless session the main loop calls this once a frame; with one there's nothing to do.
void func_0204f7ac(void)
{
    u32 zero = 0;
    WSnap received;
    u8* session = (u8*)GetWirelessSession();
    int i;
    if (wifi_GetHeap(session) != 0)
        return;
    received.q = *(unsigned long long*)gSioRegs;
    gMultiSio.hardError = (u8)SIOCNT_ERROR(gSioRegs[SIO_REG_CNT]);
    if (received.h[0] == MULTI_SIO_SYNC_DATA && (s32)gMultiSio.recvBufCounter > MULTI_SIO_PACKET_WORDS - 1) {
        void* swap;
        gMultiSio.recvBufCounter = 0xffffffff;
        swap = gMultiSio.lastRecvBuf;
        gMultiSio.lastRecvBuf = gMultiSio.currentRecvBuf;
        gMultiSio.currentRecvBuf = swap;
        if (gMultiSio.syncSendFlag != 0) {
            swap = gMultiSio.currentSendBuf;
            gMultiSio.currentSendBuf = gMultiSio.nextSendBuf;
            gMultiSio.nextSendBuf = swap;
            gMultiSio.syncSendFlag = 0;
            gMultiSio.sendBufCounter = 0;
        }
        {
            u8* dtcm = (u8*)DTCM_START;
            REG_IME;
            REG_IME = 0;
            DTCM_INTR_CHECK(dtcm) |= INTR_FLAG_SERIAL;
            REG_IME;
            REG_IME = 1;
        }
    }
    if ((s32)gMultiSio.sendBufCounter <= MULTI_SIO_PACKET_WORDS - 1)
        ((volatile u16*)gSioRegs)[SIO_REG_SEND] = ((u16*)gMultiSio.currentSendBuf)[gMultiSio.sendBufCounter];
    if ((s32)gMultiSio.sendBufCounter < MULTI_SIO_BLOCK_WORDS)
        gMultiSio.sendBufCounter++;
    if ((s32)gMultiSio.recvBufCounter >= 0) {
        for (i = 0; i < MULTI_SIO_PLAYERS_MAX; i++)
            MULTI_SIO_RECV_WORD(i) = received.h[i];
        if ((s32)gMultiSio.recvBufCounter == MULTI_SIO_PACKET_WORDS - 1)
            gMultiSio.syncRecvFlag = 1;
    }
    if ((s32)gMultiSio.recvBufCounter < MULTI_SIO_PACKET_WORDS)
        gMultiSio.recvBufCounter++;
    // The parent starts the next transfer, from its timer.
    if (gMultiSio.type != SIO_MULTI_CHILD)
        REG_TIMER3_CNT = 0;
    if ((s32)gMultiSio.sendBufCounter < MULTI_SIO_BLOCK_WORDS && gMultiSio.type != SIO_MULTI_CHILD) {
        REG_SIOCNT_RAW |= SIO_START;
        REG_TIMER3_CNT = TIMER_START_WITH_INTR;
    }
    gMultiSio.idleFrames = 0;
}

// rom: 0x204f978 func_0204f978
void func_0204f978(void)
{
    MIi_CpuClear16(0, g_02134d30, 0xa0);
}

// rom: 0x204f994 func_0204f994
u8 func_0204f994(int a, int b, int c)
{
    Rec* rec = g_02134d30;
    u8 i = 0;
    for (; rec < g_02134d30 + 8; rec++, i++) {
        if (rec->obj == 0) {
            u8* o = F_02076858(a, b, c);
            if (o != 0) {
                MIi_CpuClear16(0, rec, 0x14);
                rec->obj = o;
                *(Rec**)(o + 0x60) = rec;
                return i;
            }
        }
    }
    return 0xff;
}

// rom: 0x204fa20 func_0204fa20
void func_0204fa20(int i)
{
    if (g_02134d30[i].obj != 0)
        Ent_Free(g_02134d30[i].obj);
    MIi_CpuClear16(0, &g_02134d30[i], 0x14);
}

// rom: 0x204fa60 func_0204fa60
void func_0204fa60(u8* obj, u16 v)
{
    u16* p = *(u16**)(obj + 0x60);
    if (p != 0)
        *p = v;
}

// rom: 0x204fa70 func_0204fa70
void func_0204fa70(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 16) = value; }

// rom: 0x204fa78 func_0204fa78
int func_0204fa78(ScrAct* s)
{
    if (s->f10 == 0 || *s->f10 == 0xffff)
        return 1;
    if (s->f8 != 0) {
        s->f8--;
        return 0;
    }
    while (data_021049e4[*s->f10](s) != 0)
        ;
    return 0;
}

// rom: 0x204fae4 func_0204fae4
unsigned int func_0204fae4(void)
{ return 0; }

// rom: 0x204faec func_0204faec
int func_0204faec(ScrAct* s)
{
    s->f4 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fb08 func_0204fb08
int func_0204fb08(ScrAct* s)
{
    s->f0 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fb24 func_0204fb24
int func_0204fb24(ScrAct* s)
{
    u16* c;
    Calls_fn_02015af8(s->f10[1]);
    g_0217D384.f3.v = 1;
    c = s->f10;
    g_0217D384.f4.v = (u8)c[2];
    s->f10 = c + 3;
    return 0;
}

// rom: 0x204fb80 func_0204fb80
int func_0204fb80(ScrAct* s)
{
    a5_sound((s->f10[1] << 16) | s->f10[2]);
    s->f10 += 3;
    return 1;
}

// rom: 0x204fbb0 func_0204fbb0
int func_0204fbb0(ScrAct* s)
{
    u16* c;
    s->f4 = 3;
    c = s->f10;
    s->f5 = c[1];
    s->fc[0x2b] = c[2];
    s->f6 = s->fc[0x2b];
    *(u32*)(s->fc + 0xc) = s->f10[3];
    s->f10 += 4;
    return 0;
}

// rom: 0x204fbfc func_0204fbfc
int func_0204fbfc(ScrAct* s)
{
    if (s->f2 == 0)
        s->f10 += 1;
    return 0;
}

// rom: 0x204fc18 func_0204fc18
int func_0204fc18(ScrAct* s)
{
    s->f8 = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fc34 func_0204fc34
int func_0204fc34(ScrAct* s)
{
    if (En_sharedState & g_entSlots[s->f10[1]])
        s->f10 += 2;
    return 0;
}

// rom: 0x204fc6c func_0204fc6c
int func_0204fc6c(ScrAct* s)
{
    En_sharedState |= g_entSlots[s->f10[1]];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fca8 func_0204fca8
int func_0204fca8(ScrAct* s)
{
    func_0204fa70(s, (s->f10[1] << 16) | s->f10[2]);
    return 0;
}

// rom: 0x204fcc8 func_0204fcc8
int func_0204fcc8(ScrAct* s)
{
    s->fc[0x2a] = s->f10[1];
    s->f10 += 2;
    return 0;
}

// rom: 0x204fcec func_0204fcec
unsigned int func_0204fcec(void)
{ return 0; }

// rom: 0x204fcf4 func_0204fcf4
int func_0204fcf4(ScrAct* s)
{
    u32 v = (u8)(*(u8*)REGW(0x217d384, 0x217d364, 0x217d444) & 0x7f);
    if (v == 0 || v == 6)
        s->f10 += 1;
    return 0;
}

// rom: 0x204fd20 func_0204fd20
int func_0204fd20(ScrAct* s)
{
    func_02049eb8(s);
    s->f10 += 1;
    return 0;
}

// rom: 0x204fd40 func_0204fd40
void func_0204fd40(u8* p)
{
    u32 a = p[0x2b];
    if (a & 0x80)
        return;
    *(s32*)(p + 0x30) += *(s32*)(p + 0xc) * data_020d7e58[a * 8];
    *(s32*)(p + 0x34) -= *(s32*)(p + 0xc) * data_020d7e58[a * 8 + 0x40];

}

// rom: 0x204fd90 func_0204fd90
u16 func_0204fd90(Ent* e)
{
    s8* off = e->off;
    u32 x = (u16)(e->x + off[0] - g_cam.x);
    u32 y = (u16)(e->y + off[1] - g_cam.y);
    return ((x >> 4) & 0x3f) + ((y << 2) & 0xfc0);
}

// rom: 0x204fdf0 Ent_InheritDir
void Ent_InheritDir(void* a, void* b)
{
    L_02086078(a, b);
}

// rom: 0x204fdfc func_0204fdfc
// Built unoptimized: values stay in r4-r7, the s8 args are reloaded from their stack homes.
#pragma optimization_level 0
u8 func_0204fdfc(Ent* a, Ent* b, s8 dx, s8 dy)
{
    s16 x = b->x + dx;
    s16 y = b->y + dy;
    return ((u8 (*)(s16, s16, s16, s16))F_02086080)(a->x, a->y, x, y);
}
#pragma optimization_level reset

// rom: 0x204fe54 func_0204fe54
u32 func_0204fe54(EntL* e)
{
    if (!(e->f50 & 0x8000)) {
        u32 t = L_02083c8c(e->x, e->y - 4, 0x8000);
        if (t != 0) {
            if (t != 0x4a2) {
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 1;
            }
        } else {
            u32 t2 = L_02083c8c(e->x, e->y + 0x10, 0x4000);
            if (L_02083e54(t2) == 0x4009 || (t2 >= 0x109 && t2 <= 0x10c)) {
                e->c.lane = 2;
                e->c.shadow = e->c.lane;
                return 0;
            }
            e->c.lane = 1;
            e->c.shadow = e->c.lane;
            return 0;
        }
    }
    return 0;
}

// Draws an object of the lower map layer behind the map while it is under a tile of the upper layer or on one
// of the covering tiles, and in front of it otherwise. Returns 1 when it is covered. An object of the upper
// layer stays as it is.
// rom: 0x204ff68 func_0204ff68
u32 func_0204ff68(EntL* e)
{
    OverheadEnt* ent = (OverheadEnt*)e;
    if (!(ent->layer & MAP_LAYER_UPPER)) {
        int tile;
        if (MapTileAtPixel(ent->x, ent->y - 4, MAP_LAYER_UPPER) != 0) {
            ent->sprite.priority = PRIORITY_UNDER_MAP;
            ent->sprite.priority2 = ent->sprite.priority;
            return 1;
        }
        if (gStage == 5) {
            tile = MapTileAtPixel(ent->x, ent->y, ent->layer);
            if (tile == TILE_COVER_264 || tile == TILE_COVER_273) {
                ent->sprite.priority = PRIORITY_UNDER_MAP;
                ent->sprite.priority2 = ent->sprite.priority;
                return 1;
            }
            switch ((int)MapTileAtPixel(ent->x, ent->y - 4, ent->layer)) {
            case TILE_COVER_210:
            case TILE_COVER_21F:
            case TILE_COVER_2E2:
            case TILE_COVER_3CF:
            case TILE_COVER_3D8:
            case TILE_COVER_40B:
            case TILE_COVER_414:
                ent->sprite.priority = PRIORITY_UNDER_MAP;
                ent->sprite.priority2 = ent->sprite.priority;
                return 1;
            }
            ent->sprite.priority = PRIORITY_ABOVE_MAP;
            ent->sprite.priority2 = ent->sprite.priority;
            return 0;
        }
        switch ((int)MapTileAtPixel(ent->x, ent->y - 4, ent->layer)) {
        case TILE_COVER_210:
        case TILE_COVER_21F:
        case TILE_COVER_264:
        case TILE_COVER_273:
        case TILE_COVER_2E2:
        case TILE_COVER_3CF:
        case TILE_COVER_3D8:
        case TILE_COVER_40B:
        case TILE_COVER_414:
            ent->sprite.priority = PRIORITY_UNDER_MAP;
            ent->sprite.priority2 = ent->sprite.priority;
            return 1;
        }
        ent->sprite.priority = PRIORITY_ABOVE_MAP;
        ent->sprite.priority2 = ent->sprite.priority;
        return 0;
    }
    return 0;
}

// rom: 0x2050200 func_02050200
u8 func_02050200(Ob* o)
{
    u8 v = En_table[o->f0a].f0d;
    u8 d;
    if (v == 0xff)
        return o->f2a;
    d = (v & 0x1c) >> 2;
    if (d & 1) {
        u8 cur = o->f2a;
        if (((d + 1 - cur) & 4) == 0)
            return cur;
    }
    o->f1c.b = d > 4;
    o->f2a = d & 6;
    return d & 6;
}

// rom: 0x2050280 func_02050280
u8 func_02050280(Ob* o)
{
    u8 c = o->f2b;
    u8 n = o->f2a;
    if (!(c & 0x80)) {
        s32 d = (c & 0x1c) >> 2;
        if ((d & 1) && ((d - n + 1) & 4) == 0)
            return n;
        n = (c >> 2) & 0x7e;
        o->f2a = n;
        if (n <= 4)
            *(u32*)&o->f1c &= ~4;
        else
            *(u32*)&o->f1c |= 4;
    }
    return n;
}

// rom: 0x20502e0 func_020502e0
s16 func_020502e0(s16 a, s16 b)
{
    return (s16)((a * b) / 256);
}

// rom: 0x20502f8 func_020502f8
s16 func_020502f8(s32 a, s32 b)
{
    if (b == 0)
        return 0;
    return (s16)a5_alloc(a << 8, b);
}

// rom: 0x205031c Ent_RecalcBox
void Ent_RecalcBox(u8* src, u8* dst)
{
    *(u32*)(dst + 0x30) = *(u32*)(src + 0x30);
    *(u32*)(dst + 0x34) = *(u32*)(src + 0x34);
    *(u32*)(dst + 0x38) = *(u32*)(src + 0x38);
    *(u16*)(dst + 0x50) = *(u16*)(src + 0x50);
    dst[0x52] = src[0x52];
    L_0208ae78(dst);
}
}