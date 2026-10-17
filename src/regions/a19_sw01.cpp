// ARM switch-dispatch cluster (part 1) - the `add<cond> pc, pc, rN, lsl #2` form.
//
// A plain C `switch` reproduces this natively: mwcc emits `cmp` / `addls pc, pc, rN, lsl #2`,
// then the out-of-range default arm at site+4, then one `b` per case from site+8 onward.  There is
// no jump-table array to materialise - see docs/CODegen.md §8.
//
// 0x02056e70 is the smallest dispatch site in the ARM9 and is kept here as the reference case:
// 15 arms, 4 distinct case bodies, plus the synthesised default arm.
//
// Two spellings matter and both were measured here:
//   * the case labels must be DENSE over 0..14, otherwise mwcc emits a compare chain
//     (`cmp`/`beq` x3) instead of the table - so the sparse-looking "everything else returns 1"
//     is written as an explicit fall-through label group, not left to `default:`.
//   * the bodies are emitted in SOURCE case order, so the source lists them 0, 14, 10 and then the
//     shared 1 group last; the synthesised default arm is the `b` at site+4 and lands on the
//     trailing `return 1` that follows all four case bodies.

// rom: 0x02056e70 func_02056e70
int func_02056e70(int x)
{
    switch (x) {
    case 0:
        return 0;
    case 14:
        return 3;
    case 10:
        return 4;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9:
    case 11: case 12: case 13:
        return 1;
    }
    return 1;
}
