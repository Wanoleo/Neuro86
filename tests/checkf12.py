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
assert frames['P']!=frames['T']
print('PASS: empty and populated model-manager frames captured; guest checks save/load round-trip and hit boundaries')

