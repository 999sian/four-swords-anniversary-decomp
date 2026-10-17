// Main mode 2 ("in-game") handlers; cluster 0x02047490..0x020499C8 has carved gaps:
// 0x02048DE8..0x02048FA0 (m_Mode2InGame.cpp) and 0x02048FA0..0x02049A28
// (regions/s6_mode2_tail.cpp) are owned by their carved units.
// main() calls MainMode02 (src/state/m_MainMode.cpp, 0x02047454) which forwards into
// PTR_Mode2[g_mode500] (0x02103678).  Entries 0..11 of that table are:
//   0 0x02047490  1 0x02047564  2 0x02047794  3..5 0x02047478 (shared stub, other cluster)
//   6 0x02047814 (other cluster) 7 0x02047B14  8 0x02047C9C  9 0x02047E34
//  10 0x020483F8 11 0x02048948
// so this file owns modes 0,1,2,7,8,9,10,11 plus their private helpers.
//
// The state the whole set works on is the block at 0x0212C7C8, already named `g_stageInfo`
// by src/state/c3_Screens789.cpp: a per-stage record holding the number of on-screen actors,
// a facing/animation nibble table, an elapsed-frame counter and four 8-byte actor records
// (u32 flags at +0x28, u8 face bits at +0x2D) that the helpers below probe for HP bars,
// facing directions and palette assignment.  0x0212CEB0 is the parallel 0x94-byte per-stage
// record table, 0x0212C5EC a per-slot byte table (both reached only through the loads the
// ROM makes, so they stay as literal addresses here).
//
// rom: 0x02047490 Mode2_Stage0Arm
// rom: 0x02047794 Mode2_Phase2
// rom: 0x02047838 Mode2_Screen2Init
// rom: 0x0204794c Mode2_Phase3
// rom: 0x02048264 Mode2_AllReady
// rom: 0x020482e4 Mode2_UpdateTimer
// rom: 0x02048378 Mode2_TimerDigits
#define EXTERN_C_DECL extern "C"

#include "state.h"

extern "C" void Pool_Reset(...);

extern "C" void Msg_ClearCounters(...);

extern "C" void MM06_ResetAll(...);

extern "C" void En_table(...);
extern "C" void SubModeValueTable(...);

extern "C" void WmManager_instance(...);
extern "C" void MM06_BlitVram(...);

extern "C" void Actor_Actor(...);
extern "C" void g_entTick(...);

typedef unsigned char u8;

extern "C" u8 g_0212C7C8[];   // 0x0212C7C8  per-stage state block (see header)
#define ST g_0212C7C8

// tables reached only through the ROM's own literal loads
extern "C" u32 g_0212C7D4[];   // 0x0212C7D4  per-actor u32 table
extern "C" u8  g_0212C7F0[];   // 0x0212C7F0  8-byte-stride per-actor table
extern "C" u8  g_0217D36C[0x20];// 0x0217D36C  timer readouts written as u32 slots holding u16 (+8, +0xC, +0x10, +0x14)
extern "C" u16 g_021036C8[];   // 0x021036C8  digit-count limits
extern "C" u16 g_021037C8[];   // 0x021037C8  digit-count limits (variant)
extern "C" u8  g_021037D8[];   // 0x021037D8  per-player digit-row pointers
extern "C" u8  g_021037EC[];   // 0x021037EC  per-player digit-row pointers (variant)
extern "C" u16 g_02103758[];   // 0x02103758  digit-count limits (mode 6 variant)
extern "C" u8  g_021036A8[];   // 0x021036A8  2 bytes per facing direction
// Offsets probe-verified under mwccarm dsi/1.2p1 with `typedef char chk[(OFF(x)==n)?1:-1]`,
// controls fired at 0x95 and 0x3a.  The `enum { 1/(OFF(x)==n) }` form is INERT - do not use it.
struct StageRec {          // 0x0212CEB0, 0x94 bytes per stage
    u8   pad0[0x28];
    u8*  p;              // +0x28  byte pointer to the object the stage points at (4 bytes on target)
    u8   pad1[0x0a];     // 0x2C..0x35 - without it f0 lands at +0x2C, not +0x36 (sizeof would be 0x8A)
    u8   f0;             // +0x36 low half of the "still loading" flag word (read raw:
    u8   f1;             // +0x37 the ROM loads it with `ldrh [r3,#0x36]`, unaligned)
    u8   pad2[0x5c];
};
extern "C" StageRec g_stageRec[];   // 0x0212CEB0  0x94-byte per-stage records
extern "C" u8  g_0212C5EC[];   // 0x0212C5EC  per-slot byte table
extern "C" u8  g_0212C4DC;     // 0x0212C4DC  main-mode-0 phase counter
extern "C" u8  g_mode500;     // 0x0212C500  main-mode sub-state (m_MainMode.cpp)
extern "C" u8  g_0212C504;    // 0x0212C504  current stage slot
extern "C" u8  g_0212C5AC;    // 0x0212C5AC  "still busy" flag
extern "C" u8  g_0212C5BC[];  // 0x0212C5BC  +0x12 cleared by the stage-0 init
extern "C" u8  g_0212C5CE;    // 0x0212C5CE
extern "C" u32 g_0212C53C;    // 0x0212C53C  current 0x94-byte stage record
extern "C" u32 g_0212C550;    // 0x0212C550
extern "C" u32 g_0212C554;    // 0x0212C554  saved copy of 0x0212C550
extern "C" u16 g_0212C584[];  // 0x0212C584  4 u16 live counters
extern "C" u16 g_0212C58C[];  // 0x0212C58C  4 u16 shadow counters
extern "C" u32 g_0212CA44[];  // 0x0212CA44  0x34-byte per-slot records
extern "C" u8  g_0216EFA8;    // 0x0216EFA8  phase counter of the stage-3 init
extern "C" u8  g_021349C0[];  // 0x021349C0  first VRAM tile-bank descriptor
extern "C" u16 g_0212C75C[];  // 0x0212C75C  BG/VRAM control shadow
extern "C" u16 g_021355A0;    // 0x021355A0  scroll/BG-offset register shadow
extern "C" u32 g_05000000;    // 0x05000000  first VRAM bank base
extern "C" u32 g_04000000;    // 0x04000000  sub-engine register block
extern "C" u32 g_0212C4F8;    // 0x0212C4F8
extern "C" u32 g_0212C4B8;    // 0x0212C4B8
extern "C" u16 g_0212C520;    // 0x0212C520
extern "C" u16 g_0212C510;    // 0x0212C510
extern "C" u16 g_0212C514;    // 0x0212C514
extern "C" u16 g_0212C540;    // 0x0212C540
extern "C" u16 g_0212C558;    // 0x0212C558
extern "C" u16 g_0212C54C;    // 0x0212C54C
extern "C" u16 g_0212C5BE;    // 0x0212C5BE
extern "C" u8  g_0212CAF0[];  // 0x0212CAF0  cleared by Mode2_Screen2Init
extern "C" u8  g_0212C820[];  // 0x0212C820  per-slot palette bytes
extern "C" u8  g_0212C878[];  // 0x0212C878  per-slot bytes copied into each stage record
extern "C" u8  g_0212C856;    // 0x0212C856
void Mode2_StageSetup(void);   // 0x02049654

EXTERN_C_DECL u32  func_0202a754(int a, u32 b);  // 0x0202A754
EXTERN_C_DECL void func_0202a60c(void);          // 0x0202A60C
EXTERN_C_DECL void func_0202a5f4(void);          // 0x0202A5F4
EXTERN_C_DECL void func_02029a50(void* p, int n);// 0x02029A50
EXTERN_C_DECL void func_02029b38(int n);         // 0x02029B38
extern "C" void func_02029d0c(int a, int b);     // 0x02029D0C
EXTERN_C_DECL void func_02029fe8(int n);         // 0x02029FE8
EXTERN_C_DECL void func_0202a700(void);          // 0x0202A700
EXTERN_C_DECL void func_0202b598(void);          // 0x0202B598
EXTERN_C_DECL void func_0202b5d4(int a, int b);  // 0x0202B5D4
EXTERN_C_DECL void func_0202b828(int a, int b, int c, int d);  // 0x0202B828
EXTERN_C_DECL void func_020827a8(int n);         // 0x020827A8
EXTERN_C_DECL void func_02053924(void);          // 0x02053924
EXTERN_C_DECL void func_02054a44(void);          // 0x02054A44
EXTERN_C_DECL void func_02054b64(void);          // 0x02054B64
EXTERN_C_DECL void func_0204a048(void);          // 0x0204A048
EXTERN_C_DECL void func_0204a0b4(void);          // 0x0204A0B4
EXTERN_C_DECL void func_0204bb9c(void);          // 0x0204BB9C
EXTERN_C_DECL void func_0204bbb8(void);          // 0x0204BBB8
EXTERN_C_DECL void func_0204cdd8(void);          // 0x0204CDD8
EXTERN_C_DECL void func_0204e58c(void);          // 0x0204E58C
EXTERN_C_DECL void func_0204e5d4(void);          // 0x0204E5D4
EXTERN_C_DECL void func_0204e70c(void);          // 0x0204E70C
EXTERN_C_DECL void func_02021a10(void);          // 0x02021A10
EXTERN_C_DECL void func_02021fb0(void);          // 0x02021FB0
EXTERN_C_DECL void func_02022dfc(void);          // 0x02022DFC
EXTERN_C_DECL void func_02023940(void);          // 0x02023940
EXTERN_C_DECL void func_02023b50(void);          // 0x02023B50
EXTERN_C_DECL void func_020247b8(void);          // 0x020247B8
EXTERN_C_DECL void func_02024880(void);          // 0x02024880
EXTERN_C_DECL void func_020264f4(void);          // 0x020264F4
EXTERN_C_DECL void func_02026b98(void);          // 0x02026B98
EXTERN_C_DECL void func_02027dc4(void);          // 0x02027DC4
EXTERN_C_DECL void func_0202903c(void);          // 0x0202903C
EXTERN_C_DECL void func_020363c(void);           // 0x020363C
EXTERN_C_DECL void func_0203728(void);           // 0x0203728
EXTERN_C_DECL void func_02093b5c(void);          // 0x02093B5C
EXTERN_C_DECL void func_02093bbc(void);          // 0x02093BBC
EXTERN_C_DECL void func_020a7410(int n);         // 0x020A7410
EXTERN_C_DECL void func_02076858(int a, int b, int c);  // 0x02076858
EXTERN_C_DECL void func_02076898(int a, int b, int c);  // 0x02076898
EXTERN_C_DECL void func_0207c334(void);          // 0x0207C334
EXTERN_C_DECL void func_0207c26c(void);          // 0x0207C26C
EXTERN_C_DECL void func_02056f0c(void);          // 0x02056F0C
EXTERN_C_DECL void func_02054d30(void);          // 0x02054D30
EXTERN_C_DECL void func_0206090(void);           // 0x0206090
EXTERN_C_DECL void func_0205f18(void);           // 0x0205F18
EXTERN_C_DECL void func_020610c(int n);          // 0x020610C
EXTERN_C_DECL void func_02054788(int n);         // 0x02054788
EXTERN_C_DECL void func_02072554(int n);         // 0x02072554
EXTERN_C_DECL void func_0209a00(void);           // 0x02049A00
EXTERN_C_DECL void func_02099c8(void);           // 0x020499C8

// helpers owned by other clusters
EXTERN_C_DECL int  func_020280e0(void);      // 0x020280E0  byte at 0x0212C9AB (low nibble compared)
EXTERN_C_DECL int  func_02080d0(void);       // 0x02080D0
EXTERN_C_DECL void func_0208078(int n);      // 0x0208078
EXTERN_C_DECL void func_02080e58(void);      // 0x02080E58
EXTERN_C_DECL void func_02080ed4(void);      // 0x02080ED4
EXTERN_C_DECL void func_02027a8(int n);      // 0x020827A8
EXTERN_C_DECL void func_0202ee0(int n);      // 0x02082EE0
EXTERN_C_DECL void func_020455c(void);       // 0x0208455C
EXTERN_C_DECL void* GetGlobalContext(void);  // 0x0208DA4C
EXTERN_C_DECL int  func_0208de54(void);      // 0x0208DE54
EXTERN_C_DECL void func_02076fe0(int id);    // 0x02076FE0
EXTERN_C_DECL void func_02076f40(int id);    // 0x02076F40
EXTERN_C_DECL void func_02015af8(const void* s, void* d, u32 n);  // 0x02015AF8 strncpy
EXTERN_C_DECL void func_02015ae4(void* d, const void* s, u32 n);  // 0x02015AE4 memset
EXTERN_C_DECL void func_02015b10(void* d, u32 v, u32 n);           // 0x02015B10
EXTERN_C_DECL void func_0204f38(int a);      // 0x02049F38
EXTERN_C_DECL void func_020499c8(void);      // 0x020499C8








// --- main mode 2, sub-states 0..3 -----------------------------------------------------------


