> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Release notes

The audited DOS executable is build/auditfinal/NEURO86.EXE. The original release remains available at build/release/NEURO86.EXE. Existing gate model files retain the D08 format.

Gate datasets now carry explicit features and labels and are validated before training. Digit and signed 2D parameter updates now check overflow before committing each value. The host launcher rejects reused build stages and propagates emulator and guest build failures.

The standard regression and a second synthetic holdout both passed. Controls and the demo remain as documented in README.md. For a fresh build, substitute a new empty directory for build/release in the three README commands. SHA-256 identities and test evidence are in evidence/audit and FINAL_TEST_REPORT.md.
