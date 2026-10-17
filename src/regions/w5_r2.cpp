#include "w5_r2.h"



extern "C" u32 g_subtaskPack;    // 0x0212c55c
extern "C" u32 g_subtaskVariant; // 0x0212c560
extern "C" u32 Pack_Offset(int); // 0x0209b700
extern "C" u32 Var_Offset(int);  // 0x0209b734

// rom: 0x020ac3d0 func_020ac3d0
extern "C" u32 func_020ac3d0(int index, int variant) {
    if (variant) return g_subtaskVariant + Var_Offset(index);
    return g_subtaskPack + Pack_Offset(index);
}
