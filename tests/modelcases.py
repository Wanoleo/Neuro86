"""Create isolated model-file test inputs; no DOS implementation is invoked."""
from pathlib import Path
import sys

stage = Path(sys.argv[1])
base = bytearray.fromhex("4e 38 36 4d 01 01 00 01 02 01 06 00 02 00 01 00 fd ff 00 00")


def checksum(data):
    data[-2:] = (sum(data[:-2]) % 65536).to_bytes(2, "little")


checksum(base)
mutations = {"magic": (0, 0), "version": (4, 3), "kind": (5, 2),
             "gate": (6, 5), "status": (7, 0), "shape": (8, 35), "epoch": (10, 101)}
for case in ["round", "missing", "short", "long", *mutations, "sum", "tmp", "bak", "dat"]:
    dest = stage / case
    dest.mkdir()
    data = base.copy()
    if case in {"round", "missing"}:
        continue
    if case in {"tmp", "bak", "dat"}:
        (dest / ("MODEL." + case.upper())).write_bytes(b"unrelated")
        if case == "bak":
            (dest / "MODEL.DAT").write_bytes(base)
        continue
    if case == "short":
        data.pop()
    elif case == "long":
        data.append(0)
    elif case == "sum":
        data[-2] = 0
    else:
        index, value = mutations[case]
        data[index] = value
        checksum(data)
    (dest / "MODEL.DAT").write_bytes(data)
