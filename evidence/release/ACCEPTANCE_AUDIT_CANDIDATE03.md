# Acceptance audit — academic package candidate 03 — 2026-12-07 (supersedes candidate 02)

Executable SHA-256: 0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64 (byte-identical from two fresh clean stages build/releasecheck06 and build/releasecheck07 in a fresh checkout, and identical to the candidate 02 executable from releasecheck04/05; TASM 4.1 `.8086`, 0 errors, 0 warnings; map: code 7099h, data 534Eh, stack 400h).

"Automated" states only what an executed test established, with retained evidence. "Human" lists what automation cannot establish here; none of it is claimed. No release is promoted. Candidate 03 changes no application source: the executable is the candidate 02 executable. It restores verification that the fresh checkout had lost (see "Checkout reproducibility" below). Earlier candidates (01: executable 1920F841…635B; 02: ZIP 7D357759…85C8F7) were produced in the original working copy, whose build/ folder is not present in this checkout; nothing here overwrote them.

| Gate | Automated result | Evidence | Remaining human verification |
|---|---|---|---|
| A01 | PASS | releasecheck06/07 ASM/LINK logs (0 errors, 0 warnings) and DOS runs | — |
| A02 | PASS | independent gate reference in releasecheck06/07 verifier | — |
| A03 | PASS | XOR cap regression, same | — |
| A04 | PASS | independent epoch oracle, same | — |
| A05 | PASS | invalid input and Esc cancellation transcript checked by the new independent oracle tests/checkuilog.py; signed editor, cancellation tests | physical keyboard |
| A06 | PASS | malformed model fixtures checked by the new independent oracle tests/checkiocases.py (11 failed loads, 3 failed saves incl. the previously unchecked missing/tmp cases, untouched files, unchanged active model, round trip with backup), STORE12 two-process, GUI malformed load; GFXB12 loads checksum-valid extreme v1/v2 models | — |
| A07 | PASS | I12TEST, GFXB12 inspector frames, BIOS-queued exit and mode restoration | physical navigation/exit |
| A08 | PASS | math/bounds self-tests; static stack proof 96 B (102 B at INT) of 1024 B with soundness self-tests; watermark max 106 B (stackprobe05) and 102 B (stackprobe06, fresh checkout) over 46 processes each; GFXB12 32-bit display boundaries | interrupt-handler stack use on real BIOS/DOS/driver configurations (not boundable here) |
| A09 | PASS | independent 2D reference and plot pixels | — |
| A10 | PASS | split/balance, ten-class training, held-out matrix | synthetic data only, no handwriting claim |
| A11 | PASS | independent scores/ties/blank, drawcapture02 | — |
| A12 | PASS | frame checks for every screen, primitive fuzz (r12fuzz01, unchanged primitives), keyboard (NAV12/J12/DASH12) and scripted mouse (MOUSE12) navigation, exit | real VGA presentation and physical controls |
| A13 | PASS | I12TEST measured update components; GFXB12 Sum −98304 | — |
| A14 | PASS | two clean identical builds (releasecheck06/07); full regression from README commands in a fresh checkout | — |
| A15 | PASS (as implemented) | bare executable opens the Mode 13h dashboard and restores mode (DEFAULT.TAG); package launcher opens Mode 12h (package QA) | product decision whether the bare executable should default to Mode 12h; physical display |
| A16 | PASS | gate/analytics frames, GFXB12 extreme score | physical presentation |
| A17 | PASS | plot, digit (incl. 32-bit chart bars) and heatmap frames | physical interaction |
| A18 | PASS | STORE12, malformed GUI load, confirmation dialogs | physical controls |
| A19 | PASS (automated journeys) | J12, EDIT12, STORE12, DRAW12, MOUSE12 multi-module journeys | human review of the VGA captures |
| A20 | PASS | G12RES, EDIT12 | — |
| A21 | PASS | EDIT12, P12TEST | — |
| A22 | PASS | DASH12 arrow/Enter focus and order, NAV12 help/back, J12 keyboard-only multi-module | physical keyboard traversal |
| A23 | PASS | MOUSE12 scripted INT 33h driver through the real dispatch code: cards, buttons, nodes, canvas, sidebar, header back, exit dialog No/Yes, repeat clicks; DASH12 half-open boundaries; one-pixel mutation fails | physical mouse |
| A24 | Captures produced | previews under each releasecheck stage case directory | human review of every screen/state and documented reference deviations |
| A25 | PASS | package QA: unmodified extracted launcher in a spaced path from an unrelated working directory (BIOS-key proxy), missing tool, missing dist, guest failure | unassisted physical launch |
| A26 | PASS (automated parts) | two identical builds, full regression, new journeys, portable ZIP and manifest; author change review evidence/CHANGE_SECURITY_REVIEW.md | independent security review |
| A27 | PASS | DASH12/checkdash12: six ordered cards, navy palette DAC values, focus border transition, gaps between cards | physical readability and reference acceptance |
| A28 | PASS (consistency) | tests/checkrelease.py: identical stage executables = packaged executable, manifest, ZIP members, report hashes | approval and promotion |

## Checkout reproducibility (candidate 03)

In a fresh checkout the regression could not verify: `.gitignore` excluded `*.log`, so the T05 golden logs (RUN/UI/EOF/CONSOLE.LOG and 15 per-case RESULT.LOG files) were absent, and line-ending normalisation changed the bytes of the PASS.TAG/KEY.TAG goldens (CRLF -> LF). `verify.ps1` failed on the first missing golden; its per-case loop would silently have skipped every absent RESULT.LOG, and the `missing` and `tmp` cases had no remaining oracle at all. Package QA depended on a proxy executable whose source had never been retained.

Repairs (test and repository files only; no application source changed):
* tests/checkuilog.py and tests/checkiocases.py: oracles derived from evidence/T03/expected.txt, docs/DECISIONS.md D08, the T04 record, the input scripts and an independent integer perceptron; they read no guest golden output. Each was mutation-tested (changed prediction, changed status, extra output line, modified fixture file, wrong backup model, missing log: all fail).
* tests/verify.ps1 runs both oracles always; it still compares against the original goldens wherever they exist, compares TAG files by line content, and no longer fails or skips silently on absent goldens.
* tests/qaproxy.cs: source of the test-only DOSBox key-injection proxy; tests/packageqa.ps1 -KeysCom compiles it with the in-box .NET Framework compiler.
* .gitignore re-includes evidence/**; .gitattributes marks evidence/** -text.

Static stack proof reproduced unchanged (evidence/resume07/main-static.txt). Probe run stackprobe06 PASS: maximum 102 B; per-process watermarks differ from stackprobe05 by up to ±12 B for identical binaries, which confirms that the observed excess over the static application bound is interrupt timing, not application code.

Defects repaired in this candidate: 32-bit scores were displayed as their low 16 bits in the Mode 12h gate panel, Mode 12h inspector Sum and Mode 13h inspector (reachable with a checksum-valid MODEL.DAT); the digit chart rejected a −32768 low-word score (latent). See evidence/GRAPHICS_CALLER_AUDIT.md. Stack increased from 256 to 1024 bytes; see evidence/STACK_ANALYSIS.md.

Interrupted run: build/releasecheck03 stopped when the host entered Modern Standby (17:53–18:09, Kernel-Power 506/507); it is not a result. build/regress01 and stackprobe04 are superseded intermediate stages (host timeout during a longer batch; staged before DASH12 respectively).

## Package

See evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md for the candidate 03 ZIP hash and package QA result (a packaged file cannot contain its own ZIP hash).
