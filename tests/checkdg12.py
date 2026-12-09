"""Digit Studio frames (candidate 05 layout).

P: model trained and a canvas recognised. Headings, the ten class labels,
   the prediction digit (must equal the single green class label) and the
   winner's bar side are checked against glyphs from the guest FONT.BIN.
W: weights of neuron 4; its independent reference bias is zero, so the
   bias field must show exactly the glyph '0' and nothing after it.
T: training progress overlay: amber label, epoch number and Esc hint.
"""
from pathlib import Path
from PIL import Image
import sys

import font12

stage = Path(sys.argv[1])
out_dir = Path(sys.argv[2])
out_dir.mkdir(parents=True, exist_ok=True)
fonts = font12.load(font12.find(stage.parent))

pal = [v * 4 for v in [
    3,5,8,5,9,14,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,37,40,45,10,16,20,6,15,19,18,55,32,8,52,59,61,28,28,40,28,49,62,47,9,60,61,62
]]
frames = {}
for prefix, name in [('P', 'digit_studio.png'), ('W', 'digit_weights.png'), ('T', 'digit_progress.png')]:
    data = font12.frame(stage, prefix)
    frames[prefix] = data
    im = Image.frombytes('P', (640, 480), bytes(data))
    im.putpalette(pal)
    im.save(out_dir / name)

chk = font12.check_text
p = frames['P']
chk(p, fonts, 'Input canvas 5x7', 156, 97, 4, 15, 1)
chk(p, fonts, 'Training status', 372, 96, 4, 15, 1)
chk(p, fonts, 'Prediction', 372, 170, 4, 15, 1)
chk(p, fonts, 'Trained, epochs:', 372, 116, 1, 10, 1)
winners = []
for i in range(10):
    y = 214 + 16 * i
    lit = font12.mask(fonts, str(i), 374, y, 1)
    colours = {p[py * 640 + px] for px, py in lit}
    assert len(colours) == 1 and colours <= {7, 10}, ('class label', i, colours)
    if colours == {10}:
        winners.append(i)
assert len(winners) == 1, ('exactly one green winner label expected', winners)
best = winners[0]
chk(p, fonts, str(best), 480, 170, 2, 10, 1)
chk(p, fonts, '(top score)', 500, 171, 1, 15, 1)
row = range(214 + 16 * best, 224 + 16 * best)
green = [x for x in range(400, 540) if any(p[y * 640 + x] == 10 for y in row)]
assert green and min(green) >= 471, ('winner bar must be green and positive', green[:3])
for i in range(10):
    rows = range(214 + 16 * i, 224 + 16 * i)
    left = {p[y * 640 + x] for y in rows for x in range(410, 470)} - {1}
    right = {p[y * 640 + x] for y in rows for x in range(471, 532)} - {1}
    assert left <= {12} and right <= {10, 11}, ('bar colours', i, left, right)
    assert not (left and right), ('a score cannot be both negative and positive', i)

w = frames['W']
chk(w, fonts, 'Neuron:', 168, 120, 2, 11, 1)
chk(w, fonts, '4', 248, 120, 2, 15, 1)
chk(w, fonts, '0', 236, 356, 2, 15, 1)
assert all(w[y * 640 + x] == 1 for y in range(354, 370) for x in range(244, 370)), 'extra bias digits'

t = frames['T']
chk(t, fonts, 'Training epoch:', 372, 116, 1, 14, 1)
assert any(t[y * 640 + x] == 15 for y in range(114, 128) for x in range(500, 524)), 'missing epoch number'
chk(t, fonts, 'Esc stops', 544, 116, 1, 7, 1)
print(f'PASS: reconstructed digit_studio.png, digit_weights.png, digit_progress.png; '
      f'prediction {best} matches the single winning label and bar; zero bias glyph exact')
