"""Host model of the candidate 05 Mode 12h text renderer (c12_text).

The runtime copies the printable range (32..126) of the VGA BIOS 8x14 and
8x16 ROM fonts into DGROUP. FONT12.ASM writes those exact bytes to FONT.BIN
(95*14 bytes, then 95*16 bytes), so checkers compare framebuffers against
the same glyphs the application drew, laid out independently here:

  style 0, 1  8x14, advance 8, cell starts at y-2
  style 2     8x16, advance 8, cell starts at y-2
  style 3     8x16 at scale 2, advance 16, cell starts at y-4
  style 4     8x16 smear-bold (row | row>>1, 9 px wide), advance 9, y-2
"""
from pathlib import Path

ADVANCE = {0: 8, 1: 8, 2: 8, 3: 16, 4: 9}


def load(path):
    data = Path(path).read_bytes()
    if len(data) != 95 * 30:
        raise ValueError(f'FONT.BIN must hold 2850 bytes, found {len(data)}')
    f14 = [data[i * 14:(i + 1) * 14] for i in range(95)]
    base = 95 * 14
    f16 = [data[base + i * 16:base + (i + 1) * 16] for i in range(95)]
    return f14, f16


def find(stage):
    """Locate FONT.BIN produced by the guest specimen run."""
    stage = Path(stage)
    for cand in (stage / 'fontcase' / 'FONT.BIN', stage / 'FONT.BIN',
                 stage.parent / 'fontcase' / 'FONT.BIN', stage.parent / 'FONT.BIN'):
        if cand.exists():
            return cand
    raise FileNotFoundError(f'FONT.BIN not found near {stage}')


def width(text, style):
    return len(text) * ADVANCE[style]


def pixels(fonts, text, x, y, style):
    """Yield (px, py) lit by c12_text for printable TEXT at X,Y in STYLE.
    Mirrors the routine's clipping: pixels beyond 639/479 and rows above the
    screen (unsigned wrap) are not drawn; drawing stops at the first
    character whose origin is at or beyond x=640."""
    if not (0 <= x < 640 and 0 <= y < 480) or style not in ADVANCE:
        return
    if len(text) > 127 or any(not 32 <= ord(c) <= 126 for c in text):
        return
    f14, f16 = fonts
    table, rows, scale, top = (f14, 14, 1, y - 2) if style < 2 else (f16, 16, 1, y - 2)
    if style == 3:
        scale, top = 2, y - 4
    cx = x
    for ch in text:
        if cx >= 640:
            break
        glyph = table[ord(ch) - 32]
        for gy in range(rows):
            row = glyph[gy]
            if not row:
                continue
            bits = row << 8
            if style == 4:
                bits |= bits >> 1
            cols = [gx for gx in range(16) if bits & (0x8000 >> gx)]
            for gx in cols:
                for dy in range(scale):
                    for dx in range(scale):
                        px = cx + gx * scale + dx
                        py = top + gy * scale + dy
                        if 0 <= py < 480 and px < 640:
                            yield px, py
        cx += ADVANCE[style]


def draw(buf, fonts, text, x, y, style, colour):
    """Draw into a 640*480 bytearray of colour indices."""
    for px, py in pixels(fonts, text, x, y, style):
        buf[py * 640 + px] = colour


def mask(fonts, text, x, y, style):
    return set(pixels(fonts, text, x, y, style))


def frame(case, prefix):
    """Decode PREFIX0..3.RAW planes into a 640*480 bytearray of indices."""
    planes = [(Path(case) / f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
    assert all(len(p) == 38400 for p in planes), f'{prefix}: plane size'
    data = bytearray(640 * 480)
    for i in range(38400):
        b0, b1, b2, b3 = (p[i] for p in planes)
        for bit in range(8):
            m = 128 >> bit
            data[i * 8 + bit] = (1 if b0 & m else 0) | (2 if b1 & m else 0) | \
                (4 if b2 & m else 0) | (8 if b3 & m else 0)
    return data


def check_text(data, fonts, text, x, y, style, colour, bg):
    """Assert TEXT is rendered exactly: every glyph pixel has COLOUR and every
    other pixel of the text's cell box has BG. Returns the pixel count."""
    lit = mask(fonts, text, x, y, style)
    rows = 14 if style < 2 else 16
    scale = 2 if style == 3 else 1
    top = y - (4 if style == 3 else 2)
    right = min(640, x + width(text, style) + (1 if style == 4 else 0))
    for py in range(max(0, top), min(480, top + rows * scale)):
        for px in range(x, right):
            want = colour if (px, py) in lit else bg
            got = data[py * 640 + px]
            assert got == want, (text, style, px, py, got, want)
    return len(lit)
