# Stack safety analysis — 2026-12-07

## Result

| Quantity | Value | Kind |
|---|---|---|
| Previous stack allocation | 256 bytes (.stack 100h) | source |
| New stack allocation | 1024 bytes (.stack 400h) in main.asm and every Mode 12 test harness | source |
| Application-controlled worst case below the loader's initial SP | **96 bytes** | proven (static, all paths) |
| Deepest application SP at an INT instruction, plus the 6-byte FLAGS/CS/IP frame the CPU pushes | **102 bytes** | proven (static) |
| Largest observed high-water across the full DOSBox regression (46 processes, build/stackprobe05) | 106 bytes (application executable alone: 88) | measured |
| Remaining for BIOS/DOS/driver handler internals and nested hardware interrupts | 1024 − 102 = **922 bytes** (was 256 − 102 = 154) | proven margin; consumer not bounded |

The proven figure covers only code in this repository. What INT 10h/16h/21h/33h handlers, TSRs and nested IRQ handlers place on the application stack is outside the application's control and is not bounded by this analysis (see Limitations).

## Method (tests/stackcheck.py)

1. Parse `main.asm` and its includes (honouring `ifdef`), keep the code segment and build an instruction-level control-flow graph. Labels are global; `proc` names are entry labels.
2. For every CALL target, explore every path with an exact byte offset from the procedure entry: PUSH/PUSHF +2, POP/POPF −2, CALL adds 2 plus the callee's proven maximum, JMP continues at the target with the same offset (tail jumps across procedures are therefore part of the caller's frame), Jcc/LOOP/JCXZ follow both successors, RET must occur at offset 0, `MOV AX,4Cxxh`/`INT 21h` terminates.
3. The analysis fails (exit 1) on: indirect CALL/JMP, any write to SP, recursion, RET/IRET at a non-zero offset, an instruction reachable with two different offsets (which also rejects unbounded push loops), popping below a procedure's frame, execution reaching data, or an unknown target. `RET n`, RETF and IRET (except declared test ISRs) are rejected as unmodelled.
4. Two counted digit loops cannot be expressed as a fixed offset: `number` (signed 16-bit, at most 5 pushed digits) and `wide_num` (signed 32-bit, at most 10). Their summaries are accepted only while the procedure text matches a reviewed fingerprint; any edit fails the analysis.
5. tests/stackcheck_selftest.py checks the analyser on synthetic balanced, tail-jump, unbalanced, push-loop, recursion, indirect-call, SP-write and INT-frame programs (8/8 PASS).

Result for the application (evidence/stack/main-static.txt, main-static.json): 9195 instructions, 141 procedures, 138 reachable from `main` through CALL edges, no soundness errors. The other three (`transparent_text`, entered by a tail JMP from `vtext` and therefore analysed inside `vtext`'s frame; `c12_hit` and `p12_apply_edit`, not called through CALL from `main`) are still analysed individually. Worst chain:

`main(96) → d12_run(94) → dg12_run(92) → dg12_do_train(90) → digit_train(88) → progress_count(86) → dg12_progress(84) → c12_number(62) → c12_text(40) → c12_text_pixel(18)`

Selected procedure maxima (bytes below their own entry SP, excluding their return address): d12_run 94, desktop 90, menu 90, g12_draw 74, dg12_draw 74, c12_number/c12_wide 62, c12_text 40, c12_rect 40, c12_fill 18, load_model 6, save_model 6. INT sites: 10h ×25, 16h ×29, 21h ×23, 33h ×76. No interrupt vector is installed by the application; it never switches stacks.

## Runtime instrumentation (tests/STKPROBE.INC, tests/stagestack.ps1, tests/checkstack.py)

A test-only probe, assembled only with `/dSTACKPROBE`, is the first call of every program: it fills the unused stack with D1F5h. Before every exit it scans upward for the first overwritten word and appends `TAG USED SIZE` to `\STACK.HW`. `stagestack.ps1` stages the complete modern regression with every application and harness assembly switched to the probe build; `checkstack.py` requires a watermark from every expected DOS process and compares each with the static analysis of that exact program.

The release build is assembled without `/dSTACKPROBE`; the `ifdef` blocks produce no code in it.

## Observed

Intermediate run build/stackprobe02 (before the graphics repairs; 43 processes, full verifier PASS in evidence/stack/stackprobe02-verification.txt): maximum observed 102 of 1024 bytes (J12TEST, EDIT12, DRAW12), headroom 922 bytes; largest excess of an observation over the proven application depth of the same program 14 bytes (P12TEST), every observation within the static INT bound + 64-byte allowance.

The final run on the release source is recorded at the end of this file.

## Interpretation

* Observations exceed the proven application depth by 0–14 bytes in some programs. These bytes are the 6-byte INT frame plus emulator BIOS/DOS handler and timer/keyboard IRQ frames that happened to occur at the deepest point; they are interrupt use, not unmodelled application use. Observations below the proven bound simply mean the worst path (digit training progress inside the Mode 12 digit studio) was not running when the deepest application frame occurred in that program.
* The watermark is a lower bound on what happened in one run, under DOSBox Staging 0.83.0, whose BIOS/DOS services are host callbacks with small real-mode stubs. It is not evidence about other BIOSes.

## Limitations

* Interrupt uncertainty: on real hardware or other emulators, BIOS INT 10h pixel writes, INT 16h waits, INT 21h before DOS switches to its internal stack, a mouse driver's INT 33h, TSRs and nested hardware IRQs (DOS default STACKS on 8086-class systems lets IRQ handlers run on the interrupted program's stack) all consume application stack. Their use is unknown and unbounded by this analysis. The increase to 1 KiB leaves 922 bytes for them at the proven worst application point, six times the previous 154 bytes, at a cost of 768 bytes of DGROUP.
* The analysis trusts the TASM `jumps` expansion (no stack effect), the absence of self-modifying code and that data embedded in the code segment is never executed (enforced: reaching data fails the analysis).
* DOS process termination via INT 21h/4Ch is recognised only when AX/AH is loaded by the immediately preceding MOV; other INT 21h sites are treated as returning.

## Final run on the release source (build/stackprobe05, 2026-12-07)

Probe build of the exact release source (release executable SHA-256 0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64 from releasecheck04/05; the probe build differs only by the `/dSTACKPROBE` code). Full verifier PASS (evidence/stack/stackprobe05-verification.txt); watermarks evidence/stack/stackprobe05-watermarks.txt:

* 46 DOS processes (application in modes T, D ×20, V, G, default, S, Q, Z, X and all 17 Mode 12 harnesses including GFXB12, MOUSE12, DASH12) each reported a watermark.
* Maximum observed: **106 of 1024 bytes** (MOUSE12, whose static bound including its test INT 33h handler and the nested INT 16h is 110). Maximum in the application executable itself: 88 bytes (`NEURO86 X`). Observed headroom: 918 bytes.
* Largest excess of an observation over the proven application depth of the same program: 18 bytes (Q12TEST, attributed to interrupt frames during the help screen's keyboard wait). Every observation is within its static INT bound + 64-byte allowance.
* Proven (static) and observed figures are reported separately; the observation does not raise or replace the proof, and neither bounds third-party interrupt handlers.

## Repeat in a fresh checkout (build/stackprobe06, 2026-12-07)

`stackcheck.py` output is identical to main-static.txt (96 B; 102 B at INT; same worst chain) and the self-test passes 8/8. Probe run of the unchanged source: full verifier PASS, 46 processes, maximum observed **102 of 1024 bytes** (J12TEST, EDIT12, DRAW12, MOUSE12), largest excess over the proven application depth 18 bytes (Q12TEST), all within the static INT bound + 64 (evidence/resume07/stackprobe06-watermarks.txt). Identical binaries gave per-process watermarks differing from stackprobe05 by up to 12 bytes in either direction (e.g. NEURO86 X 88 -> 98, MOUSE12 106 -> 102). The variation is where asynchronous timer/keyboard interrupts happened to land, which is the interrupt uncertainty described above: across both runs the maximum is 106 bytes, and neither run bounds interrupt use on other systems.
