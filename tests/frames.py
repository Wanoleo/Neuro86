from pathlib import Path
import sys
from PIL import Image

source, dest = map(Path, sys.argv[1:3])
palette = bytes.fromhex("000000 0000aa 00aa00 00aaaa aa0000 aa00aa aa5500 aaaaaa 555555 5555ff 55ff55 55ffff ff5555 ff55ff ffff55 ffffff")
for raw in source.glob("*.RAW"):
    data = raw.read_bytes()
    assert len(data) == 64000 and max(data) < 16
    image = Image.frombytes("P", (320, 200), data)
    image.putpalette(palette)
    image.resize((640, 400), Image.Resampling.NEAREST).save(dest / (raw.stem + ".png"))
