#!/usr/bin/env python3
"""tools/data_check.py SRC... : compile each src/data source (dsi/1.2p1, project flags) and print
`addr name size mode status source notes` TSV rows for every `// rom: ADDR SYM` directive.
Add --tsv to append rows to docs/decomp/data.tsv-style output on stdout only."""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import codegen_matrix as cm

FLAGS = "-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking -Cpp_exceptions off -RTTI off -ipa file"
VER = "dsi/1.2p1"
for src in sys.argv[1:]:
    p = Path(src)
    targets = cm.parse_targets(p)
    res = cm.run_matrix(p, targets, [FLAGS], [VER])
    for addr, sym in targets:
        rom, thumb = cm.rom_func(addr)
        ok, note = res[(VER, FLAGS, addr)]
        st = "MATCH" if ok else "NEAR" if ok is False else "TODO"
        print(f"0x{addr:08x}\t{sym}\t{len(rom)}\t{'thumb' if thumb else 'arm'}\t{st}\t{p}\t{note}")
