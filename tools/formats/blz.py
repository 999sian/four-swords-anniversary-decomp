"""Nintendo "bottom LZ" (BLZ) decompressor, the format used by the DS overlay/ARM9 compressor.

Footer (last 8 bytes of the file):
    u24 enc_len   compressed region length, counted from the END of the file
    u8  hdr_len   footer size (8)
    u32 inc_len   decompressed size - compressed size (file length)
Bytes [0, L-enc_len) are stored raw and kept as the first L-enc_len output bytes. The compressed region [L-enc_len, L-hdr_len) is read
*backwards* and written backwards from the end of an output buffer of size L+inc_len.
Flag byte: 8 flags MSB first; 0 = literal byte, 1 = 2-byte back-reference:
    b1 (read first, higher address) = (len-3)<<4 | (disp-3)>>8,  b0 = (disp-3) & 0xff
"""
import struct


class BlzError(ValueError):
    pass


def decompress(data: bytes) -> bytes:
    length = len(data)
    if length < 8:
        raise BlzError('too short')
    inc_len, = struct.unpack_from('<I', data, length - 4)
    if inc_len == 0:
        raise BlzError('inc_len == 0: stream is not compressed')
    hdr_len = data[length - 5]
    enc_len = int.from_bytes(data[length - 8:length - 5], 'little')
    if hdr_len < 8 or enc_len > length or hdr_len > enc_len:
        raise BlzError(f'bad footer hdr_len={hdr_len} enc_len={enc_len}')
    out = bytearray(data) + bytes(inc_len)
    pak, stop, raw = length - hdr_len, length - enc_len, length + inc_len
    raw_stop = stop  # output [0, stop) is the raw prefix, already in place
    try:
        while raw > raw_stop and pak > stop:
            pak -= 1
            flags = data[pak]
            for _ in range(8):
                if raw <= raw_stop:
                    break
                if not flags & 0x80:
                    pak -= 1
                    raw -= 1
                    out[raw] = data[pak]
                else:
                    pak -= 1
                    hi = data[pak]
                    pak -= 1
                    n = (hi >> 4) + 3
                    disp = ((hi & 0xF) << 8 | data[pak]) + 3
                    if raw - n < raw_stop:
                        raise BlzError('output underrun')
                    for _ in range(n):
                        raw -= 1
                        out[raw] = out[raw + disp]
                flags = (flags << 1) & 0xFF
    except IndexError:
        raise BlzError('truncated stream') from None
    if raw != raw_stop or pak != stop:
        raise BlzError(f'stream did not end cleanly: raw={raw} pak-stop={pak - stop}')
    return bytes(out)
