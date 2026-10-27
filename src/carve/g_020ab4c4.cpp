struct CharacterAssetData { unsigned char prefix[0x10]; unsigned int size; void* payload; };
struct ScreenAssetData { unsigned char prefix[8]; unsigned int size; unsigned char payload[1]; };
struct NodeAssetStorage {
 void* paletteFile;
 void* paletteData;
 void* characterFile;
 CharacterAssetData* characterData;
 void* screenFile;
 ScreenAssetData* screenData;
};
extern "C" unsigned char* g_subtaskVariant;
extern "C" unsigned char* g_subtaskPack;
extern "C" void* g_02180d9c;   // 0x02180D9C screen buffer
struct ScrBox {
    unsigned int f0;
    unsigned int f4;
    unsigned int dirty;
    signed char x;
    signed char y;
    signed char w;
    signed char h;
    volatile unsigned int chrDirty;
    unsigned char pad14[0x34];
    unsigned short* buf;
    void* chr;
    unsigned char pad50[8];
    unsigned short f58;
    unsigned char f5a;
    unsigned char f5b;
    unsigned char f5c;
    unsigned char f5d;
    unsigned char f5e;
    unsigned char f5f;
    unsigned char f60;
    unsigned char f61;
    unsigned char f62;
    unsigned char f63;
    unsigned char pad64[4];
    unsigned int f68;
    unsigned int f6c;
    unsigned char pad70[0xc];
    void* f7c;
};
extern "C" ScrBox data_0217e604;
extern "C" volatile unsigned int data_02117e60;
#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "g_020ab4c4_init.h"

extern "C" void Vram_LayerFree(...);

extern "C" void wifi_PowerOffReset(...);

extern "C" void _Z15Scene7_AddEntryP9SceneWorki(...);

extern "C" void func_020ace40(...);

extern "C" void func_020280f0(...);

extern "C" void func_02091cd8(...);

extern "C" void func_020133dc(...);

extern "C" void GetWirelessSession(...);
extern "C" void func_02013144(...);

extern "C" void Game_MgrCheck(...);
extern "C" void func_02015c28(...);

extern "C" void wifi_Enable(...);
extern "C" void GetGlobalContext(...);
extern "C" void NNS_G2dGetUnpackedBGCharacterData(...);

extern "C" void OS_WaitVBlankIntr(...);
extern "C" void func_0204c4bc(...);
extern "C" void _Z15Vram_LoadObjChrPKvjj(...);

extern "C" void func_02015ae4(...);
extern "C" void Cls_0211b0cc__vptr_user1(...);
extern "C" void func_0204c3a4(...);
extern "C" void _Z13Vram_LoadPalBPKvjj(...);
extern "C" int NNS_G2dGetUnpackedCharacterData(void*, CharacterAssetData**);
extern "C" void* _Z15Main_AllocAlignji(unsigned int, int);
extern "C" void func_02015d0c(...);

extern "C" void DC_FlushRange(const void*, unsigned int);
extern "C" void Node_Reset(...);
extern "C" void Node_Attach(...);
extern "C" void wifi_MeasureChannel(...);
extern "C" unsigned int Var_Offset(int);
extern "C" unsigned int Var_Size(int);
extern "C" void MIi_CpuCopyFast(const void*, void*, unsigned int);
extern "C" void NNS_G2dGetUnpackedPaletteData(...);
extern "C" void NNS_G2dGetUnpackedCellBank(...);
extern "C" int NNSi_G2dMakeCellToOams(...);

extern "C" void Vram_LoadScr(...);
extern "C" void Node_ClearChild(...);
extern "C" void func_02053258(...);
extern "C" void Vram_Blit(void* dst, int x, int y, unsigned int tex, int mode);
extern "C" void a5_sound(...);
extern "C" void _ZN12Cls_02124b804vf07EP7Vf07Outi(...);
extern "C" unsigned int Pack_Offset(int);
extern "C" unsigned int Pack_Size(int);
extern "C" void Vram_LoadChr(int, const void*, unsigned int, unsigned int);
extern "C" void _Z9Main_FreePv(void*);
extern "C" int NNS_G2dGetUnpackedScreenData(void*, ScreenAssetData**);
extern "C" void _Z15Vram_LoadObjPalPKvjj(...);
extern "C" void parse_NANR(...);
extern "C" void NNS_G2dEntryOamManagerOam(...);

extern "C" void func_020ab4c4(void);
extern "C" void Cls_02124af0_vf02(void);
extern "C" void Cls_02124b14_vf00(void);
extern "C" void Cls_02124b14_vf04(void);
extern "C" void func_020ab6d0(void* self);
extern "C" void func_020ab81c(void* self);
extern "C" void func_020ab968(void* self);
extern "C" void func_020aba60(void* self);
extern "C" void Cls_02124b14_vf01(struct NodeV3* self);
extern "C" int func_020abf5c(void* self);
extern "C" void Cls_02124b14_vf02(void);
extern "C" void Cls_02124b38_vf04(void);
extern "C" void Cls_02124b38_vf03(void);
extern "C" void Cls_02124b38_vf02(void);
extern "C" void Cls_02124b38_vf01(void);
extern "C" void Cls_02124ba8_vf00(void);
extern "C" void Node_Scroll(int id, int arg, void* chr, void* scr);
extern "C" void func_020ac308(void);
extern "C" unsigned char* func_020ac3d0(int id, int variant);
extern "C" unsigned int func_020ac40c(int id, int variant);
extern "C" void func_020ac428(NodeAssetStorage* self, int layer, int chrId, int palId, int scrId, unsigned int flags);
extern "C" void func_020ac594(NodeAssetStorage*, int, int, unsigned int, unsigned int);
extern "C" void func_020ac64c(NodeAssetStorage*, int, int);
extern "C" void func_020ac6b0(NodeAssetStorage* self, int chrId, unsigned int chrSize, int palId, unsigned int palSize);
struct W14Cell { unsigned char pad[0x18]; void* cellFile; void* cellData; void* animFile; void* animData; };
extern "C" void func_020ac7dc(W14Cell* self, int cellId, int animId);
extern "C" void Node_Sync2(signed char* value, int low, int high);
struct OamAttr {
    unsigned int y : 8;
    unsigned int rsMode : 2;
    unsigned int objMode : 2;
    unsigned int mosaic : 1;
    unsigned int colorMode : 1;
    unsigned int shape : 2;
    unsigned int x : 9;
    unsigned int rsParam : 5;
    unsigned int size : 2;
    unsigned short attr2;
    unsigned short attr3;
};
struct CellAnimData { unsigned char pad[0x30]; void* cell; };
struct CellObj {
    unsigned char f0;
    unsigned char prio;
    unsigned char f2;
    unsigned char visible;
    unsigned char blink;
    unsigned char blinkTimer;
    unsigned char pad6[0x2a];
    int posX;
    int posY;
    unsigned char pad38[0x1c];
    CellAnimData* anim;
};
extern "C" int func_020ac8b4(OamAttr* oams, int max, CellObj* obj);
// The ROM keeps the buffer address and the zero in callee-saved registers: no propagation.
#pragma opt_propagation on
// rom: 0x020ab4c4 func_020ab4c4
extern "C" void func_020ab4c4(void)
{
    void** buf = &g_02180d9c;
    int zero = 0;
    ((void (*)(int, void*, unsigned int))func_02015ae4)(zero, *buf, 0x800);
    DC_FlushRange(*buf, 0x800);
    ((void (*)(int, void*, int, unsigned int))Vram_LoadScr)(1, *buf, zero, 0x800);
    ((void (*)(int, void*, int, unsigned int))Vram_LoadScr)(2, *buf, zero, 0x800);
}
#pragma opt_propagation reset



// rom: 0x020ab520 Cls_02124af0_vf02
extern "C" void Cls_02124af0_vf02(void)
{ }

struct NodeV3 {
    void* vtbl;          // +0x00
    int kind;            // +0x04
    unsigned char pad08[0x28];
    void* sub;           // +0x30
    void* child;         // +0x34
    int depth;           // +0x38
    int stack[8];        // +0x3C
    short f5c;
    signed char f5e;
    unsigned char f5f;
    unsigned char f60;
    int empty() { return depth == 0; }
    int pop() { return stack[--depth]; }
    void push(int v) { stack[depth++] = v; }
};
// rom: 0x020ab524 Cls_02124b14_vf00
#pragma push
#pragma opt_propagation off
extern "C" void NodeInit::Cls_02124b14_vf00(NodeV3* self)
{
    unsigned long setup;
    void* primary;
    void* secondary;
    void* shared;
    unsigned int flags = g_0217e2d4[7];
    if (!(flags & 1)) {
        setup = (unsigned long)REGW(0x0217e4fc, 0x0217e4dc, 0x0217e5bc);
        primary = REGW(data_02126414, data_021263f4, data_021264d4);
        secondary = REGW(data_0212643c, data_0212641c, data_021264fc);
        ((NodeV3Setup*)setup)->primaryVptr = primary;
        shared = REGW(data_02124b40, data_02124b20, data_02124c00);
        ((NodeV3Setup*)setup)->secondaryVptr = secondary;
        ((NodeV3Setup*)setup)->sharedVptr = shared;
        g_0217e2d4[7] = flags | 1;
    }
    flags = g_0217e2d4[0];
    if (!(flags & 1)) {
        g_0217e2d4[8] = (unsigned int)REGW(data_02124b40, data_02124b20, data_02124c00);
        g_0217e2d4[0] = flags | 1;
    }
    Node_Reset(self);
    self->sub = (void*)(g_0217e2d4 + 8);
    self->child = (void*)REGW(0x0217e4fc, 0x0217e4dc, 0x0217e5bc);
    ((void (*)(void*))(*(void**)*(void**)self->sub))(self->sub);
    ((void (*)(void*))(*(void**)*(void**)self->child))(self->child);
    void* sub = self->sub;
    self->kind = 3;
    Node_ClearChild(self, sub);
    self->f5e = 0;
    self->f60 = 0;
    self->f5c = 0;
    self->f5f = 0;
    self->depth = 0;
}
#pragma pop
extern "C" unsigned char data_0217d30c;
extern "C" signed char data_0217d30e;
extern "C" unsigned char g_subTail[];
// g_scene's 0x58-byte layer records start at +0xC24 (the ROM stores through the g_scene base
// and passes &lay[n] as one pool constant).
struct ScnLayer { unsigned char pad0[0x28]; int f28; int f2c; int f30; int f34; unsigned char pad1[0x20]; };
struct ScnScene { unsigned char pad0[0x56c]; int f56c; int f570; int f574; int f578; unsigned char pad57c[0xc24 - 0x57c]; ScnLayer lay[31]; };
extern "C" ScnScene g_scene;
extern "C" const int data_020de89c[];   // two {x, y} layer positions
extern "C" const int data_020de84c[];   // {x, y}
extern "C" const int data_020de840[];
extern "C" const unsigned int data_020de838[];
// rom: 0x020ab5f8 Cls_02124b14_vf03
extern "C" void Cls_02124b14_vf03(NodeV3* self)
{
    int r = 0;
    unsigned char* flag = &data_0217d30c;
    if (*flag) {
        if ((signed char)g_subTail[0xd1] == 4) {
            ((void (*)(void*, void*))Node_Attach)(&g_scene, self->child);
            return;
        }
        signed char* sel = &data_0217d30e;
        if (*sel == -1) {
            self->f60 = 1;
            *sel = r;
        }
        *flag = 0;
        r = 1;
    }
    if (!self->empty()) r = self->pop();
    self->f5c = 0;
    if (self->f60) self->f5f = 7;
    else if (r) self->f5f = 1;
    else self->f5f = 0;
    ((void (*)(int))func_02053258)(0x83c);
}

// rom: 0x020ab6cc Cls_02124b14_vf04
extern "C" void Cls_02124b14_vf04(void)
{ }

// rom: 0x020ab6d0 func_020ab6d0
extern "C" void func_020ab6d0(void* self)
{
    g_scene.lay[3].f28 = 0;
    g_scene.lay[3].f30 = (data_020de89c[0] + 0x100) << 12;
    g_scene.lay[3].f34 = data_020de89c[1] << 12;
    g_scene.lay[4].f28 = 0;
    g_scene.lay[4].f30 = (data_020de89c[0] + 0x100) << 12;
    g_scene.lay[4].f34 = data_020de89c[1] << 12;
    g_scene.lay[5].f28 = 0;
    g_scene.lay[5].f30 = (data_020de89c[2] + 0x100) << 12;
    g_scene.lay[5].f34 = data_020de89c[3] << 12;
    g_scene.lay[6].f28 = 0;
    g_scene.lay[6].f30 = (data_020de89c[2] + 0x100) << 12;
    g_scene.lay[6].f34 = data_020de89c[3] << 12;
    g_scene.lay[0].f28 = 0;
    g_scene.lay[0].f30 = data_020de84c[0] << 12;
    g_scene.lay[0].f34 = (data_020de84c[1] + data_020de840[0]) << 12;
    Vram_Blit(&g_scene.lay[3], data_020de89c[0] << 12, data_020de89c[1] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[4], data_020de89c[0] << 12, data_020de89c[1] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[5], data_020de89c[2] << 12, data_020de89c[3] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[6], data_020de89c[2] << 12, data_020de89c[3] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[0], data_020de84c[0] << 12, data_020de84c[1] << 12, data_020de838[0], 2);
}

// rom: 0x020ab81c func_020ab81c
extern "C" void func_020ab81c(void* self)
{
    g_scene.lay[3].f28 = 0;
    g_scene.lay[3].f30 = (data_020de89c[0] - 0x100) << 12;
    g_scene.lay[3].f34 = data_020de89c[1] << 12;
    g_scene.lay[4].f28 = 0;
    g_scene.lay[4].f30 = (data_020de89c[0] - 0x100) << 12;
    g_scene.lay[4].f34 = data_020de89c[1] << 12;
    g_scene.lay[5].f28 = 0;
    g_scene.lay[5].f30 = (data_020de89c[2] - 0x100) << 12;
    g_scene.lay[5].f34 = data_020de89c[3] << 12;
    g_scene.lay[6].f28 = 0;
    g_scene.lay[6].f30 = (data_020de89c[2] - 0x100) << 12;
    g_scene.lay[6].f34 = data_020de89c[3] << 12;
    g_scene.lay[0].f28 = 0;
    g_scene.lay[0].f30 = data_020de84c[0] << 12;
    g_scene.lay[0].f34 = (data_020de84c[1] + data_020de840[0]) << 12;
    Vram_Blit(&g_scene.lay[3], data_020de89c[0] << 12, data_020de89c[1] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[4], data_020de89c[0] << 12, data_020de89c[1] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[5], data_020de89c[2] << 12, data_020de89c[3] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[6], data_020de89c[2] << 12, data_020de89c[3] << 12, data_020de838[0], 2);
    Vram_Blit(&g_scene.lay[0], data_020de84c[0] << 12, data_020de84c[1] << 12, data_020de838[0], 2);
}

// rom: 0x020ab968 func_020ab968
extern "C" void func_020ab968(void* self)
{
    unsigned int tex = data_020de838[0];
    Vram_Blit(&g_scene.lay[3], (data_020de89c[0] + 0x100) << 12, data_020de89c[1] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[4], (data_020de89c[0] + 0x100) << 12, data_020de89c[1] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[5], (data_020de89c[2] + 0x100) << 12, data_020de89c[3] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[6], (data_020de89c[2] + 0x100) << 12, data_020de89c[3] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[0], data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, tex, 1);
}

// rom: 0x020aba60 func_020aba60
extern "C" void func_020aba60(void* self)
{
    unsigned int tex = data_020de838[0];
    Vram_Blit(&g_scene.lay[3], (data_020de89c[0] - 0x100) << 12, data_020de89c[1] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[4], (data_020de89c[0] - 0x100) << 12, data_020de89c[1] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[5], (data_020de89c[2] - 0x100) << 12, data_020de89c[3] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[6], (data_020de89c[2] - 0x100) << 12, data_020de89c[3] << 12, tex, 1);
    Vram_Blit(&g_scene.lay[0], data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, tex, 1);
}

struct AbIds { unsigned char v[2][2]; };
struct AbPair { int x, y; };
struct AbVidRec { unsigned char state, f1, f2, f3; unsigned short timer, counter; unsigned char flags; unsigned char pad9[0x1b]; unsigned int f24; };
extern "C" const AbIds data_020de77c;
extern "C" const AbPair data_020de8ac[];  // 8-byte rows; data_020de8b0 is the same table one word in
extern "C" const AbPair data_020de8b0[];
extern "C" const int data_020de854[];
extern "C" unsigned int data_0212c530;
extern "C" AbVidRec data_021349c0;
extern "C" unsigned short g_keyInput;      // 0x0212C510
extern "C" unsigned char g_namebase[];
// rom: 0x020abb58 Cls_02124b14_vf01
extern "C" void Cls_02124b14_vf01(NodeV3* self)
{
    AbIds ids = data_020de77c;
    data_021349c0.flags = data_0212c530 & 0xf;
    void* s = ((void* (*)(void))GetWirelessSession)();
    int mgr = ((int (*)(void*))Game_MgrCheck)(s);
    switch (self->f5f) {
    case 0:
        data_021349c0.timer = 4;
        self->f5f = 2;
        func_020ab6d0(self);
        break;
    case 1:
        data_021349c0.timer = 4;
        self->f5f = 2;
        func_020ab81c(self);
        break;
    case 2: {
        *(volatile unsigned int*)0x04001000 = (*(volatile unsigned int*)0x04001000 & ~0x1f00) | 0x1900;
        if (((int (*)(void*))Vram_LayerFree)(&g_scene.lay[3]) != 0x1000)
            break;
        signed char old = self->f5e;
        switch (g_keyInput) {
        case 0x40:
            self->f5e = old - 1;
            break;
        case 0x80:
            self->f5e = old + 1;
            break;
        case 2:
            if (mgr != 0) {
                if (((int (*)(void*))wifi_PowerOffReset)(s)) {
                    func_020ab968(self);
                    ((void (*)(int))a5_sound)(0x44);
                    self->f5f = 3;
                }
            } else {
                func_020ab968(self);
                ((void (*)(int))a5_sound)(0x44);
                self->f5f = 3;
            }
            break;
        case 1:
            if (old == 0) {
                if (func_020abf5c(self))
                    self->f5f = 4;
            } else {
                func_020aba60(self);
                self->f5f = 6;
            }
            ((void (*)(int))a5_sound)(0x3e);
            break;
        }
        Node_Sync2(&self->f5e, 0, 1);
        if (old != self->f5e)
            ((void (*)(int))a5_sound)(0x3d);
        g_scene.f56c = 0;
        g_scene.f574 = data_020de8ac[self->f5e].x << 12;
        g_scene.f578 = data_020de8b0[self->f5e].x << 12;
        ((void (*)(ScnScene*, int))_Z15Scene7_AddEntryP9SceneWorki)(&g_scene, 3);
        break;
    }
    case 3:
        if (((int (*)(void*))Vram_LayerFree)(&g_scene.lay[3]) != 0x1000)
            break;
        if (mgr == 0) {
            ((void (*)(void*))func_020ace40)(&g_scene);
            break;
        }
        if (mgr == 3)
            break;
        ((int (*)(void*))wifi_PowerOffReset)(s);
        break;
    case 4:
        if (mgr != 8)
            break;
        ((void (*)(void))func_020280f0)();
        data_021349c0.f24 = 0;
        func_020aba60(self);
        self->f5f = 5;
        break;
    case 5:
        if (((int (*)(void*))Vram_LayerFree)(&g_scene.lay[3]) == 0x1000)
            g_namebase[0x53e] = 0x84;
        break;
    case 6:
        if (((int (*)(void*))Vram_LayerFree)(&g_scene.lay[3]) != 0x1000)
            break;
        self->push(1);
        ((void (*)(void*, void*))Node_Attach)(&g_scene, self->child);
        break;
    case 7:
        if (self->f60) {
            switch (((int (*)(void*))func_02091cd8)(s)) {
            case 2:
                Node_Scroll(0xc, 0, 0, 0);
                break;
            case 3:
                Node_Scroll(0xe, 0, 0, 0);
                break;
            default:
                Node_Scroll(0xd, 0, 0, 0);
                break;
            }
            self->f60 = 0;
            return;
        }
        if (self->f5c > 0x3c) {
            g_scene.lay[30].f28 = 0;
            g_scene.lay[30].f30 = data_020de854[0] << 12;
            g_scene.lay[30].f34 = data_020de854[1] << 12;
            ((void (*)(ScnScene*, int))_Z15Scene7_AddEntryP9SceneWorki)(&g_scene, 0x35);
            if (g_keyInput != 1)
                return;
            func_020ac308();
            self->f5f = 0;
            self->f5c = 0;
            ((void (*)(int))a5_sound)(0x3e);
            return;
        }
        self->f5c++;
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (self->f5e == i)
            ((void (*)(ScnScene*, int))_Z15Scene7_AddEntryP9SceneWorki)(&g_scene, ids.v[i][0]);
        else
            ((void (*)(ScnScene*, int))_Z15Scene7_AddEntryP9SceneWorki)(&g_scene, ids.v[i][1]);
    }
    ((void (*)(ScnScene*, int))_Z15Scene7_AddEntryP9SceneWorki)(&g_scene, 0x17);
}

extern "C" unsigned char Slot50_table[];
// rom: 0x020abf5c func_020abf5c
extern "C" int func_020abf5c(void* self)
{
    void* s = ((void* (*)(void))GetWirelessSession)();
    GetGlobalContext();
    int st = ((int (*)(void*))Game_MgrCheck)(s);
    if (st == 0) {
        ((void (*)(void*, int))wifi_Enable)(s, 0);
        while (st != 2) {
            OS_WaitVBlankIntr();
            ((void (*)(void*))Cls_0211b0cc__vptr_user1)(s);
            st = ((int (*)(void*))Game_MgrCheck)(s);
        }
    }
    if (st == 2) {
        if (((int (*)(void*, int, int, void*, int))wifi_MeasureChannel)(s, 4, 0x34, Slot50_table + g_namebase[0x53d] * 0x50 + 8, 0xe)) return 1;
        ((void (*)(int))a5_sound)(0x40);
        return 0;
    }
    return 0;
}

// rom: 0x020ac014 Cls_02124b14_vf02
extern "C" void Cls_02124b14_vf02(void)
{ }

// rom: 0x020ac018 Cls_02124b38_vf04
extern "C" void Cls_02124b38_vf04(void)
{ }

// rom: 0x020ac01c Cls_02124b38_vf03
extern "C" void Cls_02124b38_vf03(void)
{ }

// rom: 0x020ac020 Cls_02124b38_vf02
extern "C" void Cls_02124b38_vf02(void)
{ }

// rom: 0x020ac024 Cls_02124b38_vf01
extern "C" void Cls_02124b38_vf01(void)
{ }

// rom: 0x020ac028 Cls_02124ba8_vf00
extern "C" asm void Cls_02124ba8_vf00(void)
{
    ldr ip, [pc, #0x4]
    add r0, r0, ip
    b _ZN12Cls_02124b804vf07EP7Vf07Outi
    dcd 0xffffffd0
}

// Per-scroll setup: palette mode (high bits of `mode`), the cell animation id and a sound.
struct ScrEntry { unsigned short mode; unsigned short anim; unsigned short sound; };
extern "C" const ScrEntry data_020de9f8[];
// Open scroll box `id`: take (or allocate) its character and screen buffers, reset the box
// state, tint the sub-screen palette for the box's mode, start its cell animation and sound,
// then upload whatever buffers the caller supplied.  The screen upload flushes `chr`, as the
// ROM does.
// rom: 0x020ac038 Node_Scroll
extern "C" void Node_Scroll(int id, int arg, void* chr, void* scr)
{
    void* chrBuf;
    volatile unsigned short* pal = (volatile unsigned short*)0x05000400;
    unsigned short anim;
    if (chr != 0) {
        chrBuf = chr;
        data_0217e604.chrDirty = 1;
    } else {
        chrBuf = (char*)((void* (*)(void))func_020133dc)() + 0x400;
        data_0217e604.chrDirty = 0;
    }
    if (scr != 0) {
        data_0217e604.dirty = 1;
    } else {
        scr = ((void* (*)(void))func_02013144)();
        data_0217e604.dirty = 0;
    }
    ((void (*)(void*, int, unsigned int))func_02015c28)(&data_0217e604.buf, 0, 0x38);
    data_0217e604.buf = (unsigned short*)scr;
    data_0217e604.chr = chrBuf;
    data_0217e604.f58 = 0xe020;
    data_0217e604.f7c = (char*)((void* (*)(void))GetGlobalContext)() + 0x1bc;
    data_0217e604.f5a = 0xe7;
    data_0217e604.f5b = 0x11;
    data_0217e604.f5d = 1;
    data_0217e604.f5e = 2;
    data_0217e604.f5f = 0xf;
    data_0217e604.f60 = 6;
    data_0217e604.f61 = 0xa;
    data_0217e604.f62 = 0;
    data_0217e604.f63 = 0xf0;
    data_0217e604.f68 = 1;
    data_0217e604.f6c = arg;
    switch (data_020de9f8[id].mode >> 4) {
    case 0:
        pal[0xe1] = 0xcd0;
        pal[0xe2] = 0xcd6;
        pal[0xe3] = 0xcfc;
        pal[0xe4] = 0xd1f;
        pal[0xe5] = 0x2f1f;
        pal[0xe9] = 0xc91;
        pal[0xea] = 0xc98;
        pal[0xeb] = 0xc9e;
        break;
    case 1:
        pal[0xe1] = 0x4863;
        pal[0xe2] = 0x6524;
        pal[0xe3] = 0x7e44;
        pal[0xe4] = 0x7f25;
        pal[0xe5] = 0x7fb5;
        break;
    case 2:
        pal[0xe1] = 0xdc3;
        pal[0xe2] = 0xec9;
        pal[0xe3] = 0xf6c;
        pal[0xe4] = 0xfac;
        pal[0xe5] = 0x4ff8;
        break;
    }
    pal[0xee] = 0x7fff;
    pal[0xef] = 0xc63;
    anim = data_020de9f8[id].anim;
    ((void (*)(int, void*))func_0204c4bc)(anim, &data_0217e604.buf);
    ((void (*)(void*, void*, void*, void*, int, void*))func_0204c3a4)(&data_0217e604.x, &data_0217e604.y,
        &data_0217e604.w, &data_0217e604.h, anim, &data_0217e604.buf);
    ((void (*)(int))a5_sound)(data_020de9f8[id].sound);
    data_0217e604.f4 = data_02117e60;
    data_02117e60 = 0;
    if (data_0217e604.chrDirty) {
        DC_FlushRange(chr, 0x3000);
        Vram_LoadChr(0, chr, 0x400, 0x3000);
    }
    if (data_0217e604.dirty) {
        DC_FlushRange(chr, 0x600);
        ((void (*)(int, void*, int, int))Vram_LoadScr)(0, scr, 0, 0x600);
    }
}

// rom: 0x020ac308 func_020ac308
extern "C" void func_020ac308(void)
{
    unsigned short* buf = data_0217e604.buf;
    unsigned int j, i;
    for (j = 0; j < data_0217e604.h; j++)
        for (i = 0; i < data_0217e604.w; i++)
            buf[(data_0217e604.x + i) + (data_0217e604.y + j) * 32] = 0;
    if (data_0217e604.dirty) {
        DC_FlushRange(buf, 0x600);
        ((void (*)(int, void*, int, int))Vram_LoadScr)(0, buf, 0, 0x600);
        data_0217e604.dirty = 0;
    }
    data_02117e60 = data_0217e604.f4;
}

// rom: 0x020ac3d0 func_020ac3d0
extern "C" unsigned char* func_020ac3d0(int id, int variant)
{
    if (variant) return g_subtaskVariant + Var_Offset(id);
    return g_subtaskPack + Pack_Offset(id);
}

// rom: 0x020ac40c func_020ac40c
extern "C" unsigned int func_020ac40c(int id, int variant)
{
    if (variant) return Var_Size(id);
    return Pack_Size(id);
}

// Screen half of func_020ac428, written as func_020ac594's twin and inlined: that is what keeps
// the ROM's variant-before-id extraction order and its id/variant register colouring.
static inline void W16_LoadScr(NodeAssetStorage* self, int layer, int encodedId, unsigned int offset, unsigned int flags)
{
    if (encodedId == -1) return;
    int variant = (unsigned char)((unsigned int)encodedId >> 31);
    int id = encodedId & 0x7fffffff;
    unsigned int size = func_020ac40c(id, variant);
    void* buffer = _Z15Main_AllocAlignji(size, 32);
    self->screenFile = buffer;
    MIi_CpuCopyFast(func_020ac3d0(id, variant), buffer, size);
    NNS_G2dGetUnpackedScreenData(self->screenFile, &self->screenData);
    DC_FlushRange(self->screenData->payload, self->screenData->size);
    Vram_LoadChr((short)layer, self->screenData->payload, offset, self->screenData->size);
    if (flags & 4) {
        _Z9Main_FreePv(self->screenFile);
        self->screenFile = 0;
        self->screenData = 0;
    }
}
struct W14Pal { unsigned int fmt; unsigned int ext; unsigned int size; void* data; };
// rom: 0x020ac428 func_020ac428
// Load a BG's character, palette and screen resources (each id -1 = skip; bit 31 picks the
// variant pack) and free the files named by flags bits 0/1/2 once uploaded.
extern "C" void func_020ac428(NodeAssetStorage* self, int layer, int chrId, int palId, int scrId, unsigned int flags)
{
    if (chrId != -1)
        func_020ac594(self, layer, chrId, 0, flags);
    if (palId != -1) {
        unsigned char variant = (unsigned int)palId >> 31;
        unsigned int id = palId & 0x7fffffff;
        unsigned int size = func_020ac40c(id, variant);
        self->paletteFile = _Z15Main_AllocAlignji(size, 32);
        ((void (*)(const void*, void*, unsigned int))func_02015d0c)(func_020ac3d0(id, variant), self->paletteFile, size);
        ((void (*)(void*, void**))NNS_G2dGetUnpackedPaletteData)(self->paletteFile, &self->paletteData);
        DC_FlushRange(((W14Pal*)self->paletteData)->data, ((W14Pal*)self->paletteData)->size);
        ((void (*)(const void*, unsigned int, unsigned int))_Z13Vram_LoadPalBPKvjj)(((W14Pal*)self->paletteData)->data, 0, ((W14Pal*)self->paletteData)->size);
        if (flags & 2) {
            _Z9Main_FreePv(self->paletteFile);
            self->paletteFile = 0;
            self->paletteData = 0;
        }
    }
    W16_LoadScr(self, layer, scrId, 0, flags);
}

// rom: 0x020ac594 func_020ac594
extern "C" void func_020ac594(NodeAssetStorage* self, int layer, int encodedId, unsigned int offset, unsigned int flags)
{
    if (encodedId == -1) return;
    unsigned char variant = (unsigned int)encodedId >> 31;
    unsigned int id = encodedId & 0x7fffffff;
    unsigned int size = func_020ac40c(id, variant);
    void* buffer = _Z15Main_AllocAlignji(size, 32);
    self->characterFile = buffer;
    MIi_CpuCopyFast(func_020ac3d0(id, variant), buffer, size);
    NNS_G2dGetUnpackedCharacterData(self->characterFile, &self->characterData);
    DC_FlushRange(self->characterData->payload, self->characterData->size);
    Vram_LoadChr((short)layer, self->characterData->payload, offset, self->characterData->size);
    if (flags & 1) {
        _Z9Main_FreePv(self->characterFile);
        self->characterFile = 0;
        self->characterData = 0;
    }
}

// rom: 0x020ac64c func_020ac64c
extern "C" void func_020ac64c(NodeAssetStorage* self, int unused, int encodedId)
{
    if (encodedId == -1) return;
    unsigned char variant = (unsigned int)encodedId >> 31;
    unsigned int id = encodedId & 0x7fffffff;
    unsigned int size = func_020ac40c(id, variant);
    void* buffer = _Z15Main_AllocAlignji(size, 32);
    self->screenFile = buffer;
    MIi_CpuCopyFast(func_020ac3d0(id, variant), buffer, size);
    NNS_G2dGetUnpackedScreenData(self->screenFile, &self->screenData);
}

// rom: 0x020ac6b0 func_020ac6b0
// Load an OBJ character file and palette (id -1 = skip, bit 31 picks the variant pack); a size
// of -1 uploads the whole unpacked block. The palette id is an `int`: unsigned swaps its register
// with the variant's.
struct PaletteAssetData { unsigned char prefix[8]; unsigned int size; void* payload; };
extern "C" void func_020ac6b0(NodeAssetStorage* self, int chrId, unsigned int chrSize, int palId, unsigned int palSize)
{
    if (chrId != -1) {
        unsigned char variant = (unsigned int)chrId >> 31;
        unsigned int id = chrId & 0x7fffffff;
        unsigned int size = func_020ac40c(id, variant);
        void* buffer = _Z15Main_AllocAlignji(size, 32);
        self->characterFile = buffer;
        MIi_CpuCopyFast(func_020ac3d0(id, variant), buffer, size);
        NNS_G2dGetUnpackedBGCharacterData(self->characterFile, &self->characterData);
        if (chrSize == -1)
            chrSize = self->characterData->size;
        DC_FlushRange(self->characterData->payload, chrSize);
        _Z15Vram_LoadObjChrPKvjj(self->characterData->payload, 0, chrSize);
    }
    if (palId != -1) {
        unsigned char variant = (unsigned int)palId >> 31;
        int id = palId & 0x7fffffff;
        unsigned int size = func_020ac40c(id, variant);
        self->paletteFile = _Z15Main_AllocAlignji(size, 32);
        func_02015d0c(func_020ac3d0(id, variant), self->paletteFile, size);
        NNS_G2dGetUnpackedPaletteData(self->paletteFile, &self->paletteData);
        if (palSize == -1)
            palSize = ((PaletteAssetData*)self->paletteData)->size;
        DC_FlushRange(((PaletteAssetData*)self->paletteData)->payload, palSize);
        _Z15Vram_LoadObjPalPKvjj(((PaletteAssetData*)self->paletteData)->payload, 0, palSize);
    }
}

// Animation half of func_020ac7dc, inlined like W16_LoadScr above for the same extraction order.
static inline void W16_LoadAnim(W14Cell* self, int encodedId)
{
    if (encodedId == -1) return;
    int variant = (unsigned char)((unsigned int)encodedId >> 31);
    int id = encodedId & 0x7fffffff;
    unsigned int size = func_020ac40c(id, variant);
    self->animFile = _Z15Main_AllocAlignji(size, 32);
    ((void (*)(const void*, void*, unsigned int))func_02015d0c)(func_020ac3d0(id, variant), self->animFile, size);
    ((void (*)(void*, void**))parse_NANR)(self->animFile, &self->animData);
}
// rom: 0x020ac7dc func_020ac7dc
// Load an OBJ cell bank and its animation bank (id -1 = skip; bit 31 picks the variant pack;
// cell ids are taken as 16-bit, as the ROM does).
extern "C" void func_020ac7dc(W14Cell* self, int cellId, int animId)
{
    if (cellId != -1) {
        unsigned char variant = (unsigned int)cellId >> 31;
        unsigned short id = cellId;
        unsigned int size = func_020ac40c(id, variant);
        self->cellFile = _Z15Main_AllocAlignji(size, 32);
        ((void (*)(const void*, void*, unsigned int))func_02015d0c)(func_020ac3d0(id, variant), self->cellFile, size);
        ((void (*)(void*, void**))NNS_G2dGetUnpackedCellBank)(self->cellFile, &self->cellData);
    }
    W16_LoadAnim(self, animId);
}

// rom: 0x020ac898 Node_Sync2
extern "C" void Node_Sync2(signed char* value, int low, int high)
{
    int current = *value;
    if (current < low) { *value = low; return; }
    if (current > high) *value = high;
}

// OBJ {width, height}, indexed by shape * 4 + size.
struct OamSize { int w; int h; };
struct OamSizeTab { OamSize e[12]; };
extern "C" const OamSizeTab data_020dea58;
extern "C" unsigned char g_sub[];
// Build the cell's OAMs, give them the object's priority, and post them to the OAM manager
// unless their bounding box lies off screen.  Every OAM is sized by the first one's
// shape/size; the ROM re-reads that height for the loop, hence the repeated index.
// rom: 0x020ac8b4 func_020ac8b4
extern "C" int func_020ac8b4(OamAttr* oams, int max, CellObj* obj)
{
    int i;
    int idx;
    int minX;
    int minY;
    int maxX;
    int maxY;
    int j;
    int n;
    if (obj->visible == 0) return 0;
    if (obj->blink != 0 && obj->blinkTimer < 60) return 0;
    n = NNSi_G2dMakeCellToOams(oams, (unsigned short)max, obj->anim->cell, 0, &obj->posX, 0, 0);
    for (i = 0; i < n; i++) {
        OamAttr* o = &oams[i];
        o->attr2 = (o->attr2 & ~0xc00) | (obj->prio << 10);
    }
    OamSizeTab tab = data_020dea58;
    idx = oams[0].shape * 4 + oams[0].size;
    minX = oams[0].x;
    minY = oams[0].y;
    maxX = minX + tab.e[idx].w;
    maxY = minY + tab.e[idx].h;
    for (j = 1; j < n; j++) {
        if (minX > oams[j].x) minX = oams[j].x;
        if (maxX > oams[j].x + tab.e[idx].w) maxX = oams[j].x + tab.e[idx].w;
        if (minY > oams[j].y) minY = oams[j].y;
        if (maxY < oams[j].y + tab.e[oams[0].shape * 4 + oams[0].size].h)
            maxY = oams[j].y + tab.e[oams[0].shape * 4 + oams[0].size].h;
    }
    if (maxX < 0 || minX >= 256) return 0;
    minY %= 256;
    maxY %= 256;
    if (minY >= 192 && minY <= 255 && maxX >= 192 && maxY <= 255) return 0;
    if ((obj->posY >> 12) > 192 && maxY < 192) return 0;
    if (n != 0) NNS_G2dEntryOamManagerOam(g_sub, oams, n);
    return n;
}

