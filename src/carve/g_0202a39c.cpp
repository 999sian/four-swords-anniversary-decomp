
#include "../region.h"
#include "arena_0202a39c.h"
#include "scratch_arena.h"
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

extern "C" void func_02029a50(...);
#pragma cplusplus off

// rom: 0x202a39c func_0202a39c
#pragma opt_dead_assignments off
#pragma opt_loop_invariants off
// Mem_AllocScratch: takes `length` bytes, rounded up to a multiple of 4, from the scratch arena and clears them.
// Tries the very end of the arena first, then the space right below each block in use. Returns null if the
// block fits in none of these places.
void* func_0202a39c(unsigned short length)
{
    struct Arena* arena;
    unsigned int blockEnd, block, usedStart, usedEnd, base;
    unsigned short below;
    int available;
    unsigned short* list;
    unsigned short count;
    unsigned int offset;    // first the lowest address a block can have, then the new block's offset
    unsigned short i, k;
    arena = (struct Arena*)gScratchArena;
    count = arena->count;
    length = (length + 3) & 0xfffc;
    blockEnd = (unsigned int)gScratchArenaEnd;
    block = blockEnd - length;
    available = 1;
    for (i = 0; i < count; i++) {
        usedStart = (unsigned int)arena + arena->entries[i].start;
        usedEnd = (unsigned int)arena + arena->entries[i].end;
        if (usedStart <= block && block <= usedEnd) { available = 0; break; }
        if (usedStart <= blockEnd && blockEnd <= usedEnd) { available = 0; break; }
        if (usedStart <= block && blockEnd <= usedEnd) { available = 0; break; }
        if (block <= usedStart && usedEnd <= blockEnd) { available = 0; break; }
    }
    if (!available) {
        below = 0;
        offset = (unsigned int)arena + SCRATCH_LIST_SIZE + count * SCRATCH_ENTRY_SIZE;
        do {
            base = (unsigned int)gScratchArena;
            blockEnd = base + arena->entries[below].start;
            k = 0;
            block = blockEnd - length;
            available = 0;
            if (block >= offset) {
                available = 1;
                for (k = 0; k < count; k++) {
                    usedStart = base + arena->entries[k].start;
                    usedEnd = base + arena->entries[k].end;
                    if (usedStart <= block && block < usedEnd) { available = 0; break; }
                    if (usedStart < blockEnd && blockEnd <= usedEnd) { available = 0; break; }
                    if (usedStart <= block && blockEnd <= usedEnd) { available = 0; break; }
                    if (block <= usedStart && usedEnd <= blockEnd) { available = 0; break; }
                }
                if (available)
                    break;
            }
            below++;
        } while (below < count);
    }
    if (!available)
        return 0;
    offset = block - (unsigned int)gScratchArena;
    list = (unsigned short*)gScratchArena;
    list[count * 2 + 1] = offset;           // entries[count].start
    list[count * 2 + 2] = offset + length;  // entries[count].end
    list[0] = count + 1;
    Mem_Zero((void*)block, length);
    return (void*)block;
}
#pragma opt_loop_invariants reset
#pragma opt_dead_assignments reset
// rom: 0x202a568 func_0202a568
void func_0202a568(void* p)
{
    unsigned short* tbl = (unsigned short*)REGW_DATA(0x0213a7a0);
    unsigned short count = tbl[0];
    unsigned short* e = &tbl[1];
    unsigned short key = (unsigned short)((unsigned int)p - (unsigned int)tbl);
    unsigned short i;
    for (i = 0; i < count; i++) {
        if (e[0] == key) {
            unsigned short* last = &(tbl - 1)[count * 2];
            e[0] = last[0];
            last[0] = 0;
            e[1] = last[1];
            last[1] = 0;
            tbl[0] = count - 1;
            return;
        }
        e += 2;
    }
}

// rom: 0x202a5f4 func_0202a5f4
void func_0202a5f4(void)
{
    func_02029a50((void*)REGW_DATA(0x0213a7a0), 0x2800);
}
