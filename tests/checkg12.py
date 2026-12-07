from pathlib import Path
from PIL import Image
import sys

stage = Path(sys.argv[1])
out_dir = Path(sys.argv[2])
out_dir.mkdir(parents=True, exist_ok=True)

pal = [v * 4 for v in [
    2,5,8, 4,9,13, 14,48,29, 6,14,18,
    48,16,19, 29,20,40, 43,32,15, 36,41,45,
    10,16,20, 6,15,19, 15,51,32, 8,49,54,
    55,23,23, 40,28,49, 59,46,22, 55,58,60
]]

for prefix, name in [('P', 'gate_initial.png'), ('Q', 'gate_trained.png'), ('T', 'gate_truth.png')]:
    planes = [(stage / f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
    assert all(len(x) == 38400 for x in planes), f'{prefix} plane size error'
    data = bytearray(640 * 480)
    for y in range(480):
        row_off = y * 80
        for x in range(640):
            b = row_off + (x >> 3)
            mask = 128 >> (x & 7)
            c = 0
            if planes[0][b] & mask: c |= 1
            if planes[1][b] & mask: c |= 2
            if planes[2][b] & mask: c |= 4
            if planes[3][b] & mask: c |= 8
            data[y * 640 + x] = c
    im = Image.frombytes('P', (640, 480), bytes(data))
    im.putpalette(pal)
    im.save(out_dir / name)
print('PASS: reconstructed gate_initial.png, gate_trained.png, gate_truth.png')
