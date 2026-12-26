#!/usr/bin/env python3
"""Inspect ARM objects with sai2fast/zword; no rebuild or persistent analysis store.

python tools/zword.py src/carve/g_02004800
python tools/zword.py src/carve/g_02004800.c --symbols HaltForever
python tools/zword.py src/carve/g_02004800 --base --symbols --limit 8

Install the official CLI from https://github.com/sai2fast/zword/releases on PATH
or set ZWORD to its executable. Object metadata is not a matching verdict.
"""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('unit', help='objdiff unit name, source path, or explicit .o file')
    parser.add_argument('--base', action='store_true', help='inspect compiled base instead of delinked target')
    parser.add_argument('--symbols', nargs='?', const='', metavar='QUERY', help='list ELF symbols, optionally filtering by name')
    parser.add_argument('--offset', type=int, default=0, help='first result (default: 0)')
    parser.add_argument('--limit', type=int, default=32, help='page size (default: 32)')
    args = parser.parse_args()
    engine = shutil.which(os.environ.get('ZWORD', 'zword'))
    if not engine:
        parser.error('install sai2fast/zword on PATH or set ZWORD to the CLI executable')
    path = Path(args.unit)
    if path.suffix == '.o':
        if args.base:
            parser.error('--base requires a unit or source, not an explicit object')
    else:
        units = json.loads((ROOT / 'objdiff.json').read_text())['units']
        matches = [u for u in units if str(path) in (u['name'], u.get('metadata', {}).get('source_path'))]
        if len(matches) != 1:
            parser.error(f'{len(matches)} matching units for {path}; specify an exact unit or .o path')
        key = 'base_path' if args.base else 'target_path'
        if not matches[0].get(key):
            parser.error(f'{path} has no {key} in objdiff.json')
        path = ROOT / matches[0][key]
    if not path.is_file():
        parser.error(f'missing object: {path}')
    page = ['--offset', str(args.offset), '--limit', str(args.limit)]
    if args.symbols is None:
        return subprocess.call([engine, 'inspect', path.resolve(), *page])
    with tempfile.TemporaryDirectory(prefix='zword-') as store:
        result = subprocess.run([engine, 'import', path.resolve(), '--store', store], stdout=subprocess.PIPE)
        if result.returncode:
            return result.returncode
        try:
            binary_id = json.loads(result.stdout)['binary_id']
        except (ValueError, TypeError, KeyError):
            parser.error(f'unexpected zword import response: {result.stdout[:500]!r}')
        query = ['--query', args.symbols] if args.symbols else []
        return subprocess.call([engine, 'symbols', binary_id, '--store', store, *query, *page])


if __name__ == '__main__':
    raise SystemExit(main())
