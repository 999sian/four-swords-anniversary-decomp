#!/usr/bin/env python3
"""Minimal client for the project's headless Ghidra MCP servers (docs/WORKFLOW.md, Ghidra for agents).

  MCP_URL unset                     GhidrAssistMCP on :8080 over the read-only ghidra/k4s, started by
                                    analyzeHeadless <projdir> <proj> -process <file> \
                                      -postScript GAMCPStartServerScript.java wait=true port=8080
  MCP_URL=http://127.0.0.1:8000/mcp pyghidra-mcp over ghidra/k4s_llm (dsd + ledger names applied by
                                    tools/ghidra_sync.py), started by tools/ghidra_mcp_serve.sh

usage:
  python3 tools/mcp.py list                       # tool names
  python3 tools/mcp.py call <tool> '<json-args>'  # invoke a tool
"""
import json
import os
import sys
import urllib.request

# MCP_URL=http://localhost:8081/mcp selects another GhidrAssistMCP server (e.g. the ARM7 project)
URL = os.environ.get('MCP_URL', 'http://localhost:8080/mcp')
_id = [0]


_session = [None]


def rpc(method, params=None, notify=False):
    _id[0] += 1
    body = {'jsonrpc': '2.0', 'method': method}
    if not notify:
        body['id'] = _id[0]
    if params is not None:
        body['params'] = params
    headers = {'Content-Type': 'application/json',
               'Accept': 'application/json, text/event-stream'}
    if _session[0]:
        headers['Mcp-Session-Id'] = _session[0]
    req = urllib.request.Request(URL, data=json.dumps(body).encode(), headers=headers, method='POST')
    with urllib.request.urlopen(req, timeout=600) as r:
        raw = r.read().decode()
        _session[0] = r.headers.get('Mcp-Session-Id') or _session[0]
    for line in raw.splitlines():  # streamable transport answers as SSE
        if line.startswith('data:'):
            raw = line[5:].strip()
    return None if notify else json.loads(raw)


def emit(res):
    for c in res.get('content', []):
        print(c.get('text', c))
    if res.get('isError'):
        sys.exit(1)


def call(name, args):
    """The server runs tools asynchronously; poll until the task result lands."""
    import time
    res = rpc('tools/call', {'name': name, 'arguments': args})['result']
    task = next((line.split(':', 1)[1].strip() for c in res.get('content', [])
                 for line in c.get('text', '').splitlines() if line.startswith('Task ID:')), None)
    if task is None:
        emit(res)
        return
    for _ in range(150):
        time.sleep(2)
        out = rpc('tools/call', {'name': 'get_task_status', 'arguments': {'task_id': task}})['result']
        text = '\n'.join(c.get('text', '') for c in out.get('content', []))
        if not any(s in text for s in ('RUNNING', 'PENDING', 'QUEUED')):
            print(text)
            return
    print('task still running:', task)


def main():
    rpc('initialize', {'protocolVersion': '2025-06-18', 'capabilities': {},
                       'clientInfo': {'name': 'omp', 'version': '1'}})
    rpc('notifications/initialized', {}, notify=True)
    if sys.argv[1] == 'list':
        for t in rpc('tools/list')['result']['tools']:
            print(f"{t['name']:<28} {(t.get('description') or '').splitlines()[0][:80]}")
    else:
        call(sys.argv[2], json.loads(sys.argv[3]) if len(sys.argv) > 3 else {})


if __name__ == '__main__':
    main()
