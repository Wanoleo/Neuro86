"""Compare decoded frame pixels with the independent gate trace/2D fixtures."""
from pathlib import Path
import sys

stage = Path(sys.argv[1])
def frame(name):
    data = (stage / (name + ".RAW")).read_bytes()
    assert len(data) == 64000
    return lambda x, y: data[320*y+x]

chart = frame("CHART")
for i, (errors, accuracy) in enumerate([(2,25),(3,50),(3,75),(2,50),(1,100),(0,100)]):
    x = 28 + (268*i)//5
    assert chart(x, 158-25*errors) == 14
    assert chart(x+3, 158-accuracy) == 10
plot = frame("PLOT")
for x,y,label in [(-8,1,0),(8,-1,1),(-1,-2,0),(2,2,1),(1,-4,0),(-1,5,1)]:
    assert plot(155+11*x,108-7*y) == (10 if label else 14)
grid, blank, cleared = (frame(x) for x in ("GRID","BLANK","CLEAR"))
assert blank(16,40) == 9 and grid(32,56) == 14 and cleared(32,56) == 9
assert grid(38,63) == 0 and cleared(38,63) == 9
print("PASS: independently located chart/plot markers and grid state pixels")
