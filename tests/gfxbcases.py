"""Create checksum-valid extreme gate models for GFXB12 (host fixture only).

gfxbcase/MODEL.DAT      v1 converged AND, epoch 1, w1=w2=bias=+32767 (20 bytes)
gfxbcase/NEG/MODEL.DAT  v2 paused AND, epoch 1, limit 100, w1=w2=bias=-32768 (22 bytes)
Both satisfy DECISIONS.md D08/D09; signed 16-bit weights are legal values.
"""
from pathlib import Path
import struct
import sys


def model(version, status, weight, limit=None):
    data = bytearray(b'N86M') + bytes([version, 1, 0, status, 2, 1])
    data += struct.pack('<Hhhh', 1, weight, weight, weight)
    if limit is not None:
        data += struct.pack('<H', limit)
    data += struct.pack('<H', sum(data) % 65536)
    return bytes(data)


case = Path(sys.argv[1]) / 'gfxbcase'
(case / 'NEG').mkdir(parents=True)
pos = model(1, 1, 32767)
neg = model(2, 3, -32768, 100)
assert len(pos) == 20 and len(neg) == 22
(case / 'MODEL.DAT').write_bytes(pos)
(case / 'NEG' / 'MODEL.DAT').write_bytes(neg)
print('GFXB12 fixtures', pos.hex(), neg.hex())
