"""Secondary search heuristic, not a decoder or an equivalence check."""
from struct import Struct

_ARM = Struct('<I')
_THUMB = Struct('<H')


def _arm_regs(w):
    # Common data processing and single transfers. Keep conditions, shifts,
    # immediates and offsets; leave miscellaneous encodings unclassified.
    group = (w >> 25) & 7
    if group == 0:
        if w & 0x90 == 0x90 or w & 0x01900000 == 0x01000000:
            return 0
        return 0xff00f | (0xf00 if w & 0x10 else 0)
    if group in (1, 2):
        return 0xff000
    if group == 3 and not w & 0x10:
        return 0xff00f
    return 0


def _thumb_regs(w):
    if 0x1800 <= w < 0x1c00 or 0x5000 <= w < 0x6000:
        return 0x1ff  # three low registers
    if w < 0x2000 or 0x4000 <= w < 0x4400 or 0x6000 <= w < 0x9000:
        return 0x3f  # two low registers
    if 0x4400 <= w < 0x4700:
        return 0xff  # high-register operations
    if 0x2000 <= w < 0x4000 or 0x4800 <= w < 0x5000 or 0x9000 <= w < 0xb000:
        return 0x700  # register plus immediate
    return 0


def penalty(actual: bytes, expected: bytes, thumb: bool) -> int:
    """Charge 1 for a register change, 2 for an adjacent swap, 4 otherwise."""
    if actual == expected:
        return 0
    word, registers = (_THUMB, _thumb_regs) if thumb else (_ARM, _arm_regs)
    width = word.size
    common = min(len(actual), len(expected))
    end = common - common % width
    score = 4 * abs(len(actual) - len(expected)) // width
    score += sum(actual[i] != expected[i] for i in range(end, common))
    i = 0
    while i < end:
        a, = word.unpack_from(actual, i)
        b, = word.unpack_from(expected, i)
        i += width
        if a == b:
            continue
        if i < end and word.unpack_from(actual, i)[0] == b and word.unpack_from(expected, i)[0] == a:
            score += 2
            i += width
        elif (a ^ b) & ~(registers(a) & registers(b)) == 0:
            score += 1
        else:
            score += 4
    return score
