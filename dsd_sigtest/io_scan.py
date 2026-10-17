"""Pool-aware hardware-register scan of arm9.bin.

For every function in dsd/arm9/symbols.txt, disassemble it and follow PC-relative
literal loads (`ldr rX,[pc,#imm]` in ARM and Thumb); report the literal values that
fall in the DS/DSi IO register windows.  Unlike a raw word scan this ignores
instruction bytes that merely look like a register address.

Usage: python3 io_scan.py [--tsv symbols.txt] [--min N]
"""
import argparse, collections, pathlib, re, struct
import capstone

ROOT = pathlib.Path(__file__).resolve().parent.parent
ROM = (ROOT / "extract/arm9/arm9.bin").read_bytes()
BASE = 0x02004000
WINDOWS = [(0x04000000, 0x04001000, "IO"),
           (0x04001000, 0x04002000, "IO+sub"),
           (0x04004000, 0x04008000, "SCFG/AES"),
           (0x04100000, 0x04100010, "AES"),
           (0x04800000, 0x04810000, "wifi"),
           (0x01FF8000, 0x02000000, "ITCM")]


def window(v):
    for lo, hi, n in WINDOWS:
        if lo <= v < hi:
            return n
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tsv", default=str(ROOT / "dsd/arm9/symbols.txt"))
    ap.add_argument("--min", type=int, default=2)
    a = ap.parse_args()
    funcs = []
    for line in pathlib.Path(a.tsv).read_text().splitlines():
        m = re.match(r"(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
        if m:
            funcs.append((int(m.group(4), 16), int(m.group(3), 16), m.group(2), m.group(1)))
    cs = {"arm": capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM),
          "thumb": capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)}
    for c in cs.values():
        c.detail = True
    reg_users = collections.defaultdict(set)
    for addr, size, mode, name in funcs:
        if size < 4:
            continue
        body = ROM[addr - BASE:addr - BASE + size]
        for ins in cs[mode].disasm(body, addr):
            for op in ins.operands:
                if op.type != capstone.arm.ARM_OP_MEM:
                    continue
                base = ins.reg_name(op.mem.base)
                if base not in ("pc", "r15"):
                    continue
                if mode == "arm":
                    val = ins.address + 8 + op.mem.disp
                else:
                    val = (ins.address + 4) & ~3
                    val += op.mem.disp * 4
                if not (0 <= val - BASE < len(ROM) - 4):
                    continue
                w = struct.unpack_from("<I", ROM, val - BASE)[0]
                if window(w):
                    reg_users[w].add((addr, name))
    print("value\twindow\tfunctions\texample")
    for w, users in sorted(reg_users.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        if len(users) < a.min:
            continue
        ex = sorted(users)[0]
        print(f"{w:#010x}\t{window(w)}\t{len(users)}\t{ex[1]}@{ex[0]:#010x}")


if __name__ == "__main__":
    main()
