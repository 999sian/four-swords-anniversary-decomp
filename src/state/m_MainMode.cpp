// Main-mode dispatch table (0x02117EF0, 13 entries, indexed by g_mainMode @0x0212C4E4).
// Every entry is a small trampoline that forwards into a per-mode table of handlers indexed by the
// byte at 0x0212C500 -- the main-mode's own sub-state. Owner of the table itself: docs/names
// (MainModeTable); this file reconstructs the handlers.
// rom: 0x0202a78c MainMode00
#define EXTERN_C_DECL extern "C"

#include "state.h"

extern "C" void data_02116728(...);

extern "C" void data_020dc668(...);

extern "C" u8 g_mode500;                     // 0x0212C500  sub-state index inside a main mode
extern "C" u8 g_mode504;                     // 0x0212C504
extern "C" void (*g_tab04A24[])();           // 0x02104A24
extern "C" void (*g_tab03678[])();           // 0x02103678  mode 2 handlers
extern "C" void (*g_tabF25F0[])();           // 0x020F25F0  mode 3 handlers
extern "C" void (*g_tabF25A8[])();           // 0x020F25A8  mode 8 handlers
extern "C" void (*g_tabF29FC[])();           // 0x020F29FC  mode 9 handlers
extern "C" void (*g_tab16708[])();           // 0x02116708  mode 10 handlers
extern "C" void (*g_tab271CC[])();           // 0x021271CC  mode 11 handlers
extern "C" void (*g_tab2720C[])();           // 0x0212720C  mode 12 handlers
extern "C" void (*g_tab15268[])();           // 0x02115268  mode 6 handlers
extern "C" void (*g_tab17E18[])();           // 0x02117E18  mode 4 handlers
extern "C" void (*g_mode564)();              // 0x0212C564  current "screen object" pointer
extern "C" void func_0208455C(void);         // 0x0208455C
extern "C" void func_02050EF0(void);         // 0x02050EF0
extern "C" void func_020830EC(void);         // 0x020830EC (blx target of MainMode03)


extern "C" u8 g_mode500;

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

void MainMode00(void) {                       // 0x0202A78C
    switch (g_0212C4DC) {
    case 0: {
        g_0212C75C[0] = 0x100;
        u16 blank = 8;
        g_0212C75C[4] = blank;
        func_02029FE8(4);
        func_02029B38(3);
        func_02029A50(g_021349C0, 40);
        g_021349C0[2] = 0xf0;
        *(vu16*)0x05000000 = 0;
        g_021355A0 = 0;
        func_0204625C(0, blank);
        func_02012EA8();
        REG_DISPCNT_SUB |= 0x10000;
        g_0212C4DC++;
        break;
    }
    case 1:
        func_0204ED00();
        if (func_0202A8BC() == 0) break;
        func_0204625C(3, 8);
        break;
    case 2:
        if (g_0212C5AC == 0) g_0212C4DC = 4;
        break;
    case 3:
        if (func_0202A8BC() == 0) break;
        func_0204625C(3, 8);
        break;
    case 4:
        if (g_0212C5AC != 0) break;
        func_02082EE0(7);
        break;
    }
}
