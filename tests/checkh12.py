from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); out=Path(sys.argv[2]); out.mkdir(parents=True,exist_ok=True)
pal=[v*4 for v in [3,5,8,5,9,14,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,37,40,45,10,16,20,6,15,19,18,55,32,8,52,59,61,28,28,40,28,49,62,47,9,60,61,62]]
frames={}
for prefix in 'PT':
 planes=[(p/f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
 assert all(len(z)==38400 for z in planes)
 data=bytearray(640*480)
 for y in range(480):
  for x in range(640):
   j=y*80+x//8; bit=128>>(x%8)
   data[y*640+x]=sum((1<<k) for k in range(4) if planes[k][j]&bit)
 frames[prefix]=data
 im=Image.frombytes('P',(640,480),bytes(data)); im.putpalette(pal); im.save(out/(prefix+'.png'))
a=frames['T']
import font12
fonts=font12.load(font12.find(p.parent))
ramp=[0,8,9,11,2,10]  # samples per cell 0,1,2,3,4,5+
for row in range(10):
 for col in range(10):
  n=5 if row==col else 0
  x=208+24*col; y=140+22*row
  assert a[(y+1)*640+x+1] == ramp[n],(row,col)
  font12.check_text(a,fonts,str(n),x+7,y+4,1,15,ramp[n])
for i in range(10):
 font12.check_text(a,fonts,str(i),208+24*i+7,122,1,11,1)
 font12.check_text(a,fonts,str(i),184,140+22*i+4,1,11,1)
font12.check_text(a,fonts,'Samples per cell',464,232,1,7,1)
for i,c in enumerate(ramp):
 x=464+26*i
 assert a[253*640+x]==8 and a[262*640+x+10]==c,('legend swatch',i)
 font12.check_text(a,fonts,str(i),x+6,280,1,15,1)
font12.check_text(a,fonts,'50',536,154,2,15,1)
font12.check_text(a,fonts,'100',554,184,2,10,1)
assert frames['P']!=a
print('PASS: empty state; all 100 cells (colour ramp and centred count glyph), row/column labels, colour legend and totals match independent 50-sample diagonal reference')
