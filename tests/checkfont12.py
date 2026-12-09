"""Candidate 05 type specimen check.

Usage: checkfont12.py FONTCASE FONT12.ASM OUTPUT.png

1. FONT.BIN (the ROM glyphs the renderer copied, dumped by the guest) must
   be a legible typeface: every printable glyph other than space is
   non-empty, glyphs are pairwise distinct, lowercase g j p q y descend
   below the baseline while their neighbours do not, and the confusable
   pairs 0/O, 1/I/l, 5/S, 8/B, 9/g differ in both fonts.
2. The specimen frame S0..S3.RAW must equal, pixel for pixel, a frame laid
   out here from the call list in FONT12.ASM (background, panel and every
   c12_text call) using tests/font12.py.
"""
import re
import sys
from pathlib import Path

from PIL import Image

import font12

case, asm, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
fonts = font12.load(case / 'FONT.BIN')
f14, f16 = fonts

for name, table, rows, base in (('8x14', f14, 14, 11), ('8x16', f16, 16, 12)):
    for i, g in enumerate(table):
        if i == 0:
            assert not any(g), f'{name}: space is not blank'
        else:
            assert any(g), f'{name}: glyph {chr(i + 32)!r} is empty'
    assert len(set(table)) == 95, f'{name}: duplicate glyphs'
    def ink_below(ch):
        return any(table[ord(ch) - 32][base:])
    for ch in 'gjpqy':
        assert ink_below(ch), f'{name}: {ch!r} has no descender'
    for ch in 'acemnorsuvwxz':
        assert not ink_below(ch), f'{name}: {ch!r} drops below the baseline'
    for a, b in ('0O', '1I', '1l', 'Il', '5S', '8B', '9g', '2Z', '6b'):
        assert table[ord(a) - 32] != table[ord(b) - 32], f'{name}: {a} and {b} identical'

# Rebuild the expected frame from the harness source.
src = asm.read_text()
strings = {m.group(1): m.group(2).replace("''", "'")
           for m in re.finditer(r"^(sp\d+) db '((?:[^']|'')*)',0", src, re.M)}
calls = re.findall(r" mov si,offset (sp\d+)\n mov cx,(\d+)\n mov dx,(\d+)\n"
                   r" mov bl,(\d+)\n mov al,(\d+)\n call c12_text", src)
assert calls and len(calls) == len(strings), (len(calls), len(strings))
exp = bytearray(640 * 480)
x, y, w, h = 8, 50, 624, 422
for yy in range(y, y + h):
    for xx in range(x, x + w):
        edge = yy in (y, y + h - 1) or xx in (x, x + w - 1)
        exp[yy * 640 + xx] = 8 if edge else 1
chars = set()
for label, cx, cy, st, col in calls:
    text = strings[label]
    chars.update(text)
    font12.draw(exp, fonts, text, int(cx), int(cy), int(st), int(col))
assert all(chr(c) in chars for c in range(32, 127)), 'specimen omits a character'

planes = [(case / f'S{i}.RAW').read_bytes() for i in range(4)]
assert all(len(p) == 38400 for p in planes)
act = bytearray(640 * 480)
for i in range(38400):
    b = [p[i] for p in planes]
    for bit in range(8):
        m = 128 >> bit
        act[i * 8 + bit] = (b[0] & m and 1) | (b[1] & m and 2) | (b[2] & m and 4) | (b[3] & m and 8)
diff = next(((i % 640, i // 640, a, e) for i, (a, e) in enumerate(zip(act, exp)) if a != e), None)
assert diff is None, f'specimen pixel mismatch at {diff}'

pal_src = (Path(__file__).resolve().parent.parent / 'modern/src/C12PDAT.INC').read_text()
vals = [int(v) for v in re.findall(r'\d+', pal_src.split('c12Palette', 1)[1])][:48]
im = Image.frombytes('P', (640, 480), bytes(act))
im.putpalette([v * 255 // 63 for v in vals])
out.parent.mkdir(parents=True, exist_ok=True)
im.save(out)
print(f'PASS: type specimen ({len(calls)} strings, all 95 printable characters, '
      'styles 0-4) matches every pixel; ROM glyphs have descenders and distinct confusables')
