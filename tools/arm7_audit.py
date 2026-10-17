#!/usr/bin/env python3
"""Evidence that extract/arm7/arm7.bin has no game-specific code: inventories of every place an ARM7
image can attach custom behaviour to the SDK.  Everything is read from the raw image (objdump for
decoding, no Ghidra/dsd needed); function names/ranges come from docs/decomp/w3_arm7.tsv.

  python3 tools/arm7_audit.py            # prints the inventories, exit 1 if a check fails

Inventories
  pxi     every call of PXI_SetFifoRecvCallback(tag, cb): the tag, and which function cb is in
  thread  every call of OS_CreateThread(th, entry, ...): the entry function
  irq     every call of OS_SetIrqFunction(mask, cb)
  strings printable strings >= 4 chars, plus a search for the game code / title
Controls: a synthetic image with an extra PXI call must produce one more row (see --selftest).
"""
import pathlib
import re
import struct
import subprocess
import sys
import tempfile

from build_paths import tool_path
ROOT = pathlib.Path(__file__).resolve().parent.parent
IMG = ROOT / 'extract/arm7/arm7.bin'
TSV = ROOT / 'docs/decomp/w3_arm7.tsv'
BLK_OFF, BLK_RAM, BLK_LEN = 0x5b4, 0x037C0000, 0x2529c
NAMES = {'PXI_SetFifoRecvCallback': 0x037C79A8, 'OS_CreateThread': 0x037C4D20,
         'OS_SetIrqFunction': 0x037C4178}
# SDK-defined PXI tags (pxi.h; 0x12..0x18 are TWL additions) -- anything else would be a custom channel.
SDK_TAGS = {4: 'NVRAM', 5: 'RTC', 6: 'TOUCHPANEL', 7: 'SOUND', 8: 'PM', 9: 'MIC', 10: 'WM', 11: 'FS',
            12: 'OS', 13: 'CTRDG', 14: 'CARD', 15: 'WVR', 0x12: 'TWL', 0x15: 'TWL', 0x17: 'TWL', 0x18: 'SNDEX'}


def load_funcs():
    out = []
    for line in TSV.read_text().splitlines():
        if line.startswith('#') or not line.strip():
            continue
        f = line.split('\t')
        out.append((int(f[0], 16), int(f[1]), f[3], f[4]))     # addr size mode... see classify: cols
    return sorted(out)


def disasm(img):
    with tempfile.TemporaryDirectory() as t:
        p = pathlib.Path(t) / 'blk.bin'
        p.write_bytes(img[BLK_OFF:BLK_OFF + BLK_LEN])
        txt = subprocess.run([tool_path("objdump"), "-D", "-b", "binary", "-marm",
                              f"--adjust-vma={BLK_RAM:#x}", str(p)], capture_output=True, text=True, check=True).stdout
    ins = []
    for l in txt.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f]{8} \t(.*)', l)
        if m:
            ins.append((int(m.group(1), 16), m.group(2).split('@')[0].strip()))
    return ins


def reg_value(ins, i, reg, img, back=12):
    """Value of `reg` at ins[i] if defined by mov #imm / ldr =const within `back` straight-line insns."""
    for j in range(i - 1, max(-1, i - back), -1):
        a, t = ins[j]
        if re.match(r'(bl|b|bx|blx|beq|bne|b\w\w)\s', t) and not t.startswith(('bic', 'bfc')):
            return None
        m = re.match(rf'mov\s+{reg}, #(-?\d+|0x[0-9a-f]+)$', t)
        if m:
            return int(m.group(1), 0)
        m = re.match(rf'ldr\s+{reg}, \[pc, #(\d+)\]', t)
        if m:
            o = a + 8 + int(m.group(1))
            return struct.unpack_from('<I', img, BLK_OFF + o - BLK_RAM)[0]
        if re.match(rf'\w+\s+{reg},', t) and not t.startswith(('str', 'cmp', 'tst')):
            return None
    return None


def containing(funcs, addr):
    best = None
    for f in funcs:
        if f[0] <= addr:
            best = f
    return best


def calls(ins, target):
    pat = re.compile(rf'bl\s+{target:#x}$')
    return [i for i, (a, t) in enumerate(ins) if pat.match(t)]


def inventory(img, funcs, ins):
    rows = {'pxi': [], 'thread': [], 'irq': []}
    for i in calls(ins, NAMES['PXI_SetFifoRecvCallback']):
        rows['pxi'].append((ins[i][0], reg_value(ins, i, 'r0', img), reg_value(ins, i, 'r1', img)))
    for i in calls(ins, NAMES['OS_CreateThread']):
        rows['thread'].append((ins[i][0], None, reg_value(ins, i, 'r1', img)))
    for i in calls(ins, NAMES['OS_SetIrqFunction']):
        rows['irq'].append((ins[i][0], reg_value(ins, i, 'r0', img), reg_value(ins, i, 'r1', img)))
    return rows


def show(rows, funcs):
    bad = 0
    for kind, rs in rows.items():
        print(f'== {kind}: {len(rs)} call sites')
        for site, a, cb in rs:
            f = containing(funcs, site)
            c = containing(funcs, cb) if cb else None
            note = ''
            if kind == 'pxi':
                note = SDK_TAGS.get(a, 'NOT AN SDK TAG')
                bad += a not in SDK_TAGS
            print(f'  {site:#010x} in {f[3] if f else "?":32} arg={a if a is None else hex(a)} '
                  f'cb={cb if cb is None else hex(cb)} ({c[3] if c else "?"}) {note}')
    return bad


def strings(img):
    s = [m for m in re.finditer(rb'[\x20-\x7e]{6,}', img)]
    print(f'== strings >=6 printable chars: {len(s)}')
    for m in s:
        print(f'  {m.start():#08x} {m.group().decode()!r}')
    for k in (b'KQ9', b'9QK', b'ZELDA', b'Zelda', b'Four', b'FOUR', b'LEGEND', b'Legend'):
        print(f'  search {k!r}: {"FOUND at %#x" % img.find(k) if k in img else "absent"}')


def main():
    img = IMG.read_bytes()
    funcs = load_funcs()
    ins = disasm(img)
    rows = inventory(img, funcs, ins)
    bad = show(rows, funcs)
    strings(img)
    if '--selftest' in sys.argv:
        # control: append a fake registration with tag 0x33 into a copy; the audit must flag it
        fake = bytearray(img)
        # first PXI call site: overwrite the `mov r0,#imm` two-three insns before it
        site = rows['pxi'][0][0]
        for j in range(3, 12, 1):
            off = BLK_OFF + site - BLK_RAM - 4 * j
            w = struct.unpack_from('<I', fake, off)[0]
            if (w & 0xfffff000) == 0xe3a00000:
                struct.pack_into('<I', fake, off, 0xe3a00033)
                break
        r2 = inventory(bytes(fake), funcs, disasm(bytes(fake)))
        assert any(a == 0x33 for _, a, _ in r2['pxi']), 'selftest control failed to change the inventory'
        print('selftest: control image shows tag 0x33 -> OK')
    print('RESULT:', 'FAIL' if bad else 'no non-SDK PXI tag registered')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
