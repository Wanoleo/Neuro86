"""Host verification of the INTER12 interaction regression (candidate 04).

usage: checkinter12.py CASE_DIR FONT_INC [PREVIEW_DIR]

The guest (tests/INTER12.ASM) checks engine state after each journey.
This script checks what a person would have seen:
* Knn: the screen at every idle point of the Gate Lab parameter-editing
  journey (frame nn is the screen just before scripted key nn is typed).
  Expected text is rendered here from the font tables in C12FONT.INC and
  compared pixel by pixel at its position, so a draft that is not shown,
  a missing caret, a missing range message, a stale value or a corrupted
  header fails.
* I<c>/F<c>: the same state drawn as an interaction does (no clear) and
  as a full repaint. They must be byte-identical: anything left behind by
  a previous state (stale text, progress bars, error lines) differs.
"""
from pathlib import Path
import sys

case, font_inc = Path(sys.argv[1]), Path(sys.argv[2])
preview = Path(sys.argv[3]) if len(sys.argv) > 3 else None
text = font_inc.read_text()


def font(name, nxt):
    body = text.split(f'{name} label byte', 1)[1]
    if nxt:
        body = body.split(f'{nxt} label byte', 1)[0]
    rows = [r.split(';', 1)[0].strip() for r in body.strip().splitlines()]
    glyphs = [[int(n) for n in r[3:].split(',')] for r in rows if r.startswith('db')]
    assert len(glyphs) == 95, (name, len(glyphs))
    return glyphs


F5 = font('c12Font5', 'c12Font6')
# Style 3 is the 5x7 font at scale 2: every column and row doubled.
F5X2 = [[sum(((r >> (7 - b)) & 1) * (3 << (14 - 2 * b)) for b in range(8)) for r in g for _ in (0, 1)]
        for g in F5]
# style: (glyphs, width, rows, advance, msb)
STYLE = {0: (F5, 5, 7, 6, 0x80), 1: (font('c12Font6', 'c12Font8'), 6, 8, 7, 0x80),
         2: (font('c12Font8', None), 8, 8, 9, 0x80), 3: (F5X2, 16, 14, 12, 0x8000)}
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
    glyphs, width, rows, advance, msb = STYLE[style]
    bad = 0
    for i, ch in enumerate(s):
        g = glyphs[ord(ch) - 32]
        for gy in range(rows):
            for gx in range(advance):
                on = gx < width and bool(g[gy] & (msb >> gx))
                if (pix[(y0 + gy) * 640 + x0 + i * advance + gx] == colour) != on:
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

W1, W2, BIAS, CAP = (187, 389, 58), (281, 389, 58), (391, 389, 58), (549, 68, 44)
# E: W1 editor active, value shown with a caret.
border(K[2], 'K02 W1', *W1, 11, True)
text_at(K[2], 'K02 W1 draft', 190, 393, '0', 2, 15)
text_at(K[2], 'K02 caret', 199, 393, '_', 2, 11)
# Typed characters are visible while typing (original defect: invisible draft).
text_at(K[3], 'K03 W1 draft', 190, 393, '-', 2, 15)
text_at(K[4], 'K04 W1 draft', 190, 393, '-5', 2, 15)
text_at(K[4], 'K04 caret', 208, 393, '_', 2, 11)
# Tab moves focus: W2 active, W1 keeps the draft, inactive.
border(K[5], 'K05 W2', *W2, 11, True)
border(K[5], 'K05 W1', *W1, 11, False)
text_at(K[5], 'K05 W1 kept', 190, 393, '-5', 2, 15)
text_at(K[6], 'K06 W2 draft', 284, 393, '3', 2, 15)
text_at(K[9], 'K09 Bias draft', 394, 393, '-2', 2, 15)
border(K[10], 'K10 cap', *CAP, 11, True)
# Out-of-range cap: draft stays, red message, editor stays open.
text_at(K[13], 'K13 cap draft', 552, 72, '200', 1, 15)
text_at(K[14], 'K14 cap draft kept', 552, 72, '200', 1, 15)
text_at(K[14], 'K14 range message', 156, 420, 'Out of range, allowed 1..100', 0, 12)
border(K[14], 'K14 cap', *CAP, 11, True)
# Backspace corrects; the message is gone.
text_at(K[15], 'K15 cap after Backspace', 552, 72, '20', 1, 15)
if count(K[15], 12, 140, 410, 630, 440):
    fail('K15: red error text left on screen after correcting the value')
else:
    print('PASS K15: no stale error text after Backspace')
# Enter applies: editor closed, typed parameters on screen.
text_at(K[16], 'K16 cap applied', 552, 72, '20', 1, 15)
border(K[16], 'K16 cap', *CAP, 11, False)
border(K[16], 'K16 W1', *W1, 11, False)
text_at(K[16], 'K16 W1 applied', 190, 394, '-5', 2, 15)
text_at(K[16], 'K16 Bias applied', 394, 394, '-2', 2, 15)
# S steps one epoch from the typed model (hand trace: W1 -4, 2 mistakes).
text_at(K[17], 'K17 W1 after step', 190, 394, '-4', 2, 15)
text_at(K[17], 'K17 epoch', 408, 184, '1', 3, 15)
text_at(K[17], 'K17 mistakes', 408, 256, '2', 3, 15)
text_at(K[17], 'K17 status', 516, 256, 'Paused', 1, 14)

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
