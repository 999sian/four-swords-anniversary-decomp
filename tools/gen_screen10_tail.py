#!/usr/bin/env python3
"""Extract only the non-code data at the end of the Screen10 carve."""
import argparse
import hashlib

from codegen_matrix import MODULES, ROOT

START = {'pal': 0x020C8CFC, 'usa': 0x020C8CDC, 'jpn': 0x020C8D18}
SHA256 = 'ef245fe055eb9872a5354067f30e8e4884965ca64a08a33dc88685ed0a1c663b'


def generate(region):
    module = MODULES['arm9' if region == 'pal' else f'arm9-{region}']
    with (ROOT / module['rom']).open('rb') as image:
        image.seek(START[region] - module['base'])
        data = image.read(228)
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise ValueError(f'{region}: Screen10 data SHA-256 mismatch in {module["rom"]}')
    output = ROOT / 'build/private' / region / 'Screen10_TextTail.inc'
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(''.join(f"    dcd 0x{int.from_bytes(data[i:i+4], 'little'):08x}\n"
                               for i in range(0, len(data), 4)).encode('ascii'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('regions', nargs='+', choices=START)
    for region in parser.parse_args().regions:
        generate(region)
