// Create ARM functions at 4-aligned code pointers found anywhere in the ARM7 autoload block
// (callback tables, literal pools) that auto-analysis left uncovered, then re-run analysis.
// Only targets that are not already inside a function and start with an "always" condition ARM
// instruction (top nibble 0xE) are seeded.
//   analyzeHeadless ghidra k4s_arm7 -process arm7.bin -postScript SeedArm7Ptrs.java
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;

public class SeedArm7Ptrs extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        long lo = 0x37c0000L, hi = 0x37c0000L + 0x2529cL;
        int seeded = 0;
        for (long a = lo; a < hi; a += 4) {
            long v = mem.getInt(toAddr(a)) & 0xffffffffL;
            if (v < lo || v >= hi || (v & 3) != 0) continue;
            Address t = toAddr(v);
            if (getFunctionContaining(t) != null) continue;
            if (getInstructionAt(t) != null) continue;
            if ((mem.getInt(t) >>> 28) != 0xe) continue;
            if (disassemble(t) && createFunction(t, null) != null) seeded++;
        }
        println("seeded " + seeded + " pointer targets");
        analyzeAll(currentProgram);
    }
}
