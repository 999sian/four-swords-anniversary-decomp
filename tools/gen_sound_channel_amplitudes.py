#!/usr/bin/env python3
"""Generate the channel volume initializer described in docs/SEMANTIC_DATA_BATCH3.md."""
import hashlib
from pathlib import Path

OUTPUT = Path(__file__).resolve().parents[1] / 'src/data/generated/sound_channel_amplitudes.inc'
EXPECTED_SHA256 = '23f9a4739634a8efaf331affbd056dc0584e315fa26d31541a107529b3224660'


def amplitude(db):
    if db in (-121, -61, -1):
        return 126
    divisor = 16 if db < -240 else 4 if db < -120 else 2 if db < -60 else 1
    return min(127, round(128 * 10 ** (db / 200) * divisor))


if __name__ == '__main__':
    values = bytes(amplitude(db) for db in range(-723, 1))
    if hashlib.sha256(values).hexdigest() != EXPECTED_SHA256:
        raise ValueError('channel amplitudes differ from the verified PAL/USA/JPN bytes')
    text = ''.join('    ' + ', '.join(map(str, values[i:i + 16])) + ',\n'
                   for i in range(0, len(values), 16))
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT.write_text(text, encoding='ascii')
