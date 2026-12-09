# Candidate 05 security addendum

This extends evidence/final/SOURCE_SECURITY_AUDIT.md and the candidate 04 addendum.

**Static check.** `tests/securitycheck.py` passes its self-test and S1–S9 on the candidate 05 source (securitycheck.txt). verifymodern also runs it in every regression.

## Changes relevant to the threat model

| Change | Assessment |
|---|---|
| `c12_font_load` (C12TEXT.INC): two INT 10h AX=1130h calls (BH=2 for 8x14, BH=6 for 8x16) | **Service:** a standard video BIOS query. INT 10h was already on the allowlist; no new vector.<br>**Reads:** ES:BP, the ROM font pointer the BIOS returns, through `es:[bp]`. ES is never written through.<br>**Writes:** go only to two fixed DGROUP buffers, `c12Vga14` (95×14) and `c12Vga16` (95×16). The loops copy exactly 95 glyphs starting at character 32 and cannot exceed either buffer.<br>**Registers:** all registers and ES are restored. It runs once (`c12FontLoaded`) |
| Text renderer | Glyph rows are now read from those buffers. Row writes still go through `c12_text_span`, with the same clipping (rows ≥480 and bytes ≥80 skipped) and the same VGA register save and restore. Bold and doubled rows are bounded 16-bit patterns, at most 3 bytes per span, as before |
| Layout changes, new labels and the editor field table | Constant coordinates and NUL-terminated constant strings, no longer than the 127-character renderer limit. The numeric editor buffer, parser and ranges are unchanged |
| DOSBox configuration | Emulator display settings only (`output`, `shader`, `integer_scaling`, `image_adjustments`, `crt_color_profile`, `color_temperature`). No change to mounts, permissions, networking or the launcher |
| Font licensing | No font is stored or redistributed; glyphs come from the running machine's VGA BIOS |

## Stack

| Measure | Candidate 04 | Candidate 05 |
|---|---|---|
| Static proof, release (stack-static-main.txt) | 90 B | 94 B. Worst chain ends in `c12_font_load`, reached through the digit training progress overlay. No unbalanced paths |
| Runtime watermark (stackprobe10-watermarks.txt) | max 110 of 1024 B | 48 processes, max 110 of 1024 B, each within its static bound + 64 |

During development the static checker found two unbalanced error paths in new code. In `a12_draw`, an error branch ran while two words were pushed. In `g12_param_fields`, a label error jumped to another procedure's exit. Both were fixed before the release builds.

**Still open.** The independent human review (A26). For candidate 05 the reviewer should add the INT 10h AX=1130h font copy.
