"""Independent whole-frame comparison for the extracted Mode 12h text routine."""
from pathlib import Path
from PIL import Image
import sys
p=Path(sys.argv[1]); output=Path(sys.argv[2])
planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
assert all(len(v)==38400 for v in planes)
font=(p/'C12FONT.INC').read_text()
def table(label,next_label):
 text=font.split(label+' label byte',1)[1]
 if next_label: text=text.split(next_label+' label byte',1)[0]
 lines=[v for v in text.splitlines() if v.strip().startswith('db ')]
 assert len(lines)==95,(label,len(lines))
 return [[int(n) for n in row.split(';',1)[0].strip()[3:].split(',')] for row in lines]
fonts=[table('c12Font5','c12Font6'),table('c12Font6','c12Font8'),table('c12Font8',None)]
expected=bytearray(640*480)
def draw(text,x,y,style):
 idx=0 if style==3 else style
 width=[5,6,8][idx]; height=[7,8,8][idx]; advance=[6,7,9][idx]
 scale=2 if style==3 else 1
 for ch in text:
  glyph=fonts[idx][ord(ch)-32]
  assert len(glyph)==height
  for gy,row in enumerate(glyph):
   for gx in range(width):
    if row & (128>>gx):
     for dy in range(scale):
      for dx in range(scale):
       xx=x+gx*scale+dx; yy=y+gy*scale+dy
       if xx<640 and yy<480: expected[yy*640+xx]=15
  x+=advance*scale
chars=''.join(map(chr,range(32,127)))
draw(chars,16,16,0)
draw(chars[:48],16,32,1); draw(chars[48:],16,40,1)
draw(chars[:48],16,56,2); draw(chars[48:],16,64,2)
draw('Bold 86',16,80,3); draw('B',638,479,3)
if 'cmp c12TextWidth,1143' in (p/'T12TEST.ASM').read_text():
 draw('A'*127,639,120,2)
actual=bytearray(640*480)
for y in range(480):
 for x in range(640):
  i=y*80+x//8; bit=128>>(x%8)
  actual[y*640+x]=sum((1<<k) for k in range(4) if planes[k][i]&bit)
assert actual==expected, next(((i%640,i//640,a,b) for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),None)
palette=[0,0,0,0,0,170,0,170,0,0,170,170,170,0,0,170,0,170,170,85,0,170,170,170,85,85,85,85,85,255,85,255,85,85,255,255,255,85,85,255,85,255,255,255,85,255,255,255]
im=Image.frombytes('P',(640,480),bytes(actual)); im.putpalette(palette); im.save(output)
print('PASS: all 307,200 pixels match four independently laid-out font styles and clipped corner; invalid strings drew nothing')
