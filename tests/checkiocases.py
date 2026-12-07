"""Independent oracle for the T04/T05 model-file cases (A06).

Derived from docs/DECISIONS.md D08, docs/PROGRESS.md T04 and tests/modelcases.py,
not from any guest output: 11 malformed/missing loads and 3 blocked saves must fail
with the failure message and leave the trained OR model active; unrelated fixed-name
files keep their exact bytes; the round case loads the saved model and keeps the
previous AND model byte-for-byte in MODEL.BAK.
Usage: python tests/checkiocases.py STAGE
"""
from pathlib import Path
import sys

stage = Path(sys.argv[1])
FAIL_MSG = "Choice: Model file operation failed. Check files and disk space."
TABLES = ["0001", "0111", "1110", "1000", "0110"]


def train(gate, limit=100):
    """Same integer rule as tests/reference.ps1 (written independently of the guest)."""
    w = v = b = 0
    for epoch in range(1, limit + 1):
        miss = 0
        for i in range(4):
            x, y = i >> 1, i & 1
            delta = int(TABLES[gate][i]) - int(w * x + v * y + b >= 0)
            w, v, b = w + delta * x, v + delta * y, b + delta
            miss += abs(delta)
        if not miss:
            return epoch, w, v, b, 1
    return limit, w, v, b, 2


def gate_line(gate):
    epoch, w, v, b, _ = train(gate)
    pred = "".join(str(int(w * (i >> 1) + v * (i & 1) + b >= 0)) for i in range(4))
    acc = sum(pred[i] == TABLES[gate][i] for i in range(4)) * 25
    return f"{gate} {epoch} 0 {w} {v} {b} {pred} {acc}"


OR_LINE = gate_line(1)


def model(gate):
    epoch, w1, w2, bias, status = train(gate)
    data = bytearray(b"N86M") + bytes([1, 1, gate, status, 2, 1]) + epoch.to_bytes(2, "little")
    for v in (w1, w2, bias):
        data += (v & 0xFFFF).to_bytes(2, "little")
    data += (sum(data) % 65536).to_bytes(2, "little")
    return bytes(data)


def find(case, name):
    for p in (stage / case).iterdir():
        if p.name.upper() == name.upper():
            return p
    return None


base = bytearray.fromhex("4e 38 36 4d 01 01 00 01 02 01 06 00 02 00 01 00 fd ff 00 00")
base[-2:] = (sum(base[:-2]) % 65536).to_bytes(2, "little")
errors = []


def log_lines(case):
    p = find(case, "RESULT.LOG")
    if p is None:
        errors.append(f"{case}: RESULT.LOG missing")
        return []
    return [l.rstrip() for l in p.read_text("ascii").splitlines()]


loads = ["missing", "short", "long", "magic", "version", "kind", "gate", "status",
         "shape", "epoch", "sum"]
saves = ["tmp", "bak", "dat"]
for case in loads + saves:
    lines = log_lines(case)
    status = [l for l in lines if l.startswith("Choice: Model")]
    if status != [FAIL_MSG]:
        errors.append(f"{case}: status lines {status}")
    if not any(l.strip() == OR_LINE for l in lines):
        errors.append(f"{case}: trained OR model line missing")
    if lines and lines[-1].strip() != "Choice:":
        errors.append(f"{case}: did not return to menu")
    # active model still OR after the failed operation: the inspection after the
    # failure must equal the training result (BAD.IN/SAVE.IN end with 3=inspect).
    after = lines[[i for i, l in enumerate(lines) if l.startswith("Choice: Model")][0]:] if status else []
    if not any(l.strip().endswith("accuracy(%): " + OR_LINE) for l in after[1:]):
        errors.append(f"{case}: active model changed after failure")

# files left untouched
expect_files = {
    "missing": {}, "tmp": {"MODEL.TMP": b"unrelated"},
    "bak": {"MODEL.BAK": b"unrelated", "MODEL.DAT": bytes(base)},
    "dat": {"MODEL.DAT": b"unrelated"},
}
for case in loads:
    if case == "missing":
        continue
    data = bytearray(base)
    if case == "short":
        data.pop()
    elif case == "long":
        data.append(0)
    elif case == "sum":
        data[-2] = 0
    else:
        idx, val = {"magic": (0, 0), "version": (4, 3), "kind": (5, 2), "gate": (6, 5),
                    "status": (7, 0), "shape": (8, 35), "epoch": (10, 101)}[case]
        data[idx] = val
        data[-2:] = (sum(data[:-2]) % 65536).to_bytes(2, "little")
    expect_files[case] = {"MODEL.DAT": bytes(data)}
for case, files in expect_files.items():
    present = {p.name.upper() for p in (stage / case).iterdir() if p.name.upper() != "RESULT.LOG"}
    if present != set(files):
        errors.append(f"{case}: files {sorted(present)} expected {sorted(files)}")
    for name, content in files.items():
        p = find(case, name)
        if p is not None and p.read_bytes() != content:
            errors.append(f"{case}: {name} modified")

# round trip (tests/inputs/ROUND.IN): train AND, save; train XOR cap 1; load (AND);
# inspect/predict; train OR, save -> MODEL.DAT = OR, MODEL.BAK = previous AND
lines = log_lines("round")
status = [l for l in lines if l.startswith("Choice: Model")]
if status != ["Choice: Model saved.", "Choice: Model loaded.", "Choice: Model saved."]:
    errors.append(f"round: status lines {status}")
loaded = [i for i, l in enumerate(lines) if l == "Choice: Model loaded."]
e, w, v, b, _ = train(0)
after = lines[loaded[0] + 1:loaded[0] + 10] if loaded else []
if (f"Gate epoch w1 w2 bias: 0 {e} {w} {v} {b}" not in [l.strip() for l in after]
        or "Prediction: 1" not in [l.strip() for l in after]):
    errors.append("round: loaded model is not the saved AND model")
and_model, or_model = model(0), model(1)
for name, content in (("MODEL.DAT", or_model), ("MODEL.BAK", and_model)):
    p = find("round", name)
    if p is None or p.read_bytes() != content:
        errors.append(f"round: {name} differs from independent model encoding")

if errors:
    print("\n".join("FAIL: " + e for e in errors))
    sys.exit(1)
print("PASS: 11 failed loads, 3 failed saves, unchanged files and active model, round trip with backup")
