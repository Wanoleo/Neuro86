from pathlib import Path
p=Path('build/modernresume04/p12case'); planes=[(p/f'P{i}.RAW').read_bytes() for i in range(4)]
def pixel(x,y):
 i=y*80+x//8; m=128>>(x%8); return sum((1<<k) for k in range(4) if planes[k][i]&m)
for x,y,label in [(-8,-4,0),(7,2,1),(2,-5,0),(-2,6,1),(-3,1,0),(4,-1,1),(0,-3,0),(0,4,1)]: print(x,y,label,pixel(292+12*x,232-12*y))
for x in (220,240,260,280,300,320):
 y=232-(-((8*(x-292)+12*(-1))//4))
 print('boundary',x,y,pixel(x,y))
