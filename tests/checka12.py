"""Learning analytics frames (candidate 05: two charts, separate scales).

Independent AND reference: mistakes 2,3,3,2,1,0; accuracy 25,50,75,50,100,100
over epochs 1..6. Accuracy is plotted at y=220-acc, mistakes at y=352-25*m,
x=200+400*i/5. Every point (3x3 marker) is checked, as are the tick labels,
epoch bounds and summary values, using guest FONT.BIN glyphs.
"""
from pathlib import Path
from PIL import Image
import sys

import font12

p = Path(sys.argv[1]); out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
fonts = font12.load(font12.find(p.parent))
pal = [v * 4 for v in [3,5,8,5,9,14,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,37,40,45,10,16,20,6,15,19,18,55,32,8,52,59,61,28,28,40,28,49,62,47,9,60,61,62]]
frames = {}
for prefix in 'PT':
    data = font12.frame(p, prefix)
    frames[prefix] = data
    im = Image.frombytes('P', (640, 480), bytes(data)); im.putpalette(pal); im.save(out / (prefix + '.png'))
a = frames['T']; b = frames['P']
chk = font12.check_text
checked = 0
for i, (mist, acc) in enumerate(zip([2, 3, 3, 2, 1, 0], [25, 50, 75, 50, 100, 100])):
    x = 200 + (400 * i) // 5
    for y, colour in ((220 - acc, 10), (352 - 25 * mist, 14)):
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                got = a[(y + dy) * 640 + x + dx]
                assert got == colour, ('point', i, x, y, colour, got)
        checked += 1
chk(a, fonts, 'Accuracy %  (0..100)', 176, 97, 1, 15, 1)
chk(a, fonts, 'Mistakes per epoch  (0..4)', 176, 229, 1, 15, 1)
for text, x, y in (('100', 168, 115), ('50', 176, 165), ('0', 184, 215)):
    chk(a, fonts, text, x, y, 1, 7, 1)
for m in range(5):
    chk(a, fonts, str(m), 184, 352 - 25 * m - 5, 1, 7, 1)
chk(a, fonts, '1', 196, 362, 1, 7, 1)
chk(a, fonts, 'Epoch', 380, 362, 1, 7, 1)
chk(a, fonts, '6', 576, 362, 1, 7, 1)
chk(a, fonts, '6', 240, 404, 1, 15, 0)
chk(a, fonts, '100', 400, 404, 1, 15, 0)
chk(a, fonts, 'Converged', 520, 404, 1, 10, 0)
chk(a, fonts, 'Epochs', 152, 404, 1, 7, 0)
chk(b, fonts, 'No training history yet', 168, 140, 1, 14, 1)
assert a != b
print(f'PASS: empty and trained frames; {checked} AND points on separate accuracy and '
      'mistake scales, tick labels, epoch bounds and summary match the independent reference')
