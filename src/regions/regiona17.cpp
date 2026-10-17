// Cluster 0x0204cb74-0x0204ebdc — map-screen tile-attribute / tilemap block allocator.
// Subsystem identification and evidence: docs/decomp/regiona17.md.
// ROM addresses in the `// rom:` directives are the carve anchors, ascending.
#define EXTERN_C_DECL extern "C"

#include "regiona17.h"
#include "../region.h"

extern "C" void g_0212c7c8(...);
extern "C" u8* data_02103d58[];      // per-layer screen header table
extern "C" u8 data_020fd938[];       // fixed screen header (g_hdr)
extern "C" void func_02015ae4(...);
extern "C" u8 data_02103dc4[];       // PickByte's 8-byte rows (g_byteTab)
extern "C" u8 data_0212c4c8;         // current screen (g_screen)
extern "C" u8 data_021348f4[];       // per-screen busy flags (g_screenBusy)
extern "C" void SDK_0203694(u32 a, u32 b, u32 c);   // 0x02083694 (Thumb)
extern "C" u16 g_021355a0[];         // BG palette shadow (g_blkOut)
extern "C" u16 data_021387a0[];      // RotateRing's scratch ring (g_ring)

// rom: 0x02103cdc (.data) the unit's only .data object, read by MapScreen_Init through r6
// MapScreen_Init selects a 64-byte tile block for each nonzero screen type.
#define gMapScreenTileBlockByType data_02103cdc
// semantic-data: gMapScreenTileBlockByType -- MapScreen_Init type-to-64-byte tile-block index lookup
extern "C" u8 gMapScreenTileBlockByType[20] = {
    0x00, 0x00, 0x04, 0x03, 0x00, 0x01, 0x02, 0x05, 0x07, 0x08,
    0x06, 0x00, 0x07, 0x00, 0x00, 0x09, 0x0a, 0x00, 0x00, 0x00,
};

extern "C" void L_020845b0(...);

extern "C" void MIi_CpuCopyFast(...);

extern "C" void data_020d7d6c(...);

extern "C" u32 Rand32(void);         // 0x0208455C (Thumb)
extern "C" u16 data_02103d48[];      // per-layer entry count
extern "C" Ent8* g_tbl19[];          // 0x02103DA4 (g_layerTab)

extern "C" void MapTile_UpdateLiveTiles(...);
extern "C" Ent8* data_02103d88[];    // per-layer entry table (g_optTab2)
extern "C" void data_02103d68(...);
extern "C" u32 Pad_BitMask(u32 b);

extern "C" void func_0204cc40(...);
extern "C" void func_0204d888(...);
extern "C" void data_02103d78(...);
extern "C" void func_02021df4(u16 tile, u16 flip);

extern "C" void data_020d7d74(...);
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" u32 _Z11Game_IsBusyv(void* ctx);
extern "C" void func_0204d950(...);
extern "C" void Mode2_PaletteByType(...);
extern "C" u32 MapTileAt2(u32 tile, u32 flip);   // 0x02083CA8 (Thumb)

extern "C" void L_02083d00(...);
extern "C" void func_0204d90c(...);
extern "C" void Func_0204d634(...);
extern "C" void func_0204d8c8(...);
extern "C" TileRec Slot50_table[];               // 0x021350B0, end of g_live2 (g_live3)

extern "C" void func_0204cd30(...);
extern "C" void En_table(...);
extern "C" void func_0204d834(...);
extern "C" void Pad_ScanList(...);
extern "C" void func_0204db38(...);
extern "C" void* F_02076858(s32 kind, u8 a, u8 b);
// func_02021a94 called with its first three arguments only (r3 left as is).
#define TileSet3 ((void (*)(s32, u16, u16))func_02021a94)
extern "C" u32 lbl_0208af18(u32 attr);          // 0x0208AF18 (Thumb)

// rom: 0x0204cb74 DrawTileAttr_Pass1
void DrawTileAttr_Pass1(int kind, u32 flags)
{
    u8 n;
    if (g_map.layer != 3) {
        if (g_map.layer < 5) return;
        n = ((u8*)(*(u32*)((u8*)g_tbl19[g_map.layer] + g_map.entry * 8)))[1];
        if (n != 2 && n != 12) return;
    }
    if ((u16)(kind + 0xff43) <= 1) {
        SDK_0203694((u16)(((Rand32() & 0xff) < 0x7f) ? 0xbb : 0xb1), flags, 0x4000);
        return;
    }
    if (kind != 0xcb && kind != 0xbe) return;
    SDK_0203694((u16)(((Rand32() & 0xff) < 0x7f) ? 0xc9 : 0xbf), flags, 0x8000);
}

// rom: 0x0204cc40 DrawTileAttr_Pass2
void DrawTileAttr_Pass2(int kind, u32 flags)
{
    u8 n;
    if (g_map.layer == 3 || g_map.layer == 0) {
        if (kind != 0x82) return;
        SDK_0203694((u16)(((Rand32() & 0xff) < 0x7f) ? 0x81 : 0x80), flags, 0x4000);
        return;
    }
    if (g_map.layer < 5) return;
    n = ((u8*)(*(u32*)((u8*)g_tbl19[g_map.layer] + g_map.entry * 8)))[1];
    if (n != 2 && n != 1 && n != 8 && n != 9 && n != 12 && n != 11) return;
    if (kind != 0x82) return;
    SDK_0203694((u16)(((Rand32() & 0xff) < 0x7f) ? 0x81 : 0x80), flags, 0x4000);
}

// rom: 0x0204cd0c CallEntryHook7
extern "C" void CallEntryHook7(s32 idx)
{
    void (*f)(s32) = (void (*)(s32))GetEntryField(idx, 7);
    if (f) f(idx);
}

// rom: 0x0204cd30 PickTileGroup
void PickTileGroup(int group)
{
    u8* p;
    u8 i;
    s32 n;
    s32 k;
    u8 want;
    u8 c;

    want = (u8)(group << 5);
    p = (u8*)g_tileSlots;
    for (i = 0, n = 0; i < 32; i++) {
        c = p[2];
        p += 4;
        if ((c & 0xe0) == want && (c & 0x1f) == 7) n++;
    }
    k = Rand32() % n;
    p = (u8*)g_tileSlots;
    for (i = 0; i < 32; i++) {
        c = p[2];
        if ((c & 0xe0) == want && (c & 0x1f) == 7) {
            if (k == 0) {
                p[2] = (u8)(c & 0xe0);
                p[3] = 0x10;
            } else {
                p[2] = (u8)((c & 0xe0) | 1);
            }
            k--;
        }
        p += 4;
    }
}

// rom: 0x0204cdd8 MapScreen_Init
asm void MapScreen_Init(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x14
    ldr r0, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    mov r2, #0
    strb r2, [r0, #1]
    ldr r1, =REGW(0x2134954, 0x2134934, 0x2134a14)
    ldr r0, =REGW(0x21348e8, 0x21348c8, 0x21349a8)
    str r2, [r1, #0x10]
    str r2, [r1, #0xc]
    str r2, [r1, #8]
    str r2, [r1, #4]
    str r2, [r1]
    ldr r1, =REGW(0x2134934, 0x2134914, 0x21349f4)
    strb r2, [r0]
    mov r3, r2
_L204ce14:
    add r0, r2, #1
    strb r3, [r1, r2]
    and r2, r0, #0xff
    cmp r2, #8
    blo _L204ce14
    ldr r1, =REGW(0x21348f8, 0x21348d8, 0x21349b8)
    mov r2, #0
_L204ce30:
    add r0, r3, #1
    strb r2, [r1, r3]
    and r3, r0, #0xff
    cmp r3, #4
    blo _L204ce30
    ldr r11, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    ldr r1, =REGW(0x2134968, 0x2134948, 0x2134a28)
    mov sb, #0
_L204ce50:
    add r0, r2, #1
    str sb, [r1, r2, lsl #2]
    and r2, r0, #0xff
    cmp r2, #5
    blo _L204ce50
    strh sb, [r11, #0x12]
    ldrh r0, [r11, #0x12]
    strh r0, [r11, #0x10]
    strh r0, [r11, #0xe]
    strh r0, [r11, #0xc]
    bl func_0207bcd4
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r0, [r0, #0x8c]
    cmp r0, #0
    bne _L204ce90
    bl func_0204d650
_L204ce90:
    bl func_0204df84
    bl func_020572b4
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r0, [r0, #2]
    cmp r0, #0
    ldreq r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    movne r1, #4
    ldreqb r1, [r0, #1]
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    strb r1, [r0, #7]
    ldrb r0, [r11, #1]
    cmp r0, #0
    beq _L204cee4
    ldr r0, =REGW(0x212c4c8, 0x212c4a8, 0x212c588)
    ldr r1, =REGW(0x21348f4, 0x21348d4, 0x21349b4)
    ldrb r0, [r0]
    mov r2, #1
    strb r2, [r1, r0]
    dcd REGW(0xfa00d86f, 0xfa00d86f - 8, 0xfa00d86f - 0x19) // blx func_0208309c
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L204cee4:
    ldr r6, =data_02103cdc
    ldr r8, =REGW(0x21348f8, 0x21348d8, 0x21349b8)
    ldr r4, =0x600c240
    mov r10, #0
    mov r7, #0xa3
    mov r5, #0x40
_L204cefc:
    ldrb r0, [r8, r10]
    cmp r0, #0
    beq _L204cf30
    bl GetGlobalContext
    mov r1, r7
    bl _ZN11GameContext7getDataEj
    mov r3, r0
    add r0, r4, r10, lsl #6
    ldrb r1, [r8, r10]
    mov r2, r5
    ldrb r1, [r6, r1]
    add r1, r3, r1, lsl #6
    dcd REGW(0xfa00dd9f, 0xfa00dd9f - 8, 0xfa00dd9f - 0x19) // blx L_020845b0
_L204cf30:
    add r0, r10, #1
    and r10, r0, #0xff
    cmp r10, #4
    blo _L204cefc
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r0, [r0, #1]
    cmp r0, #1
    beq _L204cfc0
    bl GetGlobalContext
    mov r1, #0xa4
    bl _ZN11GameContext7getDataEj
    ldr r5, =REGW(0x212c504, 0x212c4e4, 0x212c5c4)
    ldr r7, =En_table
    ldrb r2, [r5]
    mov r4, #0x94
    ldr r6, =0x600cc00
    mla r1, r2, r4, r7
    ldrb r1, [r1, #0x8b]
    mov r10, #0x40
    mov r8, r0
    mov r0, r1, lsl #0x1c
    mov r0, r0, lsr #0x1e
    add r0, r8, r0, lsl #7
    mov r1, r6
    mov r2, r10
    bl MIi_CpuCopyFast
    ldrb r3, [r5]
    add r1, r6, #0x400
    mov r2, r10
    mla r0, r3, r4, r7
    ldrb r0, [r0, #0x8b]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1e
    add r0, r8, r0, lsl #7
    add r0, r0, #0x40
    bl MIi_CpuCopyFast
_L204cfc0:
    mov r2, #0
    str r2, [r11, #8]
    ldr r0, =data_020d7d6c
    str r2, [r11, #4]
    ldrh r6, [r0]
    ldrh r5, [r0, #2]
    ldrh r4, [r0, #4]
    ldrh r3, [r0, #6]
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    strh r6, [sp, #0xc]
    ldrb r1, [r0]
    strh r5, [sp, #0xe]
    strh r4, [sp, #0x10]
    strh r3, [sp, #0x12]
    cmp r1, #0
    add r0, sp, #0xc
    bls _L204d044
    ldr r10, =En_table
    ldr r5, =REGW(0x216f82c, 0x216f80c, 0x216f8ec)
    mov r3, #0x94
_L204d010:
    mla r4, r2, r3, r10
    ldrb r7, [r4, #0x8b]
    add r4, r2, #1
    mov r6, r2, lsl #1
    mov r2, r7, lsl #0x1c
    mov r2, r2, lsr #0x1e
    mov r8, r2, lsl #1
    ldrh r7, [r0, r8]
    and r2, r4, #0xff
    cmp r2, r1
    strh r7, [r5, r6]
    strh sb, [r0, r8]
    blo _L204d010
_L204d044:
    cmp r1, #4
    mov r4, #0x4000
    bhs _L204d098
    ldr r2, =REGW(0x216f82c, 0x216f80c, 0x216f8ec)
    add r5, sp, #0xc
_L204d058:
    mov r0, #0
_L204d05c:
    mov r6, r0, lsl #1
    ldrh r3, [r5, r6]
    cmp r3, #0
    movne r0, r1, lsl #1
    strneh r3, [r2, r0]
    movne r0, #0
    strneh r0, [r5, r6]
    bne _L204d088
    add r0, r0, #1
    cmp r0, #4
    blt _L204d05c
_L204d088:
    add r0, r1, #1
    and r1, r0, #0xff
    cmp r1, #4
    blo _L204d058
_L204d098:
    dcd REGW(0xfa00dd2f, 0xfa00dd2f - 8, 0xfa00dd2f - 0x19) // blx Rand32
    ldr r5, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r1, [r5]
    bl func_0200db54
    add r0, r1, #0xf
    mov r0, r0, lsl #0x10
    mov r8, r0, lsr #0x10
    dcd REGW(0xfa00dd28, 0xfa00dd28 - 8, 0xfa00dd28 - 0x19) // blx Rand32
    ldrb r1, [r5]
    bl func_0200db54
    add r0, r1, #0x76
    add r0, r0, #0x100
    mov r0, r0, lsl #0x10
    mov sb, r0, lsr #0x10
    mov r0, #1
    ldr r11, =0x17a
    str r0, [sp, #4]
_L204d0dc:
    ldr r0, [sp, #4]
    mov r6, #0
    mov r0, r0, lsl #4
    mov r5, r0, asr #4
_L204d0ec:
    mov r0, r6, lsl #4
    mov r0, r0, asr #4
    orr r0, r0, r5, lsl #6
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    mov r0, r7
    mov r1, r4
    dcd REGW(0xfa00dae6, 0xfa00dae6 - 8, 0xfa00dae6 - 0x19) // blx MapTileAt2
    mov r10, r0
    cmp r10, #0x15
    bne _L204d128
    mov r0, r8
    mov r1, r7
    mov r2, r4
    bl func_02021a94
_L204d128:
    cmp r10, r11
    bne _L204d140
    mov r0, sb
    mov r1, r7
    mov r2, r4
    bl func_02021a94
_L204d140:
    mov r0, r10
    mov r1, r7
    bl func_0204cb20
    mov r0, r10
    mov r1, r7
    bl MapTile_UpdateLiveTiles
    mov r0, r10
    mov r1, r7
    bl func_0204cc40
    mov r0, r7
    mov r1, #0x8000
    dcd REGW(0xfa00dacd, 0xfa00dacd - 8, 0xfa00dacd - 0x19) // blx MapTileAt2
    mov r1, r7
    bl MapTile_UpdateLiveTiles
    add r0, r6, #1
    and r6, r0, #0xff
    cmp r6, #0x40
    blo _L204d0ec
    ldr r0, [sp, #4]
    mov r6, #0x4000
    add r0, r0, #1
    and r0, r0, #0xff
    str r0, [sp, #4]
    cmp r0, #0x40
    blo _L204d0dc
    mov r0, #1
    str r0, [sp]
_L204d1ac:
    ldr r0, [sp]
    ldr r4, =REGW(0x216f82c, 0x216f80c, 0x216f8ec)
    mov r0, r0, lsl #4
    mov r11, r0, asr #4
    ldr r0, =0x179
    ldr r5, =data_020d7d74
    sub r0, r0, #3
    mov sb, #0
    str r0, [sp, #8]
_L204d1d0:
    mov r0, sb, lsl #4
    mov r0, r0, asr #4
    orr r0, r0, r11, lsl #6
    mov r0, r0, lsl #0x10
    mov r10, r0, lsr #0x10
    mov r0, r10
    mov r1, r6
    dcd REGW(0xfa00daad, 0xfa00daad - 8, 0xfa00daad - 0x19) // blx MapTileAt2
    mov r8, r0
    ldr r0, [sp, #8]
    cmp r8, r0
    blo _L204d23c
    ldr r0, =0x179
    cmp r8, r0
    bhi _L204d23c
    mov r7, #0
_L204d210:
    mov r1, r7, lsl #1
    ldrh r0, [r5, r1]
    cmp r8, r0
    bne _L204d230
    ldrh r0, [r4, r1]
    mov r1, r10
    mov r2, r6
    bl func_02021a94
_L204d230:
    add r7, r7, #1
    cmp r7, #4
    blt _L204d210
_L204d23c:
    sub r0, r8, #0xf
    mov r1, r0, lsl #0x10
    mov r1, r1, lsr #0x10
    cmp r1, #4
    bhs _L204d2c0
    ldr r1, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    ldr r3, [r1, #8]
    ldr r1, =REGW(0x216f934, 0x216f914, 0x216f9f4)
    mov r2, r3, lsl #2
    strh r8, [r1, r2]
    add r1, r1, r3, lsl #2
    strh r10, [r1, #2]
    ldr r1, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    add r2, r3, #1
    str r2, [r1, #8]
    ldr r1, =REGW(0x212c504, 0x212c4e4, 0x212c5c4)
    ldrb r1, [r1]
    cmp r0, r1
    beq _L204d2c0
    sub r0, r10, #0x40
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    mov r1, r6
    dcd REGW(0xfa00da98, 0xfa00da98 - 8, 0xfa00da98 - 0x19) // blx L_02083d00
    cmp r0, #0x43
    cmpne r0, #6
    mov r1, r10
    bne _L204d2b4
    mov r0, #0x13
    b _L204d2b8
_L204d2b4:
    mov r0, #0x14
_L204d2b8:
    mov r2, r6
    bl func_02021a94
_L204d2c0:
    add r0, sb, #1
    and sb, r0, #0xff
    cmp sb, #0x40
    blo _L204d1d0
    ldr r0, [sp]
    mov r5, #0
    add r0, r0, #1
    and r0, r0, #0xff
    str r0, [sp]
    cmp r0, #0x40
    blo _L204d1ac
    mov r0, r5
    bl func_0204cd0c
    mov r4, #1
    mov r0, r4
    bl func_0204cd0c
    mov r0, r5
    bl func_0204cd30
    mov r0, r4
    bl func_0204cd30
    bl func_0204e8e0
    ldr r0, =REGW(0x212c4c8, 0x212c4a8, 0x212c588)
    ldr r1, =REGW(0x21348f4, 0x21348d4, 0x21349b4)
    ldrb r0, [r0]
    strb r4, [r1, r0]
    dcd REGW(0xfa00d75c, 0xfa00d75c - 8, 0xfa00d75c - 0x19) // blx func_0208309c
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0204d380 SetTileCursor
void SetTileCursor(s32 a, s32 b, s32 c)
{
    if (g_map.layer != 1 && g_sel.pend != 0) {
        g_sel.f4 = a + 1;
    }
}

// rom: 0x0204d3ac FlushPendingTiles
asm void FlushPendingTiles(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    ldr r0, [r4, #4]
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldrb r0, [r0]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    bl GetGlobalContext
    mov r1, #0xa4
    bl _ZN11GameContext7getDataEj
    ldr r2, [r4, #4]
    ldr r1, [r4, #8]
    sub r2, r2, #1
    str r0, [sp]
    cmp r1, #0
    and r10, r2, #0xff
    mov sb, #0
    bls _L204d490
    mov r7, #0x4000
    ldr r8, =REGW(0x216f934, 0x216f914, 0x216f9f4)
    mov r11, #0x14
    mov r6, #0x13
    mov r5, r7
_L204d410:
    mov r2, sb, lsl #2
    ldrh r0, [r8, r2]
    sub r1, r0, #0xf
    cmp r10, r1
    beq _L204d470
    add r0, r8, r2
    ldrh r0, [r0, #2]
    mov r1, r7
    sub r0, r0, #0x40
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    dcd REGW(0xfa00da2f, 0xfa00da2f - 8, 0xfa00da2f - 0x19) // blx L_02083d00
    cmp r0, #0x43
    cmpne r0, #6
    add r0, r8, sb, lsl #2
    bne _L204d460
    ldrh r1, [r0, #2]
    mov r0, r6
    mov r2, r5
    b _L204d47c
_L204d460:
    ldrh r1, [r0, #2]
    mov r0, r11
    mov r2, r7
    b _L204d47c
_L204d470:
    add r1, r8, r2
    ldrh r1, [r1, #2]
    mov r2, #0x4000
_L204d47c:
    bl func_02021a94
    ldr r0, [r4, #8]
    add sb, sb, #1
    cmp sb, r0
    blo _L204d410
_L204d490:
    ldr r1, =En_table
    mov r0, #0x94
    mla r4, r10, r0, r1
    ldrb r0, [r4, #0x8b]
    ldr r6, =0x600cc00
    mov r5, #0x40
    mov r0, r0, lsl #0x1c
    mov r3, r0, lsr #0x1e
    ldr r0, [sp]
    mov r1, r6
    mov r2, r5
    add r0, r0, r3, lsl #7
    bl func_02029d88
    ldrb r0, [r4, #0x8b]
    mov r2, r5
    add r1, r6, #0x400
    mov r0, r0, lsl #0x1c
    mov r3, r0, lsr #0x1e
    ldr r0, [sp]
    add r0, r0, r3, lsl #7
    add r0, r0, #0x40
    bl func_02029d88
    ldr r0, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    mov r1, #0
    str r1, [r0, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0204d50c ResetLayerTable
void ResetLayerTable(void)
{
    u8* s = data_02103d58[g_map.layer];
    g_entryPtr[0] = *(u32*)(s + 0x14);
    func_02056f4c(s[1]);
    func_0205715c(s[0]);
    if (GetEntryField(0, 0) != 0) Pad_ScanList(GetEntryField(0, 0), 0, 0, 0);
    func_020572b4();
    data_021348f4[data_0212c4c8] = 1;
    func_0208309c();
}

// rom: 0x0204d5a4 ResetLayerTable_Hdr
void ResetLayerTable_Hdr(void)
{
    u8* s = data_020fd938;
    g_entryPtr[0] = *(u32*)(s + 0x14);
    func_0204c950(s);
    func_02056f4c(s[1]);
    func_0205715c(s[0]);
    if (GetEntryField(0, 0) != 0) Pad_ScanList(GetEntryField(0, 0), 0, 0, 0);
    func_020572b4();
    data_021348f4[data_0212c4c8] = 1;
    func_0208309c();
}

// rom: 0x0204d634 GetEntryField
u32 GetEntryField(s32 idx, s32 field)
{
    u32 p = g_entryPtr[idx];
    if (p == 0) {
        return 0;
    }
    return *(u32*)(p + field * 4);
}

// rom: 0x0204d650 ShuffleSlots
void ShuffleSlots(void)
{
    u32 i;
    u32 j;
    u8  a;

    if (g_map.span != 0) return;
    g_map.cursor2 = 0;
    g_map.cursor = 0;
    for (i = 0; i < 64; i++) {
        g_shuffleA[i] = (u8)i;
        g_shuffleB[i] = (u8)i;
    }
    // Fisher-Yates over both permutations; 0x0200DB54 is _u32_div_f, and `%` reads its r1.
    if (g_map.layer != 5 && g_map.layer != 6) {
        for (i = 0x3f; i != 0; i--) {
            j = Rand32() % i;
            a = g_shuffleA[i];
            g_shuffleA[i] = g_shuffleA[j];
            g_shuffleA[j] = a;
        }
        for (i = 0x3f; i != 0; i--) {
            j = Rand32() % i;
            a = g_shuffleB[i];
            g_shuffleB[i] = g_shuffleB[j];
            g_shuffleB[j] = a;
        }
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                g_shuffleB[i * 3 + j] = i + j * 3;
            }
        }
    }
    Mem_Fill8(0, g_resident, 0x80);
    Mem_Fill8(0, g_pinned, 0x80);
    g_sel.sticky = 0;
}

// rom: 0x0204d788 FillTileSlots
void FillTileSlots(u8 *p, u8 *q, s32 n)
{
    // Declaration order is load-bearing here: it is what puts t in r1 and ip in r12.
    TileRec *t;
    u8 i;
    u8 *ip;
    u16 a;
    u16 b;
    u32 f;

    ip = q + (n - 1) * 2;
    f = (n << 5) & 0xe0;
    t = g_tileSlots;
    for (i = 0; i < 32 && p[0] != 0xff; i++, t++) {
        if (t->attr == 0xffff) {
            a = p[0];
            b = p[1];
            if (n != 0) {
                a += ip[4];
                b += ip[5];
            }
            t->attr = a | (b << 6);
            t->pal = (p[2] & 0x1f) | f;
            t->aux = p[3];
            p += 4;
        }
    }
}

// rom: 0x0204d834 RegisterResident
s32 RegisterResident(u32 v)
{
    u8  i;
    u8  n;
    u32 e;

    i = 0;
    n = i;
    for (;;) {
        e = g_resident[i];
        if (e == v) {
            return 0;
        }
        if (e == 0) {
            break;
        }
        i = (i + 1) & 0xff;
        n = (n + 1) & 0xff;
        if (i >= 32) {
            break;
        }
    }
    if (n < 32) {
        g_resident[n] = v;
    }
    return 1;
}

// rom: 0x0204d888 IsPinned
s32 IsPinned(u32 v)
{
    u8  i;
    u32 e;

    for (i = 0; i < 32; i++) {
        e = g_pinned[i];
        if (e == v) {
            return 0;
        }
        if (e == 0) {
            return 1;
        }
    }
    return 0;
}

// rom: 0x0204d8c8 InPairTable0
s32 InPairTable0(s32 a, s32 b)
{
    u32 i;
    u16 k;

    for (i = 0; i < 2; i += 2) {
        k = ((u16*)g_pair0)[i];
        if (a == k && b == ((u16*)g_pair0)[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// rom: 0x0204d90c InPairTable1
s32 InPairTable1(s32 a, s32 b)
{
    u32 i;
    u16 k;

    for (i = 0; i < 2; i += 2) {
        k = ((u16*)g_pair1)[i];
        if (a == k && b == ((u16*)g_pair1)[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// rom: 0x0204d950 FindEntry
u16* FindEntry(u16* p, u32 bits)
{
    u8 mode = PickByte();
    u8 v;
    Ent8* e;
    u8* q;
    if (g_map.resident != 0 && g_map.flag8F == 0) {
        u32 sm = g_map.scanMode;
        for (;;) {
            u32 c = g_map.cursor2;
            while (g_shuffleA[c] >= data_02103d48[g_map.layer]) {
                c = (c + 1) & 0x3f;
                g_map.cursor2 = c;
            }
            v = g_shuffleA[c];
            e = data_02103d88[g_map.layer] + v;
            if (sm != e->flags >> 30) continue;
            if (e->flags & (1 << (bits & 0x1f))) continue;
            q = (u8*)e->p;
            if (q[2] != g_map.f00) continue;
            if (!IsPinned((u32)e)) continue;
            return (u16*)q;
        }
    }
    for (;;) {
        do {
            g_map.cursor2 = (g_map.cursor2 + 1) & 0x3f;
        } while (g_shuffleA[g_map.cursor2] >= data_02103d48[g_map.layer]);
        v = g_shuffleA[g_map.cursor2];
        e = data_02103d88[g_map.layer] + v;
        if (mode != e->flags >> 30) continue;
        g_map.scanMode = mode;
        if (e->flags & (1 << (bits & 0x1f))) continue;
        q = (u8*)e->p;
        if (q[2] != g_map.f00) continue;
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
            if (!InPairTable1(g_map.layer, *(u16*)q)) continue;
            if (!RegisterResident((u32)e)) continue;
            return (u16*)q;
        }
        if (!RegisterResident((u32)e)) continue;
        return (u16*)q;
    }
}

// rom: 0x0204daf4 PickByte
u8 PickByte(void)
{
    u8* p;
    if (g_map.layer == 2) p = data_02103dc4 + (g_map.variant + 3) * 8;
    else p = data_02103dc4 + (g_map.aux6 - 1) * 8;
    return p[Rand32() & 7];
}

// rom: 0x0204db38 BindLayerEntries
// The ROM passes the slot index and the two script bytes as u8 to these callees.
#define FieldU8 ((u32 (*)(u8, s32))GetEntryField)
#define ScanU8 ((void (*)(u32, u8, u8, u8))Pad_ScanList)
#define FillU8 ((void (*)(u32, u8*, u8))FillTileSlots)
void BindLayerEntries(u8* p, u32 q)
{
    u8 saved = g_map.cursor2;
    u8 i;
    if (g_map.resident == 0) {
        for (i = 0; i < 32; i++) g_pinned[i] = g_resident[i];
    }
    for (i = 0; i < p[2]; i++) {
        u16* e = FindEntry((u16*)p, q);
        if (i == 0 && g_map.resident == 0) saved = g_map.cursor2;
        *(u16*)((u8*)&g_sel + 2) = e[0];
        g_entryPtr[i + 1] = *(u32*)(e + 2);
        func_020571fc(e[0], p[i * 2 + 4], p[i * 2 + 5]);
        if (FieldU8(i + 1, 0)) ScanU8(FieldU8(i + 1, 0), p[i * 2 + 4], p[i * 2 + 5], i + 1);
        if (FieldU8(i + 1, 1)) ScanU8(FieldU8(i + 1, 1), p[i * 2 + 4], p[i * 2 + 5], i + 1);
        if (FieldU8(i + 1, 3)) FillU8(FieldU8(i + 1, 3), p, i + 1);
    }
    g_map.cursor2 = saved;
}

// rom: 0x0204dcc4 SelectEntry
asm Ent8 * SelectEntry(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r4, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldr r2, =REGW(0x216f820, 0x216f800, 0x216f8e0)
    ldrb r0, [r4, #0x8c]
    ldr r7, =g_tbl19
    cmp r0, #0
    ldrb r0, [r4, #2]
    beq _L204dd9c
    cmp r0, #0
    beq _L204dd78
    ldrb r1, [r2]
    tst r1, #0x10
    beq _L204dd34
    ldrb r0, [r4]
    sub r2, r0, #2
    cmp r0, #2
    movlo r2, #0
    mov r3, r2, lsl #3
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    and r3, r3, #0xff
    ldrb r2, [r0, #0x4f]
    and r2, r2, #0xf
    add r2, r3, r2
    ldr r3, [r7, #0x1c]
    add r2, r2, #1
    strb r1, [r0, #0x4f]
    add r0, r3, r2, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204dd34:
    tst r1, #0x20
    ldrne r0, [r7, #0x1c]
    strneb r1, [r4, #0x4f]
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    tst r1, #0x40
    ldreq r0, [r7, #0x1c]
    streqb r1, [r4, #0x4f]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    ldrb r2, [r4, #4]
    ldrb r0, [r4]
    ldr r3, [r7, #0x10]
    sub r2, r2, #1
    sub r0, r0, #2
    add r0, r2, r0, lsl #1
    strb r1, [r4, #0x4f]
    add r0, r3, r0, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204dd78:
    ldrb r0, [r4, #5]
    ldrb r1, [r4, #1]
    cmp r0, #0
    ldrne r0, =data_02103d68
    ldrne r0, [r0, r1, lsl #2]
    ldreq r1, [r7, r1, lsl #2]
    ldreqb r0, [r4, #0x48]
    addeq r0, r1, r0, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204dd9c:
    cmp r0, #0
    beq _L204de28
    ldrb r1, [r4, #0x4f]
    tst r1, #0x10
    beq _L204dde4
    ldrb r0, [r4]
    cmp r0, #2
    subhs r0, r0, #2
    movlo r0, #0
    mov r0, r0, lsl #3
    and r3, r0, #0xff
    and r0, r1, #0xf
    add r0, r3, r0
    ldr r3, [r7, #0x1c]
    add r0, r0, #1
    strb r1, [r2]
    add r0, r3, r0, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204dde4:
    tst r1, #0x20
    ldrne r0, [r7, #0x1c]
    strneb r1, [r2]
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    tst r1, #0x40
    ldreq r0, [r7, #0x1c]
    streqb r1, [r2]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    ldrb r3, [r4, #4]
    ldrb r0, [r4]
    ldr r4, [r7, #0x10]
    sub r3, r3, #1
    sub r0, r0, #2
    add r0, r3, r0, lsl #1
    strb r1, [r2]
    add r0, r4, r0, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204de28:
    ldrb r0, [r4, #5]
    cmp r0, #0
    ldrneb r1, [r4, #1]
    ldrne r0, =data_02103d68
    ldrne r0, [r0, r1, lsl #2]
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    ldrb r0, [r4, #1]
    add r0, r0, #0xfb
    and r0, r0, #0xff
    cmp r0, #1
    bhi _L204deb8
    ldrb r0, [r4, #4]
    cmp r0, #0
    ldrneb r0, [r4, #0x48]
    addne r0, r0, #3
    strneb r0, [r4, #0x48]
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r0, [r0, #0x48]
    cmp r0, #9
    blo _L204dea0
    ldr r6, =REGW(0x212c810, 0x212c7f0, 0x212c8d0)
    ldr r3, =0x38e38e39
    ldrb r4, [r6]
    mov r2, #9
    mov r0, r4, lsr #0x1f
    smull r1, r5, r3, r4
    add r5, r0, r5, asr #1
    smull r0, r1, r2, r5
    sub r5, r4, r0
    strb r5, [r6]
_L204dea0:
    ldr r0, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    ldrb r1, [r0, #1]
    ldrb r0, [r0, #0x48]
    ldr r1, [r7, r1, lsl #2]
    add r0, r1, r0, lsl #3
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204deb8:
    bl func_0204daf4
    ldr r6, =REGW(0x2134a28, 0x2134a08, 0x2134ae8)
    ldr r5, =data_02103d78
    mov r8, r0
_L204dec8:
    ldrb r0, [r4, #0x49]
    add r0, r0, #1
    and r0, r0, #0x3f
    strb r0, [r4, #0x49]
    ldrb r1, [r4, #1]
    ldrb r2, [r6, r0]
    mov r0, r1, lsl #1
    ldrh r0, [r5, r0]
    cmp r2, r0
    bge _L204dec8
    strb r2, [r4, #0x48]
    ldr r0, [r7, r1, lsl #2]
    and r1, r2, #0xff
    add sb, r0, r1, lsl #3
    ldr r0, [sb, #4]
    cmp r8, r0, lsr #30
    bne _L204dec8
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L204df4c
    ldr r1, [sb]
    ldrb r0, [r4, #1]
    ldrb r1, [r1]
    bl func_0204d8c8
    cmp r0, #0
    beq _L204dec8
    mov r0, sb
    bl func_0204d834
    cmp r0, #0
    beq _L204dec8
    mov r0, sb
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L204df4c:
    mov r0, sb
    bl func_0204d834
    cmp r0, #0
    beq _L204dec8
    mov r0, sb
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x0204df84 ApplyEntry
void ApplyEntry(void)
{
    Ent8* e = SelectEntry();
    u8* s = (u8*)e->p;
    u32 f = e->flags;
    ((void (*)(Ent8*))Mode2_PaletteByType)(e);
    if (g_map.flag8E) {
        func_02029b38(2);
        func_02029fe8(0x10);
        *(u16*)0x05000000 = 0;
        g_021355a0[0] = 0;
    }
    g_map.mode = (s[1] == 4);
    g_entryPtr[0] = *(u32*)(s + 0x14);
    g_map.pad4C[0] = s[3];
    func_0204c950(s);
    func_02056f4c(s[1]);
    func_0205715c(s[0]);
    g_mapRectX[1] = 0;
    g_mapRectX[0] = g_mapRectX[1];
    g_mapRectX[2] = s[4] << 4;
    g_mapRectX[3] = s[5] << 4;
    if (GetEntryField(0, 0)) Pad_ScanList(GetEntryField(0, 0), 0, 0, 0);
    if (GetEntryField(0, 1)) Pad_ScanList(GetEntryField(0, 1), 0, 0, 0);
    if (GetEntryField(0, 3)) FillTileSlots((u8*)GetEntryField(0, 3), s, 0);
    if (g_map.layer < 5) BindLayerEntries(s, f);
}

// rom: 0x0204e0f8 RotateRing
void RotateRing(u16 *dst, u32 n)
{
    // Declaration order and the reuse of `hi` as the second-half read pointer are both
    // load-bearing for the register assignment.
    u16 *ring;
    u16 q;
    u16 b;
    u16 half;
    u16 *s;
    u16 odd;
    u16 rest;
    u16 a;
    u16 *hi;
    u16 c;
    u16 *s1;
    u16 *s3;
    u16 *s4;

    if (n == 0) {
        return;
    }
    // Interleave the two halves into g_ring (0x021387A0)...
    half = n / 2;
    odd = n % 2;
    q = half;
    if (odd != 0) {
        q = half + 1;
    }
    ring = data_021387a0;
    s = dst;
    hi = dst + q;
    do {
        q--;
        *ring++ = *s++;
        if (half != 0) {
            half--;
            *ring++ = *hi++;
        }
    } while (q != 0);
    // ...then deal the four quarters back out in one of four random orders.
    a = n / 4;
    rest = n % 4;
    b = a;
    c = a;
    q = a;
    if (rest != 0) {
        q = a + 1;
        if (rest > 1) {
            c = q;
            if (rest > 2) {
                b = q;
            }
        }
    }
    s1 = data_021387a0;
    hi = data_021387a0 + q + c - 1;
    s3 = hi + 1;
    s4 = data_021387a0 + n - 1;
    switch (Rand32() & 3) {
    case 0:
        do {
            *dst++ = *s1++;
            q--;
            if (c != 0) {
                *dst++ = *hi--;
                c--;
            }
            if (b != 0) {
                *dst++ = *s3++;
                b--;
            }
            if (a != 0) {
                *dst++ = *s4--;
                a--;
            }
        } while (q != 0);
        break;
    case 1:
        do {
            if (a != 0) {
                *dst++ = *s4--;
                a--;
            }
            if (b != 0) {
                *dst++ = *s3++;
                b--;
            }
            if (c != 0) {
                *dst++ = *hi--;
                c--;
            }
            *dst++ = *s1++;
            q--;
        } while (q != 0);
        break;
    case 2:
        do {
            if (b != 0) {
                *dst++ = *s3++;
                b--;
            }
            *dst++ = *s1++;
            q--;
            if (a != 0) {
                *dst++ = *s4--;
                a--;
            }
            if (c != 0) {
                *dst++ = *hi--;
                c--;
            }
        } while (q != 0);
        break;
    case 3:
        do {
            if (c != 0) {
                *dst++ = *hi--;
                c--;
            }
            if (a != 0) {
                *dst++ = *s4--;
                a--;
            }
            *dst++ = *s1++;
            q--;
            if (b != 0) {
                *dst++ = *s3++;
                b--;
            }
        } while (q != 0);
        break;
    }
}

// rom: 0x0204e3e0 MakeRotTable
u16 *MakeRotTable(u32 first, u32 w, u32 h)
{
    u16 *buf;
    u16 *p;
    u16 n;
    u16 x;
    u16 y;
    u32 v;

    // u16 counters (each ++ truncates); the running tile value is never truncated on entry.
    n = w * h;
    buf = (u16*)func_0202a39c((u16)((n + 1) * 2));
    if (buf == 0) {
        return 0;
    }
    buf[0] = n;
    p = buf + 1;
    v = first;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            *p++ = v;
            v = (u16)(v + 1);
        }
        v = (u16)(v + (u16)(0x40 - w));
    }
    RotateRing(buf + 1, n);
    return buf;
}

// rom: 0x0204e49c GetCachedRot
// The only caller (0x02062C88) zero-extends all three arguments to 16 bits.
Ent12 *GetCachedRot(u16 a, u16 b, u16 c)
{
    u16 i;
    u16 *r;

    for (i = 0; i < 8; i++) {
        if (g_cache[i].k == a && g_cache[i].a == b && g_cache[i].b == c) {
            return &g_cache[i];
        }
    }
    r = MakeRotTable(a, b, c);
    if (r == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (g_cache[i].p == 0) {
            g_cache[i].p = (u32)r;
            g_cache[i].k = a;
            g_cache[i].a = b;
            g_cache[i].b = c;
            g_cache[i].gen = 0;
            return &g_cache[i];
        }
    }
    func_0202a568(r);
    return 0;
}

// rom: 0x0204e58c ClearCache
void ClearCache(void)
{
    u16 i;
    Ent12 *e;

    i = 0;
    do {
        e = g_cache + i;
        e->p = 0;
        e->k = 0;
        e->a = 0;
        e->b = 0;
        i = (u16)(i + 1);
    } while (i < 8);
}

// rom: 0x0204e5d4 SelectPalette
void SelectPalette(void)
{
    u32 layer;

    layer = g_map.layer;
    if (layer >= 5) {
        func_02029fe8(g_palD[*(u8*)(g_layerTab[layer][g_map.entry].p + 1)]);
        return;
    }
    func_02029fe8(g_palC[layer]);
}

// rom: 0x0204e634 BlitTile
void BlitTile(u16 x, u16 y, u32 pal, u32 layer)
{
    u16 a;

    // The X/Y tables interleave per layer (stride 4); the tile index shifts promote u16 to int (asr).
    a = x + g_mapRectX[layer * 2];
    func_02021a94(0x136, (u16)((((u16)(y + g_mapRectY[layer * 2]) >> 4) << 6) | (a >> 4)), pal, a);
}

// rom: 0x0204e690 BlitTileList
void BlitTileList(u8 *p, u32 layer)
{
    u16 x;
    u16 y;
    u16 pal;

    // Named u16 arguments, computed in parameter order: that is what keeps each value in its
    // argument register (the inline-argument spelling allocates the same instructions differently).
    while (*p != 0xff) {
        x = (p[0] << 4) | 8;
        y = ((p[1] << 4) | 8) & 0x3ff;
        pal = (p[1] & 0x80) ? 0x8000 : 0x4000;
        BlitTile(x, y, pal, layer);
        p += 2;
    }
}

// rom: 0x0204e70c ClearLiveTiles
void ClearLiveTiles(void)
{
    Mem_Fill8(0, g_live, 0xc0);
    Mem_Fill8(0, g_live2, 0xc0);
}

// rom: 0x0204e744 AddLiveTile
s32 AddLiveTile(u16 *t, s32 layer)
{
    u8 kind;
    u8 id;

    // 9-bit tile id, 4-bit kind above it. Each list is passed as [base, base + 48): the ROM pools
    // g_live+0xC0 and g_live2 as two separate literals even though they are the same address.
    kind = (t[0] >> 9) & 0xf;
    id = t[0] & 0x1ff;
    if (kind == 6) {
        if (id == 0x5c) {
            if (func_0204e7d4(t, layer, (u16*)g_live, (u16*)(g_live + 48)) != 0) {
                return 0;
            }
        }
        if (id == 8) {
            if (func_0204e7d4(t, layer, (u16*)g_live2, (u16*)(g_live2 + 48)) != 0) {
                return 0;
            }
        }
    }
    return 1;
}

// rom: 0x0204e7d4 AddLiveTileRaw
s32 AddLiveTileRaw(u16 *t, s32 layer, u16 *begin, u16 *end)
{
    TileRec *p;
    u8 a;
    u8 b;
    u16 x;

    // The lists are TileRec[] (stride 4); the first free record (attr == 0) is filled in place.
    a = t[1] >> 8;
    b = t[1];
    for (p = (TileRec*)begin; p < (TileRec*)end; p++) {
        if (p->attr == 0) {
            x = (t[2] & 0x3ff) + g_mapRectX[layer * 2];
            p->attr = (((u16)((t[3] & 0x3ff) + g_mapRectY[layer * 2]) >> 4) << 6) | (x >> 4);
            if ((t[2] & 0xc00) != 0) {
                p->attr |= (u16)((t[2] & 0xc00) << 4);
            } else {
                p->attr |= (u16)((lbl_0208af18(p->attr) != 0) ? 0x8000 : 0x4000);
            }
            p->attr |= (u16)((layer != 0) ? 0x1000 : 0);
            p->pal = a;
            p->aux = b;
            return 1;
        }
    }
    return 0;
}

// rom: 0x0204e8e0 FlushLiveTiles
void FlushLiveTiles(void)
{
    TileRec* p;
    for (p = g_live; p < g_live2; p++) {
        if (p->pal == 0xff) {
            TileSet3(0x136, p->attr & 0xfff, p->attr & 0xc000);
            p->attr |= 0x2000;
        }
    }
}

// rom: 0x0204e958 UpdateLiveTiles
void UpdateLiveTiles(void)
{
    TileRec* p;
    s32 dirty = 0;
    u32 m;
    u32 r;
    for (p = g_live; p < g_live + 48; p++) {
        if (p->attr == 0) break;
        if (!(p->attr & 0x2000)) {
            m = Pad_BitMask(p->pal);
            if (p->pal == 0xff || m == (m & g_blkMask[(p->attr & 0x1000) >> 12])) {
                p->pal = 0xff;
                TileSet3(0x136, p->attr & 0xfff, p->attr & 0xc000);
                func_0204ebdc(p);
                p->attr |= 0x2000;
            }
        }
        if (p->aux != 0xff) {
            m = Pad_BitMask(p->aux);
            if (m == (m & g_blkMask[(p->attr & 0x1000) >> 12])) {
                p->aux = 0xff;
                func_02021df4(p->attr & 0xfff, p->attr & 0xc000);
                r = MapTileAt2((u16)(p->attr & 0xfff), (u16)(p->attr & 0xc000));
                if (r >= 0x176 && r <= 0x179) func_0204eca4(p->attr & 0xfff, r);
                func_0204ebdc(p);
            }
            dirty = 1;
            if (p->pal == 0xff && p->aux == 0xff) p->attr = 0;
        }
    }
    if (dirty) func_0204ec38(g_live, g_live + 48);
    s32 any = 0;
    for (p = g_live2; p < Slot50_table; p++) {
        if (p->attr == 0) break;
        m = Pad_BitMask(p->pal);
        if (m == (m & g_blkMask[(p->attr & 0x1000) >> 12])) {
            u8* e = (u8*)F_02076858(8, p->pal, p->aux | 0x80);
            if (e) {
                *(u16*)(e + 0x32) = ((p->attr & 0x3f) << 4) | 8;
                *(u16*)(e + 0x36) = ((p->attr & 0xfc0) >> 2) | 8;
                e[0x52] = (p->attr & 0x1000) >> 12;
            }
            p->attr = 0;
            any = 1;
        }
    }
    if (any) func_0204ec38(g_live2, Slot50_table);
}
