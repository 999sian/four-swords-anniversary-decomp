#!/usr/bin/env python3
"""Four Swords Anniversary Edition save image (dataPub:/savedata/all.dat and backup.dat).

Layout, checksum and fallback logic recovered from the ARM9 (see docs/SAVE_FORMAT.md; every
constant below carries the address that established it).  No real save file was available, so
parsing of *game-written* slots is verified only against the game's own reader code, not data.

  python3 tools/formats/save.py                  # build default image + self-consistency check
  python3 tools/formats/save.py FILE.dat         # parse and verify a save image
  python3 tools/formats/save.py --emulate        # run the ARM9's own 0x02056a28 in unicorn and
                                                 #   diff with build_default_image()  (needs `unicorn`)
  python3 tools/formats/save.py --write FILE.dat # write the default image
"""
import struct
import sys
from pathlib import Path

FILE_SIZE = 0x800                                   # 0x02056738: CheckFreeSpace(0x800) + write(.., 0x800)
BLOCK = 8                                           # 0x020569cc/0x0205657c/0x020566dc: (size>>3) blocks of 8
SIGNATURE = b'A LINK TO THE PAST & 4 SWORDS,64'     # 0x020d852c, exactly 32 bytes
TAG_SAVE = b'S4FT'                                  # 0x54463453 (pool 0x02056b3c/0x020564e0/0x02056558)
TAG_INIT = b'INIT'                                  # 0x54494e49 (pool 0x0205655c)
TAG_DELF = b'DelF'                                  # 0x466c6544 (pool 0x02056554)
MARK_DELF = b'\xff\xff\xff\xff' + TAG_DELF          # 0x020d851c (erased slot)
MARK_INIT = b'\xff\xff\xff\xff' + TAG_INIT          # 0x020d8524 (never written slot)
HEADER_TEMPLATE = TAG_SAVE + bytes(12)              # 0x02117e50 (16 bytes)
HEADER_GOGAMES = b'GoGameS'                         # 0x020dd990, compared at header+9 by 0x020826b0
SLOT_COUNT = 3                                      # 0x020a72f0 sums 3 slots; 0x020a88a8 loops < 3
SLOT_SIZE = 0x50                                    # RAM slot stride 0x50 (0x020a723c) == region size
HEADER_SIZE = 0x10

# Region table @0x020d8550, 8 x 12 bytes = 6 x u16 {size, chk_addr, chk_addr2, data_addr, data_addr2, ff}
# indexed by (i & 7) (0x02056564).  Only indices 3..7 are ever used by the code (sig=3, slots=4..6,
# header=7); indices 0..2 are size 0 and never referenced.
REGION_TABLE = bytes.fromhex(
    '0000 2000 ffff 7000 ffff ffff  0000 2000 ffff c000 ffff ffff  0000 2000 ffff 1001 ffff ffff'
    '2000 ffff ffff 0000 ffff ffff  5000 3000 3000 7000 7000 ffff  5000 4000 4000 c000 c000 ffff'
    '5000 5000 5000 1001 1001 ffff  1000 2000 2000 6000 6000 ffff')
R_SIGNATURE, R_SLOT0, R_HEADER = 3, 4, 7            # slot n -> region (n | 4), 0x020561a4/0x020a723c


def region(i):
    """0x02056564: -> dict(size, chk, chk2, data, data2)"""
    s, c, c2, d, d2, _ = struct.unpack_from('<6H', REGION_TABLE, (i & 7) * 12)
    return dict(size=s, chk=c, chk2=c2, data=d, data2=d2)


def sum16(data):
    """0x02056120: sum of (u16[i] ^ remaining_byte_count) over the buffer, low 16 bits.
    remaining_byte_count starts at len(data) and drops by 2 per halfword."""
    assert len(data) % 2 == 0
    rem, s = len(data), 0
    for (h,) in struct.iter_unpack('<H', data):
        s += h ^ rem
        rem -= 2
    return s & 0xffff


def checksum_block(data):
    """The 8-byte block the game writes at a region's chk address (0x02056a28 tail, 0x0205614c):
    u16 sum, u16 (0x10000-sum)&0xffff, 'S4FT'.  sum = sum16('S4FT') + sum16(data)."""
    s = (sum16(TAG_SAVE) + sum16(data)) & 0xffff
    return struct.pack('<HH4s', s, (0x10000 - s) & 0xffff, TAG_SAVE)


def block_class(block):
    """0x020564e4: 2 = valid-looking S4FT block, 1 = INIT/DelF empty marker, 0 = invalid."""
    a, b, tag = struct.unpack('<HH4s', block)
    if tag == TAG_SAVE:
        return 2 if a + b == 0x10000 else 0         # NB: a checksum of exactly 0 is rejected here
    if tag in (TAG_DELF, TAG_INIT):
        return 1 if a & b == 0xffff else 0
    return 0


def block_verify(block, data):
    """0x02056478: the full check done after block_class==2."""
    s = (sum16(TAG_SAVE) + sum16(data)) & 0xffff
    a, b, tag = struct.unpack('<HH4s', block)
    return a == s and b == (0x10000 - s) & 0xffff and tag == TAG_SAVE


# slot status codes stored at slot+0x47 by 0x020a723c (result of 0x02056160)
ST_OK, ST_ERR, ST_CORRUPT, ST_EMPTY = 0, 1, 6, 8
_ST_NAMES = {0: 'ok', 1: 'error', 3: 'fs-error-3', 4: 'fs-error-4', 6: 'corrupt', 8: 'empty'}


def status_map(fs_result):
    """0x02056e70: FS/free-space result -> save status (0->0, 10->4, 14->3, everything else 1)."""
    return {0: 0, 10: 4, 14: 3}.get(fs_result, 1)


def _write_region_data(img, r, data):
    assert len(data) == r['size'] and r['data'] + len(data) <= len(img)
    img[r['data']:r['data'] + len(data)] = data


def build_default_image():
    """0x02056a28 (Save_InitDefaultImage), byte for byte.  The 0x800 buffer (work area + 0x4b0,
    bss 0x0217689c) is zero at boot and the builder only touches the blocks below.
    [INFERENCE] bss is zeroed by crt0, so the untouched bytes are 0."""
    img = bytearray(FILE_SIZE)
    for i in (6, 5, 4):                                  # INIT markers into the 3 slot chk blocks
        c = region(i)['chk']
        img[c:c + 8] = MARK_INIT
    r = region(R_SIGNATURE)
    _write_region_data(img, r, SIGNATURE)
    hdr = HEADER_TEMPLATE                                # memcpy(0x02171df8, 0x02117e50, 0x10)
    r = region(R_HEADER)
    _write_region_data(img, r, hdr)
    img[r['chk']:r['chk'] + 8] = checksum_block(hdr)
    return bytes(img)


# --- slot content (0x50 bytes; RAM copy at 0x021350b0 + slot*0x50, see docs/SAVE_FORMAT.md) -----
def decode_slot(d):
    assert len(d) == SLOT_SIZE
    name = d[8:0x18].decode('utf-16-le').split('\0')[0]
    return dict(
        flags=struct.unpack_from('<I', d, 0)[0],         # +0x00 unlock/achievement bitfield
        marker=d[4],                                     # +0x04 0x21 when written by 0x020a7410
        bits5=d[5],                                      # +0x05 three 2-bit fields
        counter=struct.unpack_from('<H', d, 6)[0],       # +0x06 (<=999, 10 bits in the WiFi profile)
        name=name,                                       # +0x08 UTF-16LE, 8 code units incl. NUL
        total=struct.unpack_from('<I', d, 0x18)[0],      # +0x18 cumulative (cap 9,999,999)
        acc1c=struct.unpack_from('<I', d, 0x1c)[0],      # +0x1c running sum (0x020490d8)
        acc20=struct.unpack_from('<I', d, 0x20)[0],      # +0x20 running sum
        best24=struct.unpack_from('<I', d, 0x24)[0],     # +0x24 max
        best28=struct.unpack_from('<I', d, 0x28)[0],     # +0x28 max
        flag2c=d[0x2c], flag2d=d[0x2d],                  # +0x2c/+0x2d initialised to 1 (0x020a72b0)
        status_byte=d[0x47],                             # +0x47 0x80 on disk, load status in RAM
        packed48=d[0x48:0x4c])                           # +0x48 4 bytes copied from 0x0212c858[p*4]


def encode_slot(flags=0, bits5=0, counter=0, name='', total=0, acc1c=0, acc20=0, best24=0,
                best28=0, flag2c=1, flag2d=1, packed48=b'\0\0\0\0', marker=0x21, status=0x80):
    """Slot buffer as 0x020a7410 stores it (marker=0x21, status=0x80 set right before the write)."""
    nb = name.encode('utf-16-le')
    assert len(nb) <= 14, 'name is at most 7 UTF-16 units + NUL'
    d = bytearray(SLOT_SIZE)
    struct.pack_into('<I', d, 0, flags)
    d[4], d[5] = marker, bits5
    struct.pack_into('<H', d, 6, counter)
    d[8:8 + len(nb)] = nb
    struct.pack_into('<5I', d, 0x18, total, acc1c, acc20, best24, best28)
    d[0x2c], d[0x2d], d[0x47] = flag2c, flag2d, status
    d[0x48:0x4c] = packed48
    return bytes(d)


# --- image access -----------------------------------------------------------------------------
def write_slot(img, slot, data, header=None):
    """0x0205614c(slot, buf): re-checksum + write the header, then re-checksum + write the slot.
    (The game then calls 0x02056738 to write all.dat then backup.dat from this buffer.)"""
    img = bytearray(img)
    rh = region(R_HEADER)
    hdr = bytes(header) if header is not None else bytes(img[rh['data']:rh['data'] + HEADER_SIZE])
    _write_region_data(img, rh, hdr)
    img[rh['chk']:rh['chk'] + 8] = checksum_block(hdr)
    r = region(slot | 4)
    _write_region_data(img, r, data)
    img[r['chk']:r['chk'] + 8] = checksum_block(data)
    return bytes(img)


def erase_slot(img, slot):
    """0x020561a4: overwrite the slot's chk block with {ffffffff,'DelF'}; slot data stays."""
    img = bytearray(img)
    c = region(slot | 4)['chk']
    img[c:c + 8] = MARK_DELF
    return bytes(img)


def region_status(img, i):
    """0x020565e8 + 0x02056478: -> (status, data).  6 invalid/bad checksum, 8 empty, 0 ok."""
    r = region(i)
    cls = block_class(bytes(img[r['chk']:r['chk'] + 8]))
    if cls == 0:
        return ST_CORRUPT, None
    if cls == 1:
        return ST_EMPTY, None
    data = bytes(img[r['data']:r['data'] + r['size']])
    return (ST_OK, data) if block_verify(bytes(img[r['chk']:r['chk'] + 8]), data) else (ST_CORRUPT, None)


def signature_ok(img):
    """0x0205657c(sig addr, 0x020d852c, 0x20): the only check the boot loader (0x020561d0) does."""
    r = region(R_SIGNATURE)
    return len(img) == FILE_SIZE and bytes(img[r['data']:r['data'] + r['size']]) == SIGNATURE


def load_slot(files, region_idx):
    """0x02056160/0x020562ec: read region `region_idx` from [all.dat, backup.dat] with the game's
    fallback.  Each file is bytes or an int FS error code (read failed).  Returns
    (status, data, rewrite) where rewrite=True means the game rewrites both files afterwards."""
    corrupt = False
    for n, f in enumerate(files):
        if isinstance(f, int):                           # read failed: try the next file
            last = f
            continue
        last = 0
        st, data = region_status(f, region_idx)
        if st == ST_OK:
            return ST_OK, data, n == 1                   # backup used -> 0x02056738 restores all.dat
        if st == ST_EMPTY:
            return ST_EMPTY, None, n == 1
        corrupt = True
    st = ST_CORRUPT if corrupt else status_map(last)
    return st, bytes(region(region_idx)['size']), False   # 0x02015ae4(0,buf,size) zero-fills


def parse_image(img):
    """-> dict describing a save image; never raises on bad content."""
    out = dict(size=len(img), signature_ok=signature_ok(img))
    if len(img) != FILE_SIZE:
        return out
    st, hdr = region_status(img, R_HEADER)
    out['header_status'] = _ST_NAMES[st]
    if hdr:
        out['header'] = dict(magic=hdr[:4], current_slot=hdr[4], reserved=hdr[5:8], tail=hdr[8:16],
                             gogames=hdr[9:16] == HEADER_GOGAMES)
    out['slots'] = []
    for n in range(SLOT_COUNT):
        st, data = region_status(img, n | 4)
        s = dict(index=n, status=_ST_NAMES[st])
        if data:
            s.update(decode_slot(data))
        out['slots'].append(s)
    return out


# --- ARM9 cross-check --------------------------------------------------------------------------
ARM9 = Path(__file__).resolve().parents[2] / 'extract/arm9/arm9.bin'
BASE = 0x02004000


def _rd(a, n):
    return ARM9_BYTES[a - BASE:a - BASE + n]


def crosscheck_constants():
    """Compare every constant in this module with the bytes in arm9.bin (raises on mismatch)."""
    global ARM9_BYTES
    ARM9_BYTES = ARM9.read_bytes()
    w = lambda a: struct.unpack('<I', _rd(a, 4))[0]
    assert _rd(0x020d852c, 32) == SIGNATURE
    assert _rd(0x020d851c, 8) == MARK_DELF and _rd(0x020d8524, 8) == MARK_INIT
    assert _rd(0x02117e50, 16) == HEADER_TEMPLATE
    assert _rd(0x020dd990, 7) == HEADER_GOGAMES
    assert _rd(0x020d8550, 96) == REGION_TABLE
    for a, t in ((0x02056b3c, TAG_SAVE), (0x020564e0, TAG_SAVE), (0x02056558, TAG_SAVE),
                 (0x0205655c, TAG_INIT), (0x02056554, TAG_DELF)):
        assert w(a).to_bytes(4, 'little') == t, hex(a)
    assert w(0x02056560) == 0xffff
    assert b'dataPub:/savedata/all.dat\0' in ARM9_BYTES and b'dataPub:/savedata/backup.dat\0' in ARM9_BYTES
    return True


WORK = 0x021763ec        # work area pointer value (*0x021763ec is the object; buffer at +0x4b0)
HDR_SHADOW = 0x02171df8  # RAM copy of the 0x10-byte header


class _Arm:
    """The real ARM9 code under unicorn.  FS calls and the work-area getter are stubbed."""

    def __init__(self, image, stubs=()):
        from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
        from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_PC, UC_ARM_REG_LR
        self.uc = uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        uc.mem_map(0x02000000, 0x00400000)
        uc.mem_write(BASE, ARM9.read_bytes())
        uc.mem_write(WORK + 0x4b0, image)
        self.calls = []
        stubs = dict(stubs)
        stubs[0x0208da4c] = WORK                          # GetWorkArea

        def hook(u, addr, size, _):
            self.calls.append(addr)
            u.reg_write(UC_ARM_REG_R0, stubs[addr])
            u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))
        for a in stubs:
            uc.hook_add(UC_HOOK_CODE, hook, begin=a, end=a)

    def call(self, entry, r0=0, r1=0, r2=0):
        from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP, UC_ARM_REG_LR
        uc, done = self.uc, 0x02300000
        for reg, v in ((UC_ARM_REG_SP, done - 0x100), (UC_ARM_REG_LR, done), (UC_ARM_REG_R0, r0),
                       (UC_ARM_REG_R1, r1), (UC_ARM_REG_R2, r2)):
            uc.reg_write(reg, v)
        uc.emu_start(entry, done)
        return uc.reg_read(UC_ARM_REG_R0)

    def image(self):
        return bytes(self.uc.mem_read(WORK + 0x4b0, FILE_SIZE))


def emulate_default_builder():
    """Real 0x02056a28 (FS write 0x02056738 stubbed); returns the image it leaves in the buffer."""
    a = _Arm(bytes(FILE_SIZE), {0x02056738: 0})
    a.uc.mem_write(HDR_SHADOW, b'\xa5' * 0x10)            # dirty header shadow: builder must overwrite
    a.call(0x02056a28)
    assert a.calls.count(0x02056738) == 1, 'builder must finish with exactly one EnsureFiles call'
    return a.image()


def emulate_crosschecks(img):
    """Run the game's own sum16 / block classifier / slot writer / slot reader against this module."""
    import random
    rnd = random.Random(1)
    for n in (2, 4, 0x10, 0x20, 0x50):
        for _ in range(25):
            d = bytes(rnd.randrange(256) for _ in range(n))
            a = _Arm(bytes(FILE_SIZE))
            a.uc.mem_write(0x02180000, d)
            assert a.call(0x02056120, 0x02180000, n) == sum16(d)
    for c in (struct.pack('<HH4s', 0, 0, TAG_SAVE), struct.pack('<HH4s', 1, 0xffff, TAG_SAVE),
              struct.pack('<HH4s', 1, 2, TAG_SAVE), MARK_INIT, MARK_DELF,
              struct.pack('<HH4s', 0xf0f0, 0x0f0f, TAG_INIT), struct.pack('<HH4s', 1, 2, b'XXXX')):
        a = _Arm(bytes(FILE_SIZE))
        a.uc.mem_write(0x02180000, c)
        assert a.call(0x020564e4, 0x02180000) == block_class(c), c.hex()
    sl = encode_slot(name='LINK', total=1234, counter=7, flags=0x1040, acc1c=99, packed48=b'\x11\x22\x33\x44')
    hdr = bytes([*TAG_SAVE, 2]) + bytes(11)
    a = _Arm(img, {0x02056738: 0})                        # 0x0205614c(slot=1, buf)
    a.uc.mem_write(HDR_SHADOW, hdr)
    a.uc.mem_write(0x02180000, sl)
    a.call(0x0205614c, 1, 0x02180000)
    written = write_slot(img, 1, sl, header=hdr)
    assert a.image() == written, 'write_slot differs from the real 0x0205614c'
    bad = bytearray(written)
    bad[region(5)['data'] + 9] ^= 1
    for image, want, exp_data in ((written, ST_OK, sl), (bytes(bad), ST_CORRUPT, bytes(SLOT_SIZE)), (img, ST_EMPTY, None)):
        a = _Arm(image, {0x0205663c: 0, 0x02056738: 0})   # 0x02056160(slot=1, buf) with ReadFile stubbed
        a.uc.mem_write(0x02180000, b'\xee' * SLOT_SIZE)
        assert a.call(0x02056160, 1, 0x02180000) == want == region_status(image, 5)[0]
        if exp_data is not None:
            assert bytes(a.uc.mem_read(0x02180000, SLOT_SIZE)) == exp_data


def selfcheck(verbose=True):
    img = build_default_image()
    assert len(img) == FILE_SIZE and signature_ok(img)
    p = parse_image(img)
    assert p['header_status'] == 'ok' and p['header']['magic'] == TAG_SAVE
    assert [s['status'] for s in p['slots']] == ['empty'] * 3
    # worked example of the checksum for the default header
    hs = (sum16(TAG_SAVE) + sum16(HEADER_TEMPLATE)) & 0xffff
    assert img[0x20:0x28] == struct.pack('<HH4s', hs, (0x10000 - hs) & 0xffff, TAG_SAVE)
    # slot write -> read round trip; both files, backup fallback, corruption
    sl = encode_slot(name='LINK', total=1234, counter=7, flags=0x1000)
    img2 = write_slot(img, 1, sl, header=bytes([*TAG_SAVE, 1]) + bytes(11))
    p2 = parse_image(img2)
    assert p2['slots'][1]['status'] == 'ok' and p2['slots'][1]['name'] == 'LINK'
    assert p2['header']['current_slot'] == 1
    bad = bytearray(img2)
    bad[region(5)['data'] + 8] ^= 1                        # flip a name bit
    assert region_status(bad, 5)[0] == ST_CORRUPT
    st, d, rw = load_slot([bytes(bad), img2], 5)          # main corrupt -> backup wins, files rewritten
    assert (st, d, rw) == (ST_OK, sl, True)
    st, d, rw = load_slot([bytes(bad), bytes(bad)], 5)
    assert st == ST_CORRUPT and d == bytes(SLOT_SIZE)
    assert load_slot([0xb, 0xb], 5)[0] == ST_ERR
    assert load_slot([img, img2], 5)[0] == ST_EMPTY        # fresh slot in main file is authoritative
    assert region_status(erase_slot(img2, 1), 5)[0] == ST_EMPTY
    crosscheck_constants()
    if verbose:
        print('default image: %d bytes, signature ok, header chk %04x/%04x ok, 3 slots empty'
              % (len(img), hs, (0x10000 - hs) & 0xffff))
        print('constants cross-checked against arm9.bin: OK')
    try:
        emu = emulate_default_builder()
    except ImportError:
        print('unicorn not installed: skipped running the real ARM code (pip install unicorn)')
    else:
        assert emu == img, 'emulated 0x02056a28 output differs from build_default_image()'
        emulate_crosschecks(img)
        if verbose:
            print('unicorn: real 0x02056a28 image == build_default_image() (%d bytes identical)' % len(img))
            print('unicorn: real sum16 0x02056120 (125 random buffers), block classifier 0x020564e4 (7 cases),')
            print('         slot writer 0x0205614c and slot reader 0x02056160 (ok/corrupt/empty) == this module')
    return img


def main(argv):
    if len(argv) > 1 and argv[1] == '--write':
        Path(argv[2]).write_bytes(build_default_image())
        return 0
    if len(argv) > 1 and argv[1] == '--emulate':
        selfcheck()
        return 0
    if len(argv) > 1:
        p = parse_image(Path(argv[1]).read_bytes())
        for k, v in p.items():
            print(k, v)
        return 0
    img = selfcheck()
    print(img[:0x80].hex(' ', 16))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
