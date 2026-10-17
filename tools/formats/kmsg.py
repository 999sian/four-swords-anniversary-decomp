"""KMSG message archive (`all.kmsg`, `eu.kmsg`) parser and writer.

File layout (all little-endian):

    0x00  "KMSG"
    0x04  u32 version            (1)
    0x08  u32 group_count        (220)
    0x0c  u32 reserved           (0)
    0x10  group_count * 0x54-byte groups
    ....  message data, every message padded with zeros to a 4-byte boundary

Group (0x54 bytes):

    u32 message_id               (strictly increasing across the table)
    10 * { u32 offset, u32 size } one slot per language, (0, 0) = language absent

Slot index = language (order of the `subtask_<region>_<lang>.cmp` name table in the ARM9):
    0 ja, 1 en_us, 2 en_eu, 3 de, 4 fr_eu, 5 fr_us, 6 es_eu, 7 es_us, 8 it, 9 nl

Message = command stream. Slot 0 is UTF-16LE, all others UTF-8. `0x7f` (a UTF-16 unit in ja, a
byte elsewhere) escapes a command; in byte mode the escape is followed by a zero pad byte when
needed to make the u16 opcode even-aligned (offset relative to message start). The opcode is a
u16, arguments are u16s. Op 0x12 (ruby) takes a NUL-terminated UTF-16LE string instead.
The stream ends with op 0x00 (no padding after it).
"""
import struct
from pathlib import Path

LANGS = ('ja', 'en_us', 'en_eu', 'de', 'fr_eu', 'fr_us', 'es_eu', 'es_us', 'it', 'nl')
GROUP_SIZE = 0x54
TABLE_OFFSET = 0x10
ESC = 0x7f
RUBY = 0x12

# opcode -> (name, number of u16 args). Arg counts are verified against the ARM9 interpreter's
# table at 0x020de674 (used by the command reader at 0x020a2634); names are inferred from usage.
OPS = {
    0x00: ('end', 0),
    0x01: ('nl', 0),
    0x02: ('page', 1),
    0x03: ('pause', 1),
    0x04: ('close', 0),
    0x05: ('end_mode', 1),
    0x06: ('choice', 0),
    0x07: ('style', 1),
    0x08: ('icon', 1),
    0x09: ('num', 1),
    0x0a: ('button', 1),
    0x0b: ('space', 1),
    0x0c: ('var', 1),
    0x0d: ('num_ex', 3),
    0x0e: ('choices', 0),
    0x0f: ('op0f', 0),   # ARM9 dispatches 0x0f/0x10 but neither occurs in any file
    0x10: ('op10', 1),
    0x11: ('color', 1),
    0x12: ('ruby', None),
    0x13: ('ruby_end', 0),
}


class KmsgError(ValueError):
    pass


def decode_message(blob: bytes, lang: int):
    """Bytes -> list of tokens. Token = str (text) or tuple (opcode, *args); ruby arg is a str."""
    tokens, text, i = [], bytearray(), 0
    ja = lang == 0
    step = 2 if ja else 1

    def flush():
        if text:
            tokens.append(text.decode('utf-16le' if ja else 'utf-8'))
            text.clear()

    while True:
        if i + step > len(blob):
            raise KmsgError('message not terminated by op 0')
        if blob[i:i + step] != (b'\x7f\x00' if ja else b'\x7f'):
            text += blob[i:i + step]
            i += step
            continue
        flush()
        i += step
        if not ja:
            i += i & 1
        op = struct.unpack_from('<H', blob, i)[0]
        i += 2
        if op not in OPS:
            raise KmsgError(f'unknown opcode {op:#x} at {i - 2:#x}')
        n = OPS[op][1]
        if n is None:  # ruby: NUL-terminated UTF-16LE
            j = i
            while blob[j:j + 2] != b'\0\0':
                j += 2
            tokens.append((op, blob[i:j].decode('utf-16le')))
            i = j + 2
        else:
            tokens.append((op,) + struct.unpack_from(f'<{n}H', blob, i))
            i += 2 * n
        if op == 0:
            break
    if i != len(blob):
        raise KmsgError(f'{len(blob) - i} trailing bytes after op 0')
    return tokens


def encode_message(tokens, lang: int) -> bytes:
    out = bytearray()
    ja = lang == 0
    for t in tokens:
        if isinstance(t, str):
            out += t.encode('utf-16le' if ja else 'utf-8')
            continue
        out += b'\x7f\x00' if ja else b'\x7f'
        if not ja:
            out += b'\0' * (len(out) & 1)
        out += struct.pack('<H', t[0])
        if t[0] == RUBY:
            out += t[1].encode('utf-16le') + b'\0\0'
        else:
            out += struct.pack(f'<{len(t) - 1}H', *t[1:])
    return bytes(out)


class Kmsg:
    """`messages[id][lang_index] = tokens` (absent languages missing from the inner dict)."""

    def __init__(self, messages, version=1, reserved=0):
        self.messages, self.version, self.reserved = messages, version, reserved

    @classmethod
    def parse(cls, data: bytes):
        magic, version, count, reserved = struct.unpack_from('<4sIII', data, 0)
        if magic != b'KMSG':
            raise KmsgError(f'bad magic {magic!r}')
        messages, spans = {}, []
        for g in range(count):
            base = TABLE_OFFSET + g * GROUP_SIZE
            mid, *slots = struct.unpack_from('<I20I', data, base)
            langs = {}
            for lang in range(10):
                off, size = slots[2 * lang:2 * lang + 2]
                if size:
                    spans.append((off, size))
                    langs[lang] = decode_message(data[off:off + size], lang)
            messages[mid] = langs
        # consistency: messages tile [end of table, EOF) in offset order with only zero pad to 4
        spans.sort()
        pos = TABLE_OFFSET + count * GROUP_SIZE
        for off, size in spans:
            if off != pos:
                raise KmsgError(f'gap/overlap at {pos:#x} -> {off:#x}')
            pos = (off + size + 3) & ~3
            if any(data[off + size:pos]):
                raise KmsgError(f'non-zero padding at {off + size:#x}')
        if pos != len(data):
            raise KmsgError(f'{len(data) - pos} unexplained trailing bytes')
        if list(messages) != sorted(set(messages)):
            raise KmsgError('message ids not strictly increasing')
        return cls(messages, version, reserved)

    def serialize(self) -> bytes:
        count = len(self.messages)
        head = struct.pack('<4sIII', b'KMSG', self.version, count, self.reserved)
        table, body = bytearray(), bytearray()
        pos = TABLE_OFFSET + count * GROUP_SIZE
        for mid, langs in self.messages.items():
            slots = []
            for lang in range(10):
                if lang in langs:
                    blob = encode_message(langs[lang], lang)
                    slots += [pos + len(body), len(blob)]
                    body += blob + b'\0' * (-len(blob) & 3)
                else:
                    slots += [0, 0]
            table += struct.pack('<I20I', mid, *slots)
        return head + bytes(table) + bytes(body)

    @classmethod
    def load(cls, path):
        return cls.parse(Path(path).read_bytes())


def render(tokens) -> str:
    """Human-readable single-string form: text verbatim, `\\n` for op 1, `{name arg,...}` else."""
    out = []
    for t in tokens:
        if isinstance(t, str):
            out.append(t.replace('{', '{{'))
        elif t[0] == 1:
            out.append('\\n')
        elif t[0] == 0:
            pass
        else:
            args = ' ' + ','.join(map(str, t[1:])) if len(t) > 1 else ''
            out.append('{' + OPS[t[0]][0] + args + '}')
    return ''.join(out)
