"""Compile pret NitroSDK sources with the PROJECT's pinned mwccarm flags and
byte-compare (relocation-masked) every emitted function against the ROM.

Usage: python3 proof_pinned.py [glob]      default glob: arm9/lib/NitroSDK/src/*.c
Prints TSV: source<TAB>func<TAB>size<TAB>space-separated ROM addrs (unique-size hits only)
"""
import subprocess, glob, os, pathlib, struct, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import codegen_matrix as cg
cg.ensure_ccbin()

# scratch off tmpfs: /tmp is shared, 16G, and gets reaped (R8). Override K4SCRATCH.
SCRATCH = pathlib.Path(os.environ.get('K4SCRATCH', pathlib.Path.home() / 'k4scratch'))
SCRATCH.mkdir(parents=True, exist_ok=True)
ROM = (ROOT / "extract/arm9/arm9.bin").read_bytes()
BASE = 0x02004000
import re
FUNCS = []
for line in (ROOT / "dsd/arm9/symbols.txt").read_text().splitlines():
    m = re.match(r"(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
    if m:
        FUNCS.append((int(m[4], 16), int(m[3], 16), m[2], m[1]))
BY_SIZE = {}
for f in FUNCS:
    BY_SIZE.setdefault((f[1], f[2]), []).append(f)

PD = Path(os.environ.get("PROOF_ROOT", "/tmp/sdk/pdfull"))
# pinned project flag set (docs/TOOLCHAIN.md / tools/codegen_matrix.py default);
# override with PROOF_FLAGS to try another set (e.g. pokediamond's own flags)
FLAGS = (os.environ.get("PROOF_FLAGS") or
         "-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking "
         "-Cpp_exceptions off -RTTI off -ipa file").split()
INC = (os.environ.get("PROOF_INC") or
       "-i include -ir include-mw -ir arm9/lib/NitroSDK/include -ir arm9/lib/MSL_C/include "
       "-ir arm9/lib/libnns/include -ir arm9/lib/syscall/include").split()
DEFS = ["-DFS_IMPLEMENT", "-DDIAMOND", "-DENGLISH"]

R_ARM_ABS32 = 2


def obj_funcs(path):
    d = Path(path).read_bytes()
    shoff, shentsize, shnum, shstrndx = struct.unpack_from("<I", d, 32)[0], *struct.unpack_from("<HHH", d, 46)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b"\0", secs[s][4] + o)].decode()
    st = next(s for s in secs if s[1] == 2)
    out = []
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, st[4] + i * 16)
        name = strtab(st[6], n)
        if (info & 0xf) == 2 and 0 < shndx < 0xff00 and size and not name.startswith("$"):
            sec = secs[shndx]
            v = val & ~1
            body = d[sec[4] + v:sec[4] + v + size]
            rels = {}
            for s in secs:
                if s[1] in (4, 9) and s[7] == shndx:
                    esz = 12 if s[1] == 4 else 8
                    for j in range(s[5] // esz):
                        ro, ri = struct.unpack_from("<II", d, s[4] + j * esz)
                        if v <= ro < v + size:
                            rels[ro - v] = ri & 0xff
            out.append((name, body, rels, bool(val & 1)))
    return out


pat = sys.argv[1] if len(sys.argv) > 1 else "arm9/lib/NitroSDK/src/*.c"
res = []
nfiles = 0
for src in sorted(glob.glob(str(PD / pat))):
    nfiles += 1
    obj = tempfile.mktemp(suffix=".o", dir=str(SCRATCH))
    cmd = [str(cg.CCBIN / "wibo"), str(cg.CCBIN / "mwccarm/dsi/1.2p1/mwccarm.exe"),
           *FLAGS, *INC, *DEFS, "-w", "off", "-msgstyle", "gcc", "-o", obj, src]
    r = subprocess.run(cmd, cwd=PD, capture_output=True, text=True)
    if not Path(obj).is_file():
        tail = (r.stdout + r.stderr).strip().splitlines()
        print("COMPILE FAIL", os.path.basename(src), tail[-1][:140] if tail else "", file=sys.stderr)
        continue
    for name, body, rels, thumb in obj_funcs(obj):
        if len(body) < 4:
            continue
        cands = BY_SIZE.get((len(body), "thumb" if thumb else "arm"), [])
        a = cg.masked(body, rels, thumb)
        m = [f[0] for f in cands if cg.masked(ROM[f[0] - BASE:f[0] - BASE + len(body)], rels, thumb) == a]
        res.append((os.path.basename(src), name, len(body), m))
    os.unlink(obj)

for s, n, sz, m in res:
    print(f"{s}\t{n}\t{sz:#x}\t{' '.join(hex(x) for x in m)}")
uniq = [r for r in res if len(r[3]) == 1]
print(f"# files={nfiles} funcs={len(res)} unique_byte_match={len(uniq)}", file=sys.stderr)
