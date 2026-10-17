// Dump one TSV row per function of the ARM7 program:
//   addr size mode(A/T) callers callees swi literals
// `literals` = 32-bit values loaded via pc-relative ldr plus big immediates (>=0x04000000), which is
// where hardware register addresses (0x040001c0 SPI, 0x04000500 sound, ...) and LTD pointers show up.
//   analyzeHeadless ghidra k4s_arm7 -process arm7.bin -postScript ExportArm7.java /tmp/a7/ghidra_funcs.tsv
import java.io.PrintWriter;
import java.util.LinkedHashSet;
import java.util.Set;
import java.util.TreeSet;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.Reference;

public class ExportArm7 extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args.length > 0 ? args[0] : "/tmp/a7/ghidra_funcs.tsv";
        Register tmode = currentProgram.getProgramContext().getRegister("TMode");
        try (PrintWriter w = new PrintWriter(out)) {
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext()) {
                Function f = it.next();
                Address e = f.getEntryPoint();
                boolean thumb = currentProgram.getProgramContext().getValue(tmode, e, false) != null
                    && currentProgram.getProgramContext().getValue(tmode, e, false).intValue() == 1;
                Set<String> callees = new TreeSet<>();
                Set<String> swis = new TreeSet<>();
                Set<String> lits = new LinkedHashSet<>();
                InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (ii.hasNext()) {
                    Instruction in = ii.next();
                    String mn = in.getMnemonicString();
                    if (mn.startsWith("swi") || mn.startsWith("svc")) {
                        Scalar s = in.getScalar(0);
                        if (s != null) swis.add(Long.toHexString(s.getUnsignedValue()));
                    }
                    for (Reference r : in.getReferencesFrom()) {
                        if (r.getReferenceType().isCall()) {
                            callees.add(r.getToAddress().toString());
                        } else if (mn.startsWith("ldr") && r.getReferenceType().isData()
                            && Math.abs(r.getToAddress().getOffset() - in.getAddress().getOffset()) < 0x1000) {
                            Address t = r.getToAddress();
                            if (currentProgram.getMemory().contains(t)) {
                                try {
                                    lits.add(String.format("%08x", currentProgram.getMemory()
                                        .getInt(t) & 0xffffffffL));
                                } catch (Exception ex) { }
                            }
                        }
                    }
                    for (int i = 0; i < in.getNumOperands(); i++) {
                        Scalar s = in.getScalar(i);
                        if (s != null && s.getUnsignedValue() >= 0x04000000L && !mn.startsWith("ldr")) {
                            lits.add(String.format("%08x", s.getUnsignedValue()));
                        }
                    }
                }
                w.printf("%s\t%d\t%s\t%d\t%s\t%s\t%s%n", e, f.getBody().getNumAddresses(),
                    thumb ? "T" : "A", f.getCallingFunctions(monitor).size(),
                    String.join(",", callees), String.join(",", swis), String.join(",", lits));
            }
        }
        println("exported " + currentProgram.getFunctionManager().getFunctionCount() + " functions");
    }
}
