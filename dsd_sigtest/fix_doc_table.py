#!/usr/bin/env python3
"""One-shot repair of docs/SDK_FUNCTIONS.md after a bad --inject (the marker text
also appeared inside a sentence, so the generated table got spliced twice).

Drops every existing evidence-table row/header, then inserts dsd_sigtest/sdk_functions.tsv
between the ```tsv fence that follows the "## 11. Evidence table" heading.
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DOC = ROOT / "docs/SDK_FUNCTIONS.md"
TSV = ROOT / "dsd_sigtest/sdk_functions.tsv"
ROW = re.compile(r"^0x[0-9a-f]+\t")
HEADER = "address\tname\tsize\tmode\tconfidence\tevidence"

lines = DOC.read_text().splitlines()
out, dropped = [], 0
for l in lines:
    if ROW.match(l) or l.strip() == HEADER or l.startswith("(`--inject` fills the `" + HEADER):
        dropped += 1
        if l.startswith("(`--inject` fills the `"):
            out.append("(`--inject` fills the evidence-table marker in this file with the generated table; the")
        continue
    out.append(l)

# find the fence pair that used to hold the table: the empty ```tsv block after the §11 heading
i = next(i for i, l in enumerate(out) if l.startswith("## 11. Evidence table"))
j = next(i for i in range(i, len(out)) if out[i].strip() == "```tsv")
k = next(i for i in range(j + 1, len(out)) if out[i].strip() == "```")
if out[j + 1:k]:
    sys.exit(f"refusing: {k - j + 1} unexpected lines inside the table fence")
table = TSV.read_text().rstrip("\n").splitlines()
if not table or not table[0].startswith("address\t"):
    sys.exit(f"refusing: {TSV} does not start with a header row")
out[j + 1:j + 1] = table
body = "\n".join(out) + "\n"
if len(body) < len(DOC.read_text()) // 2:
    sys.exit("refusing: rewrite would halve the document; someone else is editing it")
# write-then-rename: a crash or a concurrent reader can never see a half-written file
tmp = DOC.with_suffix('.md.tmp')
tmp.write_text(body)
tmp.replace(DOC)
print(f"dropped {dropped} stale row/header lines, inserted {len(table)} rows at line {j + 2}")
