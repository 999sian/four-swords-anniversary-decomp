// Prepare the ARM7 project (arm7.bin imported with BinaryLoader at 0x02380000, ARM:LE:32:v4t).
//
// arm7.bin is a NitroSDK/TWL static module: crt0 + module params (0x02380000..0x023805b4) followed
// by ONE autoload block (file 0x5b4..0x25850 -> RAM 0x037c0000, 0x2529c bytes) that crt0 copies into
// WRAM and jumps to. All the real program lives in that block, so Ghidra must see it at 0x037c0000
// and the raw (unrelocated) copy of it inside the file mapping is dropped.
//
// Run as a -preScript (memory blocks and Thumb context must exist before auto-analysis):
//   analyzeHeadless ghidra k4s_arm7 -process arm7.bin -scriptPath tools/ghidra -preScript SetupArm7.java
import java.math.BigInteger;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;

public class SetupArm7 extends GhidraScript {
    static final long FILE_BASE = 0x02380000L;
    static final long AUTOLOAD_FILE_OFF = 0x5b4;
    static final long AUTOLOAD_ADDR = 0x037c0000L;
    static final long AUTOLOAD_SIZE = 0x2529c;
    static final long BSS_ADDR = AUTOLOAD_ADDR + AUTOLOAD_SIZE; // crt0 clears from dest+size
    static final long WRAM_END = 0x03810000L; // ARM7 WRAM 0x03800000..0x0380ffff

    // Thumb ranges: SVC wrappers + Thumb->ARM/LTD veneers (each `bx pc; nop` is followed by an ARM stub).
    static final long[][] THUMB = {{0x37c34c4L, 0x37c3584L}, {0x37c358cL, 0x37c3590L},
        {0x37c3598L, 0x37c359cL}, {0x37c35a8L, 0x37c35d0L}, {0x37c35d8L, 0x37c360cL},
        {0x37c3618L, 0x37c363cL}, {0x37c3644L, 0x37c3674L}};
    // Thumb function entries inside those ranges
    static final long[] THUMB_FUNCS = {0x37c34c4L, 0x37c34c8L, 0x37c34ccL, 0x37c34dcL, 0x37c34e2L,
        0x37c34e6L, 0x37c34eaL, 0x37c34eeL, 0x37c34f6L, 0x37c34feL, 0x37c3502L, 0x37c3508L,
        0x37c350cL, 0x37c3510L, 0x37c3514L, 0x37c3518L, 0x37c351cL, 0x37c3520L, 0x37c3524L,
        0x37c3528L, 0x37c352cL, 0x37c3530L, 0x37c3534L, 0x37c3538L, 0x37c3550L, 0x37c355cL,
        0x37c3580L, 0x37c358cL, 0x37c3598L, 0x37c35a8L, 0x37c35ccL, 0x37c35d8L, 0x37c3608L,
        0x37c3618L, 0x37c3638L, 0x37c3644L, 0x37c3670L};

    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        if (mem.getBlock(toAddr(AUTOLOAD_ADDR)) != null) {
            println("already set up");
            return;
        }
        byte[] buf = new byte[(int) AUTOLOAD_SIZE];
        mem.getBytes(toAddr(FILE_BASE + AUTOLOAD_FILE_OFF), buf);

        // drop the raw copy of the autoload block: keep only crt0 + module params (0x02380000..0x023805b3)
        MemoryBlock raw = mem.getBlock(toAddr(FILE_BASE));
        mem.split(raw, toAddr(FILE_BASE + AUTOLOAD_FILE_OFF));
        mem.removeBlock(mem.getBlock(toAddr(FILE_BASE + AUTOLOAD_FILE_OFF)), monitor);
        mem.getBlock(toAddr(FILE_BASE)).setName("crt0");

        MemoryBlock b = mem.createInitializedBlock("autoload0", toAddr(AUTOLOAD_ADDR),
            new java.io.ByteArrayInputStream(buf), AUTOLOAD_SIZE, monitor, false);
        b.setRead(true); b.setWrite(true); b.setExecute(true);

        MemoryBlock bss = mem.createUninitializedBlock("wram_bss_stacks", toAddr(BSS_ADDR),
            WRAM_END - BSS_ADDR, false);
        bss.setRead(true); bss.setWrite(true);

        String[][] io = {{"io_ntr", "0x04000000", "0x1000"}, {"io_twl", "0x04004000", "0x1000"},
            {"io_wifi", "0x04800000", "0x10000"}};
        for (String[] r : io) {
            MemoryBlock m = mem.createUninitializedBlock(r[0], toAddr(r[1]),
                Long.decode(r[2]), false);
            m.setRead(true); m.setWrite(true); m.setVolatile(true);
        }

        Register tmode = currentProgram.getProgramContext().getRegister("TMode");
        for (long[] r : THUMB) {
            currentProgram.getProgramContext().setValue(tmode, toAddr(r[0]), toAddr(r[1] - 1),
                BigInteger.ONE);
        }

        // seeds: crt0 entry + helpers, autoload entry (jumped to at the end of crt0), IRQ handler
        // (crt0 stores it to 0x0380fffc)
        for (long a : new long[] {0x02380000L, 0x02380150L, 0x0238023cL, 0x023802f8L, 0x02380370L,
            0x02380394L, 0x023803b8L, 0x02380478L, 0x023804c4L, 0x02380568L, 0x037c0000L,
            0x037c3dd0L}) {
            disassemble(toAddr(a));
            createFunction(toAddr(a), null);
        }
        for (long a : THUMB_FUNCS) {
            disassemble(toAddr(a));
            createFunction(toAddr(a), null);
        }
        println("arm7 memory map + seeds done");
    }
}
