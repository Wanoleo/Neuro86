"""Validate and reconstruct actual Mode 12h dashboard focus frames."""
from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); out=Path(sys.argv[2]); out.mkdir(parents=True,exist_ok=True)
assert (p/'ATTR.BIN').read_bytes()==bytes(range(16))
pal=(p/'PALETTE.BIN').read_bytes(); assert len(pal)==48
expected=bytes([2,5,8,4,9,13,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,36,41,45,10,16,20,6,15,19,15,51,32,8,49,54,55,23,23,40,28,49,59,46,22,55,58,60])
assert pal==expected
frames=[]
for prefix in ('P','Q'):
 planes=[(p/f'{prefix}{i}.RAW').read_bytes() for i in range(4)]
 assert all(len(v)==38400 for v in planes)
 data=bytearray(640*480)
 for y in range(480):
  for x in range(640):
   j=y*80+x//8; bit=128>>(x%8)
   data[y*640+x]=sum((1<<i) for i in range(4) if planes[i][j]&bit)
 frames.append(data)
 im=Image.frombytes('P',(640,480),bytes(data)); im.putpalette([v*4 for v in pal]); im.save(out/f'{prefix}.png')
a,b=frames
for x,y,c0,c1 in [(144,160,11,8),(392,160,8,11),(144,248,8,8),(392,336,8,8),(0,0,1,1),(0,456,1,1)]:
 assert (a[y*640+x],b[y*640+x])==(c0,c1),(x,y,a[y*640+x],b[y*640+x])
assert a!=b
if (p/'D12ICON.INC').exists():
 for x,y in [(159,176),(408,175),(160,264),(408,279),(160,352),(408,351)]:
  assert a[y*640+x]==11, ('missing icon pixel',x,y)
 print('PASS: six distinct navigation icon locations contain their expected graphics')
print('PASS: actual 640x480 VGA frames, six-card geometry, palette and focus transition')
