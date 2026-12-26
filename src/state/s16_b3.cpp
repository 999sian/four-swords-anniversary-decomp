// Slice 16b3: 0x020AFC60..0x020B1378 -- the WiFi-slot screen state object (Cls_0212640C)
// and its helpers: the per-frame dispatcher, the BSS-entry list, the layer/OAM blitter and
// the BgPalInit tail.
//
// The state object (`Obj` below) owns four 0x20-byte slot records at +0x34 and a list of
// live pointers to them at +0xB4; +0xC8 is the live count and +0xCC the "which palette"
// selector the dispatcher swaps between 0x83D/0x83E.
//
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "host_list.h"

// The shared data region moves by -0x20 in USA and +0xc0 in JPN.
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

extern "C" void wifi_Enable(void* s, s32 a);

extern "C" void OS_WaitVBlankIntr(void);
extern "C" void func_020a2d30(void);

extern "C" void Cls_0211b0cc__vptr_user1(void* s);
extern "C" void func_02053340(void);

extern "C" s32 wifi_StartScanEx(void* s, s32 a, s32 b);
extern "C" void _Z15Vram_LoadObjChrPKvjj(const void* p, u32 a, u32 b);
extern "C" u32 g_namebase[];   // 0x021806F0

extern "C" u32 _Z16getUtf16Encodingv(void);

extern "C" s32 Vram_LayerFree(void* l);

extern "C" s32 func_020b0f8c(struct Obj* self);

extern "C" s32 func_020b0fe8(struct Obj* self);

extern "C" s32 func_020b07a4(struct Obj* self);

extern "C" void Node_Sync2(s8* value, s32 low, s32 high);

extern "C" u32 func_02091cd8(void* s);
extern "C" s32 wifi_StartConnect(void* s, void* entry, s32 childSize, s32 mode);

extern "C" const s32 data_020de864[];   // rodata layout constants: const lets mwcc reuse loads
extern "C" void Node_Scroll(s32 id, s32 arg, void* chr, void* scr);

extern "C" const s32 data_020de834[];
extern "C" const s32 data_020de844[];
extern "C" void func_020280f0(void);

extern "C" const s32 data_020de84c[];
extern "C" const u32 data_020ded24[];
extern "C" u32 _ZN10WmBssEntry7getNumBEv(void* e);
extern "C" void func_020ace40(void* w);

extern "C" const s32 data_020de840[];
extern "C" void MI_CpuFill8(...);
extern "C" u32 _ZN10WmBssEntry11getUserSizeEv(void* e);
extern "C" void* GetWirelessSession(void);
extern "C" void data_021265e0(...);
extern "C" void GX_SetBankForSubBG(s32 bank);
extern "C" const s32 data_020de854[];

extern "C" const s32 data_020de83c[];
extern "C" const s32 data_020de848[];
extern "C" void a5_sound(...);
extern "C" void* _ZN10WmBssEntry11getUserDataEv(void* e);
extern "C" s32 Game_MgrCheck(void* s);
extern "C" void _ZN11GameContext11getLanguageEv(...);
extern "C" void GX_SetBankForSubBGExtPltt(s32 bank);
extern "C" void func_020ac308(...);

// --- the state object ---------------------------------------------------------------------
struct Rec {              // 0x20 bytes; four of them at Obj+0x34
    u8  id[6];            // +0x00 the BSS id, compared byte-for-byte by func_020b0800
    u8  pal;              // +0x06 layer-pair index
    u8  spr;              // +0x07 sprite pair index
    u8  active;           // +0x08 slot in use
    u8  arg1;             // +0x09
    u8  arg2;             // +0x0A the palette row (clamped 0..3 by Cls_0212640c_vf07)
    u8  pad0;             // +0x0B
    u8  live;             // +0x0C refreshed from the BSS list each frame
    u8  pad1;             // +0x0D
    char name[14];        // +0x0E the UTF-16 name lives here as raw bytes
    u32 f1c;              // +0x1C bumped by func_020b0800
};

struct Obj {
    void* vptr;           // +0x00
    s32   kind;           // +0x04
    u8    pad0[0x2C];
    Rec   rec[4];         // +0x34
    u32   ent[4];         // +0xB4 live slot pointers
    s32   sel;            // +0xC4 the BSS entry the user picked
    s32   count;          // +0xC8
    s32   state;          // +0xCC palette selector, 0x83D or 0x83E
    u8    pad1[0x30];
    s16   v100;           // +0x100
    s16   timer;          // +0x102
    s8    cur;            // +0x104 highlighted slot
    u8    pad2;           // +0x105
    u8    st;             // +0x106 sub-state
    u8    flag;           // +0x107
};

// Sprite-info record returned by func_020a2efc; func_020b0a6c reads six fields of it.
struct SpriteInfo {
    u8  pad0[0x24];
    s32 base;    // +0x24
    u8  pad1[0x4];
    u32 f2c;     // +0x2C
    u8  pad2[0x8];
    u32 f38;     // +0x38
    u32 f3c;     // +0x3C
    u8  pad3[0x4];
    s32 row;     // +0x44
};

// --- the 0x58-byte layer records ------------------------------------------------------------
// One per palette-pair index; func_020afef4/f0aff84 blit them, func_020b0a6c turns them into
// OAM records, and func_020b0014 resets f28/f30/f34 in place.
struct Layer {
    u8  pad0[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    u8  pad1[0x20];
};
extern "C" Layer g_layers[];   // 0x0217EB2C, indexed by Rec::pal

struct ObjB {               // 0x0217F6F0
    u8  pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    u8  pad1[0x69C - 0x24];
    s32 f69c;
    s32 f6a0;
    s32 f6a4;
    s32 f6a8;
};
extern "C" ObjB g_objB;

// --- forward declarations ----------------------------------------------------------------------
void func_020afef4(Obj* self);
void func_020aff84(Obj* self);
void func_020b09f4(Obj* self, Rec* r, u32 idx);
void func_020b0a6c(Obj* self, Rec* r, u32 idx);
void func_020b0c38(Obj* self);
void func_020b0b40(Obj* self, Rec* rec);
Rec* func_020b108c(Obj* self, s32 id);
EXTERN_C_DECL void func_02076fe0(s32 id);                                  // 0x02076FE0
EXTERN_C_DECL u32 func_020907d8(void);                                    // 0x020907D8
EXTERN_C_DECL void* func_02090810(void);                                  // 0x02090810
EXTERN_C_DECL void* func_0209083c(void);                                  // 0x0209083C
EXTERN_C_DECL void func_0209dc24(void);                                   // 0x0209DC24
EXTERN_C_DECL void func_02012f54(s32 a);                                  // 0x02012F54
EXTERN_C_DECL void func_02015084(s32 a);                                  // 0x02015084
EXTERN_C_DECL void func_02015190(s32 a);                                  // 0x02015190

// g_scene's layer array sits at +0xC24, so its f28 is the +0xC4C the ROM reaches through the
// g_scene base (src/state/c3_Screens789.cpp spells the low half of this object; only the
// array offset matters here).
struct SceneWork {
    u8    pad0[0x56C];
    s32   f56c;
    s32   f570;
    s32   f574;
    s32   f578;
    u8    pad1[0xC24 - 0x57C];
    Layer lay[1];
};
extern "C" SceneWork g_scene;     // 0x0217E6F0

extern "C" Layer data_0217f314;    // 0x0217F314
extern "C" Layer data_0217f6dc;    // 0x0217F6DC

// --- screen-layout constants ----------------------------------------------------------------
struct Pair { s32 x, y; };
extern "C" s32    g_layA;     // 0x020DE834
extern "C" s32    g_tex;      // 0x020DE83C
extern "C" s32    g_layB;     // 0x020DE840
extern "C" s32    g_tex2;     // 0x020DE844
extern "C" s32 g_y; // 0x020DE848
extern "C" Pair   g_pair1;    // 0x020DE84C
extern "C" Pair   g_pair2;    // 0x020DE854
extern "C" Pair   g_pair4;    // 0x020DE864
extern "C" const Pair data_020de944[];  // 0x020DE944, 8-byte rows; data_020de948 is the same
extern "C" const Pair data_020de948[];  // table one word in, read through its own symbol
extern "C" u32    g_palTab[8];   // 0x020DED24
extern "C" u8     g_nameTab[5];  // 0x020DED44
extern "C" s32    g_oamBase[4];  // 0x021263CC
extern "C" void*  data_021263dc[4];    // 0x021263DC, directly after g_oamBase (so g_oamBase[4] aliases [0])

extern "C" u8 g_sceneAlt;      // 0x021806F0 (+0x53E)
struct AnimHook { u8 pad[0x48]; u32 vtbl; };
extern "C" AnimHook g_animHook;   // 0x021265E0, +0x48
extern "C" u8 g_langSel;       // 0x0217D30C
extern "C" s8 g_0217d23c[];    // 0x0217D23C

// --- external helpers ---------------------------------------------------------------------------
extern "C" void Vram_Blit(void* p, int a, int b, u32 tex, int mode);  // 0x020ACCA0
struct PackedRef;
void Scene7_AddEntry(SceneWork* w, int id);                              // 0x020AD964
void Scene7_Measure(SceneWork* w, const PackedRef* ref, int arg);        // 0x020AD9A4
extern "C" void func_020a2b14(void* p, int a, void* b);                 // 0x020A2B14
extern "C" void* func_020a2efc(u32 a);                                  // 0x020A2EFC
extern "C" void func_020a2df4(u32 a, u32 b);                            // 0x020A2DF4
extern "C" s32 func_020a4ee0(void);                                     // 0x020A4EE0
extern "C" void func_020c6550(void* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern "C" u32 func_0208fc6c(void);                                     // 0x0208FC6C
extern "C" void* func_0208da4c(void);                                   // 0x0208DA4C
extern "C" void* func_0208dfa4(void);                                   // 0x0208DFA4
extern "C" void func_02053258(void);                                    // 0x02053258
extern "C" void func_02015c28(void* p, s32 v, u32 n);                   // 0x02015C28
extern "C" void func_02015b94(void* p, s32 v, u32 n);                   // 0x02015B94
extern "C" void func_02015d0c(void* d, void* s, u32 n);                  // 0x02015D0C
extern "C" void* func_020909c8(void);                                   // 0x020909C8
extern "C" s32  func_02090ea4(void);                                    // 0x02090EA4
extern "C" s32  func_02091d38(void* m);                                 // 0x02091D38
extern "C" void* func_02091d40(void* m, s32 i);                         // 0x02091D40
extern "C" s32 func_02091464(void* m);                                  // 0x02091464

// Secondary-base `this` thunks (Cls_02125100 / Cls_02126434 slot 00): `this -= 0x30`, then a
// tail branch to the overrider.  Transcribed: a C++ class hierarchy would also emit vtables, static
// instances and an init routine outside this carved .text extent.
struct Cls_021250d8;
s32 Cls_021250d8_vf07(Cls_021250d8* self, void** out, s32 code);   // 0x020AE558, s16_b2.cpp

// forward declarations for asm bodies that call ahead
void func_020b0d7c(Obj* self);
s32 func_020b07bc(Obj* self);
s32 func_020b0e84(Obj* self);
void func_020b0d58(Obj* self);

// rom: 0x020afc60 _ZThn48_N12Cls_021250d84vf07EPvi
extern "C" asm void _ZThn48_N12Cls_021250d84vf07EPvi(void)
{
    ldr ip, =0xffffffd0
    add r0, r0, ip
    b Cls_021250d8_vf07
}

// rom: 0x020afc70 Cls_0212640c_vf00
void Cls_0212640c_vf00(Obj* self) {
    self->kind = 4;
    self->v100 = 0;
    self->cur = 0;
    self->st = 0;
    self->flag = 0;
    func_02015c28(&self->rec[0], 0, 0x80);
    self->count = 0;
    self->state = 0x80 - 0x81;
}

// rom: 0x020afcbc func_020afcbc
void func_020afcbc(Obj* self)
{
    g_objB.f14 = 0;
    g_objB.f1c = data_020de864[0] << 12;
    g_objB.f20 = (data_020de864[1] + data_020de834[0]) << 12;
    g_scene.lay[0].f28 = 0;
    g_scene.lay[0].f30 = data_020de84c[0] << 12;
    g_scene.lay[0].f34 = (data_020de84c[1] + data_020de840[0]) << 12;
    Vram_Blit(&data_0217f6dc, data_020de864[0] << 12, data_020de864[1] << 12, data_020de83c[0], 2);
    Vram_Blit(&data_0217f314, data_020de84c[0] << 12, data_020de84c[1] << 12, data_020de83c[0], 2);
}

// rom: 0x020afd84 func_020afd84
void func_020afd84(Obj* self)
{
    Vram_Blit(&data_0217f6dc, data_020de864[0] << 12, (data_020de864[1] + data_020de834[0]) << 12, data_020de844[0], 1);
    Vram_Blit(&data_0217f314, data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, data_020de844[0], 1);
    func_020afef4(self);
    self->timer = data_020de848[0];
}

// rom: 0x020afe3c func_020afe3c
void func_020afe3c(Obj* self)
{
    Vram_Blit(&data_0217f6dc, data_020de864[0] << 12, (data_020de864[1] + data_020de834[0]) << 12, data_020de844[0], 1);
    Vram_Blit(&data_0217f314, data_020de84c[0] << 12, (data_020de84c[1] + data_020de840[0]) << 12, data_020de844[0], 1);
    func_020aff84(self);
    self->timer = data_020de848[0];
}

// rom: 0x020afef4 func_020afef4
void func_020afef4(Obj* self)
{
    for (u32 i = 0; i < (u32)self->count; i++) {
        Vram_Blit(&g_layers[((Rec*)self->ent[i])->pal], -0x80000, g_layers[((Rec*)self->ent[i])->pal].f34 & ~0xfff, data_020de848[0], 1);
        func_020b0a6c(self, (Rec*)self->ent[i], i);
    }
}

// rom: 0x020aff84 func_020aff84
void func_020aff84(Obj* self)
{
    for (u32 i = 0; i < (u32)self->count; i++) {
        Vram_Blit(&g_layers[((Rec*)self->ent[i])->pal], 0x180000, g_layers[((Rec*)self->ent[i])->pal].f34 & ~0xfff, data_020de848[0], 1);
        func_020b0a6c(self, (Rec*)self->ent[i], i);
    }
}

static inline s32 sameId(const u8* a, const u8* b)
{
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5];
}

// rom: 0x020b0014 Cls_0212640c_vf01
// The per-frame dispatcher.  Defined under its mangled name: the vtable imports the old
// `(void)` symbol, but the body needs `self`.
extern "C" void _Z17Cls_0212640c_vf01v(Obj* self)
{
    void* s = GetWirelessSession();
    s32 mgr = Game_MgrCheck(s);
    switch (self->st) {
    case 0:
        func_020afcbc(self);
        self->cur = 0;
        self->st = 1;
        break;
    case 1:
        if (Vram_LayerFree(&data_0217f6dc) != 0x1000)
            break;
        if (func_020b0f8c(self)) {
            self->st = 2;
            break;
        }
        if (g_keyInput == 2 && mgr == 2) {
            a5_sound(0x44);
            func_020afe3c(self);
            self->st = 7;
        }
        break;
    case 2:
        if (mgr == 5) {
            func_020b0d7c(self);
            if (g_keyInput == 2 && func_020b0fe8(self)) {
                a5_sound(0x44);
                func_020afe3c(self);
                self->st = 7;
                break;
            }
            if (!func_020b07a4(self))
                break;
            s8 old = self->cur;
            if (g_keyInput == 0x40)
                self->cur = old - 1;
            else if (g_keyInput == 0x80)
                self->cur = old + 1;
            else if (g_keyInput == 1)
                self->st = 3;
            Node_Sync2(&self->cur, 0, (s8)(func_020b07bc(self) - 1));
            if (old != self->cur)
                a5_sound(0x3d);
            g_scene.f56c = 0;
            g_scene.f574 = data_020de944[self->cur].x << 12;
            g_scene.f578 = data_020de948[self->cur].x << 12;
            Scene7_AddEntry(&g_scene, 3);
        } else if (mgr != 4) {
            self->st = 1;
        }
        break;
    case 3:
        if (func_020b0e84(self))
            self->st = 4;
        else
            self->st = 1;
        break;
    case 4:
        if (mgr == 2) {
            Rec cur = *(Rec*)self->ent[self->cur];
            u8* e = 0;
            for (s32 i = 0; i < func_02091d38(s); i++) {
                e = (u8*)func_02091d40(s, i);
                if (e && sameId(e + 8, cur.id) && (s32)e == self->sel)
                    break;
            }
            if ((s32)e == self->sel && wifi_StartConnect(s, (void*)self->sel, 0x34, 0)) {
                self->st = 5;
                a5_sound(0x3e);
            } else {
                self->st = 1;
                a5_sound(0x40);
            }
        }
        break;
    case 5:
        if (mgr == 0xb) {
            func_020afd84(self);
            self->st = 6;
            break;
        }
        if (mgr == 2) {
            switch (func_02091cd8(s)) {
            case 2:
                self->st = 9;
                self->v100 = 0;
                Node_Scroll(0xc, 0, 0, 0);
                break;
            case 3:
                self->st = 9;
                self->v100 = 0;
                Node_Scroll(0xe, 0, 0, 0);
                break;
            default:
                self->st = 1;
                break;
            }
        }
        break;
    case 6:
        self->timer--;
        if (self->timer == 0) {
            func_020b0d58(self);
            func_020280f0();
            ((u8*)g_namebase)[0x53e] = 0x84;
            break;
        }
        for (u32 i = 0; i < (u32)self->count; i++)
            func_020b0a6c(self, (Rec*)self->ent[i], i);
        break;
    case 7:
        self->timer--;
        if (self->timer == 0) {
            func_020b0d58(self);
            func_020ace40(&g_scene);
            return;
        }
        for (u32 i = 0; i < (u32)self->count; i++)
            func_020b0a6c(self, (Rec*)self->ent[i], i);
        break;
    case 8:
        if (self->flag) {
            switch (func_02091cd8(s)) {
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
            self->flag = 0;
            return;
        }
        if (self->v100 > 0x3c) {
            g_objB.f69c = 0;
            g_objB.f6a4 = data_020de854[0] << 12;
            g_objB.f6a8 = data_020de854[1] << 12;
            Scene7_AddEntry(&g_scene, 0x35);
            if (g_keyInput != 1)
                return;
            func_020ac308();
            self->st = 0;
            self->v100 = 0;
            a5_sound(0x3e);
            func_020b0d58(self);
            return;
        }
        self->v100++;
        return;
    case 9:
        if (self->v100 > 0x3c) {
            if (g_keyInput == 1) {
                func_020ac308();
                self->st = 0;
                self->v100 = 0;
                a5_sound(0x3e);
                func_020b0d58(self);
            }
        } else {
            self->v100++;
        }
        break;
    }
    u16 prev = self->state;
    if (func_020b07bc(self) == 0 && self->st != 4 && self->st != 5 && self->st != 6)
        self->state = 0x83d;
    else
        self->state = 0x83e;
    if (prev != self->state)
        func_02053258();
    for (u32 i = 0; i < (u32)func_020b07bc(self); i++) {
        {
            SpriteInfo* a = (SpriteInfo*)func_020a2efc(((Rec*)self->ent[i])->spr);
            s32 row = a->row;
            s32 base = a->base;
            Scene7_Measure(&g_scene, (const PackedRef*)(base + row * 8), func_020a4ee0());
        }
        {
            SpriteInfo* b = (SpriteInfo*)func_020a2efc(((Rec*)self->ent[i])->spr + 1);
            s32 row = b->row;
            s32 base = b->base;
            Scene7_Measure(&g_scene, (const PackedRef*)(base + row * 8), func_020a4ee0());
        }
        if (self->cur == i) {
            Scene7_AddEntry(&g_scene, ((Rec*)self->ent[i])->pal);
        } else {
            Rec* r = (Rec*)self->ent[i];
            s32 x = g_layers[r->pal].f30 >> 12;
            s32 y = g_layers[r->pal].f34 >> 12;
            g_layers[(u8)(r->pal + 1)].f28 = 0;
            g_layers[(u8)(r->pal + 1)].f30 = x << 12;
            g_layers[(u8)(r->pal + 1)].f34 = y << 12;
            Scene7_AddEntry(&g_scene, (u8)(r->pal + 1));
        }
    }
    Scene7_AddEntry(&g_scene, 0x17);
    Scene7_AddEntry(&g_scene, 0x22);
}

// rom: 0x020b07a4 func_020b07a4
extern "C" s32 func_020b07a4(Obj* self)
{
    return func_020b07bc(self) != 0;
}

// rom: 0x020b07bc func_020b07bc
s32 func_020b07bc(Obj* self) {
    volatile s32* count = &self->count;
    s32 n = 0;
    for (u32 i = 0; i < (u32)*count; i++) {
        if (((Rec*)self->ent[i])->f1c <= 8) break;
        n++;
    }
    return n;
}

struct PalTab { u32 v[8]; };

// Puts a host found by the wireless scan in the list. One that's already there gets its new signal strength and
// player count; a new one takes a free slot, if any, and the list is sorted again.
// rom: 0x020b0800 func_020b0800
// Defined under the symbol the build already imports, `func_020b0800(Obj*, u8*, void*, u32, u8, u8)`:
// the ROM treats `bssid` as const (its loads move past the record stores) and reads linkLevel as a word.
extern "C" void _Z13func_020b0800P3ObjPhPvjhh(Obj* self, const u8* bssid, void* name, u32 nameSize, u8 players, u32 linkLevel)
{
    HostLayers layers = *(HostLayers*)gHostLayers;
    u32 i;
    for (i = 0; i < (u32)self->count; i++) {
        Rec* host = (Rec*)self->ent[i];
        if (isSameBssid(HOST_BSSID(host), bssid)) {
            HOST_LINK_LEVEL(host) = linkLevel;
            HOST_IN_LAST_SCAN(host) = 1;
            HOST_TIMES_SEEN(host)++;
            if (HOST_PLAYERS(host) == players)
                return;
            HOST_PLAYERS(host) = players;
            HostList_ShowHost(self, host, i);
            return;
        }
    }
    for (i = 0; i < HOST_SLOTS; i++) {
        if (self->rec[i].active == 0) {
            Rec* host = &self->rec[i];
            host->active = 1;
            HOST_BSSID(host)[0] = bssid[0];
            HOST_BSSID(host)[1] = bssid[1];
            HOST_BSSID(host)[2] = bssid[2];
            HOST_BSSID(host)[3] = bssid[3];
            HOST_BSSID(host)[4] = bssid[4];
            HOST_BSSID(host)[5] = bssid[5];
            MI_CpuFill8(host->name, 0, HOST_NAME_SIZE);
            MI_CpuCopy8(name, host->name, nameSize);
            HOST_PLAYERS(host) = players;
            HOST_LINK_LEVEL(host) = linkLevel;
            HOST_LAYER(host) = layers.v[i];
            host->pad0 = 0;
            HOST_FIRST_TEXT(host) = i * HOST_TEXTS;
            HOST_IN_LAST_SCAN(host) = 1;
            HOST_TIMES_SEEN(host) = 0;
            HostList_ShowHost(self, host, self->count);
            self->ent[self->count++] = (u32)host;
            a5_sound(SFX_HOST_FOUND);
            HostList_Sort(self);
            return;
        }
    }
}

// rom: 0x020b09f4 func_020b09f4
void func_020b09f4(Obj* self, Rec* r, u32 idx)
{
    u32 zero = 0;
    func_020a2df4(r->spr, zero);
    func_020a2df4(r->spr + 1, zero);
    u32 offset = idx * 0x28;
    offset += 0x30;
    offset <<= 12;
    u8 pal = *(volatile u8*)((char*)r + 6);
    Layer* base = g_layers;
    register u32 flags = 0x80000;
    u32 scaledPal = pal * 0x58;
    u32 layerAddress = scaledPal + (u32)base;
    volatile Layer* layer = (volatile Layer*)layerAddress;
    layer->f28 = zero;
    layer->f30 = flags;
    layer->f34 = offset;
    func_020b0a6c(self, r, idx);
}

// rom: 0x020b0a6c func_020b0a6c
void func_020b0a6c(Obj* self, Rec* r, u32 idx) {
    SpriteInfo* a = (SpriteInfo*)func_020a2efc(r->spr);
    Layer* l = &g_layers[r->pal];
    func_020c6550((void*)(a->base + a->row * 8), a->f38, a->f3c,
                  g_oamBase[0] + (l->f30 >> 12), g_oamBase[1] + (l->f34 >> 12),
                  0, a->f2c);
    SpriteInfo* b = (SpriteInfo*)func_020a2efc(r->spr + 1);
    Layer* m = &g_layers[r->pal];
    func_020c6550((void*)(b->base + b->row * 8), b->f38, b->f3c,
                  g_oamBase[2] + (m->f30 >> 12), g_oamBase[3] + (m->f34 >> 12),
                  0, b->f2c);
}

// rom: 0x020b0b40 func_020b0b40
void func_020b0b40(Obj* self, Rec* rec)
{
    s32 found = -1;
    u32 i;
    for (i = 0; i < (u32)self->count; i++) {
        if ((Rec*)self->ent[i] == rec) {
            found = i;
            rec->active = 0;
            rec->live = 0;
            a5_sound(0x44);
            break;
        }
    }
    if (found == -1) return;
    for (i = found; i < (u32)self->count - 1; i++) {
        Rec* r = (Rec*)self->ent[i + 1];
        self->ent[i] = (u32)r;
        g_layers[r->pal].f28 = 0;
        g_layers[r->pal].f30 = 0x80000;
        g_layers[r->pal].f34 = (i * 0x28 + 0x30) << 12;
        func_020b0a6c(self, r, i);
    }
    self->count--;
}

// rom: 0x020b0c38 func_020b0c38
void func_020b0c38(Obj* self)
{
    u32 swapped = 0;
    u32 i, j;
    if (func_020b07bc(self) < 2) return;
    for (i = 0; i < (u32)func_020b07bc(self); i++) {
        for (j = func_020b07bc(self) - 1; j > i; j--) {
            Rec* a = (Rec*)self->ent[j - 1];
            Rec* b = (Rec*)self->ent[j];
            if (b->arg1 > a->arg1) {
                self->ent[j] = (u32)a;
                swapped = 1;
                self->ent[j - 1] = (u32)b;
            }
        }
    }
    if (!swapped) return;
    for (i = 0; i < (u32)func_020b07bc(self); i++) {
        Rec* r = (Rec*)self->ent[i];
        g_layers[r->pal].f28 = 0;
        g_layers[r->pal].f30 = 0x80000;
        g_layers[r->pal].f34 = (i * 0x28 + 0x30) << 12;
        func_020b0a6c(self, r, i);
    }
}

// rom: 0x020b0d58 func_020b0d58
void func_020b0d58(Obj* self) {
    self->count = 0;
    for (u32 i = 0; i < 4; i++) {
        self->rec[i].active = 0;
    }
}

// rom: 0x020b0d7c func_020b0d7c
void func_020b0d7c(Obj* self)
{
    void* s = GetWirelessSession();
    u32 i;
    for (i = 0; i < (u32)self->count; i++) {
        ((Rec*)self->ent[i])->live = 0;
    }
    s32 n = func_02091d38(s);
    for (s32 k = 0; k < n; k++) {
        u8* e = (u8*)func_02091d40(s, k);
        if (e) {
            u32 nb = _ZN10WmBssEntry7getNumBEv(e);
            u32 us = _ZN10WmBssEntry11getUserSizeEv(e);
            void* ud = _ZN10WmBssEntry11getUserDataEv(e);
            _Z13func_020b0800P3ObjPhPvjhh(self, e + 8, ud, us, nb, (u8)*(u32*)(e + 0xc8));
        }
    }
    for (i = 0; i < (u32)self->count; i++) {
        if (!((Rec*)self->ent[i])->live) {
            func_020b0b40(self, (Rec*)self->ent[i]);
        }
    }
}

// rom: 0x020b0e84 func_020b0e84
s32 func_020b0e84(Obj* self)
{
    void* s = GetWirelessSession();
    Game_MgrCheck(s);
    Rec cur = *(Rec*)self->ent[self->cur];
    s32 n = func_02091d38(s);
    u8* e = 0;
    for (s32 i = 0; i < n; i++) {
        e = (u8*)func_02091d40(s, i);
        if (e && sameId(e + 8, cur.id)) break;
    }
    if (!e) return 0;
    func_02091464(s);
    self->sel = (s32)e;
    return 1;
}

// rom: 0x020b0f8c func_020b0f8c
extern "C" s32 func_020b0f8c(Obj* self)
{
    void* s = GetWirelessSession();
    s32 st = Game_MgrCheck(s);
    if (st == 0) {
        wifi_Enable(s, 0);
        while (st != 2) {
            OS_WaitVBlankIntr();
            Cls_0211b0cc__vptr_user1(s);
            st = Game_MgrCheck(s);
        }
    }
    return wifi_StartScanEx(s, 1, 0);
}

// rom: 0x020b0fe8 func_020b0fe8
extern "C" s32 func_020b0fe8(Obj* self)
{
    return func_02091464(GetWirelessSession());
}

// rom: 0x020b0ff8 Cls_0212640c_vf07
s32 Cls_0212640c_vf07(Obj* self, u32* out, s32 id)
{
    Rec* r = func_020b108c(self, id);
    if (r == 0) {
        out[1] = g_oamBase[4];
        out[2] = 6;
    } else if ((id - 9000) & 1) {
        s32 k = r->arg2 - 1;
        if (k < 0) k = 0;
        if (k > 3) k = 3;
        void* v = data_021263dc[k];
        out[2] = 6;
        out[1] = (u32)v;
    } else {
        out[1] = (u32)r->name;
        out[2] = 0xc;
    }
    out[0] = _Z16getUtf16Encodingv();
    return 1;
}

// rom: 0x020b108c func_020b108c
Rec* func_020b108c(Obj* self, s32 id) {
    s32 v = id - 9000;
    for (u32 i = 0; i < 4; i++) {
        u8 k = self->rec[i].spr;
        if (v == k || v == k + 1) return &self->rec[i];
    }
    return 0;
}

// rom: 0x020b10d0 Cls_0212640c_vf02
extern "C" void Cls_0212640c_vf02(void) {}

// Obj's secondary base sits at +0x30; the null-checked derived-to-base conversion is ROM-visible.
struct VHead { u8 pad[0x30]; };
struct VIface { u8 b; };
struct VObj : VHead, VIface { };

// rom: 0x020b10d4 Cls_0212640c_vf03
void Cls_0212640c_vf03(Obj* self)
{
    ((AnimHook*)data_021265e0)->vtbl = REGW_DATA(0x2181660);
    func_020a2b14((AnimHook*)data_021265e0, ((s32(*)(void*))_ZN11GameContext11getLanguageEv)(GetGlobalContext()),
                  (VIface*)(VObj*)self);
    func_02015c28(self->rec, 0, 0x80);
    u8* ls = &g_langSel;
    if (*ls == 2 && g_0217d23c[0xd2] == -1)
        self->flag = 1;
    *ls = 0;
    self->v100 = 0;
    self->cur = 0;
    self->count = 0;
    self->state = -1;
    if (self->flag)
        self->st = 8;
    else
        self->st = 0;
    *(vu32*)0x4001000 = (*(vu32*)0x4001000 & ~0x1f00) | 0x1900;
}

// rom: 0x020b11a0 Cls_0212640c_vf04
extern "C" void Cls_0212640c_vf04(void)
{
    func_020a2d30();
    func_02053340();
    _Z15Vram_LoadObjChrPKvjj(*(void**)(*(u8**)((u8*)g_namebase + 0x554) + 0x14), 0, 0x2000);
}

// rom: 0x020b11cc _ZThn48_N12Cls_0212640c4vf07EPvi
extern "C" asm void _ZThn48_N12Cls_0212640c4vf07EPvi(void)
{
    ldr ip, =0xffffffd0
    add r0, r0, ip
    b Cls_0212640c_vf07
}

// rom: 0x020b11dc func_020b11dc
s32 func_020b11dc(s32 i) {
    struct Name { s8 c[5]; };
    Name t = *(Name*)g_nameTab;
    return t.c[i];
}

// rom: 0x020b1224 func_020b1224
extern "C" u32 data_0217d31c;
extern "C" u32 data_0217d320;
extern "C" u32 data_0217d324;
extern "C" u32 data_0217d328;
void func_020b1224(void)
{
    struct FadeTail {
        u8 pad[0xfc];
        s32 fade0, fade1, fade2, fade3;
        void init() volatile {
            fade0 = 4;
            fade1 = 62;
            fade2 = 10;
            fade3 = 6;
        }
    };
    vu32* ofs = (vu32*)0x04001014;
    vu16* bg3;
    vu16* bg2;
    vu16* bg1;
    vu16* bg0;
    WorkArea* volatile* work = (WorkArea* volatile*)REGW_DATA(0x0217d348);
    (*work)->timer = 0;
    (*work)->blink = 0;
    func_0209dc24();
    Pair* scroll1 = (Pair*)&data_0217d31c;
    Pair* scroll1v = (Pair*)&data_0217d320;
    scroll1->x = -256;
    scroll1v->x = 0;
    *ofs = (scroll1->x & 0x1ff) | ((scroll1v->x << 16) & 0x1ff0000);
    Pair* scroll2 = (Pair*)&data_0217d324;
    Pair* scroll2v = (Pair*)&data_0217d328;
    scroll2->x = -256;
    scroll2v->x = 0;
    ofs[1] = (scroll2->x & 0x1ff) | ((scroll2v->x << 16) & 0x1ff0000);
    func_02012f54(0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubBGExtPltt(0x80);
    bg3 = (vu16*)0x0400100e;
    bg2 = (vu16*)0x0400100c;
    bg1 = (vu16*)0x0400100a;
    bg0 = (vu16*)0x04001008;
    *bg3 = (*bg3 & 0x43) | 0x1090;
    *bg2 = (*bg2 & 0x43) | 0x5100;
    *bg1 = (*bg1 & 0x43) | 0x5300;
    *bg0 = (*bg0 & 0x43) | 0x150c;
    *bg0 = *bg0 & ~3u;
    *bg1 = (*bg1 & ~3u) | 1;
    *bg2 = (*bg2 & ~3u) | 2;
    *bg3 = (*bg3 & ~3u) | 3;
    ((volatile FadeTail*)g_subTail)->init();
}
