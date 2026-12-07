"""Generate the assembly include and split manifest from original 5x7 glyphs."""
from pathlib import Path
import random

ROOT = Path(__file__).resolve().parents[1]
SEED = 86
GLYPHS = (
    "01110/10001/10011/10101/11001/10001/01110",
    "00100/01100/00100/00100/00100/00100/01110",
    "01110/10001/00001/00010/00100/01000/11111",
    "11110/00001/00001/01110/00001/00001/11110",
    "00010/00110/01010/10010/11111/00010/00010",
    "11111/10000/10000/11110/00001/00001/11110",
    "01110/10000/10000/11110/10001/10001/01110",
    "11111/00001/00010/00100/01000/01000/01000",
    "01110/10001/10001/01110/10001/10001/01110",
    "01110/10001/10001/01111/00001/00001/01110",
)


def generate():
    rng = random.Random(SEED)
    seen = set()
    classes = []
    for glyph in GLYPHS:
        base = glyph.replace("/", "")
        positions = list(range(35))
        rng.shuffle(positions)
        patterns = []
        for index in [None, *positions]:
            pixels = list(base)
            if index is not None:
                pixels[index] = str(1 - int(pixels[index]))
            pattern = "".join(pixels)
            if pattern not in seen:
                seen.add(pattern)
                patterns.append(pattern)
            if len(patterns) == 25:
                break
        assert len(patterns) == 25
        classes.append(patterns)
    asm = ["; Seed 86. Original glyph, then unique single-pixel toggles."]
    manifest = ["split,label,pixels"]
    for split, indices in [("train", range(20)), ("test", range(20, 25))]:
        asm.append(f"{split}Digits label byte")
        for index in indices:
            for digit, patterns in enumerate(classes):
                pixels = patterns[index]
                assert len(pixels) == 35 and set(pixels) == {"0", "1"}
                asm.append("db " + ",".join(pixels) + f",{digit}")
                manifest.append(f"{split},{digit},{pixels}")
        asm.append(f"{split}DigitEnd label byte")
    (ROOT / "src/digitdat.inc").write_text("\n".join(asm) + "\n", encoding="ascii")
    (ROOT / "fixtures/digits.csv").write_text("\n".join(manifest) + "\n", encoding="ascii")


if __name__ == "__main__":
    generate()
