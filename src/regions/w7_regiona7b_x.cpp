// Strays moved out of the carved unit src/regions/regiona7b.cpp (extent 0x02050354..0x020503d0):
// these verified functions live elsewhere in the ROM, so they cannot sit in that object.
// func_020545fc and func_02053ab8 now live in their own carved unit, src/regions/regiona10.cpp.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#define EXTERN_C_DECL extern "C"

EXTERN_C_DECL u8  g_020d8104[];    // 0x020D8104  two 5-byte command blocks
EXTERN_C_DECL s32 func_0208455c(void);   // 0x0208455C (thumb) Rand32
EXTERN_C_DECL void func_0204e690(u8* p, int n);  // 0x0204E690


