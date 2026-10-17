// Shared screen-object / display-list helpers of the state machine (cluster 0x0209CA38..0x0209CEE4).
// These build the per-screen tilemaps: each one loads a tile set into the display-list arena and
// then maps two character ranges into it. The first parameter of every helper is the destination
// object slot id (the value passed to Gfx2_0).
// rom: 0x0209ca38 Gfx_LoadTileSet
// rom: 0x0209cab0 Gfx_LoadTileSetB
// rom: 0x0209caf0 MapRange6E
// rom: 0x0209cb40 MapRange70
// rom: 0x0209cb90 MapRange72
// rom: 0x0209cbe0 MapRange74
// rom: 0x0209cc30 MapRange76
// rom: 0x0209cc80 MapMode7B
// rom: 0x0209cd18 MapMode7C
// rom: 0x0209cdb0 MapMode7D
// rom: 0x0209cee4 Gfx_BuildText
// rom: 0x0209cf68 Panel_Reset
// rom: 0x0209cf78 Panel_Set
// rom: 0x0209cf88 Panel_Get
// rom: 0x0209cf98 Panel_Build
// rom: 0x0209d128 func_0209d128
// rom: 0x0209d690 Obj_Free
// rom: 0x0209d714 Obj_FreeGfx
// rom: 0x0209ce48 Dl_MakeCmd
// rom: 0x0209ce7c Dl_MakeCmdEx
// rom: 0x0209ceb8 Dl_MakeCmd80
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
extern "C" signed char gPanelValues[];

extern "C" void _Z9Main_FreePv(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void _Z11Panel_Reseti(...);

extern "C" void _Z11Panel_BuildiiP8PanelCfgit(...);

extern "C" void NNS_G2dEntryOamManagerOam(...);


extern "C" void DC_FlushRange(...);

// tile-set loaders (previous TU, 0x0209B000..)
extern "C" int func_0209b078(int dst, int x, int y, int kind, int size, int a, int b); // Gfx_LoadA
extern "C" int func_0209b1e0(int dst, int x, int y, int kind, int size, int a, int b); // Gfx_LoadB
extern "C" int func_0209b3d8(int dst, int x, int y, int a, int b); // Gfx_MapB
extern "C" int func_0209b570(int dst, int x, int y); // Gfx_MapA
extern "C" int func_0209b680(int dst, int x, int y, int a, int b); // Gfx_MapC

// 0x0209CA38: load tile set at (x,y) of `size` cells into object `dst`, then map the two runs
// that surround it (base x-2 and x+6-size, mode 5/0x7e).
void Gfx_LoadTileSet(int x, int y, int size, int dst) {
 int n = func_0209b078(dst, x, y, 4, size, 8, 1);
    func_0209b570(dst, x - 2, y);
    func_0209b3d8(dst, x + 6 - n, y, 5, 0x7e);
}

// 0x0209CAB0: same, but only one run (kind 1, mode 3/0).
void Gfx_LoadTileSetB(int x, int y, int size, int dst) {
 func_0209b1e0(dst, x, y, 1, size, 3, 0);
}

// 0x0209CAF0..0x0209CC30: map a run of text/graphics. `flag` selects between the plain run
// (Gfx_MapA) and the boxed run (Gfx_MapB with a mode and opcode). Same body, different constants.
// rom: 0x0209caf0 MapRange6E
void MapRange6E(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 1, 0x6e);
    }
}

// rom: 0x0209cb40 MapRange70
void MapRange70(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 1, 0x70);
    }
}

// rom: 0x0209cb90 MapRange72
void MapRange72(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 3, 0x72);
    }
}

// rom: 0x0209cbe0 MapRange74
void MapRange74(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 3, 0x74);
    }
}

// rom: 0x0209cc30 MapRange76
void MapRange76(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 4, 0x76);
    }
}

// 0x0209CC80..0x0209CE48: three more run mappers selected by a 4-way `mode` argument; mode 0
// does nothing, modes 1..3 pick the run width. The opcode in the last argument differs per family.
// rom: 0x0209cc80 MapMode7B
void MapMode7B(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7b); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7b); break;
        case 3: func_0209b680(dst, chr, len, 5, 0x7b); break;
    }
}

// rom: 0x0209cd18 MapMode7C
void MapMode7C(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7c); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7c); break;
        case 3: func_0209b680(dst, chr, len, 7, 0x7c); break;
    }
}

// rom: 0x0209cdb0 MapMode7D
void MapMode7D(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7d); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7d); break;
        case 3: func_0209b680(dst, chr, len, 6, 0x7d); break;
    }
}

// ---- "m2d"-style command word builders (used by the manual / text panes) -------------------

// 0x0209CE48: word0 = extra | (flags & 0xff) | ((value << 23) >> 7); word1 = (attr | 0x400) |
// (size << 12); writes them to `out` (a 6-byte command) and returns 1.
// rom: 0x0209ce48 Dl_MakeCmd
extern "C" int Dl_MakeCmd(u32 value, u32 flags, u32 attr, u32 size, u32 extra, u8* out) {
    u32* p = (u32*)out;
    p[0] = extra | (flags & 0xff) | ((value << 23) >> 7);
    ((u16*)p)[2] = (attr | 0x400) | (size << 12);
    return 1;
}

// 0x0209CE7C: same, but the second halfword of the command is ORed in as well.
extern "C" int Dl_MakeCmdEx(u32 value, u32 flags, u32 attr, u32 size, u32 extra, u8* out, u32 extra2) {
    u32* p = (u32*)out;
    p[0] = extra | (flags & 0xff) | ((value << 23) >> 7) | extra2;
    ((u16*)p)[2] = (attr | 0x400) | (size << 12);
    return 1;
}

// 0x0209CEB8: fixed-size command with value 320 and attribute word 0x80004000.
extern "C" int Dl_MakeCmd80(u32 value, u32 flags, u32 size, u8* out) {
    return Dl_MakeCmd(value, flags, 320, size, 0x80004000, out);
}
// 0x0209CEE4: draw the current cell of a cell animation. Converts it to up to 4 OAM records at
// `dst`, translated by the {a0,a1} pair (a caller local at sp+0xc, passed by address), ticks the
// animation by `cb`, then gives each emitted record OBJ priority 1 (attr2 bits 10-11).
// The maker takes 7 arguments; the pair is NOT two extra stack arguments.
struct TextSrc { u8 pad0[0x30]; void* cell; };   // cell animation (SDK NNSG2dCellAnimation, inferred); +0x30 = current cell
extern "C" int  NNSi_G2dMakeCellToOams(u8* dst, int max, void* cell, void* mtx, int* trans, u16 affine, int dbl);  // 0x020C40A4
extern "C" void NNS_G2dTickCellAnimation(TextSrc* anim, int frames);                                                  // 0x020C4064

extern "C" int func_0209cee4(int a0, int a1, TextSrc* src, u8* dst, int cb) {
    int i, n;   // `i` first: it takes r4 (shared with the zero arguments), `n` r5
    int pair[2];
    pair[0] = a0;
    pair[1] = a1;
    n = NNSi_G2dMakeCellToOams(dst, 4, src->cell, 0, pair, 0, 0);
    NNS_G2dTickCellAnimation(src, cb);
    for (i = 0; i < n; i++) {
        u16* w = (u16*)(dst + i * 8 + 4);
        *w = (*w & ~0xc00) | 0x400;
    }
    return n;
}

// 0x0209CF68..0x0209CF98: a small byte-keyed table at 0x0217D1B4 shared by the screens.
extern "C" void func_020a2df4(int a, int b); // 0x020A2DF4
void Panel_Reset(int a) { func_020a2df4(a, 0); }
// rom: 0x0209cf78 Panel_Set
void Panel_Set(int i, int v) { gPanelValues[i] = v; }

// rom: 0x0209cf88 Panel_Get
int Panel_Get(int i) { return gPanelValues[i]; }

// 0x0209CF98: build a whole screen panel from a packed layout word. `cfg->flags` bit n selects
// the run at slot n; the panel occupies three rows starting at `base`.
struct PanelCfg { u32 flags; u32 f4; u32 f8; u32 f0c; };
extern "C" int func_0209b394(int dst, int chr, int len, int a, int b); // Gfx_FillB
extern "C" int func_0209b508(int a, int b, int c, int d, int e, u16 f); // Panel_Commit

void Panel_Build(int slot, int a1, PanelCfg* cfg, int base, u16 extra) {
    Gfx_LoadTileSet(21, base + 6, cfg->f0c, slot);
    func_0209b3d8(slot, 19, base + 4, 3, 0x78);
 func_0209b394(slot, 21, base + 5, 1, 0x55);
    Gfx_LoadTileSetB(22, base + 5, cfg->f8, slot);

    MapRange6E(8, base + 6, (cfg->flags << 27) >> 31, slot);
    MapRange70(10, base + 6, (cfg->flags << 26) >> 31, slot);
    int two = 2;
    MapRange72(two, base + 5, (cfg->flags << 25) >> 31, slot);
    MapRange74(13, base + 6, (cfg->flags << 24) >> 31, slot);
    MapRange76(15, base + 6, (cfg->flags << 23) >> 31, slot);
    MapMode7B(26, base + 4, (cfg->flags << 21) >> 30, slot);
    MapMode7C(27, base + 4, (cfg->flags << 19) >> 30, slot);
    MapMode7D(28, base + 4, (cfg->flags << 17) >> 30, slot);
    func_0209b508(a1, two, base + 4, 28, 4, extra);
}


// ---- screen-5 pane animation and deferred VRAM submission -------------------------------
extern "C" int Game_IsBusy(void); // 0x0208DE54
extern "C" void func_020a31ac(int index, void* state); // 0x020A31AC
extern "C" int func_0209b4c0(int dst, int mode, int x, int y, int width); // 0x0209B4C0
extern "C" void func_020c36fc(void* sub, void* oam, u16 count); // 0x020C36FC
extern "C" void Cache_Flush(const void* p, u32 n); // 0x020184B8
extern "C" void Vram_LoadScr(int bank, const void* src, u32 off, u32 n); // 0x0209DA7C

struct C0Pane {
    s32 dst;
    s32 off;
    u32 unk8;
    u32 stateIndex;
    u32 frame;
    u32 pulse;
};
extern "C" C0Pane g_0217D0EC[]; // g_sub+0x2eb0, four 24-byte pane descriptors
extern "C" C0Pane g_0217D104[]; // second pane descriptor

struct C0PaneState {
    u32 active : 1;
    u32 pulse : 1;
    u32 kind : 2;
    u32 d : 1, e : 1, f : 1, g : 1, h : 1, i : 2, j : 2, k : 2;
    int pad;
    int f8;
    int f12;
    u32 f16;
};

struct C0ObjTick {
    u32 id;
    s32 slot;
    u32 size;
    void* anim;
};

// 0x0209D128: update four animated panes, flush both screen maps, and queue them.
extern "C" asm int func_0209d128(int mode, int screen)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2c
    ldr r3, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldr r10, =REGW(0x217d348, 0x217d328, 0x217d408)
    ldr r4, [r3, #0xb0]
    ldr r2, [r10]
    add r4, r4, #0xc
    str r4, [r2, #0x934]
    str r0, [sp, #8]
    mov r2, #0
    ldr r0, [r3, #0xd0]
    str r2, [sp, #0x1c]
    str r1, [sp, #0xc]
    mov r11, r2
    str r0, [sp, #0x20]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldr r4, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    moveq r11, #1
    mov r8, #0
_L209d17c:
    ldr r0, =REGW(0x217d0ec, 0x217d0cc, 0x217d1ac)
    mov r1, #0x18
    mla r7, r8, r1, r0
    mov r0, #0x14
    mul r5, r8, r0
    ldr r1, [r10]
    ldr r2, [r7, #0xc]
    add r0, r1, #0x64
    ldr r1, =REGW(0x217a41c, 0x217a3fc, 0x217a4dc)
    add r6, r0, #0x400
    add r1, r1, r2, lsl #4
    str r1, [sp, #0x18]
    mov r0, r8
    add r1, r6, r5
    bl func_020a31ac
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L209d1d8
    cmp r8, #0
    ldrgt r0, [r6, r5]
    bicgt r0, r0, #1
    strgt r0, [r6, r5]
_L209d1d8:
    ldr r0, [r6, r5]
    mov r1, r0, lsl #0x1f
    movs r1, r1, lsr #0x1f
    bne _L209d260
    add r0, r4, r8, lsl #2
    add r1, r0, #0x2000
    ldr r0, [r1, #0xf2c]
    mov r3, #0x1c
    cmp r0, #0
    moveq r0, #0xf0
    streq r0, [r1, #0xf3c]
    ldr r0, [r6, r5]
    mov r5, r8, lsl #2
    mov r0, r0, lsl #0x1f
    mov r1, r0, lsr #0x1f
    add r0, r4, r8, lsl #2
    add r0, r0, #0x2000
    str r1, [r0, #0xf28]
    mov r0, #4
    str r0, [sp]
    ldr r0, [r10]
    mov r1, #2
    ldr r0, [r0, #0x934]
    add r2, r5, #4
    bl func_0209b4c0
    mov r0, #4
    str r0, [sp]
    ldr r0, [sp, #0x20]
    add r2, r5, #4
    add r0, r0, #0xc
    mov r1, #2
    mov r3, #0x1c
    bl func_0209b4c0
    b _L209d5d8
_L209d260:
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1e
    str r0, [r7, #0xc]
    ldr r0, [sp, #0x1c]
    add r0, r0, #1
    str r0, [sp, #0x1c]
    mov r0, r8, lsl #2
    str r0, [sp, #0x14]
    add r0, r4, r8, lsl #2
    str r0, [sp, #0x10]
    add r0, r0, #0x328
    add sb, r0, #0x2c00
    ldr r0, [sp, #0x10]
    add r0, r0, #0x2000
    ldr r0, [r0, #0xf28]
    cmp r0, #0
    bne _L209d2ac
    mov r0, r8
    bl _Z11Panel_Reseti
_L209d2ac:
    ldr r1, [r6, r5]
    ldr r0, [sp, #0x10]
    mov r1, r1, lsl #0x1f
    mov r1, r1, lsr #0x1f
    add r0, r0, #0x33c
    str r1, [sb]
    add sb, r0, #0x2c00
    ldr r0, [sp, #0x10]
    add r0, r0, #0x2000
    ldr r0, [r0, #0xf3c]
    cmp r0, #0
    ble _L209d318
    cmp r0, #0x40
    subgt r0, r0, #8
    strgt r0, [sb]
    bgt _L209d318
    cmp r0, #0x20
    subgt r0, r0, #4
    strgt r0, [sb]
    bgt _L209d318
    cmp r0, #0x10
    subgt r0, r0, #2
    strgt r0, [sb]
    bgt _L209d318
    cmp r0, #0
    subgt r0, r0, #1
    strgt r0, [sb]
_L209d318:
    ldr r0, [sp, #8]
    cmp r0, #0
    bne _L209d380
    ldr r0, [r6, r5]
    mov r1, r0, lsl #0x1f
    movs r1, r1, lsr #0x1f
    beq _L209d380
    cmp r11, #0
    beq _L209d34c
    mov r0, #3
    ldr r3, [sp, #0x14]
    str r0, [sp]
    b _L209d368
_L209d34c:
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1e
    add r0, r0, #5
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    ldr r3, [sp, #0x14]
    str r0, [sp]
_L209d368:
    ldr r0, [r10]
    ldr r1, [r4, #0xd0]
    ldr r0, [r0, #0x934]
    add r1, r1, #0xc
    add r2, r6, r5
    bl _Z11Panel_BuildiiP8PanelCfgit
_L209d380:
    ldr r0, [r6, r5]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq _L209d460
    ldr r0, [r7, #0x10]
    ldr r1, =0x88888889
    add r0, r0, #1
    umull r1, r2, r0, r1
    mov r2, r2, lsr #4
    mov r1, #0x1e
    umull r2, r3, r1, r2
    str r0, [r7, #0x10]
    subs r2, r0, r2
    ldreq r0, [r7, #0x14]
    addeq r0, r0, #1
    streq r0, [r7, #0x14]
    ldr r0, [r7, #0x14]
    tst r0, #1
    bne _L209d460
    ldr r0, [sp, #8]
    ldr r1, [r7, #4]
    cmp r0, #0
    ldr r2, [r7]
    ldr r0, [sb]
    mov r1, r1, asr #0xc
    add r0, r0, r2, asr #12
    ldr r2, [sp, #0x18]
    sub r0, r0, #0xc
    ldrh r2, [r2]
    cmpne r8, #0
    addne r0, r0, #0x20
    add r2, r2, #7
    bne _L209d420
    ldr r3, [sp, #0xc]
    cmp r3, #2
    beq _L209d420
    cmp r8, #0
    sub r0, r0, #2
    sub r1, r1, #6
    movgt r2, #0xb
_L209d420:
    ldr r3, [r10]
    add r3, r3, #0x3e0
    bl Dl_MakeCmd80
    str r0, [sp, #0x24]
    ldr r1, [sp, #0x24]
    ldr r3, [r10]
    mov r2, r1, lsl #0x10
    mov r0, r4
    add r1, r3, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r2, [r10]
    ldr r0, [sp, #0x24]
    ldr r1, [r2, #0x460]
    add r0, r1, r0
    str r0, [r2, #0x460]
_L209d460:
    cmp r11, #0
    bne _L209d4e8
    ldr r3, [sp, #0x18]
    ldr r0, [sp, #0xc]
    ldrh r3, [r3]
    cmp r0, #2
    ldr r0, [sb]
    mov ip, #0x4000
    str ip, [sp]
    ldr ip, [r10]
    mov r1, r8, lsl #5
    mov r2, r8, lsl #1
    add ip, ip, #0x3e0
    add r3, r3, #7
    cmpne r8, #0
    movgt r3, #0xb
    add r0, r0, #0x11
    add r1, r1, #0x21
    add r2, r2, #0x104
    str ip, [sp, #4]
    bl Dl_MakeCmd
    str r0, [sp, #0x28]
    ldr r1, [sp, #0x28]
    ldr r3, [r10]
    mov r2, r1, lsl #0x10
    mov r0, r4
    add r1, r3, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r2, [r10]
    ldr r0, [sp, #0x28]
    ldr r1, [r2, #0x460]
    add r0, r1, r0
    str r0, [r2, #0x460]
_L209d4e8:
    ldr r0, [sp, #0xc]
    cmp r0, #2
    bne _L209d5d8
    ldr r0, [sb]
    ldr r2, [r7]
    cmp r11, #0
    subne r0, r0, #6
    add r0, r2, r0, lsl #12
    ldr r1, [r7, #4]
    mov r2, #0
    str r2, [sp]
    ldr r2, [sp, #0x18]
    ldr r3, [r10]
    ldr r2, [r2, #0xc]
    add r3, r3, #0x3e0
    bl func_0209cee4
    mov sb, r0
    ldr r1, [r10]
    mov r2, sb, lsl #0x10
    mov r0, r4
    add r1, r1, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r1, [r10]
    cmp r11, #0
    ldr r0, [r1, #0x460]
    add r0, r0, sb
    str r0, [r1, #0x460]
    beq _L209d5d8
    mov r0, #1
    add r1, r6, r5
    bl func_020a31ac
    ldr r0, [r6, r5]
    mov r1, #0x30000
    mov r0, r0, lsl #0x1c
    mov r2, r0, lsr #0x1e
    ldr r0, =REGW(0x217d104, 0x217d0e4, 0x217d1c4)
    str r2, [r0, #0xc]
    mov r0, #0
    str r0, [sp]
    ldr r0, =REGW(0x217d104, 0x217d0e4, 0x217d1c4)
    ldr r3, [r7]
    ldr r2, [r0, #0xc]
    add r0, r3, #0xa000
    add r2, r4, r2, lsl #4
    ldr r3, [r10]
    ldr r2, [r2, #0x1ec]
    add r3, r3, #0x3e0
    bl func_0209cee4
    mov r5, r0
    ldr r1, [r10]
    mov r2, r5, lsl #0x10
    mov r0, r4
    add r1, r1, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r1, [r10]
    ldr r0, [r1, #0x460]
    add r0, r0, r5
    str r0, [r1, #0x460]
_L209d5d8:
    add r8, r8, #1
    cmp r8, #4
    blt _L209d17c
    ldr r0, [sp, #0xc]
    mov r4, #0
    cmp r0, #2
    bne _L209d618
    ldr r5, =REGW(0x217a41c, 0x217a3fc, 0x217a4dc)
    mov r6, r4
_L209d5fc:
    add r1, r5, r6, lsl #4
    ldr r0, [r1, #0xc]
    ldr r1, [r1, #8]
    bl NNS_G2dTickCellAnimation
    add r6, r6, #1
    cmp r6, #4
    blt _L209d5fc
_L209d618:
    ldr r0, [r10]
    mov r5, #0x600
    ldr r0, [r0, #0x934]
    mov r1, r5
    bl DC_FlushRange
    ldr r0, [r10]
    mov r2, r4
    ldr r1, [r0, #0x934]
    mov r3, r5
    mov r0, #1
    bl Vram_LoadScr
    ldr r0, [sp, #0x20]
    mov r1, r5
    add r0, r0, #0xc
    bl DC_FlushRange
    ldr r0, [sp, #0x20]
    mov r2, r4
    add r1, r0, #0xc
    mov r3, r5
    mov r0, #2
    bl Vram_LoadScr
    ldr r0, [sp, #0x1c]
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// ---- per-object-slot teardown (shared by every screen; the two functions live in the
// 0x0209D6xx range of the ROM but are declared in state.h and called from all clusters) ------
extern void Main_Free(void* p); // 0x0208E188

// 0x0209D690: free the four buffers of object slot `i` (each pair {buffer, parsed view}).
// rom: 0x0209d690 Obj_Free
extern "C" void* g_0217a2b8[][8];   // per-slot object buffers: four {ptr, size} pairs, 0x20 bytes

void Obj_Free(int i) {
    void** f = g_0217a2b8[i];
    if (f[0]) { Main_Free(f[0]); f[0] = 0; f[1] = 0; }
    if (f[2]) { Main_Free(f[2]); f[2] = 0; f[3] = 0; }
    if (f[4]) { Main_Free(f[4]); f[4] = 0; f[5] = 0; }
    if (f[6]) { Main_Free(f[6]); f[6] = 0; f[7] = 0; }
}

// 0x0209D714: the same for a raw gfx block pointer (called with &g_sub.a, i.e. g_sub+0x1C).
void Obj_FreeGfx(void* p) {
    void** f = (void**)p;
    if (f[0]) { Main_Free(f[0]); f[0] = 0; }
    if (f[2]) { Main_Free(f[2]); f[2] = 0; }
    if (f[4]) { Main_Free(f[4]); f[4] = 0; }
    if (f[6]) { Main_Free(f[6]); f[6] = 0; f[7] = 0; }
    if (f[8]) { Main_Free(f[8]); f[8] = 0; }
}
