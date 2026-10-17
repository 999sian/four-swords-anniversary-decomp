#!/usr/bin/env python3
"""Synchronous stdio MCP bridge for GhidrAssistMCP (:8080).

Exposes all 40+ GhidrAssist tools (structs, types, classes, stack layout, etc.)
to standard MCP clients by automatically resolving asynchronous task polling.
"""
import json
import os
import sys
import time
import urllib.request

URL = os.environ.get('GHIDRASSIST_URL', 'http://127.0.0.1:8080/mcp')
_session = [None]
_backend_initialized = [False]
_req_id = [0]


def rpc(method, params=None, notify=False):
    _req_id[0] += 1
    body = {'jsonrpc': '2.0', 'method': method}
    if not notify:
        body['id'] = _req_id[0]
    if params is not None:
        body['params'] = params
    headers = {'Content-Type': 'application/json', 'Accept': 'application/json, text/event-stream'}
    if _session[0]:
        headers['Mcp-Session-Id'] = _session[0]
    req = urllib.request.Request(URL, data=json.dumps(body).encode(), headers=headers, method='POST')
    with urllib.request.urlopen(req, timeout=300) as r:
        raw = r.read().decode()
        _session[0] = r.headers.get('Mcp-Session-Id') or _session[0]
    for line in raw.splitlines():
        if line.startswith('data:'):
            raw = line[5:].strip()
    return None if notify else json.loads(raw)


def ensure_backend_init():
    if not _backend_initialized[0]:
        try:
            rpc('initialize', {'protocolVersion': '2025-06-18', 'capabilities': {},
                               'clientInfo': {'name': 'ghidra-bridge', 'version': '1.0'}})
            _backend_initialized[0] = True
        except Exception as e:
            sys.stderr.write(f"Bridge init error: {e}\n")


def call_tool(name, args):
    ensure_backend_init()
    res = rpc('tools/call', {'name': name, 'arguments': args}).get('result', {})
    task = next((line.split(':', 1)[1].strip() for c in res.get('content', [])
                 for line in c.get('text', '').splitlines() if line.startswith('Task ID:')), None)
    if task is None:
        return res
    for _ in range(120):
        time.sleep(1)
        out = rpc('tools/call', {'name': 'get_task_status', 'arguments': {'task_id': task}}).get('result', {})
        text = '\n'.join(c.get('text', '') for c in out.get('content', []))
        if not any(s in text for s in ('RUNNING', 'PENDING', 'QUEUED')):
            return out
    return {'content': [{'type': 'text', 'text': f'Error: task {task} timed out'}], 'isError': True}


def main():
    # ponytail: expose only complementary tools missing from pyghidra-mcp to prevent schema bloat
    EXPOSE_TOOLS = {'struct', 'classes', 'types', 'get_function_stack_layout', 'get_basic_blocks'}
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            msg = json.loads(line)
        except Exception:
            continue
        method = msg.get('method')
        msg_id = msg.get('id')

        if method == 'initialize':
            ensure_backend_init()
            resp = {
                'jsonrpc': '2.0',
                'id': msg_id,
                'result': {
                    'protocolVersion': '2024-11-05',
                    'serverInfo': {'name': 'ghidra-assist-bridge', 'version': '1.0.0'},
                    'capabilities': {'tools': {}}
                }
            }
        elif method == 'notifications/initialized':
            continue
        elif method == 'ping':
            resp = {'jsonrpc': '2.0', 'id': msg_id, 'result': {}}
        elif method == 'tools/list':
            ensure_backend_init()
            backend_res = rpc('tools/list', msg.get('params')).get('result', {})
            tools = [t for t in backend_res.get('tools', []) if t['name'] in EXPOSE_TOOLS]
            resp = {'jsonrpc': '2.0', 'id': msg_id, 'result': {'tools': tools}}
        elif method == 'tools/call':
            params = msg.get('params', {})
            tool_name = params.get('name')
            tool_args = params.get('arguments', {})
            try:
                result = call_tool(tool_name, tool_args)
                resp = {'jsonrpc': '2.0', 'id': msg_id, 'result': result}
            except Exception as e:
                resp = {'jsonrpc': '2.0', 'id': msg_id, 'result': {
                    'content': [{'type': 'text', 'text': f'Bridge error: {e}'}], 'isError': True
                }}
        else:
            if msg_id is not None:
                resp = {'jsonrpc': '2.0', 'id': msg_id, 'error': {'code': -32601, 'message': 'Method not found'}}
            else:
                continue

        sys.stdout.write(json.dumps(resp) + '\n')
        sys.stdout.flush()


if __name__ == '__main__':
    main()
