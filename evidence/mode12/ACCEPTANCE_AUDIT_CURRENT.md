# Current candidate acceptance audit — 2026-12-07 (supersedes ACCEPTANCE_AUDIT_2026-12-06.md)

Executable SHA-256: 0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64 (byte-identical from two fresh clean stages build/releasecheck04 and build/releasecheck05; TASM 4.1 `.8086`, 0 errors, 0 warnings; map: code 7099h, data 534Eh, stack 400h).

"Automated" states only what an executed test established, with retained evidence. "Human" lists what automation cannot establish here; none of it is claimed. No release is promoted; the previous candidate (build/academic-package-candidate.zip, executable 1920F841…635B) and all earlier stages are preserved.

| Gate | Automated result | Evidence | Remaining human verification |
|---|---|---|---|
| A01 | PASS | releasecheck04/05 ASM/LINK logs and DOS runs | — |
| A02 | PASS | independent gate reference in releasecheck04/05 verifier | — |
| A03 | PASS | XOR cap regression, same | — |
| A04 | PASS | independent epoch oracle, same | — |
| A05 | PASS | invalid input, signed editor, cancellation tests | physical keyboard |
| A06 | PASS | malformed model fixtures, STORE12 two-process, GUI malformed load; GFXB12 loads checksum-valid extreme v1/v2 models | — |
| A07 | PASS | I12TEST, GFXB12 inspector frames, BIOS-queued exit and mode restoration | physical navigation/exit |
| A08 | PASS | math/bounds self-tests; static stack proof 96 B (102 B at INT) of 1024 B with soundness self-tests; watermark max 106 B over 46 processes (stackprobe05); GFXB12 32-bit display boundaries | interrupt-handler stack use on real BIOS/DOS/driver configurations (not boundable here) |
| A09 | PASS | independent 2D reference and plot pixels | — |
| A10 | PASS | split/balance, ten-class training, held-out matrix | synthetic data only, no handwriting claim |
| A11 | PASS | independent scores/ties/blank, drawcapture02 | — |
| A12 | PASS | frame checks for every screen, primitive fuzz (r12fuzz01, unchanged primitives), keyboard (NAV12/J12/DASH12) and scripted mouse (MOUSE12) navigation, exit | real VGA presentation and physical controls |
| A13 | PASS | I12TEST measured update components; GFXB12 Sum −98304 | — |
| A14 | PASS | two clean identical builds; full regression from README commands | — |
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

Defects repaired in this candidate: 32-bit scores were displayed as their low 16 bits in the Mode 12h gate panel, Mode 12h inspector Sum and Mode 13h inspector (reachable with a checksum-valid MODEL.DAT); the digit chart rejected a −32768 low-word score (latent). See evidence/GRAPHICS_CALLER_AUDIT.md. Stack increased from 256 to 1024 bytes; see evidence/STACK_ANALYSIS.md.

Interrupted run: build/releasecheck03 stopped when the host entered Modern Standby (17:53–18:09, Kernel-Power 506/507); it is not a result. build/regress01 and stackprobe04 are superseded intermediate stages (host timeout during a longer batch; staged before DASH12 respectively).

## Package

build/academic-package-candidate-02.zip, SHA-256 7D357759540560EFBCFD38B16BDB99AE3372B0C17DEE6C9CA909D8DE85ADC8F7, 102 files plus MANIFEST.SHA256; packaged executable SHA-256 0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64. Package QA (evidence/release/PACKAGE_QA_02.txt, build/Package QA 02b with spaces): manifest verified after extraction, unmodified launcher exit 0 with fresh EXIT.OK from an unrelated working directory (BIOS-key proxy), missing DOSBox and missing dist exit 1 with their messages, guest failure exit 1 with EXIT.ERR. The first QA attempt (build/Package QA 02 with spaces) launched successfully but the QA script did not capture the exit code; the script was fixed and rerun in a fresh folder. The packaged audit (evidence/ACCEPTANCE_AUDIT_CANDIDATE02.md) cannot contain its own ZIP hash; this file does.

Launcher for human testing: build/Package QA 02b with spaces/extracted package/RUN_NEURO86.bat (with the default DOSBox location; unset DOSBOX_EXE).
