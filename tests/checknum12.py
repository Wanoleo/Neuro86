"""Compare signed-number output against independent decimal strings and VGA pixels."""
from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); output=Path(sys.argv[2])
planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
assert all(len(v)==38400 for v in planes)
lines=(p/'C12FONT.INC').read_text().split('c12Font8 label byte',1)[1].strip().splitlines()
glyphs=[[int(n) for n in row.split(';',1)[0].strip()[3:].split(',')] for row in lines]
assert len(glyphs)==95
expected=bytearray(640*480)
for value,y in [(0,16),(1,32),(-1,48),(32767,64),(-32768,80)]:
 for index,ch in enumerate(str(value)):
  for gy,row in enumerate(glyphs[ord(ch)-32]):
   for gx in range(8):
    if row & (128>>gx): expected[(y+gy)*640+16+index*9+gx]=15
actual=bytearray(640*480)
for y in range(480):
 for x in range(640):
  i=y*80+x//8; bit=128>>(x%8)
  actual[y*640+x]=sum((1<<k) for k in range(4) if planes[k][i]&bit)
assert actual==expected, next(((i%640,i//640,a,b) for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),None)
pal=[0,0,0,0,0,170,0,170,0,0,170,170,170,0,0,170,0,170,170,85,0,170,170,170,85,85,85,85,85,255,85,255,85,85,255,255,255,85,85,255,85,255,255,255,85,255,255,255]
im=Image.frombytes('P',(640,480),bytes(actual)); im.putpalette(pal); im.save(output)
print('PASS: signed decimal 0, 1, -1, 32767 and -32768 match every framebuffer pixel; invalid arguments drew nothing')
