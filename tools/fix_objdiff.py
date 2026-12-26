#!/usr/bin/env python3
"""Turn the objdiff.json dsd emits into a per-translation-unit config for `objdiff report`.

dsd writes one unit per delinks.txt file (carved TUs + its own `_dsd_gap@main_N` fillers) with
`target_path` pointing at the delinked object — the ROM truth.  For objdiff to say anything
useful it also needs a `base_path`: our compiled object (`build/<src>.o`, from `make objs`).

So:
  * units whose delinks path names a file that exists in src/ keep their unit and get
    base_path; every other unit (gap fillers, sources not written yet) is DROPPED, because a
    unit with nothing to compare would report 0% and poison the total.
  * all paths are rewritten relative to the project root, which is where this file lives.
  * `make -s objs` is registered as the custom build so objdiff can compile on demand.

usage: python3 tools/fix_objdiff.py [objdiff.json]
"""
import argparse
import os
import json
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from source_layout import read_routes

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("config", nargs="?", default="objdiff.json")
parser.add_argument("--region", choices=("pal", "usa", "jpn"), default="pal")
args = parser.parse_args()
CFG = ROOT / args.config
BUILD = "build" if args.region == "pal" else f"build/{args.region}"
MODEL = "dsd/arm9" if args.region == "pal" else f"dsd/arm9_{args.region}"


def rel(p):
    """All objdiff paths are relative to the selected config's directory."""
    return os.path.relpath(Path(p).resolve(), CFG.parent.resolve())


def source_of(name):
    for ext in (".c", ".cpp"):
        if (ROOT / (name + ext)).exists():
            return name + ext
    return None


routes = read_routes(ROOT / "dsd/arm9/source_layout.json")
routed_names = {Path(path).with_suffix("").as_posix() for row in routes
                for path in [row["owner"], *(item["source"] for item in row["inputs"])]}
cfg = json.loads(CFG.read_text())
units, no_obj, routed = [], [], []
for u in cfg["units"]:
    if u["name"] in routed_names:
        # A physical twin is not the whole multi-span source object.
        routed.append(u["name"])
        continue
    src = source_of(u["name"])
    if not src or Path(u["target_path"]).name.startswith("_dsd_gap"):
        continue
    obj = BUILD + "/" + u["name"] + ".o"
    if not (ROOT / obj).exists():
        # the source exists but did not compile (mid-edit, or a real error) — comparing against a
        # missing object would only make objdiff fail, so drop it and say so out loud
        no_obj.append(u["name"])
        continue
    units.append({
        "name": u["name"],
        "target_path": rel(CFG.parent / u["target_path"]),
        "base_path": rel(ROOT / obj),
        "metadata": {"complete": True, "reverse_fn_order": False, "source_path": rel(ROOT / src)},
    })

objdiff_cli = shutil.which("objdiff-cli") or str(Path.home() / ".local/share/decompnet/toolchains/objdiff-cli/objdiff-cli")
if Path(objdiff_cli).is_file():
    def _map_unit(u):
        res = subprocess.run(
            [objdiff_cli, "--no-color", "diff", "-c", "combineTextSections=true", "-c", "combineDataSections=true",
             "-c", "functionRelocDiffs=none", "-o", "-", "--format", "json",
             "-1", str(CFG.parent / u["target_path"]), "-2", str(CFG.parent / u["base_path"])],
            cwd=ROOT, capture_output=True, text=True
        )
        if res.returncode != 0:
            return {}
        d = json.loads(res.stdout)
        lf = {int(s.get("address", 0)): s["name"] for s in d.get("left", {}).get("symbols", [])
              if s.get("kind") == "SYMBOL_FUNCTION" and not s["name"].startswith("$")}
        rf = {int(s.get("address", 0)): s["name"] for s in d.get("right", {}).get("symbols", [])
              if s.get("kind") == "SYMBOL_FUNCTION" and not s["name"].startswith("$")}
        return {lf[off]: rf[off] for off in lf if off in rf and lf[off] != rf[off]}

    with ThreadPoolExecutor(max_workers=16) as ex:
        for u, mp in zip(units, ex.map(_map_unit, units)):
            if mp:
                u["symbol_mappings"] = mp

out = {
    "min_version": cfg.get("min_version", "2.3.2"),
    "custom_make": "make",
    "custom_args": ["-C", ".", "-s", f"REGION={args.region}", "objs"],
    "build_base": False,
    "build_target": False,
    "options": {
        "combineTextSections": True,
        "combineDataSections": True,
        "functionRelocDiffs": "none",
    },
    "watch_patterns": [rel(ROOT / "src") + "/**/*", rel(ROOT / MODEL) + "/*.txt",
                       rel(ROOT / "dsd/arm9/source_layout.json"), rel(ROOT / "Makefile")],
    "ignore_patterns": [rel(ROOT / BUILD) + "/**/*"],
    "progress_categories": [
        {"name": "Matched", "statuses": ["Match", "MatchIgnore"]},
        {"name": "NonMatching", "statuses": ["NonMatch"]},
    ],
    "units": units,
}
# `target_path` must survive objdiff's ..-normalisation; keep it root-relative and unnormalised.
CFG.write_text(json.dumps(out, indent=2) + "\n")
print(f"objdiff.json: {len(units)} unit(s), {len(cfg['units']) - len(units) - len(no_obj) - len(routed)} dropped "
      f"(gap / no source)"
      + (f"; {len(routed)} routed physical units/emitter twins excluded: use make link-src for placement proof" if routed else "")
      + (f", {len(no_obj)} have no compiled object: {', '.join(no_obj)}" if no_obj else ""))
