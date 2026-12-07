from pathlib import Path
from PIL import Image
p=Path('build/f12dialog02'); a=[(p/f'D{i}.RAW').read_bytes() for i in range(4)]
assert all(len(z)==38400 for z in a)
d=bytes(sum((1<<k) for k in range(4) if a[k][y*80+x//8]&(128>>(x%8))) for y in range(480) for x in range(640))
im=Image.frombytes('P',(640,480),d); im.putpalette([v*4 for v in [2,5,8,4,9,13,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,36,41,45,10,16,20,6,15,19,15,51,32,8,49,54,55,23,23,40,28,49,59,46,22,55,58,60]]); im.save('evidence/mode12/f12dialog02.png')

