// Cluster 0x02022110-0x02023cc0 — the pooled-object text / layout subsystem.
//
// The engine keeps every drawable in 0x80-byte slots handed out by 0x0204BCC8 and linked onto
// per-type intrusive lists by 0x0204C178.  This cluster is the *authoring* side of that pool: it
// decodes a packed descriptor word, resolves which glyph the descriptor points at, finds (or
// creates) the 24-byte pool record that owns that glyph, and pushes a freshly allocated child
// object into every record that claims it.  The last six functions service the request rings
// those writers fill, and the last two walk a deferred-upload chain.
//
// Descriptor word (the u32 at Desc+0), as read by the two big scanners:
//   bits 0..11   glyph slot inside the canvas block
//   bits 12..13  which canvas block 0x02056F30 hands back
//   bits 16..18  a 3-bit lane selector; >>1 picks one of four scan flavours
// The "class" helpers at 0x02083D00/0x02083E54/0x02083E68 map a character code to a glyph index
// in a font page; every scan flavour is a different pattern match for one special glyph.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// The mode byte that shares Obj+0x35 with the high half of Obj+0x34.
#define F35(o) (((const u8*)(o))[0x35])

// --- pooled object (0x80 bytes) ---------------------------------------------------------------
struct Obj {
    Obj*  next;      // +0x00
    void* slot;      // +0x04  back pointer into the 0x0212C6B0 list head
    u8    kind5;     // +0x05  "1" marks a real child object
    u8    f6;        // +0x06  0xA0 once the object is a positioned text cell
    u8    f7;        // +0x07
    u8    type;      // +0x08
    u8    sub;       // +0x09
    u8    param;     // +0x0A  selects a 0x94-stride table record
    u8    flags;     // +0x0B
    u8    f11;       // +0x11
    u8    f0c;       // +0x0C
    u8    pad13[4];
    u8    acc;       // +0x17  OR-ed with a per-lane byte table
    u8    pad18[16];
    u8    f28;       // +0x28
    u8    f29;       // +0x29  "0" while the object still has room
    u8    f2A;       // +0x2A  &7 selects a 4-way branch, &6 an index into an offset table
    u8    f2B;       // +0x2B
    s16    w30;      // +0x30
    s16    x32;      // +0x32  x, 8.8 fixed point
    s16    w34;      // +0x34  (its high byte, +0x35, is the per-cell mode byte)
    s16    y36;      // +0x36  y, 8.8 fixed point
    u8    f38;       // +0x38
    u8    f39;       // +0x39
    u8    pad3A[6];
    u32    w40;      // +0x40
    u8    pad44[4];
    u32    w48;      // +0x48
    u8    pad4C[4];
    u16    sel50;    // +0x50  selects the font page used by 0x02083CA8
    u8    pad52[6];
    Obj*   w58;      // +0x58  the cell this object was spawned for
    u8    pad5C[2];
    u8    f5E;       // +0x5E
    u8    pad5F[30];
    u16    w7e;      // +0x7E
    u8    pad61[3];
    u32    w60;      // +0x60  the resolved glyph index
};

// --- the block 0x02056F30 hands back ----------------------------------------------------------
// 0x2000 bytes of u16 at +4, another 0x2000 at +0x2004, then a pointer back to the canvas object.
struct Canvas {
    Obj* owner;     // +0x0000
    u16  a[0x1000]; // +0x0004
    u16  b[0x1000]; // +0x2004
};

// --- 24-byte pool record at 0x02134E70 ---------------------------------------------------------
struct Entry {
    u8    kind;   // +0x00  1..8
    u8    lane;   // +0x01
    u8    max;    // +0x02  how many children the record may own
    u8    count;  // +0x03
    u16    page;  // +0x04
    u16    key;   // +0x06  the glyph index this record was created for
    Obj*   kids[4];   // +0x08 +0x0C +0x10 +0x14
};

// The descriptor the two big scanners take: a packed word plus the object that owns the lane.
struct Desc {
    u32  w0;   // +0
    Obj* obj;  // +4
};

// --- an 8-byte-stride record of the deferred-upload chain -------------------------------------
// Bit 31 of the first word means "another record follows".
struct Chain {
    u32 w0;   // +0
    u32 w4;   // +4
};

// --- one 8-byte slot of the 16-entry request ring at 0x02134BB0 --------------------------------
struct Req {
    u32  key;  // +0
    Obj* obj;  // +4
};

// --- one 8-byte slot of the pending ring at 0x02134A68 ------------------------------------------
struct Pend {
    Chain* link;  // +0
    u16    timer; // +6
};

// --- room tilemap --------------------------------------------------------------------------------
// Tilemap layer selectors, as MapTileAt2 takes them and as kept in an entity's layer (+0x50).
enum { MAP_LAYER_LOWER = 0x4000, MAP_LAYER_UPPER = 0x8000 };

// A cell index is (y << 6) | x, in tiles of 16x16 pixels.
enum {
    MAP_CELL_X = 0x003f,
    MAP_CELL_Y = 0x0fc0,
    MAP_CELLS_PER_ROW = 0x40
};

// A map tile that comes with an entity (Layout_EmitFrames).
struct TileObject {
    u16 tile;     // +0  TILE_OBJECT_END ends the table
    u16 kind;     // +2  EntKind
    u16 type;     // +4
    u16 params;   // +6  low byte: the entity's param, high byte: its flags
};
enum { TILE_OBJECT_END = 0xffff };

#define g_upperTileObjects data_020cd744
#define g_lowerTileObjects data_020cd798

// --- globals this cluster touches --------------------------------------------------------------
EXTERN_C_DECL u8     g_021348e4;      // 0x021348E4  used count of the 16-slot request ring
EXTERN_C_DECL u8     g_021348f0;      // 0x021348F0  used count of the 8-slot pool at 0x02134E70
EXTERN_C_DECL Entry  g_pool34e70[8];  // 0x02134E70
EXTERN_C_DECL Req    g_ring34bb0[16]; // 0x02134BB0
EXTERN_C_DECL Pend   g_ring34a68[8];  // 0x02134A68
EXTERN_C_DECL u16    g_lanes3493c[4]; // 0x0213493C  last glyph requested per lane
EXTERN_C_DECL u8     g_0212c5ac;      // 0x0212C5AC
EXTERN_C_DECL u16    g_0212c510;      // 0x0212C510
EXTERN_C_DECL u16    g_0212c660;      // 0x0212C660  screen origin x (8.8)
EXTERN_C_DECL u16    g_0212c662;      // 0x0212C662  screen origin y (8.8)
EXTERN_C_DECL u8     g_0212c65a[];    // 0x0212C65A
EXTERN_C_DECL u8     g_0212c648[];    // 0x0212C648
EXTERN_C_DECL u8     g_0212c670[];    // 0x0212C670
EXTERN_C_DECL u8     g_0212c672[];    // 0x0212C672
EXTERN_C_DECL u8     g_0212c7c8;      // 0x0212C7C8  used count of the 0x94-stride table
EXTERN_C_DECL u8     g_0212ceb0[];    // 0x0212CEB0  0x94-stride record table
EXTERN_C_DECL u8     g_0212ceca[];    // 0x0212CECA
EXTERN_C_DECL u8     g_0212ceb6[];    // 0x0212CEB6
EXTERN_C_DECL u8     g_0212cebc[];    // 0x0212CEBC
EXTERN_C_DECL u8     g_0212cee6[];    // 0x0212CEE6
EXTERN_C_DECL u8* const* g_0212cf9b8; // 0x0212CF9B8
EXTERN_C_DECL const u16* const* g_tabcd6b8;  // 0x020CD6B8  eight glyph sub-tables
EXTERN_C_DECL s16    g_offcd6b0[];    // 0x020CD6B0  eight s16 offsets
EXTERN_C_DECL s16    g_offcd6c4[];    // 0x020CD6C4  eight s16 offsets
EXTERN_C_DECL s16    g_offcd6e4[];    // 0x020CD6E4  eight s16 offsets
EXTERN_C_DECL s16    g_offcd704[];    // 0x020CD704  eight s16 offsets
EXTERN_C_DECL u16    g_tabcd744[][4]; // 0x020CD744  0x8000-lane records, 0xFFFF terminated
EXTERN_C_DECL u16    g_tabcd798[][4]; // 0x020CD798  the 0x4000-lane records
EXTERN_C_DECL s16    g_offcf91c[];    // 0x020CF91C  eight per-64-glyph offsets
EXTERN_C_DECL u8     g_tabd7c60[];    // 0x020D7C60  per-lane byte table

// --- callees outside the cluster (ROM addresses from dsd/arm9/symbols.txt) ----------------------
EXTERN_C_DECL void*  Canvas_ForKind(int kind);   // 0x02056F30
EXTERN_C_DECL u16    Glyph_Index(u16 idx, u16 page);   // 0x02083CA8 (thumb)
EXTERN_C_DECL u16    Glyph_Class2(u16 chr, u16 page);  // 0x02083E68 (thumb)
EXTERN_C_DECL u16    Glyph_Class(u16 chr, u16 page);   // 0x02083E54 (thumb)
EXTERN_C_DECL u16    Glyph_Class3(u16 chr, u16 page);  // 0x02083D00 (thumb)
EXTERN_C_DECL void*  ObjPool_Alloc(void);             // 0x0204BCC8
EXTERN_C_DECL void   ObjList_Push(int type, Obj* o);  // 0x0204C178
EXTERN_C_DECL void   ObjList_Flush(void);             // 0x0204D3AC
EXTERN_C_DECL int    Entry_Grow(Entry* e);            // 0x020203C0
EXTERN_C_DECL int    Entry_Ready(Entry* e);           // 0x020220C0
EXTERN_C_DECL int    Canvas_HasRoom(Obj* o);          // 0x02026308
EXTERN_C_DECL void   func_02021c28(int a, int b, int c);   // 0x02021C28
EXTERN_C_DECL void*  func_02076858(int id, int a, int b);  // 0x02076858
EXTERN_C_DECL void   func_0207bd00(Obj* o, u16 idx, u16 page);  // 0x0207BD00
EXTERN_C_DECL void   func_0205031c(Obj* o, Obj* n);   // 0x0205031C
EXTERN_C_DECL void   Mem_Copy(void* dst, const void* src, u32 n);  // 0x02015B5C
EXTERN_C_DECL void*  GetGlobalContext(void);          // 0x0208DA4C
EXTERN_C_DECL void*  func_0208ddcc(void* self, int n); // 0x0208DDCC
EXTERN_C_DECL void func_02029c60(void* self, int a, int b); // 0x02029C60
EXTERN_C_DECL u32    func_0208455c(void);             // 0x0208455C (thumb)
EXTERN_C_DECL int    func_02023d54(u16 a, u16 b, s16 c, s16 d, u32 e);  // 0x02023D54
EXTERN_C_DECL void   func_0203d14(u16 a, u16 b);       // 0x02023D14

// --- forward references inside this file ---------------------------------------------------------
EXTERN_C_DECL void   Lane_Dispatch(Obj* o, u32 arg, u32 cls, u32 page);
EXTERN_C_DECL void   Lane_Emit(Obj* o, u32 page, u32 arg, u32 tail);
EXTERN_C_DECL void   Lane_Finish(Obj* o, Obj* p, Canvas* cv);
