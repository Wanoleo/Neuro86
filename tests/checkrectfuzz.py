"""Check sequential clipped rectangle fixture against actual VGA planes."""
from pathlib import Path
from PIL import Image
import csv,sys
p=Path(sys.argv[1]); output=Path(sys.argv[2])
planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
assert all(len(v)==38400 for v in planes)
expected=bytearray(640*480)
with (p/'cases.csv').open(newline='') as f:
 rows=list(csv.DictReader(f))
for r in rows:
 x,y,w,h,c,valid=(int(r[k]) for k in ('x','y','width','height','colour','valid'))
 assert valid == int(x<640 and y<480 and w>0 and h>0 and c<16)
 if valid:
  for yy in range(y,min(480,y+h)):
   start=yy*640+x; end=yy*640+min(640,x+w)
   expected[start:end]=bytes([c])*(end-start)
actual=bytearray(640*480)
for y in range(480):
 for x in range(640):
  i=y*80+x//8; bit=128>>(x%8)
  actual[y*640+x]=sum((1<<k) for k in range(4) if planes[k][i]&bit)
assert actual==expected, next(((i%640,i//640,a,b) for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),None)
pal=[0,0,0,0,0,170,0,170,0,0,170,170,170,0,0,170,0,170,170,85,0,170,170,170,85,85,85,85,85,255,85,255,85,85,255,255,255,85,85,255,85,255,255,255,85,255,255,255]
im=Image.frombytes('P',(640,480),bytes(actual)); im.putpalette(pal); im.save(output)
print(f'PASS: {len(rows)} rectangle acceptance/rejection cases; all 307,200 pixels match independent sequential clipping')
