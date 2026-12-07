> **Status (2026-12-08):** The official entry point is the packaged launcher (`RUN_NEURO86.bat`, which runs `NEURO86 Y`, the Mode 12h interface). Current acceptance status: [evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md](evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md). No release has been promoted.

# Known limitations

- The published held-out set reuses the same ten base glyphs as training. Each non-base sample differs by a single bit. Exact deduplication prevents identical patterns crossing splits, but shared templates make the task easier. The additional 50 triple-flip cases also share those templates. Neither score estimates handwriting accuracy.
- The independent mathematical oracles and runtime share the intended specifications and input records. Frozen menu transcripts and pixel comparisons test regressions; they cannot independently establish all UI behavior.
- Device-level power loss, disk-full writes, DOS close failures, and every possible backup rollback failure were not injected. The backup comparison establishes preservation on the tested save path, not crash consistency under all conditions.
- Execution and visual review used DOSBox, BIOS-injected keystrokes and actual VRAM captures. Physical 8086 execution, physical keyboard behavior, exhaustive key sequences and worst-case interrupt stack consumption were not measured.
- Historical authorship and authenticity of each old artifact are unverified. The workspace has no .git directory. Fresh reproducibility establishes current behavior.

## Current candidate (2026-12-08)

- **Entry point.** Running NEURO86.EXE without an argument opens the legacy 320×200 Mode 13h dashboard, not the Mode 12h interface. Only the launcher (or `NEURO86 Y`, upper-case Y) opens Mode 12h. The behaviour was kept so that the verified executable did not change.
- **Diagnostic entries ship in the executable.** Arguments T, V, G, S, Q, Z and X run self-tests and scripted journeys. V, G and Q create `*.RAW` framebuffer captures in the current folder (create-new only). See evidence/final/SOURCE_SECURITY_AUDIT.md.
- **Visual deviations** (evidence/final/VISUAL_REVIEW.md): the bitmap font has no descenders (p looks like P, g like 9); confusion-matrix row labels sit about 6 px high; the "ESC Back"/"Esc Back" header hint is inconsistent; wrong truth-table predictions are not highlighted; the empty inspector leaves two panels blank; inspector parameter labels are inline. The design references are higher-resolution, proportional-font mock-ups and are not reproduced pixel for pixel.
- **Interrupt stack use** by BIOS/DOS/mouse-driver handlers on real hardware is not bounded. The application itself is proven to use at most 96 of 1024 stack bytes.
- **Physical acceptance** (keyboard, mouse, display, launcher on the target PC) has not been performed by automation.
