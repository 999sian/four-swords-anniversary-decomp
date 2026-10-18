#include "../region.h"

// 0x020a2380-0x020a3a60 (w3_b20a0): the Cls_0211edd8 empty virtuals, the MsgParser
// (Cls_0211ee28) ctor/dtors and parse loop, the list-item slot setup, and the head of the
// NitroSDK CARD library.  Every definition has C linkage under its dsd name, because the
// delinked callers and vtables link against that name.
#define EXTERN_C_DECL extern "C"

typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef int (*PFn)(void *);

struct Cursor {
    int enc;
    union { int ptr; u16* ptr16; };
    union { int len; u32 lenU; };
};
struct MsgParser { void* vptr; u8 active, error, busy, stop; u8 nested; u8 pad9[3]; Cursor cursor; };
struct ParserProvider {
    virtual void begin(MsgParser*, const Cursor*);
    virtual void end(u8, u8);
    virtual void text(const Cursor*);
    virtual void vf03();
    virtual void vf04(u32); virtual void vf05(u32); virtual void vf06();
    virtual void vf07(u32); virtual void vf08();
    virtual void vf09(u32); virtual void vf10(u32); virtual void vf11(u32);
    virtual void vf12(u32); virtual void vf13(u32); virtual void vf14(u32);
    virtual void vf15(u32, const Cursor*, const Cursor*);
    virtual void vf16(); virtual void vf17(); virtual void vf18(u32); virtual void vf19(u32);
    virtual void vf20(const Cursor*); virtual void vf21(); virtual void vf22();
};
struct ParserArgs { u32 value; Cursor text; u32 pad16; Cursor second; u32 pad32; Cursor third; u32 pad48; Cursor fourth; };
struct ListItem { virtual void vf0(); char pad[100]; };
struct ListWork { int count, selection, mode; ListItem* items; };
struct Prov { virtual int vf0(Cursor *c, int id, int arg); };
struct Gs { int pad0; Prov *prov; int f8; char *f12; };
struct Obj { char pad[0x50]; int slots[4]; u8 pad60[0x38]; u32 limitLo; u32 limitHi; };
// 52-byte entry of the table hung off Tbl+0x450.
struct Ent { int id; int kind; int f8; int f12, f16, f20, f24, f28, f32; short s36, s38; int f40, f44, f48; };
struct Tbl {
    char pad0[4]; char a4[8]; char a12[8]; char a20[8]; char a28[8]; char pad2[32];
    int f68, f72; char pad3[1104 - 76]; Ent *ents;
};
struct Dst { char pad[92]; short s92, s94; };
// selector-row flags
struct Out { u32 a:1, b:1, c:2, d:1, e:1, f:1, g:1, h:1, i:2, j:2, k:2; int pad; int f8, f12; u32 f16; };
struct SrcA { char pad[36]; u32 c:2, d:1, e:1, f:1, g:1, h:1, i:2, j:2, k:2, m:10; int f40, f44, f48; };
struct SrcB { u32 flags; u8 pad4; u8 b5; u16 h6; char pad8[16]; int f24; char pad2[52]; };
struct Sel { char pad[4]; u8 idx; };
// status block
struct Sub { char pad[50]; short s50, pad52, s54; };
struct EntB { char pad[40]; Sub *sub; char pad2[148 - 44]; };
struct Pair { int a, b; };
struct Out2 {
    int f0, f4, f8, f12, f16, f20, f24, f28;
    int arr32[4];
    Pair p[4];
    int arr80[4];
    int f96, f100;
};
struct Flags { u8 pad[0x3e]; u8 a:2, b:2, c:2; };
struct G {
    u8 n0, pad1[2], b3, b4, pad5[2], b7; char pad8[20]; u32 w28; char pad32[72]; u8 b104; char pad105[23]; short s128, s130;
};
struct CardSyncReq {
    u8    event[12];
    u8    alarm[0x28];
    PFn   cb;
    void* arg;
    u32   pad3c;
};
struct CardWork {
    u32 pad00;
    u32 initialized;
    u32 prio;
    u32 f0c;
    u32 f10;
    union {
        u32 owner;
        int ownerS;
    };
    u32 lockDepth;
    u8  waitQueue[8];
    u32 target;
    u8  thread[0xc0];
    u8  stack[0x400];
    u32 pad4e8;
    u32 f4ec;
    u32 f4f0;
    u32 f4f4;
    u32 f4f8;
    u32 f4fc;
    u32 f500;
    u32 f504;
    u32 f508;
    u32 f50c;
};
extern "C" {
// this unit, in ROM order
void Cls_0211edd8_vf16(void);
void Cls_0211edd8_vf15(void);
void Cls_0211edd8_vf14(void);
void Cls_0211edd8_vf13(void);
void Cls_0211edd8_vf12(void);
void Cls_0211edd8_vf11(void);
void Cls_0211edd8_vf10(void);
void Cls_0211edd8_vf09(void);
void Cls_0211edd8_vf08(void);
void Cls_0211edd8_vf07(void);
void Cls_0211edd8_vf06(void);
void Cls_0211edd8_vf05(void);
void Cls_0211edd8_vf04(void);
void Cls_0211edd8_vf03(void);
void Cls_0211edd8_vf02(void);
void* Cls_0211ee28__ct(void* self);
void* Cls_0211ee28__dt1(void* self);
void* Cls_0211ee28__dt2(void* self);
void func_020a25f8(u8* self);
void func_020a260c(void* self);
void func_020a2634(u8*, ParserProvider*);
void func_020a2978(u8* self, unsigned int kind, u32* out);
u32 func_020a29e8(u8 *self);
void func_020a2a2c(u8* self, void* out);
int func_020a2b14(const struct MsgSetup* self, int language, Prov* provider);
void func_020a2d30(void);
void* Cls_0212497c__dt1(void* self);
int func_020a2df4(int idx, int *arr);
char* func_020a2efc(int index);
int func_020a2f1c(int idx, Dst *d, Tbl *t, int p);
int func_020a3134(int id);
void* Cls_0212497c__dt2(void* self);
void func_020a3188(void);
void func_020a31ac(int idx, Out *o);
void func_020a3570(Out2 *o);
void func_020a3778(unsigned int value);
unsigned int func_020a3788(void);
void func_020a3798(void *p);
int func_020a37f0(u16* id);
void func_020a380c(void);
unsigned int func_020a3900(void);
void func_020a3910(void);
void func_020a3928(unsigned int value);
u32 func_020a3938(void);
u32 func_020a3944(void);
u32 func_020a3950(void);
void func_020a395c(u16 id, ...);
void func_020a39cc(u32 x);
void func_020a39e8(u32 owner, u32 target);

// C callees and data under their dsd names; unnamed bss uses the lcf_aliases.txt g_<addr> names
extern Gs g_0217d56c;
extern Obj g_0217d594;
extern Tbl *data_02124970;
extern SrcA g_stageSlots[];
extern SrcB Slot50_table[];
extern Sel g_02171df8;
extern u8 g_0212c504;
extern G g_0212c7c8;
extern Flags *g_0212c53c;
extern EntB En_table[];
extern u8 g_0212c830[];
extern int data_020de6c4[];
void _ZN6CursorC2Ev(Cursor *c);
int func_020a51c8(Obj *o, void *dst, Cursor *c);
int func_020a5138(Obj *o, void *dst, int id, int arg);
int func_020a4cc4(Dst *, int, int, int, int, int, int, int, int, int, int, int, int, void *);
int ListItem_Configure(Dst *, int, int, int, int, int, int, int, int, int, void *);
void func_020a4f30(Dst *, int, int);
void func_020a4f3c(Dst *, int);
void MI_CpuFill8(void *dst, int value, int size);
void *GetGlobalContext(void);
int _Z11Game_IsBusyv(void *ctx);
int GetWirelessSession(void);
int Game_MgrCheck(void);
int func_020922d0(int);
int _Z9Panel_Geti(int);
u8 *WmManager_instance(void);
int func_0209eb58(char *, int);
void OS_SignalEvent(void *, int);
void func_02019434(void *, int, int, void *, void *);

// asm callees and pool symbols
extern char data_0211ee30[];
extern char data_02124974[];
extern char data_02124984[];
extern int data_020de674[];
extern u8 data_0217dae0[]; // CARD common state
extern u32 data_0217e004;
void _ZdaPv(void*);
void _ZN6Cursor3setEP8EncodingPKci(Cursor*, int, int, int);
int _ZN6Cursor4peekEPi(Cursor*, int*);
int _ZN6Cursor4nextEPi(Cursor*, int*);
int _Z16getUtf16Encodingv(void);
void _Z10Main_Allocj(...);
void _Z9Main_FreePv(...);
void Cls_0212497c__ct(...);
void Cls_02124994_vf00(...);
void func_0200c868(...);
void func_02015d0c(...);
void func_02017348(...);
int func_02017364(...);
void func_02017a5c(...);
int func_020197d8(...);
void func_02019420(...);
u32 func_02019704(...);
void func_02019718(...);
void func_02019dd4(...);
void func_02019e94(...);
void OS_InitEvent(...);
void OS_CreateThread(...);
void OS_WakeupThreadDirect(...);
void func_020a3a60(...);
void func_020a3b74(...);
void func_020a3b9c(...);
void func_020a3ccc(...);
void func_020a4634(...);
void func_020a46d4(...);
void func_020a48e4(...);
void func_020a4904(...);
void func_020a4928(...);
void func_020a4e8c(void*);
void func_020a4ff0(...);
void func_020a507c(...);
void func_020a510c(...);
void func_020a5114(...);
void func_020a511c(...);
}

// rom: 0x020a2380 Cls_0211edd8_vf16
void Cls_0211edd8_vf16(void) {}
// rom: 0x020a2384 Cls_0211edd8_vf15
void Cls_0211edd8_vf15(void) {}
// rom: 0x020a2388 Cls_0211edd8_vf14
void Cls_0211edd8_vf14(void) {}
// rom: 0x020a238c Cls_0211edd8_vf13
void Cls_0211edd8_vf13(void) {}
// rom: 0x020a2390 Cls_0211edd8_vf12
void Cls_0211edd8_vf12(void) {}
// rom: 0x020a2394 Cls_0211edd8_vf11
void Cls_0211edd8_vf11(void) {}
// rom: 0x020a2398 Cls_0211edd8_vf10
void Cls_0211edd8_vf10(void) {}
// rom: 0x020a239c Cls_0211edd8_vf09
void Cls_0211edd8_vf09(void) {}
// rom: 0x020a23a0 Cls_0211edd8_vf08
void Cls_0211edd8_vf08(void) {}
// rom: 0x020a23a4 Cls_0211edd8_vf07
void Cls_0211edd8_vf07(void) {}
// rom: 0x020a23a8 Cls_0211edd8_vf06
void Cls_0211edd8_vf06(void) {}
// rom: 0x020a23ac Cls_0211edd8_vf05
void Cls_0211edd8_vf05(void) {}
// rom: 0x020a23b0 Cls_0211edd8_vf04
void Cls_0211edd8_vf04(void) {}
// rom: 0x020a23b4 Cls_0211edd8_vf03
void Cls_0211edd8_vf03(void) {}
// rom: 0x020a23b8 Cls_0211edd8_vf02
void Cls_0211edd8_vf02(void) {}

// rom: 0x020a23bc Cls_0211ee28__ct
void* Cls_0211ee28__ct(void* self)
{
    ((MsgParser*)self)->vptr = data_0211ee30;
    _ZN6CursorC2Ev(&((MsgParser*)self)->cursor);
    func_020a260c(self);
    return self;
}

// rom: 0x020a23e8 Cls_0211ee28__dt1
void* Cls_0211ee28__dt1(void* self)
{
    // Restore the parser vptr before clearing its flags and Cursor state.
    *(void***)self = (void**)data_0211ee30;
    func_020a260c(self);
    return self;
}

// rom: 0x020a2408 Cls_0211ee28__dt2
void* Cls_0211ee28__dt2(void* self)
{
    *(void***)self = (void**)data_0211ee30;
    func_020a260c(self);
    _ZdaPv(self);
    return self;
}

// MsgParser::parse: runs the text at `src` through `provider`; plain-text runs go to provider->text(),
// 0x7f command bytes are decoded by func_020a2634.  Returns the bytes consumed (0 on error).
// opt_scalarize off: the ROM keeps the saved start cursor and the pending text span in the frame.
#pragma opt_scalarize off
// rom: 0x020a2430 func_020a2430
extern "C" int func_020a2430(MsgParser* self, const Cursor* src, ParserProvider* provider)
{
    int consumed;
    Cursor start;
    Cursor text;
    if (self->busy || !src || !provider)
        return 0;
    func_020a260c(self);
    self->cursor.ptr = src->ptr;
    start.ptr = src->ptr;
    self->busy = 1;
    self->cursor.len = src->len;
    start.len = src->len;
    self->cursor.enc = src->enc;
    _ZN6Cursor3setEP8EncodingPKci(&text, src->enc, 0, 0);
    provider->begin(self, src);
    while (!self->active && !self->stop && self->cursor.len != 0) {
        int c = _ZN6Cursor4peekEPi(&self->cursor, &consumed);
        if (c == 0)
            break;
        if (c == 0x7f) {
            self->cursor.ptr += consumed;
            self->cursor.len -= consumed;
            if (text.ptr != 0 && text.len != 0) {
                provider->text(&text);
                text.ptr = 0;
                text.len = 0;
            }
            func_020a2634((u8*)self, provider);
            if (self->error)
                break;
        } else {
            if (text.ptr == 0) {
                text.ptr = self->cursor.ptr;
                text.len = 0;
            }
            self->cursor.ptr += consumed;
            self->cursor.len -= consumed;
            text.len += consumed;
        }
    }
    provider->end(self->error, self->stop);
    int result = self->cursor.ptr - start.ptr;
    if (self->error)
        result = 0;
    func_020a260c(self);
    return result;
}
#pragma opt_scalarize reset

// rom: 0x020a25f8 func_020a25f8
void func_020a25f8(u8* self)
{
    MsgParser* p = (MsgParser*)self;
    if (p->busy) p->stop = 1;
}

// rom: 0x020a260c func_020a260c
void func_020a260c(void* self)
{
    MsgParser* p = (MsgParser*)self;
    p->active = 0; p->error = 0; p->busy = 0; p->stop = 0; p->nested = 0;
    p->cursor.enc = 0; p->cursor.ptr = 0; p->cursor.len = 0;
}

// rom: 0x020a2634 func_020a2634
void func_020a2634(u8* opaque, ParserProvider* provider)
{
    // Decode one aligned command and deliver it through the parser provider vtable.
    MsgParser* self = (MsgParser*)opaque;
    ParserArgs args;
    _ZN6CursorC2Ev(&args.text);
    _ZN6CursorC2Ev(&args.second);
    _ZN6CursorC2Ev(&args.third);
    _ZN6CursorC2Ev(&args.fourth);
    if (self->cursor.ptr & 1) ++self->cursor.ptr;
    u32 code = func_020a29e8(opaque);
    if (self->error) return;
    int kind;
    if (code >= 20) kind = -1;
    else kind = data_020de674[code];
    func_020a2978(opaque, kind, &args.value);
    if (self->error) return;
    switch (code) {
    case 0: self->active = 1; return;
    case 1:
        if (self->nested) { self->error = 1; return; }
        provider->vf03(); return;
    case 2: provider->vf04(args.value); return;
    case 3: provider->vf05(args.value); return;
    case 4: provider->vf06(); return;
    case 5: provider->vf07(args.value); return;
    case 6: provider->vf08(); return;
    case 7: provider->vf09(args.value); return;
    case 8: provider->vf10(args.value); return;
    case 9: provider->vf11(args.value); return;
    case 10: provider->vf12(args.value); return;
    case 11: provider->vf13(args.value); return;
    case 12: provider->vf14(args.value); return;
    case 13: provider->vf15(args.value, &args.second, &args.third); return;
    case 14: provider->vf16(); return;
    case 15: provider->vf17(); return;
    case 16: provider->vf18(args.value); return;
    case 17: provider->vf19(args.value); return;
    case 18:
        self->nested = 1;
        provider->vf20(&args.text); return;
    case 19:
        provider->vf21(); self->nested = 0; return;
    default:
        self->error = 1; provider->vf22(); return;
    }
}
// rom: 0x020a2978 func_020a2978
void func_020a2978(u8* opaque, unsigned int kind, u32* out)
{
    MsgParser* self = (MsgParser*)opaque;
    ParserArgs* args = (ParserArgs*)out;
    switch (kind) {
    case 0: break;
    case 1: args->value = func_020a29e8(opaque); break;
    case 2: func_020a2a2c(opaque, &args->text); break;
    case 3:
        args->value = func_020a29e8(opaque);
        func_020a2a2c(opaque, &args->second);
        func_020a2a2c(opaque, &args->third);
        break;
    default: self->error = 1; break;
    }
}
// rom: 0x020a29e8 func_020a29e8
extern "C" u32 func_020a29e8(u8* opaque) {
    MsgParser* self = (MsgParser*)opaque;
    u32 pos = self->cursor.lenU;
    if (pos < 2 || self->error != 0) {
        self->error = 1;
        return 0;
    }
    u16* cur = self->cursor.ptr16;
    u16 v = *cur++;
    self->cursor.ptr16 = cur;
    self->cursor.lenU = pos + 2;
    return v;
}
// rom: 0x020a2a2c func_020a2a2c
void func_020a2a2c(u8* self, void* output)
{
    // Track a UTF-16 span, marking invalid markers or a missing alignment byte.
    MsgParser* parser = (MsgParser*)self;
    Cursor* out = (Cursor*)output;
    if (parser->error) {
        out->enc = 0; out->ptr = 0; out->len = 0;
        return;
    }
    out->enc = _Z16getUtf16Encodingv();
    out->ptr = parser->cursor.ptr;
    out->len = 0;
    int bytes;
    for (;;) {
        int code = _ZN6Cursor4nextEPi(&parser->cursor, &bytes);
        if (code == 0x7f) {
            parser->error = 1;
            out->enc = 0; out->ptr = 0; out->len = 0;
            return;
        }
        if (!code) break;
        out->len += bytes;
    }
    if (!(parser->cursor.ptr & 1)) return;
    if (parser->cursor.len) {
        parser->cursor.ptr += 1;
        parser->cursor.len -= 1;
        return;
    }
    parser->error = 1;
    out->enc = 0; out->ptr = 0; out->len = 0;
}
// The two message decoders live right after g_0217d594 but are separate objects: the ROM loads
// each address from its own literal instead of deriving one from the other.
extern "C" u8 g_0217d650[];
extern "C" u8 g_0217d858[];
struct TablePair { u32 first, second; };
// The message table header func_020a2b14 installs (Tbl views the same object from +0x450).
struct MsgSetup {
    u32 id;               // +0x000
    u8  pad004[0x20];
    u32 rowsOn[4];        // +0x024
    u32 rowsOff[4];       // +0x034
    u8  pad044[8];
    u8  decA[0x1ec];      // +0x04C
    u32 tableA, countA;   // +0x238
    u8  decB[0x1ec];      // +0x240
    u32 tableB, countB;   // +0x42C
    u32 slots[4];         // +0x434
    u32 limitLo, limitHi; // +0x444
    int count;            // +0x44C
};
#define WORK ((ListWork*)&g_0217d56c)
// rom: 0x020a2b14 func_020a2b14
int func_020a2b14(const MsgSetup* self, int language, Prov* provider)
{
    TablePair tables = *(TablePair*)data_02124974;
    func_020a2d30();
    if (!((int (*)(Obj*, u32))func_020a4ff0)(&g_0217d594, self->id))
        return 0;
    g_0217d56c.prov = provider;
    func_020a48e4(g_0217d650, tables.first + self->tableA * 8, self->countA);
    func_020a4904(g_0217d650, self->decA);
    func_020a4928(g_0217d650);
    func_020a48e4(g_0217d858, tables.second + self->tableB * 8, self->countB);
    func_020a4904(g_0217d858, self->decB);
    func_020a4928(g_0217d858);
    func_020a510c(&g_0217d594, g_0217d650);
    func_020a5114(&g_0217d594, g_0217d858);
    int i;
    for (i = 0; i < 4; i++) {
        func_020a511c(&g_0217d594, self->rowsOn[i], 1, i);
        func_020a511c(&g_0217d594, self->rowsOff[i], 0, i);
    }
    for (i = 0; i < 4; i++)
        g_0217d594.slots[i] = self->slots[i];
    g_0217d594.limitLo = self->limitLo;
    g_0217d594.limitHi = self->limitHi;
    WORK->count = self->count;
    ListItem* items = (ListItem*)((u32 (*)(u32))_Z10Main_Allocj)(self->count * sizeof(ListItem));
    WORK->items = items;
    if (items == 0) {
        func_02019dd4();
        func_020a2d30();
        return 0;
    }
    int j;
    for (j = 0; j < WORK->count; j++) {
        ListItem* item = &WORK->items[j];
        if (item != 0)
            Cls_0212497c__ct(item);
        if (!func_020a2f1c(j, (Dst*)&WORK->items[j], (Tbl*)self, language)) {
            func_020a2d30();
            return 0;
        }
    }
    data_02124970 = (Tbl*)self;
    WORK->mode = language;
    return 1;
}
// rom: 0x020a2d30 func_020a2d30
void func_020a2d30(void)
{
    // Clear each configured widget before releasing the backing array.
    if (((ListWork*)&g_0217d56c)->items) {
        for (int i = 0; i < ((ListWork*)&g_0217d56c)->count; ++i) {
            func_020a4e8c(&((ListWork*)&g_0217d56c)->items[i]);
            ((ListWork*)&g_0217d56c)->items[i].vf0();
        }
        _Z9Main_FreePv(((ListWork*)&g_0217d56c)->items);
        ((ListWork*)&g_0217d56c)->items = 0;
    }
    ((ListWork*)&g_0217d56c)->count = 0;
    func_020a507c(&g_0217d594);
    data_02124970 = 0;
    ((ListWork*)&g_0217d56c)->mode = -1;
    ((ListWork*)&g_0217d56c)->selection = 0;
}

// rom: 0x020a2dd4 Cls_0212497c__dt1
void* Cls_0212497c__dt1(void* self)
{
    // Restore the list-item vptr before clearing its configured fields.
    *(void***)self = (void**)data_02124984;
    func_020a4e8c(self);
    return self;
}

// rom: 0x020a2df4 func_020a2df4
int func_020a2df4(int idx, int* arr) {
    if (!g_0217d56c.f12) return 0;
    if (arr) for (int i = 0; i < 4; i++) g_0217d594.slots[i] = arr[i];
    int id = data_02124970->ents[idx].id;
    if (func_020a3134(id) && g_0217d56c.prov) {
        Cursor c;
        _ZN6CursorC2Ev(&c);
        if (!g_0217d56c.prov->vf0(&c, id, g_0217d56c.f8)) return 0;
        return func_020a51c8(&g_0217d594, g_0217d56c.f12 + idx * 104, &c);
    }
    return func_020a5138(&g_0217d594, g_0217d56c.f12 + idx * 104, id, g_0217d56c.f8);
}

// rom: 0x020a2efc func_020a2efc
char* func_020a2efc(int index)
{
    char* items = g_0217d56c.f12;
    if (items == 0) return 0;
    return items + index * 0x68;
}

// rom: 0x020a2f1c func_020a2f1c
int func_020a2f1c(int idx, Dst* d, Tbl* t, int p) {
    Ent* e = &t->ents[idx];
    int kind = e->kind;
    int a = kind < 10;
    if (kind == 4 || kind == 14) {
        int r = t->f68;
        char* q = t->a12;
        if (!a) { r = t->f72; q = t->a28; }
        if (!func_020a4cc4(d, e->f8, r, a, e->f12, e->f16, e->f20, e->f24, e->f28, e->f40, e->f44, e->f48 != 0, e->f32, q)) return 0;
        short y = e->s38; short x = e->s36;
        d->s92 = x; d->s94 = y;
    } else {
        if (!ListItem_Configure(d, e->f8, a, kind % 10, e->f12, e->f16, e->f20, e->f24, e->f28, e->f32, a ? t->a4 : t->a20)) return 0;
        short y = e->s38; short x = e->s36;
        d->s92 = x; d->s94 = y;
        func_020a4f30(d, e->f40, e->f44);
        func_020a4f3c(d, e->f48);
    }
    if (func_020a3134(e->id) && g_0217d56c.prov) {
        Cursor c;
        _ZN6CursorC2Ev(&c);
        if (!g_0217d56c.prov->vf0(&c, e->id, p)) return 0;
        return func_020a51c8(&g_0217d594, d, &c);
    }
    return func_020a5138(&g_0217d594, d, e->id, p);
}

// rom: 0x020a3134 func_020a3134
int func_020a3134(int id)
{
    if ((unsigned int)id >= 9000) {
        if ((unsigned int)id <= 9999) return 1;
    }
    return 0;
}

// rom: 0x020a3160 Cls_0212497c__dt2
void* Cls_0212497c__dt2(void* self)
{
    *(void***)self = (void**)data_02124984;
    func_020a4e8c(self);
    _ZdaPv(self);
    return self;
}

// rom: 0x020a3188 func_020a3188
void func_020a3188(void)
{
    func_0200c868(REGW(0x217d650, 0x217d630, 0x217d710), 2, 0x208, Cls_02124994_vf00);
}

// rom: 0x020a31ac func_020a31ac
void func_020a31ac(int idx, Out* o) {
    float fl = (float)o->f16;
    int lim = 0;
    MI_CpuFill8(o, 0, 20);
    if (_Z11Game_IsBusyv(GetGlobalContext())) {
        int w = GetWirelessSession();
        int t = Game_MgrCheck();
        if (t == 8 || t == 11) lim = func_020922d0(w);
        o->a = idx < lim;
        o->b = idx == g_0212c504;
        if (o->a) {
            SrcA* s = &g_stageSlots[idx];
            o->c = s->c; o->d = s->d; o->e = s->e; o->f = s->f; o->g = s->g; o->h = s->h;
            o->i = s->i; o->j = s->j; o->k = s->k;
            o->f8 = s->m; o->f12 = s->f40; o->f16 = s->f44;
        }
    } else {
        o->a = idx < 2;
        o->b = 0;
        if (o->a) {
            o->c = _Z9Panel_Geti(idx);
            o->d = (Slot50_table[g_02171df8.idx].flags & 2) != 0;
            o->e = (Slot50_table[g_02171df8.idx].flags & 1) != 0;
            o->f = (Slot50_table[g_02171df8.idx].flags & 0x200) != 0;
            o->g = (Slot50_table[g_02171df8.idx].flags & 0x400) != 0;
            o->h = (Slot50_table[g_02171df8.idx].flags & 0x1000) != 0;
            o->i = Slot50_table[g_02171df8.idx].b5 >> 2;
            o->j = Slot50_table[g_02171df8.idx].b5;
            o->k = Slot50_table[g_02171df8.idx].b5 >> 4;
            o->f8 = Slot50_table[g_02171df8.idx].h6;
            o->f12 = Slot50_table[g_02171df8.idx].f24;
            o->f16 = (u32)fl;
        }
    }
}

// rom: 0x020a3570 func_020a3570
void func_020a3570(Out2* o) {
    char* ctx = (char*)GetGlobalContext();
    u8* p = WmManager_instance();
    int t;
    if (_Z11Game_IsBusyv(GetGlobalContext())) t = g_0212c504; else t = *p;
    int k = g_0212c7c8.b7;
    if (g_0212c7c8.b3) k = 2;
    o->f0 = data_020de6c4[k];
    o->f4 = g_0212c7c8.b4;
    o->f8 = g_0212c7c8.w28 / 60;
    o->f12 = g_0212c53c->a;
    o->f16 = g_0212c53c->b;
    o->f20 = g_0212c53c->c;
    o->f24 = _Z11Game_IsBusyv(GetGlobalContext()) ? g_0212c830[t] : g_0212c7c8.b104;
    o->f28 = t;
    for (int i = 0; i < 4; i++) {
        if (i >= g_0212c7c8.n0) {
            o->arr80[i] = 0;
            o->p[i].a = 0;
            o->p[i].b = 0;
        } else {
            EntB* e = &En_table[i];
            if (e && e->sub) {
                o->arr80[i] = 1;
                o->p[i].a = e->sub->s50 * 144 / 1008;
                o->p[i].b = e->sub->s54 * 144 / 1008;
                if (func_0209eb58(ctx + 504, i)) o->arr32[i] = 0;
            }
        }
    }
    o->f96 = g_0212c7c8.s128 * 144 / 1008;
    o->f100 = g_0212c7c8.s130 * 144 / 1008;
}

// rom: 0x020a3778 func_020a3778
void func_020a3778(unsigned int value)
{ *(volatile unsigned int*)((char*)REGW(0x217da60, 0x217da40, 0x217db20) + 0) = value; }

// rom: 0x020a3788 func_020a3788
unsigned int func_020a3788(void)
{ return *(volatile unsigned int*)((char*)REGW(0x217da60, 0x217da40, 0x217db20) + 0); }

// rom: 0x020a3798 func_020a3798
void func_020a3798(void *p)
{
    CardSyncReq* req = (CardSyncReq*)p;
    if (req->cb(req->arg)) {
        OS_SignalEvent(req, 1);
    } else {
        func_02019434(req->alarm, 0xc0, 0xc0 + 0x47, (void *)func_020a3798, req);
    }
}

// rom: 0x020a37f0 func_020a37f0
int func_020a37f0(u16* id)
{
    return func_02017364(*id) == 0;
}

// rom: 0x020a380c func_020a380c
void func_020a380c(void)
{
    CardWork* const g = (CardWork*)data_0217dae0;
    if (g->initialized != 0)
        return;
    g->initialized = 1;
    if (func_020197d8() == 1)
        func_02015d0c((void*)0x02fffe00, (void*)0x02fffa80, 0x160);
    g->f4fc = 0;
    g->f500 = 0;
    g->f504 = 0;
    g->f508 = (u32)-1;
    g->f50c = 0;
    g->f0c = 0x400;
    g->f10 = 0x2400;
    data_0217e004 = 0;
    g->prio = 4;
    func_020a3b74();
    g->f4ec = 0;
    g->f4f0 = 0;
    g->f4f8 = 0;
    g->f4f4 = 0;
    OS_CreateThread(g->thread, func_020a3ccc, 0, g->stack + 0x400, 0x400, g->prio);
    OS_WakeupThreadDirect(g->thread);
    func_020a3b9c();
    func_020a4634();
    if (func_020197d8() == 1)
        func_020a3928(1);
    func_020a46d4();
}

// rom: 0x020a3900 func_020a3900
unsigned int func_020a3900(void)
{ return *(volatile unsigned int*)((char*)REGW(0x217da64, 0x217da44, 0x217db24) + 0); }

// rom: 0x020a3910 func_020a3910
void func_020a3910(void)
{
    if (func_020a3900() == 0) func_02019dd4();
}

// rom: 0x020a3928 func_020a3928
void func_020a3928(unsigned int value)
{ *(volatile unsigned int*)((char*)REGW(0x217da64, 0x217da44, 0x217db24) + 0) = value; }

// rom: 0x020a3938 func_020a3938
u32 func_020a3938(void)
{
    return 0x2fffa80;
}

// rom: 0x020a3944 func_020a3944
u32 func_020a3944(void)
{
    return 0x2fffe00;
}

// rom: 0x020a3950 func_020a3950
u32 func_020a3950(void)
{
    return 0x2ffe000;
}

// rom: 0x020a395c func_020a395c
#pragma dont_inline on
void func_020a395c(u16 id, ...)
{
    CardSyncReq req;
    func_020a39e8(id, 1);
    OS_InitEvent(&req);
    func_02019420(req.alarm);
    req.cb = (PFn)func_020a37f0;
    req.arg = &id;
    func_020a3798(&req);
    func_02019e94(&req, 1, 0, 1);
}
#pragma dont_inline reset

// rom: 0x020a39cc func_020a39cc
void func_020a39cc(u32 x)
{
    func_02017348(x);
    func_020a3a60(x, 1);
}

// rom: 0x020a39e8 func_020a39e8
#pragma optimize_for_size on
void func_020a39e8(u32 owner, u32 target)
{
    CardWork* const g = (CardWork*)data_0217dae0;
    u32 st = func_02019704();
    if (g->owner == owner) {
        if (g->target != target) func_02019dd4();
    } else {
        while (g->ownerS != -3) func_02017a5c(g->waitQueue);
        g->owner = owner;
        g->target = target;
    }
    g->lockDepth++;
    func_02019718(st);
}
#pragma optimize_for_size reset
