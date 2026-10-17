// Slice R7: NNS_FND heap layer, 0x020c2120-0x020c2c78.  Companion to r7_fnd.h (the list).
//
// Three heap flavours share one header prefix and then diverge, so the prefix is declared once
// and each flavour gets its own tail:
//
//   NNS_FND_EXPHEAP  general purpose, splits blocks; free/used are doubly-linked block lists
//   NNS_FND_FRMHEAP  "from" heap, two bump pointers that only ever move inward
//   NNS_FND_UNITHEAP fixed-size units handed out from a free list
//
// The two bump pointers of the FRM heap sit at +0x24 (head, grows up) and +0x28 (tail, grows
// down) and are passed to the bump helpers as a pointer to the pair, which is why the callers
// hand them `heap + 0x24`.  The bump helpers read the fill attribute through the *preceding*
// word at `-4`, i.e. heap+0x20, so the pair must stay adjacent to it.
//
// Block header, 0x10 bytes, immediately followed by a 4-byte tail; the pointer a caller holds
// is the tail, so the header is `userPtr - 0x10`:
//   +0x00 u16  size
//   +0x02 u16  distance back to the previous block head, in units of 0x100
//   +0x04 u32  distance forward to the next block head
//   +0x08 u32  cleared back to the heap end when a FRM heap is reset
//   +0x0c u32  next block on the heap's used list
//   +0x10 u16  distance back to this block's own head, in units of 0x100
//   +0x12 u16  size, mirrored in the tail
#pragma once

#include "r7_fnd.h"

struct NNSi_FndHeapRegion {
    u8* pPrev;   // +0x00
    u8* pNext;   // +0x04
};

struct NNSi_FndHeapMBlock {
    u16 size;        // +0x00
    u16 prevOffset;  // +0x02
    u32 nextOffset;  // +0x04
    u32 memEnd;      // +0x08
    u32 nextLink;    // +0x0c
    u16 tailPrev;    // +0x10
    u16 tailSize;    // +0x12
};

#define FND_MBLOCK_OF(p) ((NNSi_FndHeapMBlock*)((u8*)(p) - 0x10))
#define FND_TAIL_OF(p)   ((u8*)(p) + 0x10)

// Common header, offsets confirmed by 0x020c2838 / 0x020c2784 / 0x020c284c / 0x020c26fc.
struct NNS_FND_HEAP {
    NNS_FND_LIST_OBJ link;    // +0x00
    u8 pad08[0x10];           // +0x08
    u8* memBase;              // +0x18
    u8* memEnd;               // +0x1c
    u32 attr;                 // +0x20  bit 0 = zero-fill on allocate
    NNSi_FndHeapRegion bump;  // +0x24  pPrev = head, pNext = tail
    NNSi_FndHeapMBlock* used; // +0x2c  head of the used-block list
    u8 pad30[0x04];           // +0x30
    u16 f34;                  // +0x34
    u16 f36;                  // +0x36
};

struct NNS_FND_FRMHEAP {
    NNS_FND_HEAP heap;        // +0x00
};

// The unit heap reuses +0x24 for the free-list head and +0x28 for the unit size, so it cannot
// share the FRM heap's bump-pair spelling.
struct NNS_FND_UNITHEAP {
    NNS_FND_HEAP heap;        // +0x00
    // heap.bump.pPrev is the free-unit list head; heap.bump.pNext is the unit size.
};

struct NNS_FND_ALLOCATOR {
    u32 f00;   // +0x00
    u32 f04;   // +0x04
    u32 f08;   // +0x08
    u32 f0c;   // +0x0c
};

// Neighbours outside this slice, taken from the SDK's own prototypes.
extern void* RemoveMBlock(NNSi_FndHeapMBlock** listHead, NNSi_FndHeapMBlock* mblock);
extern s32 RecycleRegion(NNSi_FndHeapRegion* region, NNSi_FndHeapRegion* target);
extern void* NNS_FndAllocFromExpHeapEx(NNS_FND_HEAP* heap, u32 size, u32 unused);
#if 0
void* NNS_FndAllocFromFrmHeapEx(NNS_FND_HEAP* heap, u32 size, s32 alignment);
#endif
#define NNS_FndAllocFromFrmHeapEx_impl NNS_FndAllocFromFrmHeapEx

// MI_CpuFill32(dst, src, len) as the SDK calls it here: (0, block, size) is a clear.
extern void MI_CpuFill32(u32 dst, void* src, u32 len);
