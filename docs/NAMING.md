# Symbol naming pipeline

`tools/apply_names.py` turns the name proposals in `docs/names/*.txt` into a real dsd `symbols.txt`.
It never touches `dsd/`; it writes a scratch dsd config under `dsd_names/`.

```
python3 tools/apply_names.py            # merge -> dsd_names/arm9/symbols.txt + dsd_names/apply_report.txt
python3 tools/apply_names.py --verify   # + delink / lcf / mwldarm relink of baseline AND merged, byte compare
python3 tools/apply_names.py --min-conf medium   # drop `low` proposals (default: apply everything)
```

Inputs: `dsd/arm9/symbols.txt` (+ `delinks.txt`, `relocs.txt`, which are re-copied into `dsd_names/arm9/` on every run so the
scratch config never goes stale). Output: `dsd_names/arm9/symbols.txt`. `dsd_names/arm9/config.yaml` is hand-edited (the only
change vs `dsd/arm9/config.yaml` is `../../build` -> `../../build_names` in `build_path`, `delinks_path` and
`main_module.object`); if `dsd init` changes `main_module.hash` re-copy that line. `build_names/build/arm9.bin` is a copy of
`extract/arm9/arm9.bin` (dsd needs `main_module.object` to exist; `--verify` refreshes it).

## Merge policy

Proposals are keyed by ADDRESS. Three proposal formats are parsed (`addr name conf evidence` for `string_anchors.txt`,
dsd-style lines with a `# conf=` or trailing `, high|medium|low` tag for the other two).

**Precedence** (lower tier wins; inside a tier higher confidence wins; equal tier *and* confidence with different names =
unresolved tie: nothing is applied, reported):

| tier | source | examples |
|------|--------|----------|
| 0 | `assert`: assert machinery / assert-derived names in `string_anchors.txt`; `wm_api`: `WM_*` names read from the API-name strings | `__msl_assertion_failed`, `DataManager::loadGroup`, `WM_StartParent` |
| 1 | `rtti`: `rtti_symbols.txt` with a real class name | `ntmv::m2d::Page::__vtable` |
| 2 | `string`: other `string_anchors.txt` entries (paths, save code, wifi wrappers, file parsers) | `Save_ReadFile`, `s_path_all_dat` |
| 3 | `structural`: `structure_symbols.txt` | `CpuFill32`, `MainMode00` |
| 4 | placeholders, whatever the file: names matching `Cls_<addr>` (RTTI-less vtables), `MainModeNN`, `SubModeNN` | `Cls_0211b0cc::vf03` |

Because placeholders are tier 4, a real name always beats a placeholder at the same address, and a symbol dsd already gave a
real name (`Entry`, `main`, `AutoloadCallback`; anything not `func_XXXXXXXX`, `data_XXXXXXXX`, `.L_*`) is never renamed.

**Per-address rules**

- Kind/size: dsd wins. Only the name is replaced (the rest of the line, incl. `arm/thumb`, `size=`, `unknown`, is kept verbatim).
  Size disagreement is a warning only. A function proposal on a dsd data symbol (or vice versa), on a label, or on bss is skipped.
- Existing symbol at the address: rename. No symbol there:
  - function proposal: skipped, "not a symbol start" (function starts are never guessed);
  - data proposal inside `.data` (from `delinks.txt`) and inside a `data(any)` symbol: inserted as a new `kind:data(any)` symbol
    (size = auto-fill to the next symbol, which is dsd's rule for `any`); anything else (code region, inside a function) is skipped.
- Thumb: dsd Thumb functions sit at even addresses. An odd *function* proposal is folded onto `addr-1` if that is a Thumb
  function symbol, else skipped. Odd *data* addresses (byte strings) are legitimate and kept as they are.
- Name collisions (two addresses, or an address vs an untouched dsd symbol): the strictly best-ranked keeps the plain name; all
  others (and all members of a tie) get `_<addr8>` appended. No real collision exists in the current proposals; the path was
  exercised with a synthetic proposal file (`APPLY_NAMES_DIR=/tmp/synth`).

## Sanitization

dsd accepts any non-whitespace name, and mwldarm accepts raw `ntmv::m2d::Page::vf00` and `Foo<int,char*>::~Foo` too (tested: relink
with those names is still byte-identical and the names appear in the linked ELF). We still sanitize, because names must later be
usable from C/asm sources and objdiff tooling. Emitted names match `[A-Za-z_][A-Za-z0-9_]*`:

1. `::` -> `_`, except before `__` where it is dropped (`Page::__vtable` -> `Page__vtable`, `Page::vf00` -> `Page_vf00`)
2. `~` -> `dtor_`
3. any other illegal character -> `_`; a leading digit gets a `_` prefix.

The mapping is lossy but the qualified name is preserved in the `<...>` column of the "applied" section of the report.
Wrong-looking shortcuts are avoided on purpose: real C++ mangling (`__ct__Q3_4ntmv3m2d4PageFv`) needs parameter types we do not know.

## Counts (current proposals: 804 parsed -> 785 applied = 694 renames + 91 new data symbols)

| source | functions | data (renamed + new) | total |
|--------|----------:|---------------------:|------:|
| assert (assert machinery + assert-derived) | 8 | 20 | 28 |
| wm_api (`WM_*`) | 20 | 0 | 20 |
| rtti (real class names) | 66 | 40 | 106 |
| string (other string anchors) | 66 | 22 | 88 |
| structural (real names) | 4 | 2 | 6 |
| placeholders: `Cls_<addr>` (rtti) | 429 | 62 | 491 |
| placeholders: `MainModeNN` / `SubModeNN` (structural) | 46 | 0 | 46 |

By confidence, the 785 are: see `dsd_names/apply_report.txt` ("counts" section). Skipped: 1; unchanged (dsd already had the name): 2
(`Entry`, `main`); conflicts where a lower-ranked candidate lost: 16 (listed below).

## Byte-neutrality experiment (`--verify`)

For baseline (`dsd/arm9/symbols.txt`) and merged symbols: `dsd delink -c dsd_names/arm9/config.yaml`, `dsd lcf -c ...`, then
`mwldarm.exe -main Entry build_names/arm9.lcf build_names/delinks/_dsd_gap@main_0.o` run from a scratch directory that has a `build/`
subdirectory (the LCF writes `build/arm9.bin` relative to the working directory), via the space-free symlink
`build/scratch/apply_names_root` and `build/scratch/ccbin`. Result of the last run:

```
baseline arm9.bin vs ROM : 58 differing bytes (sizes 1193472/1193472)
merged   arm9.bin vs ROM : 58 differing bytes (sizes 1193472/1193472)
merged   vs baseline     : 0 differing bytes
applied names present in linked ELF strtab: 785/785
```

The absolute number changes whenever the dsd binary or relocation handling is updated (it was 577, 157, 58 during this session);
what matters is that the merged link equals the baseline link byte for byte. New data symbols do not disturb layout.

## Rejected names (all 16 conflicts)

| address | rejected | winner | why |
|---------|----------|--------|-----|
| 0x020056ac | `AssertFail` (structural, high) | `__msl_assertion_failed` (assert, high) | tier 0 beats 3; it is the real MSL name with matching (expr,file,func,line) signature |
| 0x02126a38 | `s_rtti_m2d_base` (string, low) | `ntmv_m2d_Page__typeinfo` (rtti, high) | typeinfo start is the same address |
| 0x02005084, 0x0208da4c, 0x020c8998, 0x02090ed8, 0x02090ff4, 0x02091184, 0x020912a4, 0x020914a4, 0x02091738, 0x02091870, 0x02091ba0, 0x02091d84, 0x02091eb4, 0x02092820 | `Cls_<vtable>::__vptr_userN` (rtti placeholder, low) | `main`, `GetGlobalContext`, `MainMode12`, `wifi_*` | placeholder never overrides a real name. These functions merely reference an RTTI-less vtable pointer |
| 0x0208e290 | `s_magic_KMSG` | none | skipped: address lies in a literal pool inside code (`KmsgReader::open`), not in `.data` |

Also noted: `GetGlobalContext` proposes `size=0x0`, dsd has `size=0xa0` (dsd wins). Low-confidence names that *were* applied (e.g. 375 `Cls_*::vfNN`
placeholders, `abort`, some `wifi_*`) are tagged low in the report; drop them with `--min-conf medium` if they mislead.

## Re-running after `dsd init`

`dsd init` regenerates `dsd/arm9/symbols.txt` (and delinks/relocs) from scratch, so all names are lost from a fresh init: the merge
must be re-applied after every re-init. Since proposals are keyed by address it is idempotent and safe as long as the ROM is unchanged.
Recommended Makefile target (not added; the Makefile is not owned by this task):

```make
names: dsd/arm9/symbols.txt docs/names/*.txt tools/apply_names.py
	python3 tools/apply_names.py --verify
```

and, when the real dsd config should consume the names, copy `dsd_names/arm9/symbols.txt` over `dsd/arm9/symbols.txt` as the last step of
the init recipe (keeping `dsd/arm9/config.yaml` untouched).
