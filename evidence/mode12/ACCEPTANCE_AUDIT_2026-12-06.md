# Current candidate acceptance audit — 2026-12-06

Scope: unpromoted package build/academic-package-candidate.zip and its executable SHA-256 1920F841824F2464CBB2D2912E5DD7E560415EE6B202CF216C343107008F635B. PASS refers only to the explicitly stated automated criterion. MANUAL VERIFICATION REQUIRED includes any criterion for which automation or review is incomplete; it does not mean a manual check alone is necessarily sufficient. No final release is asserted.

| Gate | Result | Evidence and qualification |
|---|---|---|
| A01 | PASS | releasecheck01/02 assembler/linker and runtime logs, releasecheck01/02.txt. |
| A02 | PASS | complete independent gate regression in releasecheck01/02 verifier. |
| A03 | PASS | XOR capped regression in the same stages. |
| A04 | PASS | independent ordered epoch oracle, same stages. |
| A05 | PASS | automated invalid, signed editor and cancellation tests; physical operation not implied. |
| A06 | PASS | malformed model and two-process storage guest tests; STORE12 and releasecheck stages. |
| A07 | MANUAL VERIFICATION REQUIRED | BIOS-driven inspector and mode restoration passed; physical navigation/exit not yet checked. |
| A08 | MANUAL VERIFICATION REQUIRED | Arithmetic and bounds self-tests pass; full worst-case stack and memory safety audit is not established. |
| A09 | PASS | independent signed 2D reference and plot samples in releasecheck verifier. |
| A10 | PASS | fixture and synthetic split checks, ten-class training and held-out matrix in verifier; not a real handwriting benchmark. |
| A11 | PASS | independent score/tie/blank tests; pre-clear capture drawcapture02. |
| A12 | MANUAL VERIFICATION REQUIRED | framebuffer and keyboard-injection tests pass; real VGA presentation and physical controls open. |
| A13 | PASS | I12TEST checks measured update components, including empty trace state. |
| A14 | MANUAL VERIFICATION REQUIRED | two matching clean builds and automated regression pass; final package acceptance is open. |
| A15 | MANUAL VERIFICATION REQUIRED | package BAT selects Y Mode 12; bare NEURO86.EXE follows legacy desktop. Physical presentation and direct-executable startup requirement need resolution. |
| A16 | MANUAL VERIFICATION REQUIRED | automated gate/analytics frames and data checks pass; end-to-end presentation remains open. |
| A17 | MANUAL VERIFICATION REQUIRED | point, digit and heatmap frame checks pass; physical interaction remains open. |
| A18 | MANUAL VERIFICATION REQUIRED | STORE12 and malformed-file keyboard tests pass; physical controls and full error recovery remain open. |
| A19 | MANUAL VERIFICATION REQUIRED | automated journeys cover multiple modules, not all complete user workflows and visual states. |
| A20 | PASS | G12RES and EDIT12 test stepping/reset, saved cap and truth-table source data. |
| A21 | PASS | EDIT12/P12TEST exercise signed input, invalid rejection and independent scores. |
| A22 | MANUAL VERIFICATION REQUIRED | BIOS queue covers parts of keyboard journey; full physical traversal is open. |
| A23 | MANUAL VERIFICATION REQUIRED | synthetic hit tests are not physical mouse verification. |
| A24 | MANUAL VERIFICATION REQUIRED | captures exist for major screens; complete visual state and reference review is open. |
| A25 | MANUAL VERIFICATION REQUIRED | unmodified extracted BAT returned 0 with separate BIOS injection proxy; unassisted physical launch and canonical release remain open. |
| A26 | MANUAL VERIFICATION REQUIRED | matching clean builds and tests pass; security review and final release ZIP are not complete. |
| A27 | MANUAL VERIFICATION REQUIRED | dashboard capture exists; physical display/readability and reference acceptance remain open. |
| A28 | MANUAL VERIFICATION REQUIRED | package is an unpromoted candidate; final reports and release hashes not yet approved. |

## Source and security review observations

Read modern/src/modelio.inc, math.inc, C12CODE.INC, C12RECT.INC, C12TEXT.INC, MAIN.ASM and the existing current-candidate test reports. Model load bounds reads to 23 bytes, validates v1/v2 lengths and metadata/checksum before publishing, and clears stale trace state on success. Save uses fixed names and exclusive temporary creation, checks write length and close, and uses backup/rename recovery. Failure-injection tests cover selected cases, not all interruption points. The additive checksum is not authentication. The launcher mounts only its distribution directory; do not store sensitive unrelated files in that directory.

The Mode 12 fill routine validates x/y, alignment, dimensions and addition carry before calculating y*80+x/8; its maximum valid per-plane offset is 38399. Rectangle checks overflow and clips; text bounds length to 127 and rejects segment-end wrap. These are code observations and selected tests, not a proof that every caller supplies correct pointers or every VGA register state is safe. The 8086 map lists code 6F2Eh, data 533Ch and stack 0100h; both segments fit under 64 KiB. .8086 assembly and self-test SP checks do not measure maximum stack depth across every screen, DOS and interrupt path. Gate parameter additions check signed overflow and digit score math uses widened accumulation; independent fixture comparisons exercise normal cases, not every arbitrary memory state.

Dataset results describe synthetic templates and variants; do not generalize the held-out score to handwriting. A previously documented unseen digit shape was misclassified by both the executable and the independent oracle. Existing A01–A14 legacy evidence predates the current screen migration; releasecheck regression supplies current-binary automated coverage but does not substitute for physical or exhaustive independent assessment.

## Package launch

The extracted unmodified launcher at build/Unmodified launcher audit with spaces/extracted package/RUN_NEURO86.bat returned 0 and created EXIT.OK with a separate test proxy injecting BIOS Esc/Enter. The ZIP and executable were preserved. The proxy test does not establish real keyboard/mouse/display performance. No final package has been promoted.
