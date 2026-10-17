// Cluster r3_c4 - the ARM main-mode switch, the per-mode command-stream reader and the
// two actor dispatch stubs at 0x02080494 / 0x020829D8.
//
// Callees outside this chunk are declared with their ROM address.  The chunk's own helpers
// are defined in address order below, which is also mwcc's emission order for the file.
#include "r3_c4.h"

EXTERN_C_DECL void C4_02050ac4(void);        // 0x02050AC4
EXTERN_C_DECL void C4_020198e4(C4_ModeScratch* s);  // 0x020198E4
EXTERN_C_DECL void C4_02018530(void);        // 0x02018530
EXTERN_C_DECL void C4_02012c3c(void);        // 0x02012C3C
EXTERN_C_DECL void C4_02012c40(void);        // 0x02012C40
EXTERN_C_DECL void C4_02012e68(void);        // 0x02012E68
EXTERN_C_DECL void C4_0201c0e0(void);        // 0x0201C0E0
EXTERN_C_DECL s32  C4_0201c154(u32* p);       // 0x0201C154
EXTERN_C_DECL void C4_02019dd4(void);        // 0x02019DD4
EXTERN_C_DECL s32  C4_0201c1e8(u32* p);       // 0x0201C1E8
EXTERN_C_DECL void C4_02049a28(s32 a);       // 0x02049A28
EXTERN_C_DECL void C4_020828d4(void);        // 0x020828D4
EXTERN_C_DECL void C4_0208294c(void);        // 0x0208294C
EXTERN_C_DECL void C4_02082994(void);        // 0x02082994
EXTERN_C_DECL void C4_02015b5c(s32 a, s32 b, s32 c);  // 0x02015B5C
EXTERN_C_DECL void C4_0202a568(s32 a);       // 0x0202A568
EXTERN_C_DECL void C4_0218a804(u32* p, u32 n);   // 0x0218A804
EXTERN_C_DECL void C4_02082f90(void);        // 0x02082F90
EXTERN_C_DECL void C4_02089988(u8* p);        // 0x02089988
EXTERN_C_DECL void C4_0204be88(u8* p);       // 0x0204BE88
EXTERN_C_DECL void C4_02080b60(u8* p);       // 0x02080B60

#pragma arm on






