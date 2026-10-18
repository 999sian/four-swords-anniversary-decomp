
#include "../region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef struct Bits1c {
    u32 b0 : 2;
    u32 b2 : 1;
    u32 b3 : 3;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 4;
    u32 b14 : 2;
    u32 b16 : 4;
    u32 b20 : 4;
    u32 b24 : 6;
    u32 b30 : 2;
} Bits1c;

typedef struct CarveCollider {
    u8 x0;      // +0x00
    u8 y0;      // +0x01
    u8 pad2[4];
    u8 x1;      // +0x06
    u8 y1;      // +0x07
} CarveCollider;

typedef struct CarveActor CarveActor;

struct CarveActor {
    u8 pad00[0x08];
    u8 kind;            // +0x08
    u8 subKind;         // +0x09
    u8 playerIdx;       // +0x0a
    u8 slotIdx;         // +0x0b
    u8 pad0c[0x08];
    u8 state;           // +0x14
    u8 subState;        // +0x15
    u8 pad16;           // +0x16
    u8 timer17;         // +0x17
    u8 timer18;         // +0x18
    u8 pad19;           // +0x19
    u8 animFrame;       // +0x1a
    u8 renderAttr;      // +0x1b
    Bits1c bits1c;      // +0x1c
    u8 spriteFlags;     // +0x20
    u8 sortOffset;      // +0x21
    u8 pad22;           // +0x22
    u8 animId;          // +0x23
    u8 pad24[0x06];
    u8 facingDir;       // +0x2a
    u8 pad2b[0x03];
    u8 shadowType;      // +0x2e
    u8 pad2f;           // +0x2f
    union {
        u32 posX32;
        struct {
            u16 posXFrac;
            s16 posX;
        };
    };                  // +0x30
    union {
        u32 posY32;
        struct {
            u16 posYFrac;
            s16 posY;
        };
    };                  // +0x34
    union {
        u32 posZ32;
        struct {
            u16 posZFrac;
            s16 posZ;
        };
    };                  // +0x38
    u8 hitFlags;        // +0x3c
    u8 recoilTimer;     // +0x3d
    u8 pad3e;           // +0x3e
    u8 hitMask;         // +0x3f
    u8 hitAttr;         // +0x40
    u8 pad41;           // +0x41
    u8 recoilDir;       // +0x42
    u8 pad43;           // +0x43
    u8 attackPower;     // +0x44
    u8 health;          // +0x45
    u8 pushForce;       // +0x46
    u8 pad47;           // +0x47
    void* colData;      // +0x48
    u8 pad4c[0x04];
    u16 roomId;         // +0x50
    u8 pad52[0x02];
    CarveActor* parent; // +0x54
    u8 pad58[0x04];
    u16 field5c;        // +0x5c
    u8 pad5e[0x02];
    u32 pulsePhase;     // +0x60
    u16 isChildEffect;  // +0x64
    u8 pad66[0x02];
    union {
        u32 trigFlag;   // +0x68
        struct {
            u16 pad68;
            u8 altHitSfx; // +0x6a
        };
    };
};

typedef struct WmManager {
    u8 localPlayerIdx;  // +0x00
    u8 isActive;        // +0x01
} WmManager;

typedef struct Slot90 Slot90;
struct Slot90 {
    Slot90* prev;       // +0x00
    Slot90* next;       // +0x04
    u32 w8;             // +0x08
    u8 bc;              // +0x0c
    u8 rest[0x90 - 0x0d];
};

typedef struct Player94 {
    u8 pad00[0x05];
    u8 activeFlag5;     // +0x05
    u8 pad06[0x18];
    u8 b1e;             // +0x1e
    u8 b1f[0x28 - 0x1f];
    void* p28;          // +0x28
    void* p2c;          // +0x2c
    u8 b30[0x3e - 0x30];
    u8 f3e_0 : 2;
    u8 f3e_2 : 2;
    u8 f3e_4 : 4;
    u8 c[0x94 - 0x3f];
} Player94;

typedef struct EntSlot94 {
    CarveActor* ent;
    u8 pad[0x90];
} EntSlot94;

typedef struct GlyphChainEntry {
    u32 dataAddr;       // +0x00
    u16 pad04;          // +0x04
    u16 glyph;          // +0x06
} GlyphChainEntry;

typedef struct GlyphChainState {
    u8 pad00[0xa8];
    GlyphChainEntry entries[1]; // +0xa8
} GlyphChainState;

extern "C" void func_0202a568(void* p);
extern "C" void SDK_020841b0(CarveActor* e);

extern "C" void* func_0202a39c(int n);
extern "C" void lbl_0208ab14(CarveActor* e, CarveActor* p);

extern "C" void func_02065588(...);

extern "C" void GetGlobalContext(...);

extern "C" void Func_0204bcc8(...);
extern "C" void func_02029a50(void* p, u32 n);
extern "C" void List_Insert(void* item);
extern "C" Slot90 data_0212e590[];
extern "C" u8 data_0212c7c8[];
extern "C" int func_02025d9c(CarveActor* e, s16 v);
extern "C" int _Z11Game_IsBusyv(void);

extern "C" u16 Chain_Glyph(u32 p);
extern "C" Player94 g_0212ceb0[];
extern "C" void L_02085f98(CarveActor* e, int v);
extern "C" GlyphChainState data_021349c0;
extern "C" u32 const data_020ce17c[];
extern "C" s16 g_win[3];
extern "C" int MapTileAt2(int x, int y);
extern "C" void Obj_SetTile(CarveActor* e, int t);
extern "C" void Obj_Commit(CarveActor* e);
extern "C" void Ent_PlaySfx(int id);
extern "C" void lbl_0208a224(CarveActor* e, int a, int b, int c);
extern "C" s8 const data_020ce52c[];
extern "C" s8 const data_020ce51c[];
extern "C" int SDK_02083ccc(CarveActor* e, s16 dx, s16 dy);
extern "C" int L_02083e54(int tile);
extern "C" void A6_TileStore16(int tile, int x, int y);
extern "C" void f2085ccc(CarveActor* e);
extern "C" void Func_020857c8(CarveActor* e);
extern "C" u8 data_0212c4b8[];
extern "C" void (*data_020ce524[])(CarveActor*);
extern "C" void (*const data_020f24d4[])(CarveActor*);
extern "C" void func_0204c178(...);
extern "C" void Ent_Free(...);
extern "C" void Win_Apply(...);
extern "C" CarveActor* F_02076858(int kind, int sub, int arg);
extern "C" void lbl_0208ae78(CarveActor* o);
extern "C" WmManager* WmManager_instance(void);
extern "C" void func_02024234(CarveActor* e);
extern "C" void func_02024344(CarveActor* e);
extern "C" void func_02024400(CarveActor* e);
extern "C" void func_020245d0(CarveActor* e);
extern "C" void func_020246b4(CarveActor* e, CarveActor* p);
extern "C" int func_020248f0(CarveActor* a, CarveActor* b);
extern "C" void func_020249b0(CarveActor* a, CarveActor* b);
extern "C" void func_020249fc(CarveActor* a, CarveActor* b);
extern "C" void func_02024a44(CarveActor* a, CarveActor* b);
#pragma cplusplus off

#define Chain_InitGlyphList              func_02023cc0
#define Map_PlaceCrackedFloorTile        func_02023d14
#define BombActor_Update                 func_02023d78
#define BombActor_Init                   func_02023f58
#define BombActor_StateIdle              func_0202406c
#define BombActor_StateHeld              func_02024090
#define BombActor_SubStateInit           func_020240b4
#define BombActor_ClearShadow            func_020241c8
#define BombActor_EnableShadow           func_020241d4
#define BombActor_DropFromCarry          func_020241e0
#define BombActor_DestroyImmediate       func_02024208
#define BombActor_CountdownFree          func_02024214
#define BombActor_UpdateFuseSpark        func_02024234
#define BombActor_UpdatePulseScale       func_02024344
#define BombActor_SpawnExplosionDebris   func_02024400
#define ShieldActor_Update               func_02024498
#define ShieldActor_Init                 func_020244d4
#define ShieldActor_Step                 func_020245d0
#define ShieldActor_SyncHitbox           func_020246b4
#define SlotList_NoOp                    func_020247b4
#define SlotList_RotatePlayerOrder       func_020247b8
#define SlotList_InitFromPlayers         func_02024880
#define HitReaction_CalcDamage           func_020248f0
#define HitReaction_HalveRecoilSingle    func_020249b0
#define HitReaction_DampenTargetB        func_020249fc
#define HitReaction_DampenBoth           func_02024a44
#define HitReaction_Ignore               func_02024b20
#define HitReaction_HalveRecoilWrapper   func_02024b28
#define HitReaction_DamageTargetA        func_02024b38
#define HitReaction_DamageTargetB        func_02024b8c
#define HitReaction_DamageBothTargets    func_02024be8
#define HitReaction_KnockTargetA         func_02024c64
#define HitReaction_KnockTargetB         func_02024d18
#define HitReaction_KnockSameSubKind     func_02024dc0

// rom: 0x2023cc0 func_02023cc0
void Chain_InitGlyphList(u16* p)
{
    GlyphChainEntry* d = data_021349c0.entries;
    while (*p != 0xffff) {
        u32 v = data_020ce17c[*p];
        d->dataAddr = v;
        d->glyph = Chain_Glyph(v + 4);
        p++;
        d++;
    }
}

// rom: 0x2023d14 func_02023d14
void Map_PlaceCrackedFloorTile(int x, int y)
{
    int t = L_02083e54(MapTileAt2(x, y));
    if (t == 2 || t == 3 || t == 1 || t == 0x23)
        A6_TileStore16(0x401e, x, y);
}

// rom: 0x2023d54 Ent_HitTestXY
int Ent_HitTestXY(int x, int y)
{
    return L_02083e54(MapTileAt2(x, y)) == 0x401e;
}

// rom: 0x2023d78 func_02023d78
extern void Func_02085cf8(CarveActor* e);
extern void SDK_02085d34(CarveActor* e);
extern void (*const data_020ce50c[])(CarveActor*);
extern u8 data_020ce4fc[];
void BombActor_Update(CarveActor* e)
{
    if (data_0212c4b8[0] == 0 || e->state == 0) {
        if (e->isChildEffect != 0) {
            BombActor_UpdateFuseSpark(e);
        } else {
            data_020ce50c[e->state](e);
            Obj_Commit(e);
            if (e->state != 3) {
                if (e->timer17 != 0) {
                    if (--e->timer17 == 0) {
                        e->timer18 = 0x50;
                        e->pulsePhase = 0;
                        e->bits1c.b8 = 2;
                        Func_02085cf8(e);
                        g_win[0] = 0x100;
                        g_win[1] = 0x100;
                        g_win[2] = 0;
                        Win_Apply(g_win, e);
                    }
                } else if (e->timer18 != 0) {
                    if (--e->timer18 == 0) {
                        CarveActor* o;
                        if (e->state == 2 && e->subState == 1)
                            g_0212ceb0[e->slotIdx].activeFlag5 = 0;
                        SDK_02085d34(e);
                        e->state = 3;
                        e->colData = data_020ce4fc;
                        e->shadowType = 0;
                        e->timer17 = 0xf;
                        e->bits1c.b0 = 0;
                        o = (CarveActor*)((void* (*)(void))Func_0204bcc8)();
                        if (o) {
                            o->subKind = 0x20;
                            o->kind = 6;
                            o->playerIdx = e->playerIdx;
                            o->posX32 = e->posX32;
                            o->posY32 = e->posY32;
                            o->posZ32 = e->posZ32;
                            o->roomId = e->roomId;
                            o->bits1c.b30 = e->bits1c.b30;
                            ((void (*)(int, CarveActor*))func_0204c178)(6, o);
                        }
                        ((void (*)(CarveActor*, int))func_02065588)(e, 3);
                        BombActor_SpawnExplosionDebris(e);
                    } else {
                        BombActor_UpdatePulseScale(e);
                    }
                }
            }
        }
    }
    Func_020857c8(e);
}

// rom: 0x2023f58 func_02023f58
extern u8 data_020ce504[];
void BombActor_Init(CarveActor* e)
{
    CarveActor* o;
    e->bits1c.b0 = 1;
    e->state++;
    e->shadowType = 4;
    if (e->playerIdx == 0xff) {
        e->timer17 = 0xf;
    } else if (e->playerIdx == 0xfe) {
        e->timer17 = 0xf;
        e->playerIdx = 0xff;
    } else {
        e->timer17 = 0xf0;
    }
    e->hitAttr = 0x16;
    e->attackPower = 8;
    e->pushForce = 0xc;
    e->hitFlags = 8;
    e->colData = data_020ce504;
    e->hitMask = 0xb;
    e->spriteFlags = 0xce;
    e->bits1c.b6 = 3;
    e->bits1c.b20 = 1;
    e->bits1c.b16 = e->bits1c.b20;
    e->renderAttr = 9;
    e->animFrame = 0;
    Obj_SetTile(e, 5);
    o = (CarveActor*)((void* (*)(void))Func_0204bcc8)();
    if (o) {
        o->parent = e;
        o->subKind = 4;
        o->kind = 8;
        o->isChildEffect = 1;
        o->playerIdx = 0xff;
        ((void (*)(int, CarveActor*))func_0204c178)(2, o);
    }
}

// rom: 0x202406c func_0202406c
void BombActor_StateIdle(CarveActor* e)
{
    if (e->trigFlag != 0) {
        e->timer17 = 0;
        e->timer18 = 1;
    }
    f2085ccc(e);
}

// rom: 0x2024090 func_02024090
void BombActor_StateHeld(CarveActor* e)
{
    e->trigFlag = 0;
    data_020f24d4[e->subState](e);
}

// rom: 0x20240b4 func_020240b4
extern EntSlot94 g_entslot[];
void BombActor_SubStateInit(CarveActor* e)
{
    CarveActor* fx = g_entslot[e->slotIdx].ent;
    e->subState++;
    if (e->timer17 == 0 && e->timer18 == 0) {
        CarveActor* o;
        e->timer17 = 0xf0;
        e->hitAttr = 0x16;
        e->attackPower = 0xa;
        e->pushForce = 0xc;
        e->hitFlags = 8;
        e->colData = data_020ce504;
        e->hitMask = 0xb;
        e->spriteFlags = 0xce;
        e->bits1c.b0 = 1;
        e->bits1c.b6 = 3;
        e->bits1c.b20 = 1;
        e->bits1c.b16 = e->bits1c.b20;
        e->renderAttr = 9;
        e->animFrame = 0;
        Obj_SetTile(e, 5);
        o = (CarveActor*)((void* (*)(void))Func_0204bcc8)();
        if (o) {
            o->parent = e;
            o->subKind = 4;
            o->kind = 8;
            o->isChildEffect = 1;
            o->playerIdx = 0xff;
            ((void (*)(int, CarveActor*))func_0204c178)(2, o);
        }
    }
    lbl_0208ab14(e, fx);
}

// rom: 0x20241c8 func_020241c8
void BombActor_ClearShadow(CarveActor* self)
{
    self->shadowType = 0;
}

// rom: 0x20241d4 func_020241d4
void BombActor_EnableShadow(CarveActor* self)
{
    self->shadowType = 4;
}

// rom: 0x20241e0 func_020241e0
void BombActor_DropFromCarry(CarveActor* e)
{
    e->state--;
    e->subState = 0;
    if (e->timer17 > 0x3c)
        e->timer17 = 0x3c;
}

// rom: 0x2024208 func_02024208
void BombActor_DestroyImmediate(void* self)
{
    Ent_Free(self);
}

// rom: 0x2024214 func_02024214
void BombActor_CountdownFree(CarveActor* e)
{
    if (e->timer17-- != 0)
        return;
    Ent_Free(e);
}

// rom: 0x2024234 func_02024234
void BombActor_UpdateFuseSpark(CarveActor* e)
{
    CarveActor* p = e->parent;

    if (e->state == 0) {
        e->state++;
        // Written twice: mwcc drops this dead store but keeps its constant, which is why the
        // ROM materialises 9 (lr) before 0xce (ip) while storing +0x1B last.
        e->renderAttr = 9;
        e->spriteFlags = 0xce;
        e->bits1c.b0 = 1;
        e->bits1c.b6 = 3;
        e->bits1c.b20 = 0;
        e->bits1c.b16 = e->bits1c.b20;
        e->renderAttr = 9;
        Obj_SetTile(e, 6);
    }

    Obj_Commit(e);
    e->posX32 = p->posX32;
    e->posY32 = p->posY32 + 1;
    e->posZ32 = p->posZ32;
    e->bits1c.b14 = p->bits1c.b14;
    e->bits1c.b30 = p->bits1c.b30;
    if (e->timer17-- == 0) {
        e->timer17 = 0x1e;
        Ent_PlaySfx(0x53);
    }
    if (p->state == 3 || p->kind != 8 || p->subKind != 4)
        Ent_Free(e);
}

// rom: 0x2024344 func_02024344
void BombActor_UpdatePulseScale(CarveActor* e)
{
    u32 m;
    if (e->timer18 > 0x28) {
        m = 8;
    } else {
        u32 t;
        s16 s;
        m = 4;
        if (e->pulsePhase & 0x8000)
            e->pulsePhase -= 0x10;
        else
            e->pulsePhase += 0x10;
        t = e->pulsePhase & 0xf0;
        if (t == 0 || t > 0x80)
            e->pulsePhase ^= 0x8000;
        s = 0x130 - (e->pulsePhase & 0xf0);
        g_win[0] = s;
        g_win[1] = s;
        g_win[2] = 0;
        Win_Apply(g_win, e);
    }
    if (!(e->timer18 & m)) {
        e->bits1c.b16 = 0;
        return;
    }
    e->bits1c.b16 = e->bits1c.b20;
}

// rom: 0x2024400 func_02024400
void BombActor_SpawnExplosionDebris(CarveActor* e)
{
    int x, y;
    u8 nx, ny;
    y = 0x10;
    ny = 3;
    do {
        x = 0x10;
        nx = 3;
        do {
            if (SDK_02083ccc(e, x, y) == 0x3c) {
                CarveActor* o = F_02076858(0x49, 0, 0);
                if (o != 0) {
                    o->posX = e->posX + x;
                    o->posY = e->posY + y;
                }
            }
            x -= 0x10;
        } while (--nx);
        y -= 0x10;
    } while (--ny);
}

// rom: 0x2024498 func_02024498
void ShieldActor_Update(CarveActor* e)
{
    if (data_0212c4b8[0] == 0)
        data_020ce524[e->state](e);
    Func_020857c8(e);
}

// rom: 0x20244d4 func_020244d4
void ShieldActor_Init(CarveActor* e)
{
    CarveActor* p = (CarveActor*)g_0212ceb0[e->playerIdx].p28;
    if (g_0212ceb0[e->playerIdx].b1e != 0) {
        g_0212ceb0[e->playerIdx].p2c = e;
        e->state++;
        e->renderAttr = 0x60;
        e->bits1c.b16 = 3;
        e->spriteFlags = p->spriteFlags;
        e->bits1c.b6 = p->bits1c.b6;
        e->attackPower = g_0212ceb0[e->playerIdx].f3e_0 * 2 + 3;
        e->pushForce = 6;
        e->field5c = 0x600;
        e->hitAttr = 0x10;
        e->hitMask = 3;
        e->colData = func_0202a39c(8);
        lbl_0208ab14(e, p);
        List_Insert(e);
        ShieldActor_Step(e);
    } else {
        Ent_Free(e);
    }
}

// rom: 0x20245d0 func_020245d0
void ShieldActor_Step(CarveActor* e)
{
    void* p = g_0212ceb0[e->playerIdx].p28;
    u8 f;
    e->recoilTimer = 0;
    if (g_0212ceb0[e->playerIdx].p2c != e) {
        func_0202a568(e->colData);
        SDK_020841b0(e);
        Ent_Free(e);
        return;
    }
    f = g_0212ceb0[e->playerIdx].b1e;
    if (f == 0) {
        func_0202a568(e->colData);
        SDK_020841b0(e);
        g_0212ceb0[e->playerIdx].p2c = 0;
        Ent_Free(e);
        return;
    }
    if ((f & 0x40) && !(f & 0x80)) {
        e->bits1c.b0 = 1;
        e->hitFlags = 0xad;
        ShieldActor_SyncHitbox(e, (CarveActor*)p);
        return;
    }
    e->bits1c.b0 = e->hitFlags = 0;
}

// rom: 0x20246b4 func_020246b4
void ShieldActor_SyncHitbox(CarveActor* e, CarveActor* p)
{
    u8 c;
    e->facingDir = p->facingDir & 0xe;
    if (e->facingDir & 2)
        e->bits1c.b2 = p->bits1c.b2 ^ 1;
    else
        e->bits1c.b2 = p->bits1c.b2;
    c = p->animId;
    if (c >= 0x9c && c < 0xa0)
        e->sortOffset = p->sortOffset - 8;
    else
        e->sortOffset = 0xff;
    ((CarveCollider*)e->colData)->x0 = data_020ce52c[(e->facingDir >> 1) * 4];
    ((CarveCollider*)e->colData)->y0 = data_020ce52c[(e->facingDir >> 1) * 4 + 1];
    ((CarveCollider*)e->colData)->x1 = data_020ce52c[(e->facingDir >> 1) * 4 + 2];
    ((CarveCollider*)e->colData)->y1 = data_020ce52c[(e->facingDir >> 1) * 4 + 3];
    lbl_0208a224(e, 0, data_020ce51c[e->facingDir & 0xe], data_020ce51c[(e->facingDir & 0xe) + 1]);
}

// rom: 0x20247b4 func_020247b4
void SlotList_NoOp(void)
{ }

// rom: 0x20247b8 func_020247b8
// Clear the sixteen 0x90-byte slots' +0x0C flag, then rotate the first N slots' +0x08 word
// left by one for 2..4 players.  The volatile spellings keep the flag stores ahead of the
// player-count read, as in the ROM.
void SlotList_RotatePlayerOrder(void)
{
    ((volatile Slot90*)data_0212e590)[0].bc = 0;
    ((volatile Slot90*)data_0212e590)[1].bc = 0;
    ((volatile Slot90*)data_0212e590)[2].bc = 0;
    ((volatile Slot90*)data_0212e590)[3].bc = 0;
    ((volatile Slot90*)data_0212e590)[4].bc = 0;
    ((volatile Slot90*)data_0212e590)[5].bc = 0;
    ((volatile Slot90*)data_0212e590)[6].bc = 0;
    ((volatile Slot90*)data_0212e590)[7].bc = 0;
    ((volatile Slot90*)data_0212e590)[8].bc = 0;
    ((volatile Slot90*)data_0212e590)[9].bc = 0;
    ((volatile Slot90*)data_0212e590)[10].bc = 0;
    ((volatile Slot90*)data_0212e590)[11].bc = 0;
    ((volatile Slot90*)data_0212e590)[12].bc = 0;
    ((volatile Slot90*)data_0212e590)[13].bc = 0;
    ((volatile Slot90*)data_0212e590)[14].bc = 0;
    ((volatile Slot90*)data_0212e590)[15].bc = 0;
    switch (*(volatile u8*)data_0212c7c8) {
    case 2: {
        u32 t = data_0212e590[0].w8;
        data_0212e590[0].w8 = data_0212e590[1].w8;
        data_0212e590[1].w8 = t;
        break;
    }
    case 3: {
        u32 t = data_0212e590[0].w8;
        data_0212e590[0].w8 = data_0212e590[1].w8;
        data_0212e590[1].w8 = data_0212e590[2].w8;
        data_0212e590[2].w8 = t;
        break;
    }
    case 4: {
        u32 t = data_0212e590[0].w8;
        data_0212e590[0].w8 = data_0212e590[1].w8;
        data_0212e590[1].w8 = data_0212e590[2].w8;
        data_0212e590[2].w8 = data_0212e590[3].w8;
        data_0212e590[3].w8 = t;
        break;
    }
    }
}

// rom: 0x2024880 func_02024880
extern u32 data_0213490c;
void SlotList_InitFromPlayers(void)
{
    func_02029a50(data_0212e590, 0x900);
    data_0212e590[0].prev = data_0212e590;
    data_0212e590[0].next = data_0212e590;
    data_0213490c = (u32)data_0212e590;
    data_0212e590[0].w8 = (u32)g_0212ceb0[0].p28;
    if (g_0212ceb0[1].p28 == 0)
        return;
    List_Insert(g_0212ceb0[1].p28);
    if (g_0212ceb0[2].p28 == 0)
        return;
    List_Insert(g_0212ceb0[2].p28);
    if (g_0212ceb0[3].p28 == 0)
        return;
    List_Insert(g_0212ceb0[3].p28);
}

// rom: 0x20248f0 func_020248f0
int HitReaction_CalcDamage(CarveActor* e, CarveActor* o)
{
    int r;
    if (e->kind == 1) {
        int n = o->attackPower - g_0212ceb0[e->playerIdx].f3e_2;
        if (n <= 1)
            n = 1;
        r = func_02025d9c(e, -(s8)n);
        L_02085f98(e, 0xc3);
    } else {
        r = (s16)(e->health - o->attackPower);
        if (e->kind == 3) {
            if (e->altHitSfx)
                L_02085f98(e, 0x2d);
            else
                L_02085f98(e, 4);
        }
    }
    if (r <= 0) {
        e->hitFlags &= 0x7f;
        return 0;
    }
    return r & 0xff;
}

// rom: 0x20249b0 func_020249b0
void HitReaction_HalveRecoilSingle(CarveActor* a, CarveActor* b)
{
    if (a->kind == 8 && a->subKind == 9) {
        a->recoilTimer = (s8)a->recoilTimer >> 1;
        a->recoilDir = (s8)a->recoilDir >> 1;
    } else {
        b->recoilTimer = (s8)b->recoilTimer >> 1;
        b->recoilDir = (s8)b->recoilDir >> 1;
    }
}

// rom: 0x20249fc func_020249fc
void HitReaction_DampenTargetB(CarveActor* a, CarveActor* b)
{
    if ((a->kind == 8 || a->kind == 1) && (b->kind == 8 || b->kind == 1)) {
        b->recoilTimer = ((s8)b->recoilTimer >> 1) + ((s8)b->recoilTimer >> 2);
        b->recoilDir = ((s8)b->recoilDir >> 1) + ((s8)b->recoilDir >> 2);
    }
}

// rom: 0x2024a44 func_02024a44
void HitReaction_DampenBoth(CarveActor* a, CarveActor* b)
{
    if ((a->kind == 8 || a->kind == 1) && (b->kind == 8 || b->kind == 1)) {
        a->recoilTimer = ((s8)a->recoilTimer >> 1) + ((s8)a->recoilTimer >> 2);
        a->recoilDir = ((s8)a->recoilDir >> 1) + ((s8)a->recoilDir >> 2);
        b->recoilTimer = ((s8)b->recoilTimer >> 1) + ((s8)b->recoilTimer >> 2);
        b->recoilDir = ((s8)b->recoilDir >> 1) + ((s8)b->recoilDir >> 2);
    }
}

// rom: 0x2024ab0 _Z12Ent_SpawnMidP3EntS0_
void _Z12Ent_SpawnMidP3EntS0_(CarveActor* a, CarveActor* b)
{
    CarveActor* o = F_02076858(0xf, 0x10, 0);
    if (o == 0)
        return;
    o->posX = (a->posX + b->posX) >> 1;
    o->posY = (a->posY + b->posY) >> 1;
    o->posZ = (a->posZ + b->posZ) >> 1;
    o->roomId = a->roomId;
    lbl_0208ae78(o);
}

// rom: 0x2024b20 func_02024b20
int HitReaction_Ignore(void)
{ return 0; }

// rom: 0x2024b28 func_02024b28
int HitReaction_HalveRecoilWrapper(CarveActor* a, CarveActor* b)
{
    HitReaction_HalveRecoilSingle(a, b);
    return 1;
}

// rom: 0x2024b38 func_02024b38
int HitReaction_DamageTargetA(CarveActor* a, CarveActor* b)
{
    a->health = HitReaction_CalcDamage(a, b);
    a->recoilDir = b->pushForce;
    if (b->pushForce & 0x80)
        a->recoilTimer = -0x10 - (s8)b->pushForce;
    else
        a->recoilTimer = (s8)b->pushForce + 0x10;
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2024b8c func_02024b8c
int HitReaction_DamageTargetB(CarveActor* b, CarveActor* a)
{
    a->health = HitReaction_CalcDamage(a, b);
    a->recoilDir = b->pushForce;
    if (a->pushForce & 0x80)
        a->recoilTimer = -0x10 - (s8)a->pushForce;
    else
        a->recoilTimer = (s8)a->pushForce + 0x10;
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2024be8 func_02024be8
int HitReaction_DamageBothTargets(CarveActor* a, CarveActor* b)
{
    int d;
    a->health = HitReaction_CalcDamage(a, b);
    a->recoilDir = b->pushForce;
    if (b->pushForce & 0x80)
        d = -0x10 - (s8)b->pushForce;
    else
        d = (s8)b->pushForce + 0x10;
    a->recoilTimer = d;
    b->health = HitReaction_CalcDamage(b, a);
    b->recoilDir = a->pushForce;
    if (b->pushForce & 0x80)
        b->recoilTimer = -0x10 - (s8)b->pushForce;
    else
        b->recoilTimer = (s8)b->pushForce + 0x10;
    return 1;
}

// rom: 0x2024c64 func_02024c64
int HitReaction_KnockTargetA(CarveActor* a, CarveActor* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()->isActive != 0 && a->kind == 1 && b->kind == 8 && b->playerIdx < 2)
        return 0;
    a->recoilDir = b->pushForce;
    if (b->pushForce & 0x80)
        d = (s8)b->pushForce + (s8)b->pushForce / 4;
    else
        d = -((s8)b->pushForce + (s8)b->pushForce / 4);
    a->recoilTimer = d;
    HitReaction_DampenTargetB(b, a);
    if (b->recoilTimer == 0)
        b->recoilTimer = 0xff;
    HitReaction_HalveRecoilSingle(a, b);
    return 1;
}

// rom: 0x2024d18 func_02024d18
int HitReaction_KnockTargetB(CarveActor* a, CarveActor* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()->isActive != 0 && b->kind == 1 && a->kind == 8 && b->playerIdx < 2)
        return 0;
    b->recoilDir = a->pushForce;
    if (a->pushForce & 0x80)
        d = (s8)a->pushForce + (s8)a->pushForce / 4;
    else
        d = -((s8)a->pushForce + (s8)a->pushForce / 4);
    b->recoilTimer = d;
    HitReaction_DampenTargetB(a, b);
    if (a->recoilTimer == 0)
        a->recoilTimer = 0xff;
    return 1;
}

// rom: 0x2024dc0 func_02024dc0
int HitReaction_KnockSameSubKind(CarveActor* a, CarveActor* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()->isActive != 0 && a->kind == 8 && b->kind == 8 && b->subKind == a->subKind && (u8)(b->subKind + 0xff) <= 2)
        return 0;
    a->recoilDir = b->pushForce;
    if (b->pushForce & 0x80)
        d = (s8)b->pushForce + (s8)b->pushForce / 4;
    else
        d = -((s8)b->pushForce + (s8)b->pushForce / 4);
    a->recoilTimer = d;
    b->recoilDir = a->pushForce;
    if (a->pushForce & 0x80)
        d = (s8)a->pushForce + (s8)a->pushForce / 4;
    else
        d = -((s8)a->pushForce + (s8)a->pushForce / 4);
    b->recoilTimer = d;
    HitReaction_DampenBoth(a, b);
    return 1;
}
