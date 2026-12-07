# Graphics caller audit — 2026-12-07

Scope: every procedure in `modern/src` that computes coordinates, sizes, colours or text for a framebuffer write, in both the Mode 12h (640×480 planar) interface and the legacy Mode 13h (320×200) interface. This complements the primitive-level evidence already recorded in docs/GRAPHICS_PROGRESS.md (rectangle fuzz r12fuzz01, text t12test01/t12state02–04, signed numbers n12test01).

## Primitive contracts (unchanged code, previously tested)

`C12CODE.INC`, `C12RECT.INC`, `C12TEXT.INC` and `C12FONT.INC` are byte-identical to the versions exercised by r12fuzz01 (160 seeded rectangles including 65535-sized, edge, unaligned, empty and invalid-colour cases, all 307,200 pixels checked) and the t12 tests. `c12_number` is byte-identical to the n12test01 version (checked with `diff` against modern/graphics12 and the pre-session copy in evidence/gfx/source-before).

| Primitive | Bounds and state handling (code + prior test evidence) |
|---|---|
| c12_fill | Rejects colour >15, zero size, origin outside 640×480, unaligned x/width, and x+w / y+h carry or overflow before computing y*80+x/8 (maximum offset 38399). Saves/restores sequencer index and map mask. |
| c12_rect | Rejects off-screen origin, zero size, colour >15; clips right/bottom with carry detection; byte-aligned interior via c12_fill, edges via BIOS pixel with saved GC/sequencer state. |
| c12_text | Rejects colour/style/origin; string ≤127 printable bytes without segment wrap; per-pixel clip at 640/480; stops at the first character starting at x≥640. Glyph x ≤ 639+15, y ≤ 479+15 cannot overflow 16 bits. |
| c12_line | Colour check; per-pixel clip using unsigned compares (negative coordinates are rejected as large). Termination requires reaching (X1,Y1); every caller passes on-screen endpoints (below). |
| c12_panel / c12_button | Delegate to c12_rect / c12_text; button label/badge arithmetic that wraps is rejected by c12_text, not written. |
| c12_wide (new) | As c12_number for a signed 32-bit value (DI:AX), up to 11 characters in a 12-byte buffer. |
| pixel / fill_rect / transparent_text (Mode 13h) | `pixel` clips with unsigned compares; `transparent_text` rejects row>24 or col>39 and stops at column 40 (maximum offset 63999); `themed_clear` writes exactly 64000 bytes. |

## Caller audit

Method: (1) a script enumerated all 289 Mode 12h primitive call sites; 281 are followed by `jc` to the screen's failure path and the remaining 8 either return CF to their caller or are diagnostic negative tests, so any rejected primitive call fails the whole screen and therefore the regression; (2) every `mul/div/imul/idiv/shl/shr/neg/cbw/cwd` in the screen files was reviewed for the range of its operands; (3) for each data-driven value the reachable range was traced to its writer.

| Screen / caller | Data-driven geometry or text | Reachable range and result |
|---|---|---|
| d12 dashboard, shell, icons, cards, exit dialog | constants and card index 0..5 | static; exercised by NAV12/J12/MOUSE12 |
| g12 gate lab, truth table | tab index 0..4, button 0..3, row 0..3 (×32+160); weights, bias, epoch, limit, score as text | **Defect D1 (fixed):** score is 32-bit (bias+w1+w2 up to ±98304 for a checksum-valid MODEL.DAT) but only the low word was rendered |
| p12 2D plot | fixture points −8..8 (×12), user point validated −8..8, boundary from pointW | pointW is written only by deterministic training (points.inc:44–78), which yields (8,4,−1) — independently checked by the verifier. 16-bit products and IDIV are safe for that model; see limitation L1 |
| dg12 digit studio | cell index 0..34, button 0..3, row 0..9; bar width from 32-bit score; score text | **Defect D2 (fixed):** bar width used the low word only; low word 8000h produced width 0 and a rejected c12_rect, failing the whole screen. Score text truncated to 16 bits. Reachable scores for the only trainable model are −59..28 (tests/digitref.py model, epoch 4), so D2 was latent |
| a12 analytics | x = 196 + i·384/(histCount−1), i ≤ 99; y = 336 − 50·miss (miss ≤ 4) or 336 − 2·acc (acc ≤ 100) | x ≤ 580, y ≥ 136; histCount 1 avoids division; empty state handled |
| h12 heatmap | cell 208+24c, 140+22r; counts ≤ 50; rate = correct·100/total with zero guard | static geometry; colour index clamped at 5 |
| i12 inspector | five inputs, four parts, three before/after parameters | **Defect D1b (fixed):** Sum rendered only the low word of the 32-bit update score. Bias, W1·X1, W2·X2 are each 16-bit exact (wrap-around subtraction of low words is exact) |
| f12 model manager, q12 help | constants and dialog state | static; STORE12/F12TEST/Q12TEST |
| Mode 13h inspect_page | update score and Sum | **Defect D1c (fixed):** both rendered with 16-bit `vnum`; now `vwide` |
| Mode 13h digit page | ten 32-bit scores | 16-bit `vnum`; now `vwide` (same latent class as D2) |
| Mode 13h boundary plot | 16-bit products documented in source for converged fixture weights | same invariant as L1 |

Register preservation: all C12 primitives save/restore every general register, DS, ES and flags (pushf/popf, CF set after restore); c12_text_save_vga/restore_vga intentionally clobber AX/DX and are only called internally after the caller's registers are saved. The static stack analyser (tests/stackcheck.py) independently proves every procedure is push/pop balanced on every path.

Segment access: Mode 12h writes use ES=A000h set inside c12_fill or BIOS INT 10h/0Ch; Mode 13h writes use ES=A000h inside pixel/transparent_text/themed_clear; all routines restore ES. No caller writes video memory directly.

## Repairs

| Id | Files | Change |
|---|---|---|
| D1 | G12DATA.INC, G12DRAW.INC, C12NUM.INC, C12NDAT.INC | keep score high word (`g12ScoreHi`); render with new `c12_wide` |
| D1b | I12CODE.INC | Sum (part 4) rendered with `c12_wide` from the stored 32-bit `updateScore` |
| D1c | vpages.inc | new `vwide`; inspector score and Sum, digit page scores |
| D2 | DG12DATA.INC, DG12DRAW.INC | bar width min(|32-bit score|,36)·2 computed with 32-bit negate and clamp (identical pixels for every |score| ≤ 36 or > 36 that previously rendered); value rendered with `c12_wide` |

Learner arithmetic, file format, training rules and all reachable renderings for the shipped fixtures are unchanged; existing exact-frame verifiers re-run in the integrated regression.

## Regression tests added

* tests/GFXB12.ASM + tests/gfxbcases.py + tests/checkgfxb12.py: loads checksum-valid v1 (+32767 ×3) and v2 paused (−32768 ×3) gate models through the real `load_model`, performs one real step update (score −98304), renders gate panel, inspector, digit chart (INT32_MIN, INT32_MAX, ±32768 low-word cases, 0, ±1, ±98301/−98304, −59) and the legacy Mode 13h inspector. The host decodes every digit pixel against independently computed strings (C12 fonts; guest BIOS 8×8 font for Mode 13h) and every bar width.
  * Before repair (build/gfxb01): the guest failed at the digit chart (rejected bar) and the host decoded "32765", "−32765" and "−32768" where 98301, −98301 and −98304 were required.
  * After repair (build/gfxb02 and the integrated runs): all 30 checks pass.
* tests/MOUSE12.ASM: scripted INT 33h journey (below) exercising hit-test boundaries; a one-pixel mutation (x=208 on the half-open [160,208) X1 node) fails as required (build/mousemut01).

## Limitations

* L1: 2D boundary and Mode 13h boundary use 16-bit products and IDIV that are safe only for the deterministic 2D model; an arbitrary pointW (not reachable: no 2D load path exists) could overflow or raise a divide error. Not changed, to avoid altering verified boundary pixels without a reachable defect.
* Digit scores with 7 or more characters (|score| ≥ 1,000,000, unreachable) overrun the score panel's right border and are clipped at x=640; no memory is written outside video memory.
* Automated frame checks do not establish physical display readability.
