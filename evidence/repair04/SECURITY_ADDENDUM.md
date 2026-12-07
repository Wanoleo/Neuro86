# Candidate 04 security addendum (to evidence/final/SOURCE_SECURITY_AUDIT.md)

**Static check.** `tests/securitycheck.py` was run on the candidate 04 release source.
* Self-test 12/12.
* S1–S9 PASS (securitycheck.txt here; also run by verifymodern in every regression).
* The INT site count fell from 153 to 75. Modules that each called INT 16h and INT 33h directly now share one input loop (`ui_wait`). No interrupt or DOS service was added.

## Changes relevant to the threat model

| Change | Assessment |
|---|---|
| `IN AL,60h` (D12INPUT.INC:459 `ui_hold_poll`, :519 `ui_wait`) | A read of the keyboard controller data port, used to see whether a held key has been released, so that BIOS auto-repeat can be discarded. Read-only: there is no OUT to 60h/64h (S8 still allows OUT only to VGA ports). Reading 60h consumes nothing; the BIOS handler has already read the scan code. The worst effect of an unexpected value is one ignored or one accepted repeated key |
| Direct VGA writes in `c12_text_pixel`, `c12_text_span` and rectangle spans | They replace INT 10h pixel writes. ES is set to A000h inside each procedure (S6/S7 PASS). Rows ≥480 and bytes ≥80 are skipped before the address is formed. VGA registers are saved and restored by the callers (`c12_text_save_vga`/`restore_vga`), and the planar setup writes only SEQ2 and GC0/1/3/5/8 |
| Numeric editors | Typed input is at most 3 digits plus a sign. A current value loaded for display is at most 6 characters (−32768). Both fit, with the terminator, in the 8-byte `edBuf`. The first typed key or '-' clears a loaded value. `ed_parse` range-checks before any value reaches the model (W/Bias −999..999, cap 1..100, X/Y −8..8). Out-of-range or empty input is refused and the model is unchanged |
| Typed gate model (epoch 0) | Cannot be saved: `save_model` is not called; the manager shows a message. The file format and load validation are unchanged |
| Training cancel | Esc only ends the epoch loop early. Each model keeps the state of its completed epochs: valid, or no model (digit with 0 epochs). No partially updated parameter set is published |
| DOSBox configuration `mouse_capture = seamless` | An emulator usability setting; no change to the mounted folder or permissions |

## Stack

| Measure | Candidate 03 | Candidate 04 |
|---|---|---|
| Static proof, release (stack-static-main.txt) | 96 B | 90 B application maximum, 78 B at an INT |
| Runtime watermark (stackprobe07-watermarks.txt) | | 47 processes, maximum 110 of 1024 B, every process within its static bound + 64 |

* The first version of `ed_load` used a data-dependent push loop. It was balanced at runtime, but the proof rejected it, so it was rewritten with a fixed divisor table.
* The test INT 16h stand-in `kfhook` is included in the harness bounds.

**Still open.** The independent human review (A26) is unchanged. The reviewer should include the two items above that are new: the port 60h read and the direct VGA writes.
