// Band E of slice 0x02030000-0x02040000 (R4).
//
// This range was re-scoped with the corrected tools/unclaimed.py: of 56 functions in
// 0x02037000-0x0203b000, two were FRESH and both are owned elsewhere (0x020376c4 and
// 0x0203ac5c, r4_fresh.tsv), and the remaining 54 all carry a peer's NEAR row. There was
// therefore no band-E claimable ground, and the body I first wrote here duplicated rows in
// a13_p6.tsv / a13_p7.tsv -- the shape docs/PROMOTION_POLICY.md forbids, because a duplicate
// row is silently stripped and the gate then passes over whatever survives.
//
// One function is retained, and only because docs/decomp/orphaned.tsv:47 carries a MATCH
// claim for it sourced from THIS file. The orphan scanner harvested it from the `// rom:`
// directive below, so deleting the file broke that row (gate went to 62/63). Restoring the
// body is the fix that leaves the existing claim true rather than editing someone else's tsv.
//
// 0x02037094 is a bare `bx lr` -- 4 bytes, no prologue, no pool, no relocations.
void func_02037094(void)
{
}
