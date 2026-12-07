> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Known limitations

- The published held-out set reuses the same ten base glyphs as training. Each non-base sample differs by a single bit. Exact deduplication prevents identical patterns crossing splits, but shared templates make the task easier. The additional 50 triple-flip cases also share those templates. Neither score estimates handwriting accuracy.
- The independent mathematical oracles and runtime share the intended specifications and input records. Frozen menu transcripts and pixel comparisons test regressions; they cannot independently establish all UI behavior.
- Device-level power loss, disk-full writes, DOS close failures, and every possible backup rollback failure were not injected. The backup comparison establishes preservation on the tested save path, not crash consistency under all conditions.
- Execution and visual review used DOSBox, BIOS-injected keystrokes and actual VRAM captures. Physical 8086 execution, physical keyboard behavior, exhaustive key sequences and worst-case interrupt stack consumption were not measured.
- Historical authorship and authenticity of each old artifact are unverified. The workspace has no .git directory. Fresh reproducibility establishes current behavior.
