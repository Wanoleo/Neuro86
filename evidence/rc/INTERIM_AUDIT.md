# Independent candidate audit — provisional

Candidate source after the v1 selector repair is under regression. This report is not a release acceptance decision. Earlier FINAL_AUDIT.md and SECURITY_AUDIT.md describe the older `build/auditfinal` binary and must not be interpreted as approval of this GUI candidate.

## Requirements and runtime evidence

- A01–A14: the prior current-source build `gatemetrics03` passed the existing complete DOSBox verifier. Fresh verification after the selector repair is running in build/gateloadfinal01 and build/gateloadfinal02. That verifier includes v1 malformed model files, gate/2D/digit reference comparisons, math tests, real VGA captures, and mode exit checks; it does not prove physical interaction or every failure mode.
- A15–A19: default VGA entry, visual framebuffer sequences, a normal BIOS-queued exit, model confirmation, and graphical training/prediction have test evidence. The complete live workflow remains unverified.
- A20–A21: all 120 single-step epochs match the independent gate reference in build/allsteps01. The signed editor/scorer boundary and rejection cases are in build/coords01. GUI and physical input coverage is incomplete.
- A22–A23: help and scripted keyboard navigation are captured, but physical keyboard and mouse event delivery is unresolved. User assistance has been requested; no result has been assumed.
- A24/A27: candidate screen captures and contact sheets in evidence/pausefix02 were visually inspected; gate metrics and 2D/heatmap changes were separately inspected in evidence/gatemetrics01 and evidence/vizrepair02. The dashboard approximates the reference in 320x200 and uses coarse ROM glyphs. Other screens remain text-heavy and do not fully demonstrate the requested reusable buttons, pressed/disabled states or consistent panel treatments. Do not mark these gates passed.
- A25–A28: isolated launcher tests include a relocated path with spaces, absent inputs and a guest failure, with a test-only BIOS exit helper. No canonical distribution, unmodified full workflow, final reports or ZIP has passed all gates; these remain open.

## Security and integrity observations

Version 1 file parsing, checksum, staged publication and failed-load preservation are exercised by the existing suite. Version 2 paused-model files are 22 bytes and require status, bounded epoch/limit, shape, gate and checksum; build/pauseinvalid03 covers ten malformed cases and active-state sentinels. Checksums are not authentication. Filesystem interruption and disk fault behavior are not exhaustively simulated.

The source selects TASM `.8086`; the current TASM build reports no errors or warnings. The map for the previous build/gatemetrics03 should be rechecked after final build; no physical 8086 execution has been performed. Stack balance is checked in a gate self-test, but maximum interrupt stack consumption is not measured. DOSBox supplies no security isolation from mounted host files. No external ML runtime is used.

## Data limitations

The fixture contains 250 globally distinct synthetic records, balanced 20 training and 5 held out per class. The independent extra audit generated 50 disjoint triple-flip variations and matched all 500 scores with the sparse oracle, but these examples share the ten synthetic templates and do not establish performance on real handwriting. `evidence/rc/novel-verification.txt` and build/rcnovel retain the experiment.

## Confirmed defects and current repairs

A paused model was formerly stored as capped and restarted at epoch one after reload; D09 version 2 and build/guipause01 demonstrate resumed epoch two. Loading a v1 non-AND model formerly left the selector on AND; build/gateloadrepro and build/gateloadfix demonstrate the defect and scoped repair. New full regression is pending. Training points, learned parameters, matrix sample count and synthetic notice are now rendered and checked; visual evidence is in evidence/vizrepair02.

## Subsequent evidence

The v1 selector repair passed its repeatable targeted test and two full regressions in build/gateloadfinal01/02. The all-gates GUI run then revealed and repaired a guided-only progress screenshot filename collision; build/guigates02 contains 24 inspected states, including all five trained gates and XOR cap. Full regression and reproducibility must be rerun after this last source change. build/novelfinal01 matches the additional 50-pattern oracle on current ML code; the later change affects test capture only. A physical mouse result and full reference-quality visual treatment remain open.

## Latest build checkpoint

Two clean current-source builds review01/02 pass the full existing verifier and have identical SHA-256 6C5F21C15CC53B8E7BB7A4632BD82C1463FE47FB89ABF22F91F9E716A2FF0C90. Model Storage now shows actual model information and gate errors are shown from retained history. A physical-input result, visual component completion and final release gates remain open. The canonical distribution and ZIP have not been promoted. See docs/VISUAL_PROGRESS.md for the exact checkpoint.
