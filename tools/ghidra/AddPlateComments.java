// Plate comments recording the source-file / assert-string evidence found in literal pools.
// Facts come from `x/wx` on the ROM: the pool word at each address below holds a pointer to the
// named string. Comments only, no renaming.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;

public class AddPlateComments extends GhidraScript {
    static final Object[][] EVIDENCE = {
        { 0x0208be50L, "literal pool 0x0208be50 -> 0x0211ab34 \"DataManager.cpp\" (assert __FILE__)" },
        { 0x0208bea4L, "literal pool 0x0208bea4 -> 0x0211ab4c \"DataManager.cpp\" (assert __FILE__)" },
        { 0x020a6430L, "literal pool 0x020a6430 -> 0x02124a94 \"DatalinkReader.cpp\" (assert __FILE__)" },
        { 0x020056e4L, "literal pool 0x020056e4 -> 0x020df6c0 assertion format string "
            + "\"Assertion (%s) failed in \\\"%s\\\", function \\\"%s\\\", line %d\" (assert failure handler)" },
    };

    @Override
    protected void run() throws Exception {
        for (Object[] e : EVIDENCE) {
            Address site = toAddr((Long) e[0]);
            Function f = getFunctionContaining(site);
            if (f == null) {
                printerr("no function contains " + site);
                continue;
            }
            String old = f.getEntryPoint() == null ? null
                : currentProgram.getListing().getComment(CodeUnit.PLATE_COMMENT, f.getEntryPoint());
            String text = (old == null ? "" : old + "\n") + e[1];
            currentProgram.getListing().setComment(f.getEntryPoint(), CodeUnit.PLATE_COMMENT, text);
            println(f.getName() + ": " + e[1]);
        }
    }
}
