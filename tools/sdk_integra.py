#!/usr/bin/env python3
"""Find local ARM9 SDK reference units named by docs/SDK_FUNCTIONS.md.

List candidates by default. --patch writes an add-only Git patch for an isolated
K4SDK reference tree, never a game source or MATCH claim. Names alone aren't
proof. Review provenance, licensing, headers and code before applying, e.g.:

  python tools/sdk_integra.py --sdk /path/to/pokediamond --headers --patch sdk.patch
  git apply --check sdk.patch && git apply sdk.patch
  K4SDK=build/sdk-ref/local python tools/verify_sdk.py

Use --headers with a full checkout for the verifier's include paths. A partial
reference tree can leave rows skipped; inspect the verifier's coverage.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

DEST = Path('build/sdk-ref/local')


def addition(path, data):
    if not re.fullmatch(r'[a-zA-Z0-9_./+-]+', str(path)) or '..' in path.parts or path.is_absolute():
        raise ValueError(f'unsafe patch path: {path!r}')
    if b'\0' in data:
        raise ValueError(f'binary input for {path}')
    header = f'diff --git a/{path} b/{path}\nnew file mode 100644\n'
    if not data:
        return header.encode()
    lines = data.count(b'\n') + int(not data.endswith(b'\n'))
    header += f'--- /dev/null\n+++ b/{path}\n@@ -0,0 +1,{lines} @@\n'
    body = b'+' + data.removesuffix(b'\n').replace(b'\n', b'\n+') + b'\n'
    if not data.endswith(b'\n'):
        body += b'\\ No newline at end of file\n'
    return header.encode() + body


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--sdk', type=Path, help='local checkout or source directory (default: K4SDK or verify_sdk default)')
    parser.add_argument('--unit', action='append', help='restrict to a documented filename, e.g. CP_context.c (repeatable)')
    parser.add_argument('--patch', type=Path, help='new file for review; never applied automatically')
    parser.add_argument('--headers', action='store_true', help='include local .h/.inc files from verifier include roots')
    parser.add_argument('--self-check', action='store_true', help='check patch framing without SDK inputs')
    args = parser.parse_args()
    if args.self_check:
        assert addition(Path('x.c'), b'a\n\nb').endswith(b'@@ -0,0 +1,3 @@\n+a\n+\n+b\n\\ No newline at end of file\n')
        return

    import verify_sdk
    root = (args.sdk or verify_sdk.sdk_default('')).expanduser().resolve()
    if not root.is_dir():
        parser.error(f'no local sources at {root}; supply --sdk PATH or set K4SDK')
    rows = defaultdict(list)
    for row in verify_sdk.rows():
        rows[row['src']].append(row)
    wanted = set(args.unit or rows)
    if unknown := wanted - rows.keys():
        parser.error(f'no SDK proof rows for {sorted(unknown)}')

    lib = Path('arm9/lib')
    includes = [Path('include'), Path('include-mw')] + [lib / d / 'include' for d in ('NitroSDK', 'libnns', 'MSL_C', 'syscall')]
    checkout = (root / lib).is_dir()
    files = {}
    found = set()
    duplicates = set()
    for path in sorted(root.rglob('*')):
        if path.is_symlink() or not path.is_file():
            continue
        rel = path.relative_to(root)
        if path.name in wanted:
            if checkout and lib not in rel.parents:
                continue
            if path.name in found:
                duplicates.add(path.name)
            found.add(path.name)
            library = 'libnns' if path.name.startswith('NNS_') else 'NitroSDK'
            dest = lib / library / 'src' / path.name
            for row in rows[path.name]:
                print(f"{row['addr']:#010x}\t{row['name']}\t{path}")
        elif args.headers and path.suffix in ('.h', '.inc') and any(d in rel.parents for d in includes):
            dest = rel
        else:
            continue
        files[DEST / dest] = path
    if not found or (args.unit and wanted - found):
        parser.error(f'no local source for {sorted(wanted - found)} under {root}')
    print(f'{len(found)}/{len(wanted)} candidate units; {len(files) - len(found)} headers')
    if not args.patch:
        return
    if duplicates:
        parser.error(f'ambiguous units: {sorted(duplicates)}; narrow --sdk')
    if args.headers and len(files) == len(found):
        parser.error('no headers found; point --sdk at the checkout root')
    try:
        patch = b''.join(addition(dest, path.read_bytes()) for dest, path in files.items())
        with args.patch.open('xb') as out:
            out.write(patch)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    print(f'Wrote {args.patch} for review; not applied.')


if __name__ == '__main__':
    main()
