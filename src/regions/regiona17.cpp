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
extern "C" u8 g_0212c5ac;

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


extern "C" u32 Rand32(void);         // 0x0208455C (Thumb)
extern "C" u16 data_02103d48[];      // per-layer entry count
extern "C" Ent8* g_tbl19[];          // 0x02103DA4 (g_layerTab)

extern "C" void MapTile_UpdateLiveTiles(...);
extern "C" Ent8* data_02103d88[];    // per-layer entry table (g_optTab2)
extern "C" Ent8* data_02103d68[];    // per-layer alternate entry table
extern "C" u32 Pad_BitMask(u32 b);

extern "C" void func_0204cc40(...);
extern "C" void func_0204d888(...);
extern "C" u16 data_02103d78[];      // per-layer entry count
extern "C" void func_02021df4(u16 tile, u16 flip);

extern "C" u16 data_020d7d74[];
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" u32 _Z11Game_IsBusyv(void);
extern "C" void func_0204d950(...);
extern "C" void Mode2_PaletteByType(...);
extern "C" u16 MapTileAt2(u16 tile, u16 flip);   // 0x02083CA8 (Thumb)

extern "C" void L_02083d00(...);
extern "C" void func_0204d90c(...);
extern "C" void Func_0204d634(...);
extern "C" void func_0204d8c8(...);
extern "C" TileRec Slot50_table[];               // 0x021350B0, end of g_live2 (g_live3)

extern "C" void func_0204cd30(...);
extern "C" PlayerRec En_table[];
extern "C" void func_0204d834(...);
extern "C" void Pad_ScanList(...);
extern "C" void func_0204db38(...);
extern "C" void* F_02076858(s32 kind, u8 a, u8 b);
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
extern "C" u8 data_021348f8[];
extern "C" u8 data_02134934[];
extern "C" u8 data_0212c504;
void Ent5_ClearKeys(void);
extern "C" u16 data_0216f82c[];
extern "C" void data_020d7d6c(...);
// Sets up the map screen: clears its state, applies the selected map entry, uploads the tile graphics
// that depend on the map and on the local player's colour, then walks the map twice. The first walk
// resolves the randomised tiles; the second assigns the player-colour tiles, records every player's
// start tile for FlushPendingTiles and hides the start tiles of the other players.
void MapScreen_Init(void)
{
    struct PendingTile { u16 tile; u16 pos; };
    struct Position {
        // Packed map position: x in bits 0-5, y in bits 6-11.
        static u16 pack(s32 x, s32 y) {
            return ((x << 4) >> 4) | (((y << 4) >> 4) << 6);
        }
    };
    struct ColorTiles { u16 values[4]; } unusedColorTiles;
    s32 i;  // loop counter, then the tile being looked at
    u8 count;
    u16 randomStartTile;
    s32 randomColorTile;
    g_sel.skip = 0;
    g_blkMask[0] = g_blkMask[1] = g_blkMask[2] = g_blkMask[3] = g_blkMask[4] = 0;
    g_blkClear = 0;
    for (i = 0; (u8)i < 8; i = (u8)(i + 1)) data_02134934[i] = 0;
    for (i = 0; (u8)i < 4; i = (u8)(i + 1)) data_021348f8[i] = 0;
    for (i = 0; (u8)i < 5; i = (u8)(i + 1)) g_entryPtr[i] = 0;
    g_sel.pal[3] = 0;
    g_sel.pal[0] = g_sel.pal[1] = g_sel.pal[2] = g_sel.pal[3];
    Ent5_ClearKeys();
    if (((MapState*)g_0212c7c8)->resident == 0) ShuffleSlots();
    ApplyEntry();
    func_020572b4();
    ((MapState*)g_0212c7c8)->aux7 = ((MapState*)g_0212c7c8)->mode ? 4 : ((MapState*)g_0212c7c8)->layer;
    if (g_sel.skip) {
        data_021348f4[data_0212c4c8] = 1;
        func_0208309c();
        return;
    }
    // Upload one 64-byte tile block for each of the four typed slots in use.
    for (i = 0; (u8)i < 4; i = (u8)(i + 1)) {
        if (data_021348f8[i]) {
            u8* tileBlocks = (u8*)((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0xa3);
            L_020845b0((void*)(0x0600c240 + (i << 6)), tileBlocks + (gMapScreenTileBlockByType[data_021348f8[i]] << 6), 0x40);
        }
    }
    // Upload the two rows of the local player's coloured tile.
    if (((MapState*)g_0212c7c8)->layer != 1) {
        u8* colorBlocks = (u8*)((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0xa4);
        MIi_CpuCopyFast(colorBlocks + (En_table[data_0212c504].half << 7), (void*)0x0600cc00, 0x40);
        MIi_CpuCopyFast(colorBlocks + (En_table[data_0212c504].half << 7) + 0x40, (void*)0x0600d000, 0x40);
    }
    g_sel.f4 = g_sel.pend = 0;
    // Colour tiles go to the players in order, then the unused colours fill the remaining entries.
    unusedColorTiles = *(struct ColorTiles*)data_020d7d6c;
    count = ((MapState*)g_0212c7c8)->f00;
    for (i = 0; (u8)i < count; i = (u8)(i + 1)) {
        u32 color = En_table[i].half;
        data_0216f82c[i] = unusedColorTiles.values[color];
        unusedColorTiles.values[color] = 0;
    }
    for (; count < 4; count++) {
        for (int j = 0; j < 4; j++) {
            if (unusedColorTiles.values[j]) {
                data_0216f82c[count] = unusedColorTiles.values[j];
                unusedColorTiles.values[j] = 0;
                break;
            }
        }
    }
    randomStartTile = Rand32() % ((MapState*)g_0212c7c8)->f00 + TILE_PLAYER_START;
    randomColorTile = (u16)(Rand32() % ((MapState*)g_0212c7c8)->f00 + TILE_COLOR_FIRST);
    for (u32 y = 1; y < MAP_SIZE_TILES; y = (u8)(y + 1)) {
        for (u32 x = 0; x < MAP_SIZE_TILES; x = (u8)(x + 1)) {
            u16 pos = Position::pack(x, y);
            i = MapTileAt2(pos, MAP_LAYER_1);
            if (i == TILE_RANDOM_PLAYER_START) func_02021a94(randomStartTile, pos, MAP_LAYER_1);
            if (i == TILE_RANDOM_COLOR) func_02021a94(randomColorTile, pos, MAP_LAYER_1);
            func_0204cb20(i, pos);
            DrawTileAttr_Pass1(i, pos);
            DrawTileAttr_Pass2(i, pos);
            DrawTileAttr_Pass1(MapTileAt2(pos, MAP_LAYER_2), pos);
        }
    }
    for (u32 y = 1; y < MAP_SIZE_TILES; y = (u8)(y + 1)) {
        int j; u32 tile; u16 pos; u32 x;
        for (x = 0; x < MAP_SIZE_TILES; x = (u8)(x + 1)) {
            pos = Position::pack(x, y);
            tile = MapTileAt2(pos, MAP_LAYER_1);
            if (tile >= TILE_COLOR_FIRST && tile <= TILE_COLOR_LAST) {
                for (j = 0; j < 4; j++)
                    if (tile == ((u16*)data_020d7d74)[j]) func_02021a94(data_0216f82c[j], pos, MAP_LAYER_1);
            }
            s32 player = tile - TILE_PLAYER_START;
            if ((u16)player < 4) {
                s32 pendingCount = ((SelEnt*)&g_sel)->pend;
                u8* pendingTiles = (u8*)REGW(0x0216f934, 0x0216f914, 0x0216f9f4);
                u32 byteOffset = (u32)pendingCount * sizeof(PendingTile);
                PendingTile* pending = (PendingTile*)((u32)pendingTiles + byteOffset);
                pending->tile = tile;
                pending->pos = pos;
                ((SelEnt*)&g_sel)->pend = pendingCount + 1;
                if (player != data_0212c504) {
                    u32 above = ((u32 (*)(u16, u32))L_02083d00)((u16)(pos - MAP_ROW), MAP_LAYER_1);
                    if (above == TILE_ABOVE_START_B || above == TILE_ABOVE_START_A)
                        func_02021a94(TILE_START_HIDDEN_TOP, pos, MAP_LAYER_1);
                    else
                        func_02021a94(TILE_START_HIDDEN, pos, MAP_LAYER_1);
                }
            }
        }
    }
    CallEntryHook7(0);
    CallEntryHook7(1);
    PickTileGroup(0);
    PickTileGroup(1);
    FlushLiveTiles();
    data_021348f4[data_0212c4c8] = 1;
    func_0208309c();
}

// rom: 0x0204d380 SetTileCursor
void SetTileCursor(s32 a, s32 b, s32 c)
{
    if (g_map.layer != 1 && g_sel.pend != 0) {
        g_sel.f4 = a + 1;
    }
}

// rom: 0x0204d3ac FlushPendingTiles
#pragma push
#pragma opt_propagation off
void FlushPendingTiles(void)
{
    if (g_sel.f4 == 0) return;
    if (g_0212c5ac != 0) return;
    u32 base = ((u32 (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0xa4);
    u32 i;
    u32 idx = g_sel.f4;
    idx = (u8)(idx - 1);
    i = 0;
    if (i < g_sel.pend) do {
        u16 a0 = g_pend[i][0];
        if (idx != (u32)(a0 - 0xf)) {
            u32 r = ((u32 (*)(int, int))L_02083d00)((u16)(g_pend[i][1] - 0x40), 0x4000);
            if (r == 0x43 || r == 6) func_02021a94(0x13, g_pend[i][1], 0x4000);
            else func_02021a94(0x14, g_pend[i][1], 0x4000);
        } else func_02021a94(a0, g_pend[i][1], 0x4000);
        i++;
    } while (i < g_sel.pend);
    PlayerRec* e = (PlayerRec*)En_table + idx;
    func_02029d88((const void*)(base + e->half * 0x80), (void*)0x600cc00, 0x40);
    func_02029d88((const void*)(base + e->half * 0x80 + 0x40), (void*)0x600d000, 0x40);
    g_sel.f4 = 0;
}
#pragma pop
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

// Picks the block of tiles for a gap of a map (`mapFlags`: the map's MapEntryFlags): of the random difficulty, made
// for this many players, allowed in that map and not used before. When the level is started again (`resident`), it
// looks from the block the cursor was left on, with the difficulty of that time, to give the same block back.
u16* FindEntry(u16* map, u32 mapFlags)
{
    u8 difficulty = Map_PickDifficulty();
    u8 index;
    Ent8* entry;
    MapBlock* block;
    if (g_map.resident != 0 && g_map.flag8F == 0) {
        u32 lastDifficulty = g_map.scanMode;
        for (;;) {
            u32 cursor = g_map.cursor2;
            while (gBlockOrder[cursor] >= gStageBlockCounts[g_map.stage]) {
                cursor = (cursor + 1) & MAP_ORDER_MASK;
                g_map.cursor2 = cursor;
            }
            index = gBlockOrder[cursor];
            entry = gStageBlocks[g_map.stage] + index;
            if (lastDifficulty != entry->flags >> MAP_ENTRY_DIFFICULTY_SHIFT) continue;
            if (entry->flags & (1 << (mapFlags & MAP_ENTRY_NUMBER))) continue;
            block = (MapBlock*)entry->p;
            if (block->playerCount != g_map.playerCount) continue;
            if (!Map_WasUnusedAtStart((u32)entry)) continue;
            return (u16*)block;
        }
    }
    for (;;) {
        do {
            g_map.cursor2 = (g_map.cursor2 + 1) & MAP_ORDER_MASK;
        } while (gBlockOrder[g_map.cursor2] >= gStageBlockCounts[g_map.stage]);
        index = gBlockOrder[g_map.cursor2];
        entry = gStageBlocks[g_map.stage] + index;
        if (difficulty != entry->flags >> MAP_ENTRY_DIFFICULTY_SHIFT) continue;
        g_map.scanMode = difficulty;
        if (entry->flags & (1 << (mapFlags & MAP_ENTRY_NUMBER))) continue;
        block = (MapBlock*)entry->p;
        if (block->playerCount != g_map.playerCount) continue;
        GetGlobalContext();
        if (Game_IsWireless() == 0) {
            if (!Map_IsBlockAllowed(g_map.stage, block->tiles)) continue;
            if (!Map_MarkUsed((u32)entry)) continue;
            return (u16*)block;
        }
        if (!Map_MarkUsed((u32)entry)) continue;
        return (u16*)block;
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
// Shuffles an array of n u16s in place, like a deck of cards: one riffle through the scratch ring, then the
// four quarters are dealt back one entry at a time, in one of four random orders.
void RotateRing(u16 *dst, u32 n)
{
    // Declaration order and the reuse of `quarter2` as the second-half read pointer are both
    // load-bearing for the register assignment.
    u16 *ring;
    u16 left1; // entries left in the first half, then in quarter 1
    u16 left3;
    u16 leftHigh;
    u16 *low;
    u16 odd;
    u16 rest;
    u16 left4;
    u16 *quarter2;
    u16 left2;
    u16 *quarter1;
    u16 *quarter3;
    u16 *quarter4;

    if (n == 0) {
        return;
    }
    // Interleave the two halves into the ring; the first half gets the odd entry.
    leftHigh = n / 2;
    odd = n % 2;
    left1 = leftHigh;
    if (odd != 0) {
        left1 = leftHigh + 1;
    }
    ring = data_021387a0;
    low = dst;
    quarter2 = dst + left1;
    do {
        left1--;
        *ring++ = *low++;
        if (leftHigh != 0) {
            leftHigh--;
            *ring++ = *quarter2++;
        }
    } while (left1 != 0);
    // Cut the ring into quarters; the remainder goes to quarters 1, 2 and 3, in that order.
    left4 = n / 4;
    rest = n % 4;
    left3 = left4;
    left2 = left4;
    left1 = left4;
    if (rest != 0) {
        left1 = left4 + 1;
        if (rest > 1) {
            left2 = left1;
            if (rest > 2) {
                left3 = left1;
            }
        }
    }
    // Quarters 1 and 3 are read forwards, 2 and 4 backwards from their last entry.
    quarter1 = data_021387a0;
    quarter2 = data_021387a0 + left1 + left2 - 1;
    quarter3 = quarter2 + 1;
    quarter4 = data_021387a0 + n - 1;
    switch (Rand32() & 3) {
    case 0: // 1, 2, 3, 4
        do {
            *dst++ = *quarter1++;
            left1--;
            if (left2 != 0) {
                *dst++ = *quarter2--;
                left2--;
            }
            if (left3 != 0) {
                *dst++ = *quarter3++;
                left3--;
            }
            if (left4 != 0) {
                *dst++ = *quarter4--;
                left4--;
            }
        } while (left1 != 0);
        break;
    case 1: // 4, 3, 2, 1
        do {
            if (left4 != 0) {
                *dst++ = *quarter4--;
                left4--;
            }
            if (left3 != 0) {
                *dst++ = *quarter3++;
                left3--;
            }
            if (left2 != 0) {
                *dst++ = *quarter2--;
                left2--;
            }
            *dst++ = *quarter1++;
            left1--;
        } while (left1 != 0);
        break;
    case 2: // 3, 1, 4, 2
        do {
            if (left3 != 0) {
                *dst++ = *quarter3++;
                left3--;
            }
            *dst++ = *quarter1++;
            left1--;
            if (left4 != 0) {
                *dst++ = *quarter4--;
                left4--;
            }
            if (left2 != 0) {
                *dst++ = *quarter2--;
                left2--;
            }
        } while (left1 != 0);
        break;
    case 3: // 2, 4, 1, 3
        do {
            if (left2 != 0) {
                *dst++ = *quarter2--;
                left2--;
            }
            if (left4 != 0) {
                *dst++ = *quarter4--;
                left4--;
            }
            *dst++ = *quarter1++;
            left1--;
            if (left3 != 0) {
                *dst++ = *quarter3++;
                left3--;
            }
        } while (left1 != 0);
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
    func_02021a94(0x136, (u16)((((u16)(y + g_mapRectY[layer * 2]) >> 4) << 6) | (a >> 4)), pal);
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
            func_02021a94(0x136, (u16)(p->attr & 0xfff), (u16)(p->attr & 0xc000));
            p->attr |= 0x2000;
        }
    }
}

// rom: 0x0204e958 UpdateLiveTiles
// Per-frame check of the map tiles that wait for signals. Tiles in g_live are hidden when their first signal is
// set and put back when their second one is; for tiles in g_live2 an object appears. Records that are done
// are freed, and the lists compacted.
void UpdateLiveTiles(void)
{
    TileRec* tile;
    s32 checkedRestore = 0;
    u32 signal;
    u32 mapTile;
    for (tile = g_live; tile < g_live + LIVE_TILE_COUNT; tile++) {
        if (tile->attr == 0) break;
        if (!(tile->attr & LIVE_TILE_HIDDEN)) {
            signal = Pad_BitMask(tile->hideSignal);
            if (tile->hideSignal == LIVE_TILE_NO_SIGNAL
                || signal == (signal & g_blkMask[(tile->attr & LIVE_TILE_MAP) >> LIVE_TILE_MAP_SHIFT])) {
                tile->hideSignal = LIVE_TILE_NO_SIGNAL;
                Map_SetTile(TILE_LIVE_HIDDEN, (u16)(tile->attr & LIVE_TILE_POS), (u16)(tile->attr & LIVE_TILE_LAYER));
                LiveTile_SpawnPuff(tile);
                tile->attr |= LIVE_TILE_HIDDEN;
            }
        }
        if (tile->restoreSignal != LIVE_TILE_NO_SIGNAL) {
            signal = Pad_BitMask(tile->restoreSignal);
            if (signal == (signal & g_blkMask[(tile->attr & LIVE_TILE_MAP) >> LIVE_TILE_MAP_SHIFT])) {
                tile->restoreSignal = LIVE_TILE_NO_SIGNAL;
                Map_RestoreTile(tile->attr & LIVE_TILE_POS, tile->attr & LIVE_TILE_LAYER);
                mapTile = MapTileAt2((u16)(tile->attr & LIVE_TILE_POS), (u16)(tile->attr & LIVE_TILE_LAYER));
                if (mapTile >= TILE_COLOR_FIRST && mapTile <= TILE_COLOR_LAST)
                    Map_SetPlayerColorTile(tile->attr & LIVE_TILE_POS, mapTile);
                LiveTile_SpawnPuff(tile);
            }
            checkedRestore = 1;
            if (tile->hideSignal == LIVE_TILE_NO_SIGNAL && tile->restoreSignal == LIVE_TILE_NO_SIGNAL) tile->attr = 0;
        }
    }
    if (checkedRestore) LiveTiles_Compact(g_live, g_live + LIVE_TILE_COUNT);

    s32 spawned = 0;
    for (tile = g_live2; tile < g_live2End; tile++) {
        if (tile->attr == 0) break;
        signal = Pad_BitMask(tile->spawnSignal);
        if (signal == (signal & g_blkMask[(tile->attr & LIVE_TILE_MAP) >> LIVE_TILE_MAP_SHIFT])) {
            u8* object = (u8*)F_02076858(8, tile->spawnSignal, tile->spawnParam | 0x80);
            if (object) {
                *(u16*)(object + 0x32) = ((tile->attr & LIVE_TILE_X) << 4) | 8;  // x: centre of the tile
                *(u16*)(object + 0x36) = ((tile->attr & LIVE_TILE_Y) >> 2) | 8;  // y
                object[0x52] = (tile->attr & LIVE_TILE_MAP) >> LIVE_TILE_MAP_SHIFT;
            }
            tile->attr = 0;
            spawned = 1;
        }
    }
    if (spawned) LiveTiles_Compact(g_live2, g_live2End);
}
