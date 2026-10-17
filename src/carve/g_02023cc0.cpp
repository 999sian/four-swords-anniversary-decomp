
#include "../region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" void func_0202a568(void* p);
extern "C" void SDK_020841b0(u8* e);

extern "C" void* func_0202a39c(int n);
extern "C" void lbl_0208ab14(u8* e, u8* p);

extern "C" void func_02065588(...);

extern "C" void GetGlobalContext(...);

extern "C" void Func_0204bcc8(...);
extern "C" void func_02029a50(void* p, u32 n);
extern "C" void List_Insert(void* item);
typedef struct { u8 b[8]; u32 w8; u8 bc; u8 rest[0x90 - 0xd]; } Slot90;
extern "C" Slot90 data_0212e590[];
extern "C" u8 data_0212c7c8[];
extern "C" int func_02025d9c(u8* e, s16 v);
extern "C" int _Z11Game_IsBusyv(void);

extern "C" u16 Chain_Glyph(u32 p);
typedef struct { u8 b[0x1e]; u8 b1e; u8 b1f[0x28 - 0x1f]; void* p28; void* p2c; u8 b30[0x3e - 0x30]; u8 f3e_0 : 2; u8 f3e_2 : 2; u8 f3e_4 : 4; u8 c[0x94 - 0x3f]; } Player94;
extern "C" Player94 g_0212ceb0[];
extern "C" void L_02085f98(u8* e, int v);
extern "C" u8 data_021349c0[];
extern "C" u32 const data_020ce17c[];
typedef struct { u32 b0 : 2; u32 b2 : 1; u32 b3 : 3; u32 b6 : 2; u32 b8 : 2; u32 b10 : 4; u32 b14 : 2; u32 b16 : 4; u32 b20 : 4; u32 b24 : 6; u32 b30 : 2; } Bits1c;
#define BITS1C(e) ((Bits1c*)((e) + 0x1c))
extern "C" s16 g_win[3];
extern "C" int MapTileAt2(int x, int y);
extern "C" void Obj_SetTile(u8* e, int t);
extern "C" void Obj_Commit(u8* e);
extern "C" void Ent_PlaySfx(int id);
extern "C" void lbl_0208a224(u8* e, int a, int b, int c);
extern "C" s8 const data_020ce52c[];
extern "C" s8 const data_020ce51c[];
extern "C" int SDK_02083ccc(u8* e, s16 dx, s16 dy);
extern "C" int L_02083e54(int tile);
extern "C" void A6_TileStore16(int tile, int x, int y);
extern "C" void f2085ccc(u8* e);
extern "C" void Func_020857c8(u8* e);
extern "C" u8 data_0212c4b8[];
extern "C" void (*data_020ce524[])(u8*);
extern "C" void (*const data_020f24d4[])(u8*);
extern "C" void func_0204c178(...);
extern "C" void Ent_Free(...);
extern "C" void Win_Apply(...);
extern "C" u8* F_02076858(int kind, int sub, int arg);
extern "C" void lbl_0208ae78(u8* o);
extern "C" u8* WmManager_instance(void);
extern "C" void func_02024234(u8* e);
extern "C" void func_02024344(u8* e);
extern "C" void func_02024400(u8* e);
extern "C" void func_020245d0(u8* e);
extern "C" void func_020246b4(u8* e, u8* p);
extern "C" int func_020248f0(u8* a, u8* b);
extern "C" void func_020249b0(u8* a, u8* b);
extern "C" void func_020249fc(u8* a, u8* b);
extern "C" void func_02024a44(u8* a, u8* b);
#pragma cplusplus off

// rom: 0x2023cc0 func_02023cc0
void func_02023cc0(u16* p)
{
    u32* d = (u32*)(data_021349c0 + 0xa8);
    while (*p != 0xffff) {
        u32 v = data_020ce17c[*p];
        d[0] = v;
        ((u16*)d)[3] = Chain_Glyph(v + 4);
        p++;
        d += 2;
    }
}

// rom: 0x2023d14 func_02023d14
void func_02023d14(int x, int y)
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
extern void Func_02085cf8(u8* e);
extern void SDK_02085d34(u8* e);
extern void (*const data_020ce50c[])(u8*);
extern u8 data_020ce4fc[];
void func_02023d78(u8* e)
{
    if (data_0212c4b8[0] == 0 || e[0x14] == 0) {
        if (*(u16*)(e + 0x64) != 0) {
            ((void (*)(u8*))func_02024234)(e);
        } else {
            data_020ce50c[e[0x14]](e);
            Obj_Commit(e);
            if (e[0x14] != 3) {
                if (e[0x17] != 0) {
                    if (--e[0x17] == 0) {
                        e[0x18] = 0x50;
                        *(u32*)(e + 0x60) = 0;
                        BITS1C(e)->b8 = 2;
                        Func_02085cf8(e);
                        g_win[0] = 0x100;
                        g_win[1] = 0x100;
                        g_win[2] = 0;
                        Win_Apply(g_win, e);
                    }
                } else if (e[0x18] != 0) {
                    if (--e[0x18] == 0) {
                        u8* o;
                        if (e[0x14] == 2 && e[0x15] == 1)
                            g_0212ceb0[e[0xb]].b[5] = 0;
                        SDK_02085d34(e);
                        e[0x14] = 3;
                        *(u8**)(e + 0x48) = data_020ce4fc;
                        e[0x2e] = 0;
                        e[0x17] = 0xf;
                        BITS1C(e)->b0 = 0;
                        o = (u8*)((void* (*)(void))Func_0204bcc8)();
                        if (o) {
                            o[9] = 0x20;
                            o[8] = 6;
                            o[0xa] = e[0xa];
                            *(u32*)(o + 0x30) = *(u32*)(e + 0x30);
                            *(u32*)(o + 0x34) = *(u32*)(e + 0x34);
                            *(u32*)(o + 0x38) = *(u32*)(e + 0x38);
                            *(u16*)(o + 0x50) = *(u16*)(e + 0x50);
                            BITS1C(o)->b30 = BITS1C(e)->b30;
                            ((void (*)(int, u8*))func_0204c178)(6, o);
                        }
                        ((void (*)(u8*, int))func_02065588)(e, 3);
                        func_02024400(e);
                    } else {
                        func_02024344(e);
                    }
                }
            }
        }
    }
    Func_020857c8(e);
}

// rom: 0x2023f58 func_02023f58
extern u8 data_020ce504[];
void func_02023f58(u8* e)
{
    u8* o;
    BITS1C(e)->b0 = 1;
    e[0x14]++;
    e[0x2e] = 4;
    if (e[0xa] == 0xff) {
        e[0x17] = 0xf;
    } else if (e[0xa] == 0xfe) {
        e[0x17] = 0xf;
        e[0xa] = 0xff;
    } else {
        e[0x17] = 0xf0;
    }
    e[0x40] = 0x16;
    e[0x44] = 8;
    e[0x46] = 0xc;
    e[0x3c] = 8;
    *(u8**)(e + 0x48) = data_020ce504;
    e[0x3f] = 0xb;
    e[0x20] = 0xce;
    BITS1C(e)->b6 = 3;
    BITS1C(e)->b20 = 1;
    BITS1C(e)->b16 = BITS1C(e)->b20;
    e[0x1b] = 9;
    e[0x1a] = 0;
    Obj_SetTile(e, 5);
    o = (u8*)((void* (*)(void))Func_0204bcc8)();
    if (o) {
        *(u8**)(o + 0x54) = e;
        o[9] = 4;
        o[8] = 8;
        *(u16*)(o + 0x64) = 1;
        o[0xa] = 0xff;
        ((void (*)(int, u8*))func_0204c178)(2, o);
    }
}

// rom: 0x202406c func_0202406c
void func_0202406c(u8* e)
{
    if (*(u32*)(e + 0x68) != 0) {
        e[0x17] = 0;
        e[0x18] = 1;
    }
    f2085ccc(e);
}

// rom: 0x2024090 func_02024090
void func_02024090(u8* e)
{
    *(u32*)(e + 0x68) = 0;
    data_020f24d4[e[0x15]](e);
}

// rom: 0x20240b4 func_020240b4
typedef struct { u8* ent; u8 pad[0x90]; } EntSlot94;
extern EntSlot94 g_entslot[];
void func_020240b4(u8* e)
{
    u8* fx = g_entslot[e[0xb]].ent;
    e[0x15]++;
    if (e[0x17] == 0 && e[0x18] == 0) {
        u8* o;
        e[0x17] = 0xf0;
        e[0x40] = 0x16;
        e[0x44] = 0xa;
        e[0x46] = 0xc;
        e[0x3c] = 8;
        *(u8**)(e + 0x48) = data_020ce504;
        e[0x3f] = 0xb;
        e[0x20] = 0xce;
        BITS1C(e)->b0 = 1;
        BITS1C(e)->b6 = 3;
        BITS1C(e)->b20 = 1;
        BITS1C(e)->b16 = BITS1C(e)->b20;
        e[0x1b] = 9;
        e[0x1a] = 0;
        Obj_SetTile(e, 5);
        o = (u8*)((void* (*)(void))Func_0204bcc8)();
        if (o) {
            *(u8**)(o + 0x54) = e;
            o[9] = 4;
            o[8] = 8;
            *(u16*)(o + 0x64) = 1;
            o[0xa] = 0xff;
            ((void (*)(int, u8*))func_0204c178)(2, o);
        }
    }
    lbl_0208ab14(e, fx);
}

// rom: 0x20241c8 func_020241c8
void func_020241c8(void* self)
{ *(unsigned char*)((char*)self + 46) = 0; }

// rom: 0x20241d4 func_020241d4
void func_020241d4(void* self)
{ *(unsigned char*)((char*)self + 46) = 4; }

// rom: 0x20241e0 func_020241e0
void func_020241e0(u8* e)
{
    e[0x14]--;
    e[0x15] = 0;
    if (e[0x17] > 0x3c)
        e[0x17] = 0x3c;
}

// rom: 0x2024208 func_02024208
void func_02024208(void* self)
{
    Ent_Free(self);
}

// rom: 0x2024214 func_02024214
void func_02024214(u8* e)
{
    if (e[0x17]-- != 0)
        return;
    Ent_Free(e);
}

// rom: 0x2024234 func_02024234
void func_02024234(u8* e)
{
    u8* p = *(u8**)(e + 0x54);

    if (e[0x14] == 0) {
        e[0x14]++;
        // Written twice: mwcc drops this dead store but keeps its constant, which is why the
        // ROM materialises 9 (lr) before 0xce (ip) while storing +0x1B last.
        e[0x1b] = 9;
        e[0x20] = 0xce;
        BITS1C(e)->b0 = 1;
        BITS1C(e)->b6 = 3;
        BITS1C(e)->b20 = 0;
        BITS1C(e)->b16 = BITS1C(e)->b20;
        e[0x1b] = 9;
        Obj_SetTile(e, 6);
    }

    Obj_Commit(e);
    *(u32*)(e + 0x30) = *(u32*)(p + 0x30);
    *(u32*)(e + 0x34) = *(u32*)(p + 0x34) + 1;
    *(u32*)(e + 0x38) = *(u32*)(p + 0x38);
    BITS1C(e)->b14 = BITS1C(p)->b14;
    BITS1C(e)->b30 = BITS1C(p)->b30;
    if (e[0x17]-- == 0) {
        e[0x17] = 0x1e;
        Ent_PlaySfx(0x53);
    }
    if (p[0x14] == 3 || p[8] != 8 || p[9] != 4)
        Ent_Free(e);
}

// rom: 0x2024344 func_02024344
void func_02024344(u8* e)
{
    u32 m;
    if (e[0x18] > 0x28) {
        m = 8;
    } else {
        u32 t;
        s16 s;
        m = 4;
        if (*(u32*)(e + 0x60) & 0x8000)
            *(u32*)(e + 0x60) -= 0x10;
        else
            *(u32*)(e + 0x60) += 0x10;
        t = *(u32*)(e + 0x60) & 0xf0;
        if (t == 0 || t > 0x80)
            *(u32*)(e + 0x60) ^= 0x8000;
        s = 0x130 - (*(u32*)(e + 0x60) & 0xf0);
        g_win[0] = s;
        g_win[1] = s;
        g_win[2] = 0;
        Win_Apply(g_win, e);
    }
    if (!(e[0x18] & m)) {
        BITS1C(e)->b16 = 0;
        return;
    }
    BITS1C(e)->b16 = BITS1C(e)->b20;
}

// rom: 0x2024400 func_02024400
void func_02024400(u8* e)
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
                u8* o = F_02076858(0x49, 0, 0);
                if (o != 0) {
                    *(s16*)(o + 0x32) = *(s16*)(e + 0x32) + x;
                    *(s16*)(o + 0x36) = *(s16*)(e + 0x36) + y;
                }
            }
            x -= 0x10;
        } while (--nx);
        y -= 0x10;
    } while (--ny);
}

// rom: 0x2024498 func_02024498
void func_02024498(u8* e)
{
    if (data_0212c4b8[0] == 0)
        data_020ce524[e[0x14]](e);
    Func_020857c8(e);
}

// rom: 0x20244d4 func_020244d4
void func_020244d4(u8* e)
{
    u8* p = (u8*)g_0212ceb0[e[0xa]].p28;
    if (g_0212ceb0[e[0xa]].b1e != 0) {
        g_0212ceb0[e[0xa]].p2c = e;
        e[0x14]++;
        e[0x1b] = 0x60;
        BITS1C(e)->b16 = 3;
        e[0x20] = p[0x20];
        BITS1C(e)->b6 = BITS1C(p)->b6;
        e[0x44] = g_0212ceb0[e[0xa]].f3e_0 * 2 + 3;
        e[0x46] = 6;
        *(u16*)(e + 0x5c) = 0x600;
        e[0x40] = 0x10;
        e[0x3f] = 3;
        *(void**)(e + 0x48) = func_0202a39c(8);
        lbl_0208ab14(e, p);
        List_Insert(e);
        func_020245d0(e);
    } else {
        Ent_Free(e);
    }
}

// rom: 0x20245d0 func_020245d0
void func_020245d0(u8* e)
{
    void* p = g_0212ceb0[e[0xa]].p28;
    u8 f;
    e[0x3d] = 0;
    if (g_0212ceb0[e[0xa]].p2c != e) {
        func_0202a568(*(void**)(e + 0x48));
        SDK_020841b0(e);
        Ent_Free(e);
        return;
    }
    f = g_0212ceb0[e[0xa]].b1e;
    if (f == 0) {
        func_0202a568(*(void**)(e + 0x48));
        SDK_020841b0(e);
        g_0212ceb0[e[0xa]].p2c = 0;
        Ent_Free(e);
        return;
    }
    if ((f & 0x40) && !(f & 0x80)) {
        BITS1C(e)->b0 = 1;
        e[0x3c] = 0xad;
        func_020246b4(e, (u8*)p);
        return;
    }
    BITS1C(e)->b0 = e[0x3c] = 0;
}

// rom: 0x20246b4 func_020246b4
void func_020246b4(u8* e, u8* p)
{
    u8 c;
    e[0x2a] = p[0x2a] & 0xe;
    if (e[0x2a] & 2)
        BITS1C(e)->b2 = BITS1C(p)->b2 ^ 1;
    else
        BITS1C(e)->b2 = BITS1C(p)->b2;
    c = p[0x23];
    if (c >= 0x9c && c < 0xa0)
        e[0x21] = p[0x21] - 8;
    else
        e[0x21] = 0xff;
    (*(u8**)(e + 0x48))[0] = data_020ce52c[(e[0x2a] >> 1) * 4];
    (*(u8**)(e + 0x48))[1] = data_020ce52c[(e[0x2a] >> 1) * 4 + 1];
    (*(u8**)(e + 0x48))[6] = data_020ce52c[(e[0x2a] >> 1) * 4 + 2];
    (*(u8**)(e + 0x48))[7] = data_020ce52c[(e[0x2a] >> 1) * 4 + 3];
    lbl_0208a224(e, 0, data_020ce51c[e[0x2a] & 0xe], data_020ce51c[(e[0x2a] & 0xe) + 1]);
}

// rom: 0x20247b4 func_020247b4
void func_020247b4(void)
{ }

// rom: 0x20247b8 func_020247b8
// Clear the sixteen 0x90-byte slots' +0x0C flag, then rotate the first N slots' +0x08 word
// left by one for 2..4 players.  The volatile spellings keep the flag stores ahead of the
// player-count read, as in the ROM.
void func_020247b8(void)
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
void func_02024880(void)
{
    func_02029a50(data_0212e590, 0x900);
    *(Slot90**)&data_0212e590[0].b[0] = data_0212e590;
    *(Slot90**)&data_0212e590[0].b[4] = data_0212e590;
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
int func_020248f0(u8* e, u8* o)
{
    int r;
    if (e[8] == 1) {
        int n = o[0x44] - g_0212ceb0[e[0xa]].f3e_2;
        if (n <= 1)
            n = 1;
        r = func_02025d9c(e, -(s8)n);
        L_02085f98(e, 0xc3);
    } else {
        r = (s16)(e[0x45] - o[0x44]);
        if (e[8] == 3) {
            if (e[0x6a])
                L_02085f98(e, 0x2d);
            else
                L_02085f98(e, 4);
        }
    }
    if (r <= 0) {
        e[0x3c] &= 0x7f;
        return 0;
    }
    return r & 0xff;
}

// rom: 0x20249b0 func_020249b0
void func_020249b0(u8* a, u8* b)
{
    if (a[8] == 8 && a[9] == 9) {
        a[0x3d] = (s8)a[0x3d] >> 1;
        a[0x42] = (s8)a[0x42] >> 1;
    } else {
        b[0x3d] = (s8)b[0x3d] >> 1;
        b[0x42] = (s8)b[0x42] >> 1;
    }
}

// rom: 0x20249fc func_020249fc
void func_020249fc(u8* a, u8* b)
{
    if ((a[8] == 8 || a[8] == 1) && (b[8] == 8 || b[8] == 1)) {
        b[0x3d] = ((s8)b[0x3d] >> 1) + ((s8)b[0x3d] >> 2);
        b[0x42] = ((s8)b[0x42] >> 1) + ((s8)b[0x42] >> 2);
    }
}

// rom: 0x2024a44 func_02024a44
void func_02024a44(u8* a, u8* b)
{
    if ((a[8] == 8 || a[8] == 1) && (b[8] == 8 || b[8] == 1)) {
        a[0x3d] = ((s8)a[0x3d] >> 1) + ((s8)a[0x3d] >> 2);
        a[0x42] = ((s8)a[0x42] >> 1) + ((s8)a[0x42] >> 2);
        b[0x3d] = ((s8)b[0x3d] >> 1) + ((s8)b[0x3d] >> 2);
        b[0x42] = ((s8)b[0x42] >> 1) + ((s8)b[0x42] >> 2);
    }
}

// rom: 0x2024ab0 _Z12Ent_SpawnMidP3EntS0_
void _Z12Ent_SpawnMidP3EntS0_(u8* a, u8* b)
{
    u8* o = F_02076858(0xf, 0x10, 0);
    if (o == 0)
        return;
    *(s16*)(o + 0x32) = (*(s16*)(a + 0x32) + *(s16*)(b + 0x32)) >> 1;
    *(s16*)(o + 0x36) = (*(s16*)(a + 0x36) + *(s16*)(b + 0x36)) >> 1;
    *(s16*)(o + 0x3a) = (*(s16*)(a + 0x3a) + *(s16*)(b + 0x3a)) >> 1;
    *(u16*)(o + 0x50) = *(u16*)(a + 0x50);
    lbl_0208ae78(o);
}

// rom: 0x2024b20 func_02024b20
int func_02024b20(void)
{ return 0; }

// rom: 0x2024b28 func_02024b28
int func_02024b28(u8* a, u8* b)
{
    func_020249b0(a, b);
    return 1;
}

// rom: 0x2024b38 func_02024b38
int func_02024b38(u8* a, u8* b)
{
    a[0x45] = func_020248f0(a, b);
    a[0x42] = b[0x46];
    if (b[0x46] & 0x80)
        a[0x3d] = -0x10 - (s8)b[0x46];
    else
        a[0x3d] = (s8)b[0x46] + 0x10;
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x2024b8c func_02024b8c
int func_02024b8c(u8* b, u8* a)
{
    a[0x45] = func_020248f0(a, b);
    a[0x42] = b[0x46];
    if (a[0x46] & 0x80)
        a[0x3d] = -0x10 - (s8)a[0x46];
    else
        a[0x3d] = (s8)a[0x46] + 0x10;
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x2024be8 func_02024be8
int func_02024be8(u8* a, u8* b)
{
    int d;
    a[0x45] = func_020248f0(a, b);
    a[0x42] = b[0x46];
    if (b[0x46] & 0x80)
        d = -0x10 - (s8)b[0x46];
    else
        d = (s8)b[0x46] + 0x10;
    a[0x3d] = d;
    b[0x45] = func_020248f0(b, a);
    b[0x42] = a[0x46];
    if (b[0x46] & 0x80)
        b[0x3d] = -0x10 - (s8)b[0x46];
    else
        b[0x3d] = (s8)b[0x46] + 0x10;
    return 1;
}

// rom: 0x2024c64 func_02024c64
int func_02024c64(u8* a, u8* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()[1] != 0 && a[8] == 1 && b[8] == 8 && b[0xa] < 2)
        return 0;
    a[0x42] = b[0x46];
    if (b[0x46] & 0x80)
        d = (s8)b[0x46] + (s8)b[0x46] / 4;
    else
        d = -((s8)b[0x46] + (s8)b[0x46] / 4);
    a[0x3d] = d;
    func_020249fc(b, a);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    func_020249b0(a, b);
    return 1;
}

// rom: 0x2024d18 func_02024d18
int func_02024d18(u8* a, u8* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()[1] != 0 && b[8] == 1 && a[8] == 8 && b[0xa] < 2)
        return 0;
    b[0x42] = a[0x46];
    if (a[0x46] & 0x80)
        d = (s8)a[0x46] + (s8)a[0x46] / 4;
    else
        d = -((s8)a[0x46] + (s8)a[0x46] / 4);
    b[0x3d] = d;
    func_020249fc(a, b);
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x2024dc0 func_02024dc0
int func_02024dc0(u8* a, u8* b)
{
    int d;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()[1] != 0 && a[8] == 8 && b[8] == 8 && b[9] == a[9] && (u8)(b[9] + 0xff) <= 2)
        return 0;
    a[0x42] = b[0x46];
    if (b[0x46] & 0x80)
        d = (s8)b[0x46] + (s8)b[0x46] / 4;
    else
        d = -((s8)b[0x46] + (s8)b[0x46] / 4);
    a[0x3d] = d;
    b[0x42] = a[0x46];
    if (a[0x46] & 0x80)
        d = (s8)a[0x46] + (s8)a[0x46] / 4;
    else
        d = -((s8)a[0x46] + (s8)a[0x46] / 4);
    b[0x3d] = d;
    func_02024a44(a, b);
    return 1;
}
