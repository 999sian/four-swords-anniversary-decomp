#!/usr/bin/env python3
"""SDK signature tooling for the Four Swords Anniversary (KQ9) decomp.

Three independent jobs, all read-only on `dsd/`:

  apply   Run `dsd sig apply` on a scratch config for every YAML in a directory
          (`dsd sig apply --all` only knows the two signatures compiled into dsd,
          so each file has to be applied with `-s`).  Writes the full log.

  verify  Re-implement dsd's signature match (`(rom_word & bitmask) == pattern`,
          function size must equal the pattern length) and check every YAML
          against the ROM directly, plus:
            * the matching function address must agree with what the apply log
              says dsd renamed, and
            * every relocation named in the YAML must resolve, through
              dsd/arm9/relocs.txt, to the address the same name has in
              symbols.txt (catches a signature that matched the wrong function).
          Emits `address<TAB>name<TAB>size<TAB>mode<TAB>status<TAB>evidence`.

  diff    Compare the names the signature set produces with the names currently
          in dsd/arm9/symbols.txt: NEW / SAME / CONFLICT / dup-name.

Usage
  tools/sdk_sigs.py apply  --config dsd_sigtest/arm9/config.yaml --yamls dsd_sigtest/signatures --log build/scratch/sdksig/apply.log
  tools/sdk_sigs.py verify --yamls dsd_sigtest/signatures --log build/scratch/sdksig/apply.log --out build/scratch/sdksig/sdk_sigs.tsv
  tools/sdk_sigs.py diff   --log build/scratch/sdksig/apply.log
"""
import argparse
import base64
import collections
import json
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_paths import dsd_path

ROM_BASE = 0x02004000
DSD = dsd_path()

def rom_bytes():
    return (ROOT / "extract/arm9/arm9.bin").read_bytes()


def functions(symbols=ROOT / "dsd/arm9/symbols.txt"):
    """[(addr, size, 'arm'|'thumb', name)] from symbols.txt."""
    out = []
    pat = re.compile(r"(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)")
    for line in pathlib.Path(symbols).read_text().splitlines():
        m = pat.match(line)
        if m:
            out.append((int(m.group(4), 16), int(m.group(3), 16), m.group(2), m.group(1)))
    return out


def symbols_map(symbols=ROOT / "dsd/arm9/symbols.txt"):
    """name -> address for every symbol (functions and data)."""
    out = {}
    for line in pathlib.Path(symbols).read_text().splitlines():
        m = re.match(r"(\S+) kind:(\S+)\(?[^)]*\)? .*addr:0x([0-9a-f]+)", line)
        if not m:
            m = re.match(r"(\S+) kind:\S+ addr:0x([0-9a-f]+)", line)
            if not m:
                continue
            out[m.group(1)] = int(m.group(2), 16)
        else:
            out[m.group(1)] = int(m.group(3), 16)
    return out


def relocs(path=ROOT / "dsd/arm9/relocs.txt"):
    """from_addr -> (kind, to_addr)"""
    out = {}
    pat = re.compile(r"from:0x([0-9a-f]+) kind:(\S+) to:0x([0-9a-f]+)")
    for line in pathlib.Path(path).read_text().splitlines():
        m = pat.match(line)
        if m:
            out[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16))
    return out


def load_yaml(path):
    """Reader for dsd's signature YAML; handles both the compact single-line
    form and the compact/folded (`>-`) form dsd itself writes."""
    text = pathlib.Path(path).read_text()
    name = re.search(r"^name:\s*(\S+)\s*$", text, re.M).group(1)
    sigs = []
    for chunk in re.split(r"^\s*-\s+bitmask:", text, flags=re.M)[1:]:
        bm = re.match(r"\s*(?:>-\s*)?([A-Za-z0-9+/=\s]*?)\s*pattern:", chunk, re.S).group(1)
        pt = re.search(r"pattern:\s*(?:>-\s*)?([A-Za-z0-9+/=\s]*?)\s*(?:relocations:|$)", chunk, re.S).group(1)
        rels = [{"offset": int(o), "name": n, "kind": k}
                for o, n, k in re.findall(r"-\s*offset:\s*(\d+)\s+name:\s*(\S+)\s+kind:\s*(\S+)", chunk)]
        sigs.append({"bitmask": base64.b64decode("".join(bm.split())),
                     "pattern": base64.b64decode("".join(pt.split())),
                     "relocations": rels})
    return name, sigs


def masked_equal(rom, off, pattern, bitmask):
    """dsd's rule: every byte satisfies (rom & mask) == pattern; lengths must match."""
    if len(pattern) != len(bitmask):
        return False
    return all((rom[off + i] & bitmask[i]) == pattern[i] for i in range(len(pattern)))


def parse_log(path):
    """(sigfile -> (addr, name) of the renamed function), all rename events, and
    the set of signature files dsd reported an error for."""
    per_file, events, errored = {}, [], set()
    cur = None
    for line in pathlib.Path(path).read_text().splitlines():
        if line.startswith("=== "):
            cur = line[4:].strip()
            continue
        if "[ERROR]" in line and cur:
            errored.add(cur)
        m = re.match(r"\[INFO \] Renamed (function|symbol) at 0x([0-9a-f]+) in \S+ \S+ to '([^']+)'", line)
        if m:
            events.append((m.group(1), int(m.group(2), 16), m.group(3)))
            if m.group(1) == "function" and cur:
                per_file[cur] = (int(m.group(2), 16), m.group(3))
    return per_file, events, errored


def cmd_apply(a):
    dsd = str(a.dsd)
    out = []
    for f in a.yamls:
        r = subprocess.run([dsd, "sig", "apply", "-c", a.config, "-s", str(f)],
                           capture_output=True, text=True)
        out_text = "\n".join(l for l in (r.stdout + r.stderr).splitlines()
                             if not l.startswith("[INFO ] Loading ROM"))
        out.append(f"=== {f}\n" + out_text + "\n")
    pathlib.Path(a.log).write_text("".join(out))
    print(f"applied {len(out)} signatures -> {a.log}")


def cmd_verify(a):
    rom = rom_bytes()
    funcs = functions(a.symbols)
    fmap = {addr: (size, mode, name) for addr, size, mode, name in funcs}
    names = symbols_map(a.symbols)
    rl = relocs(a.relocs)
    per_file, events, errored = parse_log(a.log) if a.log and pathlib.Path(a.log).is_file() else ({}, [], set())
    rows, stats = [], collections.Counter()
    for f in a.yamls:
        name, sigs = load_yaml(f)
        chosen, hits = None, []
        for sig in sigs:
            hits = [addr for addr, size, mode, iname in funcs if size == len(sig["pattern"])
                    and masked_equal(rom, addr - ROM_BASE, sig["pattern"], sig["bitmask"])]
            if len(hits) == 1:
                chosen = (hits[0], sig)
                break
        if chosen is None:
            stats["ambiguous" if hits else "no-match"] += 1
            rows.append(("", name, "", "", "TODO", f.name,
                         f"candidate-signature-hits:{len(hits)}"))
            continue
        addr, sig = chosen
        size, mode, iname = fmap[addr]
        dsd_addr = per_file.get(str(f), (None, None))[0]
        agree = dsd_addr == addr or (dsd_addr is None and str(f) not in errored)
        bad = []
        for r in sig["relocations"]:
            got = rl.get(addr + r["offset"])
            if got is None:
                bad.append(f"missing-reloc@+{r['offset']:#x}({r['name']})")
            elif names.get(r["name"]) is not None and names[r["name"]] != got[1]:
                bad.append(f"reloc@+{r['offset']:#x}:{r['name']}->{got[1]:#x}!={names[r['name']]:#x}")
        ev = [f"sig-bytes:{len(sig['pattern']):#x}", f"relocs:{len(sig['relocations'])}",
              "hits:1", "dsd:agrees" if agree else f"DSD:{dsd_addr and hex(dsd_addr)}",
              "reloc-targets:ok" if not bad else "RELOC-MISMATCH:" + ";".join(bad)]
        status = "MATCH" if not bad and agree else "NEAR"
        rows.append((hex(addr), name, hex(size), mode, status, f.name, " ".join(ev)))
        stats[status] += 1
    hdr = "address\tname\tsize\tmode\tstatus\tsource_file\tnotes"
    text = "\n".join([hdr] + ["\t".join(str(x if x is not None else "") for x in r) for r in rows]) + "\n"
    if a.out:
        pathlib.Path(a.out).write_text(text)
        print(f"{len(rows)} rows -> {a.out}")
    else:
        print(text, end="")
    print(f"# {dict(stats)}", file=sys.stderr)


def cmd_diff(a):
    per_file, events, errored = parse_log(a.log)
    cur = symbols_map(a.symbols)
    addrname = {}
    for line in pathlib.Path(a.symbols).read_text().splitlines():
        m = re.match(r"(\S+) kind:\S+.*addr:0x([0-9a-f]+)", line)
        if m:
            addrname[int(m.group(2), 16)] = m.group(1)
    new = same = conflict = dup = 0
    anon = re.compile(r"func_[0-9a-f]+$")
    for f, (addr, name) in sorted(per_file.items(), key=lambda kv: kv[1][0]):
        have = cur.get(name)
        there = addrname.get(addr)
        if there == name:
            same += 1
            continue
        if there is not None and not anon.match(there):
            conflict += 1
            print(f"CONFLICT\t{addr:#010x}\t{name}\tvs {there}\t{f}")
        elif have is not None:
            dup += 1
            print(f"DUPNAME\t{addr:#010x}\t{name}\texists at {have:#010x}\t{f}")
        else:
            new += 1
            print(f"NEW\t{addr:#010x}\t{name}\t{there or '-'}\t{f}")
    print(f"# same={same} new={new} conflict={conflict} dupname={dup}", file=sys.stderr)


def cmd_table(a):
    """Merge every naming evidence source into one confidence-ranked table."""
    funcs = {addr: (size, mode, name) for addr, size, mode, name in functions(a.symbols)}
    cand = collections.defaultdict(list)
    for pfile in a.proofs:
        for line in pathlib.Path(pfile).read_text().splitlines():
            p = line.split("\t")
            if len(p) > 3 and p[3] and len(p[3].split()) == 1:
                cand[int(p[3], 16)].append((0, p[1], f"proven:byte-identical {p[0]}@{a.ver}"))
    for line in pathlib.Path(a.sig_tsv).read_text().splitlines()[1:]:
        p = line.split("\t")
        if len(p) > 6 and p[4] == "MATCH" and p[0]:
            cand[int(p[0], 16)].append((1, p[1], "verified:sig-snapshot unique-masked-match+relocs"))
    rank = {"high": 2, "med": 3, "low": 4}
    for tsv in sorted(pathlib.Path(a.analysis).glob("*.tsv")):
        for line in pathlib.Path(tsv).read_text().splitlines():
            p = line.split("\t")
            if len(p) < 3:
                continue
            try:
                addr = int(p[0], 16)
            except ValueError:
                continue
            note = re.sub(r"\s+", " ", p[3])[:a.note_len] if len(p) > 3 else ""
            cand[addr].append((rank.get(p[2], 5), p[1], f"inferred:{tsv.stem}:{p[2]}:{note}"))
    used, rows = {}, []
    for addr in sorted(cand, key=lambda x: cand[x][0][0]):
        for prio, name, ev in sorted(cand[addr]):
            if name in used and used[name] != addr:
                continue
            used[name] = addr
            size, mode, _ = funcs.get(addr, (0, "?", ""))
            conf = {0: "proven-byte", 1: "verified-sig", 2: "inferred-high",
                    3: "inferred-med", 4: "inferred-low"}.get(prio, "inferred-low")
            rows.append((hex(addr), name, hex(size), mode, conf, ev))
            break
    rows.sort(key=lambda r: int(r[0], 16))
    text = "address\tname\tsize\tmode\tconfidence\tevidence\n" + \
           "\n".join("\t".join(r) for r in rows) + "\n"
    pathlib.Path(a.out).write_text(text)
    if a.inject:
        doc = pathlib.Path(a.inject)
        marker = "<!--EVIDENCE-TABLE-->"
        body = doc.read_text()
        if marker not in body:
            sys.exit(f"{a.inject}: marker {marker} not found")
        doc.write_text(body.replace(marker, text.rstrip("\n")))
        print(f"injected {len(rows)} rows into {a.inject}", file=sys.stderr)
    stats = collections.Counter(r[4] for r in rows)
    print(f"{len(rows)} rows -> {a.out} {dict(stats)}", file=sys.stderr)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    ap = sub.add_parser("apply")
    ap.add_argument("--config", required=True)
    ap.add_argument("--yamls", required=True)
    ap.add_argument("--log", required=True)
    ap.add_argument("--dsd", default=DSD)
    ap.set_defaults(fn=cmd_apply)
    vp = sub.add_parser("verify")
    vp.add_argument("--yamls", required=True)
    vp.add_argument("--log")
    vp.add_argument("--out")
    vp.add_argument("--symbols", default=ROOT / "dsd/arm9/symbols.txt")
    vp.add_argument("--relocs", default=ROOT / "dsd/arm9/relocs.txt")
    vp.set_defaults(fn=cmd_verify)
    dp = sub.add_parser("diff")
    dp.add_argument("--log", required=True)
    dp.add_argument("--symbols", default=ROOT / "dsd/arm9/symbols.txt")
    dp.set_defaults(fn=cmd_diff)
    tp = sub.add_parser("table")
    tp.add_argument("--sig-tsv", required=True, help="output of `verify` for the signature set")
    tp.add_argument("--proofs", required=True, action="append",
                    help="output of a compile-and-byte-compare run (repeatable)")
    tp.add_argument("--analysis", required=True, help="dir of per-agent analysis TSVs")
    tp.add_argument("--out", required=True)
    tp.add_argument("--inject", help="markdown file containing <!--EVIDENCE-TABLE--> to fill in")
    tp.add_argument("--ver", default="dsi/1.2p1")
    tp.add_argument("--note-len", type=int, default=100)
    tp.add_argument("--symbols", default=ROOT / "dsd/arm9/symbols.txt")
    tp.set_defaults(fn=cmd_table)
    a = p.parse_args()
    if a.cmd in ("apply", "verify"):
        files = sorted(pathlib.Path(a.yamls).glob("*.yaml"))
        if not files:
            p.error(f"no private signature YAMLs in {a.yamls}; see docs/SDK_FUNCTIONS.md")
        a.yamls = files
    a.fn(a)


if __name__ == "__main__":
    main()
