# Progress ledger
Initial state: NOT STARTED / existing code not audited. T00–T11 pending. For each task append: task ID, status (PENDING/IN_PROGRESS/PASS/BLOCKED), files changed, build command, test command, expected/actual, evidence paths, attempts, next action. Do not mark PASS without evidence. On resume reconcile repository state and ledger. MVP and release verification: pending.

## T00 — PASS (2026-11-28)
The initial inventory contained AGENTS.md, START.md, README.md and 17 specification files, with no implementation. `git status --short --branch` returned 128 (no .git repository). No Git history was initialized. Git 2.56.1.windows.1 is available. Found C:\TASM\BIN and DOSBox Staging 0.83.0 at C:\Program Files\DOSBox Staging\dosbox.exe. One build attempt, no repairs. Changed src/main.asm, build.bat, build/ (isolated staging), evidence/T00/ and this ledger. Copied main.asm and build.bat into empty build/. Executed:
```
dosbox.exe -noprimaryconf -nolocalconf -c "mount c D:\Neuro86_Codex_Specification_Pack\build" -c "mount t C:\TASM\BIN -ro" -c "c:" -c "call build.bat" -c "exit"
```
Exact guest commands are in build.bat. Emulator exit 0. evidence/T00/ contains expected.txt, ASM.LOG (4.1, zero errors/warnings), LINK.LOG (7.1.30.1), MAIN.LST (8086 instructions), MAIN.MAP (17-byte code, 16-byte data, 256-byte stack), RUN.LOG (NEURO86 READY) and PASS.TAG. A01 demonstrated for smoke executable. Next T01; MVP and release pending.

## T01 — PASS
Changed src/math.inc, src/selftest.inc, src/main.asm and tests/reference.ps1. The arithmetic and index routines document their register ABI. Tests run before the smoke output and return guest status 1 on failure. In a fresh build/T01 directory used the T00 command with the mount changed to build/T01. Emulator exit 0, PASS.TAG, zero assembler warnings/errors and exact T00 output. First attempt. Expected vectors and raw build/run/listing/map evidence: evidence/T01/. Independent gate epoch fixture generator runs under PowerShell. Next T02.

## T02 — PASS
Changed src/gatedata.inc, src/gates.inc, src/text.inc and src/main.asm. Before implementation, tests/reference.ps1 generated evidence/T02/expected.txt. Built and ran using the T00 command with the mount changed to build/T02. First attempt, emulator exit 0, zero assembler errors/warnings, arithmetic regression PASS. Compared every line of RUN.LOG in order with the independent epoch fixture plus the final smoke marker using PowerShell case-sensitive equality. All weights, biases, online mistakes and four post-epoch predictions matched, including XOR epoch 100. Raw logs/listing/map/marker and fixture in evidence/T02/. Next T03.

## T03 — text UI exercised
Changed src/main.asm, src/menu.inc, src/uidata.inc, src/text.inc and build.bat. NEURO86 T runs the math and full gate trace regression. Normal entry runs the menu. First build failed on three out-of-range conditional jumps (evidence/T03/first-assembly.log). Enabled TASM JUMPS for 8086 conditional expansion; second build clean. Ran the T00 command with build/T03 mounted and an additional DOS command "neuro86 < ui.in > ui.log". UI.IN, UI.LOG, expected.txt, ASM.LOG, LINK.LOG, RUN.LOG, MAIN.LST, MAIN.MAP and PASS.TAG are in evidence/T03/. Verified all 120 regression epochs, rejection messages, AND prediction, inspection and capped status. Redirected Esc cancels a line. Console Esc behavior and EOF fixture remain to verify before MVP signoff.

T03 final status PASS. Added console device detection and immediate Esc via DOS character input, retaining file input for automated scripts. Added tests/keys.asm which places 1, Enter, Esc, 0, Enter in the BIOS keyboard buffer. build/T03b passed the math/epoch regression, identical menu fixture and EOF-at-cap prompt. The first keyboard harness timed out at 60 s using the reserved name CON.BAT. Retried as KEYTEST.BAT: DOSBox exit 0; console transcript shows immediate cancel, menu redisplay, then exit. Exact guest test commands in evidence/T03/console/keytest.bat; host used T00 mount pattern with build/T03b and "call keytest.bat". Raw evidence in evidence/T03/console/. Next T04.

## T04 — PASS
Changed src/modelio.inc, src/main.asm, src/menu.inc and src/uidata.inc. Evidence in evidence/T04/: expected.txt, independent 20-byte AND.BIN, guest iotest.bat and redirected inputs, per-case model files and RESULT.LOG, assembler/linker/map/listing, PASS.TAG and full regression RUN.LOG. Host ran T00 command with build/T04 mounted and "call iotest.bat". First attempt, zero errors/warnings. Verified round-trip inspection and prediction, previous AND model byte-for-byte in MODEL.BAK after saving OR. Verified active OR unchanged on all 11 failed loads and three failed saves. Unrelated fixed-name files retained their exact contents. Setting an existing unrelated TMP forces an exclusive-create failure. Next T05.

## T05 — PASS, MVP A01–A08
Clean staging in build/T05, first run; T00 command with mount build/T05 and "call regress.bat". Expected criteria in evidence/T05/expected.txt. Raw logs, guest orchestration, marker files and all I/O outputs under evidence/T05/. Compared all per-case output and models by SHA-256 with T04, exact RUN.LOG and PASS.TAG against T02, and UI/EOF/console traces against T03 after accounting for the added Save/Load menu labels. All matched. Clean 8086 build, code 07DCh, data 026Fh, stack 0100h. No release features started before this checkpoint. Next T06.

## T06 — PASS (A09)
Changed src/pointdat.inc, src/points.inc, src/main.asm, src/menu.inc, src/uidata.inc and tests/{points,stage,run,verify}.ps1. Independent signed-point reference generated evidence/T06/expected.txt before implementation. Commands: tests/stage.ps1 build/T06, tests/run.ps1 build/T06, tests/verify.ps1 build/T06. First attempt, emulator exit 0. The text menu trains on eight unique points and displays scores/predictions for six disjoint held-out points. All six raw scores and predictions matched. MVP regression passed; logs, listing, map and markers in evidence/T06/. Next T07.

## T07 — PASS (A10 dataset portion)
Changed fixtures/generate.py, fixtures/digits.csv, src/digitdat.inc, src/digitvar.inc, src/digits.inc, main/menu includes and tests/stage.ps1. Original 5x7 glyphs and seeded single-pixel variations are defined in the generator. Two python fixtures/generate.py runs produced identical SHA-256 hashes; 250 globally unique patterns, 20 train and 5 test per label (counts.txt). First run exposed menu option 7 colliding with the existing invalid-input test (initial-ui.log). Moved digits to option 8, preserving the test. Commands tests/stage.ps1 build/T07b, tests/run.ps1 build/T07b, tests/verify.ps1 build/T07b. Emulator exit 0, DOS validation and prior regression passed. Raw evidence in evidence/T07/. Next T08.

## T08 — PASS (A10–A11)
Changed src/digits.inc, src/digitvar.inc, src/menu.inc, tests/digitref.py and tests/verify.ps1. Independent python tests/digitref.py generated evidence/T08/expected.txt before assembly implementation. Commands tests/stage.ps1 build/T08, tests/run.ps1 build/T08, tests/verify.ps1 build/T08. First attempt, emulator exit 0. Compared all 500 signed held-out scores, all 50 predictions and tie indicators, all 100 matrix cells, measured accuracy and termination epoch. Ten one-vs-rest models converged at epoch 4; 50/50 correct on this synthetic split. Explicit all-zero-weight tie chose digit 0; blank rejected. All prior regression tests passed. Logs/map/listing in evidence/T08/. Next T09.

## T09 — PASS (A12 primitives/navigation)
Changed src/vga.inc, src/vgadat.inc, src/main.asm, src/menu.inc, src/uidata.inc, tests/stage.ps1 and tests/frames.py. Expected in evidence/T09/expected.txt. Commands tests/stage.ps1 build/T09, tests/run.ps1 build/T09, tests/verify.ps1 build/T09, python tests/frames.py build/T09 evidence/T09. First attempt; exit 0; all previous regressions passed. BIOS mode queries and VRAM readback checked corners and out-of-range coordinates. BIOS keys navigated the actual home/plot/back/exit path. VIDEO.LOG records mode 03h restoration. HOME.RAW and PLOT.RAW are 64000 bytes captured from A000h; PNGs are nearest-neighbor previews. Next T10.

## T10 — PASS (A12–A13)
Changed src/vpages.inc, src/vga.inc, src/vgadat.inc, src/gates.inc, src/main.asm and src/modelio.inc. Expected tests in evidence/T10/expected.txt. Ran tests/stage.ps1, tests/run.ps1 and tests/verify.ps1 against build/T10, then build/T10b after visual inspection identified a wrapping legend and overlapping chart markers. Final emulator exit 0, prior regression passed. Actual BIOS inputs navigated chart, inspector, blank entry, cursor bounds, toggle, score display, clear and exit. Viewed actual framebuffer images. Chart shows the six measured AND epochs. Inspector shows row 01, target 0, prediction 1, error -1, sum -2+0+2=0, parameters (2,2,-2) -> (2,1,-3). Grid showed digit 1 as the unique maximum for the single-pixel fixture. evidence/T10/ contains raw captures, PNG previews, DOS logs, assembly listing and map. Next T11 clean release build and documented demo.

## T11 — PASS, release A01–A14 verified (2026-11-28)
Updated README.md with verified build commands, runtime controls, demo and dataset limits. Added standalone clean test staging (tests/inputs/, modelcases.py, DOS batches), frame checks and fresh reference comparisons. Final hardening added SP/DS/ES self-checks, 2D record-count checks and a stale-stage guard. Two clean builds (build/T11, then final build/release), zero assembler errors/warnings. Final commands from project root:
```powershell
.\tests\stage.ps1 build\release
.\tests\run.ps1 build\release
.\tests\verify.ps1 build\release
python tests/frames.py build/release evidence/T11/release
```
Final emulator exit 0. Output build/release/NEURO86.EXE; SHA-256 in evidence/T11/release/SHA256.txt. Raw final logs, 8086 listing, segment map, test artifacts, traces, real frames and verification.txt are in evidence/T11/release/. All seven final frames matched the visually inspected T10b captures byte-for-byte. Earlier attempted runs and repairs remain documented above.

| Gates | Final evidence under evidence/T11/release/ | Verified outcome |
| --- | --- | --- |
| A01, A08 | ASM.LOG, LINK.LOG, MAIN.LST, MAIN.MAP, RUN.LOG, PASS.TAG | Clean assemble/link/DOS execution; arithmetic, overflow, index and ABI checks |
| A02–A04 | RUN.LOG, verification.txt | All 120 online epoch records matched the independent reference; four separable gates converged and XOR capped |
| A05, A07 | UI.LOG, EOF.LOG, CONSOLE.LOG, KEY.TAG | Input rejection, overlong line drain, inspect, predict, immediate console Esc and return to DOS |
| A06 | round/, missing/, short/, long/, magic/, version/, kind/, gate/, status/, shape/, epoch/, sum/, tmp/, bak/, dat/ | Binary round-trip, backup, malformed-file rejection, unchanged active model and unrelated files |
| A09 | POINT.LOG | Six held-out signed scores and predictions matched |
| A10–A11 | DIGIT.LOG, verification.txt; fixture counts in evidence/T07/counts.txt | Balanced disjoint data, ten neurons, 500 scores, 50 predictions, tie and blank cases, 10x10 confusion matrix. 50/50 correct on synthetic held-out data |
| A12–A13 | VIDEO.LOG, HOME/PLOT/CHART/INSPECT/GRID/BLANK/CLEAR.RAW and corresponding PNGs | Real mode-13h captures, clipped primitives, keyboard navigation/editing, measured plots, actual update inspector, prediction scores, and mode-03h restoration |
| A14 | verification.txt, ASM.LOG, LINK.LOG, SHA256.txt, README.md in project root | Clean documented release build and full regression |

Mandatory queue complete. No unresolved blockers. Git history and commits were unavailable because the workspace was supplied without .git. No remote operations. Resume only for a new request or a discovered regression.

## Independent release audit — PASS
Fresh baseline build/audit reproduced the original binary. Found and repaired stale-stage and guest failure handling in tests/run.ps1, gate record representation/validation in src/gatedata.inc, gates.inc and text.inc, and overflow-before-store ordering in src/digits.inc and points.inc. Existing regression expectations retained. New tests/audit_novel.py generated independent expected values and alternate held-out records for build/auditnovel. Full candidate regression passed in build/auditcandidate and build/auditfinal; byte-identical binaries. build/auditnegative exercised rejection; evidence/audit/negative.txt records the expected host failure. All 500 alternate scores matched. Prior release preserved. Final reports in project root, commands in FINAL_TEST_REPORT.md, per-gate evidence in REQUIREMENTS_TRACEABILITY.md. Physical hardware and I/O fault-injection limitations in KNOWN_LIMITATIONS.md.

G01–G04 IN_PROGRESS. Audited pixel/vtext/vnum, chart, plot, inspector, digit grid, BIOS input and capture. Existing pages depend on prior terminal training. Preserve build/release and build/auditfinal; use fresh graphics stages.

## Graphical release — 2026-11-29

G01 PASS. Normal entry opens the VGA dashboard; NEURO86 D selects diagnostics. Shared learners suppress DOS output during a graphical session. The entry video mode is restored and queried before return.

G02 PASS. Graphical gate selection, epoch cap, training counters, accuracy, weights, bias, prediction, chart and intermediate update inspector. Graphical storage confirms saves/loads and displays success or failure. Raw captures UI00–UI23 and PROGRESS.RAW in evidence/graphics/final show the exercised workflow.

G03 PASS for keyboard workflow. Decision boundary and held-out table, digit training, canvas, raw scores, per-neuron weights/bias and a count-labelled colour heatmap are available from the dashboard. Optional INT 33h mouse support is implemented for dashboard cards and canvas cells; physical pointer interaction was not independently exercised. Keyboard operation covers every function.

G04 PASS. Fresh build/graphicalQA assembled without warnings/errors. tests/run.ps1 executed the entire original diagnostic/VGA suite, the 40-state graphical BIOS keyboard sequence, and the actual no-argument executable. DEFAULT.TAG confirms default launch/exit. tests/verify.ps1 passed A01–A14 and the additional desktop checks. DESKTOP.LOG and DEFAULT.LOG are empty, demonstrating suppression of terminal output. Every captured graphical screen and training panel was visually reviewed; bitmap previews and contact sheets are in evidence/graphics/final. Original release and audited release hashes verified unchanged.

Published build/graphical/NEURO86.EXE is copied from the tested stage; hash in evidence/graphics/final/SHA256.txt. README documents launch, controls and clean test commands. New implementation files are desktop.inc, deskdat.inc and boundary.inc; existing render/input and ML modules have scoped graphical hooks. Test scripts use explicit D for the preserved terminal tests. No expectations for A01–A14 were weakened.

Final visual cycle checkpoint: baseline inventory and new specifications recorded. build/visual02 passes the existing regression; reference dashboard work remains under review. See VISUAL_PROGRESS.md for the session-limit stop, pending V01–V06 and exact next actions. No candidate promoted.

2026-12-03 resumed visual cycle checkpoint persisted in VISUAL_PROGRESS.md. Gate step/reset, signed input and help implemented; launcher prototype exercised. User physically stopped Computer Use during live input investigation. Final QA, interaction verification and promotion remain pending.

2026-12-03: two clean candidate builds and full existing regression pass; SHA-256 and preserved baselines in evidence/rc/hashes.txt. Launcher isolation tests and 50 novel digit oracle cases passed as detailed in VISUAL_PROGRESS.md. Live Enter/shortcut/mouse behavior remains unverified and candidate is not promoted. See VISUAL_PROGRESS.md for exact next actions and limitations.

2026-12-03: `build/livebios` exercises normal (guided=0) BIOS keyboard polling through G, Esc, Esc, Enter; the four VGA captures in evidence/rc/livebios show the resulting navigation. This is automated input, not physical verification. Additional source-level release gaps and exact next action are recorded in VISUAL_PROGRESS.md.

2026-12-03 visual repair, first iteration: added a pre-change failing check in tests/checkvisualdata.py; it failed at the first absent training point on build/rc01. Added class-coloured actual training points, trained parameter display, matrix-derived sample count and accuracy, and synthetic-data notice. build/vizrepair01 assembled and passed full existing regression and the focused framebuffer checks; evidence/vizrepair01-regression.txt, evidence/vizrepair01-check.txt and screenshots evidence/vizrepair01. Visual review exposed an overlap between the X-axis label and the new bias label and missing training-colour legend. Adjusted placement and added legend in source; a fresh rebuild and review are pending. No acceptance signoff or release promotion.

2026-12-03: build/vizrepair02 full regression and focused training-point/heatmap checks pass. Actual screens reviewed in evidence/vizrepair02. A separate two-process DOS test reproduced loss of paused status and step restart; evidence build/pauserepro and details in VISUAL_PROGRESS.md. Persistence repair remains in progress.

2026-12-03: paused persistence repair passes existing regression in build/pausefix01 and a two-process targeted epoch-1 to epoch-2 test in build/pauseverify01. Versioning is documented as D09. Malformed v2 inputs and GUI end-to-end verification remain pending; see VISUAL_PROGRESS.md.

2026-12-03: ten malformed paused-version model cases were rejected in build/pauseinvalid03 with preloaded active model sentinels intact; previous two instrumentation attempts are retained and described in VISUAL_PROGRESS.md. Focused visual data assertions are now included in tests/verify.ps1. Graphical persistence workflow and remaining release gates are pending.

2026-12-03: scripted graphical save, process exit, load, paused-status inspection and resumed step passed in build/guipause01. Actual framebuffer evidence and limitations are recorded in VISUAL_PROGRESS.md.

2026-12-03: build/pausefix02 and pausefix03 passed the full current verifier, including independently calculated decision-boundary pixels, and produced identical executable SHA-256 C0D2276E534616F947A2BC19DF6071D08E0C95F5513822480D8DE409026D1927. These are unpromoted candidates, with remaining gates and next action in VISUAL_PROGRESS.md.

2026-12-03: stepped traces for all five gates (120 epochs) match the independent reference in build/allsteps01. Isolated launcher tests for current candidate passed, with the BIOS-queued-exit qualification in VISUAL_PROGRESS.md. Live physical input remains pending.

2026-12-03: test-only build/coords01 exercised signed 2D boundaries, zero, invalid 9, repeated digit and nonnumeric input through the real editor and scorer; see evidence/rc/coordinate-verification.txt and VISUAL_PROGRESS.md.

2026-12-03: Gate Lab now displays the last recorded online mistake count and reports unavailable when no history is retained. build/gatemetrics01 passes the full regression and focused framebuffer test; screenshot and evidence paths are in VISUAL_PROGRESS.md. Earlier candidate hashes no longer describe current source.

2026-12-03: corrected gate-selector synchronization when loading v1 models; guest reproduction and repair are in build/gateloadrepro and build/gateloadfix. Rebuild and full regression pending; previous hashes no longer describe current source.

2026-12-03: full regression and two identical clean builds after the v1 selector fix passed; hash and evidence in VISUAL_PROGRESS.md. Repeatable selector test added as tests/gateload.ps1. Release acceptance remains open.

2026-12-03: fixed a guided-test progress screenshot collision found during repeated graphical training. build/guigates02 completed and its 24 states were visually reviewed. Fresh regression and two-build reproducibility remain necessary after this change. Current-source novel digit score audit passed; details in VISUAL_PROGRESS.md.

2026-12-03: Model Storage now shows actual gate/epoch or a no-model state. build/storage01 passed the full regression and screenshot review; current source requires two fresh builds. Details in VISUAL_PROGRESS.md.

2026-12-03: two clean review builds pass the complete current regression and match hash 6C5F21C15CC53B8E7BB7A4632BD82C1463FE47FB89ABF22F91F9E716A2FF0C90. Candidate launcher tests passed with a queued-exit qualification. Physical input, remaining visual/components, complete journeys, audits and release promotion remain open; see exact checkpoint in VISUAL_PROGRESS.md.

2026-12-03: new user request starts isolated Mode 12h graphics feasibility before any application migration. Existing source and releases preserved. See GRAPHICS_PROGRESS.md.

2026-12-03 Mode 12h prototype assembled and captured actual VGA planes in isolated stages. Programmatic mouse positioning and mode restoration passed; repeated-fill timing and outstanding feasibility work are recorded in GRAPHICS_PROGRESS.md. Native-resolution layouts are in MODE12_LAYOUTS.md. Application migration and release are pending.

2026-12-03 Mode 12h test-only font timing yielded one BIOS tick for ten redraws of a seven-glyph sample at configured 20,000 cycles/ms. One earlier instrumentation build failed due to mismatched metric length and is retained. Full font coverage, primitive safety, interaction and migration remain pending; see GRAPHICS_PROGRESS.md.

2026-12-03: isolated Mode 12h prototype now includes a slow clipped rectangle fallback with a tested bottom-right clipping case; proof and limitations in GRAPHICS_PROGRESS.md. Application and release remain unchanged.

2026-12-03: Mode 12h prototype now programs and reads back the custom 16-colour VGA DAC, and the actual planar framebuffer was reconstructed with those colours. Evidence and outstanding prototype tasks are recorded in GRAPHICS_PROGRESS.md. No application migration or release claim.

2026-12-03: Mode 12h prototype programmatically exercised mouse extrema (0,0)/(639,479) and guest hit-test edge conditions; physical mouse remains unverified. See GRAPHICS_PROGRESS.md.

2026-12-03: Mode 12h test-only prototype added and verified a basic planar bordered icon primitive. The required complete component and font libraries remain pending; evidence and exact checkpoint in GRAPHICS_PROGRESS.md.

2026-12-03: isolated Mode 12h prototype now renders an original partial 5×7 alphabet at two scales; actual screenshot and limitations in GRAPHICS_PROGRESS.md. Other font sizes and application migration remain pending.

2026-12-03: Mode 12h prototype renders and compares native 5×7, derived 6×8 and derived 8×8 samples plus a doubled heading; actual screenshot and limitations in GRAPHICS_PROGRESS.md. Full character coverage and application screens remain pending.

2026-12-03: Mode 12h attribute-register and DAC readback now both pass in isolated prototype build/mode12font03; evidence in GRAPHICS_PROGRESS.md. No product migration or release claim.

2026-12-03: isolated custom text renderer now checks screen edges; a doubled glyph at the bottom-right corner passed the framebuffer check in build/mode12font04. Remaining coverage and application migration are recorded in GRAPHICS_PROGRESS.md.

2026-12-03: prototype timing now includes repeated 24-character custom 8×8 text; see GRAPHICS_PROGRESS.md for actual measurements and scope. Full renderer/components, interaction and product screens remain pending.

2026-12-03: Mode 12h prototype validates BIOS-queued scan/ASCII codes for Right, Enter and G. It does not establish live Windows or physical keyboard input; details in GRAPHICS_PROGRESS.md.

2026-12-03: Mode 12h font prototype now contains 95 printable ASCII glyphs with distinct lowercase and checks every 8×8 specimen pixel against its bitmap data. Screenshot, timing and limitations in GRAPHICS_PROGRESS.md; application not migrated.

2026-12-03: isolated Mode 12h text prototype adds bounded string traversal and measured width, including guest checks for expected width and overlong input rejection. Details and limitations in GRAPHICS_PROGRESS.md.

2026-12-03: isolated Mode 12h text measurement now tests 127-character boundary, overlong input and non-printable rejection; the initial ineffective host replacement is explicitly recorded in GRAPHICS_PROGRESS.md.

2026-12-03: two clean isolated Mode 12h prototype builds match and pass their current checks. This is not a final application reproducibility or release result; details in GRAPHICS_PROGRESS.md.

2026-12-03: tested four visual states of an isolated Mode 12h button primitive; no application control or screen is claimed complete. See GRAPHICS_PROGRESS.md.

2026-12-03: Mode 12h isolated chart primitive now includes labelled test axes and tick labels, with actual VGA framebuffer checks. The bars are test data only; no application screen is claimed complete. See GRAPHICS_PROGRESS.md.

2026-12-03: documented a conditional DOSBox Mode 12h feasibility decision and created a separate byte-verified source candidate under modern/. No application screen has been migrated; prototype remains separate and unpromoted. Details in GRAPHICS_PROGRESS.md.

2026-12-03: extracted and tested an isolated bounded Mode 12h planar fill; two negative controls found and drove repairs to sequencer state and direction-flag preservation. Full-frame pixel comparison passes; see GRAPHICS_PROGRESS.md. It is not yet integrated into the application.

2026-12-03: first Mode 12h fill/restore diagnostic compiled into the isolated modern/src candidate; build/modernint01 passes the full existing regression plus diagnostic. Normal interface remains Mode 13h. See GRAPHICS_PROGRESS.md for exact next action and limits.

2026-12-03: extracted Mode 12h text component passes four-style whole-frame verification and a VGA controller-state negative-control/repair; ABI and limitations are in GRAPHICS_PROGRESS.md. Application integration remains pending.

2026-12-03: isolated candidate now compiles the tested Mode 12h text module and exercises it in its Z diagnostic. build/modernint02 passes the full original regression and diagnostic; normal UI remains the older Mode 13h interface. See GRAPHICS_PROGRESS.md.

2026-12-03: optimized the isolated arbitrary Mode 12h rectangle with a planar interior and bounded BIOS edge pixels. Whole-frame tests cover 160 deterministic cases; observed benchmark and restrictions in GRAPHICS_PROGRESS.md. Integration and GUI screens remain pending.

2026-12-03: isolated candidate integrates the checked clipped rectangle layer into Z; build/modernint03 passes the existing regression and diagnostic. Normal GUI remains unchanged pending screen migration. See GRAPHICS_PROGRESS.md.

2026-12-03: extracted Mode 12h palette initialization passed register/DF and actual VGA attribute/DAC readback tests in build/p12test01; see GRAPHICS_PROGRESS.md.

2026-12-03: standalone Mode 12h dashboard drawing, focus and card-boundary tests pass in build/d12test03; actual captures reviewed. Input integration and all other screens remain incomplete; see GRAPHICS_PROGRESS.md.

2026-12-03: Mode 12h dashboard focus updates now redraw two cards; actual partial frame equals full redraw and measured one BIOS tick in build/d12test06. See GRAPHICS_PROGRESS.md for evidence and limitations.

2026-12-03: standalone Mode 12h dashboard now contains six checked pictograms, with actual frame review. Integration, real input verification, all other screens and release remain pending; see GRAPHICS_PROGRESS.md.

2026-12-03: opt-in Mode 12h dashboard and BIOS-queued real gate-screen handoff pass the full existing regression in build/modernint06. Default and later screens remain Mode 13h; icon changes are undergoing integration. No release promoted. See GRAPHICS_PROGRESS.md.

2026-12-03: integrated Mode 12h dashboard pictograms pass existing regression in build/modernint07; the default and later screens remain Mode 13h. An isolated signed-number component passes actual VGA tests including -32768. See GRAPHICS_PROGRESS.md.

2026-12-03: extracted a shared Mode 12h shell and verified both dashboard focus frames remain byte-identical. Gate Lab and the other Mode 12h screens are still in progress; see GRAPHICS_PROGRESS.md.

2026-12-03: build/modernint08 was not accepted: integrated Z diagnostic contained a duplicated stale text-width assertion and the run timed out. Diagnostic rewritten; retest pending. See GRAPHICS_PROGRESS.md.

2026-12-04: resumed partial Mode 12h 2D implementation. Fixed a test harness include and corrected plot-click Y-coordinate register corruption; guest coordinate-boundary checks passed in build/p12map01. Exact evidence, remaining edit semantics and next action are in GRAPHICS_PROGRESS.md. No release promoted.

2026-12-04: Mode 12h 2D editor now stages changes and validates/cancels safely; build/p12edit01 tests the affected guest routines. Independent digit testing found a hand-drawn 4 predicted as 5 by both model and oracle, and exposed a wrong displayed bias; the display defect was repaired and a negative-control framebuffer check added. Full evidence and limitations in GRAPHICS_PROGRESS.md; final release remains pending.

2026-12-04: current modern candidate build/modernresume03 passes the expanded original and Mode 12h 2D/digit verifier after correcting the host checker font path. See GRAPHICS_PROGRESS.md for evidence and remaining gates. No release promoted.

2026-12-04: two current modern candidate builds (modernresume03/04) pass expanded Mode 12h 2D/digit and original regression, with matching SHA-256 064609B171FE149C7EB053B6546240E85C24768583138FE6BA8D6E17FB28CB8D. The classifier misidentifies an unseen hand-drawn 4 as 5, matching the independent scores; this limitation is recorded. Multiple Mode 12h screens, physical interaction and release verification remain unfinished. See GRAPHICS_PROGRESS.md for the exact checkpoint.

2026-12-04: first Mode 12h learning analytics screen renders actual six-epoch AND history and an empty state; framebuffer/reference test evidence in GRAPHICS_PROGRESS.md. Interaction and integration checks remain pending.

2026-12-04: Mode 12h analytics now renders actual gate history, empty state and back control; guest hit bounds and independent curve pixels pass in build/a12test02. Integrated regression and physical interaction remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: Mode 12h heatmap empty/trained states and all 100 cell colours pass fixture checks in build/h12test02; header overlap repaired. Integration regression and remaining screens are pending. See GRAPHICS_PROGRESS.md.

2026-12-04: Mode 12h CPU inspector now renders real last-update data with an explicit empty state; trained and empty VGA captures and guest assertions pass in build/i12test02. Full integration and live controls remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: initial Mode 12h model manager renders active model information and save/load controls; direct guest round-trip and button-boundary test pass in build/f12test01. Confirmation and live input remain unverified; see GRAPHICS_PROGRESS.md.

2026-12-04: Mode 12h model manager and help screens implemented and individually captured/tested; model load confirmation exercised via BIOS queue. Full integration, physical input and release verification remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: modernall01 passed integrated analytics/heatmap/inspector/model/help tests before the latest model dialog change. Model confirmation now has native hit-tested buttons; targeted build/f12test04 passes. Full regression, screenshot of dialog and physical input remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: identified and corrected Mode 12h gate wrapper loss of a restored epoch limit and stale loaded flag; targeted retest pending. See GRAPHICS_PROGRESS.md.

2026-12-04: Mode 12h gate wrapper preserves a saved cap and resumes correctly in build/g12resume01; stale loaded state on a new gate was also tested. Added regression test; full current-source suite remains pending.

2026-12-04: integrated Mode 12h regression modernall04 passed with digit training epoch feedback. Subsequent spacing and capped-status fixes require the in-progress fresh build; sidebar navigation and physical input remain incomplete. See GRAPHICS_PROGRESS.md.

2026-12-04: digit progress frame captured and spacing repaired in build/digitprogress01; build/modernall05 passed before that spacing-only change. A cramped button label and remaining live navigation are open. See GRAPHICS_PROGRESS.md.

2026-12-04: shared sidebar hit-test integration initially failed in build/navintegration01; repaired a carry-flag error and retained the failed evidence. Fresh testing is required; see GRAPHICS_PROGRESS.md.

2026-12-04: shared Mode 12h sidebar integration passed navintegration02 including synthetic hit boundaries. Gate screenshot exposed an incorrect READY back affordance; a shared header repair passed targeted build/g12visual02. Full regression after the header change and live interaction remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: build/navjourney01 passed a BIOS-queued dashboard→gate→help→dashboard→exit journey and checked restored video mode; added it to the modern regression. It does not establish physical input. See GRAPHICS_PROGRESS.md.

2026-12-04: modernall06 passed the full suite before modal navigation changes; build/modalnav01 then verified keyboard truth-table, 2D-table and digit-weights navigation. Live mouse and current-source integrated regression remain pending; see GRAPHICS_PROGRESS.md.

2026-12-04: modernall07 passed the full suite before the new exit dialog. Targeted build/exitdialog01 passed keyboard and hit-boundary checks; evidence/mode12/exitdialogshot01.png was inspected. Full current-source integration and physical interaction remain pending. See GRAPHICS_PROGRESS.md.

2026-12-04: modernall08 passed full integration after the exit dialog; analytics then gained a numeric epoch axis, tested and visually inspected in build/analyticsaxis01. Full regression after that visual change remains pending; see GRAPHICS_PROGRESS.md.

2026-12-04: modernall09 passed current-source integration (SHA-256 E8D1FAC3012D395167BA2818AF237364D69D84306A775D5132BF1587D57B6841). An isolated 4:3 DOSBox Staging config completed an automated GUI journey in displayqa01; visible scaling and live input remain unverified. See GRAPHICS_PROGRESS.md.

2026-12-04: inspected real paused-gate truth and signed-input error frames from build/truthvisual01 and inputerror01. The error test confirms coordinate preservation; physical input and final acceptance remain open. See GRAPHICS_PROGRESS.md.

2026-12-04: isolated Mode 12h launcher trial passed from a relocated path with spaces and D: mount using a BIOS-seeded exit; final unmodified package and visible scaling remain unverified. See GRAPHICS_PROGRESS.md.

2026-12-04: no running DOSBox window was available to Computer Use, so no physical interaction was claimed. Isolated candidate launcher with a test-only queued exit passed from a path containing spaces. See GRAPHICS_PROGRESS.md.

2026-12-04: preliminary clean candidates modernall09/10 passed and hashes match; they are not final releases. build/journey12a passed a BIOS-queued multi-module gate/2D/digit/analytics/heatmap/exit journey; physical input and other journeys remain open. See GRAPHICS_PROGRESS.md.

2026-12-04: build/editjourney01 passed BIOS-queued graphical gate step/reset and signed 2D invalid-input recovery/commit; added to modern regression. Full integration with the new journey tests and live input remain pending. See GRAPHICS_PROGRESS.md.

2026-12-04: historical audit and release reports now explicitly identify their older-candidate scope and point to the current Mode 12h ledger; final audits remain open.

2026-12-04: modernall11 passed integration including both new BIOS journeys. Corrected analytics epoch labels after paused-model load; targeted build/axisresume01 passed real persistence and reference curve checks. Previous hashes are superseded; full regression and two fresh builds remain required.

2026-12-04: modernall12 passed before a confirmed stale-inspector trace repair. Targeted builds inspectorresume01/02/03 verified real updates versus a resumed zero-update epoch and the corrected empty frame. Full current-source regression and fresh reproducibility builds remain pending.

2026-12-04: build/storejourney01 passed a two-process Mode 12h graphical save/relaunch/load with actual model parameters and BIOS input; integrated test added. Current-source full regression and physical input remain pending.

2026-12-04: corrected an integration-verifier reporting race: modernall13 predates STORE12 despite a later host output line. The verifier now requires per-journey artifacts; fresh full regression is pending. See GRAPHICS_PROGRESS.md.

2026-12-04: build/storeinvalid02 passed graphical valid save/relaunch/load and malformed-load recovery with active state preserved. Test integrated; full fresh regression remains pending. See GRAPHICS_PROGRESS.md.

2026-12-04: modernall14 guest suite completed, but host verification exposed a DOS 8.3 test-directory mismatch (STORECAS versus storecase). Corrected the test path; the stage also predates badcase integration. A fresh full run is required.

2026-12-06: modernall15 passed recorded integration; digit journey assertion remains unresolved and is recorded in GRAPHICS_PROGRESS.md. No candidate promoted.

2026-12-06: independent single-pixel reference yields scores [-3,0,-2,1,0,1,-4,1,-5,-6], first-maximum class 3 with a three-way tie. Guest comparison and root-cause verification remain pending; see GRAPHICS_PROGRESS.md.

2026-12-06: guest digit recognition captured before clear independently matched all features, model words, scores, class 3 and tie. Corrected test oracle and added keyboard journey to regression; full run pending.

2026-12-06: modernall16 passed full automated integration including corrected digit keyboard journey. Physical input, visual acceptance, release audit and packaging remain open; see GRAPHICS_PROGRESS.md.

2026-12-06: releasecheck01 passed a fresh full regression. Self-contained DOSBox packaging and physical visual/input acceptance remain open; see GRAPHICS_PROGRESS.md.

2026-12-06: two clean candidate stages passed modern regression; hash evidence and unresolved gates are recorded in GRAPHICS_PROGRESS.md. No release promoted.

2026-12-06: isolated external-DOSBox package candidate assembled and missing-tool behavior tested after extraction; it is not a final release. See GRAPHICS_PROGRESS.md.

2026-12-06: extracted candidate launcher completed in a spaced path with test-only external BIOS-key proxy. Interim automated audit retained; release not promoted.

2026-12-06: A01–A28 status and source security observations recorded in evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md; unresolved gates remain explicit. No release promoted.

2026-12-06: inventoried 139 procedures/direct callees; stack depth, graphics caller audit and complete automated journeys remain open. See GRAPHICS_PROGRESS.md.

2026-12-07: stack proof (96 B app worst case), stack raised to 1 KiB, runtime watermark max 106 B; graphics caller audit repaired 32-bit score display defects; GFXB12/MOUSE12/DASH12 added; two identical clean builds and package candidate 02 verified. Only human gates remain; see GRAPHICS_PROGRESS.md and evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md.

2026-12-07: fresh checkout lacked gitignored golden logs and the package QA proxy source. Added independent oracles (checkuilog.py, checkiocases.py), qaproxy.cs, evidence versioning rules; no application source change. Stack proof reproduced; stackprobe06 and two clean builds (releasecheck06/07) PASS with the candidate 02 executable hash. See GRAPHICS_PROGRESS.md.

2026-12-07: candidate 03 (same executable) packaged and verified after extraction; checkrelease PASS. Only human gates and promotion remain; see evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md.

2026-12-08: final submission preparation. Root FAIL.TAG confirmed stale (reproduced from build.bat in the repo root) and removed. Added tests/securitycheck.py (S1–S9 PASS, run by verifymodern). Visual review: 6 cosmetic defects, executable unchanged. Launcher documented as the official entry point; bare executable = legacy Mode 13h. Fresh-clone verification PASS after quoting DOSBox mount paths in the runners. Manual checklist MANUAL_ACCEPTANCE_CHECKLIST.md. Physical acceptance pending.

2026-12-08 candidate 04 (physical acceptance failure repair, branch repair/candidate-04): the physical test of candidate 03 failed. Reported: screen glitch on keys and clicks, Digit Studio training appeared to block until Enter, and weights, bias, digits and X/Y could not be entered. Diagnosed causes: every interaction did a full repaint (black clear plus BIOS per-pixel text, 0.25–0.36 s, visibly progressive); the mouse pointer was hidden permanently (INT 33h hide-counter imbalance); clicks during the repaint were lost; training showed no completion state and keys typed during it replayed afterwards; there was no cancel; the gate weight, bias and cap editors were missing; the X/Y draft was invisible. Not non-termination: digit training converges in 4 epochs. Repairs: planar renderer (3.8–4.2× faster; the 177 regression frames stayed byte-identical before the panel change), no-clear interaction repaint, one shared input loop (ui_wait: idempotent pointer, INT 33h press latching, held-key and auto-repeat suppression via a read-only port 60h read, key flush after training), Esc stops training after the current epoch, completion and stop messages, and a shared validated numeric editor for gate W1/W2/Bias/cap and 2D X/Y. Typed gate values reach the engine, and Train/Step continue from them (manualStart). Learning algorithm unchanged. Coverage gap: old harnesses pre-stuffed all keys, ignored pointer visibility and checked only end states. New: KEYFEED.INC (keys released at idle points, busy keys during training, idle-frame capture), MOUSE12 hide counter/AX=5/fast and held clicks, INTER12 + checkinter12.py (8 journeys, 20 idle frames, 8 incremental=full redraw states); 5/5 reintroduced defects detected. Full regression build/repair04c PASS (106 PASS lines); securitycheck S1–S9 PASS; stack proof 90 B (stackprobe07 max 110/1024 B, 47 processes). Evidence evidence/repair04/. Physical acceptance pending; v1.0.0 not promoted.

2026-12-08 candidate 04 release check: two clean stages (build/repair04c, build/releasecheck08) PASS with byte-identical NEURO86.EXE SHA-256 9A11D71854C17F3B37A4F521E449C305FA39940230B14AA4F15A3B9A73D2FEE8 (0 errors, 0 warnings). Unpromoted build/academic-package-candidate-04.zip (in the repository checkout's build/) SHA-256 1C6AD87FBA4A9771E13B281FF38C9D4F8F5CF92EEA9D1E39695A7F0B24EE3420, 108 files plus MANIFEST.SHA256, from releasecheck08. tests/packageqa.ps1 -KeysCom PASS in 'build/Package QA 04 with spaces' (evidence/repair04/PACKAGE_QA_04.txt). The DOSBox configuration now uses mouse_capture = seamless. Candidate 03 (ZIP 198CA0A2…7ED67, executable 0796EB3E…ADF64) is preserved unchanged on main and in the original working copy's build/. Physical acceptance: MANUAL_ACCEPTANCE_CHECKLIST.md (candidate 04). v1.0.0 not promoted.

2026-12-10 candidate 05 (typography and graphics quality, branch visual/candidate-05 from 586a275 (formerly a6b5592)): the seven screenshots referenced in the request were not received, so candidate 04's own framebuffer is the "before" evidence. Causes found: custom fonts without descenders (glyphs), and DOSBox bilinear texture output at 1.5x plus automatic CRT colour emulation (emulator). The renderer's pixel placement was exact. Text now uses the VGA BIOS 8x14 and 8x16 ROM fonts, copied at run time (C12FONT.INC removed), in five styles including bold headings and 2x metrics. Palette mapped to the colour targets. The configuration uses OpenGL with the sharp shader and image adjustments off. Every screen was re-laid out. Fixed V1–V6 and three defects found by checks: a digit error-line leftover and two unbalanced error paths. Learning algorithms, file format and input handling are unchanged. FONT12 specimen added to the regression, with host checks against the dumped ROM glyphs (tests/font12.py, checkfont12.py). Frame checkers were updated with exact assertions, and font mutations are rejected. Two clean builds pass with identical NEURO86.EXE 5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9. Stack max 110/1024 B; static proof 94 B; S1–S9 PASS. Evidence in evidence/visual05/. Not promoted.

2026-12-10 history rewrite (owner-authorized): the Claude co-author trailer was removed from three commits. New IDs: 9f31ef8 -> d3bb888 (main), a6b5592 -> 586a275 (repair/candidate-04), 5c4fa62 -> 5e51bb1 (visual/candidate-05). Authors, dates, messages and file trees are otherwise identical, and executable and package hashes are unchanged. Packaged copies inside the candidate ZIPs still cite the old IDs. Local backup tags backup/* keep the original commits.

2026-12-10 portfolio README: README.md rewritten as the project overview (screenshots from evidence/visual05, features, algorithms, Mermaid architecture and workflow diagrams, technology, manual TASM build, verified results, limitations). The former operating and verification text moved to docs/BUILD_AND_VERIFY.md. .gitattributes pins .asm/.inc as Assembly and marks tooling, tests, evidence and earlier snapshots linguist-vendored; no files removed. tests/consolidate.py writes the single-file NEURO86.ASM; TASM output is byte-identical to the multi-file build (5A857D5E...54CB9). Not promoted; physical acceptance pending.

2026-12-10 project consolidation (owner request): one canonical project at D:\Neuro86, a clone of Wanoleo/Neuro86. Before any removal, D:\Neuro86-main (both working copies with all build/ outputs and packages, 16,554 files) was copied to D:\Neuro86-backup-2026-12-10 together with a verified git bundle of every branch and backup tag; a content scan found no file in the old folders missing from git history apart from local settings. Layout: src/ (former modern/src, tree-identical to candidate 05, main.asm + 58 includes), bin/NEURO86.EXE (5A857D5E...54CB9), dosbox/NEURO86.CONF, tests/ (regression only; oracles moved from evidence/T03-T08 to tests/expected/, build.bat and the runner configuration moved into tests/), fixtures/, docs/ (screenshots/, verification/, CONTROLS.md). Removed from the working tree, preserved in history and the backup: the Mode 13h src/, modern/graphics12, prototype/, design/, packaging/, launchers, per-candidate evidence/, superseded root reports, and package/consolidation tooling (makepackage, packageqa, qaproxy.cs, checkrelease, launcher, consolidate). Test paths updated. Verification: full regression build/reg01 PASS (111 PASS lines; NEURO86.EXE byte-identical); static stack proof 94 B; stack watermark build/stk01 PASS (48 processes, max 110/1024 B); manual DOSBox build with the documented commands (mount c D:\Neuro86, cd \src, t:\tasm main.asm, t:\tlink main.obj,neuro86.exe) 0 errors, 0 warnings, identical EXE, NEURO86 Z PASS. Not promoted; physical acceptance pending.

2026-12-11 documentation: the owner saw a different interface after a manual build. Investigation: src/ tree and all NEURO86.EXE copies identical to candidate 05 (5A857D5E...54CB9); the difference came from starting NEURO86 without an upper-case Y (legacy 320x200 dashboard) and from DOSBox personal defaults (3000 cycles, CRT shader, click-capture mouse). README, docs/BUILD_AND_VERIFY.md and the manual checklist now give the exact launch command (dosbox -noprimaryconf -nolocalconf -conf dosbox\NEURO86.CONF, as the former launcher used) and the upper-case Y requirement. No source, executable or structure change.
