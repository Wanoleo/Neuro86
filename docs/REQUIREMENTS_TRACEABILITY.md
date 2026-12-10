> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Requirements traceability

All rows passed on the candidate. Paths below are relative to build/auditfinal unless otherwise indicated.

| Gate | Requirement and implementation | Independent evidence |
|---|---|---|
| A01 | TASM small-model 8086 DOS program, main.asm | ASM.LOG, LINK.LOG, MAIN.LST, MAIN.MAP, RUN.LOG |
| A02 | Online AND, OR, NAND, NOR training, gates.inc | RUN.LOG: zero-mistake termination at epochs 6, 4, 6, 4; exhaustive four-row predictions |
| A03 | XOR cap, no false convergence | RUN.LOG: epoch 100 ends with four mistakes; UI.LOG exercises capped status |
| A04 | Fixed order, zero activation and epoch state | 120 ordered RUN.LOG records compared with freshly calculated tests/reference.ps1 |
| A05 | Validated numeric fields, cancellation, bounded input | UI.IN/UI.LOG, CONSOLE.LOG, EOF.LOG; malformed gate rejection in build/auditnegative/INVALID.LOG |
| A06 | Gate persistence, staged load, backup | round/RESULT.LOG, MODEL files; per-case missing, short, long, magic, version, kind, gate, status, shape, epoch, sum, tmp, bak and dat directories |
| A07 | Inspect and exit to DOS | UI.LOG and CONSOLE.LOG show actual menu transitions; KEY.TAG follows guest exit |
| A08 | Widened sums, signed overflow, index checks, ABI | selftest.inc, gates.inc, MAIN.LST, RUN.LOG and PASS.TAG. See SECURITY_AUDIT.md for limits |
| A09 | Signed 2D classification | POINT.LOG, six held-out scores compared with evidence/audit/point-reference.txt |
| A10 | Balanced disjoint digit split, ten trained neurons and metrics | DIGIT.LOG, evidence/audit/dataset.txt, fixtures/digits.csv |
| A11 | Raw scores, tie ordering and blank rejection | DIGIT.LOG; build/auditnovel/DIGIT.LOG and evidence/audit/novel-expected.txt; BLANK.RAW |
| A12 | VGA keyboard navigation, plots, clipping, grid, mode restoration | VIDEO.LOG, seven RAW frames, tests/checkframes.py; visually reviewed PNGs in evidence/audit |
| A13 | Actual intermediate values and update | INSPECT.RAW: row 01, target 0, activation 1, sum -2+0+2=0; parameters (2,2,-2) become (2,1,-3) |
| A14 | Reproducible clean release and full regression | Two clean candidate directories, build/auditcandidate and build/auditfinal; evidence/audit/final.txt and hashes.txt |

R01–R06 map to A01–A08, R07 to A09, R08–09 to A10–A12, and R10–11 to A12–A13. N01–N06 are covered by the assembler/listing, bounds checks, fixture manifest, staged I/O, synthetic evaluation and reproducibility checks respectively. The PRD's keyboard-first MVP and subsequent VGA/digit features share the assembly runtime. Gate model persistence is the specified MVP operation.
