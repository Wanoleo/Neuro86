> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Independent release audit

**Decision: the audited candidate passes A01–A14 on the specified DOSBox target.** The previously shipped binary remains in build/release. That binary was reproducible, but its passing regression concealed source-level compliance defects.

| Finding | Baseline evidence | Repair and verification |
|---|---|---|
| Stale or failed guest runs could appear successful to the launcher | Original tests/run.ps1 looked for /ASM.LOG at the drive root and printed the emulator status regardless of the guest result. The malformed fixture produced FAIL.TAG even though DOSBox exited zero. | Check the selected directory, emulator exit and guest markers. See evidence/audit/stale.txt, negative.txt and build/auditnegative/FAIL.TAG. The separate full verifier still checks individual features. |
| Gate fixture layout differed from DATASET_SPEC; no pretraining gate-record validation | build/audit/gatedata.inc held twenty labels only; build/audit/gates.inc derived features from the row number. | Store and validate twenty three-byte records, including canonical feature order, before training. Computing features from the validated row remains equivalent. build/auditnegative/INVALID.LOG records rejection and an invalid model. |
| Overflow could store a wrapped parameter before reporting failure | build/audit/digits.inc and points.inc used memory-destination ADD followed by JO. Ordinary data never exercised that path. | Candidate routines compute in a register, check OF, then store. Compare the two stages' assembly listings. Shared signed arithmetic boundary tests and all model traces passed. |

Independent checks combined a byte-identical baseline rebuild, fresh candidate runs, inspection of the generated listing, a new sparse-feature oracle, alternate fixtures, guest keyboard input and review of captured video memory. The novel build changed held-out data only. The scoring loop reads actual weights and input pixels; the 500 alternate scores match the new oracle. The test entry points do contain expected messages and injected keystrokes; their messages alone are insufficient evidence. The fresh frames, model files, score comparisons and negative controls corroborate them.

The baseline and new runs support the recorded behavior. Repository history is unavailable, so no attribution or historical chain-of-custody finding is possible. See REQUIREMENTS_TRACEABILITY.md for gate evidence, FINAL_TEST_REPORT.md for commands and KNOWN_LIMITATIONS.md for the scope of assurance.
