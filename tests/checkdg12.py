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

for prefix, name in [('P', 'digit_studio.png'), ('W', 'digit_weights.png'), ('T', 'digit_progress.png')]:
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
    if prefix == 'T':
        assert any(data[y*640+x] == 14 for y in range(112,120) for x in range(372,462)), 'missing training label'
        assert any(data[y*640+x] == 15 for y in range(112,120) for x in range(480,510)), 'missing epoch number'
    if prefix == 'W':
        # Neuron 4's independent reference bias is zero; verify its rendered glyph
        # and ensure no stray extra digits follow it.
        font_file = stage / 'C12FONT.INC'
        if not font_file.exists():
            font_file = stage.parent / 'C12FONT.INC'
        font = font_file.read_text().split('c12Font8 label byte', 1)[1]
        glyphs = [line for line in font.splitlines() if line.strip().startswith('db ')]
        zero = [int(v) for v in glyphs[ord('0')-32].split(';',1)[0].strip()[3:].split(',')]
        for gy, row in enumerate(zero):
            for gx in range(8):
                pixel = data[(356+gy)*640+236+gx]
                assert pixel == (15 if row & (128 >> gx) else 1), ('bias glyph', gx, gy, pixel)
        assert all(data[y*640+x] == 1 for y in range(356,364) for x in range(245,300)), 'extra bias digits'
print('PASS: reconstructed digit_studio.png, digit_weights.png')
