#ifndef SCRATCH_ARENA_H
#define SCRATCH_ARENA_H

// Names for the scratch memory allocator (g_0202a39c.cpp). Its arena (struct Arena) starts with the list of the
// blocks in use, which grows upwards; the blocks themselves are handed out from the end of the arena down.
// An entry holds the offsets of a block's start and end from the start of the arena.

enum {
    SCRATCH_ARENA_SIZE = 0x2800,
    SCRATCH_ENTRY_SIZE = 4,
    SCRATCH_LIST_SIZE = 2 + SCRATCH_ENTRY_SIZE     // count and one more entry, on top of those in use
};

#define gScratchArenaEnd    data_0213cfa0
#define gScratchArena       (gScratchArenaEnd - SCRATCH_ARENA_SIZE)

#define Mem_AllocScratch    func_0202a39c   // (size): zeroed memory, or null if there's no room
#define Mem_FreeScratch     func_0202a568   // (block)
#define Mem_ClearScratch    func_0202a5f4   // frees all blocks
#define Mem_Zero            func_02029a50   // (dst, size)

#endif
