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
a=frames['T']; b=frames['P']
# Independent AND reference: mistakes 2,3,3,2,1,0; accuracy 25,50,75,50,100,100.
checked=0
for i,(mist,acc) in enumerate(zip([2,3,3,2,1,0],[25,50,75,50,100,100])):
 x=196+(384*i)//5
 for y,color in [(336-50*mist,14),(336-2*acc,10)]:
  # The accuracy series is drawn second and covers a coincident mistake point.
  if color == 14 and 50*mist == 2*acc:
   continue
  assert a[y*640+x]==color,('curve',i,x,y,color,a[y*640+x])
  checked += 1
# Both ends and the axis title must be visible below the plotted curve.
for x0,x1 in [(192,198),(372,402),(568,580)]:
 assert any(a[y*640+x] == 7 for y in range(350,358) for x in range(x0,x1)), ('missing epoch-axis label',x0)
assert a!=b
print(f'PASS: empty and trained frames; {checked} visible AND curve points match independent epoch reference (coincident points overlap)')
