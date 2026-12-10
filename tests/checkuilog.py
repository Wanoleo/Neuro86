"""Independent oracle for the T03 terminal journeys (UI.LOG, EOF.LOG, CONSOLE.LOG).

The expected transcript is derived from tests/expected/T03/expected.txt and the input
scripts tests/inputs/UI.IN, EOF.IN and tests/keys.asm; training rows come from an
independent integer perceptron (same rule as tests/reference.ps1). It does not read
any golden guest output. Menu banners and blank lines are compared by count.
Usage: python tests/checkuilog.py STAGE
"""
from pathlib import Path
import sys

stage = Path(sys.argv[1])
TABLES = ["0001", "0111", "1110", "1000", "0110"]
MENU = ("Neuro86   1 Train gate   2 Predict   3 Inspect   4 Save   5 Load   6 2D"
        "   8 Digits   9 VGA   0 Exit")
GATES = "Gate 0 AND  1 OR  2 NAND  3 NOR  4 XOR: "
CAP = "Epoch limit 1-100 (Enter = 100): "
HEAD = "Gate epoch mistakes w1 w2 bias predictions accuracy(%)"


def train(gate, limit):
    w = v = b = 0
    rows = []
    for epoch in range(1, limit + 1):
        miss = 0
        for i in range(4):
            x, y = i >> 1, i & 1
            d = int(TABLES[gate][i]) - int(w * x + v * y + b >= 0)
            w, v, b, miss = w + d * x, v + d * y, b + d, miss + abs(d)
        pred = "".join(str(int(w * (i >> 1) + v * (i & 1) + b >= 0)) for i in range(4))
        acc = 25 * sum(p == t for p, t in zip(pred, TABLES[gate]))
        rows.append(f"{gate} {epoch} {miss} {w} {v} {b} {pred} {acc}")
        if not miss:
            return rows, "Converged"
    return rows, "Capped"


def train_block(gate, limit):
    rows, status = train(gate, limit)
    return [f"Choice: {GATES}{CAP}{HEAD}", *rows, status], rows[-1], status


and_lines, and_last, and_status = train_block(0, 100)
xor_lines, xor_last, xor_status = train_block(4, 1)
# UI.IN: 2,3 (no model), 7 (bad menu), 1/5 (bad gate), 1/0/101 (bad cap),
# 123456 (overlong); each invalid answer returns to the menu
UI = [
    "Choice: No valid model.",                      # 2 predict before training
    "Choice: No valid model.",                      # 3 inspect before training
    "Choice: Invalid input.",                       # 7 invalid menu item
    f"Choice: {GATES}Invalid input.",               # 1, gate 5
    f"Choice: {GATES}{CAP}Invalid input.",          # 1, 0, cap 101
    "Choice: Invalid input.",                       # 123456 overlong line at menu
    *and_lines,                                     # 1, 0, Enter -> AND cap 100
    f"Choice: {and_status}",                        # 3 inspect
    f"{HEAD}: {and_last}",
    f"Choice: First bit (0/1): Second bit (0/1): {and_status}",  # 2, 1, 1
    "Prediction: 1",
    "Choice: First bit (0/1): Invalid input.",      # 2, 2 non-binary
    f"Choice: {GATES}",                             # 1, Esc cancels
    *xor_lines,                                     # 1, 4, 1 -> XOR cap 1
    f"Choice: {xor_status}",                        # 3 inspect
    f"{HEAD}: {xor_last}",
    "Choice:",                                      # 0 exit
]
EOF = [MENU, f"Choice: {GATES}{CAP}"]               # 1, 0 then end of input -> DOS
CONSOLE = [MENU, "Choice: 1", GATES.rstrip(), MENU, "Choice: 0"]  # keys: 1 CR Esc 0 CR

errors = []


def lines(name):
    p = next((q for q in stage.iterdir() if q.name.upper() == name), None)
    if p is None:
        errors.append(f"{name} missing")
        return []
    return [l.rstrip() for l in p.read_text("ascii").splitlines()]


ui = lines("UI.LOG")
body = [l for l in ui if l and l != MENU]
if body != [l.rstrip() for l in UI]:
    for i, (a, e) in enumerate(zip(body + [""] * 40, UI)):
        if a != e.rstrip():
            errors.append(f"UI.LOG line {i}: {a!r} expected {e!r}")
            break
    if len(body) != len(UI):
        errors.append(f"UI.LOG has {len(body)} lines, expected {len(UI)}")
menus = sum(l == MENU for l in ui)
choices = sum(l.startswith("Choice:") for l in ui)
if menus != choices:
    errors.append(f"UI.LOG: {menus} menus for {choices} prompts")
for name, expect in (("EOF.LOG", EOF), ("CONSOLE.LOG", CONSOLE)):
    got = [l for l in lines(name) if l]
    if got != [l.rstrip() for l in expect]:
        errors.append(f"{name}: {got!r} expected {expect!r}")
if errors:
    print("\n".join("FAIL: " + e for e in errors))
    sys.exit(1)
print("PASS: T03 terminal journeys match the independent transcript (UI, EOF, keyboard console)")
