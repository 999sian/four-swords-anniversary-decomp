#!/usr/bin/env python3
"""Merge independent agent patches from one frozen directory into another tree.

  python3 tools/integrate_patch.py --baseline ../frozen --target . a.patch b.patch
  python3 tools/integrate_patch.py --baseline ../frozen --target . --check --mode full --audit --tests a.patch
  python3 tools/integrate_patch.py --baseline ../frozen --target . --mode fast --scoped batch1.patch batch2.patch

Use trusted patches only: checks execute the merged project's build and test code.
Fast links affected modules in PAL/USA/JPN once for the whole integrated batch
(ARM9 SWAP for individual units). --scoped first runs per-unit scoped_link checks
for each changed ARM9 unit in all regions. Full runs model verification, all source
links and claims in all three regions once per batch; any remaining image differences
fail the gate. None only checks the merge and registries. Audit and tests are opt-in
in all modes. No staging or committing.
Supply regular files with a/ and b/ prefixes; send renames as delete + add.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

import link_arm7
import source_layout

REGIONS = ('pal', 'usa', 'jpn')
NATIVE = ('arm7', 'arm7i', 'arm9i')
TESTS = ('mixed_bss', 'source_layout', 'arm7_native', 'arm7i_inventory', 'audit_public')


def git(root, *args, data=None):
    return subprocess.check_output(['git', *args], cwd=root, input=data)


def regular(root, path):
    file = root / path
    if file.resolve() != file or file.is_symlink() or (file.exists() and not file.is_file()):
        raise ValueError(f'not a regular project path: {file}')
    return file


def copy(source, destination):
    if source.exists():
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, destination)


def state(file):
    if file.exists():
        return file.read_bytes(), file.stat().st_mode & 0o100
    return None


def merge(path, ours, base, incoming):
    old, current, new = state(base), state(ours), state(incoming)
    if new == current or new == old:
        return
    if current == old:
        if new is None:
            ours.unlink()
        else:
            copy(incoming, ours)
        return
    if old is None:
        raise ValueError(f'add/add conflict: {path}')
    if current is None or new is None:
        raise ValueError(f'modify/delete conflict: {path}')

    # Independent registry additions often land at the same end-of-file line.
    # Keep both sets only for pure appends; validate symbols and extents below.
    if (path.match('dsd/*/native_functions.tsv') and current[0].startswith(old[0])
            and new[0].startswith(old[0]) and current[0].endswith(b'\n')):
        existing = set(current[0].splitlines())
        with ours.open('ab') as stream:
            for line in new[0][len(old[0]):].splitlines(keepends=True):
                if line.rstrip(b'\r\n') not in existing:
                    stream.write(line)
    else:
        result = subprocess.run(['git', 'merge-file', '--diff3', ours, base, incoming],
                                cwd=incoming.parent)
        if result.returncode:
            lines = [str(i) for i, line in enumerate(ours.read_bytes().splitlines(), 1)
                     if line.startswith(b'<<<<<<< ')]
            where = ' at merged lines ' + ', '.join(lines) if lines else ''
            raise ValueError(f'merge conflict: {path}{where}')
    if new[1] != old[1]:
        shutil.copymode(incoming, ours)


def merge_patches(tmp, baseline, target, patches):
    # Only copy the touched paths. Each incoming patch starts at the same base;
    # a/ is the original working tree and b/ accumulates successful merges.
    before, after = tmp / 'a', tmp / 'b'
    before.mkdir()
    after.mkdir()
    paths = set()
    for patch in patches:
        print(f'Merging {patch}', flush=True)
        data = patch.read_bytes()
        if re.search(rb'^(?:rename|copy) (?:from|to) ', data, re.M):
            raise ValueError('send renames/copies as ordinary file patches (--no-renames)')
        with tempfile.TemporaryDirectory(dir=tmp) as folder:
            work = Path(folder)
            stats = git(work, 'apply', '--numstat', '-z', data=data)
            touched = {Path(os.fsdecode(row.split(b'\t', 2)[2]))
                       for row in stats.split(b'\0') if row}
            if not touched:
                raise ValueError(f'empty patch: {patch}')
            for path in touched:
                if path.is_absolute() or '..' in path.parts or '.git' in path.parts:
                    raise ValueError(f'unsafe patch path: {path}')
                copy(regular(baseline, path), work / path)
                if path not in paths:
                    copy(regular(target, path), before / path)
                    copy(before / path, after / path)
            git(work, 'apply', '--whitespace=nowarn', data=data)
            for path in sorted(touched):
                merge(path, after / path, baseline / path, regular(work, path))
            paths.update(touched)
    result = subprocess.run(['git', 'diff', '--no-index', '--no-prefix', '--binary',
                             '--no-renames', 'a', 'b'], cwd=tmp, stdout=subprocess.PIPE)
    if result.returncode not in (0, 1):
        result.check_returncode()
    return paths, result.stdout


def check_registries(root, paths):
    for path in sorted(paths):
        if not (root / path).exists():
            continue
        try:
            if path == Path('dsd/arm9/source_layout.json'):
                seen = set()
                for row in source_layout.read_routes(root / path):
                    key = row['owner'], row['section']
                    if key in seen:
                        raise ValueError(f'duplicate physical route {key}')
                    seen.add(key)
            elif path.parent.name in NATIVE and path.parent.parent == Path('dsd'):
                module = path.parent.name
                if path.name == 'native_functions.tsv':
                    link_arm7.native_functions(root, module=module)
                elif path.name == 'native_profiles.tsv':
                    link_arm7.native_source_profiles(root, module)
                elif path.name == 'externals.tsv':
                    for region in REGIONS:
                        link_arm7.module_externals(module, region, root)
        except (ValueError, TypeError, KeyError, AttributeError) as error:
            raise ValueError(f'registry conflict: {path}: {error}') from error


def commands(root, paths, args):
    full = args.mode == 'full'
    modules = set(NATIVE) if full else set()
    model = full
    units, claims = [], []
    for path in sorted(paths):
        if path.parts[0] in ('src', 'dsd'):
            if len(path.parts) > 1 and path.parts[1] in NATIVE:
                modules.add(path.parts[1])
            elif (path.parts[0] == 'src' and path.suffix in ('.c', '.cpp', '.s')
                  and (root / path).is_file() and re.fullmatch(r'[\w./+-]+', str(path))):
                units.append(str(path))
            else:
                model = True  # Shared header, deleted unit or layout change.
        elif path.match('docs/decomp/*.tsv') and (root / path).is_file() and args.mode == 'fast':
            from verify_matches import is_claim_file
            if is_claim_file(path):
                claims.append(str(path))
    if args.mode != 'none':
        for region in REGIONS:
            if args.scoped:
                for unit in units:
                    yield [sys.executable, 'tools/scoped_link.py', unit, '--region', region]
            build = 'build' if region == 'pal' else f'build/{region}'
            targets = []
            if modules:
                # Force fresh native proofs even in a copy with cached artifacts.
                targets += ['-W', 'tools/link_arm7.py']
            if 'arm7' in modules:
                targets.append('arm7-source')
            if 'arm7i' in modules:
                targets += [f'{build}/arm7i/arm7i_autoload{suffix}.bin'
                            for suffix in ('0_03040000', '1_02F88000')]
            if 'arm9i' in modules:
                targets.append('arm9i-source')
            if model:
                targets += ['verify', 'link-src']
            elif units:
                targets += ['link-src', 'SWAP=' + ' '.join(units)]
            if targets:
                yield ['make', '-k', 'REGION=' + region, *targets]
            if full or claims:
                yield [sys.executable, 'tools/verify_matches.py', '--region', region, *claims]
    if args.audit:
        yield [sys.executable, 'tools/audit_public.py', '--summary-only']
    if args.tests:
        for name in TESTS:
            yield [sys.executable, f'tools/test_{name}.py']


def verify(tmp, baseline, target, paths, delta, args):
    checks = list(commands(tmp / 'b', paths, args))
    if not checks:
        print('Merge checks only; no regional, audit or test checks selected.')
        # Profile validation also needs sources outside the patch.
        if not any(p.name == 'native_profiles.tsv' for p in paths):
            check_registries(tmp / 'b', paths)
            return
    # Do not run builds in either input tree or reuse a linked worktree's .git.
    root = shutil.copytree(target, tmp / 'candidate', symlinks=True,
                           ignore=shutil.ignore_patterns('.git', '__pycache__'))
    for item in root.rglob('*'):
        if item.is_symlink() and item.resolve().is_relative_to(baseline):
            raise ValueError(f'candidate links into frozen baseline: {item.relative_to(root)}')
    git(root, 'init', '-q')
    if delta:
        git(root, 'apply', '--whitespace=nowarn', data=delta)
    check_registries(root, paths)
    if args.audit:
        # audit_public inventories git ls-files. Include new sources in a disposable
        # index, not the user's index. Tarball targets use their ignore rules.
        if (target / '.git').exists():
            tracked = git(target, 'ls-files', '-z')
        else:
            tracked = git(root, 'ls-files', '--others', '--exclude-standard', '-z')
        git(root, 'update-index', '--add', '--remove', '-z', '--stdin',
            data=tracked + b''.join(os.fsencode(path) + b'\0' for path in paths))
    failures = []
    for command in checks:
        print('+', *command, flush=True)
        status = subprocess.run(command, cwd=root).returncode
        if status:
            failures.append(f'exit {status}: {" ".join(command)}')
    if failures:
        raise ValueError('verification failed:\n' + '\n'.join(failures))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--baseline', required=True, type=Path, help='frozen directory (read-only)')
    parser.add_argument('--target', required=True, type=Path, help='separate integration checkout')
    parser.add_argument('--mode', choices=('fast', 'full', 'none'), default='fast')
    parser.add_argument('--audit', action='store_true', help='run the source inventory (not the completion gate)')
    parser.add_argument('--tests', action='store_true', help='run source ownership and audit regressions')
    parser.add_argument('--check', action='store_true', help='verify without writing the target')
    parser.add_argument('--scoped', action='store_true',
                        help='pre-check changed ARM9 units with scoped_link before regional links')
    parser.add_argument('patches', type=Path, nargs='+')
    args = parser.parse_args()
    baseline, target = args.baseline.resolve(), args.target.resolve()
    if not baseline.is_dir() or not target.is_dir():
        parser.error('baseline and target must be existing directories')
    if baseline.is_relative_to(target) or target.is_relative_to(baseline):
        parser.error('refusing to modify the frozen baseline: directories must be disjoint')
    # In particular, inherited hook variables must not point scratch Git at a real index.
    for name in list(os.environ):
        if name.startswith('GIT_'):
            del os.environ[name]
    os.environ['GIT_CEILING_DIRECTORIES'] = str(target.parent)
    try:
        with tempfile.TemporaryDirectory(prefix='integrate-', dir=target.parent) as folder:
            tmp = Path(folder)
            paths, delta = merge_patches(tmp, baseline, target, args.patches)
            verify(tmp, baseline, target, paths, delta, args)
            for path in paths:
                if state(regular(target, path)) != state(tmp / 'a' / path):
                    raise ValueError(f'target changed during verification: {path}')
            if delta and not args.check:
                git(target, 'apply', '--whitespace=nowarn', data=delta)
            print('Already applied' if not delta else 'Checked only' if args.check else 'Applied',
                  *sorted(paths), sep='\n  ')
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f'integrate_patch: {error}')


if __name__ == '__main__':
    main()
