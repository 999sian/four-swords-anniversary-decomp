#!/usr/bin/env python3
"""ARM7i inventory merge: loop entries rejoin their bodies, tail calls stay apart, pools are owned."""
import struct

from arm7i_inventory import merge


def main():
    words = [0xea000000,              # 02f88000 b 02f88008 (loop entry)
             0xe4c01001,              # 02f88004 strb r1, [r0], #1 (loop body, unowned by Ghidra)
             0xe3520000, 0xe2422001,  # 02f88008 cmp r2, #0; sub r2, r2, #1
             0x1afffffb, 0xe12fff1e,  # 02f88010 bne 02f88004; bx lr
             0xe59f0000, 0xe12fff1e,  # 02f88018 ldr r0, [pc]; bx lr
             0x12345678,              # 02f88020 literal pool word
             0xea000000, 0x00000000,  # 02f88024 b 02f8802c (tail call over unowned data)
             0xe12fff1e]              # 02f8802c bx lr
    images = [(0x03040000, bytes(16)), (0x02f88000, struct.pack(f'<{len(words)}I', *words))]
    found = {a: dict(address=a, size=s, mode='arm') for a, s in
             [(0x02f88000, 4), (0x02f88008, 16), (0x02f88018, 8), (0x02f88024, 4), (0x02f8802c, 4)]}
    rows = merge(found, [], images)
    assert [(r['address'], r['size']) for r in rows] == [
        (0x02f88000, 24), (0x02f88018, 12), (0x02f88024, 4), (0x02f8802c, 4)], rows
    print('ARM7i inventory merge: PASS')


if __name__ == '__main__':
    main()
