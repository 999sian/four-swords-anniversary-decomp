// Batch-decompile address ranges to C, so the decompilation work reads C instead of raw asm.
//
//   analyzeHeadless <projectDir> <projectName> -process <program> -readOnly \
//       -scriptPath tools/ghidra -postScript DecompileRanges.java <ranges.txt> <outdir>
//
// <ranges.txt> holds one "0xLO-0xHI" per line (# comments allowed). One output file per range,
// named 0xLO_0xHI.c, with every function's decompiled C.
//
// Decompiler output is a *starting point only*: it is unverified, gets types and locals wrong, and
// frequently cannot express mwcc's codegen. Nothing here is a match claim - the acceptance gate
// remains tools/verify_matches.py.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.List;

public class DecompileRanges extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] argv = getScriptArgs();
        if (argv.length < 2) {
            println("usage: DecompileRanges <ranges.txt> <outdir>");
            return;
        }
        Path rangesFile = Paths.get(argv[0]);
        Path outDir = Paths.get(argv[1]);
        Files.createDirectories(outDir);
        List<String> lines = Files.readAllLines(rangesFile, StandardCharsets.UTF_8);

        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        if (!di.openProgram(currentProgram)) {
            println("decompiler failed to open the program");
            return;
        }
        AddressSpace space = currentProgram.getAddressFactory().getDefaultAddressSpace();
        int okRanges = 0, okFns = 0, failFns = 0;
        try {
            for (String raw : lines) {
                String line = raw.trim();
                if (line.isEmpty() || line.startsWith("#")) {
                    continue;
                }
                String[] parts = line.split("-");
                if (parts.length != 2) {
                    continue;
                }
                long lo = Long.parseLong(parts[0].trim().replaceAll("^0[xX]", ""), 16);
                long hi = Long.parseLong(parts[1].trim().replaceAll("^0[xX]", ""), 16);
                if (hi <= lo) {
                    continue;
                }
                AddressSet set = new AddressSet(space.getAddress(lo), space.getAddress(hi - 1));
                StringBuilder sb = new StringBuilder();
                sb.append("/* ").append(String.format("0x%08x-0x%08x", lo, hi))
                  .append("  Ghidra decompilation, UNVERIFIED: a starting point, not a match claim */\n\n");
                int n = 0;
                FunctionIterator it = currentProgram.getFunctionManager().getFunctions(set, true);
                while (it.hasNext()) {
                    Function f = it.next();
                    long fa = f.getEntryPoint().getOffset();
                    if (fa < lo || fa >= hi) {
                        continue;
                    }
                    sb.append("/* ==== ").append(f.getName()).append(" @ ")
                      .append(String.format("0x%08x", fa))
                      .append("  size 0x")
                      .append(Long.toHexString(Math.max(f.getBody().getNumAddresses(), 0)))
                      .append(" ==== */\n");
                    try {
                        DecompileResults res = di.decompileFunction(f, 180, monitor);
                        String c = (res != null && res.getDecompiledFunction() != null)
                            ? res.getDecompiledFunction().getC() : null;
                        if (c != null && !c.isEmpty()) {
                            sb.append(c).append('\n');
                            okFns++;
                        } else {
                            sb.append("/* decompile produced nothing */\n");
                            failFns++;
                        }
                    } catch (Exception e) {
                        sb.append("/* decompile threw: ").append(e).append(" */\n");
                        failFns++;
                    }
                    sb.append('\n');
                    n++;
                    monitor.checkCancelled();
                }
                Path out = outDir.resolve(String.format("0x%08x_0x%08x.c", lo, hi));
                Files.write(out, sb.toString().getBytes(StandardCharsets.UTF_8));
                okRanges++;
                if (okRanges % 25 == 0) {
                    println("progress: " + okRanges + " ranges, " + okFns + " functions");
                }
            }
        } finally {
            di.dispose();
        }
        println("DONE ranges=" + okRanges + " decompiled=" + okFns + " failed=" + failFns);
    }
}
