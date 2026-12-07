"""Compare plotted 2D boundary pixels with a separately trained model."""
from pathlib import Path
import sys
train = [(-8,-4,0),(7,2,1),(2,-5,0),(-2,6,1),(-3,1,0),(4,-1,1),(0,-3,0),(0,4,1)]
w1 = w2 = bias = 0
for epoch in range(100):
    errors = 0
    for x, y, label in train:
        error = label - int(w1*x+w2*y+bias >= 0)
        w1 += error*x
        w2 += error*y
        bias += error
        errors += abs(error)
    if errors == 0:
        break
assert errors == 0 and w2 != 0
frame = (Path(sys.argv[1])/'UI16.RAW').read_bytes()
assert len(frame) == 64000
checked = 0
for x_pixel in range(-40, 41, 10):
    # Axis pixels are 11 horizontal and 7 vertical per feature unit.
    # Python int() truncates toward zero, matching 8086 IDIV.
    y_pixel = 108 + int(7*(w1*x_pixel + 11*bias)/(11*w2))
    if x_pixel == 0:  # The axis deliberately overlays this boundary pixel.
        continue
    assert frame[y_pixel*320+155+x_pixel] == 11, (x_pixel, y_pixel)
    checked += 1
print(f'PASS: {checked} decision-boundary pixels match independent model ({w1}, {w2}, {bias})')
