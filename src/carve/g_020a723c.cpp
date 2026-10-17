#include "a3_class_02124b80.h"

extern "C" int func_02056160(int, void*);

// rom: 0x020a723c func_020a723c
extern "C" void func_020a723c(int a) {
    a &= 7;
    int r = func_02056160(a, &g_021350b0[a]);
    switch (r) {
    case 3: case 4: case 6: case 8:
        func_020a72b0(a);
    }
    g_021350b0[a].state = r;
}
