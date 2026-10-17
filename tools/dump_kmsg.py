#!/usr/bin/env python3
"""Dump a KMSG message archive, one block per message id with one line per language.

usage: python3 tools/dump_kmsg.py extract/files/all.kmsg [-l LANG[,LANG]] [-i ID] [-o out.txt]

Text is printed verbatim, line breaks as `\\n`, other commands as `{name args}` (see
tools/formats/kmsg.py and docs/DATA_FORMATS.md). Ruby (furigana) is `{ruby reading}base{ruby_end}`.
"""
import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools.formats.kmsg import LANGS, Kmsg, render  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('file')
    ap.add_argument('-l', '--lang', help='comma list of: ' + ','.join(LANGS))
    ap.add_argument('-i', '--id', type=int, help='only this message id')
    ap.add_argument('-o', '--out', help='write to file instead of stdout')
    a = ap.parse_args()

    langs = a.lang.split(',') if a.lang else LANGS
    bad = [x for x in langs if x not in LANGS]
    if bad:
        ap.error(f'unknown language {bad}')

    kmsg = Kmsg.load(a.file)
    lines = []
    for mid, per_lang in kmsg.messages.items():
        if a.id is not None and mid != a.id:
            continue
        lines.append(f'[{mid}]')
        for name in langs:
            if LANGS.index(name) in per_lang:
                lines.append(f'  {name:5} {render(per_lang[LANGS.index(name)])}')
    text = '\n'.join(lines) + '\n'
    if a.out:
        Path(a.out).write_text(text)
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
