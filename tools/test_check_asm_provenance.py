#!/usr/bin/env python3
"""Run with python3 tools/test_check_asm_provenance.py; no compiler needed."""
import contextlib
import io
import json
from pathlib import Path
import tempfile
import unittest

from check_asm_provenance import main, scan

ROOT = Path(__file__).resolve().parents[1]


class ProvenanceTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)

    def source(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding='utf-8')
        return path

    def test_real_startup_and_bios(self):
        startup = scan(ROOT / 'src/carve/g_02004800.c')['findings']
        self.assertTrue(any(f['scope'] == 'init_cp15' and f['pattern'] == 'cp15' and
                            'mrc p15, 0, r0, c1, c0, 0' in f['evidence'][0]['text'] for f in startup))
        self.assertTrue(any(f['scope'] == '_start' and f['pattern'] == 'mode-stack-switch' for f in startup))
        bios = scan(ROOT / 'src/arm7/instruction_thumb.c')['findings']
        wait = next(f for f in bios if f['scope'] == 'SVC_WaitByLoop')
        self.assertEqual(wait['pattern'], 'supervisor-wrapper')
        self.assertEqual([e['text'].strip() for e in wait['evidence']], ['swi 3', 'bx lr'])

    def test_real_ads_shared_pool(self):
        findings = scan(ROOT / 'src/asm/Asm3.s')['findings']
        load = next(f for f in findings if f['pattern'] == 'literal-pool-label' and
                    f['evidence'][0]['text'].strip() == 'LDR R1, lit_020848ec')
        self.assertEqual(load['scope'], 'func_020846b0')
        self.assertEqual(load['strength'], 'context')
        self.assertEqual([e['text'].strip() for e in load['evidence'][1:]], ['lit_020848ec', 'DCD data_0212c520'])

    def test_disassembly_and_context_switch(self):
        path = self.source('task.dis', '''02001000 <restore>:
 2001000: ee070f9a   mcr 15, 0, r0, cr7, cr10, {4}
 2001004: e16ff001   msr SPSR_fsxc, r1
 2001008: e8d07fff   ldmia r0, {r0-r12, sp, lr} ^
 200100c: e25ef004   subs pc, lr, #4
02001010 <bios>:
 2001010: 05 df      svc #5  @ wait
 2001012: 70 47      bx lr
''')
        findings = scan(path)['findings']
        self.assertEqual([(f['pattern'], f['strength']) for f in findings], [
            ('cp15', 'strong'), ('status-register', 'supporting'), ('banked-register', 'strong'),
            ('exception-return', 'strong'), ('supervisor-wrapper', 'supporting')])
        self.assertEqual(findings[-1]['scope'], 'bios')
        self.assertEqual([e['line'] for e in findings[-1]['evidence']], [7, 8])
        self.assertEqual(findings[-1]['evidence'][0]['text'], ' 2001010: 05 df      svc #5  @ wait')

    def test_named_tail_requires_external_evidence(self):
        self.source('caller.s', '''  IMPORT |.L_other|
  IMPORT local
start PROC
  B |.L_other|
  BL callee
  BNE callee
  b.w callee
  b missing
  B local
local
  bx lr
  ENDP
''')
        self.source('target.S', '.global callee\ncallee:\n  bx lr\n')
        findings = scan(self.root)['findings']
        self.assertEqual([[e['line'] for e in f['evidence']] for f in findings], [[4, 1], [7, 2]])
        self.assertTrue(all(f['pattern'] == 'external-tail-branch' and f['strength'] == 'context' for f in findings))
        self.assertEqual(Path(findings[1]['evidence'][1]['path']).name, 'target.S')
        self.assertEqual(len(scan(self.root, ['target.*'])['findings']), 1)

    def test_inline_templates_and_branch_boundaries(self):
        path = self.source('inline.cpp', r'''const char *x = "asm { svc 9 }";
/* __asm { mrc p15,0,r0,c1,c0,0 } */
void f() { __asm { MRS r0, CPSR } }
void g() { asm volatile("svc #2\n\tbx lr"); }
asm void first() { mov lr,pc }
asm void second() { bx ip }
asm void transfer() {
    add lr, pc, #1
    bx r3
}
''')
        findings = scan(path)['findings']
        self.assertEqual([f['pattern'] for f in findings], ['status-register', 'supervisor-wrapper', 'explicit-link-transfer'])
        self.assertEqual([e['line'] for e in findings[-1]['evidence']], [8, 9])

    def test_inline_evidence_is_block_local(self):
        path = self.source('blocks.c', r'''asm void a() {
    ldr r0, slot
    mov r2, sp
    mov sp, r1
}
asm void b() { slot: dcd 42 }
void f() {
    __asm__ volatile("svc #3\n"
                     "bx lr");
}
''')
        findings = scan(path)['findings']
        self.assertEqual([f['pattern'] for f in findings], ['stack-exchange', 'supervisor-wrapper'])
        self.assertEqual([e['line'] for e in findings[-1]['evidence']], [8, 9])

    def test_ordinary_compiler_shapes_and_comments(self):
        path = self.source('normal.s', '''; mrc p15,0,r0,c7,c10,4
@ swi 5
/* msr cpsr_c, #0x12 */
  .thumb
  push {r4,lr}
  sub sp,sp,#8
  ldr r1, =constant
  ldr ip, [pc, #4]
  mov sp,fp
  ldmia r0!, {r1-r3}
  stmfd sp!, {lr}
  blx ip
  b .Ldone
  mrc p10, 0, r0, c1, c0, 0
  .word 0xef000003
constant: .word 12
.Ldone:
  pop {r4,pc}
  mov pc,lr
  bx lr
''')
        self.assertEqual(scan(path)['findings'], [])

    def test_reports_and_exclusions(self):
        self.source('ignored/a.s', 'svc 1')
        self.source('also.skip.s', 'svc 2')
        self.source('other.bin', 'svc 3')
        self.source('kept/named.s', '  ldr r0, .Lslot\n.Lslot: .word 0x1234\n')
        args = [str(self.root), '--exclude', 'ignored', '--exclude', '*.skip.s']
        with contextlib.redirect_stdout(io.StringIO()) as out:
            main(args + ['--json'])
        report = json.loads(out.getvalue())
        self.assertEqual(report['files_scanned'], 1)
        self.assertEqual([f['pattern'] for f in report['findings']], ['literal-pool-label'])
        self.assertIn('unknown', report['notice'])
        with contextlib.redirect_stdout(io.StringIO()) as out:
            main(args)
        self.assertIn('[context] literal-pool-label', out.getvalue())
        self.assertIn('named.s:1:   ldr r0, .Lslot', out.getvalue())
        self.assertIn('named.s:2: .Lslot: .word 0x1234', out.getvalue())


if __name__ == '__main__':
    unittest.main()
