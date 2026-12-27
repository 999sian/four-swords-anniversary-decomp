#!/usr/bin/env python3
"""Run python3 tools/test_candidate_ledger.py; no project data or compiler needed."""
import contextlib
import csv
import io
import json
import tempfile
from pathlib import Path

import candidate_ledger as ledger


def run(*args):
    output = io.StringIO()
    with contextlib.redirect_stdout(output):
        ledger.main(list(map(str, args)))
    return output.getvalue()


def test_ledger():
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)

        def put(name, text):
            path = root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)
            return path

        candidate = '#if ARM7I_FUNCTION == 0x02f954fc\nvoid Radio(void) {}\n#endif\n'
        put('A/near/Radio.c', candidate)
        put('A/result.patch', '')
        put('A/proof/pal.elf', 'not a score')
        put('A/proof.log', 'pal dsi/1.2p1 Radio 112 of 112 bytes; 2 different words, 0 at relocation sites\n')
        put('B/best.c', candidate)
        put('B/search.log', '  MATCH size=112 Radio baseline\n  diff=8 size=112 Radio best.c\n'
                            '  diff=3 size=112 shape=1 Radio best.c\n')
        put('B/proof/verify.log', 'image 0x123600 bytes vs ROM 0x123600: 0 differing byte(s) in 0 run(s)\nbyte-identical\n')
        put('C/variant.c', candidate.replace('{}', '{return;}'))
        put('C/results.log', 'pal Radio 112 bytes 2 different; relocs 3 / 3 bad []\n')
        put('D/best.cpp', '// void Fake() {}\nvoid Demo::Tick() { if (true) {} }\n')
        put('D/diff.log', '0x02000000 Demo::Tick DIFF obj=8 rom=12 words_differ=0\n')
        put('D/result.patch', '--- a/dsd/arm7/native_functions.tsv\n+++ b/dsd/arm7/native_functions.tsv\n'
                              '@@ -1 +1 @@\n+src/arm7/unit.c\tRTC_Init\t82\t0x037da8cc\t668\tarm\n')
        put('E/src/regions/a.cpp', '// rom: 0x02001000 Actor\nvoid Actor() {\n  move();\n}\nvoid Other() {}\n')
        put('E/result.patch', '--- a/src/regions/a.cpp\n+++ b/src/regions/a.cpp\n@@ -3 +3 @@\n-  rest();\n+  move();\n')
        put('E/scoped-results.txt', 'usa Actor 340 bytes; 11 relocations; bad: [] differing: 0\n')
        put('F/results.tsv', 'target\tflags\tmasked_diff\nSprite\t-a\t9\nSprite\t-b\t4\n')
        put('G/search.log', '  diff=5 size=32 shape=2 _Z4Stepv plan:3\n  MATCH size=32 _Z4Stepv plan:4\n')
        put('H/near.c', 'void Ping() {}\n')
        put('H/proof.diff', 'Ping: 12/12 bytes, dsi/1.2p1: MATCH (relocations masked)\n')
        put('I/near.c', 'void Red() {}\nvoid Blue() {}\n')
        put('I/score.log', 'Red: diff=5\nBlue diff_words=2\n')
        put('J/report.log', 'pal ARM7I_02F8F8DC 168 of 168 bytes; 1 different word\n')
        stale = '  MATCH size=12 Stale plan:3\n'
        put('baseline-frozen/pal.log', stale)
        put('C/pal.log', stale)
        put('C/build/misleading.cpp', 'void Noise() {}')
        hidden = put('publish/winner.cpp', 'void Hidden() {}')
        (root / 'A/link.cpp').symlink_to(hidden)
        (root / 'link').symlink_to(root / 'publish', target_is_directory=True)

        out = root / 'candidate-ledger.json'
        summary = run('--root', root)
        before = out.read_bytes()
        data = json.loads(before)
        rows = data['candidates']
        assert set(data['best']) == {'Radio', 'Demo::Tick', 'RTC_Init', 'Actor', 'Sprite', 'Step',
                                     'Ping', 'Red', 'Blue', 'ARM7I_02F8F8DC'}
        best = {name: rows[i - 1] for name, i in data['best'].items()}
        assert best['Radio']['path'] == 'C/variant.c' and best['Radio']['diff'] == 2
        assert 'Radio\t2 bytes\tC/variant.c' in summary
        assert best['Actor']['diff'] == 0 and best['Actor']['selector'] == 0x02001000
        assert best['RTC_Init']['selector'] == 82 and best['RTC_Init']['result_patch'] == 'present'
        assert best['Demo::Tick']['diff'] is None
        assert best['Sprite']['diff'] == 4 and best['Sprite']['kind'] == 'log'
        assert best['Step']['diff'] == 0 and 'plan:4' in best['Step']['evidence']
        assert 'masked' in best['Ping']['evidence']
        assert data['experiments']['A']['result_patch'] == 'empty'
        assert data['experiments']['A']['proof_files'] == 1
        assert best['Red']['diff'] == 5 and best['Red']['unit'] == 'bytes'
        assert best['Blue']['diff'] == 2 and best['Blue']['unit'] == 'words'
        assert best['ARM7I_02F8F8DC']['selector'] == 0x02f8f8dc
        assert data['experiments']['B']['logs']['B/proof/verify.log'] == 'byte-identical'
        with out.with_suffix('.tsv').open() as stream:
            tsv = list(csv.DictReader(stream, delimiter='\t'))
        assert [r['path'] for r in tsv] == [r['path'] for r in rows]
        radio, duplicate = [r for r in tsv if r['function'] == 'Radio']
        assert radio['result_patch'] == 'missing' and duplicate['diff'] == '3'
        assert duplicate['duplicates'] == 'A/near/Radio.c'
        assert 'RTC_Init' in run('--input', out, '--selector', '82')
        assert 'B/best.c' in run('--input', out, '--function', 'Radio')
        assert '0 candidates' in run('--input', out, '--function', 'Radio', '--selector', '82')
        subset = root / 'out/radio.json'
        run('--input', out, '--selector', '0x02F954FC', '--output', subset)
        assert [r['diff'] for r in json.loads(subset.read_text())['candidates']] == [2, 3]
        assert out.read_bytes() == before
        preflight = run('--input', out, '--preflight', '--function', 'Radio')
        assert 'PREFLIGHT function=Radio' in preflight and 'reuse rank=1' in preflight
        assert 'path=C/variant.c' in preflight and 'A/near/Radio.c' in preflight
        empty = run('--input', out, '--preflight', '--function', 'Missing')
        assert 'candidates=0' in empty and 'proceed with a new search' in empty


if __name__ == '__main__':
    test_ledger()
    print('PASS: private candidate ranking, scoped evidence, deduplication and saved queries')
