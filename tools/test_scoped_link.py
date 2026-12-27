#!/usr/bin/env python3
"""Offline scoped-link checks. No ROM, generated regional models or SDK required."""
import contextlib
import io
import os
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import scoped_link as sc
from test_source_layout import elf_object


class ScopedLinkTests(unittest.TestCase):
    def test_model_branch_and_object_pointer(self):
        base = 0x02008000
        span = sc.Span(base, 8, 0, ['x.o(.text)'])
        data = bytes.fromhex('000000eb 10100002')  # bl base+8; literal
        sites = {base + 4: 'type=2 Pointer add=0'}
        markers = {base: '$a', base + 4: '$d'}
        call = sc.port.Rel(base, 'arm_call', base + 8, 0, 'main')
        model = sc.port.Relocs([call])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertTrue(sc.compare(span, data, data, sites, markers, model))
            self.assertFalse(sc.compare(span, bytes.fromhex('010000eb 11100002'), data, sites, markers, model))
            self.assertIn('differing_bytes=2 relocation_mismatches=2', out.getvalue())
            self.assertIn('bl #0x200800c', out.getvalue())
            self.assertIn('Pointer', out.getvalue())
            # A stale DSD target still fails even with byte-identical output.
            call.to += 4
            self.assertFalse(sc.compare(span, data, data, sites, markers, model))
            with self.assertRaisesRegex(ValueError, 'incomplete target'):
                sc.compare(span, data, data[:-1], sites, markers, model)

    def test_candidate_patch_requires_every_region(self):
        with tempfile.TemporaryDirectory() as directory, contextlib.redirect_stdout(io.StringIO()), \
                contextlib.redirect_stderr(io.StringIO()) as warning:
            root = Path(directory)
            source = root / 'src/arm7/leaf.c'
            source.parent.mkdir(parents=True)
            source.write_bytes(b'int before;\n')
            candidate = root / 'variant.c'
            candidate.write_bytes(b'int after;')
            output = root / 'candidate.patch'
            registry = ('source\tname\tindex\taddress\tsize\tmode\n'
                        'src/arm7/leaf.c\tLeaf\t7\t0x037c0010\t4\tarm\n')
            rows = sc.native.native_functions(text=registry)
            body = bytes.fromhex('1eff2fe1')
            image = root / 'target.bin'
            image.write_bytes(bytes(0x5c4) + body)
            wrong = root / 'wrong.bin'
            wrong.write_bytes(bytes(0x5c4) + bytes(4))
            targets = {'pal': image, 'usa': wrong, 'jpn': image}

            def compiler(version, path, flags, obj, cwd):
                self.assertEqual(path.read_bytes(), b'int after;')
                self.assertIn('-DARM7_FUNCTION=7', flags)
                obj.write_bytes(elf_object([dict(name='.text', symbol='Leaf', flags=6, size=4, data=body)]))
                return True, ''

            def linker(work, objects, spans, aliases, checks):
                sc.inputs(objects, spans, aliases)
                obj = sc.sl.Object(objects['leaf.o'])
                return [obj.sections[obj.select({'symbol': 'Leaf'})].data()], {}, {spans[0].address: '$a'}

            args = ['--module', 'arm7', 'Leaf', '--candidate', str(candidate), '--patch', str(output)]
            with patch.object(sc, 'ROOT', root), patch.object(sc.native, 'native_functions', return_value=rows), \
                    patch.object(sc, 'wire', return_value={'root': root}), \
                    patch.object(sc.native, 'module_externals', lambda m, r: {}), \
                    patch.object(sc.native, 'reference_path', lambda r, m: targets[r]), \
                    patch.object(sc.cm, 'compile_obj', compiler), patch.object(sc, 'link', linker):
                self.assertEqual(sc.main(args), 1, warning.getvalue())
                self.assertFalse(output.exists())
                targets['usa'] = image
                self.assertEqual(sc.main(args), 0, warning.getvalue())
                self.assertIn('full regional verification', warning.getvalue())
                self.assertEqual(output.read_bytes(), b'--- a/src/arm7/leaf.c\n+++ b/src/arm7/leaf.c\n'
                                 b'@@ -1 +1 @@\n-int before;\n+int after;\n\\ No newline at end of file\n')
                self.assertEqual(source.read_bytes(), b'int before;\n')
                with self.assertRaises(FileExistsError):
                    sc.write_patch(output, 'src/arm7/leaf.c', b'a', b'b')

    def test_native_regional_target(self):
        registry = ('source\tname\tindex\taddress\tsize\tcompiler\n'
                    'src/arm9i/leaf.c\tLeaf\t1\t0x021870e0\t4\tdsi/1.2p1\n')
        parse = sc.native.native_functions
        with patch.object(sc.native, 'native_functions', lambda **kw: parse(text=registry, **kw)), \
                patch.object(sc.vm, 'dsd_symbols', return_value={0x021870e0: ('thumb', 4)}):
            for region, base in sc.native.ARM9I_BASES.items():
                row, _ = sc.native_row('arm9i', '0x021870e0', region)
                self.assertEqual((row['address'], row['offset'], row['mode']), (base + 32, 36, 'thumb'))
            with self.assertRaisesRegex(ValueError, 'no registered'):
                sc.native_row('arm9i', 'Lea', 'pal')

    def test_real_linked_pointer(self):
        tools = sc.ROOT / 'tools/bin'
        if not os.access(tools / 'wibo', os.X_OK) or not all(
                (tools / f'mwccarm/{sc.vm.VERSION}/{name}.exe').is_file() for name in ('mwccarm', 'mwldarm')):
            self.skipTest('wibo / proprietary ARM compiler and linker unavailable')
        with tempfile.TemporaryDirectory(dir=sc.temp_scratch_dir('scoped-test')) as directory:
            work = Path(directory)
            obj = sc.compile_unit(work, 'src/pointer.c', b'extern int Sink; int *Pointer = &Sink;\n',
                                  sc.vm.VERSION, sc.cm.DEFAULT_FLAGS)
            objects = {obj.name: obj.read_bytes()}
            span = sc.Span(0x02009000, 4, 0, ['pointer.o(.data)'])
            with self.assertRaisesRegex(ValueError, 'unresolved relocation symbols.*Sink'):
                sc.link(work, objects, [span], {}, [])
            pieces, sites, markers = sc.link(work, objects, [span], {'Sink': 0x02123450}, [])
            self.assertEqual(pieces, [bytes.fromhex('50341202')])
            with contextlib.redirect_stdout(io.StringIO()) as out:
                self.assertFalse(sc.compare(span, pieces[0], bytes.fromhex('54341202'), sites, markers, None))
            self.assertIn('relocation mismatch 0x02009000: type=2 Sink', out.getvalue())
            # Same live relocation, but a dotted ADS label that cannot be assigned in LCF.
            objects[obj.name] = objects[obj.name].replace(b'Sink\0', b'.L_x\0')
            pieces, sites, _ = sc.link(work, objects, [span], {'.L_x': 0x02123454}, [])
            self.assertEqual(pieces, [bytes.fromhex('54341202')])
            self.assertIn('.L_x', sites[span.address])


if __name__ == '__main__':
    unittest.main()
