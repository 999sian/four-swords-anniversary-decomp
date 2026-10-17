// Export ARM7i function spans from one Ghidra autoload analysis.
import java.io.PrintWriter;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

public class ExportArm7i extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 1) {
            throw new IllegalArgumentException("usage: ExportArm7i.java output.tsv");
        }
        Register tmode = currentProgram.getProgramContext().getRegister("TMode");
        try (PrintWriter out = new PrintWriter(args[0])) {
            out.println("address\tsize\tmode\tname");
            FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
            while (functions.hasNext()) {
                Function function = functions.next();
                Address entry = function.getEntryPoint();
                Address end = function.getBody().getMaxAddress();
                long size = end.subtract(entry) + 1;
                boolean thumb = currentProgram.getProgramContext().getValue(tmode, entry, false) != null
                        && currentProgram.getProgramContext().getValue(tmode, entry, false).intValue() == 1;
                out.printf("0x%08x\t%d\t%s\t%s%n", entry.getOffset(), size,
                        thumb ? "thumb" : "arm", function.getName());
            }
        }
        println("exported " + currentProgram.getFunctionManager().getFunctionCount() + " functions");
    }
}
