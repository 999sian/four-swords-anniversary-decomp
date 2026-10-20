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

#endif
