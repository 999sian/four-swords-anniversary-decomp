#!/usr/bin/env python3
"""Add the declarations an `asm` block's `bl <sym>` needs, from dsd's symbol table.

An asm transcription calls its callees by name, and mwcc's assembler resolves a `bl` target
only if a declaration is visible in the translation unit. The generator picks names out of
dsd/arm9/symbols.txt, so a hand-edit of the source is needed per call site — which is both
tedious and a silent whole-TU failure when missed ("undefined label", and every MATCH row in
that unit reports COMPILE FAIL).

This reads the decls a TU already has, compiles it, and adds exactly the missing ones.

usage: python3 tools/asm_fix_decls.py SRC.cpp SRC.cpp ...
"""
import argparse
import re
import shutil
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from codegen_matrix import compile_obj, ensure_ccbin, source_include_flags  # noqa: E402

VERSION = 'dsi/1.2p1'
BASE = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
        '-Cpp_exceptions off -ipa file')

# dsd symbol name -> (return type, parameter list). The signature only has to be
# arity-correct for the assembler; the call is by name in the asm block either way.
RET = {'void': 'void'}


def sym_kind(name):
    """A plausible C declaration for a dsd function symbol."""
    return f'extern "C" void {name}(...);'


def already_declared(text, name):
    return re.search(rf'\b{re.escape(name)}\s*\(', text) is not None


def insert_after_includes(lines, decls):
    idx = [i for i, l in enumerate(lines) if l.startswith('#include')]
    at = (max(idx) + 1) if idx else 0
    return lines[:at] + decls + lines[at:]


def fix(path, apply=True, rounds=60):
    text = path.read_text()
    added = []
    with tempfile.TemporaryDirectory() as td:
        work = Path(td) / 'u'
        work.mkdir()
        (work / 'src').mkdir()
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, work / 'src' / f.name)

        def build(t):
            for f in path.parent.glob('*'):
                if f.is_file():
                    shutil.copy(f, work / f.name)
            (work / path.name).write_text(t)
            return compile_obj(VERSION, work / path.name,
                               f'{BASE} -i {work} -i {work}/src {source_include_flags()}',
                               work / 'o.o', work)

        for _ in range(rounds):
            ok, msg = build(text)
            if ok:
                break
            missing = []
            # mwcc wraps long messages, even mid-name, continuing with a fresh `file:N: ` prefix.
            joined = re.sub(r"\n\S+:\d+: ", "", msg)
            for name in re.findall(r"undefined label\s*'([^'\s]+)'", joined):
                if name not in missing and not already_declared(text, name):
                    missing.append(name)
            if not missing:
                # Nothing more this tool can add. Persist what it did add: a partial fix
                # is still progress, and discarding it while printing "declared ..." made
                # the caller believe the file had been changed.
                if added and apply:
                    path.write_text(text)
                return added, msg
            lines = text.splitlines()
            if not any(l.strip() == '#define EXTERN_C_DECL extern "C"' for l in lines):
                head = 0
                while head < len(lines) and (lines[head].startswith('//')
                                              or not lines[head].strip()):
                    head += 1
                lines.insert(head, '#define EXTERN_C_DECL extern "C"\n')
            decls = [''] + [sym_kind(n) for n in missing]
            lines = insert_after_includes(lines, decls)
            text = '\n'.join(lines) + '\n'
            added.extend(missing)
        else:
            if added and apply:
                path.write_text(text)
            return added, msg
    if added and apply:
        path.write_text(text)
    return added, None


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('src', nargs='+')
    args = ap.parse_args()
    ensure_ccbin()
    for rel in args.src:
        p = ROOT / rel if not Path(rel).is_absolute() else Path(rel)
        added, msg = fix(p, apply=not args.dry_run)
        if added:
            print(f'{rel}: declared {", ".join(added)}'
                  f'{" (dry run)" if args.dry_run else ""}')
        else:
            first = (msg or '').splitlines()[:1]
            print(f'{rel}: nothing to declare'
                  + (f' — {first[0]}' if first and first[0] else ''))


if __name__ == '__main__':
    main()