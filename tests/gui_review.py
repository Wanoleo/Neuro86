from PIL import Image, ImageDraw
from pathlib import Path
import sys
p=Path(sys.argv[1]); frames=sorted(p.glob("UI*.png"))
for start in range(0,len(frames),12):
 sheet=Image.new("RGB",(960,4*220),"#222222")
 d=ImageDraw.Draw(sheet)
 for i,f in enumerate(frames[start:start+12]):
    x=i%3*320; y=i//3*220
    sheet.paste(Image.open(f).resize((320,200)),(x,y))
    d.text((x+4,y+201),f.stem,fill="white")
 sheet.save(p/f"sheet{start}.png")
