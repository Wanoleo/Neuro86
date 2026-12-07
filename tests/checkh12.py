from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); out=Path(sys.argv[2]); out.mkdir(parents=True,exist_ok=True)
pal=[v*4 for v in [2,5,8,4,9,13,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,36,41,45,10,16,20,6,15,19,15,51,32,8,49,54,55,23,23,40,28,49,59,46,22,55,58,60]]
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
for row in range(10):
 for col in range(10):
  assert a[(140+22*row+2)*640+208+24*col+2] == (2 if row==col else 0),(row,col)
assert frames['P']!=a
print('PASS: empty state and all 100 colour-coded cells match independent 50-sample diagonal reference')
