#!/usr/bin/env python3
"""Offline merge and publication checks; only Git and make are needed."""
from difflib import unified_diff
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

TOOL = Path(__file__).with_name('integrate_patch.py').resolve()


def change(name, before, after):
    return ''.join(unified_diff((before or '').splitlines(True), (after or '').splitlines(True),
                                f'a/{name}' if before is not None else '/dev/null',
                                f'b/{name}' if after is not None else '/dev/null'))


class Integration(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.base = self.root / 'frozen'
        self.target = self.root / 'target'
        self.base.mkdir()
        self.text = 'first\nsecond\nthird\nfourth\nlast\n'
        (self.base / 'notes').write_text(self.text)
        (self.base / 'obsolete').write_text('delete me\n')
        shutil.copytree(self.base, self.target)
        self.git('init', '-q')
        self.git('update-index', '--add', 'notes', 'obsolete')
        self.index = (self.target / '.git/index').read_bytes()

    def git(self, *args):
        return subprocess.check_output(['git', *args], cwd=self.target)

    def integrate(self, *changes, flags=(), target=None, success=True):
        files = []
        for i, patch in enumerate(changes):
            file = self.root / f'{i}.patch'
            file.write_text(patch)
            files.append(file)
        result = subprocess.run([sys.executable, TOOL, '--baseline', self.base,
                                 '--target', target or self.target, *flags, *files],
                                cwd=self.target, capture_output=True, text=True)
        self.assertEqual(result.returncode == 0, success, result.stdout + result.stderr)
        self.assertEqual((self.target / '.git/index').read_bytes(), self.index)
        self.assertEqual((self.base / 'notes').read_text(), self.text)
        return result.stdout + result.stderr

    def test_independent_patches_and_local_edits(self):
        (self.target / 'notes').write_text(self.text.replace('third', 'local'))
        first = change('notes', self.text, self.text.replace('first', 'one'))
        second = (change('notes', self.text, self.text.replace('last', 'five'))
                  + change('nested/new file', None, 'added\n')
                  + change('obsolete', 'delete me\n', None))
        self.integrate(first, second, flags=['--check'])
        self.assertFalse((self.target / 'nested').exists())
        self.assertTrue((self.target / 'obsolete').exists())
        self.integrate(first, second)
        self.assertEqual((self.target / 'notes').read_text(), 'one\nsecond\nlocal\nfourth\nfive\n')
        self.assertEqual((self.target / 'nested/new file').read_text(), 'added\n')
        self.assertFalse((self.target / 'obsolete').exists())
        self.assertTrue((self.base / 'obsolete').exists())
        self.assertFalse((self.base / 'nested').exists())

    def test_conflicts_leave_entire_batch_untouched(self):
        first = change('notes', self.text, 'mine\n') + change('other', None, 'new\n')
        second = change('notes', self.text, 'theirs\n')
        output = self.integrate(first, second, success=False)
        self.assertIn('merge conflict: notes', output)
        self.assertFalse((self.target / 'other').exists())
        self.assertEqual((self.target / 'notes').read_text(), self.text)
        (self.target / 'obsolete').write_text('edited\n')
        output = self.integrate(change('obsolete', 'delete me\n', None), success=False)
        self.assertIn('modify/delete conflict: obsolete', output)
        self.assertEqual((self.target / 'obsolete').read_text(), 'edited\n')
        (self.target / 'other').write_text('untracked\n')
        self.assertIn('add/add conflict: other', self.integrate(first, success=False))
        self.assertEqual((self.target / 'other').read_text(), 'untracked\n')

    def test_frozen_alias_and_symlink_parent(self):
        alias = self.root / 'alias'
        alias.symlink_to(self.base)
        patch = change('notes', self.text, 'replaced\n')
        self.assertIn('frozen baseline', self.integrate(patch, target=alias, success=False))
        (self.target / 'nested').symlink_to(self.base)
        self.integrate(change('nested/extra', None, 'escape\n'), success=False)
        self.assertFalse((self.base / 'extra').exists())

    def test_registry_append_and_extent_collision(self):
        name = 'dsd/arm7/native_functions.tsv'
        header = 'source\tname\tindex\taddress\tsize\tmode\n'
        for root in (self.base, self.target):
            (root / name).parent.mkdir(parents=True)
            (root / name).write_text(header)
        one = 'src/arm7/a.c\tFirst\t1\t0x037c0010\t8\tarm\n'
        two = 'src/arm7/b.c\tSecond\t1\t0x037c0020\t8\tarm\n'
        flags = ['--mode', 'none']
        first = change(name, header, header + one)
        clash = change(name, header, header + two.replace('0020', '0014'))
        result = self.integrate(first, clash, flags=flags, success=False)
        self.assertIn('registry conflict: ' + name, result)
        self.assertIn('overlapping', result)
        self.assertEqual((self.target / name).read_text(), header)
        self.integrate(first, change(name, header, header + two), flags=flags)
        self.assertEqual((self.target / name).read_text(), header + one + two)

    def test_audit_counts_added_source_without_staging_it(self):
        (self.target / 'tools').mkdir()
        for name in ('audit_public.py', 'link_arm7.py'):
            shutil.copy2(TOOL.with_name(name), self.target / 'tools' / name)
        for model in ('arm9', 'arm9_usa', 'arm9_jpn'):
            directory = self.target / 'dsd' / model
            directory.mkdir(parents=True)
            (directory / 'delinks.txt').write_text('src/x.c:\n    .text start:0x100 end:0x104\n')
            (directory / 'symbols.txt').write_text('X kind:function(arm,size=0x4) addr:0x100\n')
        result = self.integrate(change('src/x.c', None, 'int X() { return 1; }\n'),
                                flags=['--mode', 'none', '--audit'])
        self.assertIn('semantic_definitions=1', result)
        self.assertEqual(self.git('ls-files', 'src/x.c'), b'')

    def test_build_symlink_to_frozen_tree_is_rejected(self):
        (self.target / 'build').symlink_to(self.base)
        result = self.integrate(change('src/x.c', None, 'int x;\n'), success=False)
        self.assertIn('links into frozen baseline: build', result)

    @unittest.skipUnless(shutil.which('make'), 'make unavailable')
    def test_scoped_precheck_runs_once_per_region_before_batch_link(self):
        (self.target / 'tools').mkdir()
        (self.target / 'tools/scoped_link.py').write_text('import sys; print("SCOPED", *sys.argv[1:])\n')
        (self.target / 'Makefile').write_text('link-src:\n\t@echo FULL $(REGION) $(SWAP)\n')
        output = self.integrate(change('src/a.c', None, 'int x;\n'),
                                flags=['--mode', 'fast', '--scoped'])
        for region in ('pal', 'usa', 'jpn'):
            self.assertIn(f'SCOPED src/a.c --region {region}', output)
            self.assertEqual(output.count(f'FULL {region} src/a.c'), 1)

    @unittest.skipUnless(shutil.which('make'), 'make unavailable')
    def test_failed_regional_proof_blocks_publication(self):
        # A small source gate compares the actual candidate against regional inputs.
        (self.target / 'Makefile').write_text('link-src:\n\tcmp $(SWAP) $(REGION).expected\n')
        for region in ('pal', 'usa', 'jpn'):
            (self.target / f'{region}.expected').write_text('int x;\n')
        (self.target / 'jpn.expected').write_text('int y;\n')
        patch = change('src/a.c', None, 'int x;\n')
        output = self.integrate(patch, success=False)
        self.assertIn('verification failed', output)
        self.assertIn('REGION=jpn', output)
        self.assertFalse((self.target / 'src').exists())
        (self.target / 'jpn.expected').write_text('int x;\n')
        self.integrate(patch)
        self.assertEqual((self.target / 'src/a.c').read_text(), 'int x;\n')


if __name__ == '__main__':
    unittest.main()
