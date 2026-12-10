"""Check captures from real Mode 13h navigation, plus the no-argument launch."""
from pathlib import Path
import sys

stage = Path(sys.argv[1])
def frame(name):
    data = (stage / name).read_bytes()
    assert len(data) == 64000, name
    return data

assert (stage / "DEFAULT.TAG").read_text().strip() == "PASS"
for name in ("DEFAULT.LOG", "DESKTOP.LOG"):
    assert (stage / name).read_bytes() == b"", name
assert (stage / "MODEL.DAT").read_bytes() == Path("tests/expected/T04/AND.BIN").read_bytes()
frames = [frame(f"UI{i:02}.RAW") for i in range(40)]
assert frames[0] == frames[4] == frames[38]
assert frames[2] != frames[3] and frames[21] != frames[23]
assert frames[8] != frames[9] != frames[10]
assert frames[32] != frames[33]
assert frames[37] == frames[39]
matrix = frames[35]
for actual in range(10):
    for prediction in range(10):
        # Outside number glyph, inside filled heatmap cell.
        x, y = 48+16*prediction+13, 56+8*actual+4
        assert matrix[320*y+x] == (9 if actual==prediction else 8)
assert frames[29][40*320+32] == 14
assert frames[31][40*320+32] == 9
assert len(set(frame("PROGRESS.RAW"))) >= 4
print("PASS: 40 desktop states, training metrics, heatmap cells, drawing, storage, silent output and default launch/exit")
