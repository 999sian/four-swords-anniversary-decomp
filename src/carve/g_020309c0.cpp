
#include "../region.h"

#pragma cplusplus off

typedef unsigned char u8;

void L_02085980();                  /* Obj_Commit (Thumb) */
void L_020859e0();                  /* Obj_SetTile (Thumb) */
unsigned int L_0208455c(void);      /* Rand32 (Thumb) */

// rom: 0x20309c0 func_020309c0
void func_020309c0(u8* e)
{
    L_02085980(e);
    if (e[0x29] == 0)
        return;
    if (e[0x29] == 1) {
        e[0x3c] |= 0x80;
        return;
    }
    e[0x14] = 1;
    e[0x17] = (L_0208455c() + 0x1e) & 0x3c;
    L_020859e0(e, 0);
}
