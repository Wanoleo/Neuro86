# Security review of the 2026-12-07 change set (author desk review, not independent)

Scope: every source line changed or added in this session. Reviewer: the implementing agent; an independent review remains a human gate (A26).

| Change | Memory / arithmetic safety | Behavioural risk |
|---|---|---|
| `.stack 400h` (main.asm and harnesses) | DGROUP = _DATA 534Eh + STACK 400h = 574Eh bytes < 64 KiB (build/regress02/MAIN.MAP). No code depends on the stack size; SP is never written. | none observed; full regression passed |
| `c12_wide` (C12NUM.INC) | Output ≤ 11 characters + NUL in the 12-byte `c12WideBuf`. First DIV divides the high word with DX=0 (quotient ≤ 6553); second DIV has remainder < 10 in DX, so the quotient fits 16 bits: no divide overflow for any input including 80000000h. Preserves all registers, DS, ES, flags; rendering delegated to the bounds-checked `c12_text`. | Values ≥ 7 characters can overrun a panel border; clipped at x=640 |
| `vwide` (vpages.inc) | Same arithmetic; writes `numBuf[0..11]` (12 bytes declared). Preserves all general registers; balanced (static analyser). | none |
| `g12ScoreHi`, `dg12ScoreHi` and callers | Word variables in DGROUP; only read for display. | none |
| Digit bar clamp (DG12DRAW.INC) | Width ≤ 72, x ≥ 428; identical pixels for previously valid values; INT32_MIN handled by 32-bit negate (magnitude has DX≠0 → clamp). | none |
| I12 Sum (I12CODE.INC) | DI set to the update score high word before either renderer; both preserve DI. | none |
| tests/STKPROBE.INC | Assembled only with `/dSTACKPROBE`; writes only below the current SP inside the stack segment and appends to `\STACK.HW`. Not in release builds (`ifdef`). | test-only |
| tests/MOUSE12.ASM INT 33h hook | Test-only; restores the original vector before checking results. | test-only |
| tests/makepackage.ps1, packageqa.ps1 | Refuse to overwrite existing candidates/QA folders; guest-failure and missing-dist cases operate on labelled copies inside the QA folder. | host only |

Unchanged and re-tested by the integrated regression: model file validation (exact v1/v2 lengths, metadata, checksum; staged load), fixed filenames, exclusive temporary creation, backup/rename recovery, input validation. The additive checksum is still not authentication: a crafted checksum-valid model can carry any signed 16-bit parameters — GFXB12 now exercises exactly such files through the GUI and proves they render correctly.
