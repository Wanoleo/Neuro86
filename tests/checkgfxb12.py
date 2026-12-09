"""Host verification of GFXB12 boundary frames (independent expected values).

usage: checkgfxb12.py CASE_DIR FONT_BIN [PREVIEW_DIR]
Text is laid out with tests/font12.py from the ROM glyphs the guest renderer
copied (FONT.BIN from the FONT12 specimen run).
Expected numbers are derived here from the fixture weights, not read from
the guest: AND inputs (1,1) with w1=w2=bias=32767 score 98301; the paused
-32768 model's single row-3 update has score -98304 and leaves -32767
parameters, whose (1,1) score is -98301.
"""
from pathlib import Path
import sys

import font12

case, font_bin = Path(sys.argv[1]), Path(sys.argv[2])
preview = Path(sys.argv[3]) if len(sys.argv) > 3 else None
FONTS = font12.load(font_bin)


def frame(prefix):
    planes = [(case / f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
    assert all(len(p) == 38400 for p in planes), prefix
    pix = bytearray(640 * 480)
    for y in range(480):
        for x in range(640):
            i, bit = y * 80 + x // 8, 128 >> (x % 8)
            pix[y * 640 + x] = sum(1 << k for k in range(4) if planes[k][i] & bit)
    if preview:
        from PIL import Image
        pal = [0, 0, 0, 0, 0, 170, 0, 170, 0, 0, 170, 170, 170, 0, 0, 170, 0, 170, 170, 85, 0, 170, 170, 170,
               85, 85, 85, 85, 85, 255, 85, 255, 85, 85, 255, 255, 255, 85, 85, 255, 85, 255, 255, 255, 85,
               255, 255, 255]
        preview.mkdir(parents=True, exist_ok=True)
        im = Image.frombytes('P', (640, 480), bytes(pix))
        im.putpalette(pal)
        im.save(preview / f'gfxb12_{prefix}.png')
    return pix


failures = []


def check_text(pix, name, x0, y0, value, style, colour, limit=640):
    s = str(value)
    expected = font12.mask(FONTS, s, x0, y0, style)
    rows = 14 if style < 2 else 16
    right = min(x0 + font12.width(s, style) + 8, limit)
    bad = [(px, py) for py in range(y0 - 2, y0 - 2 + rows) for px in range(x0, right)
           if (pix[py * 640 + px] == colour) != ((px, py) in expected)]
    if bad:
        failures.append(f'{name}: rendered pixels differ from "{s}" at {bad[0]} ({len(bad)} pixels)')
        print('FAIL ' + failures[-1])
    else:
        print(f'PASS {name}: "{s}" exact at ({x0},{y0})')


def check_bar(pix, name, y, value, colour):
    mag = min(abs(value), 28) * 2
    yy = y + 5
    if value > 0:
        ok = mag and all(pix[yy * 640 + px] == colour for px in range(471, 471 + mag)) and pix[yy * 640 + 471 + mag] != colour
    elif value < 0:
        ok = all(pix[yy * 640 + px] == 12 for px in range(470 - mag, 470)) and pix[yy * 640 + 469 - mag] != 12
    else:
        ok = pix[yy * 640 + 469] not in (10, 11, 12) and pix[yy * 640 + 471] not in (10, 11, 12)
    if not ok:
        failures.append(f'{name}: bar for {value} not {mag} pixels')
    else:
        print(f'PASS {name}: bar {mag} px for {value}')


g = frame('G')
check_text(g, 'gate score +32767 model', 348, 422, 98301, 1, 15, 420)
n = frame('N')
check_text(n, 'gate score after real update', 348, 422, -98301, 1, 15, 420)
i = frame('I')
check_text(i, 'inspector Sum', 520, 132 + 3 * 34, -98304, 2, 15, 624)
check_text(i, 'inspector Bias part', 520, 132, -32768, 2, 15, 624)
check_text(i, 'inspector W1*X1 part', 520, 166, -32768, 2, 15, 624)
check_text(i, 'inspector W2*X2 part', 520, 200, -32768, 2, 15, 624)
d = frame('D')
scores = [-2147483648, 2147483647, -32768, 32768, 0, -1, 1, 98301, -98304, -59]
best = None  # GFXB12 sets dTie=1: no winner colour on any row
check_text(d, 'digit tie message', 480, 171, 'Tie: no winner', 1, 14, 623)
for k, v in enumerate(scores):
    y = 214 + 16 * k
    colour = 10 if k == best else 15
    check_text(d, f'digit score {k}', 534, y, v, 1, colour, 623)
    check_bar(d, f'digit bar {k}', y, v, 10 if k == best else 11)
    assert all(d[py * 640 + 623] == 11 for py in range(163, 375)), 'score text crossed the panel border'


legacy = (case / 'L.RAW').read_bytes()
bios = (case / 'FONT.BIN').read_bytes()
assert len(legacy) == 64000 and len(bios) == 1024


def legacy_text(row, col, colour=7):
    out = ''
    while col < 40:
        cell = [[legacy[(row * 8 + gy) * 320 + col * 8 + gx] == colour for gx in range(8)] for gy in range(8)]
        if not any(any(r) for r in cell):
            break
        match = [c for c in '-0123456789' if all(cell[gy][gx] == bool(bios[ord(c) * 8 + gy] & (0x80 >> gx))
                                                for gy in range(8) for gx in range(8))]
        if len(match) != 1:
            return out + '?'
        out += match[0]
        col += 1
    return out


for name, row, col in [('legacy inspector score', 9, 2), ('legacy inspector Sum', 11, 27)]:
    got = legacy_text(row, col)
    if got != '-98304':
        failures.append(f'{name}: decoded "{got}", expected "-98304"')
    else:
        print(f'PASS {name}: "-98304" decoded from Mode 13h frame with the guest BIOS font')

if failures:
    for f in failures:
        print('FAIL ' + f)
    sys.exit(1)
print('PASS: GFXB12 extreme loaded-model, update-trace and 32-bit digit-score frames')
