#ifndef REGION_H
#define REGION_H

#if defined(REGION_USA)
#define REGW(pal, usa, jpn) usa
#elif defined(REGION_JPN)
#define REGW(pal, usa, jpn) jpn
#else
#define REGW(pal, usa, jpn) pal
#endif

/* Descriptive names used by the C sources for storage that dsd leaves unnamed.  Each one
   designates the storage the carving already exports at that address, so no new data is
   created; without these the whole-image link fails on MapScreen_Init (g_blkClear),
   Name5_Update/Name5_PhaseMachine (g_fileFlagsIdx) and func_0206c8b0 (s10g5_0212c648). */
#ifdef __cplusplus
extern "C" unsigned char data_021348e8;   /* 0x021348E8  (g_blkClear) */
#else
extern unsigned char data_021348e8;
#endif
#define g_blkClear data_021348e8
#define g_fileFlagsIdx (*(unsigned char *)REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4))
#define s10g5_0212c648 data_0212c648
/* Main-mode-5 file-select flag byte (0x02134900) and the stage-3 cue row / OAM argument words
   (0x0216EFA8 block) are unnamed in dsd; the row starts one word into the carved block. */
#define g_02134900 (*(u32 *)REGW(0x02134900, 0x021348e0, 0x021349c0))
#define g_0216EFA8 data_0216efa8
#define g_0216EFAC data_0216efac
/* (aliases verified: both names resolve through the carved data blocks) */
/* Further spellings the carving does not export under these exact names: a16 uses capitals for
   the 0x0212CEEC shadow table and the 0x0212C7D4 actor table, regiona7 reaches the key-input
   mirror as g_0212c510.  All three addresses are already aliased by dsd, so map the names.  The
   0x0212C510 mirror is an address expression because regiona7 casts it (`*(u16*)g_0212c510`);
   g_020779b8 redeclares that one as a u16 global, so it keeps its own declaration (it never
   uses the name). */
#define g_0212CEEC g_0212ceec
#define g_0212C7D4 g_0212c7d4
#define g_0212C7C8 g_0212c7c8
#define g_0212C584 g_0212c584
#define g_0212C540 data_0212c540
#define g_0212C564_v g_0212c564
#if defined(EXTERN_C_DECL)
#define g_0212C4F8 (*(volatile u8 *)REGW(0x0212c4f8, 0x0212c4d8, 0x0212c5b8))
#else
#define g_0212C4F8 data_0212c4f8
#define func_02017054 _Z13func_02017054v
#endif
#if defined(EXTERN_C_DECL)
#define g_0212C58C (*(volatile u16 *)REGW(0x0212c58c, 0x0212c56c, 0x0212c64c))
#else
#define g_0212C58C g_0212c58c
#endif
#if defined(EXTERN_C_DECL)
#define g_0212c510 ((u8 *)REGW(0x0212c510, 0x0212c4f0, 0x0212c5d0))
#endif

#endif
