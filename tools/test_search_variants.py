#!/usr/bin/env python3
"""Run with python3 tools/test_search_variants.py; no ROM needed for synthetic tests."""
import contextlib
import io
import shutil
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import search_variants as search


UNIT = b'''// target(unsigned a) { return bad; }
int other(int x) { return x + 1; }
unsigned target(unsigned a, unsigned b) {
    unsigned x;
    unsigned y;
    x = a;
    y = b;
    while (a < b) { ++a; if (a == b) continue; }
    for (x = 0; x < b; ++x) { y += a; }
    return x + y;
}
int tail(int a, int b) { return a + b; }
'''


class Scores(unittest.TestCase):
    def test_masks_and_extents(self):
        # A differing ARM branch opcode survives ordinary relocation masking.
        obj, rom = b'abc\xeb1234', b'def\xea1234'
        self.assertEqual(search.distance(obj, {0: 28}, rom, 'arm', []), (1, 1, 8))
        self.assertEqual(search.distance(obj, {0: 28}, rom, 'arm', [0]), (0, 0, 8))
        self.assertEqual(search.distance(obj, {0: 28, 4: 2}, rom[:4], 'arm', []), (5, 2, 8))
        self.assertEqual(search.distance(b'\1\xf0\2\xf8', {}, b'\0\xf0\0\xf8', 'thumb', []), (2, 1, 4))
        self.assertEqual(search.distance(b'ab', {}, b'abcdef', 'thumb', []), (4, 2, 2))


@unittest.skipUnless(shutil.which('clang'), 'Clang AST parser unavailable')
class Variants(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.src = Path(tmp.name) / 'unit.cpp'
        self.src.write_bytes(UNIT)

    def generated(self, text):
        fn, body = search.parse(self.src, text, 'target', '', '')
        return [(rule, search.apply(text, edits)) for rule, edits in search.variants(text, fn, body)]

    def test_all_rules_and_function_boundaries(self):
        edits = self.generated(UNIT)
        self.assertEqual(set(k for k, _ in edits), {'statements', 'declarations', 'expression', 'loop', 'helper'})
        for _, code in edits:
            self.assertTrue(code.startswith(UNIT.split(b'unsigned target')[0]))
            self.assertTrue(code.endswith(UNIT[UNIT.index(b'int tail'):]))
        self.assertIn(('statements', UNIT.replace(b'x = a;\n    y = b;', b'y = b;\n    x = a;')), edits)
        self.assertIn(('expression', UNIT.replace(b'a < b', b'(b > a)')), edits)
        self.assertTrue(any(b'while (x < b) { { y += a; } ++x;' in v for _, v in edits))
        self.assertTrue(any(b'static inline unsigned int variant_target_' in v for _, v in edits))

    def test_dependencies_volatile_overloads_macros_and_continue(self):
        guarded = b'''#define PLUS(x,y) ((x) + (y))
struct S {}; int operator+(S, S);
int read();
int target(volatile int io, S a, S b, int *p) {
    int x = io;
    int y = x;
    int z = read();
    x = y;
    y = x;
    y = *p;
    x = io;
    x = PLUS(x, y);
    for (x = 0; read(); x++) { continue; }
    return a + b;
}'''
        self.assertEqual(self.generated(guarded), [])
        with self.assertRaisesRegex(ValueError, 'one source definition'):
            self.generated(UNIT + b'int target(int a) {return a;}')
        with self.assertRaisesRegex(ValueError, 'assembly'):
            self.generated(b'int target(int a) { __asm__(""); return a + 1; }')

    def invoke(self, *args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = search.main([str(self.src), 'target', '0x02032fd8', *args])
        return rc, out.getvalue()

    def test_plan_without_rom_or_compiler(self):
        with patch.object(search, 'reference', side_effect=AssertionError), \
                patch.object(search.vm, 'compile_obj', side_effect=AssertionError):
            result = self.invoke('--dry-run', '--limit', '1', '--diff', '1')
            self.assertEqual(result, self.invoke('--plan', '--limit', '1', '--diff', '1'))
            self.assertEqual(result[0], 0)
            self.assertIn('+    unsigned y;', result[1])
            self.assertNotIn('statements @', result[1])
        self.assertEqual(self.src.read_bytes(), UNIT)

    def test_ranking_and_isolation(self):
        def compile_unit(version, unit, flags, obj, cwd):
            self.assertEqual(version, search.vm.VERSION)
            self.assertIn(search.vm.flags_for(self.src), flags)
            self.assertEqual(unit.name, self.src.name)
            self.assertEqual(unit.parent, cwd)
            self.assertNotEqual(cwd, self.src.parent)
            obj.write_bytes(b'ABCD' if b'y = b;\n    x = a;' in unit.read_bytes() else b'abcd')
            return True, ''

        with patch.object(search, 'reference', return_value=(b'ABCD', 'arm', [])), \
                patch.object(search.vm, 'compile_obj', compile_unit), \
                patch.object(search.vm, 'object_functions', return_value=[('target', 0), ('target_extra', 4)]), \
                patch.object(search.vm, 'elf_func', lambda obj, name: (obj.read_bytes(), {}, name)):
            rc, output = self.invoke('--limit', '2')
            self.assertEqual((rc, output), self.invoke('--limit', '2', '--jobs', '2'))
            self.assertEqual(rc, 0)
            self.assertIn('bytes=0 insn=0 size=4 statements', output)
            self.assertLess(output.index('statements'), output.index('baseline'))
            self.assertLess(output.index('baseline'), output.index('declarations'))
            self.assertEqual(self.invoke('--limit', '1')[0], 1)
        self.assertEqual(self.src.read_bytes(), UNIT)

    def test_scratch_native_profile(self):
        self.src = self.src.with_suffix('.c')
        self.src.write_bytes(b'#if ARM7I_FUNCTION == 7\n' + UNIT + b'#endif\n')
        with patch.object(search.native, 'native_functions', return_value=[]):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                status = search.main([str(self.src), 'target', '0x02f963c0', '--plan', '--native', 'arm7i',
                                      '--size', '16', '--index', '7', '--profile', '2.0/sp2'])
        self.assertEqual(status, 0)
        self.assertIn('mwccarm 2.0/sp2', out.getvalue())
        self.assertIn('-DARM7I_FUNCTION=7', out.getvalue())

    def test_instruction_rank_precedes_byte_tiebreak(self):
        def compile_unit(version, unit, flags, obj, cwd):
            # The one-slot variant changes more bytes than the two-slot baseline.
            obj.write_bytes(b'abcd0000' if unit.read_bytes() != UNIT else b'a000b000')
            return True, ''

        with patch.object(search, 'reference', return_value=(b'00000000', 'arm', [])), \
                patch.object(search.vm, 'compile_obj', compile_unit), \
                patch.object(search.vm, 'object_functions', return_value=[('target', 0)]), \
                patch.object(search.vm, 'elf_func', lambda obj, name: (obj.read_bytes(), {}, name)):
            rc, output = self.invoke('--limit', '1')
        self.assertEqual(rc, 1)
        self.assertLess(output.index('bytes=4 insn=1'), output.index('bytes=2 insn=2'))

    def test_guided_focus_comes_from_instruction_diff(self):
        def compile_unit(version, unit, flags, obj, cwd):
            obj.write_bytes(b'abcd' if unit.read_bytes() != UNIT else b'wxyz')
            return True, ''

        advice = [{'group': 'register_allocation', 'count': 2, 'reason': 'x',
                   'search_rules': ['declarations', 'statements']}]
        with patch.object(search, 'reference', return_value=(b'00000000', 'arm', [])), \
                patch.object(search.vm, 'compile_obj', compile_unit), \
                patch.object(search.vm, 'object_functions', return_value=[('target', 0)]), \
                patch.object(search.vm, 'elf_func', lambda obj, name: (obj.read_bytes(), {}, name)), \
                patch.object(search.explain, 'from_raw_pair', return_value={'suggestions': advice}):
            rc, output = self.invoke('--guided', '--limit', '1')
        self.assertEqual(rc, 1)
        self.assertIn('focus=register_allocation->declarations/statements', output)
        self.assertIn('guided next rules: declarations, statements', output)

    def test_native_pinned_compiler(self):
        root = search.vm.ROOT
        if not all(p.is_file() for p in (root / 'tools/bin/wibo', root / 'tools/bin/mwccarm/dsi/1.2p1/mwccarm.exe',
                                         root / 'extract_twl/arm7i.bin')):
            self.skipTest('local CodeWarrior, wibo or PAL image unavailable')
        self.src = root / 'src/arm7i/native_wave_3.c'
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            rc = search.main([str(self.src), 'ARM7i_SetFlag6_02F963C0', '0x02f963c0', '--limit', '1'])
        self.assertEqual(rc, 0, output.getvalue())
        self.assertIn('bytes=0 insn=0', output.getvalue())
        self.assertIn('expression @', output.getvalue())


if __name__ == '__main__':
    unittest.main()
