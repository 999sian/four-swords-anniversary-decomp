#!/usr/bin/env python3
"""Offline tests for compiler_matrix; no proprietary tools or ROM needed."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import compiler_matrix as matrix


class CompilerMatrixTest(unittest.TestCase):
    def test_flag_variants_keep_base_and_cover_optimisation_phrase(self):
        base = '-c -O4,p -proc arm946e -interworking'
        values = matrix.flag_variants(base)
        self.assertIn(base, values)
        self.assertIn('-c -O2,p -proc arm946e -interworking', values)
        self.assertIn('-c -O4,s -proc arm946e -interworking', values)
        self.assertEqual(len(values), len(set(values)))
        self.assertEqual(matrix.flag_variants(base, ['-c -O4,p -DEXTRA=1'])[-1],
                         '-c -O4,p -DEXTRA=1')

    def test_score_result_exact_and_distance(self):
        exact, diff, slots, _ = matrix.score_result(b'\x01\x00\x00\x00', {}, b'\x01\x00\x00\x00', False)
        self.assertEqual((exact, diff, slots), (True, 0, 0))
        exact, diff, slots, _ = matrix.score_result(b'\x01\x00\x00\x00', {}, b'\x02\x00\x00\x00', False)
        self.assertEqual((exact, diff, slots), (False, 1, 1))

    def test_matrix_runs_every_version_and_flagset_and_ranks_matches_first(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / 'unit.c'
            source.write_text('extern int f(void);\n')
            target = matrix.Target('arm7i', source, 'f', 0x02f80000, 4, 'base', '-c',
                                   b'\x01\x00\x00\x00', False, True)

            def compile_one(version, unit, flags, obj, cwd):
                self.assertEqual(unit.name, 'unit.c')
                obj.write_bytes(version.encode())
                return True, ''

            seen = []

            def elf_func(obj, symbol, size=None):
                seen.append((obj.read_bytes(), symbol, size))
                return (b'\x01\x00\x00\x00' if obj.read_bytes() == b'good'
                        else b'\x02\x00\x00\x00'), {}, symbol

            with patch.object(matrix.cm, 'compile_obj', compile_one), \
                    patch.object(matrix.cm, 'elf_func', elf_func):
                rows = matrix.matrix(target, ['bad', 'good'], ['-c', '-O2'], jobs=2)
            self.assertEqual(len(rows), 4)
            self.assertEqual({(row['version'], row['flags'], row['exact'])
                              for row in rows if row['exact']},
                             {('good', '-c', True), ('good', '-O2', True)})
            self.assertTrue(any(not row['exact'] and row['diff'] == 1 for row in rows))
            self.assertEqual({row[1:] for row in seen}, {('f', 4)})


if __name__ == '__main__':
    unittest.main()
