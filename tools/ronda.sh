#!/usr/bin/env bash
set -euo pipefail

usage() {
    cat <<'EOF'
Usage: tools/ronda.sh [--quick] [--keep] [--] [PATCH ...]
Apply trusted git diffs in order to a private copy of the current working files.
Default: require all three ROMs (ROM_PAL, ROM_USA, ROM_JPN or repo defaults),
run repository CI including generated hashes and ROM comparisons, compile all
registered objects and compare rebuilt SHA-256s. Requires the setup toolchain.
  --quick  Only check the generated sine table hash and compile its PAL unit
           (requires the existing extract/arm9/arm9.bin and compiler).
  --keep   Retain the private tree, including local game data, even on failure.
EOF
}

quick=0 keep=0
while (($#)); do
    case $1 in
        -h|--help) usage; exit 0 ;;
        --quick) quick=1 ;;
        --keep) keep=1 ;;
        --) shift; break ;;
        -*) usage >&2; exit 2 ;;
        *) break ;;
    esac
    shift
done

root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)
work=$(mktemp -d "${TMPDIR:-/tmp}/ronda.XXXXXXXX")
work=$(realpath "$work")
if ((keep)); then
    printf 'Private tree: %s\n' "$work"
else
    trap 'rm -rf -- "$work"' EXIT
fi
# Keep compiler wiring, generated assets and objects out of the live checkout.
export TMPDIR="$work/tmp" K4SCRATCH="$work/build/scratch"
mkdir "$TMPDIR"
unset MAKEFLAGS MAKEOVERRIDES SWAP CLAIM_TSV GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE
export PATH="$root/build/venv/bin:$PATH"
export GIT_CEILING_DIRECTORIES="${work%/*}"
cp -a --reflink=auto "$root"/{Makefile,requirements.txt,src,dsd,docs,tools,README.md,CONTRIBUTING.md,objdiff.json} "$work/"
for patch in "$@"; do
    printf 'Applying %s\n' "$patch"
    git -C "$work" apply - < "$patch"
done
cd "$work"

if ((quick)); then
    mkdir -p extract/arm9
    cp "$root/extract/arm9/arm9.bin" extract/arm9/
    python3 tools/gen_fx_sincos.py
    awk '$1 == "sha256" && $3 == "src/data/generated/fx_sincos.inc" {print $2 "  " $3}' \
        tools/generated_units.txt | sha256sum --check --strict
    make REGION=pal build/src/data/fx_sincos.o
    echo 'Quick check only: PAL sine table compiled; regional ROMs not verified.'
    exit 0
fi

export DSD=${DSD:-$root/build/tools/ds-decomp/target/release-fast/dsd}
[[ $DSD == /* ]] || DSD=$root/$DSD
ROM_PAL=${ROM_PAL:-Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds}
ROM_USA=${ROM_USA:-Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds}
ROM_JPN=${ROM_JPN:-00000001.nds}
for region in pal usa jpn; do
    var=ROM_${region^^}
    orig=${!var}
    [[ $orig == /* ]] || orig=$root/$orig
    cp --reflink=auto -- "$orig" "$region.nds"
    export "$var=$region.nds"
done

bash tools/ci_check.sh
for region in pal usa jpn; do
    make REGION="$region" objs
    build=build
    [[ $region == pal ]] || build+="/$region"
    digest=$(sha256sum "$region.nds")
    printf '%s  %s\n' "${digest%% *}" "$build/rom/four_swords.nds" | sha256sum --check --strict
done
