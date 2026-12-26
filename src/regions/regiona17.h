// Shared declarations for src/regions/regiona17.cpp
// Cluster 0x0204cb74-0x0204ebdc: the **map-screen tile-attribute / tilemap block allocator**.
//
// What the bytes say (full argument in docs/decomp/regiona17.md):
//   * one state blob at 0x0212C7C8 drives everything (+0 layer, +1 count, +2 mode, +3 variant,
//     +4 span, +5..+7 scratch, +0x48 entry, +0x49/+0x4B shuffle cursors, +0x4F sticky flag,
//     +0x8C..+0x8F per-frame flags);
//   * 0x02103DA4 is a table of 32 pointers to 8-byte records, and the last two bits of a record's
//     second word are a *mode* tag the search compares with func_0204daf4()'s answer;
//   * the 64-byte permutation blobs at 0x021349E8 / 0x02134A28 are shuffle cursors, not data;
//   * the outputs are 16-bit BG tile attributes `((y>>4)<<6)|(x>>4)|palBits` handed to
//     func_02021a94 / func_02029df4, which are the only two callees that also take the
//     `0x6000 + 0x2000` tilemap base  func_02021a94 adds internally;
//   * the three 48-entry lists at 0x02134F30 / 0x02134FF0 / 0x021350B0 are the live tile set,
//     compacted by func_0204ebdc / func_0204ec38.
// No vtable and no Cls_* symbol is referenced anywhere in the block: it is a flat, data-driven
// screen subsystem, not a class.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// --- library / other-TU callees (ROM addresses from dsd/arm9/symbols.txt) -------------------
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);            // 0x02015B5C
EXTERN_C_DECL void Mem_Fill8(u32 v, void* dst, u32 n);                     // 0x02015AE4
EXTERN_C_DECL s32  func_0200db54(u32 a, s32 b);                           // 0x0200DB54
EXTERN_C_DECL void func_02021a94(u32 a, u32 b, int c);                     // 0x02021A94
EXTERN_C_DECL void func_02029b38(s32 a);                                  // 0x02029B38
EXTERN_C_DECL void func_02029df4(s32 a, s32 b);                           // 0x02029DF4
EXTERN_C_DECL void func_02029d88(const void* src, void* dst, u32 n);       // 0x02029D88
EXTERN_C_DECL void func_02029fe8(s32 a);                                  // 0x02029FE8
EXTERN_C_DECL void* func_0202a39c(s32 n);                                 // 0x0202A39C
EXTERN_C_DECL void func_0202a568(void* p);                                 // 0x0202A568
EXTERN_C_DECL void func_0204602c(s32 a, s32 b, s32 c, s32 d);              // 0x0204602C
EXTERN_C_DECL u32  func_020460e8(u8 a);                                    // 0x020460E8
EXTERN_C_DECL void func_020498e0(void* a, void* b);                       // 0x020498E0
EXTERN_C_DECL void func_0204c950(void* a);                                 // 0x0204C950
EXTERN_C_DECL void func_0204ebdc(void* a);                                 // 0x0204EBDC
EXTERN_C_DECL void func_0204ec38(void* a, void* b);                       // 0x0204EC38
EXTERN_C_DECL void func_0204eca4(u16 tile, u32 kind);                     // 0x0204ECA4
EXTERN_C_DECL void func_02056f4c(u8 a);                                   // 0x02056F4C
EXTERN_C_DECL void func_0205715c(u8 a);                                   // 0x0205715C
EXTERN_C_DECL void func_020571fc(u32 a, u8 b, u8 c);                      // 0x020571FC
EXTERN_C_DECL void func_020572b4(void);                                   // 0x020572B4
EXTERN_C_DECL void* func_02076858(s32 a, u8 b, u8 c);                      // 0x02076858 (allocator: returns the record or 0)
EXTERN_C_DECL void func_0207bcd4(void);                                   // 0x0207BCD4
EXTERN_C_DECL void func_0208309c(void);                                   // 0x0208309C
EXTERN_C_DECL void func_02083654(s32 a, s32 b, s32 c);                    // 0x02083694 (thumb)
EXTERN_C_DECL u32  func_02083ca8(s32 a, s32 b);                           // 0x02083CA8 (thumb)
EXTERN_C_DECL u32  func_02083d00(s32 a, s32 b);                           // 0x02083D00 (thumb)
EXTERN_C_DECL u32  func_0208455c(void);                                   // 0x0208455C
EXTERN_C_DECL u32  func_0208af18(u32 a);                                  // 0x0208AF18 (thumb)
EXTERN_C_DECL void* GetGlobalContext(void);                               // 0x0208DA4C
EXTERN_C_DECL void* GameContext_getData(s32 id);                          // 0x0208DDCC
EXTERN_C_DECL u32  Game_IsBusy(void);                                     // 0x0208DE54

// --- records ----------------------------------------------------------------------------
// A map tile that waits for signals (bits of g_blkMask, set by switches and the like).
// g_live:  the tile is hidden on one signal and put back on another.
// g_live2: an object appears on the tile on a signal.
struct TileRec {
    u16 attr;               // +0  LiveTileAttr; 0 = free record
    union {
        u8 pal;             // +2
        u8 hideSignal;      // g_live: LIVE_TILE_NO_SIGNAL = hide at once, or hidden already
        u8 spawnSignal;     // g_live2: also handed to the object
    };
    union {
        u8 aux;             // +3
        u8 restoreSignal;   // g_live: LIVE_TILE_NO_SIGNAL = never, or put back already
        u8 spawnParam;      // g_live2
    };
};

// TileRec::attr
enum LiveTileAttr {
    LIVE_TILE_X = 0x003f,
    LIVE_TILE_Y = 0x0fc0,
    LIVE_TILE_POS = 0x0fff,        // packed position, as MapTileAt2 takes it
    LIVE_TILE_MAP = 0x1000,        // which of the two maps (g_blkMask index)
    LIVE_TILE_MAP_SHIFT = 12,
    LIVE_TILE_HIDDEN = 0x2000,
    LIVE_TILE_LAYER = 0xc000       // MapLayer
};

enum {
    LIVE_TILE_COUNT = 48,          // records per list
    LIVE_TILE_NO_SIGNAL = 0xff
};

// Names for helpers the game's symbols only know by address.
#define Map_SetTile            func_02021a94   // (tile, pos, layer)
#define Map_RestoreTile        func_02021df4   // (pos, layer): back to the room's own tile
#define LiveTile_SpawnPuff     func_0204ebdc   // (tile): an effect object on the tile
#define LiveTiles_Compact      func_0204ec38   // (begin, end): move the used records to the front
#define Map_SetPlayerColorTile func_0204eca4   // (pos, colorTile)
#define g_live2End             Slot50_table    // the original's symbol for the end of g_live2

// Picking the blocks of a map: a stage's map has gaps, each filled with a random block of tiles.
#define Map_PickBlock          FindEntry
#define Map_PickDifficulty     PickByte           // (): random, harder ones likelier later in the course
#define Map_MarkUsed           RegisterResident   // (entry): 0 = it was used already
#define Map_WasUnusedAtStart   IsPinned           // (entry): not used yet when the level was first set up
#define Map_IsBlockAllowed     InPairTable1       // (stage, tiles): 0 = kept out of single-player games
#define Game_IsWireless        _Z11Game_IsBusyv   // players on several consoles
#define gStageBlockCounts      data_02103d48      // by stage
#define gStageBlocks           data_02103d88      // by stage
#define gBlockOrder            g_shuffleA         // 0-63, shuffled

// The 8-byte record the per-layer table at 0x02103DA4 points at: a map, or a block to put in one.
struct Ent8 {
    u32 p;                  // +0  the map's header, or a MapBlock
    u32 flags;              // +4  MapEntryFlags
};

// Ent8::flags. A map's low bits are its number, a block's are a mask of the maps it can't go in.
enum MapEntryFlags {
    MAP_ENTRY_NUMBER = 0x1f,
    MAP_ENTRY_DIFFICULTY_SHIFT = 30     // 0-2, as Map_PickDifficulty gives it
};

// A block of tiles for one of a map's gaps.
struct MapBlock {
    u16 tiles;              // +0  which tiles (func_020571fc)
    u8  playerCount;        // +2  made for this many players
    u8  pad3;
    u32 fields;             // +4  what GetEntryField reads for it
};

enum { MAP_ORDER_MASK = 0x3f };         // wraps a cursor into the shuffled orders

// The same 8-byte record viewed for its byte at +1 (SelectPalette only reads that byte).
struct Ent8b { u8 pad0; u8 b; u8 pad1[6]; };

// The 12-byte cache entry: {payload, key, a, b, generation}.
struct Ent12 {
    u32  p;     // +0
    u16  k;     // +4
    u8   a;     // +6
    u8   b;     // +7
    u16  gen;   // +8
    u16  pad;   // +0xA
};

// The per-screen state blob at 0x0212C7C8.
struct MapState {
    union { u8 f00; u8 playerCount; };          // +0x00
    union { u8 layer; u8 stage; };              // +0x01  0..6
    u8  mode;      // +0x02
    u8  variant;   // +0x03
    u8  span;      // +0x04
    u8  aux5;      // +0x05
    u8  aux6;      // +0x06
    u8  aux7;      // +0x07
    u8  pad08[0x40];
    u8  entry;     // +0x48  index into the current layer's table
    u8  cursor;    // +0x49  walk cursor into g_shuffleB
    u8  pad4A;
    u8  cursor2;   // +0x4B  walk cursor into g_shuffleA
    u8  pad4C[3];
    u8  flag;      // +0x4F  sticky selector bits (0x10 / 0x20 / 0x40)
    u8  pad50[0x3C];
    u8  resident;  // +0x8C
    u8  scanMode;  // +0x8D  the mode func_0204d950 latched
    u8  flag8E;    // +0x8E
    u8  flag8F;    // +0x8F
};

// The per-player 0x94-byte record block at 0x0212CEB0 (g_players); only +0x8B is read here.
struct PlayerRec {
    u8 pad[0x8B];
    u8 lo : 2;     // +0x8B bits 0-1
    u8 half : 2;   // +0x8B bits 2-3: player colour; picks a 0x80-byte block of tile data 0xa4
    u8 hi : 4;
    u8 pad8C[8];
};

// The "selected entry" view at 0x0216F820.
struct SelEnt {
    u8  sticky;   // +0x00  mirrored into MapState::flag
    u8  skip;     // +0x01  MapScreen_Init: tile setup already done
    u8  pad[2];
    s32 f4;       // +0x04
    s32 pend;     // +0x08  pending-entry count
    u16 pal[4];   // +0x0C  palette ids per player (0x0216F82C)
};

// Tilemap layer selectors taken by MapTileAt2 / func_02021a94 (set tile) / SDK_0203694.
enum MapLayer {
    MAP_LAYER_1 = 0x4000,
    MAP_LAYER_2 = 0x8000
};

// Metatile ids MapScreen_Init looks for on layer 1.
enum MapTileId {
    TILE_ABOVE_START_A = 0x06,        // a start tile below one of these two is hidden with
    TILE_ABOVE_START_B = 0x43,        // TILE_START_HIDDEN_TOP, any other with TILE_START_HIDDEN
    TILE_PLAYER_START = 0x0f,         // 0x0f..0x12, one per player
    TILE_START_HIDDEN_TOP = 0x13,
    TILE_START_HIDDEN = 0x14,
    TILE_RANDOM_PLAYER_START = 0x15,  // becomes the start tile of a random player
    TILE_LIVE_HIDDEN = 0x136,         // shown while a g_live tile is hidden
    TILE_COLOR_FIRST = 0x176,         // 0x176..0x179, one per player colour
    TILE_COLOR_LAST = 0x179,
    TILE_RANDOM_COLOR = 0x17a         // becomes one of the first playerCount colour tiles
};

enum {
    MAP_SIZE_TILES = 64,              // the map is 64 x 64 metatiles
    MAP_ROW = 0x40                    // one row up or down in a packed position
};

// --- globals -----------------------------------------------------------------------------
EXTERN_C_DECL MapState  g_map;                       // 0x0212C7C8
EXTERN_C_DECL SelEnt    g_sel;                       // 0x0216F820  OBJECT, not a pointer variable - the ROM ldrs the address and indexes straight into it
EXTERN_C_DECL u8        g_cam;                       // 0x0212C5AC
EXTERN_C_DECL u8        g_active;                    // 0x0212C504
EXTERN_C_DECL u8        g_screen;                    // 0x0212C4C8
EXTERN_C_DECL PlayerRec g_players[64];               // 0x0212CF3B (stride 0x94)

// --- intra-cluster forward declarations (mwcc needs the prototype before first use) ----------
EXTERN_C_DECL void DrawTileAttr_Pass1(int kind, u32 flags);       // 0x0204CB74
EXTERN_C_DECL void DrawTileAttr_Pass2(int kind, u32 flags);       // 0x0204CC40
EXTERN_C_DECL void PickTileGroup(int group);                      // 0x0204CD30
EXTERN_C_DECL void ShuffleSlots(void);                            // 0x0204D650
EXTERN_C_DECL void ApplyEntry(void);                              // 0x0204DF84
EXTERN_C_DECL void FillTileSlots(u8* p, u8* q, s32 n);            // 0x0204D788
EXTERN_C_DECL s32 RegisterResident(u32 v);                        // 0x0204D834
EXTERN_C_DECL s32 IsPinned(u32 v);                                // 0x0204D888
EXTERN_C_DECL s32 InPairTable0(s32 a, s32 b);                     // 0x0204D8C8
EXTERN_C_DECL s32 InPairTable1(s32 a, s32 b);                     // 0x0204D90C
EXTERN_C_DECL u16* FindEntry(u16* p, u32 bits);                   // 0x0204D950
EXTERN_C_DECL u8  PickByte(void);                                  // 0x0204DAF4
EXTERN_C_DECL void BindLayerEntries(u8* p, u32 q);                // 0x0204DB38
EXTERN_C_DECL Ent8* SelectEntry(void);                             // 0x0204DCC4
EXTERN_C_DECL void RotateRing(u16* dst, u32 n);                   // 0x0204E0F8
EXTERN_C_DECL u16* MakeRotTable(u32 a, u32 b, u32 c);              // 0x0204E3E0
EXTERN_C_DECL void FlushLiveTiles(void);                           // 0x0204E8E0
EXTERN_C_DECL u32 GetEntryField(s32 idx, s32 field);               // 0x0204D634
EXTERN_C_DECL void func_0204cb20(s32 a, u32 b);                         // 0x0204CB20
EXTERN_C_DECL void func_0204cd0c(s32 idx);                              // 0x0204CD0C
EXTERN_C_DECL u32  func_0204d634(s32 idx, s32 field);                     // 0x0204D634
EXTERN_C_DECL void func_0204d650(void);                                     // 0x0204D650
EXTERN_C_DECL void func_0204d788(u8* p, u8* q, s32 n);                     // 0x0204D788
EXTERN_C_DECL u8  func_0204daf4(void);                                     // 0x0204DAF4
EXTERN_C_DECL void func_0204dcc4(void);                                     // 0x0204DCC4
EXTERN_C_DECL void func_0204df84(void);                                     // 0x0204DF84
EXTERN_C_DECL void func_0204e0f8(u16* p, u32 n);                            // 0x0204E0F8
EXTERN_C_DECL u16* func_0204e3e0(u32 a, u32 b, u32 c);                     // 0x0204E3E0
EXTERN_C_DECL s32  func_0204e7d4(u16* t, s32 layer, u16* b, u16* e);     // 0x0204E7D4
EXTERN_C_DECL void func_0204e8e0(void);                                   // 0x0204E8E0
EXTERN_C_DECL u8        g_blkClear;                  // 0x021348E8
EXTERN_C_DECL u8        g_screenBusy[4];             // 0x021348F4
EXTERN_C_DECL u8        g_tileSrc[4];                // 0x021348F8
EXTERN_C_DECL u16       g_rect[4];                   // 0x0213492C (stride 2)
EXTERN_C_DECL u16       g_mapRectX[2];               // 0x0213492C (stride 4, by layer)
EXTERN_C_DECL u16       g_mapRectY[2];               // 0x0213492E (stride 4, by layer)
EXTERN_C_DECL u8        g_tileTab8[8];               // 0x02134934
EXTERN_C_DECL u32       g_blkMask[5];                // 0x02134954
EXTERN_C_DECL u32       g_entryPtr[32];              // 0x02134968
EXTERN_C_DECL u8        g_shuffleA[64];              // 0x021349E8
EXTERN_C_DECL u8        g_shuffleB[64];              // 0x02134A28
EXTERN_C_DECL Ent12     g_cache[8];                  // 0x02134AE8
EXTERN_C_DECL TileRec   g_live[48];                  // 0x02134F30
EXTERN_C_DECL TileRec   g_live2[48];                 // 0x02134FF0
EXTERN_C_DECL TileRec   g_live3[48];                 // 0x021350B0
EXTERN_C_DECL u32       g_resident[32];              // 0x0216F834
EXTERN_C_DECL u32       g_pinned[32];                // 0x0216F8B4
EXTERN_C_DECL u16       g_pend[32][2];               // 0x0216F934
EXTERN_C_DECL u16       g_ring[192];                 // 0x021387A0
EXTERN_C_DECL Ent8*     g_tbl19[];                   // 0x02103DA4 (g_layerTab)

// The sticky-selector pick both SelectEntry modes inline: copies flags to dst.
static inline Ent8* PickSticky(u8* src, u8* dst)
{
    u8 flags = *src;
    if (flags & 0x10) {
        s32 n;
        if (g_map.f00 >= 2) n = g_map.f00 - 2;
        else n = 0;
        u8 offset = n * 8;
        s32 index = offset + (g_map.flag & 15) + 1;
        Ent8* result = index + ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (flags & 0x20) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (!(flags & 0x40)) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    Ent8* result = ((Ent8* volatile*)g_tbl19)[4] + ((g_map.span - 1) + (g_map.f00 - 2) * 2);
    *dst = flags;
    return result;
}
// PickSticky with the nibble read through its own pointer (the selector byte the mode reads).
static inline Ent8* PickStickyN(u8* src, u8* dst, u8* nib)
{
    u8 flags = *src;
    if (flags & 0x10) {
        s32 n;
        if (g_map.f00 >= 2) n = g_map.f00 - 2;
        else n = 0;
        u8 offset = n * 8;
        s32 index = offset + (*nib & 15) + 1;
        Ent8* result = index + ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (flags & 0x20) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (!(flags & 0x40)) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    Ent8* result = ((Ent8* volatile*)g_tbl19)[4] + ((g_map.span - 1) + (g_map.f00 - 2) * 2);
    *dst = flags;
    return result;
}
// PickSticky with the destination first.
static inline Ent8* PickStickyD(u8* dst, u8* src)
{
    u8 flags = *src;
    if (flags & 0x10) {
        s32 n;
        if (g_map.f00 >= 2) n = g_map.f00 - 2;
        else n = 0;
        u8 offset = n * 8;
        s32 index = offset + (g_map.flag & 15) + 1;
        Ent8* result = index + ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (flags & 0x20) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    if (!(flags & 0x40)) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        *dst = flags;
        return result;
    }
    Ent8* result = ((Ent8* volatile*)g_tbl19)[4] + ((g_map.span - 1) + (g_map.f00 - 2) * 2);
    *dst = flags;
    return result;
}
EXTERN_C_DECL Ent8*     g_layerTab[8];               // 0x02103DA4
EXTERN_C_DECL u32       g_optTab[8];                 // 0x02103D68
EXTERN_C_DECL u16       g_cntTab[8];                 // 0x02103D78
EXTERN_C_DECL u32       g_optTab2[8];                // 0x02103D88
EXTERN_C_DECL u8        g_byteTab[8];                // 0x02103DC4
EXTERN_C_DECL TileRec   g_tileSlots[32];             // 0x02134C30
EXTERN_C_DECL u16       g_pair0[2][2];               // 0x02103CD4
EXTERN_C_DECL u16       g_pair1[2][2];               // 0x02103CD8
EXTERN_C_DECL u8        g_tri[4];                    // 0x02103CDC
EXTERN_C_DECL u16       g_palA[8];                   // 0x020D7D6C
EXTERN_C_DECL u16       g_palB[8];                   // 0x020D7D74
EXTERN_C_DECL u16       g_palC[8];                   // 0x020D7D84
EXTERN_C_DECL u16       g_palD[8];                   // 0x020D7DA8
EXTERN_C_DECL u16       g_blkOut[1];                 // 0x021355A0
EXTERN_C_DECL u8        g_hdr[28];                   // 0x020FD938