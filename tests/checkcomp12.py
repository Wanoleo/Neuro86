"""Compare every Mode 12h aligned-fill pixel with independent geometry."""
from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); out=Path(sys.argv[2])
planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
assert all(len(v)==38400 for v in planes)
data=bytearray(640*480)
is_rect_test=(p/'R12TEST.ASM').exists()
has_benchmark=(p/'RECT.BIN').exists()
for y in range(480):
 for x in range(640):
  index=y*80+x//8; mask=128>>(x%8)
  c=sum(1<<i for i in range(4) if planes[i][index]&mask)
  expected=3 if 16<=x<624 and 8<=y<64 else 15 if y==479 and 632<=x<640 else 0
  if is_rect_test:
   if 3<=x<16 and 3<=y<10: expected=5
   if 20<=x<23 and 10<=y<12: expected=0
   if 32<=x<96 and 80<=y<90: expected=10
   if 637<=x<640 and 478<=y<480: expected=14
   if has_benchmark and 1<=x<639 and 100<=y<300: expected=9
  assert c==expected,(x,y,c,expected)
  data[y*640+x]=c
palette=[0,0,0,0,0,170,0,170,0,0,170,170,170,0,0,170,0,170,170,85,0,170,170,170,85,85,85,85,85,255,85,255,85,85,255,255,255,85,85,255,85,255,255,255,85,255,255,255]
im=Image.frombytes('P',(640,480),bytes(data)); im.putpalette(palette); im.save(out)
print('PASS: all 307,200 pixels match independently specified valid rectangles; rejected inputs made no visible changes')
