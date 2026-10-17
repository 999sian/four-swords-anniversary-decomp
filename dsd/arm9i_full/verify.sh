#!/bin/bash
# Delink + relink + `dsd check modules` for the ARM9i module parsed by dsd (dsd/arm9i_full).
# Mirrors Makefile's verify-arm9i (which stays the opaque-blob gate).  Run from the repo root.
set -euo pipefail
cd "$(dirname "$0")/../.."
DSD=${DSD:-$HOME/Documents/decomp-tools/ds-decomp/target/release-fast/dsd}
CFG=dsd/arm9i_full/config.yaml
ROM=extract_twl/arm9i_autoload0_021870C0.bin
B=build/arm9i_full
make -s wire >/dev/null
rm -rf $B/delinks $B/verify; mkdir -p $B $B/verify/build
$DSD delink -c $CFG 2>&1 | grep -v -e 'WARN.*No module for relocation' -e 'Loading ROM' || true
$DSD lcf -c $CFG >/dev/null
DELINKED=$(find $B/delinks -name '*.o' | sort)
# mwldarm drops a module's sections unless -main is inside it; _arm9i_start is the local label.
( cd /tmp/k4s-mk && /tmp/ccbin/wibo /tmp/ccbin/mwccarm/dsi/1.2p1/mwldarm.exe -main _arm9i_start \
    -o $B/verify/arm9i.elf $B/arm9.lcf $DELINKED 2>&1 \
  | grep -v -e 'Usage Warning' -e "Environment variable 'MW" ) || true
cmp $B/verify/build/autoload_0.bin $ROM \
  && echo "verify-arm9i-full: relink of the dsd-parsed ARM9i unit is byte-identical to $ROM"
sed -e 's#^\(    object: \).*#\1../../../'$B'/verify/build/autoload_0.bin#' \
    -e 's#^\(    \(delinks\|symbols\|relocations\): \).*#\1../../../dsd/arm9i_full/autoload_0/#' \
    -e 's#^\(  \(delinks\|symbols\|relocations\): \).*#\1../../../dsd/arm9i_full/#' \
    -e 's#^\(  object: \).*#\1../../../extract_twl/arm9i_full/carrier_code.bin#' \
    $CFG > $B/verify/config.yaml
$DSD check modules -c $B/verify/config.yaml --fail 2>&1 | grep -v 'Loading ROM'
echo "functions: $(grep -c 'kind:function' dsd/arm9i_full/autoload_0/symbols.txt)"
