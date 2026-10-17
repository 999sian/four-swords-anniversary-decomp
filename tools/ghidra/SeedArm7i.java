// Seed ARM7i functions reached only from ARM7 calls/pointers or ARM7i pointer tables, then re-analyze.
// Input lines: `0xADDRESS arm|thumb` (see tools/arm7i_inventory.py).
import java.io.File;
import java.math.BigInteger;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;

public class SeedArm7i extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 1) {
            throw new IllegalArgumentException("usage: SeedArm7i.java seeds.txt");
        }
        List<long[]> seeds = new ArrayList<>();
        for (String line : Files.readAllLines(new File(args[0]).toPath())) {
            String[] fields = line.trim().split("\\s+");
            if (fields.length != 2) {
                continue;
            }
            seeds.add(new long[] { Long.decode(fields[0]), fields[1].equals("thumb") ? 1 : 0 });
        }
        seeds.sort((a, b) -> Long.compare(a[0], b[0]));
        Register tmode = currentProgram.getProgramContext().getRegister("TMode");
        int seeded = 0;
        for (int i = 0; i < seeds.size(); i++) {
            Address start = toAddr(seeds.get(i)[0]);
            // Words inside a function (e.g. halfword switch tables) can alias code addresses.
            if (!currentProgram.getMemory().contains(start) || getFunctionContaining(start) != null) {
                continue;
            }
            if (seeds.get(i)[1] == 1) {
                long next = i + 1 < seeds.size() ? Math.min(seeds.get(i + 1)[0], seeds.get(i)[0] + 0x40) : seeds.get(i)[0] + 0x40;
                Address end = toAddr(next - 1);
                currentProgram.getListing().clearCodeUnits(start, end, false);
                currentProgram.getProgramContext().setValue(tmode, start, end, BigInteger.ONE);
            }
            if (getInstructionAt(start) == null) {
                disassemble(start);
            }
            if (createFunction(start, null) != null) {
                seeded++;
            }
        }
        println("seeded " + seeded + " ARM7i functions");
        analyzeAll(currentProgram);
    }
}
