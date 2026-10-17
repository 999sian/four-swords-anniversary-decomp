// Slice r1, unit D.  Private header - types and externs for r1d.cpp only.
// Never edit r1.h (shared, read-only for this unit).
#ifndef R1D_H
#define R1D_H

#include "r1.h"

// CP15 access.  These are macros, not functions: mwccarm's inline assembler has
// no register constraints, so the operand is named as a C variable and the
// register allocator picks the register.  A helper would become a `bl`.
#define R1D_MRC_c1c0_0(v)  __asm { mrc p15, 0, v, c1, c0, 0 }
#define R1D_MCR_c1c0_0(v)  __asm { mcr p15, 0, v, c1, c0, 0 }
#define R1D_MRC_c6c0_0(v)  __asm { mrc p15, 0, v, c6, c0, 0 }
#define R1D_MCR_c7c0_4(v)  __asm { mcr p15, 0, v, c7, c0, 4 }
#define R1D_MCR_c7c10_4(v) __asm { mcr p15, 0, v, c7, c10, 4 }
#define R1D_MCR_c7c14_2(v) __asm { mcr p15, 0, v, c7, c14, 2 }

// Doubly-linked list node.  Only +0x00 and +0x04 are touched in this unit.
struct R1dNode {
    R1dNode* prev;   // +0x00
    R1dNode* next;   // +0x04
};

// The tree node 0x02018404 inserts into is a much larger record: its parent
// back-pointers are at +0x88 (first child) and +0x8c (last child), while the
// child link is at +0x10 and the sibling link at +0x14.  The trailing pad is
// load-bearing: it is what puts f88 at 0x88 rather than 0x2c.
struct R1dTree {
    void* f00;
    void* f04;
    void* f08;
    u32   f0c;
    void* f10;      // +0x10  sibling link
    void* f14;      // +0x14  child link
    u8    pad[0x70];
    void* f88;      // +0x88  first child
    void* f8c;      // +0x8c  last child
};

// Layout proof, positive side.  `enum { chk = 1/(OFF(f)==n) }` is INERT on this
// compiler (it compiles for a wrong expectation alike), so the assertion is a
// real negative-array typedef: it compiles only when the offset is exactly n.
// The NEGATIVE side (a wrong expectation must be a compile error) is run as a
// throwaway probe and reported, not kept here - a permanent wrong-expectation
// typedef can never compile at all.
#define R1D_OFF(T, f) ((int)(long)&((T*)0)->f)
typedef char r1d_chk_prev_at_0[R1D_OFF(R1dNode, prev) == 0x00 ? 1 : -1];
typedef char r1d_chk_next_at_4[R1D_OFF(R1dNode, next) == 0x04 ? 1 : -1];
typedef char r1d_chk_tree_sibling[R1D_OFF(R1dTree, f10) == 0x10 ? 1 : -1];
typedef char r1d_chk_tree_child[R1D_OFF(R1dTree, f14) == 0x14 ? 1 : -1];
typedef char r1d_chk_tree_first[R1D_OFF(R1dTree, f88) == 0x88 ? 1 : -1];
typedef char r1d_chk_tree_last[R1D_OFF(R1dTree, f8c) == 0x8c ? 1 : -1];

// Hardware globals reached by absolute address.  Each has its OWN literal-pool
// slot in the ROM (`ldr rN,=A`), so they are macros, not one base plus an
// offset - and not `extern ... *const` either, which mwcc treats as a VARIABLE
// holding a pointer and costs a redundant `ldr` (the double-indirection trap).
#define R1D_SYSCTRL ((volatile u32*)0x04000000u)   // system control
#define R1D_IRQMASK ((volatile u32*)0x04001000u)   // interrupt mask word
#define R1D_FLAG16  ((volatile u16*)0x020dfb7cu)   // halfword flag block
#define R1D_BRIGHT  ((volatile u16*)0x02129824u)   // brightness halfword

// Word-sized global with its own pool slot.
extern u32 R1d_g_0212991c;   // 0x0212991c  interrupt counter
// Word-sized hardware/global slot the ROM reaches through its own pool slot.
#define R1D_QUE     ((volatile u32*)0x020b9120u)   // request queue word
EXTERN_C_DECL s32 F_02018fac(void);                            // 0x02018fac
EXTERN_C_DECL void F_0201d70c(void);                           // 0x0201d70c
EXTERN_C_DECL void F_0201d650(void);                           // 0x0201d650
EXTERN_C_DECL s32 F_02017a5c(void* p);                          // 0x02017a5c

// 0x02019d08 fills a 0x20-byte snapshot record; R1Obj stops at 0x18, so the
// last word needs a record of its own rather than a field on R1Obj.
struct R1dSnap {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0c;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
};

// Callees outside this translation unit.
EXTERN_C_DECL s32 F_0200f69c(void* self, u32 kind, u32 arg);  // 0x0200f69c
EXTERN_C_DECL s32 F_0200f7d4(u32 kind, s32 arg, void* dst);   // 0x0200f7d4
EXTERN_C_DECL s32 F_0200f010(u32 a, u32 b);                    // 0x0200f010
EXTERN_C_DECL s32 F_020102d4(void* p);                        // 0x020102d4
EXTERN_C_DECL s32 F_0200f9fc(void* a, void* b, void* c);       // 0x0200f9fc
EXTERN_C_DECL void F_020119c4(R1Obj* self, u32 a, u32 b);      // 0x020119c4
EXTERN_C_DECL void F_0201d7b4(void);                           // 0x0201d7b4

EXTERN_C_DECL s32 F_0201af7c(s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x0201af7c
EXTERN_C_DECL s32 F_0201cc4c(s32 a, s32 b, s32 c);             // 0x0201cc4c
EXTERN_C_DECL void F_0201c7c4(void);                           // 0x0201c7c4
EXTERN_C_DECL s32 F_02010534(void* a, void* b);                // 0x02010534
EXTERN_C_DECL s32 F_0201d96c(void* a);                         // 0x0201d96c
EXTERN_C_DECL s32 F_02010290(void* a);                         // 0x02010290
EXTERN_C_DECL s32 F_0201025c(void* a);                         // 0x0201025c
EXTERN_C_DECL s32 F_020103e0(void* a, void* b);                // 0x020103e0
EXTERN_C_DECL s32 F_02010454(void* a);                         // 0x02010454
EXTERN_C_DECL s32 F_02010208(void* a, s32 b);                  // 0x02010208
EXTERN_C_DECL s32 F_02019dd4(void);                            // 0x02019dd4
EXTERN_C_DECL void F_02019704(void);                           // OS_DisableInterrupts
EXTERN_C_DECL void F_02019718(void);                           // OS_RestoreInterrupts

// 0x04000004: a halfword hardware register distinct from the 0x04000000 word.
#define R1D_FLAG3 ((volatile u16*)0x04000004u)
// Interrupt-nesting counter block; the word at +0x04 is the counter.
#define R1D_IRQCOUNT ((volatile u32*)0x0212991cu)
#endif
