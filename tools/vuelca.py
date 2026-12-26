#!/usr/bin/env python3
"""Dump a PAL ARM9/ARM9i unit's ROM and object bytes, relocations and optional Capstone disassembly."""
import ss

try:
    import capstone
except ImportError:
    capstone = None


def dump(addr, thumb, body, rom, records):
    """Compile and dump both sides of every function (redirect stdout to save)."""
    decoder = None
    if capstone and thumb is not None:
        mode = capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM
        decoder = capstone.Cs(capstone.CS_ARCH_ARM, mode)
    for side, data in [('ROM', rom), ('OBJ', body)]:
        print(f'  {side}:')
        off = 0
        while off < len(data):
            chunk = data[off:off+4]
            record = records.get(off) if side == 'OBJ' else None
            text = ''
            if off in records and records[off][0] == ss.cm.R_ARM_ABS32:
                text = '.word' if record else '.word ; object pool offset'
            elif decoder:
                ins = next(iter(decoder.disasm(chunk, addr + off)), None)
                if ins:
                    chunk = chunk[:ins.size]
                    text = f'{ins.mnemonic} {ins.op_str}'
                elif thumb:
                    chunk = chunk[:2]
            elif thumb and not record:
                chunk = chunk[:2]
            if record:
                text += f' ; reloc={record[0]} {record[2]}'
            print(f'    +{off:04x}  {chunk.hex():8}  {text}')
            off += len(chunk)


if __name__ == '__main__':
    raise SystemExit(ss.main(dump))
