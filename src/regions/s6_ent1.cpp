#include "../region.h"

extern "C" void func_0204f7ac(...);

extern "C" void a5_sound(...);

extern "C" unsigned char data_020d7c38[];
extern "C" int WinModeStep(int);
extern "C" int WinModeAdd(int);
extern "C" void WinBlit(...);

extern "C" void func_02049c28(...);
extern "C" void _ZN9SoundData4nop2Ev(...);

extern "C" void func_02049bd8(...);
extern "C" unsigned char g_frameCounter[];


extern "C" void OS_EnableIrqMask(...);
extern "C" void MIi_CpuCopyFast(...);
extern "C" void func_02049bfc(...);
extern "C" void func_02012dc0(...);
extern "C" unsigned char data_0210389c[];
void* Main_AllocAlign(unsigned int size, int align);
void Main_Free(void* p);

extern "C" unsigned char data_020d7c50[];

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);
// Slice 6A -- 0x02049a28-0x0204a5e8, the entity/actor block that owns the 0x94-stride
// per-stage record table at 0x0212CED8/0x0212CEBF and the two 0xE8-byte actor blocks at
// 0x0217D39C / 0x0217D484.
//
// Self-contained by design (recipe §2): every address is a plain extern "C" name, the
// linker is never run.  Literal-pool words carry R_ARM_ABS32 and are masked by the
// verifier, so the data addresses only have to be distinct and plausible; the pool
// *count* and placement are not free, and they follow the order the constants are
// first needed.
#define EXTERN_C_DECL extern "C"

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
typedef int            s32;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

extern "C" {
// --- ROM helpers -----------------------------------------------------------------------
void func_0200eec8(void *ctx);
void func_0200ef08(void *ctx);
void func_02016de0(u32 id, void *fn);   // 0x02016de0 register a handler for id
void func_02016f48(u32 id);             // 0x02016f48 unmask irq id
void func_02012e20(u32 a, u16 b, vu16 *c);
void func_02015b5c(u32 dst, u32 src);   // 0x02015b5c as called from 0x02049c7c (2 args)
void func_02015b5c3(void *dst, u32 src, u32 n);  // 0x02015b5c as called from 0x02049a94 (3 args)
void func_02015a3c(u32 a, u32 b, u32 c, u32 d);
void func_02015af8(void *dst, const void *src, u32 n);
void func_02015b10(u32 a, void *b, u32 c);
void func_020158b0(u32 a);
void func_02029a50(void *p, u32 n);
void func_02029dd8(void);
void func_02029eac(void);
void func_0204a69c(void *a, u32 b);
void func_0204a778(void);
void func_0204a93c(void);
void func_0204ab00(u32 id);
void func_0204ac5c(void);
u32   func_0204b1b0(u32 a);
void func_0204b1b4(u32 a, u32 b);
void func_0204b250(void *a, u32 b, u32 c);
void func_0204be88(void *a);
u32   func_0204c2cc(void *a, u16 b);
void func_0204f694(void);
u32   func_02076fe0(u32 id);
void func_02080ca4(void);
void func_02082aa8(void);
void func_02082c64(void);
u32   func_02085f98(void *a, u32 b, u32 c);
void func_0208ab14(void *a);
u32   func_0208d5d4(void);
u32   func_0208da4c(void);
u32   func_0208de54(void);
u32   func_0209aa58(void);
u32   func_0204a87c(u32 id);
void  func_02049dac(void *self);
}

// --- data ------------------------------------------------------------------------------
extern "C" {
extern u8 g_020D7C50[];
extern u8 g_02103C00[];   // secondary d0 state table
extern u8 g_02103C18[];   // primary d0 state table
extern u8 g_0212C4C8[];
extern u8 g_0212C4E0[];
extern u8 g_0212C594[];
extern u8 g_0212C59C[];
extern u8 g_0212CEBF[];   // per-stage flag bytes, stride 0x94
extern u8 g_0212CED8[];   // per-stage record pointers, stride 0x94
extern u8 g_0212CEDC[];   // per-stage "this" pointers, stride 0x94
extern u8 g_021348F4[];   // 2 bytes: pending transfer flags
extern u8 g_021371A0[];
extern u8 g_0213CFA0[];   // 0x2000-byte source blocks
extern u8 g_02158FA0[];
extern u8 g_0216EFBC[];   // shared owner block
extern u8 g_0216EFE0[];
extern u8 g_0216EFF0[];
extern u8 g_0216F000[];
extern u8 g_0216F010[];
extern u8 g_0217D350[];
extern u8 g_0217D358[];
extern u8 g_0217D36C[];
extern u8 g_0217D384[];
extern u8 g_0217D39C[];
extern u8 g_0217D3A8[];
extern u8 g_0217D3C0[];
extern u8 g_0217D484[];
extern u8 g_0217D490[];
extern u8 g_0217D4A8[];
}
extern "C" u8 g_thunk_02049C28[];   // 0x02049C28 tail thunk
extern "C" u8 g_upd_02049A94[];     // 0x02049A94
extern "C" u8 g_upd_02049BD8[];     // 0x02049BD8

// --- table element types: the stride must live in the type, both ways (COGen §13t) -----
typedef struct { u32 ptr; u8 pad[0x90]; } Rec94;   // sizeof == 0x94
typedef struct { u8 flags; u8 pad[0x93]; } Flag94;  // sizeof == 0x94

// Store through a volatile-qualified lvalue: pins the schedule of neighbouring
// independent stores, which is the difference between the ROM's grouped tail
// (all values materialised, then all four stores) and mwcc's own.
#define SB(p, val) (*(volatile u8 *)(p) = (u8)(val))

// the packed selector word at +0x1c of the 0x94-byte staged record
typedef struct {
    u32 sel0 : 2;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 2;
    u32 sel6 : 2;
    u32 b8 : 6;
    u32 sel14 : 2;
    u32 sel16 : 4;
    u32 b20 : 10;
    u32 sel30 : 2;
} Sel1C;
typedef struct {
    u8 pad0[0x0a];
    u8 f0a;
    u8 pad0b[0x14 - 0x0b];
    u8 f14;
    u8 pad15[2];
    u8 f17;
    u8 pad18[3];
    u8 f1b;
    Sel1C f1c;
    u8 f20;
    u8 f21;
    u8 pad22[7];
    u8 f29;
    u8 f2a;
    u8 pad2b[4];
    u8 f2f;
} Act94;
typedef struct { Act94* tmpl; Act94* inst; u8 pad[0x8c]; } Slot94;   // sizeof == 0x94
extern "C" Slot94 En_fxTable[];
extern "C" void Ent_Free(void* p);
extern "C" void L_0208ab14(void* a, void* b);
extern "C" void L_02085f98(void* a, u32 b, u32 c);
extern "C" void Func_020857c8(void* a);
extern "C" void* data_02103be8[];
extern "C" u8 data_0212cebf[];   // per-stage flag bytes, stride 0x94
extern "C" Slot94 data_0212cedc[];   // per-stage "this" pointers, stride 0x94
typedef u32 (*StateFn)(void);
// the unit's .data: the two d0 state-function tables (defined at the end of the file)
extern "C" StateFn data_02103c00[6];   // secondary
extern "C" StateFn data_02103c18[7];   // primary

// forward declarations for asm bodies that call ahead
extern "C" void func_02049a94(void);

// rom: 0x02049a28 func_02049a28   install the three VBlank handlers, enable IME and the
//                                DISPSTAT VBlank irq, then hand over to func_02012e20
extern "C" void func_02049a28(void)
{
    vu16 *ime;
    func_02016de0(0x80, (void *)func_02049c28);
    func_02016de0(1, (void *)func_02049a94);
    func_02016de0(4, (void *)func_02049bd8);
    OS_EnableIrqMask(5);
    ime = (vu16 *)0x04000208;
    vu16 *h = (vu16 *)0x04000004;
    u16 v;
    (void)*ime;
    *ime = 1;
    v = *h | 0x20;
    *h = v;
    func_02012e20(1, v, h);
}

// rom: 0x02049a94 func_02049a94   per-frame screen update
extern "C" u8 data_0212c4e0[], data_0212c4c8[], data_021348f4[], data_0213cfa0[], data_0212c59c[];
extern "C" u16 *data_02158fa0;
extern "C" u8 SDK_AUTOLOAD_DTCM_START[];
extern "C" void func_02049a94(void)
{
    u8 buf[0x1c];
    func_0200eec8(buf);
    func_0204f694();
    _ZN9SoundData4nop2Ev();
    if (*(u16 *)(g_frameCounter + 2) == 0 && data_0212c4e0[0] != 0) {
        s32 i = data_0212c4c8[0] ^ 1;
        if (data_021348f4[i] != 0) {
            data_021348f4[i] = 0;
            MIi_CpuCopyFast(data_0213cfa0 + (i << 13), ((*data_02158fa0 & 0x1f00) << 3) + 0x06000000, 0x2000);
        }
        func_02082c64();
        func_02082aa8();
        func_02080ca4();
        func_02029dd8();
        func_02029eac();
        data_0212c4e0[0] = 0;
    }
    func_0209aa58();
    if (data_0212c59c[0] != 0) {
        func_020158b0(0);
        func_02015a3c(0, *(u32 *)(data_0212c59c + 4), *(u32 *)(data_0212c59c + 8), 2);
    }
    {
        vu16 *ime = (vu16 *)0x04000208;
        (void)*ime;
        *ime = 0;
        vu32 *check = (vu32 *)SDK_AUTOLOAD_DTCM_START;
        u32 pending = check[0x3ff8 / 4];
        check[0x3ff8 / 4] = pending | 1;
        (void)*ime;
        *ime = 1;
        func_0200ef08(buf);
        while (*(vu16 *)((u32)ime + 0x78) & 0x8000)
            ;
    }
}
// rom: 0x02049bd8 Calls_fn_02016f48
extern "C" unsigned char data_0212c67c[];
extern "C" void Calls_fn_02016f48(void)
{
    OS_EnableIrqMask(5);
    *(void**)(data_0212c67c + 8) = (void*)func_02049bfc;
}

// rom: 0x02049bfc Calls_fn_02012dc0
extern "C" void Calls_fn_02012dc0(void)
{
    OS_EnableIrqMask(5);
    func_02012dc0(0);
    *(void**)(data_0212c67c + 8) = (void*)Calls_fn_02016f48;
}

// rom: 0x02049c28 Tail_fn_0204f7ac
extern "C" void Tail_fn_0204f7ac(void)
{
    func_0204f7ac();
}

// rom: 0x02049c34 Calls_fn_0208e164
extern "C" void Calls_fn_0208e164(void)
{
    *(void**)(data_0210389c + 4) = Main_AllocAlign(0x20000, 0x20);
}

// rom: 0x02049c54 Calls_fn_0208e188
extern "C" void Calls_fn_0208e188(void)
{
    void** d = (void**)data_0210389c;
    void* p = d[1];
    if (p) {
        Main_Free(p);
        d[1] = 0;
    }
}

// rom: 0x02049c7c func_02049c7c   blit a block out of the 0x0210389c buffer
extern "C" void func_02049c7c(s32 a, s32 b, u32 n)
{
    MIi_CpuCopyFast(*(u8**)(data_0210389c + 4) + b, a + 0x4000 + 0x06000000, n);
}

// rom: 0x02049ca0 IndirectCall_fn_020857c8_02049ca0
extern "C" void IndirectCall_fn_020857c8_02049ca0(u8 *a)
{
    if (*(u8 *)REGW(0x212c4b8, 0x212c498, 0x212c578) == 0)
        ((void (**)(u8 *))data_02103be8)[a[0x14]](a);
    Func_020857c8(a);
}

// rom: 0x02049cdc func_02049cdc   register `self` in the per-stage tables for its slot
extern "C" void func_02049cdc(void *p)
{
    Act94 *self = (Act94 *)p;
    Act94 *rec = En_fxTable[self->f0a].tmpl;
    En_fxTable[self->f0a].inst = self;
    self->f1c.sel0 = 1;
    self->f14 = self->f14 + 1;
    self->f1c.sel16 = 4;
    self->f1b = 20;
    self->f17 = 8;
    self->f2a = rec->f2a & 0x0eu;
    self->f1c.sel14 = rec->f1c.sel14;
    self->f1c.sel30 = rec->f1c.sel30;
    self->f20 = rec->f20;
    self->f1c.sel6 = rec->f1c.sel6;
    L_0208ab14(self, rec);
    func_02049dac(self);
}

// rom: 0x02049dac func_02049dac   per-frame tick of the staged record
extern "C" void func_02049dac(void *p)
{
    Act94 *self = (Act94 *)p;
    u32 off = self->f0a * 0x94;
    u8 fl = *(u8 *)(data_0212cebf + off);
    Act94 *rec = *(Act94 **)((u8 *)En_fxTable + off);
    u8 t;
    if (fl & 2)
        *(u32 *)&self->f1c = (*(u32 *)&self->f1c & ~0xF0000u) | 0x10000u;
    else
        *(u32 *)&self->f1c = *(u32 *)&self->f1c & ~0xF0000u;
    t = self->f17;
    self->f17 = t - 1;
    if (t == 0) {
        self->f17 = 8;
        L_02085f98(rec, 0x4f, 8);
    }
    off = self->f0a * 0x94;
    fl = *(u8 *)(data_0212cebf + off);
    if (fl & 1) {
        self->f1c.b2 = rec->f1c.b2;
        self->f1c.b3 = rec->f1c.b3;
        self->f21 = rec->f21 - 0x7b;
        self->f29 = rec->f29;
        self->f2f = rec->f2f;
    } else {
        *(u32 *)((u8 *)data_0212cedc + off) = 0;
        Ent_Free(self);
    }
}

// rom: 0x02049ea8 func_02049ea8
extern "C" void func_02049ea8(void)
{ }

// rom: 0x02049eac func_02049eac
extern "C" void func_02049eac(void)
{ }

// rom: 0x02049eb0 func_02049eb0
extern "C" void func_02049eb0(void)
{ }

// rom: 0x02049eb4 func_02049eb4
extern "C" void func_02049eb4(void)
{ }

// rom: 0x02049eb8 func_02049eb8   raise the screen-3 flag byte's high bit when its low 7 bits are set
extern "C" void func_02049eb8(void) {
    u8 v = *(u8 *)g_0217D384 & 0x7f;
    if (v)
        *(u8 *)g_0217D384 = 0x87;
}

// rom: 0x02049ed8 func_02049ed8   drop bit 15 of the stage-1 control block's u16 at +6, then arm the stage-3 actor block
extern "C" void func_02049ed8(void)
{
    u16 f = *(u16 *)(g_0217D36C + 6);
    if (f & 0x8000)
        *(u16 *)(g_0217D36C + 6) = f & 0x7fff;
    g_0217D484[0xe7] = 1;
}
// rom: 0x02049f0c Calls_fn_02015af8
extern "C" void Calls_fn_02015af8(u16 v)
{
    u8* p = g_0217D384;
    func_02015af8(data_020d7c38, p, 0x18);
    *(u16*)(p + 6) = v;
}

// rom: 0x02049f38 func_02049f38   pick the timer slot matching `v` and program the screen bar
typedef struct { u16 v[8]; } U16x8;
typedef struct { u8 f0; u8 f1; u8 lo : 4; u8 hi : 2; u8 rest : 2; u8 f3; u16 f4; u16 f6; u8 pad[0x10]; } Bar36C;
extern "C" Bar36C data_0217d36c;
extern "C" void func_02049f38(u16 v)
{
    U16x8 t = *(U16x8*)data_020d7c50;
    s32 found = 0;
    GetGlobalContext();
    if (((s32(*)(void))_Z11Game_IsBusyv)() == 0) {
        for (u32 i = 0; i < 8; i++) {
            if (v == t.v[i]) {
                v = (u16)(v + 500);
                found = 1;
                break;
            }
        }
    }
    if (data_0217d36c.f6 & 0x8000)
        return;
    func_02029a50(&data_0217d36c, 0x18);
    data_0217d36c.f0 = 1;
    data_0217d36c.f6 = v;
    data_0217d36c.lo = 3;
    v &= 0x7fff;
    if (found)
        v = (u16)(v - 500);
    data_0217d36c.hi = (u8)((v - 1000) / 100);
}
// rom: 0x0204a048 Heap_Commit   per the mm5_a_names proposal: build the six actor blocks
extern "C" void Heap_Commit(void) {
    func_02029a50(g_0217D384, 24);
    func_02029a50(g_0217D39C, 0xe8);
    func_02029a50(g_0216EFE0, 16);
    func_02029a50(g_0216EFF0, 16);
    func_02029a50(g_0217D350, 4);
    g_0216EFBC[0] = 0;
}

// rom: 0x0204a0b4 func_0204a0b4   the mirror-image commit (clears byte 1 instead of byte 0)
extern "C" void func_0204a0b4(void) {
    func_02029a50(g_0217D36C, 24);
    func_02029a50(g_0217D484, 0xe8);
    func_02029a50(g_0216F000, 16);
    func_02029a50(g_0216F010, 16);
    g_0216EFBC[1] = 0;
}

// rom: 0x0204a110 func_0204a110   the top-level step: run the d0 state chain, tick the
//                                countdown / fade, then the three sub-steps
typedef struct { u8 pad[0xc]; u8 f0c; u8 pad2[0xd0 - 0xd]; u8 fd0; u8 fd1; u8 fd2; u8 pad3[0xe0 - 0xd3]; u8 fe0; u8 pad4[7]; } BlkE8;
extern "C" BlkE8 data_0217d484, g_0217d39c;
extern "C" void func_0204a110(void)
{
    if (g_0217D36C[0] == 1) {
        g_0217D36C[0] = 0;
        data_0217d484.fd0 = 1;
    }
    switch (g_0217D384[0]) {
    case 1:
        g_0217d39c.fe0 = 0;
        g_0217d39c.fd0 = 1;
        g_0216EFBC[0] = (u8)((g_0216EFBC[0] + 1) | 0x80);
        break;
    case 0x87:
        if (g_0217d39c.f0c <= 1)
            g_0217d39c.fd0 = 5;
        else if (g_0217d39c.f0c <= 6)
            g_0217d39c.fd0 = 4;
        break;
    }
    while (data_02103c18[data_0217d484.fd0]())
        ;
    if (g_0217d39c.fd2) {
        g_0217d39c.fd2--;
    } else if (g_0217d39c.fe0) {
        g_0217d39c.fe0 = 0;
        func_0204b250(&g_0217d39c, 2, 0);
    } else {
        while (data_02103c00[g_0217d39c.fd0]())
            ;
    }
    func_0204a778();
    func_0204a93c();
    func_0204ac5c();
}
// rom: 0x0204a23c Tiny_14_0204a23c
extern "C" u32 Tiny_14_0204a23c(void)
{
    g_0217D39C[0xe3] = 0;
    return 0;
}
// rom: 0x0204a250 Init_0204a250
extern "C" int Init_0204a250(void)
{ return 0; }

// rom: 0x0204a258 func_0204a258   vtable slot 0 of the class at 0x0211ED78: build actor slot 1
extern "C" u32 func_0204a258(void) {
    u8 *a = g_0217D39C;
    u8 v;
    u8 one = 1;
    u8 two = 2;
    u32 sel, fl;
    func_02029a50(g_0216EFE0, 16);
    func_02029a50(g_0217D358, 20);
    func_02029a50(a, 0xe8);
    func_02015af8(g_0217D384, g_0217D3A8, 24);
    *(u8 *)(a + 0x0e) = (*(u8 *)(a + 0x0e) & ~0xfu) | 1u;
    func_0204c2cc(g_0217D3C0, *(u16 *)(a + 0x12));
    v = g_0216EFBC[0];
    SB(g_0216EFBC + 0x2c, v);
    SB(g_0216EFBC + 0x24, v);
    SB(a + 0x25, one);
    SB(a + 0xd0, two);
    sel = *(u8 *)(a + 0x0e);
    func_0204b1b4((u32)a, (sel << 26) >> 30);
    func_0204ab00(1);
    *(u32 *)(a + 0x00) = func_0208da4c() + 0x108;
    *(u32 *)(a + 0x04) = func_0208da4c() + 0x44;
    func_0204a69c(a, 0x71);
    fl = *(u32 *)(g_0216EFBC + 4);
    if (!(fl & 1)) {
        *(u32 *)(g_0216EFBC + 0x0c) = REGW(0x0211ED80, 0x0211ED60, 0x0211EE40);
        *(u32 *)(g_0216EFBC + 0x10) = 0;
        *(u32 *)(g_0216EFBC + 0x14) = 0;
        *(u32 *)(g_0216EFBC + 4) = fl | 1u;
    }
    *(u32 *)(a + 8) = REGW(0x0216EFC8, 0x0216EFA8, 0x0216F088);
    *(u32 *)(REGW(0x0216EFC8, 0x0216EFA8, 0x0216F088) + 4) = (u32)a;
    return 1;
}

// rom: 0x0204a370 func_0204a370   vtable slot 1 of the class at 0x0211ED78: build actor slot 2
extern "C" u32 func_0204a370(void) {
    u8 *a = g_0217D484;
    u32 m = 0x7fff;
    u32 s, t, sel, fl;
    func_02029a50(g_0216F000, 16);
    func_02029a50(a, 0xe8);
    func_02015af8(g_0217D36C, g_0217D490, 24);
    *(u8 *)(a + 0x0e) = (*(u8 *)(a + 0x0e) & ~0xfu) | 1u;
    { u16 *q = (u16 *)a; q[9] &= m; }
    func_0204c2cc(g_0217D4A8, *(u16 *)(a + 0x12));
    { u32 fp = (u32)(g_021371A0) + 0x1080; func_02015b10(m - 0x8000, (void *)fp, 0x500); }
    func_0204b1b0(2);
    s = func_02076fe0(0x79);
    t = *(u8 *)(a + 0x10);
    t = (t & ~0x1fu) | 0x18u;
    *(u8 *)(a + 0x10) = (u8)t;
    *(u8 *)(a + 0x2a) = 0xa0;
    *(u8 *)(a + 0x25) = 2;
    *(u8 *)(a + 0xd0) = 2;
    sel = *(u8 *)(a + 0x0e);
    func_0204b1b4((u32)a, (sel << 26) >> 30);
    *(u32 *)(a + 0x00) = func_0208da4c() + 0x144;
    *(u32 *)(a + 0x04) = func_0208da4c() + 0x180;
    func_0204a69c(a, 0x71);
    fl = *(u32 *)(g_0216EFBC + 8);
    if (!(fl & 1)) {
        *(u32 *)(g_0216EFBC + 0x18) = REGW(0x0211ED80, 0x0211ED60, 0x0211EE40);
        *(u32 *)(g_0216EFBC + 0x1c) = 0;
        *(u32 *)(g_0216EFBC + 0x20) = 0;
        *(u32 *)(g_0216EFBC + 8) = fl | 1u;
    }
    *(u32 *)(a + 8) = REGW(0x0216EFD4, 0x0216EFB4, 0x0216F094);
    *(u32 *)(REGW(0x0216EFD4, 0x0216EFB4, 0x0216F094) + 4) = (u32)a;
    return 0;
}

// rom: 0x0204a4b4 Calls_fn_0204ab00
extern "C" u32 Calls_fn_0204ab00(void)
{
    if (g_0217D39C[0xe3] != 1) {
        g_0217D39C[0xe3] = 1;
        a5_sound(0x43);
    }
    WinBlit(2);
    if (WinModeStep(1))
        g_0217D39C[0xd0] = 3;
    return 0;
}
// rom: 0x0204a504 Calls_fn_0204a87c_0204a504
extern "C" u32 Calls_fn_0204a87c_0204a504(void)
{
    if (WinModeAdd(-1))
        g_0217D484[0xd0] = 3;
    return 0;
}
// rom: 0x0204a52c Calls_fn_0204ab00_0204a52c
extern "C" u32 Calls_fn_0204ab00_0204a52c(void)
{
    s32 n;
    if (g_0217D39C[0xe3] != 3) {
        g_0217D39C[0xe3] = 3;
        g_0217D39C[0xaf] = 0;
        g_0217D39C[0xae] = 0;
        g_0217D39C[0xad] = 0;
        g_0217D39C[0xac] = 0;
        a5_sound(0x44);
    }
    n = 7;
    WinBlit(n);
    if (WinModeStep(n - 8))
        g_0217D39C[0xd0] = 5;
    return 0;
}
// rom: 0x0204a594 Calls_fn_0204a87c
extern "C" u32 Calls_fn_0204a87c(void)
{
    if (WinModeAdd(1))
        g_0217D484[0xd0] = 5;
    return 0;
}
// rom: 0x0204a5bc Calls_fn_0204ab00_0204a5bc
extern "C" u32 Calls_fn_0204ab00_0204a5bc(void)
{
    u32 z = 0;
    WinBlit(z);
    g_0217D39C[0xe3] = 4;
    g_0217D39C[0xd0] = z;
    return z;
}
// rom: 0x0204a5e8 func_0204a5e8   drop actor 0 out of the world
extern "C" u32 func_0204a5e8(void) {
    u32 z = 0;
    func_0204a87c(z);
    g_0217D484[0xd0] = z;
    g_0217D36C[0] = z;
    g_0217D484[0x0c] = z;
    return z;
}

// --- .data: 0x02103c00..0x02103c34 ------------------------------------------------------------
// The d0 state chains func_0204a110 walks.  Three entries lie past the unit's end, in the
// neighbouring code at 0x0204a61c..0x0204a69c.
extern "C" u32 func_0204a61c(void);
extern "C" u32 func_0204a624(void);
extern "C" u32 func_0204a658(void);
// rom: 0x02103c00 (.data) data_02103c00
extern "C" StateFn data_02103c00[6] = {
    (StateFn)Tiny_14_0204a23c, func_0204a258, (StateFn)Calls_fn_0204ab00, func_0204a658,
    (StateFn)Calls_fn_0204ab00_0204a52c, (StateFn)Calls_fn_0204ab00_0204a5bc,
};
// rom: 0x02103c18 (.data) data_02103c18
extern "C" StateFn data_02103c18[7] = {
    (StateFn)Init_0204a250, func_0204a370, (StateFn)Calls_fn_0204a87c_0204a504, func_0204a624,
    (StateFn)Calls_fn_0204a87c, func_0204a5e8, func_0204a61c,
};
