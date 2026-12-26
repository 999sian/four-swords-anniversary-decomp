#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
cd "$ROOT"
MAKE_CMD="${MAKE:-make}"
ROM_PAL="${ROM_PAL:-Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds}"
ROM_USA="${ROM_USA:-Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds}"
ROM_JPN="${ROM_JPN:-00000001.nds}"
ROM_ARGS=("ROM_PAL=$ROM_PAL" "ROM_USA=$ROM_USA" "ROM_JPN=$ROM_JPN")
PASS=()
FAIL=()
SKIP=()

run_step() {
  local label="$1"
  shift
  printf '\n==> %s\n' "$label"
  if "$@"; then
    PASS+=("$label")
    printf 'PASS: %s\n' "$label"
  else
    FAIL+=("$label")
    printf 'FAIL: %s\n' "$label" >&2
  fi
}

check_generated_hashes() {
    local kind digest path count=0
    while read -r kind digest path; do
        [[ "$kind" == "sha256" ]] || continue
        count=$((count + 1))
        if [[ ! "$digest" =~ ^[0-9a-f]{64}$ ]]; then
            printf 'invalid generated asset hash: %s\n' "$path" >&2
            return 1
        fi
        if [[ ! -f "$path" ]] || ! printf '%s  %s\n' "$digest" "$path" | sha256sum --check --status; then
            printf 'generated asset checksum mismatch: %s (tools/generated_units.txt)\n' "$path" >&2
            return 1
        fi
    done < tools/generated_units.txt
    if ((count == 0)); then
        printf 'no generated asset hashes in tools/generated_units.txt\n' >&2
        return 1
    fi
}


run_step doctor "$MAKE_CMD" doctor

missing_roms=()
for region_file in "$ROM_PAL" "$ROM_USA" "$ROM_JPN"; do
  [[ -f "$region_file" ]] || missing_roms+=("$region_file")
done
if ((${#missing_roms[@]} == 0)); then
  run_step assets "$MAKE_CMD" "${ROM_ARGS[@]}" assets
    run_step "generated asset hashes" check_generated_hashes
else
  SKIP+=(assets)
  printf '\nSKIP: assets (missing ROMs: %s)\n' "${missing_roms[*]}"
fi

run_step "mixed BSS ownership" python3 tools/test_mixed_bss.py
run_step "source layout ownership" python3 tools/test_source_layout.py
run_step "ARM7/ARM7i/ARM9i native ownership" python3 tools/test_arm7_native.py
run_step "source audit regression" python3 tools/test_audit_public.py
run_step "secure-area source ownership" python3 tools/test_secure_area_source.py

for region in pal usa jpn; do
  run_step "verify REGION=$region" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=$region" verify
  run_step "link-src REGION=$region" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=$region" link-src
  run_step "claims REGION=$region" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=$region" claims
done

run_step "semantic data claims" python3 tools/verify_data.py

if ((${#missing_roms[@]} == 0)); then
  run_step "rom-rebuild REGION=pal" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=pal" "ROM_ORIG=$ROM_PAL" rom-rebuild
  run_step "rom-rebuild REGION=usa" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=usa" "ROM_ORIG=$ROM_USA" rom-rebuild
  run_step "rom-rebuild REGION=jpn" "$MAKE_CMD" "${ROM_ARGS[@]}" "REGION=jpn" "ROM_ORIG=$ROM_JPN" rom-rebuild
else
  for region in pal usa jpn; do
    SKIP+=("rom-rebuild REGION=$region")
    printf 'SKIP: rom-rebuild REGION=%s (missing ROMs: %s)\n' "$region" "${missing_roms[*]}"
  done
fi

printf '\nCI summary: %d passed, %d failed, %d skipped\n' "${#PASS[@]}" "${#FAIL[@]}" "${#SKIP[@]}"
for label in "${FAIL[@]}"; do printf '  FAIL %s\n' "$label"; done
for label in "${SKIP[@]}"; do printf '  SKIP %s\n' "$label"; done
((${#FAIL[@]} == 0))
