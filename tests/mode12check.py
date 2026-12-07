from pathlib import Path
from PIL import Image
from struct import unpack
import sys
p=Path(sys.argv[1]) if len(sys.argv)>1 else Path('build/mode12test01')
dest=Path(sys.argv[2]) if len(sys.argv)>2 else Path('evidence/mode12/prototype.png')
planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
assert all(len(x)==38400 for x in planes)
data=bytearray(640*480)
for y in range(480):
 for x in range(640):
  b=y*80+x//8; mask=128>>(x%8)
  data[y*640+x]=sum((1<<i) for i in range(4) if planes[i][b]&mask)
for x,y,c in [(0,0,1),(16,8,3),(16,63,3),(32,88,11),(32,95,8),(160,300,10),(32,400,1)]:
 actual=data[y*640+x]
 assert actual==c,(x,y,actual,c)
pal=[0,0,0, 0,0,170, 0,170,0, 0,170,170, 170,0,0, 170,0,170, 170,85,0, 170,170,170, 85,85,85, 85,85,255, 85,255,85, 85,255,255, 255,85,85, 255,85,255, 255,255,85, 255,255,255]
if p.name != 'mode12test01':
 if (p/'MODE12.ASM').exists() and 'chart_axis:' in (p/'MODE12.ASM').read_text():
  assert data[320*640+100] == 15 and data[330*640+80] == 7, 'diagonal or chart axis missing'
 else:
  assert data[330*640+80] == 15, 'missing diagonal line start'
if p.name in ('mode12test06','mode12test07') or (p/'BOUNDS.BIN').exists():
 for y in (478,479):
  clipped_text = (p/'MODE12.ASM').exists() and 'edgeText db' in (p/'MODE12.ASM').read_text()
  expected_corner = [1,14,15,15] if clipped_text and y == 479 else [1,14,14,14]
  assert list(data[y*640+636:y*640+640]) == expected_corner, 'clipped bottom-right rectangle or text'
if p.name == 'mode12test09' or (p/'FONT.INC').exists():
 for x,y,c in [(496,120,11),(496,140,11),(552,140,11),(520,140,10),(512,140,8)]:
  assert data[y*640+x] == c, (x,y,'icon/border')
if (p/'FONT.INC').exists():
 assert sum(data[y*640+x]==15 for y in range(112,119) for x in range(48,192)) > 100, 'missing 1x custom text'
 if p.name == 'mode12font01':
  assert sum(data[y*640+x]==15 for y in range(136,150) for x in range(48,336)) > 400, 'missing 2x custom text'
 else:
  for y0,height,limit in [(126,8,100),(142,8,100),(158,14,400)]:
   assert sum(data[y*640+x]==15 for y in range(y0,y0+height) for x in range(48,336)) > limit, ('missing font sample',y0)
 if (p/'MODE12.ASM').exists() and 'asciiFirst db' in (p/'MODE12.ASM').read_text():
  glyph_lines=(p/'FONT.INC').read_text().split('font8 label byte',1)[1].strip().splitlines()
  assert len(glyph_lines)==95
  for code,line in enumerate(glyph_lines,32):
   rows=[int(v) for v in line.split(';',1)[0].strip()[3:].split(',')]
   assert len(rows)==8
   origin_x=32+9*(code-32 if code<80 else code-80)
   origin_y=392 if code<80 else 408
   for gy,row in enumerate(rows):
    for gx in range(8):
     expected_colour=15 if row & (128>>gx) else 1
     assert data[(origin_y+gy)*640+origin_x+gx]==expected_colour, ('glyph',code,gx,gy)
  print('PASS: all 95 printable 8x8 glyphs match their bitmap data')
if (p/'MODE12.ASM').exists() and 'draw_button proc' in (p/'MODE12.ASM').read_text():
 for x,y,c in [(32,432,8),(40,436,1),(160,432,11),(168,436,3),(288,432,11),(296,436,9),(416,432,8),(424,436,0)]:
  assert data[y*640+x]==c, ('button state',x,y,c)
 print('PASS: prototype normal, focused, pressed and disabled button state pixels')
if (p/'MODE12.ASM').exists() and 'chart_axis:' in (p/'MODE12.ASM').read_text():
 assert data[360*640+100] == 7, 'chart baseline'
 for x in (160,240,320):
  assert any(data[y*640+xx]==15 for y in range(368,376) for xx in range(x,x+8)), ('chart tick label',x)
 print('PASS: prototype chart axes and three bitmap tick labels')
if (p/'PALETTE.BIN').exists():
 raw_palette=(p/'PALETTE.BIN').read_bytes()
 expected=bytes([2,5,8,4,9,13,14,48,29,6,14,18,48,16,19,29,20,40,43,32,15,36,41,45,10,16,20,6,15,19,15,51,32,8,49,54,55,23,23,40,28,49,59,46,22,55,58,60])
 assert raw_palette == expected, 'VGA DAC readback mismatch'
 pal=[v*4 for v in raw_palette]
if (p/'ATTR.BIN').exists():
 assert (p/'ATTR.BIN').read_bytes() == bytes(range(16)), 'VGA attribute mapping mismatch'
 print('PASS: VGA logical colour mapping and DAC readback')
im=Image.frombytes('P',(640,480),bytes(data)); im.putpalette(pal); im.save(dest)
metric=(p/'METRIC.BIN').read_bytes()
assert len(metric) in (8,10,12)
ticks,present,x,y=unpack('<4H',metric[:8])
print('PASS: plane sizes and independent rectangle pixel checks')
print(f'40 full-screen fills: {ticks} BIOS ticks, about {ticks/18.2065:.2f} seconds (timer resolution ~55 ms)')
print(f'mouse reset result=0x{present:04x}, programmatic position=({x},{y})')
if present: assert (x,y)==(160,300),(x,y)
if (p/'BOUNDS.BIN').exists():
 bounds=unpack('<4H',(p/'BOUNDS.BIN').read_bytes())
 if present:
  assert bounds == (0,0,639,479), bounds
  print(f'programmatic mouse bounds: ({bounds[0]},{bounds[1]}) to ({bounds[2]},{bounds[3]}); card hit-edge assertions passed in guest')
if len(metric)>=10:
 font_ticks=unpack('<H',metric[8:10])[0]
 if font_ticks == 0:
  print('10 custom seven-glyph wordmark redraws: below one BIOS tick (~55 ms resolution)')
 else:
  print(f'10 custom seven-glyph wordmark redraws: {font_ticks} BIOS ticks, about {font_ticks/18.2065:.2f} seconds')
if len(metric)==12:
 text_ticks=unpack('<H',metric[10:12])[0]
 print(f'10 custom 24-character 8x8 text redraws: {text_ticks} BIOS ticks, about {text_ticks/18.2065:.2f} seconds; resolution ~55 ms')

