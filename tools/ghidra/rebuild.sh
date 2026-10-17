#!/bin/sh
# Recreate the Ghidra project from a clean import (run from the repo root, after `dsd init`).
# Language is ARMv5TE (ARM946E-S). Modes/sizes come from dsd/arm9/symbols.txt.
set -e
GHIDRA=${GHIDRA:-$HOME/.local/opt/ghidra_12.1.4_PUBLIC}
rm -rf ghidra/k4s.gpr ghidra/k4s.rep
mkdir -p ghidra
"$GHIDRA/support/analyzeHeadless" "$PWD/ghidra" k4s \
  -import extract/arm9/arm9.bin -processor ARM:LE:32:v5t -loader BinaryLoader \
  -loader-baseAddr 0x2004000 \
  -scriptPath "$PWD/tools/ghidra" \
  -preScript ApplyModes.java "$PWD/dsd/arm9/symbols.txt" \
  -postScript AddPlateComments.java
