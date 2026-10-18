// Screen 5 of the sub-mode state machine (cluster 0x0209D690..0x0209DBC8).
//
// v0 = per-frame update, v1 = exit (called by func_020827a8), v2 = enter (see state.h for the
// dispatch tables and the shape of the shared state blob at 0x0217A23C).
//
// Besides the screen-5 handlers this object also holds the game's *deferred VRAM load queue*:
// the Vram_Load* helpers append {size, source offset, source} requests into per-bank queues
// (g_sub+0x2F7C..0x30C0) which the loader at 0x0209D128 drains once per frame, plus the four
// pending copy descriptors Screen5_Enter fills at g_sub+0x2EB0.
//
// rom: 0x0209d78c Screen5_Enter
// rom: 0x0209d9cc Screen5_Exit
// rom: 0x0209da28 Screen5_Update
// rom: 0x0209da54 Vram_ClearScr
// rom: 0x0209da7c Vram_LoadScr
// rom: 0x0209daa0 Vram_LoadChr
// rom: 0x0209daf0 Vram_LoadObjChr
// rom: 0x0209db38 Vram_LoadPalB
// rom: 0x0209db80 Vram_LoadObjPal
#include "state.h"

// ---- registers ---------------------------------------------------------------------------
#define REG_BG3CNT_SUB (*(vu16*)0x0400100e)

// ---- externals not declared in state.h ---------------------------------------------------
// (the shared gfx helpers are declared extern "C" in src/data/s7_Subtask.h; these names match)
extern "C" u8* g_subtaskPack;                                // 0x0212C55C
extern "C" u32 Pack_Offset(int id);                          // 0x0209B700
extern "C" u32 Pack_Size(int id);                            // 0x0209B714
extern "C" void* Heap_Alloc(u32 size, int align);            // 0x0208E164
extern "C" void func_02015d0c(const void* src, void* dst, u32 n); // 0x02015D0C MI_CpuCopy8
extern "C" void Cache_Flush(const void* p, u32 n);           // 0x020184B8
extern "C" void parse_NSCR(void* raw, void* out);            // 0x020C3028
extern "C" int GetLanguage(void);                            // 0x0208DFA4
extern "C" void* func_020c2e00(void* bank, int id);          // 0x020C2E00 anim bank lookup
extern "C" void func_020c4010(void* obj, void* anim, void* cell); // 0x020C4010 bind anim+cell
extern "C" void func_020a2b14(void* o, int lang, int b);     // 0x020A2B14
extern "C" void func_020a2d30(void);                         // 0x020A2D30
extern "C" void func_0209d128(int a, int b);                 // 0x0209D128 VRAM queue loader
extern "C" u8 data_0211c168[];                               // 0x0211C168 UI object
extern "C" void func_0209dbc8(void);                         // 0x0209DBC8 (next TU, screen-5 only caller)
void* Subtask_AllocSlot(int* out);                           // 0x0209BE84

// deferred VRAM load queue, defined at the bottom of this file
extern "C" void Vram_LoadScr(int bank, const void* src, u32 off, u32 n);
extern "C" void Vram_LoadChr(int bank, const void* src, u32 off, u32 n);

// ---- views of the shared blob ------------------------------------------------------------
struct ScrData {                 // parsed NSCR header (s7_Subtask.h)
    u32 pad[2];
    u32 size;                    // +0x08
    u8 data[1];                  // +0x0C
};

struct GfxA5 {                   // g_sub + 0x1C (s7_Subtask.h's GfxA)
    u8* p0; u8* pal; u8* p8; u8* chr; u8* p10; u8* chr2; u8* p18;
    void* cell;                  // +0x1C
    u8* p20;
    void* anim;                  // +0x24
    u8 o28[0x24];
    u8 o4c[0x24];
    u8 pad[0x30];
};

struct GfxScr5 {                 // g_sub + 0x9C: chr/scr pair filled in by Screen5_Enter
    u8* p0; u8* pal; u8* p8; u8* chr;
    u8* p10;                     // +0x10  raw resource copy
    ScrData* scr;                // +0x14  parsed NSCR
    u8* p18; u8* chr2;
};

struct ObjDesc {                 // g_sub + 0x1E0: 4 object descriptor slots (0x10 bytes)
    u16 id;                      // +0x00
    u16 pad;
    s32 slot;                    // +0x04  Subtask_AllocSlot() writes the pool index here
    u32 size;                    // +0x08
    void* data;                  // +0x0C
};

struct VramCopy {                // g_sub + 0x2EB0: 4 pending copies (0x18 bytes)
    u32 dst;                     // +0x00
    u32 off;                     // +0x04
    u8 pad[0x10];
};

struct DlArena {                 // g_dl (g_sub + 0x2000): display-list arena header
    u8 pad0[0xf3c];
    u32 f3c, f40, f44, f48;      // +0xF3C screen transition words
    u8 pad1[0x18];               // +0xF4C (record count lives at +0xF50)
    u32 f64, f68, f6c, f70;      // +0xF64
};

// ---- the deferred VRAM load queues (inside the shared blob, g_sub+0x2F7C..) ---------------
struct VramReq {                 // 12-byte load request: n bytes from src to VRAM offset off
    u32 n;
    u32 off;
    const void* src;
};

struct VramScrQueue {            // g_sub+0x2F7C: one pending BG screen per bank
    VramReq req[4];
};

struct VramCount {               // g_sub+0x2FAC / +0x2FE0 / +0x30B4: queue fill level
    u32 count;
};

struct VramReq4 {                // g_sub+0x2FB0 / +0x2FE4: BG / OBJ palette requests
    VramReq req[4];
};

struct VramChrCounts {           // g_sub+0x3014: BG character fill level per bank
    u32 count[4];
};

struct VramChrReqs {             // g_sub+0x3024: BG character requests, 3 per bank
    VramReq req[4][3];
};

struct VramObjChrReqs {          // g_sub+0x30B8: OBJ character requests
    VramReq req[2];
};

struct SubBlob5 {
    u8       pad00[0xB0];
    ScrData* parsedScr; // +0xB0
};

struct SubTailExitView {
    u8 pad00[0xD0];
    u8 modeD0; // +0xD0
    s8 modeD1; // +0xD1
};

struct Screen5UiObj {
    u8  pad00[0x38];
    u32 scrDataPtr; // +0x38
};

struct GlobalScrollContext {
    u8  pad00[0x10];
    s32 scrollX; // +0x10 (16)
    s32 scrollY; // +0x14 (20)
};

#define WORK_SUB (*(WorkArea**)(g_sub + 0x310c))

// ------------------------------------------------------------------------------------------
// SubMode27_v2 @0x0209D78C (enter): bring up screen 5's backgrounds, objects and UI object.
void Screen5_Enter(void) {
    int n = 0;
    WORK_SUB->phase = 0;
    WORK_SUB->subPhase = 0;
    Subtask_InitBgSub(n);
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x1010;
    // the transition words are addressed through g_dl itself; a kept local pointer makes mwcc
    // schedule the LoadGfxSetC arguments differently.
    ((DlArena*)g_dl)->f3c = 0;
    ((DlArena*)g_dl)->f40 = 0;
    ((DlArena*)g_dl)->f44 = 0;
    ((DlArena*)g_dl)->f48 = 0;
    ((DlArena*)g_dl)->f64 = 0;
    ((DlArena*)g_dl)->f68 = 0xffffffff;
    ((DlArena*)g_dl)->f6c = 0;
    ((DlArena*)g_dl)->f70 = 0;
    Subtask_LoadGfxSetC(44, -1, 45);
    Subtask_LoadGfxSetB(18, 19, 20);
    Subtask_LoadVarGfxB(n, 0x2000);
    // load resource 21 as this screen's NSCR and hand it to BG bank 1.  The local pointer must
    // be declared right here (not at the top of the function): mwcc keeps it in r4 only when
    // its definition sits next to its first use.
    GfxScr5* g = (GfxScr5*)(g_sub + 0x9c);
    g->p10 = g_subtaskPack + Pack_Offset(21);
    u32 size = Pack_Size(21);
    u8* buf = (u8*)Heap_Alloc(size, 32);
    func_02015d0c(g->p10, buf, size);
    g->p10 = buf;
    parse_NSCR(buf, &g->scr);
    Cache_Flush(g->scr->data, g->scr->size);
    Vram_LoadScr(1, g->scr->data, 0, g->scr->size);
    Obj_Init0(n);
    Subtask_LoadGfxSetA(23, 26, 27, 28);
    Subtask_LoadVarGfxA(1, 0x2000);
    GfxA5* a = (GfxA5*)(g_sub + 0x1c);
    for (int i = 0; i < 4; i++) {
        // both element pointers are declared before either is stored to; moving a declaration
        // down next to its first store re-colours r4/r5/r6 and breaks the match.
        VramCopy* v = &((VramCopy*)(g_sub + 0x2eb0))[i];
        ObjDesc* e = &((ObjDesc*)(g_sub + 0x1e0))[i];
        v->dst = 0x2c000;
        v->off = (i * 32 + 48) << 12;
        e->id = (u16)i;
        e->size = 0x1000;
        e->data = Subtask_AllocSlot(&e->slot);
        func_020c4010(e->data, func_020c2e00(a->anim, e->id), a->cell);
    }
    GetGlobalContext();
    int lang = GetLanguage();
    // re-read the parsed NSCR out of the blob instead of reusing `g`: the ROM does not keep the
    // GfxScr5 pointer alive past Vram_LoadScr.
    ScrData* scr = ((SubBlob5*)g_sub)->parsedScr;
    ((Screen5UiObj*)data_0211c168)->scrDataPtr = (u32)scr->data;
    func_020a2b14(data_0211c168, lang, n);
    Gfx2_0(0x100);
    GlobalScrollContext* ctx = (GlobalScrollContext*)GetGlobalContext();
    ctx->scrollX = n;
    ctx->scrollY = n;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1e00;
    Dl_Op4(0x1000);
}

// ------------------------------------------------------------------------------------------
// SubMode16_v1 @0x0209D9CC (exit): tear the screen down again.
void Screen5_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Subtask_ClearSlotUsed();
    Obj_FreeGfx(g_sub + 0x1c);
    func_020a2d30();
    func_0209dbc8();
    if (((SubTailExitView*)g_subTail)->modeD0 == 1 && ((SubTailExitView*)g_subTail)->modeD1 == 2) return;
    Dl_Op3(0x1000);
}

// ------------------------------------------------------------------------------------------
// SubMode05_v0 @0x0209DA28 (update): count frames and hand over to the VRAM queue loader.
void Screen5_Update(void) {
    WORK_TAIL->timer++;
    func_0209d128(0, 2);
}

// ---- deferred VRAM load queue ------------------------------------------------------------
// Vram_ClearScr @0x0209DA54: drop the pending screen copy of one BG bank.
// (the (short) index is what makes mwcc emit smulbb instead of mul for the bank stride)
void Vram_ClearScr(int bank) {
    VramReq* r = &((VramScrQueue*)(g_sub + 0x2f7c))->req[(short)bank];
    r->n = 0;
    r->off = 0;
    r->src = 0;
}

// Vram_LoadScr @0x0209DA7C: queue one BG screen (bank) load.
void Vram_LoadScr(int bank, const void* src, u32 off, u32 n) {
    VramReq* r = &((VramScrQueue*)(g_sub + 0x2f7c))->req[(short)bank];
    r->n = n;
    r->off = off;
    r->src = src;
}

// Vram_LoadChr @0x0209DAA0: append a BG character load to bank's queue (3 deep).
void Vram_LoadChr(int bank, const void* src, u32 off, u32 n) {
    VramChrCounts* c = (VramChrCounts*)(g_sub + 0x3014);
    u32 i = c->count[bank];
    if (i > 2) return;
    VramReq* r = &((VramChrReqs*)(g_sub + 0x3024))->req[bank][i];
    r->n = n;
    r->off = off;
    r->src = src;
    c->count[bank]++;
}

// Vram_LoadObjChr @0x0209DAF0: queue one OBJ character load (2 deep).
void Vram_LoadObjChr(const void* src, u32 off, u32 n) {
    u32 i = ((VramCount*)(g_sub + 0x30b4))->count;
    if (i > 1) return;
    VramReq* r = &((VramObjChrReqs*)(g_sub + 0x30b8))->req[i];
    r->n = n;
    r->off = off;
    r->src = src;
    ((VramCount*)(g_sub + 0x30b4))->count++;
}

// Vram_LoadPalB @0x0209DB38: append a BG palette load (4 deep).
void Vram_LoadPalB(const void* src, u32 off, u32 n) {
    u32 i = ((VramCount*)(g_sub + 0x2fac))->count;
    if (i > 3) return;
    VramReq* r = &((VramReq4*)(g_sub + 0x2fb0))->req[i];
    r->n = n;
    r->off = off;
    r->src = src;
    ((VramCount*)(g_sub + 0x2fac))->count++;
}

// Vram_LoadObjPal @0x0209DB80: append an OBJ palette load (4 deep).
void Vram_LoadObjPal(const void* src, u32 off, u32 n) {
    u32 i = ((VramCount*)(g_sub + 0x2fe0))->count;
    if (i > 3) return;
    VramReq* r = &((VramReq4*)(g_sub + 0x2fe4))->req[i];
    r->n = n;
    r->off = off;
    r->src = src;
    ((VramCount*)(g_sub + 0x2fe0))->count++;
}
