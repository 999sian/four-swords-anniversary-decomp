// Slice R7, NNS_FND heap layer, 0x020c21b4-0x020c2c78.  See r7_fndheap.h for the layouts.
#include "r7_fndheap.h"

// Splits a block pointer into the region that surrounds it.  The block a caller holds is the
// 0x10-byte tail, so the header is 0x10 below it; the backward distance is the halfword at +2
// scaled back down by 0x100, and the forward distance is the word at +4 added to the tail.
// rom: 0x020c21b4 GetRegionOfMBlock
void GetRegionOfMBlock(NNSi_FndHeapRegion* region, NNSi_FndHeapMBlock* mblock)
{
    u16 back = ((*(u16*)((u8*)mblock + 2)) >> 8) & 0x7f;
    region->pPrev = (u8*)mblock - back;
    region->pNext = (u8*)(mblock->nextOffset + (u32)FND_TAIL_OF(mblock));
}

// Lays down the header and the mirrored tail for a fresh block, and returns the block pointer
// the caller will hold.  The word at +4 is the distance from this tail to the end of the arena,
// so the region's pNext is simply the arena end.
// rom: 0x020c2238 InitMBlock
NNSi_FndHeapMBlock* InitMBlock(NNSi_FndHeapRegion* arena, u16 size)
{
    NNSi_FndHeapMBlock* mblock = (NNSi_FndHeapMBlock*)arena->pPrev;
    u8* end = arena->pNext;
    u8* tail = FND_TAIL_OF(mblock);
    mblock->size = size;
    mblock->prevOffset = 0;
    mblock->nextOffset = end - tail;
    mblock->memEnd = 0;
    mblock->nextLink = 0;
    return mblock;
}

// Pops the first unit off the free list, unlinking it.  The unit's own first word is its link.
// rom: 0x020c291c NNSi_FndUnitHeapPopFree
void* NNSi_FndUnitHeapPopFree(NNSi_FndHeapMBlock** freeList)
{
    NNSi_FndHeapMBlock* unit = *freeList;
    if (unit) *freeList = *(NNSi_FndHeapMBlock**)unit;
    return unit;
}

// rom: 0x020c2784 NNSi_FndFrmHeapAllocFromHead
u8* NNSi_FndFrmHeapAllocFromHead(NNSi_FndHeapRegion* bump, u32 size, u32 alignment)
{
    u8* head = bump->pPrev;
    u32 mask = alignment - 1;
    u8* aligned = (u8*)((~mask) & (mask + (u32)head));
    u8* end = (u8*)(size + (u32)aligned);
    if (end > bump->pNext) return 0;
    u32 len = (u32)(end - head);
    u8 attr = *(u32*)((u8*)bump - 4);
    if (attr & 1) MI_CpuFill32(0, head, len);
    bump->pPrev = end;
    return aligned;
}

// rom: 0x020c27e0 NNSi_FndFrmHeapAllocFromTail
u8* NNSi_FndFrmHeapAllocFromTail(NNSi_FndHeapRegion* bump, u32 size, u32 alignment)
{
    u8* tail = bump->pNext;
    u32 mask = alignment - 1;
    u8* aligned = (u8*)((~mask) & ((u32)tail - size));
    if (aligned < bump->pPrev) return 0;
    u32 len = (u32)(tail - aligned);
    u8 attr = *(u32*)((u8*)bump - 4);
    if (attr & 1) MI_CpuFill32(0, aligned, len);
    bump->pNext = aligned;
    return aligned;
}

// rom: 0x020c2838 NNSi_FndFrmHeapFreeHead
void NNSi_FndFrmHeapFreeHead(NNS_FND_HEAP* heap)
{
    heap->bump.pPrev = heap->memBase;
    heap->used = 0;
}

// rom: 0x020c284c NNSi_FndFrmHeapFreeTail
void NNSi_FndFrmHeapFreeTail(NNS_FND_HEAP* heap)
{
    NNSi_FndHeapMBlock* block = heap->used;
    while (block) {
        block->memEnd = (u32)heap->memEnd;
        block = (NNSi_FndHeapMBlock*)block->nextLink;
    }
    heap->bump.pNext = heap->memEnd;
}

// A negative third argument picks the tail allocator; the sign is stripped before the call.
// rom: 0x020c28bc NNS_FndAllocFromFrmHeapEx
u8* NNS_FndAllocFromFrmHeapEx(NNS_FND_HEAP* heap, u32 size, s32 alignment)
{
    u32 aligned = (size == 0 ? 1 : size) + 3;
    aligned &= ~3u;
    if (alignment >= 0) return NNSi_FndFrmHeapAllocFromHead(&heap->bump, aligned, alignment);
    return NNSi_FndFrmHeapAllocFromTail(&heap->bump, aligned, -alignment);
}

// rom: 0x020c28f0 NNS_FndFreeToFrmHeap
void NNS_FndFreeToFrmHeap(NNS_FND_HEAP* heap, u32 heapInfo)
{
    if (heapInfo & 1) NNSi_FndFrmHeapFreeHead(heap);
    if (heapInfo & 2) NNSi_FndFrmHeapFreeTail(heap);
}

// rom: 0x020c2934 NNS_FndAllocFromUnitHeap
void* NNS_FndAllocFromUnitHeap(NNS_FND_HEAP* heap)
{
    void* unit = NNSi_FndUnitHeapPopFree((NNSi_FndHeapMBlock**)&heap->bump.pPrev);
    if (unit) {
        u32 len = (u32)heap->bump.pNext;
        u8 attr = heap->attr;
        if (attr & 1) MI_CpuFill32(0, unit, len);
    }
    return unit;
}

// rom: 0x020c26fc NNS_FndFreeToExpHeap
void NNS_FndFreeToExpHeap(NNS_FND_HEAP* heap, u8* block)
{
    NNSi_FndHeapRegion region;
    NNSi_FndHeapMBlock* mblock = FND_MBLOCK_OF(block);
    GetRegionOfMBlock(&region, mblock);
    RemoveMBlock(&heap->used, mblock);
    RecycleRegion(&heap->bump, &region);
}
