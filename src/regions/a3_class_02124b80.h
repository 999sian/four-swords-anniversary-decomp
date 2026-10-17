// Cluster 0x020A8198..0x020AB4C4 -- the 0x02124B38 node hierarchy (a.k.a. Cls_02124b80).
//
// vtable map (all RTTI-less, `[0][0][slots...]`, address point = vtable+8):
//
//   Cls_02124b38  0x02124B38  7 slots  base
//     vf00 0x020ACD98  (also the "reset to base defaults" every derived vf00 calls)
//     vf01 0x020AC024  vf02 0x020AC020  vf03 0x020AC01C  vf04 0x020AC018   (4-byte thunks)
//     vf05 0x020ACE9C  vf06 0x020ACF5C
//   |-- Cls_02124af0 0x02124AF0  7 slots  vf00..vf04 overridden, vf05/06 inherited
//   |     vf00 0x020AAB80  vf01 0x020AB190  vf02 0x020AB520 (bx lr)  vf03 0x020AAC30
//   |     vf04 0x020AACFC (tail -> 0x02053340)
//   |-- Cls_02124b14 0x02124B14  7 slots  (neighbour cluster 0x020AB524..)
//   |-- Cls_02124b5c 0x02124B5C  7 slots  vf00 0x020A8F80  vf01 0x020AAAF8
//   |     vf02 0x020AAB7C (bx lr)  vf03 0x020A8FF0  vf04 0x020A9048 (tail -> 0x02053340)
//   `-- Cls_02124b80 0x02124B80  8 slots  one MORE virtual than the base
//         vf00 0x020A74FC  vf01 0x020A8198  vf02 0x020A8F7C (bx lr)  vf03 0x020A761C
//         vf04 0x020A78F4  vf05 0x020A8DBC  vf06 0x020A8E9C  vf07 0x020A8D78
//
// Slot 0 of every vtable is the node's own "create/reset" entry (it is what the derived
// vf00s run and what `bl 0x020acd98` chains to), NOT a C++ constructor: no member of this
// family ever stores its own vptr, the objects are built by 0x020AD070.  vf02 is the empty
// override, vf04 the "not implemented yet" tail call.  vf05/vf06 are the save-stream
// load/store pair shared by the whole family.
//
// Base fields (from 0x020ACD98 / 0x020ACDB0 / 0x020ACDD8):
//   +0x00 vptr   +0x04 int kind (7 base, 1 = 02124b5c, 2 = 02124af0)
//   +0x08 Node* lay   +0x0C Node* child[7]   +0x28 int vramSize   +0x2C s8 childCount
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;

#ifdef __cplusplus
#define EXTERN_C_DECL extern "C"
#else
#define EXTERN_C_DECL extern
#endif
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
struct Vf07Out { void* a; void* b; int c; };
class LayerNode;
class Cls_02124af0;
class Cls_02124b80;

// ---- data the node family reads (kept in the gap; this TU only names them) ----
extern "C" {
// vtable address points (vtable + 8)
extern char Cls_02124af0__vptr[];   // 0x02124AF8
extern char Cls_02124b14__vptr[];   // 0x02124B1C
extern char Cls_02124b40__vptr[];   // 0x02124B40

// singleton / guard
extern u32 g_0217e2d4[];            // 0x0217E2D4  [12] = "already built" word
extern Cls_02124af0 g_0217e3d4;     // 0x0217E3D4
extern char g_0217e498[];           // 0x0217E498
extern char g_0217e354[];           // 0x0217E354

// the scene / gfx work area every one of these routines draws into
extern char g_0217e6f0[];           // 0x0217E6F0   (+0x56C, +0x574, +0x578, ...)

// 0x58-byte tile-block records, indexed by character number
struct TileBlock {
    u8 pad0[3];
    u8 visible;    // +0x03
    u32 pad4[9];
    u32 src;       // +0x28
    u32 pad30;
    u32 bankA;     // +0x30
    u32 bankB;     // +0x34
    u8 pad38[0x20];
};
extern "C" TileBlock g_layers[];    // 0x0217EB2C
extern char g_0217ec34[];           // 0x0217EC34
extern char g_0217ec8c[];           // 0x0217EC8C
extern char g_0217eef4[];           // 0x0217EEF4

// 0x50-byte per-slot records used by vf07 / func_020A88A8 / func_020A8904
struct Slot50 {
    u32  flags;    // +0x00
    u8   pad04;    // +0x04
    u8   attr;     // +0x05
    u8   xlo;      // +0x06
    u8   xhi;      // +0x07
    u8   sub;      // +0x08  (vf07 hands out &sub)
    u8   pad09[0x0F];
    u32  a;        // +0x18
    u8   pad1C[0x2B];
    s8   state;    // +0x47
    u8   pad48[8];
};
extern Slot50 g_021350b0[];         // 0x021350B0
extern u32 g_02124bb4[];            // 0x02124BB4  (vf05/vf06's stack of Node*)
extern u32 g_02124c50[];            // 0x02124C50
extern u8  g_0212c510[];            // 0x0212C510  (u16: the D-pad / button bitfield)
extern u8  g_0212c7c8[];            // 0x0212C7C8
extern u8  g_021806f0[];            // 0x021806F0  (the global save/settings block)
extern u8  g_02171df8[];            // 0x02171DF8
extern u8  g_02180c2d[];            // 0x02180C2D
extern u8  g_0217d23c[];            // 0x0217D23C
extern u8  g_0217d30c[];            // 0x0217D30C
extern u8  g_0217d348[];            // 0x0217D348
extern u8  g_0217f6f0[];            // 0x0217F6F0

// VRAM blit destinations (5 passes each: 0x2D / 0xC0000000 / 0x40000006 / 0xC000000B / ...)
extern char g_0217fe14[];           // 0x0217FE14
extern char g_0217fe48[];           // 0x0217FE48
extern char g_0217fe6c[];           // 0x0217FE6C
extern char g_0217fea0[];           // 0x0217FEA0
extern char g_0217f1b4[];           // 0x0217F1B4
extern char g_0217f20c[];           // 0x0217F20C
extern char g_0217f264[];           // 0x0217F264
extern char g_0217f2bc[];           // 0x0217F2BC
extern char g_0217f314[];           // 0x0217F314
extern char g_0217f57c[];           // 0x0217F57C
extern char g_0217f5d4[];           // 0x0217F5D4
extern u32  g_0217a23c[];           // 0x0217A23C  the sub-mode work blob
extern u32  g_02180d9c[];           // 0x02180D9C
extern u32  g_02180da0[];           // 0x02180DA0
extern u32  g_02180da4[];           // 0x02180DA4

// character/bank tables, {u32 a, u32 b} pairs
extern u32 g_020de830[];            // 0x020DE830 .. 0x020DE8FF
extern u32 g_020de8bc[];            // 0x020DE8BC
extern u32 g_020de8cc[];            // 0x020DE8CC
extern u32 g_020de8e4[];            // 0x020DE8E4
extern u32 g_020de8e8[];            // 0x020DE8E8
extern u32 g_020de86c[];            // 0x020DE86C
extern u32 g_020de870[];            // 0x020DE870
extern u32 g_020de88c[];            // 0x020DE88C
extern u32 g_020de890[];            // 0x020DE890
extern u32 g_020de914[];            // 0x020DE914
extern u32 g_020de918[];            // 0x020DE918
extern u32 g_020de848[];            // 0x020DE848
extern u32 g_020de84c[];            // 0x020DE84C
extern u32 g_020de840[];            // 0x020DE840
extern u32 g_020de838[];            // 0x020DE838
extern u32 g_020de834[];            // 0x020DE834
extern u32 g_020de83c[];            // 0x020DE83C
extern u32 g_020de85c[];            // 0x020DE85C
extern u32 g_020de864[];            // 0x020DE864
extern u32 g_020de844[];            // 0x020DE844
extern u32 g_020de840[];            // 0x020DE840
extern u32 g_020de854[];            // 0x020DE854
extern u32 g_020de87c[];            // 0x020DE87C
extern u32 g_020de8fc[];            // 0x020DE8FC
extern u32 g_020de92c[];            // 0x020DE92C

// small byte tables of character numbers (s8 pairs, read as ldrb/[i*2+1])
extern s8 g_020de780[];             // 0x020DE780  2 pairs
extern s8 g_020de784[];             // 0x020DE784  2 pairs
extern s8 g_020de788[];             // 0x020DE788  3 pairs
extern s8 g_020de790[];             // 0x020DE790  3 pairs
extern s8 g_020de798[];             // 0x020DE798  3 pairs
extern s8 g_020de7a0[];             // 0x020DE7A0  3 pairs
extern s8 g_020de7a8[];             // 0x020DE7A8  3 pairs
extern s8 g_020de7b0[];             // 0x020DE7B0  3 pairs
extern s8 g_020de7c0[];             // 0x020DE7C0  3 pairs
extern s8 g_020de7d0[];             // 0x020DE7D0  3 pairs
extern s8 g_020de7d8[];             // 0x020DE7D8  6 pairs
}

// ---- helpers this cluster calls (all outside the cluster) -------------------------
EXTERN_C_DECL void Mem_Copy1(const void* src, void* dst, u32 n);                 // 0x02015E3C
EXTERN_C_DECL void Mem_Fill(void* dst, int v, u32 n);                             // 0x02015B94
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);                   // 0x02015B5C
EXTERN_C_DECL void Mem_CopyD0C(const void* src, void* dst, u32 n);                // 0x02015D0C
EXTERN_C_DECL void func_02053258(u32 id);                                         // 0x02053258
EXTERN_C_DECL void func_02053340(void);                                         // 0x02053340
EXTERN_C_DECL void func_02076fe0(u32 id);                                         // 0x02076FE0
EXTERN_C_DECL void func_02053440(int a);                                          // 0x02053440
EXTERN_C_DECL void func_02056998(u8 a);                                          // 0x02056998
EXTERN_C_DECL void func_02056738(void);                                           // 0x02056738
EXTERN_C_DECL int  Vram_IsFree(void* layer);                                      // 0x020ACD74
EXTERN_C_DECL void Node_BaseReset(void* self);                                    // 0x020ACD98
EXTERN_C_DECL void Node_AddChild(void* self, void* child);                        // 0x020ACDB0
EXTERN_C_DECL void Node_PushChild(void* self, void* child);                       // 0x020ACDD8
EXTERN_C_DECL void Node_Reset(int a, int b, int c, int d);                         // 0x020AC038
EXTERN_C_DECL void Node_Commit(int a);                                             // 0x020AC308
EXTERN_C_DECL void Node_CopyBack(void* p, int a, int b);                            // 0x020AC898
EXTERN_C_DECL u32  func_020b10ac(u32 id, int a, void* b);                          // 0x020B10AC
EXTERN_C_DECL void Vram_Blit(void* dst, int a, int b, u32 tex, int mode);         // 0x020ACCA0
EXTERN_C_DECL void func_020ace40(void* p);                                        // 0x020ACE40
EXTERN_C_DECL void Scene7_AddEntry(void* p, int a);                               // 0x020AD964
EXTERN_C_DECL void Cache_Flush(const void* p, u32 n);                             // 0x020184B8
EXTERN_C_DECL int  Vram_TryLock(void* p);                                         // 0x02019968
EXTERN_C_DECL void* GetGlobalContext(void);                                       // 0x0208DA4C
EXTERN_C_DECL int  GetLanguage(void);                                             // 0x0208DFA4
EXTERN_C_DECL void* func_0208fc6c(void* self);                                    // 0x0208FC6C
EXTERN_C_DECL void* func_020909c8(void);                                           // 0x020909C8
EXTERN_C_DECL int  func_02090ea4(void);                                           // 0x02090EA4
EXTERN_C_DECL void func_02090ed8(void* p, int a);                                 // 0x02090ED8
EXTERN_C_DECL int  func_0202809c(void);                                           // 0x0202809C
EXTERN_C_DECL u32  func_020280e0(void);                                           // 0x020280E0
EXTERN_C_DECL void func_020280f0(int a);                                          // 0x020280F0
EXTERN_C_DECL u32  func_02084600(int a);                                          // 0x02084600
EXTERN_C_DECL int  func_020b2a5c(void);                                           // 0x020B2A5C
EXTERN_C_DECL int  func_020b2a90(void);                                           // 0x020B2A90
EXTERN_C_DECL void func_020a2b14(void* p, int a, int b);                          // 0x020A2B14
EXTERN_C_DECL void func_020a2d30(void* p);
EXTERN_C_DECL u32  func_0204c2e0(u32 a, int b, void* c);                                        // 0x020A2D30
EXTERN_C_DECL void func_020a72b0(int a);                                         // 0x020A72B0
EXTERN_C_DECL int  func_020a72f0(void);                                           // 0x020A72F0
EXTERN_C_DECL int  func_020a7324(int a);                                          // 0x020A7324
EXTERN_C_DECL void func_020a7370(int a, int b);                                   // 0x020A7370
EXTERN_C_DECL void func_020a73ec(int a);                                          // 0x020A73EC
EXTERN_C_DECL int  func_020a76d0(int a);                                          // 0x020A76D0
EXTERN_C_DECL void func_020a777c(void* p);                                        // 0x020A777C
EXTERN_C_DECL void func_020a7918(void* p, int a, int b);                          // 0x020A7918
EXTERN_C_DECL void func_020a79d8(void* p, int a, int b);                          // 0x020A79D8
EXTERN_C_DECL void Cls_02124b80_Reset(int a);                                     // 0x020A8138
EXTERN_C_DECL void Cls_02124b80_Reset2(int a);                                    // 0x020A8148
EXTERN_C_DECL void Cls_02124b80_Commit(int a);                                    // 0x020A8158
EXTERN_C_DECL void Cls_02124b80_Push(int a);                                      // 0x020A8168
EXTERN_C_DECL int  Cls_02124b80_Ready(int a);                                     // 0x020A8178
EXTERN_C_DECL void Vram_LoadScr(int bank, const void* src, u32 off, u32 n);       // 0x0209DA7C
EXTERN_C_DECL void Draw_Setup(void* a, int b, int c, int d, int e);                 // 0x0209B3D8
EXTERN_C_DECL void Draw_Obj(void* a, int b, int c, int d, int e);                   // 0x0209B394
EXTERN_C_DECL void Draw_Scr(void* a, int b, int c, int d, int e);                   // 0x0209B4C0
EXTERN_C_DECL void Draw_Scr2(void* a, int b, int c, int d, int e, int f);           // 0x0209B508
EXTERN_C_DECL int  func_020a9054(LayerNode* p);                                  // 0x020A9054
EXTERN_C_DECL void func_020ab4c4(LayerNode* p);                                  // 0x020AB4C4
EXTERN_C_DECL void func_020a88a8(void);                                            // 0x020A88A8
EXTERN_C_DECL void func_020a8904(LayerNode* p);                            // 0x020A8904
EXTERN_C_DECL int  func_020a9064(LayerNode* p);                                  // 0x020A9064
EXTERN_C_DECL int  func_020a94b4(LayerNode* p);                                  // 0x020A94B4
EXTERN_C_DECL int  func_020a9e0c(LayerNode* p);                            // 0x020A9E0C
EXTERN_C_DECL int  func_020aa4ac(LayerNode* p);                                  // 0x020AA4AC
EXTERN_C_DECL void func_020a9494(LayerNode* p);                                            // 0x020A9494
EXTERN_C_DECL void func_020a94a4(LayerNode* p);                                            // 0x020A94A4
EXTERN_C_DECL void func_020a9aa0(LayerNode* p);                            // 0x020A9AA0
EXTERN_C_DECL void func_020a9ce0(void* p);                                          // 0x020A9CE0
EXTERN_C_DECL void func_020aad08(void);                                            // 0x020AAD08
EXTERN_C_DECL void func_020aae54(void);                                            // 0x020AAE54
EXTERN_C_DECL void func_020aaf4c(void);                                            // 0x020AAF4C
EXTERN_C_DECL void func_020ab098(void);                                            // 0x020AB098
EXTERN_C_DECL void func_020a92e0(LayerNode* self, int mode);                                         // 0x020A92E0
EXTERN_C_DECL void Vram_LoadChr(int bank, const void* src, u32 off, u32 n);       // 0x0209DAA0
EXTERN_C_DECL void Panel_Reset(u32 i);                                            // 0x0209CF68

// ---- the hierarchy -----------------------------------------------------------------

class LayerNode {
public:
    virtual void vf00();                        // 0x020ACD98  base create/reset
    virtual void vf01();                        // 0x020AC024
    virtual void vf02();                        // 0x020AC020
    virtual void vf03();                        // 0x020AC01C
    virtual void vf04();                        // 0x020AC018
    virtual void vf05(u32* cur);                // 0x020ACE9C  load from the save stream
    virtual void vf06(u32* cur);                // 0x020ACF5C  store to the save stream

    int    kind;        // +0x04
    void*  lay;       // +0x08
    void*  child[7];    // +0x0C
    int    vramSize;    // +0x28
    s8     childCount;  // +0x2C
};

class Cls_02124af0 : public LayerNode {
public:
    void vf00();                                // 0x020AAB80
    void vf01();                                // 0x020AB190
    void vf02();                                // 0x020AB520  empty
    void vf03();                                // 0x020AAC30
    void vf04();                                // 0x020AACFC  -> func_02053340

    void* f30;         // +0x30
    void* f34;         // +0x34
    int   f38;         // +0x38  undo-slot count
    s8    f3c[8];      // +0x3C  undo-slot states, one per 4 bytes
    void* f54;         // +0x54
    s8    f5b;         // +0x5B
    s8    f5c;         // +0x5C
    s8    f5d;         // +0x5D  state
    s8    f5e;         // +0x5E  sub-state
    s8    f5f;         // +0x5F
    u16   f60;         // +0x60
};

class Cls_02124b5c : public LayerNode {
public:
    void vf00();                                // 0x020A8F80
    void vf01();                                // 0x020AAAF8
    void vf02();                                // 0x020AAB7C  empty
    void vf03();                                // 0x020A8FF0
    void vf04();                                // 0x020A9048  -> func_02053340

    void* f30;         // +0x30
    u8    pad34[0x20];
    void* f54;         // +0x54  (vf03 at 0x020A9008: ldr [this,#0x54])
    u8    pad58[3];
    s8    f5b;         // +0x5B
    s8    f5c;         // +0x5C
    s8    f5d;         // +0x5D
    s8    f5e;         // +0x5E
    s8    f5f;         // +0x5F
    u16   f60;         // +0x60
};

class Cls_02124b80 : public LayerNode {
public:
    void vf00();                                // 0x020A74FC
    void vf01();                                // 0x020A8198
    void vf02();                                // 0x020A8F7C  empty
    void vf03();                                // 0x020A761C
    void vf04();                                // 0x020A78F4
    void vf05(u32* cur);                        // 0x020A8DBC
    void vf06(u32* cur);                        // 0x020A8E9C
    int  vf07(Vf07Out* out, int idx);           // 0x020A8D78

    int   f30;         // +0x30  depth of the f34/f38/f3c stack
    void* f34;         // +0x34
    void* f38;         // +0x38
    void* f3c;         // +0x3C
    s8    f40;         // +0x40  selection
    s8    f41;         // +0x41  state
    s8    f42;         // +0x42  busy
    s8    f43;         // +0x43
    s8    f44;         // +0x44
    s8    f45;         // +0x45  timer
    int   f48;         // +0x48  history count
    u8    f4c[128];    // +0x4C  history, one byte per 4
    void* f54;         // +0x54
    s8    f58[3];      // +0x58  3 pairs of character numbers on the stack
    s8    f5a;         // +0x5A
    s8    f5b;         // +0x5B  sub-state
    s8    f5c;         // +0x5C  page
    s8    f5d;         // +0x5D  state
    u8    f5e;         // +0x5E  timer
    s8    f5f;         // +0x5F
    u16   f60;         // +0x60
};
