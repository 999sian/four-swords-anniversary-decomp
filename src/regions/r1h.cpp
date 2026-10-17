// Slice r1, unit H: 0x020106D8..0x0201F730 (SDK block: FS / GX / MI / OS / PXI / SND / TP / WM).
#define EXTERN_C_DECL extern "C"

#include "r1h.h"

extern "C" void func_02019704(...);

extern "C" void func_02019718(...);

extern "C" void func_0201a948(...);

// ---- MI fast fill -------------------------------------------------------------------------
// rom: 0x02015b10 R1h_MIiCpuFill
asm void R1h_MIiCpuFill(void* dst, u8 v, u32 n)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb}
    add sb, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
_L2015b3c:
    cmp r1, ip
    stmltia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
    blt _L2015b3c
_L2015b48:
    cmp r1, sb
    stmltia r1!, {r0}
    blt _L2015b48
    ldmia sp!, {r4, r5, r6, r7, r8, sb}
    bx lr
}

// ---- GX ----------------------------------------------------------------------------------
// rom: 0x020128c0 R1h_GX_020128c0
u32 R1h_GX_020128c0(u32 a, u32 b) { return b == 1 ? 4u : 0x102u; }

// ---- OS intrusive list --------------------------------------------------------------------
extern u8 R1h_OsListHead[];

// ---- critical-section pairs ---------------------------------------------------------------
EXTERN_C_DECL u32 R1h_EnterCs(void);        // 0x02019704 OS_DisableInterrupts
EXTERN_C_DECL u32 R1h_ExitCs(u32 enabled);  // 0x02019718 OS_RestoreInterrupts
EXTERN_C_DECL void F_0201d6b8(void*, u32, void*);
EXTERN_C_DECL u32 F_02015854(u32);
#if defined(REGION_USA)
EXTERN_C_DECL void F_0218945c(u32);
#else
EXTERN_C_DECL void F_0218947c(u32);
#endif
EXTERN_C_DECL u32 F_0201a948();

// ---- GX ext block ------------------------------------------------------------------------
extern u32 R1h_GxExt[];

// rom: 0x02012fd8 R1h_GX_Alloc
u32 R1h_GX_Alloc(u32 v) {
    u32 cur = R1h_GxExt[1];
    if (cur != 0xffffffffu) {
        if (cur > 3u) {
#if defined(REGION_USA)
            F_0218945c(cur - 4u);
#else
            F_0218947c(cur - 4u);
#endif
        } else {
            F_02015854(cur);
        }
    }
    u32 irq = R1h_EnterCs();
    u32* g = R1h_GxExt;
    g[1] = v;
    R1h_ExitCs(irq);
    return cur > 3u ? 0xffffffffu : cur;
}

// ---- PXI ---------------------------------------------------------------------------------
struct R1hPxi { u32 f0, busy, b, a, f10, c, sent, cnt; };
extern R1hPxi R1h_Pxi;


// ---- SND queue ---------------------------------------------------------------------------
struct R1hNode { R1hNode* next; };
struct R1hSndQ { R1hNode* first; void* f4; u32 flag; u32 f0c; R1hNode* tail; u32 pad[3]; void* b; };
extern R1hSndQ R1h_SndQ;

// ---- WM ----------------------------------------------------------------------------------
extern u16 R1h_Patch[];

struct R1hW2 { u32 f0, f4, f8, fc; };
extern R1hW2 R1h_WmB960;
extern u32 R1h_WmB968;
EXTERN_C_DECL void R1h_Cb390();
