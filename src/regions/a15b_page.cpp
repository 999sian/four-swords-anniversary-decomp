// Entity behaviour cluster 0x02069030..0x020696E0 (7 of the 11 dsd functions on the 0x02069000
// page).  0x020690A0 is a 464-byte four-way table walk and is not claimed; 0x020692A8,
// 0x0206930C and 0x02069448 are byte-exact in src/regions/s10_g2.cpp and are deliberately
// absent here so the two units do not overlap.
//
// Same 0x94-byte object as src/regions/a15_entity.cpp (see a15_entity.h) - the +0x14 state
// byte, the +0x1C packed control word and the 0x02115C78 s16 position table are all shared.
#define EXTERN_C_DECL extern "C"

#include "a15_entity.h"

extern "C" void func_020690a0(...);

extern "C" void g_entSlots(...);
extern "C" void Obj_Commit(...);

extern "C" void Obj_SetTile(...);
extern "C" void data_02115be2(...);
extern "C" void Pad_SetBlend(...);
extern "C" void data_02115c78(...);

EXTERN_C_DECL u8  g_021349c0[];      // 0x021349C0
EXTERN_C_DECL u8* g_0212c75c;        // 0x0212C75C  byte base: +0x66 / +0x68 are the s16 pair
EXTERN_C_DECL u32* tbl_020cf9b8;     // 0x020CF9B8  ldr [base,idx lsl #2]: u32 stride
EXTERN_C_DECL u32* tbl_02134954;     // 0x02134954  ldr [base,idx lsl #2]: u32 stride

EXTERN_C_DECL const u8   tbl_02115BE2[];   // 0x02115BE2  ldrb [base,idx]
EXTERN_C_DECL const s16  tbl_02115C78[];   // 0x02115C78  ldrsh [base,idx<<1]
EXTERN_C_DECL void  func_020859e0(Ent*, u8);      // 0x020859E0  thumb
EXTERN_C_DECL void  func_02085980(Ent*);          // 0x02085980  thumb
EXTERN_C_DECL void  func_0204be88(Ent*);          // 0x0204BE88
EXTERN_C_DECL void  func_02076fe0(s32);           // 0x02076FE0
EXTERN_C_DECL void  func_0202b5d4(s32, s32);       // 0x0202B5D4
EXTERN_C_DECL void  func_0202b620(s32, s32, s32);  // 0x0202B620
EXTERN_C_DECL void  func_0202b598(s32);            // 0x0202B598
EXTERN_C_DECL void  func_0204625c(s32, s32);       // 0x0204625C

static s32 EntG_Scan(Ent* e);







