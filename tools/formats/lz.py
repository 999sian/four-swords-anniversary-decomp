"""Nintendo LZ77 decompressors (BIOS-style headers): type 0x10 (LZ10) and 0x11 (LZ11)."""
import struct


class LzError(ValueError):
    pass


def decompress(data: bytes, offset: int = 0, exact: bool = False):
    """Decompress LZ10/LZ11 at data[offset:]. Returns (bytes, consumed_input_length).

    With exact=True raises unless the stream ends within the input without overrun.
    """
    kind = data[offset]
    if kind not in (0x10, 0x11):
        raise LzError(f'not LZ10/LZ11: type byte {kind:#x} at {offset:#x}')
    size = int.from_bytes(data[offset + 1:offset + 4], 'little')
    pos = offset + 4
    if size == 0 and kind == 0x11:
        size = struct.unpack_from('<I', data, pos)[0]
        pos += 4
    out = bytearray()
    try:
        while len(out) < size:
            flags = data[pos]
            pos += 1
            for bit in range(8):
                if len(out) >= size:
                    break
                if not flags & (0x80 >> bit):
                    out.append(data[pos])
                    pos += 1
                    continue
                b0 = data[pos]
                if kind == 0x10:
                    b1 = data[pos + 1]
                    pos += 2
                    n, disp = (b0 >> 4) + 3, ((b0 & 0xF) << 8 | b1) + 1
                else:
                    t = b0 >> 4
                    if t == 0:
                        n = ((b0 & 0xF) << 4 | data[pos + 1] >> 4) + 0x11
                        disp = ((data[pos + 1] & 0xF) << 8 | data[pos + 2]) + 1
                        pos += 3
                    elif t == 1:
                        n = ((b0 & 0xF) << 12 | data[pos + 1] << 4 | data[pos + 2] >> 4) + 0x111
                        disp = ((data[pos + 2] & 0xF) << 8 | data[pos + 3]) + 1
                        pos += 4
                    else:
                        n = t + 1
                        disp = ((b0 & 0xF) << 8 | data[pos + 1]) + 1
                        pos += 2
                if disp > len(out):
                    raise LzError('back-reference before start of output')
                for _ in range(n):
                    out.append(out[-disp])
    except IndexError:
        raise LzError('truncated LZ stream') from None
    if len(out) != size:
        raise LzError(f'output overrun: {len(out)} != {size}')
    if exact and pos > len(data):
        raise LzError('input overrun')
    return bytes(out), pos - offset
