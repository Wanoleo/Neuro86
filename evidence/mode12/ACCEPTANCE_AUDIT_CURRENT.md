# Current candidate acceptance audit — candidate 04 — 2026-12-08

Supersedes the candidate 03 audit, kept as ACCEPTANCE_AUDIT_CANDIDATE03_SNAPSHOT.md.

**Status: physical acceptance pending. No release promoted. v1.0.0 must not be promoted until the user personally confirms that the physical interaction defects are resolved.**

Executable SHA-256: 9A11D71854C17F3B37A4F521E449C305FA39940230B14AA4F15A3B9A73D2FEE8. It was byte-identical from two fresh clean stages, build/repair04c and build/releasecheck08 (TASM 4.1 `.8086`, 0 errors, 0 warnings).
Package: build/academic-package-candidate-04.zip, SHA-256 1C6AD87FBA4A9771E13B281FF38C9D4F8F5CF92EEA9D1E39695A7F0B24EE3420.

## Why candidate 04 exists

Candidate 03 (executable 0796EB3E…ADF64, ZIP 198CA0A2…7ED67, preserved on the `main` branch and in build/) passed every automated gate but **failed physical acceptance**:
* The screen glitched on key and button presses.
* Digit Studio training appeared to block until Enter.
* Weights, bias, digits and X/Y could not be entered.

The causes, the repairs and why the automated suite missed them are in:
* evidence/repair04/DEFECT_ANALYSIS.md
* evidence/repair04/COVERAGE_GAP.md
* evidence/repair04/CONTROL_INVENTORY.md

The candidate 03 automated PASS results for A12, A19, A22 and A23 did not establish usability. The table below states what each automated result now covers.

"Automated" states only what an executed test established, with retained evidence. "Human" lists what automation cannot establish here; none of it is claimed. Synthetic desktop input into DOSBox, used during diagnosis, is not physical evidence.

| Gate | Automated result | Evidence | Remaining human verification |
|---|---|---|---|
| A01 | PASS | repair04c/releasecheck08 ASM/LINK logs and DOS runs | — |
| A02–A04 | PASS | independent gate reference, XOR cap regression, epoch oracle (verify.ps1 in both stages); INTER12 J5 cap 100 terminates and returns by itself | — |
| A05 | PASS | checkuilog.py; signed editors (EDIT12, P12TEST); INTER12 J1/J6/J7: range and empty errors, Esc cancel, typed values reach the engine | physical keyboard (checklist §2C) |
| A06 | PASS | checkiocases.py, STORE12, GFXB12 (unchanged) | — |
| A07 | PASS | I12TEST, GFXB12, exit and mode restoration | physical navigation and exit |
| A08 | PASS | math/bounds self-tests; static stack proof 90 B (78 B at INT) of 1024 B; stackprobe07 47 processes, maximum 110 B, every process within its bound + 64 | interrupt-handler stack use on real BIOS/DOS/driver configurations |
| A09–A11 | PASS | independent 2D reference, digit split/training/held-out, independent scores (unchanged) | synthetic data only |
| A12 | PASS (automated) | frame checks for every screen; INTER12: 20 idle-point frames, incremental redraw byte-identical to full redraw in 8 states; keys delivered one at a time at idle points (KEYFEED) | **physical: §2A (no glitch on keys or clicks)** |
| A13 | PASS | I12TEST, GFXB12 | — |
| A14 | PASS | two clean identical builds (repair04c, releasecheck08) | — |
| A15 | PASS (as implemented) | package launcher opens Mode 12h (package QA) | physical display |
| A16–A18 | PASS | gate, analytics, plot, digit, heatmap and storage frames; typed-model save message | physical presentation and controls |
| A19 | PASS (automated journeys) | J12, EDIT12, STORE12, DRAW12, MOUSE12, INTER12 J1–J8 | human review of the screens |
| A20 | PASS | G12RES, EDIT12; INTER12 J4 (Esc during XOR training keeps a paused model; Step continues) | — |
| A21 | PASS | EDIT12, P12TEST (visible draft, Tab, range, Esc, empty, zero), INTER12 J6 | **physical: §2C** |
| A22 | PASS (automated) | DASH12, NAV12, J12 under KEYFEED; INTER12 J2/J3 (Esc stops digit training at epoch 2; keys typed during training discarded; repeated T) | **physical keyboard: §2B, §3** |
| A23 | PASS (automated) | MOUSE12 stub with INT 33h hide counter (pointer visible at every idle poll), AX=5 press latching, fast and held clicks | **physical mouse: §1.2, §2A.3–2A.8, §3** |
| A24 | Author review only | evidence/final/VISUAL_REVIEW.md V1–V6 unchanged; INTER12 frames in evidence/repair04/frames | human review and V1–V6 decision (§4) |
| A25 | PASS | package QA of candidate 04 (unmodified extracted launcher in a spaced path, missing tool, missing dist, guest failure) | **unassisted physical launch (§1)** |
| A26 | PASS (automated parts) | securitycheck S1–S9 PASS (evidence/repair04/securitycheck.txt); evidence/repair04/SECURITY_ADDENDUM.md (port 60h read, direct VGA writes, editor bounds) | independent security review (§5) |
| A27 | PASS | DASH12/checkdash12 | physical readability |
| A28 | PASS (consistency) | tests/checkrelease.py on candidate 04 | **user confirmation of physical repair, approval and promotion** |

## Regression and evidence

| Run | Result |
|---|---|
| build/repair04c | Full modern regression PASS (evidence/repair04/regression-repair04c-*.txt) |
| build/releasecheck08 | Second clean stage PASS |
| build/stackprobe07 | Stack watermark run PASS |
| INTER12 mutation check | The tests detect 5 of 5 reintroduced defects (evidence/repair04/INTER12_MUTATIONS.txt) |

* Measured repaint time (PERF12, emulated, per 5 repaints) fell from 121–182 cs to 32–44 cs (evidence/repair04/PERF12.txt).
* Superseded intermediate stages: build/repair04a (staged before KEYFEED was copied, not run) and build/repair04b. repair04b's guest run passed; its static check found the two unresolvable OUT ports in `c12_text_span`, fixed by reloading DX before each OUT. Neither is a result.

## Physical acceptance

MANUAL_ACCEPTANCE_CHECKLIST.md (candidate 04). Section 2 reproduces each reported defect step by step. Until it is returned, candidate 04 is a repair candidate only.
