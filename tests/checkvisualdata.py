"""Inspect data-derived markers and labels in the graphical framebuffer."""
from pathlib import Path
import sys
stage = Path(sys.argv[1])
gate = (stage / 'UI08.RAW').read_bytes()
assert sum(b != 0 for b in gate[160*320:168*320]) > 20, 'missing last-epoch mistakes'
empty = (stage / 'UI01.RAW').read_bytes()[80*320:88*320]
active = (stage / 'UI19.RAW').read_bytes()[80*320:88*320]
assert sum(b != 0 for b in empty) > 20 and active != empty, 'missing storage model information'
plot = (stage / 'UI16.RAW').read_bytes()
assert len(plot) == 64000
for x, y, label in [(-8,-4,0),(7,2,1),(2,-5,0),(-2,6,1),(-3,1,0),(4,-1,1),(0,-3,0),(0,4,1)]:
    assert plot[(108-7*y)*320+155+11*x] == (13 if label else 12), (x,y,label)
# Parameter labels and their values occupy the strip to the right of the plot.
assert sum(plot[y*320+x] != 0 for y in range(64,120) for x in range(264,320)) > 50
heat = (stage / 'UI35.RAW').read_bytes()
# Synthetic-data notice and dynamically summed sample count occupy rows 21/22.
for y0 in (168,176):
    assert sum(heat[y*320+x] != 0 for y in range(y0,y0+8) for x in range(16,304)) > 20, y0
print('PASS: training-point markers, parameter panel, sample count and synthetic notice')
