"""Independent digit reference producing expected DOS evaluation records."""
import csv
from pathlib import Path

root = Path(__file__).resolve().parents[1]
with (root / "fixtures/digits.csv").open() as source:
    records = [(r["split"], int(r["label"]), list(map(int, r["pixels"])) + [1])
               for r in csv.DictReader(source)]
weights = [[0] * 36 for _ in range(10)]
for epoch in range(1, 101):
    mistakes = 0
    for split, label, x in records:
        if split != "train":
            continue
        for digit, w in enumerate(weights):
            score = sum(a*b for a, b in zip(w, x))
            error = int(label == digit) - int(score >= 0)
            if error:
                mistakes += 1
                for j in range(36):
                    w[j] += error*x[j]
    if mistakes == 0:
        break
print("Epoch mistakes", epoch, mistakes)
matrix = [[0]*10 for _ in range(10)]
for split, label, x in records:
    if split != "test":
        continue
    scores = [sum(a*b for a, b in zip(w, x)) for w in weights]
    pred = scores.index(max(scores))
    matrix[label][pred] += 1
    print(label, pred, int(scores.count(max(scores)) > 1), *scores)
for row in matrix:
    print(*row)
print("Held-out accuracy (%)", sum(row[i] for i, row in enumerate(matrix))*2)
