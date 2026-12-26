// rom: 0x0209bbb4 _Z19Subtask_LoadVarianti
// rom: 0x0209bcf4 _Z19Subtask_LoadDefaultv
// rom: 0x0209be84 _Z17Subtask_AllocSlotPi
// rom: 0x0209bee4 _Z21Subtask_ClearSlotUsedv
// rom: 0x0209bf00 _Z17Subtask_InitBgSubi
// rom: 0x0209c02c _Z19Subtask_LoadGfxSetCiii
// rom: 0x0209c1d0 _Z19Subtask_LoadGfxSetBiii
// rom: 0x0209c384 _Z19Subtask_LoadVarGfxBii
// rom: 0x0209c41c _Z19Subtask_LoadGfxSetAiiii
// rom: 0x0209c62c _Z19Subtask_LoadVarGfxAii
// rom: 0x0209c6c0 _Z14Subtask_Nop6c0v
// rom: 0x0209c6c4 _Z14Subtask_Nop6c4v
#include "s7_Subtask.h"

// Keep the ROM's four-byte-aligned filename pool in its 0xd8-byte data slot.
static char subtaskFileNames[0xd8] =
    "./subtask_jp.cmp\0\0\0\0"
    "./subtask_us_en.cmp\0"
    "./subtask_eu_en.cmp\0"
    "./subtask_eu_gr.cmp\0"
    "./subtask_eu_fr.cmp\0"
    "./subtask_us_fr.cmp\0"
    "./subtask_eu_sp.cmp\0"
    "./subtask_us_sp.cmp\0"
    "./subtask_eu_it.cmp\0"
    "./subtask_eu_du.cmp\0"
    "./subtask.cmp";

void Subtask_LoadVariant(int variant) {
    u32 size;
    u32* hdr;
    if (g_subtaskVariant) {
        Heap_Free(g_subtaskVariant);
        g_subtaskVariant = 0;
    }
    switch (variant) {
    case 0: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames, -0x20); break;
    case 1: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 20, -0x20); break;
    case 2: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 40, -0x20); break;
    case 3: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 60, -0x20); break;
    case 4: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 80, -0x20); break;
    case 5: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 100, -0x20); break;
    case 6: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 120, -0x20); break;
    case 7: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 140, -0x20); break;
    case 8: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 160, -0x20); break;
    case 9: hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 180, -0x20); break;
    }
    u8* out = (u8*)Heap_Alloc(*hdr >> 8, 4);
    Decompress(hdr, out);
    Heap_Free(hdr);
    g_subtaskVariant = out;
}

void Subtask_LoadDefault() {
    *(vu16*)0x05000000 = 0x7fff;
    *(vu16*)0x05000400 = 0x7fff;
    MI_CpuFill8(&g_sub, 0, 0x3110);
    func_02018c10();
    MI_CpuFill8((void*)0x02fe00a8, 0, 0x948);
    g_sub.big = (Big*)0x02fe00a8;
    for (int i = 0; i < 4; i++) {
        Ent* e = &g_sub.big->ents[i];
        g_sub.tbl[i] = e->f0 = 0;
        e->f2 = i;
        e->f3 = 0;
        e->f4 = 0;
        e->f5 = 0;
        e->f6 = 0;
        e->f7 = 0;
        e->f8 = 0;
        e->f9 = 0;
        e->f10 = 0;
        e->w2 = 0;
        e->w3 = 0;
    }
    g_sub.big->ents[0].f1 = 1;
    u32 size;
    g_subtaskPack = 0;
    u32* hdr = (u32*)DataManager_loadFileToHeap(&size, subtaskFileNames + 200, 0x20);
    u8* out = (u8*)Heap_Alloc(*hdr >> 8, 4);
    Decompress(hdr, out);
    Heap_Free(hdr);
    g_subtaskPack = out;
    g_subtaskVariant = 0;
    GetGlobalContext();
    Subtask_LoadVariant(GetLanguage());
    func_0209b768(&g_sub);
    g_subtaskFlag = 127;
    func_020827a8(0);
}

Slot* Subtask_AllocSlot(int* out) {
    Slot* r = g_sub.pool;
    for (int i = 0; i < 128; i++) {
        if (!g_sub.used[i]) {
            r += i;
            *out = i;
            g_sub.used[i] = 1;
            break;
        }
    }
    return r;
}

void Subtask_ClearSlotUsed() { MI_CpuFill8(g_sub.used, 0, 128); }

#define REG_BG0CNT_SUB (*(vu16*)0x04001008)
#define REG_BG1CNT_SUB (*(vu16*)0x0400100a)
#define REG_BG2CNT_SUB (*(vu16*)0x0400100c)
#define REG_BG3CNT_SUB (*(vu16*)0x0400100e)

void Subtask_InitBgSub(int flag) {
    g_sub.big->f52c = 0;
    g_sub.big->f530 = 0;
    func_0209dc24();
    func_0209dc6c();
    func_0209dcb4();
    func_0209dcfc();
    func_02012f54(0);
    func_02015084(4);
    func_02015190(0x80);
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x1090;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x5100;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x5300;
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x1500;
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & ~3) | 0;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~3) | 1;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 2;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 3;
    if (!flag) {
        g_sub.win[0] = 4;
        g_sub.win[1] = 62;
        g_sub.win[2] = 10;
        g_sub.win[3] = 6;
    } else {
        g_sub.win[0] = 0;
        g_sub.win[1] = 0;
        g_sub.win[2] = 31;
        g_sub.win[3] = 31;
    }
}

// Loads the graphics of the lower screen's BG 3 from the subtask pack: characters, extended BG palette and
// screen. The arguments are entries of the pack, -1 to leave that part as it is. Each file is copied to a heap
// buffer of its own, which its parsed header then points into.
void Subtask_LoadGfxSetC(int chr, int pal, int scr) {
    if (chr > -1) {
        GfxC* gfx = &g_sub.c;
        gfx->p8 = g_subtaskPack + Pack_Offset(chr);
        u32 size = Pack_Size(chr);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p8, buf, size);
        gfx->p8 = buf;
        parse_NCGR_b(buf, &gfx->chr);
        Cache_Flush(gfx->chr->data, gfx->chr->size);
        Vram_LoadChr(3, gfx->chr->data, 0, gfx->chr->size);
    }
    if (pal > -1) {
        GfxC* gfx = &g_sub.c;
        gfx->p0 = g_subtaskPack + Pack_Offset(pal);
        u32 size = Pack_Size(pal);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p0, buf, size);
        gfx->p0 = buf;
        Cache_Flush(buf, size);
        parse_NCLR(gfx->p0, &gfx->pal);
        GX_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(gfx->pal->data, BG3_EXT_PALETTE, gfx->pal->size);
        GX_EndLoadBGExtPltt();
    }
    if (scr > -1) {
        GfxC* gfx = &g_sub.c;
        gfx->p10 = g_subtaskPack + Pack_Offset(scr);
        u32 size = Pack_Size(scr);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p10, buf, size);
        gfx->p10 = buf;
        parse_NSCR(buf, &gfx->scr);
        Cache_Flush(gfx->scr->data, gfx->scr->size);
        Vram_LoadScr(3, gfx->scr->data, 0, gfx->scr->size);
    }
}

// Loads the graphics of the lower screen's BG 2 from the subtask pack: characters, BG palette and screen.
// The arguments are entries of the pack, -1 to leave that part as it is. Each file is copied to a heap
// buffer of its own, which its parsed header then points into. The palette's first color, the backdrop,
// is made black.
void Subtask_LoadGfxSetB(int chr, int pal, int scr) {
    if (chr > -1) {
        GfxB* gfx = &g_sub.b;
        gfx->p8 = g_subtaskPack + Pack_Offset(chr);
        u32 size = Pack_Size(chr);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p8, buf, size);
        gfx->p8 = buf;
        parse_NCGR_b(buf, &gfx->chr);
        Cache_Flush(gfx->chr->data, gfx->chr->size);
        Vram_LoadChr(2, gfx->chr->data, 0, gfx->chr->size);
    }
    if (pal > -1) {
        GfxB* gfx = &g_sub.b;
        gfx->p0 = g_subtaskPack + Pack_Offset(pal);
        u32 size = Pack_Size(pal);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p0, buf, size);
        gfx->p0 = buf;
        parse_NCLR(buf, &gfx->pal);
        *(u16*)gfx->pal->data = 0;
        Cache_Flush(gfx->pal->data, BG_PALETTE_SIZE);
        Vram_LoadPalB(gfx->pal->data, 0, BG_PALETTE_SIZE);
    }
    if (scr > -1) {
        GfxB* gfx = &g_sub.b;
        gfx->p10 = g_subtaskPack + Pack_Offset(scr);
        u32 size = Pack_Size(scr);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p10, buf, size);
        gfx->p10 = buf;
        parse_NSCR(buf, &gfx->scr);
        Cache_Flush(gfx->scr->data, gfx->scr->size);
        Vram_LoadScr(2, gfx->scr->data, 0, gfx->scr->size);
    }
}

void Subtask_LoadVarGfxB(int chr, int off) {
    if (chr > -1) {
        GfxB* b = &g_sub.b;
        b->p18 = g_subtaskVariant + Var_Offset(chr);
        u32 n = Var_Size(chr);
        u8* buf = (u8*)Heap_Alloc(n, 32);
        func_02015d0c(b->p18, buf, n);
        b->p18 = buf;
        parse_NCGR_b(buf, &b->chr2);
        Cache_Flush(b->chr2->data, b->chr2->size);
        Vram_LoadChr(2, b->chr2->data, off, b->chr2->size);
    }
}

// Load a sprite set of the lower screen from the subtask pack: OBJ characters, OBJ palette, cells and cell
// animations. The arguments are entries of the pack, -1 to leave that part as it is. Each file is copied to a
// heap buffer of its own, which its parsed header then points into.
void Subtask_LoadGfxSetA(int chr, int pal, int cell, int anim) {
    GfxA* gfx = &g_sub.a;
    REG_DISPCNT_SUB &= ~DISPCNT_OBJ_MAPPING;
    if (cell > -1) {
        gfx->p18 = g_subtaskPack + Pack_Offset(cell);
        u32 size = Pack_Size(cell);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p18, buf, size);
        gfx->p18 = buf;
        Cache_Flush(buf, size);
        parse_NCER(gfx->p18, &gfx->cell);
    }
    if (anim > -1) {
        gfx->p20 = g_subtaskPack + Pack_Offset(anim);
        u32 size = Pack_Size(anim);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p20, buf, size);
        gfx->p20 = buf;
        Cache_Flush(buf, size);
        parse_NANR(gfx->p20, &gfx->anim);
    }
    if (chr > -1) {
        gfx->p8 = g_subtaskPack + Pack_Offset(chr);
        u32 size = Pack_Size(chr);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p8, buf, size);
        gfx->p8 = buf;
        parse_NCGR_a(buf, &gfx->chr);
        Cache_Flush(gfx->chr->data, gfx->chr->size);
        Vram_LoadObjChr(gfx->chr->data, 0, gfx->chr->size);
    }
    if (pal > -1) {
        gfx->p0 = g_subtaskPack + Pack_Offset(pal);
        u32 size = Pack_Size(pal);
        u8* buf = (u8*)Heap_Alloc(size, 32);
        MI_CpuCopy8(gfx->p0, buf, size);
        gfx->p0 = buf;
        parse_NCLR(buf, &gfx->pal);
        Cache_Flush(gfx->pal->data, gfx->pal->size);
        Vram_LoadObjPal(gfx->pal->data, 0, gfx->pal->size);
    }
    Anim_Init(gfx->o28);
    Anim_Init2(gfx->o4c);
}

void Subtask_LoadVarGfxA(int chr, int off) {
    if (chr > -1) {
        GfxA* q = &g_sub.a;
        q->p10 = g_subtaskVariant + Var_Offset(chr);
        u32 n = Var_Size(chr);
        u8* buf = (u8*)Heap_Alloc(n, 32);
        func_02015d0c(q->p10, buf, n);
        q->p10 = buf;
        parse_NCGR_a(buf, &q->chr2);
        Cache_Flush(q->chr2->data, q->chr2->size);
        Vram_LoadObjChr(q->chr2->data, off, q->chr2->size);
    }
}

void Subtask_Nop6c0() {}
void Subtask_Nop6c4() {}
