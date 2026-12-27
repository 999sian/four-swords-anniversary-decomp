#!/usr/bin/env python3
"""Offline text comparisons, plus ARM/Thumb ELF cases with GNU binutils."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

import explain_codegen_diff as diff


def groups(target, candidate):
    return diff.explain(diff.parse(target), diff.parse(candidate))['groups']


class ExplainTest(unittest.TestCase):
    def test_registers_and_operands(self):
        result = groups('mov r4, r0\nadd r4, r4, #2\nstr r4, [r1, #4]\nbx lr',
                        'mov r6, r0\nadd r6, r6, #0x2\nstr r6, [r1, #8]\nbx lr')
        self.assertEqual(set(result), {'register_allocation', 'operand'})
        self.assertEqual([d['registers'] for d in result['register_allocation']], [{'r4': 'r6'}] * 2)
        self.assertEqual(result['operand'][0]['candidate']['index'], 2)
        self.assertIn('operand', groups('add r1, r1, r2', 'add r1, r3, r2'))
        self.assertIn('operand', groups('bx lr', 'bx r1'))
        self.assertIn('opcode', groups('add r0, r1, r2', 'sub r0, r1, r2'))
        self.assertIn('operand', groups('bl 0 <func>', 'bl 0 <Func>'))
        shifted = groups('mov r1, r0, lsl r4', 'mov r1, r0, lsl r5')
        self.assertEqual(shifted['register_allocation'][0]['registers'], {'r4': 'r5'})

    def test_reordered_with_repetition(self):
        result = groups('mov r0, #1\nmov r1, #2\nmov r0, #1\nbx lr',
                        'mov r0, #1\nmov r0, #1\nmov r1, #2\nbx lr')
        self.assertEqual(set(result), {'scheduling'})
        for change in result['scheduling']:
            self.assertEqual(change['target']['instruction'], change['candidate']['instruction'])
            self.assertNotEqual(change['target']['index'], change['candidate']['index'])
        self.assertEqual(set(groups('mov r0, r1\nbx lr', 'push {lr}\nmov r0, r1\nbx lr')), {'added'})

    def test_thumb_relocation_and_source(self):
        code = '00000000 <a>:\nfoo.c:17\n  0: f7ff fffe bl 0 <helper>\n 0: R_ARM_THM_CALL helper\n  4: 4770 bx lr'
        result = groups(code, code.replace('helper', 'other'))
        change, = result['operand']
        self.assertEqual(change['target']['encoding'], 'f7fffffe')
        self.assertEqual(change['candidate']['source'], 'foo.c:17')
        self.assertEqual(change['candidate']['relocation'], 'R_ARM_THM_CALL other')
        self.assertIn('encoding', groups('0: e1a00000 nop', '0: e320f000 nop'))
        self.assertEqual(groups('0 <.data>:\n0: b 4 <.data+0x4>\n4: bx lr',
                                '0 <run>:\n0: b 4 <run+0x4>\n4: bx lr'), {})

    def test_suggestions_from_diff_groups(self):
        result = diff.explain(diff.parse('mov r4, r0\nadd r4, r4, #2\nbx lr'),
                              diff.parse('mov r6, r0\nadd r6, r6, #2\nxor r0, r0, r0\nbx lr'))
        groups = {item['group'] for item in result['suggestions']}
        self.assertIn('register_allocation', groups)
        self.assertIn('added', groups)
        for item in result['suggestions']:
            self.assertTrue(item['search_rules'])
        self.assertEqual(diff.guidance({'groups': {}}), [])

    def test_exact_selection(self):
        text = '0000 <func_extra>:\n0: mov r0, r1\n0004 <func>:\n4: bx lr'
        self.assertEqual(diff.parse(text, 'func')[0].instruction, 'bx lr')
        with self.assertRaises(ValueError):
            diff.parse(text, 'fun')
        with self.assertRaises(ValueError):
            diff.parse(text)
        with self.assertRaises(ValueError):
            diff.parse('')

    def cli(self, *args, status=1):
        run = subprocess.run([sys.executable, '-B', diff.__file__, *args], text=True, capture_output=True)
        self.assertEqual(run.returncode, status, run.stderr or run.stdout)
        return run.stdout

    def test_listing_cli(self):
        with tempfile.TemporaryDirectory() as tmp:
            a, b, listing = (Path(tmp) / name for name in ('a.dis', 'b.dis', 'b.lst'))
            a.write_text('0: e2800001 add r0, r0, #1\n4: e12fff1e bx lr')
            b.write_text('0: e2800002 add r0, r0, #2\n4: e12fff1e bx lr')
            listing.write_text(';  23: return x + 2;\n00000000 E2800002 ADD r0, r0, #2\n00000004 E12FFF1E BX lr')
            self.assertIn('23: return x + 2;', self.cli(a, b, '--listing', listing))
            result = json.loads(self.cli(a, b, '--json', '--listing', listing))
            self.assertEqual(result['groups']['operand'][0]['candidate']['source'], '23: return x + 2;')
            self.cli(b, a, '--listing', listing, status=2)

    @unittest.skipUnless(shutil.which('arm-none-eabi-as') and shutil.which(diff.tool_path('objdump')),
                         'GNU ARM binutils not installed')
    def test_arm_and_thumb_objects(self):
        with tempfile.TemporaryDirectory() as tmp:
            src, obj = Path(tmp) / 'example.s', Path(tmp) / 'example.o'
            src.write_text('.syntax unified\n.arm\n.type arm_fn, %function\narm_fn:\n'
                           'mov r0, #1\nbl callee\nbx lr\n.size arm_fn, .-arm_fn\n'
                           '.thumb\n.thumb_func\nthumb_fn:\nmovs r0, #2\nbl callee\nbx lr\n'
                           '.size thumb_fn, .-thumb_fn\n')
            subprocess.run(['arm-none-eabi-as', '-gdwarf-2', '-o', obj, src], check=True)
            for symbol, encoding in [('arm_fn', 'e3a00001'), ('thumb_fn', '2002')]:
                result = json.loads(self.cli(obj, obj, '--json', '--symbol', symbol, status=0))
                self.assertTrue(result['identical'])
                self.assertEqual(result['target_instructions'], 3)
                rows = diff.load(obj, symbol, None)
                self.assertEqual(rows[0].encoding, encoding)
                self.assertIn('example.s:', rows[0].source)
                self.assertIn('callee', rows[1].relocation)
                self.assertEqual(rows[2].instruction, 'bx lr')
            raw = Path(tmp) / 'thumb.bin'
            raw.write_bytes(bytes.fromhex('0320 7047'))
            rows = diff.load(raw, None, 'thumb')
            self.assertEqual([row.instruction for row in rows], ['movs r0, #3', 'bx lr'])


if __name__ == '__main__':
    unittest.main()
