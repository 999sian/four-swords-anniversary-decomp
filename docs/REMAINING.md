# Remaining work

Snapshot: 2026-10-10 (`python3 tools/audit_public.py --summary-only`).

ARM9 remains incomplete: PAL has 4,943/5,392 semantic functions (91.67%) and 647,400/802,994
function bytes (80.62%); USA is 91.79% / 80.78%, JPN 91.77% / 80.75%. PAL still classifies
316 functions as asm, 33 as inline asm, 23 fallback, 71 untracked and 6 unknown. Full-image
`make link-src` is byte-identical in PAL, USA and JPN, but that proves matching, not semantic C.

ARM7: 839/945 registered native functions, 115,836 native bytes.
ARM7i: 1,429/1,543 native functions, 206,568/291,862 inventory bytes (70.78%). Remaining rows
that workers recognised as wpa_supplicant/AES/RC4 code were skipped (`build/agents/SKIP.tsv`);
earlier conversions in the same network cluster have not been re-reviewed against that rule.
ARM9i: 138 native functions, 17,412/18,324 image bytes (95.02%); 912 image bytes remain:
one 684-byte function, SVC stubs, function-pointer tables, HMAC key data and zero/padding regions.
ARM7, ARM7i and ARM9i remain partial native reconstructions despite byte-identical full-image
links. Secure-area code and data are also unfinished.

`make verify`, all ARM9 `make link-src` regions, ARM7 `a7check.sh`, ARM7i full-image/autoload
proofs, ARM9i regional proofs, `tools/test_arm7_native.py`, `tools/test_arm7i_inventory.py` and
`tools/test_audit_public.py` passed in this snapshot. `python3 tools/audit_public.py --check`
remains expected to fail while assembly and unmodeled areas remain.

The ARM9 coverage report measures linker extents, not how much behavior has been reconstructed as
readable C/C++. A source-swap pass proves object/image equality, not semantic completeness. `.s`
transcriptions and top-level `asm` remain assembly even when byte-identical.

Useful checks:
- `python3 tools/audit_public.py --summary-only` — current semantic/native counts.
- `python3 tools/coverage_report.py` — per-unit source class and linker extents.
- `python3 tools/coverage_report.py --check-links --summary-only` — modeled-unit source-swap status.
- `python3 tools/verify_matches.py --region <region>` — function-ledger match claims.
- `build/agents/a7check.sh` — ARM7 complete image.
- `make arm9i-source REGION=<region>` and the ARM7i full-image/autoload gates in
  `build/agents/BRIEF_ARM7I.md` — DSi modules.

The historical boundary investigation is in
[`archive/REMAINING_2026-10-02.md`](archive/REMAINING_2026-10-02.md); its counts are not current.
