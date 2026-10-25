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
#ifdef __cplusplus
/* The carving doesn't export the stage-3 live row (one word into the 0x0216EFA8 block), the
   Screen4 scratch buffer or the 0x02171C84 work block: reach them by address. */
extern "C" inline unsigned int (*carve_row_0216efac())[] { return (unsigned int (*)[])REGW(0x0216efac, 0x0216ef8c, 0x0216f06c); }
extern "C" inline unsigned char (*carve_buf_0216f020())[] { return (unsigned char (*)[])REGW(0x0216f020, 0x0216f000, 0x0216f0e0); }
extern "C" inline unsigned char (*carve_buf_02171c84())[] { return (unsigned char (*)[])REGW(0x02171c84, 0x02171c64, 0x02171d44); }
#define g_0216EFAC (*carve_row_0216efac())
#define data_0216f020 (*carve_buf_0216f020())
#define data_02171c84 (*carve_buf_02171c84())
#else
#ifdef __cplusplus
/* The carving doesn't export the stage-3 live row (one word into the 0x0216EFA8 block), the
   Screen4 scratch buffer or the 0x02171C84 work block: reach them by address. */
extern "C" inline unsigned int (*carve_row_0216efac())[] { return (unsigned int (*)[])REGW(0x0216efac, 0x0216ef8c, 0x0216f06c); }
extern "C" inline unsigned char (*carve_buf_0216f020())[] { return (unsigned char (*)[])REGW(0x0216f020, 0x0216f000, 0x0216f0e0); }
extern "C" inline unsigned char (*carve_buf_02171c84())[] { return (unsigned char (*)[])REGW(0x02171c84, 0x02171c64, 0x02171d44); }
#define g_0216EFAC (*carve_row_0216efac())
#define data_0216f020 (*carve_buf_0216f020())
#define data_02171c84 (*carve_buf_02171c84())
#else
#define g_0216EFAC data_0216efac
#endif
#endif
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
#endif
#if defined(EXTERN_C_DECL)
#define g_0212C58C (*(volatile u16 *)REGW(0x0212c58c, 0x0212c56c, 0x0212c64c))
#else
#define g_0212C58C g_0212c58c
#endif
#if defined(EXTERN_C_DECL)
#define g_0212c510 ((u8 *)REGW(0x0212c510, 0x0212c4f0, 0x0212c5d0))
#else
#define g_0212c510 data_0212c510
#endif
/* g_020779b8 (func_02077b54) and w3_b2020_d.h spell these with g_; the carving exports them as
   data_ symbols. */
#define g_0212c4b8 data_0212c4b8
#define g_0212c514 data_0212c514
#define g_0212c520 data_0212c520
#define g_0212c538 data_0212c538
#define g_02134cb0 data_02134cb0
/* ARM9i (DSi) work words of func_02012264 that the carving doesn't export at all: they are
   reached by address.  The accessor form keeps `extern "C" u32 data_021bfb04;` a valid
   declaration (of the accessor) where a file still declares the name. */
#ifdef __cplusplus
extern "C" inline unsigned int *arm9i_word_021bfb04() { return (unsigned int *)REGW(0x021bfb04, 0x021bfae4, 0x021bfbc4); }
extern "C" inline unsigned int *arm9i_word_021bfb08() { return (unsigned int *)REGW(0x021bfb08, 0x021bfae8, 0x021bfbc8); }
#define data_021bfb04 (*arm9i_word_021bfb04())
#define data_021bfb08 (*arm9i_word_021bfb08())
#endif
/* g_020ad020: Cls_02124b38__vptr_user4 takes its receiver in r0, but the file's prototype says
   (void) and the whole-image gate blocks editing it; this gives prototype and definition the
   parameter (same staging as r7c_g2d.h).  No other includer of region.h names the function. */
#ifdef __cplusplus
#define Cls_02124b38__vptr_user4(args) Cls_02124b38__vptr_user4(unsigned char* receiver)
#endif
/* g_020ad020: Cls_02124b38__vptr_user4 takes its receiver in r0, but the file's prototype says
   (void) and the whole-image gate blocks editing it; this gives prototype and definition the
   parameter (same staging as r7c_g2d.h).  No other includer of region.h names the function. */
#ifdef __cplusplus
#define Cls_02124b38__vptr_user4(args) Cls_02124b38__vptr_user4(unsigned char* receiver)
#endif
/* Names the carving doesn't export: main-mode-5's UI block (0x02171D58) and word view of the
   file records (0x0212C7C8, exported as g_0212c7c8), and the ARM9i Thumb routine at
   0x021870E0, which lives outside the ARM9 image (the original's blx carries no relocation).
   The accessor form keeps `extern "C" u8 MM5_UI[];` / `extern "C" void arm9i_021870e0(int);`
   valid declarations (of the accessors). */
#define MM5_REC32 g_0212c7c8
#ifdef __cplusplus
extern "C" inline unsigned char (*carve_ui_02171d58())[] { return (unsigned char (*)[])REGW(0x02171d58, 0x02171d38, 0x02171e18); }
extern "C" inline void (*arm9i_fn_021870e0())(int) { return (void (*)(int))REGW(0x021870e0, 0x021870c0, 0x021871a0); }
#define MM5_UI (*carve_ui_02171d58())
#define arm9i_021870e0 (*arm9i_fn_021870e0())
/* Main-mode-5 views of the display-control shadow (0x0212C75C), the name-entry block (0x0212C9A8)
   and the second icon tile page (0x02150FA0): same accessor form as MM5_UI. */
extern "C" inline unsigned char (*carve_disp_0212c75c())[] { return (unsigned char (*)[])REGW(0x0212c75c, 0x0212c73c, 0x0212c81c); }
extern "C" inline unsigned char (*carve_name_0212c9a8())[] { return (unsigned char (*)[])REGW(0x0212c9a8, 0x0212c988, 0x0212ca68); }
extern "C" inline unsigned char (*carve_tiles_02150fa0())[] { return (unsigned char (*)[])REGW(0x02150fa0, 0x02150f80, 0x02151060); }
#define MM5_DISP (*carve_disp_0212c75c())
#define MM5_NAME (*carve_name_0212c9a8())
#define MM5_FA0 (*carve_tiles_02150fa0())
/* Exported under their carve names (a_icon / c_mainmode5_update view MM5_BG as u8[] and u16[]). */
#define MM5_BG g_021349c0
#define MM5_CUR g_0212c648
#endif

#endif
