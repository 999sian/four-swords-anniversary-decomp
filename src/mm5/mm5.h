// Shared declarations for src/mm5/** -- main-mode 5 (player-name entry / file select).
//
// This is NOT a sub-mode cluster: the whole span 0x020783D8..0x0207BFF8 is main-mode 5's own
// code.  MainMode05 @0x0207852C (owned elsewhere) forwards through the sub-state table
// 0x02116728 indexed by the byte at 0x0212C500; the handlers reached that way, and the widget /
// entity layer they drive, are the functions in this directory.
//
// The sub-state byte that selects the top-level phase of the screen is 0x0212C4DC
// (dsd calls it the phase counter of main mode 0; here it is mode 5's own phase).
// 0x0212C7C8 is an 8-byte-stride array of per-file records; 0x0212C7F0 is the matching
// 8-byte-stride array of per-file flag words.  0x0212C9A8 is the name-entry state block.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#ifdef __cplusplus
#define EXTERN_C_DECL extern "C"
#else
#define EXTERN_C_DECL extern
#endif

// --- dispatch / mode state ----------------------------------------------------------------
extern "C" u8  g_mainMode;        // 0x0212C4E4
extern "C" u8  g_subMode;         // 0x0212C4D0
extern "C" u8  g_0212C4B8;        // 0x0212C4B8
extern "C" u8  g_0212C4D4;        // 0x0212C4D4
extern "C" u8  g_0212C4DC;        // 0x0212C4DC  mode-5 top-level phase
extern "C" u8  g_0212C4F8;        // 0x0212C4F8
extern "C" u8  g_mode500;         // 0x0212C500  sub-state index inside main mode 5
extern "C" u8  g_fileFlagsIdx;    // 0x0212C504  index into the 0x0212C7F0 flag array
extern "C" u16 g_0212C58C;        // 0x0212C58C  (4 u16: copied as one 8-byte block)
extern "C" u8  g_0212C594;        // 0x0212C594
extern "C" u8  g_0212C5AC;        // 0x0212C5AC
extern "C" u32 g_0212C648;        // 0x0212C648
extern "C" u32 g_0212C64C;        // 0x0212C64C
extern "C" void* g_0212C564;      // 0x0212C564  current "screen object" fn ptr
extern "C" u32 g_02134900;        // 0x02134900
extern "C" u32 g_0213491C;        // 0x0213491C  active-object bit mask
extern "C" u16* g_021349C0;       // 0x021349C0  BG/tile descriptor block
extern "C" u16* g_02134C30;       // 0x02134C30  32-entry u16 key->state table (end 0x02134CB0)
extern "C" u16* g_02134CB0;       // 0x02134CB0  end of that table
extern "C" vu16 g_0212C75C;       // 0x0212C75C  BG control shadow
extern "C" vu16 g_021355A0;       // 0x021355A0  scroll/offset register shadow
extern "C" u8*  g_02116720;       // 0x02116720
extern "C" void (*g_tab16728[])();// 0x02116728  main-mode-5 handler table
extern "C" u8*  g_0211678C;       // 0x0211678C
extern "C" u16* g_021167C4;       // 0x021167C4  2 u16 per file: tile-bank ids
extern "C" s8*  g_021167FC;       // 0x021167FC  s8 sign/direction table
extern "C" void (*g_02116800[])();// 0x02116800  32 per-behavior handlers (index = byte2 & 31)
extern "C" u8*  g_0211682C;       // 0x0211682C  per-file-slot table (index = 0x0212C7C8[1])
extern "C" void** g_02117A88;      // 0x02117A88
extern "C" u8*  g_02117AA0;       // 0x02117AA0
extern "C" u8*  g_02117ABC;       // 0x02117ABC  4-byte pattern descriptors
extern "C" u8*  g_02171D58;        // 0x02171D58  UI/widget block
extern "C" u8*  g_02171D7C;        // 0x02171D7C
extern "C" u8*  g_02171DF8;        // 0x02171DF8
extern "C" void* g_02171E1C;       // 0x02171E1C  pointer to the world/map context
extern "C" u8*  g_02148FA0;        // 0x02148FA0
extern "C" u8*  g_02140FA0;        // 0x02140FA0
extern "C" u8*  g_02150FA0;        // 0x02150FA0
extern "C" u8*  g_0216F020;        // 0x0216F020
extern "C" u8*  g_020CF9B8;        // 0x020CF9B8  per-key bit masks
extern "C" s8*  g_020DC668;        // 0x020DC668
extern "C" u8*  g_020DC66C;        // 0x020DC66C
extern "C" u8*  g_020DC690;        // 0x020DC690
extern "C" s8*  g_020DC6B0;        // 0x020DC6B0
extern "C" s8*  g_020DC6B2;        // 0x020DC6B2
extern "C" s8*  g_020DC6CB;        // 0x020DC6CB
extern "C" s8*  g_020DC70A;        // 0x020DC70A
extern "C" s8*  g_020DC712;        // 0x020DC712
extern "C" u8*  g_020DC71C;        // 0x020DC71C
extern "C" s8*  g_020DC728;        // 0x020DC728  per-facing offset pair table
extern "C" s8*  g_020DC73C;        // 0x020DC73C
extern "C" s8*  g_020DC77C;        // 0x020DC77C  4 x s8 name layout tables

// per-file records (0x0212C7C8 + 8*i) and per-file flag words (0x0212C7F0 + 8*i)
extern "C" u8*  g_fileRecords;     // 0x0212C7C8
extern "C" u32* g_fileFlags;       // 0x0212C7F0
#define FILE_REC(i) (g_fileRecords + (i) * 8)
#define FILE_FLAG(i) (g_fileFlags[(i)])

// player-entity tables (index = g->id * 0x94)
extern "C" u8*  g_0212CEB0;        // 0x0212CEB0
extern "C" u8*  g_0212CEB2;        // 0x0212CEB2
extern "C" u8*  g_0212CEB4;        // 0x0212CEB4
extern "C" u8*  g_0212CEBC;        // 0x0212CEBC
extern "C" u8*  g_0212CEBF;        // 0x0212CEBF
extern "C" u8*  g_0212CEC2;        // 0x0212CEC2
extern "C" u32* g_0212CED8;        // 0x0212CED8  "instance" pointers
extern "C" u32* g_0212CEDC;        // 0x0212CEDC  "template" pointers
extern "C" u8*  g_0212CEE8;        // 0x0212CEE8
#define ENT_TAB(i)  (g_0212CEB0 + (i) * 0x94)
#define ENT_INST(i) (g_0212CEDC[(i)])
#define ENT_TMPL(i) (g_0212CED8[(i)])

// --- callees (ROM address in the trailing comment) -----------------------------------------
EXTERN_C_DECL void Mem_Set(void* p, int c, u32 n);        // 0x02015AE4
EXTERN_C_DECL void Mem_Copy(void* d, const void* s, u32 n); // 0x02015AF8
EXTERN_C_DECL void Mem_Copy2(const void* s, void* d, u32 n);// 0x02015D0C
EXTERN_C_DECL void func_02015C28(void* p, int c, u32 n);    // 0x02015C28
EXTERN_C_DECL void func_02015D3C(u32);                      // 0x02015D3C
EXTERN_C_DECL void* func_02016528(void*);                   // 0x02016528
EXTERN_C_DECL void func_020130D0(void* a, int b, s32 c, s32 d, u32 e); // 0x020130D0
EXTERN_C_DECL void func_02021C28(int, int, int);            // 0x02021C28
EXTERN_C_DECL void func_02028278(int);                      // 0x02028278
EXTERN_C_DECL void func_02028024(int);                      // 0x02028024
EXTERN_C_DECL void func_0202809C(int);                      // 0x0202809C
EXTERN_C_DECL void func_020280D0(int);                      // 0x020280D0
EXTERN_C_DECL void func_0202822C(int, int);                 // 0x0202822C
EXTERN_C_DECL void func_0202903C(void);                     // 0x0202903C
EXTERN_C_DECL void func_02029650(void);                     // 0x02029650
EXTERN_C_DECL void func_02028FE8(void);                     // 0x02028FE8
EXTERN_C_DECL void func_0202A39C(void);                     // 0x0202A39C
EXTERN_C_DECL void func_0202A568(void*);                    // 0x0202A568
EXTERN_C_DECL void func_0202A60C(void);                     // 0x0202A60C
EXTERN_C_DECL void func_02029B38(int);                      // 0x02029B38
EXTERN_C_DECL void func_02029D0C(int, int);                 // 0x02029D0C
EXTERN_C_DECL void func_02029FE8(int);                      // 0x02029FE8
EXTERN_C_DECL void func_0204A048(void);                     // 0x0204A048
EXTERN_C_DECL void func_0204A0B4(void);                     // 0x0204A0B4
EXTERN_C_DECL void func_0204BCC8(void);                     // 0x0204BCC8
EXTERN_C_DECL void func_0204BB9C(void);                     // 0x0204BB9C
EXTERN_C_DECL void func_0204BBB8(void);                     // 0x0204BBB8
EXTERN_C_DECL void* func_0204BE88(void*);                   // 0x0204BE88
EXTERN_C_DECL void func_0204C178(int, int);                 // 0x0204C178
EXTERN_C_DECL void func_0204625C(int, int, int);            // 0x0204625C
EXTERN_C_DECL void func_02050390(void*, int, void*, int);   // 0x02050390
EXTERN_C_DECL int  func_020506D8(int);                      // 0x020506D8
EXTERN_C_DECL void func_02054C4C(void*);                    // 0x02054C4C
EXTERN_C_DECL void* func_0205B67C(int, int);                // 0x0205B67C
EXTERN_C_DECL void func_0205B6F0(void);                     // 0x0205B6F0
EXTERN_C_DECL void func_0205B700(void);                     // 0x0205B700
EXTERN_C_DECL void* func_020909C8(void);                    // 0x020909C8
EXTERN_C_DECL int  func_02090EA4(void);                     // 0x02090EA4
EXTERN_C_DECL int  func_02090ECC(void*);                    // 0x02090ECC
EXTERN_C_DECL void func_02090FF4(void*); // 0x02090FF4
EXTERN_C_DECL u8*  func_02093B5C(void);                     // 0x02093B5C
EXTERN_C_DECL void func_02093BBC(void);                     // 0x02093BBC
EXTERN_C_DECL void func_0209B9CC(int, int);                 // 0x0209B9CC
EXTERN_C_DECL void func_020A1A30(u8*, u8*);                 // 0x020A1A30
EXTERN_C_DECL void func_020A1A88(u8*, int, int, int, int);  // 0x020A1A88
EXTERN_C_DECL int  func_020A1D20(void*);                    // 0x020A1D20
EXTERN_C_DECL void func_020A2138(u8*, int);                 // 0x020A2138
EXTERN_C_DECL void func_020A22CC(void);                     // 0x020A22CC
EXTERN_C_DECL void func_020A7410(u8);                       // 0x020A7410
EXTERN_C_DECL void func_020C70AC(int);                      // 0x020C70AC
EXTERN_C_DECL void func_020827A8(int);                      // 0x020827A8
EXTERN_C_DECL void func_02082EE0(int);                      // 0x02082EE0
EXTERN_C_DECL void* func_02083CA8(int, int);                // 0x02083CA8
EXTERN_C_DECL int  func_02083CCC(void*, int, int);          // 0x02083CCC
EXTERN_C_DECL void func_02084180(void*);                    // 0x02084180
EXTERN_C_DECL void func_020841B0(void*);                    // 0x020841B0
EXTERN_C_DECL u32  Rand32(void);                            // 0x0208455C (Thumb; state*3 ror 13)
EXTERN_C_DECL void func_020845B0(int, int, int);            // 0x020845B0 (Thumb)
EXTERN_C_DECL int  func_02085620(u8*);                      // 0x02085620
EXTERN_C_DECL void func_020857C8(void*);                    // 0x020857C8 (Thumb)
EXTERN_C_DECL void func_02085F98(void*, int);               // 0x02085F98 (Thumb)
EXTERN_C_DECL void func_02089E34(void*, int, int, int);     // 0x02089E34
EXTERN_C_DECL void func_0208A240(void*, int, int, int);     // 0x0208A240
EXTERN_C_DECL void func_0208AB14(void*);                    // 0x0208AB14
EXTERN_C_DECL void func_0208AE30(void*);                    // 0x0208AE30
EXTERN_C_DECL void* GetGlobalContext(void);                 // 0x0208DA4C
EXTERN_C_DECL int  func_0208DE54(void);                     // 0x0208DE54
EXTERN_C_DECL void func_020830EC(void);                     // 0x020830EC (Thumb)

// --- local cross-slice calls ----------------------------------------------------------------
// Widget / object helpers that live in other files of this cluster.
EXTERN_C_DECL void func_020783D8(int, int, int, int);       // 0x020783D8  build a file-icon object
EXTERN_C_DECL int  func_020784D8(void);                     // 0x020784D8  upload the palette table
EXTERN_C_DECL void func_02078638(int, int);                 // 0x02078638  set the BG3 descriptor quad
EXTERN_C_DECL void func_02078878(void);                     // 0x02078878  screen bring-up
EXTERN_C_DECL void func_02078A90(int);                     // 0x02078A90  refresh palette slots
EXTERN_C_DECL void func_02078C80(int, int);                 // 0x02078C80  per-slot icon set
EXTERN_C_DECL void func_02078F6C(int);                      // 0x02078F6C  screen start
EXTERN_C_DECL void func_02079008(void);                     // 0x02079008
EXTERN_C_DECL void func_02079090(void);                     // 0x02079090  countdown tick
EXTERN_C_DECL void func_02079194(void);                     // 0x02079194  phase machine 0..3
EXTERN_C_DECL void func_02079370(void);                     // 0x02079370  main per-frame update
EXTERN_C_DECL int  func_02079B74(void);                     // 0x02079B74  wireless scan
EXTERN_C_DECL void func_02079C24(void);                     // 0x02079C24  wireless retry tick
EXTERN_C_DECL void func_02079CC0(void);                     // 0x02079CC0  main-mode switch
EXTERN_C_DECL void func_02079DCC(void);                     // 0x02079DCC  14-case sub machine
EXTERN_C_DECL void func_0207A3E4(void);                     // 0x0207A3E4  6-case sub machine
EXTERN_C_DECL void func_0207A790(void);                     // 0x0207A790  2-case sub machine
EXTERN_C_DECL void func_0207A8E4(void);                     // 0x0207A8E4  linked-list sub machine
EXTERN_C_DECL void func_0207ABB4(void);                     // 0x0207ABB4
EXTERN_C_DECL void func_0207AD60(void);                     // 0x0207AD60  cursor/scroll animation
EXTERN_C_DECL int  func_0207AEEC(int);                      // 0x0207AEEC  install icon in a slot
EXTERN_C_DECL void func_0207AF94(void*);                    // 0x0207AF94  create player entity
EXTERN_C_DECL void func_0207B190(void*);                    // 0x0207B190  entity tick
EXTERN_C_DECL void func_0207B400(void*);                    // 0x0207B400  entity tick (alt)
EXTERN_C_DECL void func_0207B560(void*, void*);             // 0x0207B560  entity state transfer
EXTERN_C_DECL int  func_0207B868(int);                      // 0x0207B868  capability test
EXTERN_C_DECL void func_0207B908(void*);                    // 0x0207B908  entity AI step
EXTERN_C_DECL void func_0207BC48(void*);                    // 0x0207BC48  3x3 tile blit
EXTERN_C_DECL void func_0207BCD4(void);                     // 0x0207BCD4  clear the work area
EXTERN_C_DECL void func_0207BD00(int, int, int);            // 0x0207BD00  key dispatch
EXTERN_C_DECL void func_0207BDE0(int, int, void*);          // 0x0207BDE0  behaviour dispatch
