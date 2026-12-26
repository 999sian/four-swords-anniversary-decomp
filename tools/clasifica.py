#!/usr/bin/env python3
"""Group open decompdecomp functions by unit. Report offsets are hints, not proof of C matches."""
import argparse
import json
import sqlite3
from contextlib import closing
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def classify(rows, offsets):
    groups = {}
    for unit, name, size, attempts in rows:
        groups.setdefault(unit, []).append((name, size, attempts))
    for unit, functions in groups.items():
        ends = {offsets[unit, name] + size: name for name, size, _ in functions
                if (unit, name) in offsets}
        print(f'{unit}: {"review together" if len(functions) > 1 else "single"}')
        for name, size, attempts in functions:
            previous = ends.get(offsets.get((unit, name)))
            hint = f'  check boundary after {previous}' if previous and size <= 8 else ''
            print(f'  {name}: {size} bytes, {attempts} attempts{hint}')
    print(f'{len(rows)} open functions in {len(groups)} units')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--db', type=Path, default=ROOT.parent / '.decomp/decomp.db')
    p.add_argument('--report', type=Path, default=ROOT / '.decomp-wtf/report.json')
    args = p.parse_args()
    with closing(sqlite3.connect(args.db.resolve().as_uri() + '?mode=ro', uri=True)) as db:
        project = db.execute("SELECT id FROM projects WHERE slug='four-swords'").fetchone()
        if not project:
            p.error('four-swords not registered')
        rows = db.execute("SELECT unit,name,size,attempts FROM functions "
                          "WHERE project_id=? AND status='open' ORDER BY unit,id", project).fetchall()
    offsets = {}
    if args.report.exists():
        wanted = {(unit, name): size for unit, name, size, _ in rows}
        for unit in json.loads(args.report.read_text())['units']:
            for fn in unit.get('functions', []):
                key = unit['name'], fn['name']
                if key in wanted and 'address' in fn and int(fn['size']) == wanted[key]:
                    offsets[key] = int(fn['address'])
    classify(rows, offsets)


if __name__ == '__main__':
    main()
