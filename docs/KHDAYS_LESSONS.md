# Lessons from khdays-decomp

Inspected 2026-10-04 at upstream commit `ea39ead5e3c4f284bb243b9082e948847038bcd4`.
The upstream build was not independently run: it requires a different user ROM.

| Practice | Four Swords application | Upstream evidence |
|---|---|---|
| Bulk SDK identification | Compile known NitroSDK/MSL C shapes with dsi/1.2p1, search relocation-aware fingerprints, then prove each regional source link. Upstream reports 520/700 source matches and 979 identified functions. | [SDK harness](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/sdk/README.md) |
| Matched family donors | Reuse existing semantic bodies ranked by normalized bytes and shared callees. Adapt types/constants, retain original unit ownership, verify every region. | [donors.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/donors.py), [find_sibling.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/find_sibling.py) |
| Narrow codegen searches | Use the existing permuter and compiler probes for local declaration order; recover switch body order from branch targets. Preserve fixed build flags. | [declperm.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/declperm.py), [switchorder.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/switchorder.py) |
| Initialized-data proof | Inventory semantic `.data`/`.rodata` separately from extracted/generated owners. Check exact bytes and resolved relocation targets; source hashes invalidate stale evidence. Keep BSS separate. | [verify_data.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/verify_data.py), [progress policy](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/docs/PROGRESS_POLICY.md) |
| Shared types after proof | Reuse existing layouts; consolidate compatible partial views only when recompilation and complete regional links preserve bytes. | [structconv.py](https://github.com/Yokimitsuro/khdays-decomp/blob/ea39ead5e3c4f284bb243b9082e948847038bcd4/tools/structconv.py) |

Upstream reports 99.73% real C by code bytes and 108 assembly implementations
separately. Its canonical original-library assembly and two authorized CLZ
exceptions do not count as real C. This supports an honest assembly backlog,
not a relaxation of Four Swords' full semantic C/C++ objective.

Its post-link interworking fixer addresses overlapping overlay address/mode
ambiguity and patches only instructions agreeing with its ROM. Four Swords'
ARM-to-Thumb linker limitation is different; preserve the requested source-level
solution and existing exact three-region gates. Upstream's documented four ROM
CRC differences are not an exception to our byte-identical ROM rebuild gate.

The upstream uses CodeWarrior ARM 3.0 build 139 and one EU target. Compiler
shapes and suggested source ordering are hypotheses to test with Four Swords'
fixed dsi/1.2p1 toolchain, not portable match guarantees. Relocation-masked
candidate scores must still pass the existing exact regional source links.

The immediate priorities are SDK/MSL function families, then shared-callee
candidate ranking and narrow declaration/switch layout searches. The initialized
data inventory should reuse the existing delink model and exact source-swap
checks: a generated blob's matching bytes do not establish understood data.

Use the source shapes and targeted methods; importing its full tooling suite or
changing our pinned compiler/build boundaries is unnecessary.

Measurement cautions at the inspected commit:

- The SDK harness masks relocation words and requires matching relocation-offset
  shape, but does not enforce callee names during identification. Its 520/700
  results are candidate identification evidence; exact linked bytes remain the gate.
- The README reports initialized DATA as 188,336/188,340 bytes, rounded to 100.00%,
  and includes 26,012 bytes of MobiClip executable payload in that category.
  Four Swords should report exact counts and keep executable payload separate
  from understood initialized data.
- The main compiler is build 139, with a few per-file older-compiler overrides.
  These are evidence about that game's build, not a reason to alter ours.

A local read-only normalized-shape survey on the batch-three source inventory
found 126 remaining instruction-bearing functions with an existing semantic C
candidate of the same mode, size, relocation-offset shape and masked body.
This creates a conversion queue, not progress credit. For example,
`func_020828d4` has the shape of `clearVideoMemory`; `func_02082008` has the
shape of `AnyBlocked`. Call targets, constants and types must be reconstructed
for each target before regional proof. The ignored prototype reuses
`tools/sdk_sigs.py` and `tools/codegen_matrix.py` rather than the upstream build
infrastructure.

The two examples now have exact candidate C bodies in PAL/USA/JPN probes,
with all 27 compiled external references checked against their ROM targets.
They are not integrated and do not increase semantic coverage yet. The data
review is recorded in [DATA_CARVE.md](DATA_CARVE.md): generated ADS ownership
covers most initialized data, while the conservative reviewed typed lower bound
is 2,068 bytes (about 0.53%). Its next three typed-data targets total 256 bytes.
