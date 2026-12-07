"""Independent sparse-feature oracle and disjoint audit-only fixture."""
from pathlib import Path
import csv, random, collections, sys
stage=Path(sys.argv[1]) if len(sys.argv)>1 else Path('build/auditnovel')
evidence=Path(sys.argv[2]) if len(sys.argv)>2 else Path('evidence/audit')
evidence.mkdir(parents=True,exist_ok=True)
rows=list(csv.DictReader(open("fixtures/digits.csv")))
patterns={r["pixels"] for r in rows}
assert len(patterns)==len(rows)==250
counts=collections.Counter((r["split"],int(r["label"])) for r in rows)
assert all(counts[s,k]==n for k in range(10) for s,n in [("train",20),("test",5)])
def indices(bits):
    return [35]+[i for i,c in enumerate(bits) if c=="1"]
inc=Path("src/digitdat.inc").read_text()
encoded=[list(map(int,l[3:].split(","))) for l in inc.splitlines() if l.startswith("db ")]
assert encoded==[[*map(int,r["pixels"]),int(r["label"])] for r in rows]
models=[]
for k in range(10):
    w=[0]*36
    for epoch in range(100):
        changes=0
        for r in rows[:200]:
            assert r["split"]=="train"
            active=indices(r["pixels"])
            positive=sum(w[i] for i in active)>=0
            target=int(r["label"])==k
            if target!=positive:
                changes+=1
                for i in active: w[i]+=1 if target else -1
        if not changes: break
    models.append(w)
rng=random.Random(1979)
new=[]
expected=[]
for n in range(50):
    label=n%10
    while True:
        b=list(rows[label]["pixels"])
        for i in rng.sample(range(35),3): b[i]=str(1-int(b[i]))
        bits="".join(b)
        if bits not in patterns: break
    patterns.add(bits)
    scores=[sum(w[i] for i in indices(bits)) for w in models]
    pred=scores.index(max(scores))
    expected.append([label,pred,int(scores.count(max(scores))>1),*scores])
    new.append("db "+",".join([*bits,str(label)]))
(stage/'digitdat.inc').write_text(inc.split("testDigits label byte")[0]+"testDigits label byte\n"+"\n".join(new)+"\ntestDigitEnd label byte\n")
(evidence/'novel-expected.txt').write_text("\n".join(" ".join(map(str,line)) for line in expected)+"\n")
print("250 distinct manifest records exactly match assembly. Per-class counts 20/5. Novel expected correct:",sum(r[0]==r[1] for r in expected))
