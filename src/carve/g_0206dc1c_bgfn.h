#ifndef G_0206DC1C_BGFN_H
#define G_0206DC1C_BGFN_H
// The background control block g_0212c75c declared as a function, in its own namespace because
// g_0206dc1c.cpp also declares it as a byte array. Tried on Chime_SpinA only: it gave the same code as a
// numeric REGW pointer there, so nothing includes this header yet.
namespace chimebg { extern "C" void g_0212c75c(void); }

struct ChimeBgControl {
    unsigned char pad00[0x16];
    unsigned short scrollX, scrollY;
};
#define gChimeBgControl ((ChimeBgControl*)chimebg::g_0212c75c)

// The frame counter as this file sees it: read only.
namespace chimeclock { extern "C" const unsigned short g_frameCounter; }

// Chime_SpinA's {x, y} scroll steps, as a plain (not const) table.
struct ChimeShakeStep { signed char x, y; };
namespace chimeshake { extern "C" signed char data_0211618e[]; }
namespace chimesteps { extern "C" ChimeShakeStep data_0211618e[]; }
#endif
