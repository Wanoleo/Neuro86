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

for prefix, name in [('P', 'plot_2d.png'), ('T', 'plot_table.png')]:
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
    if prefix == 'P':
        # Independently train the documented fixture, then check rendered
        # training markers and sampled decision-boundary pixels.
        train = [(-8,-4,0),(7,2,1),(2,-5,0),(-2,6,1),(-3,1,0),(4,-1,1),(0,-3,0),(0,4,1)]
        w1 = w2 = bias = 0
        for _ in range(100):
            errors = 0
            for x, y, label in train:
                delta = label - int(w1*x + w2*y + bias >= 0)
                w1 += delta*x
                w2 += delta*y
                bias += delta
                errors += abs(delta)
            if not errors:
                break
        assert not errors and w2 != 0
        for x, y, label in train:
            assert data[(232-12*y)*640+292+12*x] == (10 if label else 12), (x,y,label)
        for x in (260,280,300,320):
            # 8086 IDIV truncates toward zero.
            y = 232 - int(-(w1*(x-292) + 12*bias)/w2)
            assert data[y*640+x] == 11, ('boundary',x,y)
        print(f'PASS: eight actual training markers and boundary samples match independent weights ({w1}, {w2}, {bias})')
print('PASS: reconstructed plot_2d.png, plot_table.png')
