"""Deterministic rectangle cases and assembly fixture for Mode 12h tests."""
from pathlib import Path
import csv, random, sys
out=Path(sys.argv[1]); rng=random.Random(13086)
cases=[(0,0,8,8,3),(639,479,65535,65535,14),(640,0,1,1,2),(0,480,1,1,2),(2,2,0,3,4),(2,2,3,0,4),(2,2,3,3,16),(1,100,638,200,9),(3,4,1,1,15),(632,479,8,1,7)]
for _ in range(150):
 x=rng.randrange(0,650); y=rng.randrange(0,490)
 w=rng.randrange(1,25); h=rng.randrange(1,20); colour=rng.randrange(16)
 cases.append((x,y,w,h,colour))
with (out/'cases.csv').open('w',newline='') as f:
 writer=csv.writer(f); writer.writerow(['x','y','width','height','colour','valid'])
 for x,y,w,h,c in cases: writer.writerow([x,y,w,h,c,int(x<640 and y<480 and w>0 and h>0 and c<16)])
lines=['rectCases label word']
for x,y,w,h,c in cases:
 valid=int(x<640 and y<480 and w>0 and h>0 and c<16)
 lines.append(f' dw {x},{y},{w},{h},{c},{valid}')
lines.append('rectCasesEnd label word')
(out/'R12CASE.INC').write_text('\n'.join(lines)+'\n',encoding='ascii')
print(f'Generated {len(cases)} deterministic rectangle cases, seed 13086')
