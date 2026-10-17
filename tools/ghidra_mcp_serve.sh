#!/bin/sh
# Serve ghidra/k4s_llm (kept current by tools/ghidra_sync.py) to agents over MCP:
# pyghidra-mcp, streamable HTTP at http://127.0.0.1:8000/mcp (PORT=... to move it).
# Install once:  uv tool install --python 3.13 pyghidra-mcp==0.2.7 --with pyghidra==3.1.0
# Ghidra locks the project while this runs: stop it before tools/ghidra_sync.py, restart after.
cd "$(dirname "$0")/.." || exit 1
export GHIDRA_INSTALL_DIR="${GHIDRA_INSTALL_DIR:-$HOME/.local/opt/ghidra_12.1.4_PUBLIC}"
exec pyghidra-mcp --transport streamable-http --host 127.0.0.1 --port "${PORT:-8000}" \
    --project-path "$PWD/ghidra/k4s_llm.gpr" --no-symbols "$@"
