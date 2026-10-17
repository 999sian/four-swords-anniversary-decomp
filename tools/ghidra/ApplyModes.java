// Lay out the ARM9 code from dsd's function list: one ARM/Thumb mode and exact size per function.
//
// The ARM9 interleaves ARM and Thumb functions, so a per-range TMode is wrong. dsd (`dsd init`)
// knows each function's mode and size; it writes them to dsd/arm9/symbols.txt as
//   func_02004a28 kind:function(arm,size=0xc) addr:0x02004a28
// Everything outside the function list (the vendor blob below CODE_START and the .data section
// from DATA_START on) stays data.
//
// Run as a -preScript so auto-analysis afterwards sees the modes (see tools/ghidra/rebuild.sh):
//   analyzeHeadless ... -scriptPath <this dir> -preScript ApplyModes.java dsd/arm9/symbols.txt
import java.io.File;
import java.math.BigInteger;
import java.nio.file.Files;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

public class ApplyModes extends GhidraScript {
    static final long CODE_START = 0x02004800L;
    static final long DATA_START = 0x020c8de0L;
    static final long IMAGE_END = 0x021275ffL;

    static final Pattern LINE = Pattern.compile(
        "kind:function\\((arm|thumb),size=(0x[0-9a-fA-F]+)\\) addr:(0x[0-9a-fA-F]+)");

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("usage: ApplyModes <dsd symbols.txt>");
            return;
        }
        Register tmode = currentProgram.getProgramContext().getRegister("TMode");
        Address codeStart = toAddr(CODE_START);
        Address imageEnd = toAddr(IMAGE_END);

        // reset: drop functions and code units first, setValue refuses ranges holding code
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            currentProgram.getFunctionManager().removeFunction(f.getEntryPoint());
        }
        currentProgram.getListing().clearCodeUnits(codeStart, imageEnd, true);
        currentProgram.getProgramContext().setValue(tmode, codeStart, imageEnd, BigInteger.ZERO);

        int arm = 0, thumb = 0;
        java.util.List<long[]> funcs = new java.util.ArrayList<>();
        for (String line : Files.readAllLines(new File(args[0]).toPath())) {
            Matcher m = LINE.matcher(line);
            if (!m.find()) {
                continue;
            }
            boolean isThumb = m.group(1).equals("thumb");
            long size = Long.decode(m.group(2));
            long addr = Long.decode(m.group(3));
            if (addr < CODE_START || addr + size > DATA_START) {
                printerr("function outside code range: " + line);
                continue;
            }
            funcs.add(new long[] { addr, size, isThumb ? 1 : 0 });
        }

        for (long[] f : funcs) { // set every mode before disassembling, calls cross modes
            if (f[2] == 1) {
                currentProgram.getProgramContext().setValue(tmode, toAddr(f[0]),
                    toAddr(f[0] + f[1] - 1), BigInteger.ONE);
            }
        }
        for (long[] f : funcs) {
            Address entry = toAddr(f[0]);
            AddressSet body = new AddressSet(entry, toAddr(f[0] + f[1] - 1));
            disassemble(entry);
            if (new CreateFunctionCmd(null, entry, body, SourceType.DEFAULT).applyTo(currentProgram)) {
                if (f[2] == 1) {
                    thumb++;
                } else {
                    arm++;
                }
            } else {
                printerr("could not create function at " + entry);
            }
        }
        println(String.format("ApplyModes: %d ARM + %d Thumb functions", arm, thumb));

        // Analysis must not turn the .data section (or the blob) back into code.
        for (String name : new String[] { "ARM Aggressive Instruction Finder",
            "Aggressive Instruction Finder" }) {
            try {
                setAnalysisOption(currentProgram, name, "false");
            } catch (Exception e) {
                println("no analyzer option " + name);
            }
        }
    }
}
