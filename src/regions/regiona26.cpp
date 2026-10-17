// Band A of cluster 0x0202A128-0x02030F8C: the screen-mode handshake driver - the two blitters,
// the pool remove, the mode-entry reset, the flag words and the handshake pollers.
//
// The header carries only the shared primitives; everything this band addresses is declared here
// under the a26_ prefix so no other band can collide on a name.
#include "regiona26.h"

// --- data (ROM addresses) --------------------------------------------------------------------
extern u8        a26_c4c8;         // 0x0212C4C8
extern u8        a26_c4e0;         // 0x0212C4E0
extern u32       a26_c528;         // 0x0212C528
extern u32       a26_c548;         // 0x0212C548
extern u32       a26_c56c;         // 0x0212C56C  set to 0x0212CCB0
extern u32       a26_c570;         // 0x0212C570  set to 0x0212CDB0
extern u16       a26_c574[3];      // 0x0212C574
extern u16       a26_c584[4];      // 0x0212C584  cleared four halfwords wide by 0x0202B54C
extern u16       a26_c58c[4];      // 0x0212C58C  the same four halfwords
extern u8        a26_c594[8];      // 0x0212C594
struct A26CfgC59C {                // 0x0212C59C
    u8  active;                   // +0x00
    u8  pad1[3];
    u16 timer;                    // +0x04
    u32 magic;                    // +0x08  always 0x04000040
};
extern A26CfgC59C a26_cfg_c59c;
extern u16       a26_c75c[0x32];   // 0x0212C75C  base of the halfword block Blend_Start writes
extern u32       a26_ccb0;         // 0x0212CCB0  the value Mode_EnterReset stores into a26_c56c
extern u32       a26_cdb0;         // 0x0212CDB0
extern void*     a26_dd90;         // 0x0212DD90
extern u32       a26_de50;         // 0x0212DE50
extern u8*       a26_61a0;         // 0x021361A0
extern u16       a26_a7a0[];       // 0x0213A7A0  the pool: +0 is the live count

// --- callees in other TUs -------------------------------------------------------------------
EXTERN_C_DECL void  func_0202a700(void);                  // 0x0202A700
EXTERN_C_DECL void  func_0202b590(void);                  // 0x0202B590
EXTERN_C_DECL void  func_0202b594(void);                  // 0x0202B594
EXTERN_C_DECL void  func_020158b0(int a);                 // 0x020158B0
EXTERN_C_DECL void  func_02015b10(int dst, int src, int size);  // 0x02015B10
EXTERN_C_DECL void  a5_sound(int id);                     // 0x02076FE0
EXTERN_C_DECL void  func_0205b700(void);                  // 0x0205B700
EXTERN_C_DECL void  Pad_SetBlend(u32 a, u32 b);           // 0x0204625C
EXTERN_C_DECL void  Msg_ClearBank(int id);                // 0x02028078
u32 Blend_ColourPair(u32 a, u32 b);                         // 0x0202A754 (w7_regiona26_x.cpp)

// rom: 0x0202a60c Mode_EnterReset
void Mode_EnterReset(void)
{
    *(u32*)0x04000000 = Blend_ColourPair(0, *(u32*)0x04000000);
    a26_c4e0 = 0;
    a26_c4c8 = 0;
    a26_c56c = (u32)&a26_ccb0;
    a26_c570 = (u32)&a26_cdb0;
    a26_c528 = (u32)&a26_de50;
    a26_c594[5] = 0;
    a26_c594[4] = 0;
    func_0202a700();
    func_02015b10(0xc0, 0x07000000, 0x400);
    func_02015b10(0xc0, (int)&a26_dd90, 0x800);
    func_02015b10(0, (int)&a26_ccb0, 0x200);
    func_02015b10(0, (int)&a26_61a0, 0x1000);
    if (a26_cfg_c59c.active == 0) {
        return;
    }
    func_020158b0(0);
    a26_cfg_c59c.active = 0;
}
