from pathlib import Path
from PIL import Image
import re, sys
source=Path(sys.argv[1]);dest=Path(sys.argv[2]);dest.mkdir(parents=True,exist_ok=True)
s=Path("src/deskdat.inc").read_text().split("themePalette db ",1)[1].split("\n\n",1)[0].replace("db","")
pal=[min(255,int(n)*4) for n in re.findall(r"\d+",s)]
for f in source.glob("*.RAW"):
 im=Image.frombytes("P",(320,200),f.read_bytes());im.putpalette(pal)
 im.resize((960,600),Image.Resampling.NEAREST).save(dest/(f.stem+".png"))
