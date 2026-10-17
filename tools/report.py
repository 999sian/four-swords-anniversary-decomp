#!/usr/bin/env python3
"""Print `objdiff report generate`'s numbers: per unit and total.

Two totals, because they answer different questions:

  * objdiff total  — matched functions / code over the units in objdiff.json, i.e. the TUs that
    are carved in delinks.txt *and* have a source.  The gap is not in the report (a unit with
    nothing to compare would only report 0%), so this is "how much of what we have carved and
    written is byte-exact".
  * image total    — every `MATCH` row in docs/decomp/*.tsv, deduplicated by address, over the
    5395 functions dsd found in the ARM9.  This is "how much of the ROM is recovered", whether
    or not the function's TU has been carved yet.

usage: python3 tools/report.py [build/report.json]
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def image_totals():
    syms = set()
    for line in (ROOT / "dsd/arm9/symbols.txt").read_text().splitlines():
        if "kind:function" in line:
            syms.add(int(line.split("addr:")[1], 16))
    matched = set()
    import verify_matches as vm
    for t in vm.claim_files():
        for line in t.read_text().splitlines():
            f = line.split("\t")
            if len(f) > 4 and f[0].startswith("0x") and f[4].strip().upper() == "MATCH":
                matched.add(int(f[0], 16))
    return len(matched & syms), len(syms)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("report", nargs="?")
    ap.add_argument("--region", choices=("pal", "usa", "jpn"), default="pal")
    a = ap.parse_args()
    report_path = Path(a.report) if a.report else ROOT / (
        "build/usa/report.json" if a.region == "usa" else "build/report.json")
    rep = json.loads(report_path.read_text())
    units = rep.get("units", [])
    rows = []
    for u in units:
        m = u.get("measures", {})
        rows.append((u["name"], m.get("matched_functions", 0), m.get("total_functions", 0),
                     m.get("fuzzy_match_percent", 0.0)))
    rows.sort(key=lambda r: (-r[1], -r[2], r[0]))
    width = max((len(r[0]) for r in rows), default=10)
    print(f"{'unit':{width}}  matched/total functions   fuzzy%")
    for name, mf, tf, pct in rows:
        print(f"{name:{width}}  {mf:5}/{tf:<5}                {pct:6.2f}")
    m = rep.get("measures", {})
    print(f"\nobjdiff total: {m.get('matched_functions', 0)}/{m.get('total_functions', 0)} functions "
          f"({m.get('matched_functions_percent', 0):.2f}%), "
          f"{m.get('matched_code', 0)}/{m.get('total_code', 0)} bytes of code "
          f"({m.get('matched_code_percent', 0):.2f}%), {len(units)} unit(s)")
    if a.region == "pal":
        im, it = image_totals()
        print(f"whole image: {im}/{it} functions claimed byte-matched "
              f"({100.0 * im / it:.2f}% PAL ARM9, docs/decomp/*.tsv MATCH rows)")
    else:
        print("USA objdiff covers only directly proven regional carves; "
              "whole-image function progress is not yet available.")
    # The claim count above is what the tsv files assert; this is what actually recompiles to
    # the ROM's bytes (tools/verify_matches.py compiles every claimed source and compares).
    # Several tsv files can claim the same address, so count unique addresses.
    try:
        import verify_matches as vm
        rows = vm.collect_rows(vm.claim_files())
        res = vm.verify(rows, region=a.region)
        ok_addrs = {int(r["addr"], 16) for r in rows if res.get(r["idx"], (False,))[0]}
        bad = {int(r["addr"], 16) for r in rows if not res.get(r["idx"], (False,))[0]}
        if a.region == "pal":
            print(f"verified: {len(ok_addrs)} unique functions recompile byte-exact "
                  f"({100.0 * len(ok_addrs) / it:.2f}% PAL ARM9; "
                  f"{len(rows)} claim(s) across files, {len(bad)} address(es) failed)")
        else:
            print(f"verified USA claims: {len(ok_addrs)} unique functions; "
                  f"{len(bad)} claimed address(es) unmatched or without a proven USA mapping")
    except Exception as e:  # keep the report useful if verification cannot run
        print(f"verified:      (verification failed: {e})")


if __name__ == "__main__":
    main()
