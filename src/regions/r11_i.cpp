
extern "C" void _ZN9SoundData4nop2Ev(...);

extern "C" void g_frameCounter(...);

extern "C" void func_02049c28(...);

extern "C" void func_02049a94(...);

extern "C" void func_02049bd8(...);

extern "C" void OS_EnableIrqMask(...);

extern "C" void Rand32(...);

extern "C" void MM06_BlitVram(...);

extern "C" void Mode2_CycleDigit(...);

extern "C" void func_0204942c(...);

extern "C" void Slot50_table(...);

extern "C" void MM06_SortInsert(...);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void Mode6_ByteAt(...);

extern "C" void Mode2_TimeGate(...);
#define EXTERN_C_DECL extern "C"

// Cluster 0x020490D8..0x02049CA0: the tail of the mode-2 "in-game" state handlers
// (src/state/m_Mode2InGame.cpp and src/regions/s6_mode2.cpp own the head of the table)
// plus the VBlank installer / per-frame screen update that closes the cluster.
//
// The per-stage state block is the one the mode-2 units call g_stageInfo at 0x0212C7C8:
// 8-byte-stride per-actor records start at +0x28, st[1] is the stage-kind byte, st[5] a
// "still busy" flag, st[7] the resolved stage kind (set by the setup handler) and
// st[0x48] the room byte.  0x0212C4DC is the mode-2 phase counter, 0x0212C500 the
// sub-state index, 0x0212C7F0 the 8-byte-stride per-actor table, 0x0212C858 the 4-byte
// shadow of the live records and 0x0212C5EC the per-slot defaults.
//
//
// 0x02049a28, 0x02049a94 and 0x02049c7c moved to src/regions/s6_ent1.cpp (their carved unit).



typedef unsigned char  u8;
EXTERN_C_DECL void MIi_CpuCopyFast(const void*, void*, unsigned int);  // 0x02015B5C
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
EXTERN_C_DECL unsigned int* data_0210389c;   // 0x0210389C
typedef int            s32;

extern "C" {
// --- data ------------------------------------------------------------------------------
extern u8  g_0212C7C8[];   // 0x0212C7C8  per-stage state block
extern u8  g_0212C7F0[];   // 0x0212C7F0  8-byte-stride per-actor table
extern u8  g_0212C858[];   // 0x0212C858  4-byte-stride shadow of the live records
extern u8  g_0212C5EC[];   // 0x0212C5EC  per-slot default table
extern u32 g_021036DC[];   // 0x021036DC  4-byte-stride pointer table
extern u32 g_021036F8[];   // 0x021036F8
extern u32 g_0210371C[];   // 0x0210371C
extern u32 g_02103DA4[];   // 0x02103DA4
extern u8  g_0212C594[];   // 0x0212C594
extern u8  g_0212C4C8[];   // 0x0212C4C8
extern u8  g_0212C4E0;     // 0x0212C4E0
extern u8  g_0212C59C[];   // 0x0212C59C
extern u32 g_021348F4[];   // 0x021348F4
extern u16 g_02158FA0[];   // 0x02158FA0
extern u32 g_0213CFA0[];   // 0x0213CFA0
extern u32 g_0210389c[];   // 0x0210389C  [1] is the 0x2000-block blit destination base
extern u8  g_02049C28[];   // 0x02049C28 VBlank handler thunk
extern u8  g_02049A94[];   // 0x02049A94 per-frame update
extern u8  g_02049BD8[];   // 0x02049BD8 second handler
}

// --- callees ---------------------------------------------------------------------------
extern "C" void func_0200eec8(void *ctx);   // 0x0200EEC8 build the display list
extern "C" void func_0200ef08(void *ctx);   // 0x0200EF08 flush it
extern "C" void func_02012e20(u32 a, u16 b, void *c);   // 0x02012E20
extern "C" void func_020158b0(u32 a);       // 0x020158B0
extern "C" void func_02015a3c(u32 a, u32 b, u32 c, u32 d);   // 0x02015A3C
extern "C" void func_02015af8(void *dst, const void *src, u32 n);  // 0x02015AF8 memcpy
extern "C" void func_02015ae4(void *dst, const void *src, u32 n);  // 0x02015AE4 memset(dst,0,n)
extern "C" void func_02015b5c(u32 dst, u32 src);           // 0x02015B5C, 2-arg form
extern "C" void func_02015b5c3(void *dst, u32 src, u32 n);  // 0x02015B5C, 3-arg form
extern "C" void func_02016de0(u32 id, void *fn);           // 0x02016DE0 install a handler
extern "C" void func_02016f48(u32 id);                     // 0x02016F48 unmask irq id
extern "C" void func_02029dd8(void);       // 0x02029DD8
extern "C" void func_02029eac(void);       // 0x02029EAC
extern "C" u32  func_02076fe0(u32 id);     // 0x02076FE0
extern "C" void func_02080ca4(void);       // 0x02080CA4
extern "C" void func_02082aa8(void);       // 0x02082AA8
extern "C" void func_02082c64(void);       // 0x02082C64
extern "C" u32  func_0208455c(void);       // 0x0208455C
extern "C" u32  func_0208d5d4(void);       // 0x0208D5D4
extern "C" void func_0208da4c(void);       // 0x0208DA4C
extern "C" u32  func_0208de54(void);       // 0x0208DE54
extern "C" u32  func_0209aa58(void);       // 0x0209AA58
extern "C" void func_020a7410(u32 id);     // 0x020A7410
extern "C" void func_0204f694(void);       // 0x0204F694
extern "C" int  Mode2_FaceBlocked(void);   // 0x02048DE8
extern "C" u32  Mode2_PlayerCount(void);  // 0x02049020
extern "C" void Mode2_ApplyFaceDir(u32 dir); // 0x02048FA0
extern "C" u32  func_02054b64(void);       // 0x02054B64
extern "C" u32  Mode2_TileAdvance(void);   // 0x020493E0
extern "C" void Mode2_Reshuffle(void);    // 0x0204942C

// 0x02049454: the per-frame sub-state machine for one stage slot.  st[2] picks the
// branch: non-zero runs the 0x4F flag-byte tests (0x10 sets st[4], 0x20 clears the
// four 0x28-byte counters, 0x40 bumps st[4]); zero walks the st[1]/st[4] cycle and
// the st[3] sub-state (0/1/2) whose arms call 0x020493E0 and 0x0204942C and finally
// OR a fresh `1 << st[1]` bit into the st[0x4E] seen mask.  `one` doubles as the
// 0x20-path loop counter, which is why the ROM clobbers r5 there.

// 0x020497E4 (Mode2_FieldAdvance) and 0x020498E0 (Mode2_PaletteByType) are NOT transcribed
// here.  Both bodies live in src/regions/s6_mode2.cpp -- the carved delink unit that owns
// 0x020483f8-0x02048de8 -- and both are byte-identical to the versions that stood here.
// Keeping a second copy in this TU would put a duplicate symbol in any link that ever builds
// both, and would leave the two MATCH rows resting on a file the build does not compile.
// The owning rows in docs/decomp/orphaned.tsv now name src/regions/s6_mode2.cpp.

// 0x02049A28 (VBlank install), 0x02049A94 (per-frame update) and 0x02049C7C (block blit) now
// live in their carved unit src/regions/s6_ent1.cpp.



