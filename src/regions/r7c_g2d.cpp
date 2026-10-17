// Slice R7C - NitroSystem G2D, first half: 0x020c2b90..0x020c4574.
//
// The band opens with two 20-byte allocator thunks and a bare `bx lr`, which together pin
// the four-word NNSiFndAllocator layout, then runs the binary-block unpackers (ANIM/NANR,
// NCER, CHAR/RAHC, PLTT), the AnimController fixed-point tick, the OAM manager, and the
// cell-animation driver.  docs/SDK_FUNCTIONS.md supplies the inferred SDK names used below.
#include "r7c_g2d.h"

// ---------------------------------------------------------------- 0x020c2b90 / 0x020c2bb4
// Both thunks are the same four instructions with a different literal pool: load the
// concrete allocator, then `mov r2,r0; ldmib r2,{r0,r2}` to pick up heap and data out of
// the caller's NNSiFndAllocator, and tail-call through ip.  Size and the pool are the only
// difference between them, which is why they are two functions rather than one.
R7C_EXTERN void* R7C_AllocViaExpHeap(R7CAllocator* a, u32 size)
{
    return NNS_FndAllocFromExpHeapEx(a->heap, size, a->data);
}

R7C_EXTERN void* R7C_AllocViaFrmHeap(R7CAllocator* a, u32 size)
{
    return NNS_FndAllocFromFrmHeapEx(a->heap, size, a->data);
}

// ---------------------------------------------------------------- 0x020c2bc8
// A four-byte empty body - the default hook the G2D cell-animation driver installs.
R7C_EXTERN void R7C_NoopHook(void)
{
}

// ---------------------------------------------------------------- 0x020c2c5c
R7C_EXTERN void NNS_FndInitAllocatorForExpHeap(R7CAllocator* a, void* heap, u32 data)
{
    a->alloc = NNS_FndAllocFromExpHeapEx;
    a->heap  = heap;
    a->data  = data;
    a->rsvd  = 0;
}

// The pointer argument has to be r0: the ROM's `add r0,r0,r2` reuses the argument register as
// the list cursor, which only happens when the file pointer is the first argument and dies
// after the header read.  The count is copied to a local so the loop reloads nothing but the
// 8-byte next-offset, exactly as the ROM does.
R7C_EXTERN void* NNS_G2dFindBinaryBlock(R7CBinFile* pFile, u32 binaryType)
{
    u16 i = 0;
    R7CBinList* pCur = (R7CBinList*)((u8*)pFile + pFile->blockListOffset);

    for (; i < pFile->numBlocks; ++i) {
        if (pCur->binType == binaryType) {
            return pCur;
        }
        pCur = (R7CBinList*)((u8*)pCur + pCur->nextOffset);
    }
    return 0;
}

// The table is relocated in place: `offset` becomes an absolute pointer first, so the loop has no
// second relocation add and the ROM simply reloads pTable->offset (`ldr r3,[r0,#4]`) at the top of
// every iteration - the store through it keeps mwcc from caching the field.  The two adds differ in
// operand order: `add r2,r2,r0` (offset + table) for the header, `add r2,r0,r2` (table + entry) in
// the loop, where only a (u8*)pTable base keeps the table first - an integer sum emits the entry
// first.  The u16 counter is the lsl/lsr #0x10 pair; a 32-bit counter is 8 bytes short.
R7C_EXTERN void NNSi_G2dUnpackOffsetTable(R7COffsetTable* pTable)
{
    u16 i;

    pTable->offset = (u32*)((u8*)pTable->offset + (u32)pTable);
    for (i = 0; i < pTable->count; ++i) {
        pTable->offset[i] = (u32)((u8*)pTable + pTable->offset[i]);
    }
}

// ---------------------------------------------------------------- 0x020c2e18
// The two shapes differ only in the stride the array is walked with.  The cell-array pointer
// at +0x04 is already absolute by the time this runs (the caller relocates it first), which is
// why the ROM can clobber r0 with the load and then fold the stride into the same register.
R7C_EXTERN void* NNSi_G2dGetCellBankCellArray(R7CCellBankData* pBank)
{
    if (pBank->flag & 1) {
        return (u8*)pBank->cellArray + pBank->numCells * 16;
    }
    return (u8*)pBank->cellArray + pBank->numCells * 8;
}

// ---------------------------------------------------------------- 0x020c3b68
typedef struct R7CPlttRefs2 {
    u32 pad[2];
    u32 refs[3];   // +0x08
} R7CPlttRefs2;

R7C_EXTERN void NNSi_G2dInitPlttRefs2(R7CPlttRefs2* p)
{
    s32 i;
    for (i = 0; i < 3; ++i) {
        p->refs[i] = 0xffffffff;
    }
}

// ---------------------------------------------------------------- 0x020c3ee0
R7C_EXTERN void NNSi_G2dRndSetScaleFlag(R7CRnd* rnd, u32 x, u32 y)
{
    if (rnd->type == 1) {
        rnd->scaleX = x;
        rnd->scaleY = y;
        rnd->flags = rnd->flags | 2;
    }
}

// ---------------------------------------------------------------- 0x020c4010
R7C_EXTERN void NNS_G2dInitCellAnimation(R7CCellAnim* self, void* pSeq, void* pCellBank)
{
    self->cellBank = pCellBank;
    self->unk38 = 0xffffffff;
    NNSi_G2dRndSetType(&self->rnd, 1);
    NNS_G2dInitAnimCtrl(&self->ctrl);
    NNS_G2dSetCellAnimationSequence(self, pSeq);
}

