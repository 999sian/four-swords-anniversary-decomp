#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
TOOLS="$ROOT/build/tools"
DSD_SRC="$TOOLS/ds-decomp-src"
DSD_LINK="$TOOLS/ds-decomp/target/release-fast/dsd"
DS_ROM_SRC="$TOOLS/ds-rom"
DSD_PATCH="$ROOT/tools/patches/dsd-local.patch"
DS_ROM_PATCH="$ROOT/tools/patches/ds-rom-local.patch"
DSD_COMMIT="$(tr -d '[:space:]' < "$ROOT/tools/patches/dsd-base-commit.txt")"
DS_ROM_COMMIT="$(tr -d '[:space:]' < "$ROOT/tools/patches/ds-rom-base-commit.txt")"
WIBO_VERSION="1.2.0"
WIBO_RELEASE="https://github.com/decompals/wibo/releases/download/$WIBO_VERSION"
DSD_URL="https://github.com/AetiasHax/ds-decomp.git"
DS_ROM_URL="https://github.com/AetiasHax/ds-rom.git"
PYTHON="${PYTHON:-python3}"

fail() { printf 'setup: ERROR: %s\n' "$*" >&2; exit 1; }
need() { command -v "$1" >/dev/null 2>&1 || fail "missing $1; install the build prerequisite and retry"; }

for cmd in "$PYTHON" git cargo rustc; do need "$cmd"; done
"$PYTHON" -c 'import sys; sys.version_info >= (3, 10) or sys.exit("Python 3.10 or newer is required")' \
  || fail "Python 3.10 or newer is required"
mkdir -p "$TOOLS" "$ROOT/build"

case "$(uname -s):$(uname -m)" in
  Linux:x86_64|Linux:amd64)
    WIBO_ASSET=wibo-i686
    WIBO_SHA256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
    ;;
  Darwin:*)
    WIBO_ASSET=wibo-macos
    WIBO_SHA256=2b3000ef6a7a490c24ccd71967735ae0005e218922e51806cca1b8d77fd3cf7c
    ;;
  *)
    fail "wibo release binaries support Linux x86-64/WSL and macOS; host is $(uname -s) $(uname -m)"
    ;;
esac

checkout() {
  local dir="$1" url="$2" commit="$3" actual
  if [[ ! -d "$dir/.git" ]]; then
    [[ ! -e "$dir" ]] || fail "$dir exists but is not a Git checkout; move it aside and retry"
    mkdir -p "$(dirname "$dir")"
    git init -q "$dir"
    git -C "$dir" remote add origin "$url"
  fi
  actual="$(git -C "$dir" remote get-url origin)"
  [[ "$actual" == "$url" ]] || fail "$dir has unexpected origin $actual (expected $url)"
  if ! git -C "$dir" cat-file -e "$commit^{commit}" 2>/dev/null; then
    git -C "$dir" fetch -q --depth=1 origin "$commit"
  fi
  if [[ "$(git -C "$dir" rev-parse HEAD 2>/dev/null || true)" != "$commit" ]]; then
    [[ -z "$(git -C "$dir" status --porcelain --untracked-files=all)" ]] \
      || fail "$dir has local changes; refusing to reset it"
    git -C "$dir" checkout -q --detach "$commit"
  fi
}

checkout "$DSD_SRC" "$DSD_URL" "$DSD_COMMIT"
checkout "$DS_ROM_SRC" "$DS_ROM_URL" "$DS_ROM_COMMIT"

apply_patch() {
  local repo="$1" commit="$2" patch="$3" name="$4" diff_file
  if git -C "$repo" apply --reverse --check "$patch" >/dev/null 2>&1; then
    diff_file="$(mktemp "$ROOT/build/${name}-patch-check.XXXXXX")"
    git -C "$repo" diff --binary "$commit" > "$diff_file"
    if ! cmp -s "$patch" "$diff_file"; then
      rm -f "$diff_file"
      fail "$repo contains changes beyond $name-local.patch"
    fi
    rm -f "$diff_file"
  else
    [[ -z "$(git -C "$repo" status --porcelain --untracked-files=all)" ]] \
      || fail "$repo is dirty and does not match the pinned $name patch"
    git -C "$repo" apply --check "$patch"
    git -C "$repo" apply "$patch"
  fi
}

apply_patch "$DS_ROM_SRC" "$DS_ROM_COMMIT" "$DS_ROM_PATCH" ds-rom
apply_patch "$DSD_SRC" "$DSD_COMMIT" "$DSD_PATCH" dsd

  "$PYTHON" -m venv "$ROOT/build/venv"
  "$ROOT/build/venv/bin/python" -m pip install --disable-pip-version-check -r "$ROOT/requirements.txt"
  PATH="$ROOT/build/venv/bin:$PATH"
  export PATH
  (
    cd "$DSD_SRC"
    cargo build --locked --profile release-fast
  )
  mkdir -p "$(dirname "$DSD_LINK")" "$ROOT/tools/bin"
  [[ ! -e "$DSD_LINK" || -L "$DSD_LINK" ]] || fail "$DSD_LINK exists and is not a symlink"
  ln -sfn "$DSD_SRC/target/release-fast/dsd" "$DSD_LINK"
  WIBO_URL="$WIBO_RELEASE/$WIBO_ASSET"
  WIBO_DOWNLOAD="$TOOLS/$WIBO_ASSET"
  "$PYTHON" -c '
import hashlib, os, sys, urllib.request

url, path, expected = sys.argv[1:]
digest = hashlib.sha256()
with urllib.request.urlopen(url) as source, open(path, "wb") as output:
    while chunk := source.read(1024 * 1024):
        digest.update(chunk)
        output.write(chunk)
if digest.hexdigest() != expected:
    os.remove(path)
    raise SystemExit(f"SHA-256 mismatch for {url}")
' "$WIBO_URL" "$WIBO_DOWNLOAD" "$WIBO_SHA256"
  install -m 0755 "$WIBO_DOWNLOAD" "$ROOT/tools/bin/wibo"
  "$DSD_LINK" --help >/dev/null
  test -x "$ROOT/tools/bin/wibo" || fail "wibo download did not produce an executable"
  printf 'setup: ready\n  dsd: %s\n  wibo: %s (%s, sha256 %s)\n  Python environment: %s\n' \
    "$DSD_LINK" "$ROOT/tools/bin/wibo" "$WIBO_VERSION" "$WIBO_SHA256" "$ROOT/build/venv/bin/python"
  printf 'setup: CodeWarrior is proprietary and must be supplied under tools/bin/mwccarm/dsi/1.2p1/.\n'
	printf 'setup: CodeWarrior is proprietary and must be supplied under tools/bin/mwccarm/dsi/1.2p1/.\n'
