#!/usr/bin/env python3
"""Parse every supported data file in extract/files and assert structural consistency.

usage: python3 tools/formats/selfcheck.py            (run from anywhere)
Exits non-zero on the first inconsistency.
"""
import importlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from tools.formats import blz, narc, nitro, sdat  # noqa: E402
from tools.formats.kmsg import Kmsg  # noqa: E402

FILES = ROOT / 'extract' / 'files'
LANGS = ('en', 'fr', 'gr', 'it', 'sp')


def check(label, fn):
    result = fn()
    print(f'ok  {label}: {result}')


def kmsg(name):
    data = (FILES / name).read_bytes()
    k = Kmsg.parse(data)
    assert k.serialize() == data, 'writer round-trip is not byte-exact'
    n = sum(len(v) for v in k.messages.values())
    return f'{len(k.messages)} ids, {n} messages, byte-exact round-trip'


def cmp_file(name):
    items = nitro.load_cmp((FILES / name).read_bytes())
    kinds = {}
    for it in items:
        kinds[it.kind] = kinds.get(it.kind, 0) + 1
    return f'{len(items)} G2D files {kinds}'


def blz_narc(name):
    raw = blz.decompress((FILES / name).read_bytes())
    files = narc.parse(raw)
    for path, blob in files:  # every embedded Nitro-format file must be self-consistent
        if blob[:4] in nitro.KINDS:
            nitro.validate(nitro.parse(blob))
        elif blob[:4] == b'SDAT':
            sdat.parse_sdat(blob)
    return f'{len(raw)} B decompressed, {len(files)} files'


def sound():
    dl = sdat.parse_datalink((FILES / 'knife_sound.bin').read_bytes())
    for w in dl['waves']:
        size = (FILES / w.name.lstrip('\\')).stat().st_size
        assert w.samples in (size, 2 * size - 8), (w, size)
    sd = sdat.parse_sdat((FILES / 'knife_sound.sdat').read_bytes())
    return f'DtLk {len(dl["waves"])} records + CRC ok; SDAT {len(sd["files"])} files'


def nftr():
    n = nitro.parse((FILES / 'font_ltn.nftr').read_bytes())
    assert n.kind == 'NFTR'
    return f'{[t.decode()[::-1] for t, _ in n.blocks]}'


def optional(modname):
    """Run `<modname>.selfcheck()` from a sibling module (owned by its own parser)."""
    try:
        mod = importlib.import_module(f'tools.formats.{modname}')
    except ImportError:
        print(f'--  {modname}: module not present')
        return
    out = mod.selfcheck()
    print(f'ok  {modname}: {out if isinstance(out, str) else "consistent"}')


def main():
    check('all.kmsg', lambda: kmsg('all.kmsg'))
    check('eu.kmsg', lambda: kmsg('eu.kmsg'))
    check('subtask.cmp', lambda: cmp_file('subtask.cmp'))
    for lang in LANGS:
        check(f'subtask_eu_{lang}.cmp', lambda lang=lang: cmp_file(f'subtask_eu_{lang}.cmp'))
    check('m2dres_narc.blz', lambda: blz_narc('m2dres_narc.blz'))
    check('manpages_narc_eu.blz', lambda: blz_narc('manpages_narc_eu.blz'))
    check('font_ltn.nftr', nftr)
    check('knife_sound.{bin,sdat} + *.wave', sound)
    for mod in ('zelbin', 'patbin', 'ntmanual'):
        optional(mod)


if __name__ == '__main__':
    main()
