> **Status (2026-12-08):** The entry point is `NEURO86 Y` (the Mode 12h interface), built manually in DOSBox from `src/main.asm` (see README). Current acceptance status: [docs/verification/ACCEPTANCE_AUDIT_CURRENT.md](docs/verification/ACCEPTANCE_AUDIT_CURRENT.md). No release has been promoted.

# Known limitations

- The published held-out set reuses the same ten base glyphs as training. Each non-base sample differs by a single bit. Exact deduplication prevents identical patterns crossing splits, but shared templates make the task easier. The additional 50 triple-flip cases also share those templates. Neither score estimates handwriting accuracy.
- The independent mathematical oracles and runtime share the intended specifications and input records. Frozen menu transcripts and pixel comparisons test regressions; they cannot independently establish all UI behavior.
- Device-level power loss, disk-full writes, DOS close failures, and every possible backup rollback failure were not injected. The backup comparison establishes preservation on the tested save path, not crash consistency under all conditions.
- Execution and visual review used DOSBox, BIOS-injected keystrokes and actual VRAM captures. Physical 8086 execution, physical keyboard behavior, exhaustive key sequences and worst-case interrupt stack consumption were not measured.
- Historical authorship and authenticity of each old artifact are unverified. The workspace has no .git directory. Fresh reproducibility establishes current behavior.

## Candidate 05 (typography and graphics quality, 2026-12-10)

- **Fonts come from the VGA BIOS.** The renderer copies the 8x14 and 8x16 ROM fonts at start-up (INT 10h AX=1130h). Under DOSBox this is DOSBox's built-in font. On real VGA hardware the card's ROM font is used, and its glyph shapes may differ slightly. The 8x14 and 8x16 metrics are fixed, so layouts do not change.
- **Display configuration.** `output = opengl` with `shader = sharp` needs OpenGL 3.3, which the test PC provides. On a system without OpenGL, DOSBox Staging falls back to another output, and the image may be blurred again. `image_adjustments = off` removes DOSBox's CRT colour emulation, so colours match the palette targets on an sRGB display.
- **Visual quality is judged automatically only for geometry.** Frame checkers prove exact glyph placement, colours, alignment and absence of leftovers. Whether the result looks good is the user's decision. v1.0.0 is not promoted.
- **Benchmarks.** A full Gate Lab repaint is about 1 ms slower than candidate 04, and digit training about 7 % slower, because of the extra live values (docs/verification/PERF12.txt).

## Candidate 04 (repair of physical acceptance failure, 2026-12-08)

- **Physical acceptance is still open.** Candidate 03 failed it (screen glitch on input, apparent training block, values could not be entered). Candidate 04 repairs the causes found (DEFECT_ANALYSIS.md of candidate 04, in the Git history). Every check of the repair is automated or used synthetic input, so the physical result is still required. v1.0.0 is not promoted.
- **Held keys.** A held key acts once. Auto-repeat is discarded while the keyboard port (60h, read-only) still reports the key down. Exceptions are arrows, Backspace and +/-, which repeat on purpose. Pressing the same key twice very quickly, before its release reaches port 60h, may count once. Automated harnesses cannot hold a physical key, so this was checked only with synthetic host input (desktop automation into DOSBox).
- **Synthetic mouse clicks.** Clicks injected into the DOSBox window with 0 ms between press and release are dropped by DOSBox/SDL before the program sees them; 40 ms clicks register. This affects automation only, not physical clicks.
- **Mouse capture.** The release configuration now uses `mouse_capture = seamless`: the Windows pointer moves the DOS pointer directly, with no capture click. With DOSBox's default `onclick`, the first click only captures the mouse.
- **Training cancel.** Esc is checked after each epoch, so a stop takes effect at the end of the current epoch. Gate and 2D keep the completed epochs as a paused model. Digit Studio keeps the model of the completed epochs, or reports no model if none completed.
- **Typed gate parameters** (−999..999) start a model at epoch 0. It must be stepped or trained at least one epoch before it can be saved, because the file format requires epoch 1..100.

## Candidate 03 (2026-12-08)

- **Entry point.** Running NEURO86.EXE without an argument opens the legacy 320×200 Mode 13h dashboard, not the Mode 12h interface. Only `NEURO86 Y` (upper-case Y) opens Mode 12h. The behaviour was kept so that the verified executable did not change.
- **Diagnostic entries ship in the executable.** Arguments T, V, G, S, Q, Z and X run self-tests and scripted journeys. V, G and Q create `*.RAW` framebuffer captures in the current folder (create-new only). See docs/SECURITY_AUDIT.md.
- **Visual deviations** (candidate 03 visual review, in the Git history): the bitmap font has no descenders (p looks like P, g like 9); confusion-matrix row labels sit about 6 px high; the "ESC Back"/"Esc Back" header hint is inconsistent; wrong truth-table predictions are not highlighted; the empty inspector leaves two panels blank; inspector parameter labels are inline. The design references are higher-resolution, proportional-font mock-ups and are not reproduced pixel for pixel.
- **Interrupt stack use** by BIOS/DOS/mouse-driver handlers on real hardware is not bounded. The application itself is proven to use at most 96 of 1024 stack bytes (candidate 03; candidate 05: at most 94 bytes statically, 110 bytes observed, docs/verification/).
- **Physical acceptance** (keyboard, mouse, display and the manual DOSBox build on the target PC) has not been performed by automation. Candidate 03 failed it on the physical PC.
