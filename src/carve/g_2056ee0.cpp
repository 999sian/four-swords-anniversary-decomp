#include "region.h"


extern "C" void MIi_CpuClear16(...);
extern "C" void func_02029a50(...);

extern "C" void func_02021ec4(...);

extern "C" void func_02029fe8(...);
extern "C" void func_0202a128(...);
extern "C" unsigned int func_02056ee0(void);
extern "C" void func_02056ef0(void);
extern "C" void func_02056f0c(void);
extern "C" unsigned char* Func_02056f30(unsigned int x);
extern "C" void func_02056f4c(int i);
extern "C" void func_0205715c(int i);
extern "C" void func_020571fc(int i, int x, int y);
extern "C" void func_020572b4(void);
extern "C" void func_02057344(void);
extern "C" void func_0205747c(unsigned short a, unsigned int b);
extern "C" void func_02057494(void);
extern "C" void func_02057508(int a, int b);
struct CarveEnt;
extern "C" void func_02057568(CarveEnt* e);
extern "C" void func_02057614(CarveEnt* e);
extern "C" void func_0205784c(CarveEnt* a, CarveEnt* e);
extern "C" void func_02057c64(CarveEnt* e);
extern "C" void func_02057ca8(CarveEnt* e);
extern "C" void func_02057ccc(CarveEnt* e);
extern "C" void func_02057cec(CarveEnt* e);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void func_02025d9c(...);

extern "C" void Msg_ShakeHp(...);

extern "C" void Msg_PlayerStep(...);

extern "C" void Msg_Attach(...);

extern "C" void L_02085f98(...);

extern "C" void _ZN12Cls_0211c6e09itemInit1Ei(...);

extern "C" void _ZN12Cls_0211c6e09itemInit2Ei(...);

extern "C" void _ZN12Cls_0211c6e09itemInit3Ei(...);

extern "C" void a5_sound(...);

extern "C" void func_02015af8(...);
extern "C" void F_02081088(...);
extern "C" void func_02050504(...);
extern "C" void Obj_Commit(...);

extern "C" void Layout_Expand(...);
extern "C" void Msg_Select(...);
extern "C" void F_02076858(...);
extern "C" void Ms_SpawnHit(...);

extern "C" void func_02023cc0(...);
extern "C" void MIi_CpuCopyFast(...);
extern "C" void lbl_0208ae14(...);
extern "C" void Func_020857c8(...);
extern "C" void lbl_0208ae78(...);
extern "C" void func_02050390(...);
extern "C" void Ent_Free(...);
extern "C" void Ms_Enter(...);
extern "C" void Ent_PlaySfx(...);

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct G7614W1c {
    u32 lo : 6;
    u32 b6 : 2;
    u32 mid : 8;
    u32 n16 : 4;
    u32 n20 : 4;
    u32 hi : 8;
};

struct CarveEnt {
    u8 pad00[8];
    u8 kind;        // +0x08
    u8 type;        // +0x09
    u8 subType;     // +0x0a
    u8 pad0b[9];
    u8 state;       // +0x14
    u8 pad15[3];
    u8 timer18;     // +0x18
    u8 flags19;     // +0x19
    u8 pad1a;
    u8 f1b;         // +0x1b
    G7614W1c w1c;   // +0x1c
    u8 f20;         // +0x20
    u8 pad21[2];
    u8 f23;         // +0x23
    u8 pad24[5];
    u8 hitState;    // +0x29
    u8 pad2a[8];
    s16 posX;       // +0x32
    u16 pad34;
    s16 posY;       // +0x36
    u32 posZ;       // +0x38
    u8 pad3c;
    u8 timer3d;     // +0x3d
    u8 pad3e[2];
    u8 f40;         // +0x40
    u8 flags41;     // +0x41
    u8 pad42[3];
    u8 hp;          // +0x45
    u8 pad46[0x0a];
    u16 f50;        // +0x50
    u8 pad52[0x1a];
    u16 f6c;        // +0x6c
    u8 pad6e[0x0e];
    u32 linkInfo;   // +0x7c
};

struct ScrollCamState {
    CarveEnt* target; // +0x00
    u8 f04;           // +0x04
    u8 f05;           // +0x05
    u8 state;         // +0x06
    u8 pad07;
    u8 f08;           // +0x08
    u8 pad09[9];
    u16 f12;          // +0x12
    u16 f14;          // +0x14
    u16 f16;          // +0x16
    u16 offX;         // +0x18
    u16 offY;         // +0x1a
    union {
        u16 u1c;
        s16 s1c;
    };                // +0x1c
    union {
        u16 u1e;
        s16 s1e;
    };                // +0x1e
    s16 scrollX;      // +0x20
    s16 scrollY;      // +0x22
    s16 targetX;      // +0x24
    s16 targetY;      // +0x26
    u16 maxW;         // +0x28
    u16 maxH;         // +0x2a
};

struct TilePlaneLayout {
    u16* scrollRegs;         // +0x0000
    u16 map[0x1000];         // +0x0004
    union {
        u8 attr[0x1000];     // +0x2004
        u8 attrRows[0x40][0x40];
    };
    u16 mapBackup[0x1000];   // +0x3004
    u16 tileToIdx[0x800];    // +0x5004
    u16 idxToTile[0x800];    // +0x6004
};

struct UnpackScratch2000 {
    u8 planeA[0x2000];
    u8 planeB[0x2000];
};

struct UnpackScratch800 {
    u8 planeA[0x800];
    u8 planeB[0x800];
};

struct RoomConfigState {
    u8 playerCount;   // +0x00
    u8 modeVariant;   // +0x01
    u8 pad02[0x8c];
    u8 stageSetting;  // +0x8e
};

struct DispWinCtrl {
    u16 flags;        // +0x00
    u8 pad02[0x2a];
    u16 f2c;          // +0x2c
};

struct StaticWinDefaults {
    u8 pad00[0x26];
    u16 f26;          // +0x26
};

struct EntBits3e { u8 a:2, b:2, c:2, d:2; };

struct PlrSlot94 {
    u8 pad00[0x28];
    CarveEnt* ent;    // +0x28
    u8 pad2c[0x12];
    EntBits3e bits3e; // +0x3e
    u8 pad3f[0x55];
};

struct GlobalCtxView {
    u8 pad00[0x1f8];
    u8 itemMgr[4];
};

typedef void (*EntFn)(CarveEnt*);
extern "C" u32 data_02171d10;
extern "C" u8 g_0212c648[];
extern "C" void (*data_020d85b0[])(void);
extern "C" TilePlaneLayout data_02163fa4;
extern "C" TilePlaneLayout data_02158fa0;
extern "C" u8 data_0212c7c8[];
extern "C" u8 data_020ce4d0[];
extern "C" u8 g_0212c75c[];
extern "C" u8 data_0212c4c8[];
extern "C" u8 data_021348f4[];
extern "C" u8 g_021348ec[];
extern "C" EntFn data_020d8794[];
extern "C" void func_02085980(CarveEnt*);
extern "C" void func_02085f80(int);
extern "C" EntFn data_020d85b8[];
extern "C" u8 data_021387a0[];
extern "C" u8 data_02140fa0[];
extern "C" u8 data_02148fa0[];
extern "C" u8 data_02135640[];
extern "C" u8 data_02135840[];
extern "C" u32 data_02134914;
struct FxEnt { CarveEnt* ent; u8 pad[0x90]; };
extern "C" FxEnt En_fxTable[];

#define Room_GetStateWord func_02056ee0
#define RoomCam_ResetState func_02056ef0
#define RoomCam_RunState func_02056f0c
#define RoomMap_SelectPlane Func_02056f30
#define RoomMap_InitAndBuild func_02056f4c
#define RoomMap_UnpackFull func_0205715c
#define RoomMap_UnpackRect func_020571fc
#define RoomMap_CommitPlanes func_020572b4
#define RoomMap_RebuildCollisionAttr func_02057344
#define RoomCam_SetTargetParams func_0205747c
#define RoomWin_SetupMode func_02057494
#define RoomCam_CenterOn func_02057508
#define ItemEnt_Update func_02057568
#define ItemEnt_InitFromTable func_02057614
#define ItemEnt_ApplyPickupEffect func_0205784c
#define SubEnt_Dispatch func_02057c64
#define SubEnt_State0_Enter func_02057ca8
#define SubEnt_State1_Countdown func_02057ccc
#define SubEnt_State2_TickHit func_02057cec

// rom: 0x2056ee0 func_02056ee0
#define EXTERN_C_DECL extern "C"

extern "C" u32 func_02056ee0(void)
{
    return data_02171d10;
}

// rom: 0x2056ef0 func_02056ef0
extern "C" void func_02056ef0(void)
{
    ((ScrollCamState *)g_0212c648)->state = 1;
    ((ScrollCamState *)g_0212c648)->f04 = 0;
}

// rom: 0x2056f0c func_02056f0c
extern "C" void func_02056f0c(void)
{
    data_020d85b0[((ScrollCamState *)g_0212c648)->state]();
}

// rom: 0x2056f30 Func_02056f30
extern "C" u8* Func_02056f30(u32 x)
{
    return (x >> 14) == 2 ? (u8*)&data_02163fa4 : (u8*)&data_02158fa0;
}

// rom: 0x2056f4c func_02056f4c
extern "C" u32 data_020d7110[];
extern "C" u32 data_020d714c[];
extern "C" void func_02056f4c(int i)
{
    CarveEnt* p;
    s16 x, y;
    u16* a;
    u16* b;
    s16 j;
    ((ScrollCamState *)g_0212c648)->u1c = 0;
    ((ScrollCamState *)g_0212c648)->u1e = 0;
    p = ((ScrollCamState *)g_0212c648)->target;
    x = p->posX;
    y = p->posY;
    ((ScrollCamState *)g_0212c648)->f14 = 0;
    ((ScrollCamState *)g_0212c648)->f12 = 0xe;
    p->f50 = 0xe;
    ((ScrollCamState *)g_0212c648)->maxW = 0x3f0;
    ((ScrollCamState *)g_0212c648)->maxH = 0x3f0;
    ((ScrollCamState *)g_0212c648)->offX = 0;
    ((ScrollCamState *)g_0212c648)->offY = 0;
    ((ScrollCamState *)g_0212c648)->targetX = x;
    ((ScrollCamState *)g_0212c648)->targetY = y;
    if (x < 0x80) ((ScrollCamState *)g_0212c648)->scrollX = 0;
    else if (((ScrollCamState *)g_0212c648)->maxW - 0x80 < x) ((ScrollCamState *)g_0212c648)->scrollX = ((ScrollCamState *)g_0212c648)->maxW - 0x100;
    else ((ScrollCamState *)g_0212c648)->scrollX = x - 0x80;
    if (y < 0x60) ((ScrollCamState *)g_0212c648)->scrollY = 0;
    else if (((ScrollCamState *)g_0212c648)->maxH - 0x60 < y) ((ScrollCamState *)g_0212c648)->scrollY = ((ScrollCamState *)g_0212c648)->maxH - 0xc0;
    else ((ScrollCamState *)g_0212c648)->scrollY = y - 0x60;
    func_02029a50(data_021387a0, 0x800);
    a = data_02158fa0.tileToIdx;
    MIi_CpuClear16(0xffff, a, 0x1000);
    b = data_02163fa4.tileToIdx;
    a[0] = 0;
    MIi_CpuClear16(0xffff, b, 0x1000);
    b[0] = 0;
    func_02021ec4(data_020d7110[i], 1);
    func_02029fe8(0x1e);
    func_02057494();
    if (data_020d714c[i] != 0) func_02023cc0(data_020d714c[i]);
    for (j = 0; j < 0x800; j++, a++) {
        if (*a < 0x800) ((TilePlaneLayout *)&data_02158fa0)->idxToTile[*a] = j;
    }
    for (j = 0; j < 0x800; j++, b++) {
        if (*b < 0x800) ((TilePlaneLayout *)&data_02163fa4)->idxToTile[*b] = j;
    }
    data_02163fa4.scrollRegs[1] = ((ScrollCamState *)g_0212c648)->s1c + ((ScrollCamState *)g_0212c648)->scrollX - ((ScrollCamState *)g_0212c648)->offX;
    data_02158fa0.scrollRegs[1] = data_02163fa4.scrollRegs[1];
    data_02163fa4.scrollRegs[2] = ((ScrollCamState *)g_0212c648)->s1e + ((ScrollCamState *)g_0212c648)->scrollY - ((ScrollCamState *)g_0212c648)->offY;
    data_02158fa0.scrollRegs[2] = data_02163fa4.scrollRegs[2];
}

// rom: 0x205715c func_0205715c
extern "C" u32 data_020d7680[];
extern "C" void func_0205715c(int i)
{
    UnpackScratch2000* buf = (UnpackScratch2000*)REGW(0x021387a0, 0x02138780, 0x02138860);
    func_02029a50(buf, 0x4000);
    func_02021ec4(data_020d7680[i], 0);
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02158fa0.map, buf->planeA,
        ((ScrollCamState *)g_0212c648)->maxW >> 4, (((ScrollCamState *)g_0212c648)->maxH >> 4) | 0x8000);
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02163fa4.map, buf->planeB,
        ((ScrollCamState *)g_0212c648)->maxW >> 4, (((ScrollCamState *)g_0212c648)->maxH >> 4) | 0x8000);
    func_02057344();
}

// rom: 0x20571fc func_020571fc
extern "C" u32 data_020d78b4[];
extern "C" u16 data_020d8168[];
extern "C" void func_020571fc(int i, int x, int y)
{
    UnpackScratch800* buf = (UnpackScratch800*)REGW(0x021387a0, 0x02138780, 0x02138860);
    func_02029a50(buf, 0x1000);
    u16 a = data_020d8168[i * 2] >> 4;
    u16 b = data_020d8168[i * 2 + 1] >> 4;
    func_02021ec4(data_020d78b4[i], 1);
    int off = x + y * 64;
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02158fa0.map + off, buf->planeA, a, b | 0x8000);
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02163fa4.map + off, buf->planeB, a, b | 0x8000);
    func_02057344();
}

// rom: 0x20572b4 func_020572b4
extern "C" void func_020572b4(void)
{
    func_02015af8(data_02158fa0.map, data_02158fa0.mapBackup, 0x2000);
    func_02015af8(data_02163fa4.map, data_02163fa4.mapBackup, 0x2000);
    Layout_Expand(data_02140fa0, &data_02158fa0);
    Layout_Expand(data_02148fa0, &data_02163fa4);
    MIi_CpuCopyFast(data_02135640, data_02135840, 0x20);
    data_02134914 |= 0x200000;
}

// rom: 0x2057344 func_02057344
extern "C" u8* contextEntry27f;
#define DST1 (data_02158fa0.attr)
#define DST2 (data_02163fa4.attr)
extern "C" void func_02057344(void)
{
    u16* tab1 = data_02158fa0.tileToIdx;
    u16* tab2 = data_02163fa4.tileToIdx;
    u16* srcA = data_02158fa0.map;
    u16* srcB = data_02163fa4.map;
    u8* p = DST1;
    u8* q = DST2;
    u16 i;
    for (i = 0; i < 0x1000; i++) {
        *p++ = contextEntry27f[tab1[*srcA++]];
        *q++ = contextEntry27f[tab2[*srcB++ & 0x7fff]];
    }
    {
        int x = ((ScrollCamState *)g_0212c648)->maxW >> 4;
        u8* c = &data_02158fa0.attrRows[0][0x3f];
        u8* d = &data_02163fa4.attrRows[0][0x3f];
        u8* a = DST1 + x;
        u8* b = DST2 + x;
        for (i = 0; i < 0x40; i++) {
            *a = 0xff; a += 0x40;
            *b = 0xff; b += 0x40;
            *c = 0xff; c += 0x40;
            *d = 0xff; d += 0x40;
        }
    }
    {
        int y = ((ScrollCamState *)g_0212c648)->maxH & 0xfff0;
        u8* a = DST1 + y * 4;
        u8* b = DST2 + y * 4;
        u8* c = data_02158fa0.attrRows[0x3f];
        u8* d = data_02163fa4.attrRows[0x3f];
        for (i = 0; i < 0x40; i++) {
            *a++ = 0xff;
            *b++ = 0xff;
            *c++ = 0xff;
            *d++ = 0xff;
        }
    }
}
#undef DST1
#undef DST2
extern "C" void func_0205747c(u16 a, u32 b)
{
    ((ScrollCamState *)g_0212c648)->f16 = a;
    ((ScrollCamState *)g_0212c648)->f05 = b & 3;
}

// rom: 0x2057494 func_02057494
extern "C" void L_0208ae14(void*);
extern "C" void func_02057494(void)
{
    switch (((RoomConfigState *)data_0212c7c8)->modeVariant) {
    case 0:
    case 1:
    case 2:
    case 6:
        ((DispWinCtrl *)g_0212c75c)->f2c = ((StaticWinDefaults *)data_020ce4d0)->f26;
        ((ScrollCamState *)g_0212c648)->f08 = 0xc;
        ((DispWinCtrl *)g_0212c75c)->flags |= 0x800;
        L_0208ae14(g_0212c75c);
        break;
    }
}

// rom: 0x2057508 func_02057508
extern "C" void func_02057508(int a, int b)
{
    ScrollCamState* g = (ScrollCamState*)REGW(0x0212c648, 0x0212c628, 0x0212c708);
    s16 x = (u16)(a - 0x80);
    s16 y = (u16)(b - 0x60);
    g->scrollX = x;
    g->scrollY = y;
    g->targetX = x;
    g->targetY = y;
    data_021348f4[data_0212c4c8[0]] = 1;
}

// rom: 0x2057568 func_02057568
extern "C" void func_02057568(CarveEnt* e)
{
    if (e->state == 0)
        func_02057614(e);
    if (e->timer3d != 0)
        e->timer3d++;
    data_020d85b8[e->type](e);
    if (e->type == 0xf && e->subType == 0x18) {
        u32 f = e->linkInfo;
        if (f & 0x80) {
            CarveEnt* p = En_fxTable[f & 3].ent;
            e->posX = p->posX;
            e->posY = p->posY - 0x18;
            e->posZ = p->posZ;
        }
    }
    Func_020857c8(e);
    e->flags41 &= 0x7f;
}

// rom: 0x2057614 func_02057614
extern "C" const u16 data_020dc340[];
extern "C" const u16* const data_020dc1d0[];
extern "C" void L_0208ae78(CarveEnt*);
extern "C" void func_02057614(CarveEnt* e)
{
    const u16* ent;
    G7614W1c* w = &e->w1c;
    if (e->flags19 & 1)
        return;
    ent = data_020dc340 + e->type * 3;
    if (ent[0] == 0xfffe)
        return;
    if (ent[0] == 0xffff)
        ent = data_020dc1d0[ent[1]] + e->subType * 3;
    if (ent[0] != 0) {
        if (ent[0] & 0x8000) {
            e->f20 = ent[0];
            w->b6 = (u8)((ent[0] & 0x300) >> 8);
        } else {
            // F_02081088(CarveEnt* o, u32 id): passing ent[0] is what keeps it in r1
            ((u32 (*)(CarveEnt*, u32))F_02081088)(e, ent[0]);
        }
    }
    if (ent[1] & 0x8000) {
        if (ent[1] != 0x80ff) {
            w->n20 = ent[1];
            w->n16 = w->n20;
        }
        if (((RoomConfigState *)data_0212c7c8)->stageSetting == 2) {
            if (e->type == 0 || e->type == 0xb) {
                // separate bodies per label: the jump table's 1/6, 2/8, 3/9 slots are
                // one-instruction trampolines into the 12/11/10 bodies
                switch (e->subType) {
                case 1:
                case 6:
                    w->n20 = 4;
                    w->n16 = w->n20;
                    break;
                case 2:
                case 8:
                    w->n20 = 3;
                    w->n16 = w->n20;
                    break;
                case 3:
                case 9:
                    w->n20 = 2;
                    w->n16 = w->n20;
                    break;
                case 10:
                    w->n20 = 2;
                    w->n16 = w->n20;
                    break;
                case 11:
                    w->n20 = 3;
                    w->n16 = w->n20;
                    break;
                case 12:
                    w->n20 = 4;
                    w->n16 = w->n20;
                    break;
                }
            }
        } else if (((RoomConfigState *)data_0212c7c8)->stageSetting == 3 && e->type == 1 && e->f20 != 0x60 && (e->subType == 3 || e->subType == 0x17)) {
            w->n20 = 5;
            w->n16 = w->n20;
        }
    } else {
        w->n20 = ((u32 (*)(u32))Msg_Select)(ent[1] & 0xff);
        w->n16 = w->n20;
    }
    e->f1b = ent[2];
    e->flags19 = 1;
    e->f23 = 0;
    e->f40 = 0x38;
    L_0208ae78(e);
}

// rom: 0x205784c func_0205784c
extern "C" PlrSlot94 En_table[];
extern "C" void func_0205784c(CarveEnt* a, CarveEnt* e)
{
    GlobalCtxView* ctx = ((GlobalCtxView* (*)(void))GetGlobalContext)();
    CarveEnt* x0 = e;
    CarveEnt* x1 = e;
    PlrSlot94* p0 = 0;
    PlrSlot94* p1 = 0;
    if (e->kind == 1) {
        if (!((int (*)(void*))_Z11Game_IsBusyv)(ctx)) {
            p1 = En_table + 1;
            p0 = En_table;
            x0 = En_table[0].ent;
            x1 = En_table[1].ent;
        } else {
            p1 = En_table + e->subType;
            p0 = p1;
        }
    }
    switch (a->subType) {
    case 0:
        if (e->kind == 1) {
            func_02025d9c(e, 8);
        } else {
            int v = e->hp + 8;
            if (v < 0xff) e->hp = v;
            else e->hp = 0xff;
        }
        break;
    case 1:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 1);
        break;
    case 2:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 5);
        break;
    case 3:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 0x14);
        break;
    case 4:
        if (x0->kind != 1) return;
        Msg_PlayerStep(x0);
        break;
    case 5:
        if (e->kind != 1) return;
        Msg_Attach(e);
        break;
    case 6:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 0x32);
        break;
    case 7:
        if (e->kind == 1) {
            func_02025d9c(e, 0x38);
        } else {
            int v = e->hp + 0x38;
            if (v < 0xff) e->hp = v;
            else e->hp = 0xff;
        }
        L_02085f98(e, 0x4a);
        break;
    case 8:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 0x64);
        break;
    case 9:
        if (e->kind != 1) return;
        Msg_ShakeHp(e, 0xc8);
        break;
    case 10:
        if (e->kind != 1) return;
        L_02085f98(e, 0x7a);
        if (p0->bits3e.a >= 2) return;
        _ZN12Cls_0211c6e09itemInit1Ei(ctx->itemMgr, x0->subType);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit1Ei(ctx->itemMgr, x1->subType);
        p0->bits3e.a = p0->bits3e.a + 1;
        p1->bits3e.a = p0->bits3e.a;
        break;
    case 11:
        if (e->kind != 1) return;
        L_02085f98(e, 0x7a);
        if (p0->bits3e.b >= 2) return;
        _ZN12Cls_0211c6e09itemInit2Ei(ctx->itemMgr, x0->subType);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit2Ei(ctx->itemMgr, x1->subType);
        p0->bits3e.b = p0->bits3e.b + 1;
        p1->bits3e.b = p0->bits3e.b;
        break;
    case 12:
        if (e->kind != 1) return;
        L_02085f98(e, 0x7a);
        if (p0->bits3e.c >= 2) return;
        _ZN12Cls_0211c6e09itemInit3Ei(ctx->itemMgr, x0->subType);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit3Ei(ctx->itemMgr, x1->subType);
        p0->bits3e.c = p0->bits3e.c + 1;
        p1->bits3e.c = p0->bits3e.c;
        break;
    case 13: {
        CarveEnt* r;
        if (e->kind != 1) return;
        a5_sound(0x95);
        func_02050504(e->subType, 0x50);
        r = ((CarveEnt* (*)(int, int, int))F_02076858)(0xf, 0x18, 0x60);
        if (r == 0) return;
        func_02050390(e, r, 0, -0xc0000);
        r->linkInfo = e->subType | 0x80;
        break;
    }
    }
}

// rom: 0x2057c64 func_02057c64
extern "C" void func_02057c64(CarveEnt* e)
{
    if (e->f6c != 0 && g_021348ec[0] == 0) {
        Ent_Free(e);
        return;
    }
    data_020d8794[e->state](e);
}

// rom: 0x2057ca8 func_02057ca8
extern "C" void func_02057ca8(CarveEnt* e)
{
    e->state++;
    if (e->timer18 == 0)
        Ms_Enter(e);
}

// rom: 0x2057ccc func_02057ccc
extern "C" void func_02057ccc(CarveEnt* e)
{
    if (--e->timer18 == 0)
        Ms_Enter(e);
}

// rom: 0x2057cec func_02057cec
extern "C" void func_02057cec(CarveEnt* e)
{
    u8 v;
    func_02085980(e);
    v = e->hitState;
    if (v == 1) {
        Ms_SpawnHit(e);
        return;
    }
    if (v & 0x80) {
        Ent_Free(e);
        return;
    }
    if (v & 0x40) {
        e->hitState = 0;
        if (e->timer18 == 0)
            func_02085f80(0x74);
        else
            func_02085f80(0x9d);
    }
}
