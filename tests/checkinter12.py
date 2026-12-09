"""Host verification of the INTER12 interaction regression (candidates 04-05).

usage: checkinter12.py CASE_DIR FONT_BIN [PREVIEW_DIR]

The guest (tests/INTER12.ASM) checks engine state after each journey.
This script checks what a person would have seen:
* Knn: the screen at every idle point of the Gate Lab parameter-editing
  journey (frame nn is the screen just before scripted key nn is typed).
  Expected text is laid out here (tests/font12.py) from the ROM glyphs the
  renderer copied (FONT.BIN, dumped by the FONT12 run) and compared pixel
  by pixel at its position, so a draft that is not shown, a missing caret,
  a missing range message, a stale value or a corrupted header fails.
* I<c>/F<c>: the same state drawn as an interaction does (no clear) and
  as a full repaint. They must be byte-identical: anything left behind by
  a previous state (stale text, progress bars, error lines) differs.
"""
from pathlib import Path
import sys

import font12

case, font_bin = Path(sys.argv[1]), Path(sys.argv[2])
preview = Path(sys.argv[3]) if len(sys.argv) > 3 else None
FONTS = font12.load(font_bin)
PAL = [0, 0, 0, 0, 0, 170, 0, 170, 0, 0, 170, 170, 170, 0, 0, 170, 0, 170, 170, 85, 0, 170, 170, 170,
       85, 85, 85, 85, 85, 255, 85, 255, 85, 85, 255, 255, 255, 85, 85, 255, 85, 255, 255, 255, 85,
       255, 255, 255]

failures = []


def fail(msg):
    failures.append(msg)
    print('FAIL ' + msg)


def planes(prefix):
    data = [(case / f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
    assert all(len(p) == 38400 for p in data), prefix
    return data


def frame(prefix):
    data = planes(prefix)
    pix = bytearray(640 * 480)
    for i in range(38400):
        b0, b1, b2, b3 = data[0][i], data[1][i], data[2][i], data[3][i]
        for bit in range(8):
            m = 128 >> bit
            pix[i * 8 + bit] = (b0 & m and 1) | (b1 & m and 2) | (b2 & m and 4) | (b3 & m and 8)
    if preview:
        from PIL import Image
        preview.mkdir(parents=True, exist_ok=True)
        im = Image.frombytes('P', (640, 480), bytes(pix))
        im.putpalette(PAL)
        im.save(preview / f'inter12_{prefix}.png')
    return pix


def text_at(pix, name, x0, y0, s, style, colour):
    """Exact rendering of s at (x0,y0): glyph pixels in colour, all other
    pixels of the cells (including inter-character gaps) not in colour."""
    lit = font12.mask(FONTS, s, x0, y0, style)
    rows = (14 if style < 2 else 16) * (2 if style == 3 else 1)
    top = y0 - (4 if style == 3 else 2)
    bad = 0
    for py in range(top, top + rows):
        for px in range(x0, x0 + font12.width(s, style)):
            if (pix[py * 640 + px] == colour) != ((px, py) in lit):
                bad += 1
    if bad:
        fail(f'{name}: "{s}" not rendered at ({x0},{y0}) in colour {colour} ({bad} pixels differ)')
    else:
        print(f'PASS {name}: "{s}" exact at ({x0},{y0})')


def count(pix, colour, x0, y0, x1, y1):
    return sum(pix[y * 640 + x] == colour for y in range(y0, y1) for x in range(x0, x1))


def border(pix, name, x, y, w, colour, expect):
    """Top edge of an editor box: all colour (active) or none (inactive)."""
    n = count(pix, colour, x + 2, y, x + w - 2, y + 1)
    full = w - 4
    if (n == full) != expect:
        fail(f'{name}: top edge at ({x},{y}) has {n}/{full} pixels of colour {colour}, '
             f'expected {"active" if expect else "inactive"}')
    else:
        print(f'PASS {name}: editor box at ({x},{y}) {"active" if expect else "inactive"}')


# ---- Idle-point frames of the Gate Lab editing journey.
keys = ['g', 'e', '-', '5', 'Tab', '3', 'Tab', '-', '2', 'Tab', '2', '0', '0', 'Enter', 'BS', 'Enter',
        'S', 'Esc', 'Esc', 'Enter']
K = {}
for n in range(len(keys)):
    K[n] = frame(f'K{n:02d}')
print(f'PASS: {len(keys)} idle-point frames captured, one before each typed key')
if (case / 'K200.RAW').exists():
    fail('more idle points than scripted keys')

# The shared header is never damaged by interactions on the gate screen.
hdr = [bytes(K[n][:38 * 640]) for n in range(1, 18)]
if any(h != hdr[0] for h in hdr):
    fail('gate-screen header rows 0-37 differ between idle frames')
else:
    print('PASS: gate-screen header identical in all 17 gate idle frames')
if bytes(K[0][:38 * 640]) != bytes(K[18][:38 * 640]):
    fail('dashboard header differs after visiting the gate lab')
else:
    print('PASS: dashboard header identical before and after the visit')

# Candidate 05 field boxes (x, y, w); text at (x+4, y+5), style 1.
W1, W2, BIAS, CAP = (184, 389, 64), (296, 389, 64), (428, 389, 64), (484, 292, 56)


def at(box):
    return box[0] + 4, box[1] + 5


# E: W1 editor active, value shown with a caret.
border(K[2], 'K02 W1', *W1, 11, True)
text_at(K[2], 'K02 W1 draft', *at(W1), '0', 1, 15)
text_at(K[2], 'K02 caret', at(W1)[0] + 8, at(W1)[1], '_', 1, 11)
# Typed characters are visible while typing (original defect: invisible draft).
text_at(K[3], 'K03 W1 draft', *at(W1), '-', 1, 15)
text_at(K[4], 'K04 W1 draft', *at(W1), '-5', 1, 15)
text_at(K[4], 'K04 caret', at(W1)[0] + 16, at(W1)[1], '_', 1, 11)
# Tab moves focus: W2 active, W1 keeps the draft, inactive.
border(K[5], 'K05 W2', *W2, 11, True)
border(K[5], 'K05 W1', *W1, 11, False)
text_at(K[5], 'K05 W1 kept', *at(W1), '-5', 1, 15)
text_at(K[6], 'K06 W2 draft', *at(W2), '3', 1, 15)
text_at(K[9], 'K09 Bias draft', *at(BIAS), '-2', 1, 15)
border(K[10], 'K10 cap', *CAP, 11, True)
# Out-of-range cap: draft stays, red message, editor stays open.
text_at(K[13], 'K13 cap draft', *at(CAP), '200', 1, 15)
text_at(K[14], 'K14 cap draft kept', *at(CAP), '200', 1, 15)
text_at(K[14], 'K14 range message', 156, 422, 'Out of range 1..100', 1, 12)
border(K[14], 'K14 cap', *CAP, 11, True)
# Backspace corrects; the message is gone.
text_at(K[15], 'K15 cap after Backspace', *at(CAP), '20', 1, 15)
if count(K[15], 12, 140, 410, 630, 440):
    fail('K15: red error text left on screen after correcting the value')
else:
    print('PASS K15: no stale error text after Backspace')
# Enter applies: editor closed, typed parameters on screen.
text_at(K[16], 'K16 cap applied', *at(CAP), '20', 1, 15)
border(K[16], 'K16 cap', *CAP, 11, False)
border(K[16], 'K16 W1', *W1, 11, False)
text_at(K[16], 'K16 W1 applied', *at(W1), '-5', 1, 15)
text_at(K[16], 'K16 Bias applied', *at(BIAS), '-2', 1, 15)
# The diagram shows the same live parameters (w1, w2 on the wires, b).
text_at(K[16], 'K16 diagram w1', 238, 160, '-5', 1, 11)
text_at(K[16], 'K16 diagram w2', 238, 284, '3', 1, 11)
text_at(K[16], 'K16 diagram b', 278, 262, '-2', 1, 11)
# S steps one epoch from the typed model (hand trace: W1 -4, 2 mistakes).
text_at(K[17], 'K17 W1 after step', *at(W1), '-4', 1, 15)
text_at(K[17], 'K17 epoch', 408, 186, '1', 3, 15)
text_at(K[17], 'K17 mistakes', 408, 258, '2', 3, 15)
text_at(K[17], 'K17 status', 516, 262, 'Paused', 1, 14)

# ---- Partial (no-clear) redraws equal full redraws.
cases = {'A': 'gate untrained -> trained AND, cap 9', 'B': 'gate cap editor with range error',
         'C': 'gate edit cancelled, XOR trained to cap', 'D': '2D trained, Y editor with range error',
         'E': '2D point committed', 'G': 'digit prediction -> trained message',
         'H': 'digit error line', 'J': 'digit cleared'}
for c, what in cases.items():
    i, f = planes(f'I{c}'), planes(f'F{c}')
    if i != f:
        pi, pf = frame(f'I{c}'), frame(f'F{c}')
        diff = [k for k in range(640 * 480) if pi[k] != pf[k]]
        xs = [k % 640 for k in diff]
        ys = [k // 640 for k in diff]
        fail(f'{c} ({what}): incremental redraw differs from full redraw in {len(diff)} pixels, '
             f'box ({min(xs)},{min(ys)})-({max(xs)},{max(ys)})')
    else:
        print(f'PASS {c}: incremental redraw identical to full redraw ({what})')

if failures:
    print(f'{len(failures)} failure(s)')
    sys.exit(1)
print('PASS: INTER12 interaction frames')
