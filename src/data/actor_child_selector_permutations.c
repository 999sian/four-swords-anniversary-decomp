/* Rand32 & 15 selects a row. Columns map to the parent's child pointers
 * at +0x64, +0x74, +0x78 and +0x7c, in allocation order. Each unsigned
 * selector is stored as selector | 0x80 in that child's byte at +0x0b.
 * Actor_Update uses bit 0x80 to dispatch Actor_HitReact, which extracts
 * the low nibble and compares it with the related actor's byte at +0x0a.
 * These are the original sixteen permutations, not all 24 permutations.
 * Row 3 packs to 0x02010300 by coincidence. The original model annotates
 * that word as a load reference to func_02010300 (same address in all
 * regions); the actual consumers above read four numeric selector bytes.
 */
struct ActorChildSelectorPermutation {
    unsigned char first_child;
    unsigned char second_child;
    unsigned char third_child;
    unsigned char fourth_child;
};
struct ActorChildSelectorPermutation data_020d0d40[16] = {
    {0,1,3,2}, {0,2,1,3}, {0,2,3,1}, {0,3,1,2},
    {1,0,3,2}, {1,2,0,3}, {1,3,0,2}, {1,3,2,0},
    {2,0,3,1}, {2,1,0,3}, {2,1,3,0}, {2,3,0,1},
    {3,0,2,1}, {3,1,0,2}, {3,1,2,0}, {3,2,0,1}
};
