#!/usr/bin/env bash
# Resync ghidra/k4s_llm without manual lock conflicts:
# Stops the port 8000 MCP server, runs ghidra_sync.py, and restarts the server.
set -euo pipefail
cd "$(dirname "$0")/.."

echo "==> Stopping pyghidra-mcp on port 8000..."
pkill -f "pyghidra-mcp.*8000" 2>/dev/null || true
sleep 1

echo "==> Syncing dsd symbols and ledger names to Ghidra..."
tools/ghidra_sync.py
nohup tools/ghidra_mcp_serve.sh >/dev/null 2>&1 &
echo "==> Ghidra MCP server restarting in background on port 8000."
