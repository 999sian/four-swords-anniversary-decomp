// Slice 06 chunk C: 0x0204ba1c-0x0204caf4, the entity/actor pool block.
//
// Shape of the block, read off the bytes:
//   * 0x0212F890 .. 0x02134290  primary record pool, 148 records of 0x80 bytes, word 0 is the
//     "prev" link of the intrusive list it belongs to (0 == free).  0x02134290 .. 0x02134890 is a
//     second, 12-record pool with the same shape.
//   * 0x0212C6B0 .. 0x0212C6F0  eight sentinel list heads, {prev,next} each, 8-byte stride.
//     func_0204c178 links, func_0204c1ec unlinks-then-relinks, func_0204bbb8 re-inits them.
//   * 0x0212CED8  entity pointer array, 0x94 stride, indexed by a sign-extended u8 slot id
//     (smulbb r,r,#0x94) -- func_0204c950 rebuilds it and stashes the local player's slot.
//   * 0x0212C4F4 / 0x0212C4CC  two live counters, chosen by whether the record sits below
//     0x02134290.  0x02134DD0 / 0x021348D4 are the free-slot list and its high-water mark.
//   * the "message box" record is 56 bytes; the 56-byte copy of it that the two big text layout
//     functions (func_0204c3a4, func_0204c4bc) walk starts at a frame slot and has a 0xC0-byte
//     buffer hanging off its word 4.
//
// ROM addresses in the `// rom:` directives are the carve anchors, ascending.
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;
#include "../region.h"
#include "s3_Context.h"
#include "ent_pool.h"


extern "C" void F_02081160(u8*);

extern "C" const u32 g_entSlots[];

extern "C" const u16 data_020d382c[];
extern "C" u8* getDataSize(...);

extern "C" const u16* const data_020d3738[];
extern "C" void MIi_CpuCopyFast(...);

extern "C" const u16 data_020dc340[];
extern "C" u32 data_020d7d2c[];
extern "C" u8 data_02103e84[];

extern "C" int _Z11Game_IsBusyv(...);
extern "C" const u16* const data_020dc1d0[];

extern "C" u8* WmManager_instance(...);

extern "C" const u16 data_020dd0d0[];
struct Ent;
struct S6EnSlot {
    /* 0x00 */ u8   pad00[0x28];
    /* 0x28 */ Ent* ent;
    /* 0x2C */ u8   pad2c[0x68];
};
struct S6FxSlot {
    /* 0x00 */ Ent* ent;
    /* 0x04 */ u8   pad04[0x90];
};
extern "C" S6EnSlot En_table[];

extern "C" u8* data_02103bf0[];
extern "C" void MM06_TickAll(...);
extern "C" const u8 data_020d7c60[];
extern "C" const u16* const data_020dd068[];
// data: 0x02103c74 data_02103c74, the unit's whole .data extent (0x60 bytes).
struct S6Ent3Data {
    void*     cur;      // +0x00  read through `ldr rX,=data_02103c74; ldr rX,[rX]`
    u32       w04[10];  // +0x04
    const u8* tab[6];   // +0x2C
    u32       w44[7];   // +0x44
};
extern "C" const u8 data_020d7c6c[], data_020d7c8c[], data_020d7cac[], data_020d7ccc[],
                    data_020d7cec[], data_020d7d0c[];
extern "C" S6Ent3Data data_02103c74 = {
    0,
    { 0x1bc, 0x1bc, 0x1bc, 0x1bd, 0x1be, 0x4000, 0, 0x4000, 0, 0 },
    { data_020d7c6c, data_020d7c8c, data_020d7ccc, data_020d7cec, data_020d7cac, data_020d7d0c },
    { 0, 0, 0, 0, 0, 0, 0 },
};
extern "C" S6FxSlot En_fxTable[];   // 0x94-stride entity slots, word 0 = Ent*

#define EXTERN_C_DECL extern "C"

EXTERN_C_DECL void func_02015c28(void* dst, int v, u32 n);            // 0x02015C28  Mem_Set
EXTERN_C_DECL void func_02015af8(const void* src, void* dst, u32 n);  // 0x02015AF8  Mem_Copy8
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);       // 0x02015B5C
EXTERN_C_DECL void func_02015ae4(u32 v, void* dst, u32 n);            // 0x02015AE4  Mem_Fill8
EXTERN_C_DECL void func_02015ac8(void* dst, const void* src, u32 n);   // 0x02015AC8
EXTERN_C_DECL u32  strlen(const char* s);                             // 0x02008264
EXTERN_C_DECL u32  mbstowcs(u16* dst, const char* src, u32 n);        // 0x02005CC0
EXTERN_C_DECL long long func_0200db54(u32 a, u32 b);                       // 0x0200DB54
EXTERN_C_DECL void func_02029a50(void* p, u32 a, void* q, u32 b);      // 0x02029A50
EXTERN_C_DECL void Msg_AgeAll(u32 a);                                 // 0x02027FE8
EXTERN_C_DECL void a5_sound(u32 a);                                   // 0x02076FE0
EXTERN_C_DECL u32  func_0208455c(void);                                // 0x0208455C
EXTERN_C_DECL void func_020548f4(void);                               // 0x020548F4
EXTERN_C_DECL void func_02084460(void);                               // 0x02084460
EXTERN_C_DECL void func_0204ad38(s32 a, u32 b, u32 c, u32 d);          // 0x0204AD38
EXTERN_C_DECL void  showMessage(void* ctx, u32 key, void* a, void* b, int c); // 0x0208DEA0
EXTERN_C_DECL NNSG2dFont* _ZN11GameContext7getFontEv(void* ctx);      // 0x0208DFC0
EXTERN_C_DECL void* Wm_Get(void);                                     // 0x02093B5C
EXTERN_C_DECL void  Cls_0211edd8__ct(void* p);                        // 0x020A16C4
EXTERN_C_DECL void  func_020c5094(void* font, u32 a, u16* buf);       // 0x020C5094

/* 148 records x 0x80 at 0x0212F890, then 12 more up to 0x02134890 */
// No dsd symbol covers these .bss addresses; the LCF provides data_* aliases for them.
EXTERN_C_DECL u32 data_0212f890[512];
EXTERN_C_DECL u32 data_02134290[1];
EXTERN_C_DECL u32 data_02134890[1];
/* 148 records x 0x80 = 0x4A00 bytes, then 12 more (0x600) up to 0x02134890. */
#define POOL0_END ((u32*)data_02134290)
#define POOL1_END ((u32*)data_02134890)
/* eight sentinel heads {prev,next}, 8-byte stride */
EXTERN_C_DECL u32 data_0212c6b0[8];
EXTERN_C_DECL u8 data_0212c4cc;
EXTERN_C_DECL u8 data_0212c4f4;
EXTERN_C_DECL u8  g_0212c504;
EXTERN_C_DECL u32 g_0212c648;
struct C7c8 {
    u8  m00;
    u8  m01;
    u8  m02;
    u8  pad0[9];
    u8  m0c;
    u8  pad1[7];
    u32 m14;
    u8  pad2[0x37];
    u8  m4f;
    u8  pad3[0x10];
    u8  m60[0x80];
};
EXTERN_C_DECL struct C7c8 g_0212c7c8;
EXTERN_C_DECL u8 g_0212C84C[8];
EXTERN_C_DECL u8 data_0212c828[16];   // LCF alias
EXTERN_C_DECL u32* data_0212c52c;   // LCF alias
EXTERN_C_DECL u8 g_0212ceb0[];

EXTERN_C_DECL u8 g_0212ced8[];
EXTERN_C_DECL u16 data_0213493c[4];   // LCF alias
EXTERN_C_DECL u32 g_02134954;
EXTERN_C_DECL u8  data_021348d4[2];
EXTERN_C_DECL u8  data_02134dd0[16];
EXTERN_C_DECL u16 g_0212c58c[4];
EXTERN_C_DECL void (*data_02103c50[16])(void*);
EXTERN_C_DECL u8 g_02103e84[];
EXTERN_C_DECL u32 g_020cf9b8[32];
EXTERN_C_DECL u8 g_020d7c60[16];
EXTERN_C_DECL u32 g_020d7d2c[16];
EXTERN_C_DECL u8 data_020d7dc8[];
EXTERN_C_DECL u16 g_020d382c[];
EXTERN_C_DECL u8* g_020d3738[16];
EXTERN_C_DECL u16 g_020dc340[];
EXTERN_C_DECL u8* g_020dc1d0[16];
EXTERN_C_DECL u16 g_020dd0d0[];
EXTERN_C_DECL u8* g_020dd068[16];
EXTERN_C_DECL u8  g_0217d350[2];
EXTERN_C_DECL u8  g_0217d358[16];
EXTERN_C_DECL u8  g_0217d364[16];

/* 56-byte message-box record; word 4 points at the 0xC0-byte field buffer. */
struct MsgBox {
    u16* m00;     // +0x00  tilemap write cursor
    u8*  buf;
    u8   m08[8];
    u16  m10;
    u8   m12;
    u8   m13;
    u8   m14;
    u8   m15;
    u8   m16;
    u8   m17;
    u8   m18[3];
    u8   m1b;
    u8   m1c;
    u8   m1d[7];
    u32  m24;
    u8   m26[12];
    u32  m34;
};

/* 0x80-byte pool record.  Only the fields this block touches are named; the rest are padding so
   that mwcc can prove the field stores are disjoint (CODegen.md 13z.2). */
struct Ent {
    u32 m00;
    u32 m04;
    u8  m08;
    u8  m09;
    u8  m0a;
    u8  m0b;
    u8  pad0[16];
    u32 m1c;
    u8  m20;
    u8  pad1[9];
    u8  m2a;
    u8  pad2[7];
    u16 m32;
    u16 m34;
    u16 m36;
    u8  pad3[4];
    u8  m3c;
    u8  pad4[4];
    u8  m41;
    u8  m42;
    u8  pad4b[2];
    u8  m45;
    u8  m46;
    u8  pad5;
    u32 m48;
    u8  pad6[4];
    u16 m50;
    u8  m52;
    u8  m53;
    u8  pad7[10];
    u8  m5e;
    u8  pad8;
    union {
        Ent* m60;
        struct {
            u16 pad60;
            u16 m62;
        };
    };
    u16 m64;
    u8  pad66[2];
    u8  m68;
    u8  pad9[23];
};

struct S6ChoiceState {
    /* 0x00 */ u8  active;       // +0x00
    /* 0x01 */ u8  pad01;
    /* 0x02 */ u16 value;        // +0x02
};

struct S6MenuState {
    /* 0x00 */ u8            pad00[0x12];
    /* 0x12 */ u16           selValue;     // +0x12
    /* 0x14 */ u8            pad14[0x10];
    /* 0x24 */ S6ChoiceState choice;       // +0x24
    /* 0x28 */ u8            pad28[0xA9];
    /* 0xD1 */ u8            stateD1;      // +0xD1
    /* 0xD2 */ u8            padD2[0x0A];
    /* 0xDC */ u8            cancelFlag;   // +0xDC
    /* 0xDD */ u8            padDD[2];
    /* 0xDF */ u8            confirmTimer; // +0xDF
};


struct S6SpawnTable {
    /* 0x00 */ u8  pad00[0x18];
    /* 0x18 */ u8* spawnList;
};

struct S6RoomHeader {
    /* 0x00 */ u8            pad00[0x0C];
    /* 0x0C */ u8            defaultCoords[8];
    /* 0x14 */ S6SpawnTable* spawnTable;
};

/* 80-byte object func_0204c2e0 packs three halfwords out of. */
struct S6_Obj {
    u32 m00;
    s16 m04;
    s16 m06;
    s16 m08;
    u8  pad[70];
};

extern "C" {

u32* Func_0204bcc8(void);
struct Ent;
void func_0204c178(u32 idx, u32* rec);
void func_0204c108(void);
u32 func_0204c2cc(S6ChoiceState* p, u16 v);
u32 func_0204c2e0(u32 a, u32 wide, u32 b);
u32 func_0204c34c(const char* s, u32 b);
void func_0204c87c(u8 a, u8 b, u8 c);

// Descriptive function symbol aliases
#define Menu_HandleChoiceInput  func_0204ba1c
#define EntPool_ClearMemory     func_0204bb9c
#define EntPool_InitLists       func_0204bbb8
#define EntPool_TickAll         func_0204bc0c
#define EntPool_AllocPrimary    Func_0204bcc8
#define EntPool_FindNextFree    func_0204bd00
#define EntPool_AllocSecondary  func_0204bd48
#define Ent_SpawnKind3          func_0204bd80
#define Ent_SpawnKind4List5     func_0204bdb8
#define Ent_SpawnKind4List3     func_0204bdf0
#define Ent_Clone               func_0204be28
#define EntPool_FlushDeferred   func_0204c108
#define EntList_LinkTail        func_0204c178
#define EntList_RotateHead      func_0204c1ec
#define EntList_FindBySub       func_0204c250
#define EntList_FindNextSameSub func_0204c28c
#define Choice_SetResult        func_0204c2cc
#define Msg_MeasureKey          func_0204c2e0
#define Msg_MeasureAscii        func_0204c34c
#define MsgBox_CalcBounds       func_0204c3a4
#define MsgBox_Render           func_0204c4bc
#define Ent_SpawnPlayerActor    func_0204c87c
#define Ent_InitRoomPlayers     func_0204c950
/* Compile-time layout probes.  A negative array size is a compile error, so each of these
   fails the build rather than silently emitting a wrong displacement: `sizeof` being right
   does not mean the layout is (see docs/WORKFLOW.md). */
#define S6_OFF(T, f, off) typedef char s6_probe_##T##_##f[(s32)((u8*)&((T*)0)->f - (u8*)0) == (off) ? 1 : -1]
#define S6_OFF_N(tag, T, f, off) typedef char s6_probe_##tag##_##f[(s32)((u8*)&((T*)0)->f - (u8*)0) == (off) ? 1 : -1]
#define S6_SZ(T, n)        typedef char s6_probe_sz_##T[(s32)sizeof(T) == (n) ? 1 : -1]

S6_SZ(Ent, 0x80);
S6_OFF(Ent, m08, 0x08); S6_OFF(Ent, m09, 0x09); S6_OFF(Ent, m0a, 0x0a); S6_OFF(Ent, m0b, 0x0b);
S6_OFF(Ent, m1c, 0x1c); S6_OFF(Ent, m20, 0x20); S6_OFF(Ent, m2a, 0x2a); S6_OFF(Ent, m32, 0x32);
S6_OFF(Ent, m34, 0x34); S6_OFF(Ent, m36, 0x36); S6_OFF(Ent, m3c, 0x3c); S6_OFF(Ent, m45, 0x45);
S6_OFF(Ent, m46, 0x46); S6_OFF(Ent, m48, 0x48); S6_OFF(Ent, m50, 0x50); S6_OFF(Ent, m52, 0x52);
S6_OFF(Ent, m53, 0x53); S6_OFF(Ent, m5e, 0x5e);

S6_SZ(MsgBox, 56);
S6_OFF(MsgBox, buf, 0x04); S6_OFF(MsgBox, m10, 0x10); S6_OFF(MsgBox, m12, 0x12);
S6_OFF(MsgBox, m13, 0x13); S6_OFF(MsgBox, m14, 0x14); S6_OFF(MsgBox, m16, 0x16);
S6_OFF(MsgBox, m17, 0x17); S6_OFF(MsgBox, m1b, 0x1b); S6_OFF(MsgBox, m1c, 0x1c);
S6_OFF(MsgBox, m24, 0x24); S6_OFF(MsgBox, m34, 0x34);

S6_SZ(S6_Obj, 80);
S6_OFF(S6_Obj, m04, 0x04); S6_OFF(S6_Obj, m06, 0x06); S6_OFF(S6_Obj, m08, 0x08);

typedef char s6_probe_sz_C7c8[(s32)sizeof(struct C7c8) == 0xE0 ? 1 : -1];
S6_OFF_N(C7c8, struct C7c8, m00, 0x00); S6_OFF_N(C7c8, struct C7c8, m02, 0x02);
S6_OFF_N(C7c8, struct C7c8, m0c, 0x0c); S6_OFF_N(C7c8, struct C7c8, m14, 0x14);
S6_OFF_N(C7c8, struct C7c8, m4f, 0x4f); S6_OFF_N(C7c8, struct C7c8, m60, 0x60);

/* The ROM's 8-byte copy is a post-incrementing source walk into an indexed destination
   (`ldrb r0,[rX],#1 / strb r0,[r4,r1] / add r1,r1,#1`), which is what the walking
   source pointer spells; `d[i] = s[i]` gives the indexed/indexed form instead. */
static inline void copy8(u8* d, const u8* s)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        d[i] = *s++;
    }
}

// rom: 0x0204ba1c func_0204ba1c
void Menu_HandleChoiceInput(S6MenuState* p)
{
    u8* s = g_0217d358;
    u8 slot;
    u16 flags;
    void* ctx = (void*)GetGlobalContext();
    slot = g_0212c504;
    if (!_Z11Game_IsBusyv(ctx))
        slot = *WmManager_instance();
    flags = g_0212c58c[slot];
    if (flags & 9) {
        u8 v = g_0217d364[(s8)s[3]];
        if (v == 0xff) {
            p->stateD1 = 3;
            p->cancelFlag = 1;
        } else {
            u16 h = (u16)((p->selValue & 0xff00) | v);
            p->selValue = h;
            Choice_SetResult(&p->choice, h);
            p->stateD1 = 1;
            p->confirmTimer = 3;
        }
        g_0217d350[1] = ((s8*)g_0217d358)[3];
        g_0217d350[0] = 3;
        func_02029a50(g_0217d358, 0x14, g_0217d350, 3);
        return;
    }
    {
        u8 m = (u8)((flags & 0xf0) >> 4);
        s8 n;
        u16 k;
        u16 sh;
        u8 b;
        s8 cur;
        if (m == 0)
            return;
        n = s[2];
        if (n <= 1)
            return;
        for (k = 1; k < n; k++) {
            if (s[8] != s[8 + k])
                break;
        }
        cur = s[3];
        b = (data_02103bf0[n - 1] + n * (k - 1))[cur];
        for (sh = 0; sh < 8; sh += 2) {
            if (m & 1)
                break;
            m >>= 1;
        }
        {
            u8 nv = (b >> sh) & 3;
            if (nv == cur)
                return;
            s[3] = nv;
        }
        a5_sound(0x3d);
    }
}

// rom: 0x204bb9c func_0204bb9c
void func_0204bb9c(void)
{
    func_02015ae4(0, data_0212f890, 0x5000);
}

// rom: 0x0204bbb8 func_0204bbb8
void func_0204bbb8(void)
{
    u32* p;
    for (p = data_0212c6b0; p < data_0212c6b0 + 16; p += 2) {
        p[1] = (u32)p;
        p[0] = (u32)p;
    }
    data_0212c4f4 = 0;
    data_021348d4[0] = 0;
    data_0212c4cc = 0;
}

// rom: 0x0204bc0c func_0204bc0c
void func_0204bc0c(void)
{
    u32* h;
    data_0213493c[0] = data_0213493c[1] = data_0213493c[2] = data_0213493c[3] = 0xffff;
    for (h = data_0212c6b0; h < data_0212c6b0 + 16; h += 2) {
        for (data_0212c52c = (u32*)h[1]; data_0212c52c != h; data_0212c52c = (u32*)data_0212c52c[1]) {
            u32* p = data_0212c52c;
            data_02103c50[((Ent*)p)->m08](p);
            if (p == data_0212c52c) {
                func_02084460();
            }
        }
        if (h == data_0212c6b0 + 2) {
            MM06_TickAll();
        }
    }
    func_0204c108();
}

// rom: 0x0204bcc8 Func_0204bcc8
u32* Func_0204bcc8(void)
{
    u32* p;
    for (p = data_0212f890; p < POOL0_END; p += 32) {
        if (p[0] == 0) {
            return p;
        }
    }
    return 0;
}

// rom: 0x0204bd00 func_0204bd00
u32* func_0204bd00(u32* p)
{
    p += 32;
    if (p >= POOL0_END) {
        return 0;
    }
    for (; p < POOL1_END; p += 32) {
        if (p[0] == 0) {
            return p;
        }
    }
    return 0;
}

// rom: 0x0204bd48 func_0204bd48
u32* func_0204bd48(void)
{
    u32* p;
    for (p = POOL0_END; p < POOL1_END; p += 32) {
        if (p[0] == 0) {
            return p;
        }
    }
    return 0;
}

// rom: 0x204bd80 func_0204bd80
Ent* func_0204bd80(u8 kind)
{
    Ent* e = (Ent*)Func_0204bcc8();
    if (!e) {
        return 0;
    }
    e->m08 = 3;
    e->m09 = kind;
    func_0204c178(4, (u32*)e);
    return e;
}

// rom: 0x204bdb8 func_0204bdb8
Ent* func_0204bdb8(u8 kind)
{
    Ent* e = (Ent*)Func_0204bcc8();
    if (!e) {
        return 0;
    }
    e->m08 = 4;
    e->m09 = kind;
    func_0204c178(5, (u32*)e);
    return e;
}

// rom: 0x204bdf0 func_0204bdf0
Ent* func_0204bdf0(u8 kind)
{
    Ent* e = (Ent*)Func_0204bcc8();
    if (!e) {
        return 0;
    }
    e->m08 = 4;
    e->m09 = kind;
    func_0204c178(3, (u32*)e);
    return e;
}

// rom: 0x0204be28 func_0204be28
u32* func_0204be28(Ent* src, u8 a, u8 b)
{
    Ent* e = (Ent*)Func_0204bcc8();
    if (e) {
        e->m08 = src->m08;
        e->m09 = src->m09;
        e->m0a = a;
        e->m0b = b;
        e->m50 = src->m50;
        e->m52 = src->m52;
        func_0204c178(data_020d7c60[e->m08], (u32*)e);
    }
    return (u32*)e;
}

// rom: 0x0204be88 Ent_Free (Func_0204be88)
// Remove an entity from the game: release its sprite's graphics and palette, tell the spawner an enemy came
// from, and take it off its list. The record itself is only queued: EntPool_FlushDeferred makes it free.
void Ent_Free(u8* p)
{
    Ent* e = (Ent*)p;
    u16 palette;
    const u16* sprite;
    if (e->m04 == 0)  // not on a list: freed already
        return;
    if (e->m53 != 0)
        Sprite_ReleaseGraphics(p);
    switch (e->m08) {
    case ENT_ENEMY: {
        Ent* spawner = e->m60;
        if (spawner != 0) {
            spawner->m62 -= 1;  // enemies left
            if (e->m68 != 0) {
                spawner = e->m60;
                spawner->m64 &= (u16)~g_bits[(e->m68 - 1) & 0x1f];
            }
        }
        sprite = g_enemySprites + e->m09 * ENEMY_RECORD_SIZE;
        if (sprite[0] == SPRITE_BY_SUBTYPE) {
            palette = (g_enemySubtypeSprites[sprite[1]] + e->m0a * ENEMY_RECORD_SIZE)[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        } else {
            palette = sprite[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        }
        break;
    }
    case ENT_OBJECT:
        sprite = g_objectSprites + e->m09 * OBJECT_RECORD_SIZE;
        if (sprite[0] == SPRITE_BY_SUBTYPE) {
            palette = (g_objectSubtypeSprites[sprite[1]] + e->m0a * OBJECT_RECORD_SIZE)[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        } else if (sprite[0] != SPRITE_NONE) {
            palette = sprite[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        }
        break;
    case ENT_KIND4:
        sprite = g_kind4Sprites + e->m09 * KIND4_RECORD_SIZE;
        if (sprite[0] == SPRITE_BY_SUBTYPE) {
            palette = (g_kind4SubtypeSprites[sprite[1]] + e->m0a * KIND4_RECORD_SIZE)[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        } else {
            palette = sprite[1];
            if (!(palette & SPRITE_FIXED))
                Sprite_ReleasePalette(palette & SPRITE_ID_MASK);
        }
        break;
    }

    // Unlink it (m00 = previous, m04 = next). If it is being ticked, step back so that the tick loop goes on
    // with the next one.
    ((Ent*)e->m00)->m04 = e->m04;
    ((Ent*)e->m04)->m00 = e->m00;
    if (e == (Ent*)g_tickedEnt)
        g_tickedEnt = (u32*)e->m00;

    // m1c before m3c: this order is what puts the zero in r2 after the list unlink
    e->m1c &= ~3;
    e->m3c = 0;
    e->m41 = 0;
    e->m42 = 0;
    e->m45 = 0;
    e->m04 = 0;
    g_freedEnts[g_freedEntCount[0]++] = ((u32)e - (u32)data_0212f890) >> 7;
    if ((u32*)e < POOL0_END)
        g_primaryEntCount--;
    else
        g_secondaryEntCount--;
}

// rom: 0x0204c108 func_0204c108
void func_0204c108(void)
{
    u8* q;
    u8 n;

    q = data_02134dd0;
    n = data_021348d4[0];
    data_021348d4[0] = (u8)(n - 1);
    while (n != 0) {
        func_02015ae4(0, (u8*)data_0212f890 + (*q++ << 7), 0x80);
        n = data_021348d4[0];
        data_021348d4[0] = (u8)(n - 1);
    }
    data_021348d4[0] = 0;
}

// rom: 0x0204c178 func_0204c178
void EntList_LinkTail(u32 idx, u32* rec)
{
    Ent* b;
    Ent* e = (Ent*)rec;
    b = (Ent*)((u8*)data_0212c6b0 + idx * 8);
    e->m04 = (u32)b;
    e->m00 = b->m00;
    ((Ent*)b->m00)->m04 = (u32)e;
    b->m00 = (u32)e;
    if (e->m48 == 0) {
        e->m48 = (u32)data_020d7dc8;
    }
    e->m5e = (u8)((e->m5e & ~3) | 2);
    if (rec < POOL0_END) {
        data_0212c4f4++;
    } else {
        data_0212c4cc++;
    }
}

// rom: 0x0204c1ec func_0204c1ec
void func_0204c1ec(u32 idx)
{
    u32* head = (u32*)((u8*)data_0212c6b0 + idx * 8);
    u32* rec = (u32*)head[1];
    if (rec == (u32*)head[0]) {
        return;
    }
    ((u32*)rec[0])[1] = rec[1];
    ((u32*)rec[1])[0] = rec[0];
    if (rec < POOL0_END) {
        data_0212c4f4--;
    } else {
        data_0212c4cc--;
    }
    func_0204c178(idx, rec);
}

// rom: 0x204c250 func_0204c250
u32* func_0204c250(u32 v, u32 idx)
{
    u32* head = data_0212c6b0 + idx * 2;
    u32* p;
    for (p = (u32*)head[1]; p != head; p = (u32*)p[1]) {
        if (((Ent*)p)->m09 == v) {
            return p;
        }
    }
    return 0;
}

// rom: 0x204c28c func_0204c28c
u32* func_0204c28c(u32* e, u32 idx)
{
    u32* head = data_0212c6b0 + idx * 2;
    u32* p;
    for (p = (u32*)e[1]; p != head; p = (u32*)p[1]) {
        if (((Ent*)p)->m09 == ((Ent*)e)->m09) {
            return p;
        }
    }
    return 0;
}

// rom: 0x0204c2cc func_0204c2cc
u32 Choice_SetResult(S6ChoiceState* p, u16 v)
{
    p->value = v;
    p->active = 1;
    return 1;
}

// rom: 0x0204c2e0 func_0204c2e0
u32 func_0204c2e0(u32 a, u32 wide, u32 b)
{
    S6_Obj o;
    Cls_0211edd8__ct(&o);
    showMessage(GetGlobalContext(), a, (void*)b, &o, 0);
    if (!wide) {
        return (u32)(s32)o.m04;
    }
    return (u32)o.m04 | (((u32)o.m08 << 24) | ((u32)o.m06 << 16));
}

// rom: 0x0204c34c func_0204c34c
u32 func_0204c34c(const char* s, u32 b)
{
    u16 buf[256];
    func_02015c28(buf, 0, 512);
    mbstowcs(buf, s, strlen(s));
    func_020c5094(_ZN11GameContext7getFontEv(GetGlobalContext()), b, buf);
}

// rom: 0x0204c3a4 func_0204c3a4
void func_0204c3a4(u8* a, u8* b, u8* c, u8* d, u16 key, void* data)
{
    MsgBox s;
    s32 v;
    u8 h16;
    s32 wid;
    s32 w;
    s32 n;

    func_02015af8(data, &s, 56);
    v = (s32)func_0204c2e0(key, 1, s.m34);
    h16 = (u8)(v >> 16);
    wid = (v >> 24) * (s32)s.m16 + (u32)h16 * 2;
    w = (s.m14 == 0) ? (u32)(u16)v : (u32)s.m14;
    if (s.m1b + 2 < w) {
        w = (s32)s.m1b;
    }
    n = (w + 7) / 8;
    if (s.m13 & 8) {
        *b = 0;
    } else if (s.m13 & 0x10) {
        *b = (u8)(12 - ((wid + 2) / 2));
    } else if (s.m13 & 0x20) {
        *b = (u8)(24 - (wid + 2));
    }
    *d = (u8)(wid + 2);
    *a = 0;
    if (s.m13 & 1) {
        n = (n + 1) & 0xFE;
        *a = (u8)(16 - (n / 2 + 1));
        if ((s8)*a < 0) {
            *a = 0;
        }
    }
    *c = (u8)(n + 2);
}

// MsgBox_Render: draws a message into the tilemap and characters that `src` describes. With MSGBOX_FRAME it
// first sizes a frame to fit the text, places it on the screen, draws it and fills its inside; it then
// returns the size of the inside in tiles, (columns << 16) | rows, and otherwise 0.
// `messageId` is the message's number; 0 draws the ASCII string at data_02103c74.cur instead.
// `src` itself stays as it is: everything is worked out in a copy.
u32 func_0204c4bc(void* messageId, MsgBox* src)
{
    enum {
        // MsgBox::m12
        MSGBOX_FRAME = 0x01,
        MSGBOX_FRAME_STYLE = 0x0e,
        MSGBOX_FRAME_PALETTE = 0xf0,
        // MsgBox::m13
        MSGBOX_CENTRE_X = 0x01,
        MSGBOX_KEEP_Y = 0x08,
        MSGBOX_CENTRE_Y = 0x10,
        MSGBOX_BOTTOM = 0x20,

        MAP_WIDTH = 0x20,           // a tilemap row
        TILE_BYTES = 0x20,          // 4 bits per pixel
        FRAME_TILES = 5,            // the frame's own tiles; the one after them fills the inside
        FRAME_TILES_FILE = 0x1b6
    };
    MsgBox box;
    u32 fileSize;
    s32 rows;
    u16* frame;
    u16 frameTile;
    s32 cols;
    s32 width;
    u32 textSize;
    func_02015af8(src, &box, 0x38);
    cols = 0;
    rows = cols;
    if (box.m12 & MSGBOX_FRAME) {
        // The frame's tiles go first, then a plain one in the text's background colour, then the text.
        u8* data = getDataSize((void*)GetGlobalContext(), &fileSize, FRAME_TILES_FILE);
        MIi_CpuCopyFast(data + ((box.m12 & MSGBOX_FRAME_STYLE) * fileSize >> 1), box.buf, FRAME_TILES * TILE_BYTES);
        func_02015c28(box.buf + FRAME_TILES * TILE_BYTES, data_020d7d2c[box.m17] & 0xff, TILE_BYTES);
        box.buf += (FRAME_TILES + 1) * TILE_BYTES;
        // Width in pixels in the low half, then two line counts; a line is two tiles high, plus the gap (m16).
        textSize = Msg_MeasureKey((u32)messageId, 1, box.m34);
        width = box.m14;
        {
            u8 lines = (u8)((s32)textSize >> 16);
            rows = ((s32)textSize >> 24) * (s32)box.m16 + (u32)lines * 2;
        }
        if (width == 0)
            width = (u16)textSize;
        box.m1c = rows;
        if (box.m1b < width)
            width = box.m1b;
        cols = (width + 7) / 8;
        // The frame adds a tile on every side. The screen is 24 tiles high.
        if (!(box.m13 & MSGBOX_KEEP_Y)) {
            if (box.m13 & MSGBOX_CENTRE_Y)
                box.m00 += 12 * MAP_WIDTH - ((rows + 2) / 2) * MAP_WIDTH;
            else if (box.m13 & MSGBOX_BOTTOM)
                box.m00 += 24 * MAP_WIDTH - (rows + 2) * MAP_WIDTH;
        }
        frame = box.m00;
        if (!(box.m13 & MSGBOX_CENTRE_X)) {
            box.m00 += 1;
        } else {
            cols = (cols + 1) & 0xfe;
            frame = frame - (cols / 2 + 1) + MAP_WIDTH / 2;
            box.m00 += MAP_WIDTH / 2;
        }
        frameTile = (box.m10 & 0x3ff) | ((box.m12 & MSGBOX_FRAME_PALETTE) << 8);
        {
            u16* top = box.m00;
            box.m00 = top + MAP_WIDTH;
        }
        func_0204ad38((s32)frame, (s16)cols, (s16)rows, frameTile);
        frame++;
        {
            u16 row = (u16)rows;
            row--;
            if ((u16)rows != 0) {
                u16 fill = frameTile + FRAME_TILES;
                s32 lastCol = cols - 1;
                do {
                    u16* cell;
                    s32 col;
                    frame += MAP_WIDTH;
                    cell = frame;
                    col = lastCol;
                    if (cols > 0) {
                        do {
                            *cell++ = fill;
                        } while (col-- > 0);
                    }
                } while (row-- != 0);
            }
        }
        box.m10 += FRAME_TILES + 1;
    }
    if (messageId != 0) {
        GameContext* textContext;
        u32 background;
        GameContext* ctx;
        if (box.m13 & MSGBOX_CENTRE_X) {
            Msg_MeasureKey((u32)messageId, 0, box.m34);
            box.m00 -= cols / 2;
            box.m1b = cols << 3;
        }
        func_020a1100(&static_cast<GameContext*>(GetGlobalContext())->v80, 2);
        func_020a1108(&static_cast<GameContext*>(GetGlobalContext())->v80, 0x10);
        func_020a0fec(&static_cast<GameContext*>(GetGlobalContext())->v80, &box, (u32)messageId);
        background = data_020d7d2c[box.m17] & 0xf;
        ctx = static_cast<GameContext*>(GetGlobalContext());
        ctx->v80.canvas.funcs->clear(&ctx->v80.canvas, background);
        textContext = static_cast<GameContext*>(GetGlobalContext());
        showMessage((void*)GetGlobalContext(), (u32)messageId, (void*)box.m34, &textContext->v80, box.m24);
    } else {
        if (box.m13 & MSGBOX_CENTRE_X) {
            s16 textCols = (s32)(Msg_MeasureAscii((const char*)data_02103c74.cur, 1) + 7) / 8;
            box.m00 -= (textCols + 1) / 2;
            box.m1b = textCols << 3;
            box.m1c = (box.m16 + 1) << 1;
        }
        func_020a0f24(&static_cast<GameContext*>(GetGlobalContext())->v80, &box);
        func_020a1110(&static_cast<GameContext*>(GetGlobalContext())->v80, static_cast<const char*>(data_02103c74.cur), src->m13 & MSGBOX_CENTRE_X);
    }
    if (box.m12 & MSGBOX_FRAME)
        return ((u32)(u16)cols << 16) | (u16)rows;
    return 0;
}

/* Ent::m1c as the ROM's read-modify-write sequence sees it (LSB-first bitfields). */
struct EntBits {
    u32 pad0 : 14;
    u32 b14 : 2;
    u32 b16 : 4;
    u32 b20 : 4;
    u32 pad24 : 6;
    u32 b30 : 2;
};

// rom: 0x0204c87c func_0204c87c
void func_0204c87c(u8 a, u8 b, u8 c)
{
    Ent* e = (Ent*)Func_0204bcc8();
    if (e == 0)
        return;
    e->m08 = 1;
    e->m09 = 0;
    e->m0a = a;
    EntBits* f = (EntBits*)&e->m1c;
    f->b30 = 2;
    e->m20 = a << 5;
    e->m3c = a | 0x80;
    e->m46 = 2;
    f->b16 = a + 7;
    f->b20 = f->b16;
    f->b14 = 2;
    e->m32 = (b << 4) + 8;
    e->m36 = (c << 4) + 8;
    e->m2a = 4;
    e->m45 = data_0212c828[a];
    func_0204c178(1, (u32*)e);
    En_fxTable[a].ent = e;
}

// rom: 0x0204c950 func_0204c950
void Ent_InitRoomPlayers(S6RoomHeader* a)
{
    u8 buf[8];
    if (g_0212c7c8.m02 != 0 && (g_0212c7c8.m4f & 0x20)) {
        copy8(buf, data_02103e84 + (g_0212c7c8.m4f & 0xf) * 8);
        g_02134954 |= 1;
    } else {
        u8* q = a->spawnTable->spawnList;
        u8* src;
        if (q == 0) {
            src = a->defaultCoords;
        } else {
            u8 cnt = q[0];
            u32 r;
            src = q + 1;
            r = func_0208455c();
            src += (u32)(func_0200db54(r, cnt) >> 32) * 8;
        }
        copy8(buf, src);
        if (g_0212c7c8.m02 == 0) {
            u32 i;
            for (i = 0; i < 4; i++) {
                u32 j = func_0208455c() & 3;
                u8 t = ((u8 (*)[2])buf)[i][0];
                ((u8 (*)[2])buf)[i][0] = ((u8 (*)[2])buf)[j][0];
                ((u8 (*)[2])buf)[j][0] = t;
                t = ((u8 (*)[2])buf)[i][1];
                ((u8 (*)[2])buf)[i][1] = ((u8 (*)[2])buf)[j][1];
                ((u8 (*)[2])buf)[j][1] = t;
            }
        }
    }
    {
        u8* pr = buf;
        u32 n;
        for (n = 0; n < g_0212c7c8.m00; n++) {
            func_0204c87c((u8)n, pr[0], pr[1]);
            En_table[n].ent->m45 = g_0212c7c8.m60[n];
            pr += 2;
        }
    }
    func_02015ac8(buf, g_0212C84C, 8);
    g_0212c648 = (u32)En_fxTable[g_0212c504].ent;
}

}

