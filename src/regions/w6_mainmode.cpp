// Main-mode dispatch table (0x02117EF0, 13 entries, indexed by g_mainMode @0x0212C4E4).
// Every entry is a small trampoline that forwards into a per-mode table of handlers indexed by the
// byte at 0x0212C500 -- the main-mode's own sub-state. Owner of the table itself: docs/names
// (MainModeTable); this file reconstructs the handlers.  Mode 8's trampoline (0x02028B34) is
// claimed from the carved unit src/regions/s1_drv.cpp under dsd's name _Z10MainMode02v, mode 9's
// (0x0204437C) from the carved unit src/regions/s05_b4.cpp, mode 6's (0x02055170) from the
// carved unit src/regions/regiona10.cpp.
// rom: 0x0207852c MainMode05
// rom: 0x02047450 MainMode01
// rom: 0x02047454 MainMode02
// rom: 0x0202a968 MainMode03
// rom: 0x02077810 MainMode10
// rom: 0x020c83b8 MainMode11
// rom: 0x020c8998 MainMode12
#define EXTERN_C_DECL extern "C"

#include "state.h"

extern "C" void data_02116728(...);

extern "C" void data_020dc668(...);

extern "C" u8 g_mode500;                     // 0x0212C500  sub-state index inside a main mode
extern "C" u8 g_mode504;                     // 0x0212C504
extern "C" void (*g_tab03678[])();           // 0x02103678  mode 2 handlers
extern "C" void (*g_tabF25F0[])();           // 0x020F25F0  mode 3 handlers
extern "C" void (*g_tab16708[])();           // 0x02116708  mode 10 handlers
extern "C" void (*g_tab271CC[])();           // 0x021271CC  mode 11 handlers
extern "C" void (*g_tab2720C[])();           // 0x0212720C  mode 12 handlers
extern "C" void (*g_tab17E18[])();           // 0x02117E18  mode 4 handlers
extern "C" void (*g_mode564)();              // 0x0212C564  current "screen object" pointer
extern "C" void func_020830EC(void);         // 0x020830EC (blx target of MainMode03)

void MainMode01(void) {}                                     // 0x02047450

void MainMode02(void) { g_tab03678[g_mode500](); }            // 0x02047454

void MainMode03(void) {                                       // 0x0202A968
    g_tabF25F0[g_mode500]();
    g_mode564();
    func_020830EC();
}

void MainMode11(void) { g_tab271CC[g_mode500](); }            // 0x020C83B8

void MainMode12(void) { g_tab2720C[g_mode500](); }            // 0x020C8998

// ---- main mode 0: the boot/first-run screen ------------------------------------------------
extern "C" u8 g_0212C4DC;                    // 0x0212C4DC  phase counter of main mode 0
extern "C" u8 g_0212C5AC;                    // 0x0212C5AC  "ready" flag polled by phases 2/4
extern "C" vu16 g_0212C75C[];                // 0x0212C75C  BG/VRAM control shadow (0x100 = blank)
extern "C" vu16 g_021349C0[];                // 0x021349C0  first VRAM tile-bank descriptor
extern "C" vu16 g_021355A0;                  // 0x021355A0  scroll/BG-offset register shadow
extern "C" void func_02029FE8(int);          // 0x02029FE8
extern "C" void func_02029B38(int);          // 0x02029B38
extern "C" void func_02029A50(vu16* p, int n);  // 0x02029A50
extern "C" void func_0204625C(int a, int b);    // 0x0204625C
extern "C" void func_02012EA8(void);         // 0x02012EA8
extern "C" void func_0204ED00(void);         // 0x0204ED00
extern "C" int  func_0202A8BC(void);         // 0x0202A8BC
extern "C" void func_02082EE0(int);          // 0x02082EE0

// ---- main mode 4: the story/book screen ----------------------------------------------------
extern "C" int  func_02028FE8(void);        // 0x02028FE8
extern "C" void func_02029650(void);        // 0x02029650
extern "C" void func_02056F0C(void);        // 0x02056F0C
extern "C" void func_02023B50(void);        // 0x02023B50
extern "C" void func_0208309C(void);        // 0x0208309C (Thumb)
extern "C" void func_02080ED4(void);        // 0x02080ED4
extern "C" void func_020830EC(void);        // 0x020830EC (Thumb)
extern "C" void func_0202903C(void);        // 0x0202903C


// ---- main mode 5: player-name entry / file-select ------------------------------------------
struct NameState {                 // 0x0212C9A8
    u8 pad0[0x3c];
    u32 flag3c;                    // +0x3C  set while modes 6..8 are active
    u8 pad1[0xd0 - 0x40];
    struct { u32 ch:2; } f0d0;     // +0xD0  bitfield: which of the 4 table bytes to use
};
extern "C" u8 g_0212C9A8[];        // 0x0212C9A8  player/file state block (also read by wifi code)
struct Bf2 {  // 16 x 2-bit selector fields packed in one word
    u32 f00:2, f01:2, f02:2, f03:2, f04:2, f05:2, f06:2, f07:2;
    u32 f08:2, f09:2, f10:2, f11:2, f12:2, f13:2, f14:2, f15:2;
};
extern "C" u8 g_0212C7C8;          // 0x0212C7C8  player index + 2
extern "C" u32 g_02171E1C;         // 0x02171E1C  another global context pointer
extern "C" u8 g_020DC668[];        // 0x020DC668  4-byte character table
extern "C" void (*g_tab16728[])(); // 0x02116728  mode 5 handlers

