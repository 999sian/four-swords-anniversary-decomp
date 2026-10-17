// Carved unit 0x02020fbc-0x02022110: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"

// ===== callees of the asm transcriptions =====
extern "C" void Ent_Free(...);
extern "C" void data_020cd698(...);
extern "C" void data_020f24c4(...);
extern "C" void func_0200df54(...);
extern "C" void func_0204fd40(...);
extern "C" void func_02020fbc(void);
extern "C" void func_02020fc8(unsigned char* a);
extern "C" void func_020216d0(unsigned char* a);
extern "C" void func_02021714(unsigned char* a);
extern "C" void func_02021748(unsigned char* a);
extern "C" int func_02021b78(int a, int b);
extern "C" int func_020220c0(unsigned char* a);
extern "C" unsigned char data_0212c4b8[];
extern "C" void Func_020857c8(unsigned char* a);
extern "C" int L_020856cc(unsigned char* a, int b);
extern "C" int L_02083d00(int a, int b);
extern "C" int SDK_020860dc(void* a);

// ===== declarations from src/regions/w5_f2.cpp =====
#define func_02020fbc W5_F2_func_02020fbc
#define func_02021b90 W5_F2_func_02021b90
extern "C" {

extern "C" void func_02020fbc(...);

extern "C" void Ent_RecalcBox(...);

extern "C" void data_020f24cc(...);

extern "C" void Obj_HitTest(...);
extern "C" void Obj_Commit(...);

extern "C" void func_0204fd40(...);

extern "C" void L_02086168(...);

extern "C" void MM06_SpawnFx(...);

extern "C" void En_fxTable(...);
extern "C" void data_021180a8(...);

extern "C" const signed char data_020cd688[];
extern "C" void LookupPairAlt(...);

extern "C" void data_020cd690(...);
extern "C" void L_02083cdc(...);

extern "C" void data_020cd680(...);
extern "C" void data_0211857c(...);
extern "C" void func_02029a50(...);

extern "C" void List_Insert(...);
extern "C" void L_02085890(...);
extern "C" void GetGlobalContext(...);

extern "C" void Obj_SetTile(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void SDK_020841b0(...);
extern "C" void _ZN11GameContext10zelmapWordEj(...);

extern "C" void L_02085f98(...);
extern "C" void g_entTick(...);
extern "C" void func_02076a20(...);
extern "C" void SDK_0203694(...);
extern "C" void MI_UncompressLZ16(...);

extern "C" void L_0208ab14(...);
extern "C" void Func_0204bcc8(...);
extern "C" void Ent_Free(...);
extern "C" void func_02021b90(...);
extern "C" void func_02016448(...);
extern "C" void Scan_GlyphLane(...);

extern "C" void func_02015ac8(...);
extern "C" void F_02076858(...);
extern "C" void func_0204c178(...);
extern "C" void L_02089e28(...);
extern "C" unsigned char data_020ce4d0[];
extern "C" void g_tbl19(...);
extern "C" void Func_02056f30(...);
extern "C" void func_02029b38(...);
extern "C" void Scan_ShiftJisLane(...);
// w5_f2: fresh NitroSDK WM-library functions 0x0201e4c4-0x0202203c (PAL canonical),
// transcribed from the ROM as top-level mwcc asm functions.
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
typedef volatile u16 vu16;

void func_0201e4c4(void);
void func_0201e6f8(void);
void func_0201e974(void);
void func_0201ec60(void);
void func_0201ecc0(void);
void func_0201ee4c(void);
void func_0201eedc(void);
void func_0201f3c4(void);
void func_0201f50c(void);
void func_0201f69c(void);
void func_0201f730(void);
void WM_StartScanEx(void);
void WM_StartConnectEx(void);
void WM_Disconnect(void);
void WM_StepDataSharing(void);
void func_02020894(void);
void func_0202096c(void);
void func_02020aa0(void);
void func_02020b84(void);
void func_02020c54(void);
void WM_SetGameInfo(void);
void WM_MeasureChannel(void);
void func_02021004(u8* p);
struct Ent;
void func_020212b8(Ent* e);
void func_02021784(u8* p);
void func_020218a0(u8* e);
void func_02021a10(void);
void func_02021a94(u32 a, u32 b, int c);
void func_02021c28(void);
void func_02021df4(u32 a, int b);
struct LoadRec;
void func_02021ec4(LoadRec* r, int keep);
void func_02021fb0(void);

void func_0201e4c4(void);  // 0x0201e4c4: body moved to src/carve/g_0201e4c4.cpp

void func_0201e6f8(void);  // 0x0201e6f8: body moved to src/carve/g_0201e4c4.cpp

void func_0201e974(void);  // 0x0201e974: body moved to src/carve/g_0201e4c4.cpp

void func_0201ec60(void);  // 0x0201ec60: body moved to src/carve/g_0201e4c4.cpp

void func_0201ecc0(void);  // 0x0201ecc0: body moved to src/carve/g_0201e4c4.cpp

void func_0201ee4c(void);  // 0x0201ee4c: body moved to src/carve/g_0201e4c4.cpp

void func_0201eedc(void);  // 0x0201eedc: body moved to src/carve/g_0201e4c4.cpp

void func_0201f3c4(void);  // 0x0201f3c4: body moved to src/carve/g_0201e4c4.cpp

void func_0201f50c(void);  // 0x0201f50c: body moved to src/carve/g_0201e4c4.cpp

void func_0201f69c(void);  // 0x0201f69c: body moved to src/carve/g_0201e4c4.cpp

void func_0201f730(void);  // 0x0201f730: body moved to src/carve/g_0201e4c4.cpp

void WM_StartScanEx(void);  // 0x0201fbc8: body moved to src/carve/g_0201e4c4.cpp

void WM_StartConnectEx(void);  // 0x0201fd70: body moved to src/carve/g_0201e4c4.cpp

void WM_Disconnect(void);  // 0x0201fe50: body moved to src/carve/g_0201e4c4.cpp

void WM_StepDataSharing(void);  // 0x02020564: body moved to src/carve/g_0201e4c4.cpp

void func_02020894(void);  // 0x02020894: body moved to src/carve/g_0201e4c4.cpp

void func_0202096c(void);  // 0x0202096c: body moved to src/carve/g_0201e4c4.cpp

void func_02020aa0(void);  // 0x02020aa0: body moved to src/carve/g_0201e4c4.cpp

void func_02020b84(void);  // 0x02020b84: body moved to src/carve/g_0201e4c4.cpp

void func_02020c54(void);  // 0x02020c54: body moved to src/carve/g_0201e4c4.cpp

void WM_SetGameInfo(void);  // 0x02020e28: body moved to src/carve/g_0201e4c4.cpp

void WM_MeasureChannel(void);  // 0x02020eec: body moved to src/carve/g_0201e4c4.cpp

}
#undef func_02020fbc
#undef func_02021b90
// (forward declarations: ROM order differs from the old file order)
extern "C" {
void func_02021004(u8* p);
struct Ent;
void func_020212b8(Ent* e);
void func_02021784(u8* p);
void func_020218a0(u8* e);
void func_02021a10(void);
void func_02021a94(u32 a, u32 b, int c);
void func_02021c28(void);
void func_02021df4(u32 a, int b);
struct LoadRec;
void func_02021ec4(LoadRec* r, int keep);
void func_02021fb0(void);
}

// ===== declarations from src/regions/w6_g20.cpp =====
#define GetGlobalContext W6_G20_GetGlobalContext
#define func_0204fd40 W6_G20_func_0204fd40
#define func_0204c178 W6_G20_func_0204c178
#define func_02076a20 W6_G20_func_02076a20
#define func_02021a94 W6_G20_func_02021a94
#define func_02021b78 W6_G20_func_02021b78
#define func_02021c28 W6_G20_func_02021c28
#include "regiona20.h"
#include "s1_ent.h"

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

// --- NitroSDK WM data sharing (wm_ds.c) --------------------------------------------------------
struct WMDataSet {
    u16 aidBitmap;
    u16 receivedBitmap;
    u16 data[254];
};

struct WMDataSharingInfo {
    WMDataSet ds[4];
    u16 seqNum[4];
    u16 writeIndex, sendIndex, readIndex, aidBitmap, dataLength, stationNumber, dataSetLength, port,
        doubleMode, currentSeqNum, state, reserved;
};

// --- glyph / canvas tiles ----------------------------------------------------------------------
extern "C" int func_02021b78(...); // 0x02021b78
void func_02021a94(u32, u32, int);
extern "C" u16 data_020cd724[]; // 0x020cd724

// (declarations found between functions in src/regions/w6_g20.cpp)
static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}
#undef GetGlobalContext
#undef func_0204fd40
#undef func_0204c178
#undef func_02076a20
#undef func_02021a94
#undef func_02021b78
#undef func_02021c28
// (forward declarations: ROM order differs from the old file order)
void func_02021b90(int param_1, u32 param_2);
int func_0202203c(u8* param_1);

// ===== bodies =====

// rom: 0x02020fbc func_02020fbc
extern "C" void func_02020fbc(void)
{
    func_0200df54();
}

// rom: 0x02020fc8 func_02020fc8
extern "C" void func_02020fc8(u8* a)
{
    if (data_0212c4b8[0] == 0)
        ((void (**)(u8*))data_020cd698)[a[0x14]](a);
    Func_020857c8(a);
}

extern "C" {
struct EntBits {
    u32 b0 : 2;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 6;
    u32 b14 : 2;
    u32 b16 : 4;
    u32 b20 : 10;
    u32 b30 : 2;
};
struct Ent5E { u8 b0 : 2; u8 b2 : 6; };
#define EB(e) (*(EntBits*)&(e)->flags)
#define E5E(e) (*(Ent5E*)((u8*)(e) + 0x5e))
extern "C" u8 data_0212cedc[];
// rom: 0x2021004 func_02021004
void func_02021004(u8* p)
{
    Ent* e = (Ent*)p;
    Ent* owner;
    owner = *(Ent**)((u8*)En_fxTable + e->kind * 0x94);
    e->state++;
    EB(e).b16 = 0;
    EB(e).b0 = 1;
    EB(e).b14 = EB(owner).b14;
    E5E(e).b0 = E5E(owner).b0;
    e->f2a = owner->f2a;
    if (e->timer2 != 0) {
        e->f46 = 0xf;
        e->f40 = 0x15;
        e->f3f = 4;
        e->f6c = 0x6a;
        e->f1b = 9;
        e->arg = e->f44 > 3 ? 0x400 : 0x300;
        e->f2b = (owner->f2a & 0xe) << 2;
        e->f20 = 0xc0;
        EB(e).b6 = 3;
        e->x = owner->x + data_020cd688[e->f2a];
        e->u34.h.y = owner->u34.h.y + data_020cd688[e->f2a + 1];
        {
            u16 layer = owner->f50;
            if ((layer & 0xc000) == 0x8000)
                e->slot = 1;
            e->f50 = layer;
        }
        EB(e).b30 = EB(owner).b30;
        if (e->f2a == 2) {
            e->u64.f64 = 5;
            EB(e).b2 = 1;
        } else if (e->f2a == 0) {
            e->f68 = -5;
        } else if (e->f2a == 4) {
            EB(e).b3 = 1;
            e->f68 = 5;
        } else {
            e->u64.f64 = -5;
        }
        if (e->f2a == 2 || e->f2a == 6) {
            e->f48 = (void (*)())data_020cd690;
            *((u8*)e + 0x23) = 1;
        } else {
            e->f48 = (void (*)())data_020cd680;
            *((u8*)e + 0x23) = 2;
        }
        List_Insert(e);
        if (e->f44 > 3)
            *((u8*)e + 0x23) += 0xd;
        Obj_SetTile(e, *((u8*)e + 0x23));
        L_02085f98(*(Ent**)((u8*)En_fxTable + e->kind * 0x94), 2);
        e->f3c = owner->f3c + 1;
        e->f5c = owner->f5c;
    } else {
        Ent* n;
        *(Ent**)(data_0212cedc + e->kind * 0x94) = e;
        L_0208ab14(e, owner);
        e->f44 = 3;
        e->f1b = 0x62;
        e->f20 = owner->f20;
        EB(e).b6 = EB(owner).b6;
        if ((owner->f2a >> 1) == 1)
            EB(e).b2 = 1;
        n = ((Ent* (*)(...))F_02076858)(0x52, e->kind, 1);
        if (n != 0) {
            *(u32*)&n->f30 = *(u32*)&e->f30;
            n->u34.f34 = e->u34.f34;
        }
    }
}
}

// Canvas block returned by Func_02056f30 (0x02056F30).
struct Cv {
    u32 hdr;
    u16 map[0x1000];
    u8 attr[0x1000];
    u16 chr[0x1000];
    u16 pal[0x1000];
    u16 tiles[1][4];
};
#define CALLI(f) ((int (*)(...))(f))
extern "C" {
struct Scroll648 { u8 pad[0x18]; u16 x; u16 y; };
extern Scroll648 data_0212c648;
extern "C" u8 data_0212ced1[], data_0212ceb4[];
// rom: 0x20212b8 func_020212b8
void func_020212b8(Ent* e)
{
    Ent* owner = *(Ent**)((u8*)En_fxTable + e->kind * 0x94);
    int zero = 0;
    if (e->timer2 != 0) {
        Cv* cv;
        Obj_Commit(e);
        if (e->f6c < 0x18)
            EB(e).b0 ^= 1;
        if (--e->f6c == 0) {
            SDK_020841b0(e);
            Ent_Free(e);
            return;
        }
        if (CALLI(Obj_HitTest)(e, 4, (u16)(e->x + (s16)e->u64.f64), (u16)(e->u34.h.y + (s16)e->f68)) != 0) {
            if (e->f44 > 3)
                return;
            SDK_020841b0(e);
            Ent_Free(e);
            return;
        }
        func_0204fd40(e);
        e->timer++;
        if (e->f44 > 3 && (e->timer & 7) == 0)
            func_02076a20(e, 0x14, 0);
        if (e->slot == 0)
            L_02086168(e);
        MM06_SpawnFx(e);
        cv = (Cv*)CALLI(Func_02056f30)(e->f50);
        if (CALLI(LookupPairAlt)(cv->pal[(u16)(cv->map[((e->x - data_0212c648.x) >> 4) | (((e->u34.h.y - data_0212c648.y) >> 4) << 6)] & 0x7ff)], data_021180a8) == 0
            && CALLI(L_02083cdc)(e) != 0x47
            && CALLI(L_02085890)(e, data_0211857c, (u16)e->x, (u16)e->u34.h.y) != 0) {
            e->state++;
            if (e->f44 > 3)
                *((u8*)e + 0x23) -= 0xd;
            e->timer = 0x1e;
            Obj_SetTile(e, (u8)(*((u8*)e + 0x23) + 2));
            SDK_020841b0(e);
            e->f3c = zero;
            e->arg = e->f3c;
            {
                s32 v = *(s32*)&e->f30;
                if (v <= 0) v = zero;
                *(s32*)&e->f30 = v;
            }
            e->u34.f34 = (s32)e->u34.f34 <= 0 ? 0 : e->u34.f34;
            Ent_PlaySfx(0x90);
        }
        if (e->f41 == 0)
            return;
        SDK_020841b0(e);
        if ((e->f41 & 0x3f) != 0 && (e->f41 & 0x3f) <= 0x15) {
            EB(e).b0 = 1;
            e->state = 3;
            e->f2b ^= 0x10;
            e->arg = 0x100;
            e->f10 = 0x8000;
            Obj_SetTile(e, 8);
            e->f3c = zero;
            return;
        }
        e->state++;
        e->timer = 1;
        EB(e).b0 = 0;
        return;
    }
    {
        u8* cnt = data_0212ced1 + e->kind * 0x94;
        if (*cnt != 0) {
            if (*cnt < 0x5a)
                (*cnt)++;
            else
                e->f44 = 6;
        }
    }
    if (e->f44 > 3) {
        if ((*(u16*)g_entTick & 7) < 4)
            EB(e).b16 = 0;
        else
            EB(e).b16 = 3;
    }
    e->f21 = owner->f21;
    if (owner->f29 & 1) {
        u8 st = data_0212ceb4[e->kind * 0x94];
        if (st != 0 && !(st & 8)) {
            Ent* n = (Ent*)CALLI(Func_0204bcc8)();
            if (n != 0) {
                n->f09 = 3;
                n->f08 = 8;
                n->kind = e->kind;
                n->timer2 = 1;
                n->f44 = e->f44;
                func_0204c178(2, n);
            }
        }
    }
    {
        u8 st = data_0212ceb4[e->kind * 0x94];
        if (st != 0 && !(st & 8))
            return;
    }
    *(u32*)(data_0212cedc + e->kind * 0x94) = zero;
    data_0212ced1[e->kind * 0x94] = zero;
    SDK_020841b0(e);
    Ent_Free(e);
}
}

// rom: 0x020216d0 func_020216d0
extern "C" void func_020216d0(u8* a)
{
    if (a[0x17] < 0xf)
        Obj_SetTile(a, a[0x23]);
    else
        Obj_Commit(a);
    if (a[0x17]-- == 0)
        Ent_Free(a);
}

// rom: 0x02021714 func_02021714
extern "C" void func_02021714(u8* a)
{
    Obj_Commit(a);
    func_0204fd40(a);
    if (L_020856cc(a, 0x2000) == 0)
        Ent_Free(a);
}

// rom: 0x02021748 func_02021748
extern "C" void func_02021748(u8* a)
{
    if (data_0212c4b8[0] == 0)
        ((void (**)(u8*))data_020f24c4)[a[0x14]](a);
    Func_020857c8(a);
}

extern "C" {
// rom: 0x2021784 func_02021784
void func_02021784(u8* p)
{
    Ent* e = (Ent*)p;
    Ent* owner = *(Ent**)((u8*)En_fxTable + e->kind * 0x94);
    Ent_RecalcBox(owner, e);
    e->flags = (e->flags & ~3) | 1;
    e->f46 = 0xc;
    e->f3c = owner->f3c + 1;
    e->f5c = owner->f5c;
    e->flags = (e->flags & ~0xc0) | 0xc0;
    e->f40 = 0x23;
    e->f48 = (void (*)())data_020f24cc;
    e->f3f = 0x46;
    e->state++;
    e->arg = 0x380;
    e->f20 = 0;
    e->flags = (e->flags & ~0xf0000) | 0x10000;
    e->f1b = 0x7f;
    if ((e->f50 & 0xc000) == 0x8000) e->slot = 1;
    e->f2a = owner->f2a;
    e->f2b = owner->f2a << 2;
    e->f44 = 4;
    e->u64.f64 = 0x3c;
    Obj_SetTile(e, (u8)((e->f2a >> 1) + 0xc));
    List_Insert(e);
    func_0204fd40(e);
    Ent_PlaySfx(0x45);
    func_020218a0(p);
}
}


extern "C" {
// rom: 0x20218a0 func_020218a0
extern void thumb_02086168(void*);
extern int thumb_02085890(...);
extern int thumb_02089e28(...);
void func_020218a0(u8* p)
{
    Ent* e = (Ent*)p;
    Cv* cv;
    if (e->u64.f64-- == 0) {
        goto dead;
    }
    Obj_Commit(e);
    func_0204fd40(e);
    e->timer++;
    if (e->slot == 0)
        thumb_02086168(e);
    MM06_SpawnFx(e);
    cv = (Cv*)CALLI(Func_02056f30)(e->f50);
    if (CALLI(LookupPairAlt)(cv->pal[(u16)(cv->map[((e->x - data_0212c648.x) >> 4) | (((e->u34.h.y - data_0212c648.y) >> 4) << 6)] & 0x7ff)], data_021180a8) == 0
        && CALLI(L_02083cdc)(e) != 0x47
        && CALLI(thumb_02085890)(e, data_0211857c, (u16)e->x, e->u34.h.y & 0xffff) != 0) {
        SDK_020841b0(e);
        func_02076a20(e, 0x19, 0);
        Ent_Free(e);
    }
    if (e->f41 != 0) {
        SDK_020841b0(e);
        func_02076a20(e, 0x19, 0);
        Ent_Free(e);
    }
    if (CALLI(thumb_02089e28)(e, 0xc) != 0) {
        SDK_020841b0(e);
        Ent_Free(e);
    }
    return;
dead:
    SDK_020841b0(e);
    Ent_Free(e);
}
}

extern "C" {
extern "C" u16 data_0212c770[];
extern "C" u16 data_0212c77c[];
extern "C" u16* data_02163fa4[];
extern "C" u16* data_02158fa0[];
extern "C" u32 data_02134a68[];
extern "C" u16 g_0212c75c[];
// rom: 0x2021a10 func_02021a10
void func_02021a10(void)
{
    data_02158fa0[0] = data_0212c77c;
    u16 b = *(u16*)(data_020ce4d0 + 0x20);
    data_02163fa4[0] = data_0212c770;
    u16 a = *(u16*)(data_020ce4d0 + 0x22);
    data_0212c77c[0] = b;
    data_0212c770[0] = a;
    u32* p = data_02134a68;
    for (u16 i = 0; i < 8; i++) {
        *p = 0;
        p += 2;
    }
    g_0212c75c[0] |= 0x600;
}
}

extern "C" {
// rom: 0x2021a94 func_02021a94
extern u8* contextEntry27f;
extern u16 data_02140fa0[];
extern u16 data_02148fa0[];
extern u8 data_0212c4c8[];
extern u8 data_021348f4[];
struct CvBody { u16 map[0x1000]; u8 attr[0x1000]; u16 chr[0x1000]; u16 pal[0x800]; u16 pal2[0x800]; u16 tiles[4]; };
struct CvB { u32 hdr; CvBody b; };
void func_02021a94(u32 a, u32 b, int c)
{
    CvB* cv;
    u16 t;
    u16* dst;
    u16* q;
    u32 idx;
    if (a < 0x800) {
    cv = (CvB*)CALLI(Func_02056f30)(c);
    t = cv->b.pal2[a];
    cv->b.map[b] = t;
    cv->b.attr[b] = contextEntry27f[a];
    idx = ((b & 0x3f) << 1) + ((b & 0xfc0) << 2);
    if ((c >> 14) != 2) dst = data_02140fa0 + idx; else dst = data_02148fa0 + idx;
    q = &cv->b.tiles[t * 4];
    dst[0] = q[0];
    dst[1] = q[1];
    dst[0x80] = q[2];
    dst[0x81] = q[3];
    data_021348f4[data_0212c4c8[0]] = 1;
    } else {
        func_02021df4(b, c);
    }
}
}

// rom: 0x02021b78 func_02021b78
extern "C" int thumb_02083d00(int a, int b);   // L_02083d00 (Thumb)
extern "C" int func_02021b78(int a, int b)
{
    return thumb_02083d00(a, b) != 0x43;
}

#define func_02021a94 W6_G20_func_02021a94
#define func_02021b78 W6_G20_func_02021b78
// rom: 0x02021b90 func_02021b90
void func_02021b90(int param_1, u32 param_2)
{
    u32 mask;

    if (func_02021b78() != 0)
        return;

    mask = func_02021b78(param_1 - 0x40U & 0xffff, param_2);
    mask |= func_02021b78(param_1 + 1U & 0xffff, param_2) << 1;
    mask |= func_02021b78(param_1 + 0x40U & 0xffff, param_2) << 2;
    mask |= func_02021b78(param_1 - 1U & 0xffff, param_2) << 3;
    func_02021a94(data_020cd724[mask], param_1, param_2);
}
#undef func_02021a94
#undef func_02021b78

#define func_02021b90 W5_F2_func_02021b90
extern "C" {
// rom: 0x2021c28 func_02021c28
asm void func_02021c28(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r1
    mov r4, r2
    cmp r0, #0x158
    bne _L2021de4
    ldr r3, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    ldrb r3, [r3, #1]
    cmp r3, #1
    cmpne r3, #6
    beq _L2021cb8
    dcd REGW(0xfa01868f, 0xfa018687, 0xfa018676) // blx SDK_0203694
    mov r0, r5, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    ldmia sp!, {r3, r4, r5, pc}
_L2021cb8:
    cmp r3, #6
    bne _L2021dd4
    ldr r1, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    ldr r2, =g_tbl19
    ldrb r1, [r1, #0x48]
    ldr r2, [r2, r3, lsl #2]
    ldr r1, [r2, r1, lsl #3]
    ldrb r1, [r1, #1]
    cmp r1, #0xb
    cmpne r1, #0xc
    bne _L2021d64
    tst r4, #0x8000
    mov r1, r5
    mov r2, r4
    beq _L2021cfc
    bl func_02021a94
    ldmia sp!, {r3, r4, r5, pc}
_L2021cfc:
    dcd REGW(0xfa018664, 0xfa01865c, 0xfa01864b) // blx SDK_0203694
    mov r0, r5, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    ldmia sp!, {r3, r4, r5, pc}
_L2021d64:
    mov r1, r5
    mov r2, r4
    dcd REGW(0xfa018648, 0xfa018640, 0xfa01862f) // blx SDK_0203694
    mov r0, r5, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    add r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    sub r0, r5, #0x40
    mov r0, r0, lsl #0x10
    mov r1, r4
    mov r0, r0, lsr #0x10
    bl func_02021b90
    ldmia sp!, {r3, r4, r5, pc}
_L2021dd4:
    mov r1, r5
    mov r2, r4
    bl func_02021a94
    ldmia sp!, {r3, r4, r5, pc}
_L2021de4:
    bl func_02021a94
    ldmia sp!, {r3, r4, r5, pc}
}
}
#undef func_02021b90

extern "C" {
// rom: 0x2021df4 func_02021df4
void func_02021df4(u32 a, int b)
{
    CvB* cv = (CvB*)CALLI(Func_02056f30)(b);
    u16 t;
    u16* dst;
    u16* q;
    u32 idx;
    t = cv->b.chr[a];
    cv->b.map[a] = t;
    cv->b.attr[a] = contextEntry27f[cv->b.pal[t]];
    idx = ((a & 0x3f) << 1) + ((a & 0xfc0) << 2);
    if ((b >> 14) != 2) dst = data_02140fa0 + idx; else dst = data_02148fa0 + idx;
    q = &cv->b.tiles[t * 4];
    dst[0] = q[0];
    dst[1] = q[1];
    dst[0x80] = q[2];
    dst[0x81] = q[3];
    data_021348f4[data_0212c4c8[0]] = 1;
}
}

extern "C" u8 data_02163fa8[];
extern "C" u8 data_02165fa8[];
struct LoadRec { u32 id; u32 dst; u32 mode; };
#define ZELMAP(i) ((u32 (*)(void*, u32))_ZN11GameContext10zelmapWordEj)(((void* (*)(void))GetGlobalContext)(), (i))

// rom: 0x2021ec4 func_02021ec4
extern "C" void func_02021ec4(LoadRec* r, int keep)
{
    if (keep == 0) {
        func_02029a50(data_02163fa8, 0x2000);
        func_02029a50(data_02165fa8, 0x1000);
    }
    do {
        while ((*(vu16*)0x4000004 & 1) == 0)
            ;
        if (r->dst != 0) {
            u32 src = ZELMAP(r->id & ~0x80000000);
            if (ZELMAP(r->mode) & 0x80000000) {
                if ((s32)r >= 0x6800000 && (s32)r > 0x68a4000)
                    MI_UncompressLZ16(src, r->dst);
                else
                    func_02016448(src, r->dst);
            } else {
                func_02015ac8(src, r->dst, ZELMAP(r->mode));
            }
        } else {
            func_02029b38((u16)r->id);
        }
        r++;
    } while (r[-1].id & 0x80000000);
}
#undef ZELMAP

extern "C" u8 data_021348e4;
extern "C" u8 g_021348f0;
extern "C" u32 data_02134bb0[];

// rom: 0x2021fb0 func_02021fb0
extern "C" void func_02021fb0(void)
{
    u32* r = data_02134bb0;
    u16 i;
    for (i = 0; i < data_021348e4; i++, r += 2) {
        switch (r[0] >> 24) {
        case 1: Scan_GlyphLane(r); break;
        case 2: Scan_ShiftJisLane(r); break;
        }
    }
    data_021348e4 = 0;
    g_021348f0 = 0;
}

// rom: 0x0202203c func_0202203c
int func_0202203c(u8* param_1)
{
    u8* entry;
    u8 i;

    if (param_1[2] != 1)
        return 1;

    entry = (u8*)g_pool34e70;
    i = 0;
    for (i = 0; i < g_021348f0; i++) {
        if (*(u16*)(param_1 + 6) == *(u16*)(entry + 6) &&
            param_1[0] != entry[0] && param_1[3] == entry[3])
            return 0;
        entry += 0x18;
    }
    return 1;
}

// rom: 0x020220c0 func_020220c0
extern "C" int func_020220c0(u8* a)
{
    u8 i;
    for (i = 0; i < 4; i++) {
        u8* p = ((u8**)(a + 8))[i];
        if (p != 0 && p[8] == 1 && SDK_020860dc(p) == 0)
            return 0;
    }
    return 1;
}
