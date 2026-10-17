"""NARC (Nitro archive) parser: header, BTAF file allocation table, BTNF name table, GMIF data.

    NARC header  "NARC" u16 bom(0xfffe) u16 version(0x100) u32 file_size u16 header_size(0x10) u16 nblocks(3)
    BTAF         "BTAF" u32 size, u16 file_count, u16 reserved, file_count*{u32 start,u32 end} (rel. to GMIF data)
    BTNF         "BTNF" u32 size, directory table + name entries (standard NitroFS FNT)
    GMIF         "GMIF" u32 size, file data

`parse(data)` returns a list of (path, bytes); names come from the FNT, with `file_%04d` when the
FNT is the empty "no names" form.
"""
import struct


class NarcError(ValueError):
    pass


def _fnt_names(fnt: bytes, nfiles: int):
    """Return {file_id: 'dir/name'} from a NitroFS name table (empty if no names present)."""
    if len(fnt) < 8:
        return {}
    ndirs = struct.unpack_from('<H', fnt, 6)[0]
    dirs = [struct.unpack_from('<IHH', fnt, 8 * i) for i in range(ndirs)]
    names = {}

    def walk(dir_index, prefix):
        sub_off, fid, _ = dirs[dir_index]
        p = sub_off
        while True:
            tag = fnt[p]
            p += 1
            if tag == 0:
                return
            n = tag & 0x7F
            name = fnt[p:p + n].decode('ascii')
            p += n
            if tag & 0x80:
                child = struct.unpack_from('<H', fnt, p)[0] & 0xFFF
                p += 2
                walk(child, prefix + name + '/')
            else:
                names[fid] = prefix + name
                fid += 1

    walk(0, '')
    return names


def parse(data: bytes):
    magic, bom, ver, size, hdr, nblocks = struct.unpack_from('<4sHHIHH', data, 0)
    if magic != b'NARC' or bom != 0xFFFE:
        raise NarcError(f'bad NARC header {magic!r} {bom:#x}')
    if size != len(data):
        raise NarcError(f'file size field {size} != {len(data)}')
    pos, blocks = hdr, {}
    for _ in range(nblocks):
        tag, bsize = struct.unpack_from('<4sI', data, pos)
        blocks[tag] = data[pos + 8:pos + bsize]
        pos += bsize
    if pos != len(data):
        raise NarcError(f'{len(data) - pos} unexplained bytes after last block')
    if set(blocks) != {b'BTAF', b'BTNF', b'GMIF'}:
        raise NarcError(f'unexpected blocks {sorted(blocks)}')
    fat, gmif = blocks[b'BTAF'], blocks[b'GMIF']
    count = struct.unpack_from('<H', fat, 0)[0]
    if len(fat) != 4 + 8 * count:
        raise NarcError('BTAF size mismatch')
    names = _fnt_names(blocks[b'BTNF'], count)
    files, last = [], 0
    for i in range(count):
        start, end = struct.unpack_from('<II', fat, 4 + 8 * i)
        if start < last or end < start or end > len(gmif):
            raise NarcError(f'file {i}: bad range {start:#x}-{end:#x}')
        last = end
        files.append((names.get(i, f'file_{i:04d}'), gmif[start:end]))
    if len(gmif) - last > 16 or len(set(gmif[last:])) > 1:  # trailing fill (0xff, 16 bytes, in m2dres)
        raise NarcError(f'{len(gmif) - last} unreferenced GMIF bytes')
    return files
