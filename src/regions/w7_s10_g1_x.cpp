// Group 1 of slice 0x02067040-0x0206DC1C, the bodies that lie OUTSIDE the carved unit.
// dsd/arm9/delinks.txt carves src/regions/s10_g1.cpp as 0x02067040-0x02067890 only
// (func_02067040, func_02067770), so these verified bodies live here; the declarations are
// copied from that file, whose header comment explains the recurring idioms.
// s10.h declares func_02076fe0 as (int) and func_02085f98 as one-argument; this file calls them
// with a u32 and two arguments, so the header's declarations are renamed out of the way first.
#define EXTERN_C_DECL extern "C"

#define func_02076fe0 s10h_arity1_func_02076fe0
#define func_02085f98 s10h_arity1_func_02085f98
#include "s10.h"

extern "C" void g_entSlots(...);

extern "C" void func_02021c28(...);

extern "C" void L_02085f98(...);

extern "C" void Ent_Free(...);
#undef func_02076fe0
#undef func_02085f98

extern "C" {
extern u8   s10g1_020da5c4[];    // 0x020DA5C4
extern u32  s10g1_020cf9b8[];    // 0x020CF9B8  u32[] team bit masks (s10.h types it u8[])
extern u8   s10g1_0212c4dc[];     // mode byte
extern u8   s10g1_0212c594[];     // u16 gate flag
// 0x0213492C / 0x0213492E: a 4-byte record of two u16s, indexed sel*2 over a u16 array
// (2 * 2 = the ROM's lsl #2).  Two bytes apart, indexed the same way.
extern u16  s10g1_0213492c[];     // u16[] @ 0x0213492C
extern u16  s10g1_0213492e[];     // u16[] @ 0x0213492E
extern u32  s10g1_02134954b[];    // 0x02134954 u32[] team masks
// 0x02115B28: a 4-byte-stride table indexed by (byte / 4).  The division spelling is
// deliberate -- `>> 2` folds to `bic #3` here and `/ 4` does not.  See docs/CODegen.md 13hh,
// including the boundary CseMotion measured: in isolation the two operators are identical,
// so the lever only exists in a context where the index is a reused load.
extern u32 s10g1_02115b28[];
extern u8   s10g1_02115b14[];     // 0x02115B14  u8[] lut
extern u8   s10g1_020da420[];     // 0x020DA420  u8[] lut
extern u16* s10g1_020da450[];     // 0x020DA450  u16*[] per-mode tile blocks

void  func_0204fd40(void* a);                     // 0x0204FD40
void* func_0204d634(u8 a, u8 b);                  // 0x0204D634
void  func_020602c(void* a, u8 b, u8 c, u8 d);    // 0x0204602C
u32   func_0204600(u32 a);                      // 0x02084600
u16   func_02083d4c(u16 a, u16 b);                // 0x02083D4C  thumb
void  func_020625c(u32 a, u8 b);                  // 0x0204625C
void  func_020768d8(void* a);                     // 0x020768D8
void  func_020769d4(void* a, u8 b);               // 0x020769D4
void  func_02076fe0(u32 a);                       // 0x02076FE0
void  func_02085f98(void* a, u8 b);               // 0x02085F98




















}
