> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Final test report

**Result:** The repaired candidate passed the full regression in two independently staged directories. The executable SHA-256 is F8CB54942BF29519C6BD67C96C6587E6D56C8A199D89D30626B35F8260B182EB. The baseline rebuild matched the preserved release hash DEDB7A28F4510F38622BC8CF134B50E21BA9C90F95534C5A748EEB1B947E701E.

## Execution

From the project root, the audit ran the following sequence with build/audit for the baseline and build/auditcandidate and build/auditfinal for the repaired source. Repeat with a fresh empty directory.

```powershell
.\tests\stage.ps1 build\auditfinal
.\tests\run.ps1 build\auditfinal
.\tests\verify.ps1 build\auditfinal
```

TASM 4.1 emitted zero errors and warnings; TLINK 7.1.30.1 produced the executable. DOSBox exited zero on successful runs. ASM.LOG, LINK.LOG, MAIN.LST and MAIN.MAP in each stage are guest artifacts. Verification output is in evidence/audit/final.txt.

| Independent check | Observed result |
|---|---|
| Fresh baseline versus preserved binary | Identical SHA-256 |
| Two clean candidate builds | Identical SHA-256 |
| Gate epoch trace | 120 matches, including all 100 XOR epochs |
| 2D signed scores | All six matched a fresh points.ps1 reference |
| Original digit split | 250 distinct records; assembly matches the manifest in order. Per label 20 training and 5 held out. Epoch 4 converged, 50/50 correct, diagonal matrix of five per class |
| Alternate digit split | 50 novel triple-flip cases, seed 1979, five per class. All 500 scores, 50 tie flags and 50 predictions matched the separate sparse oracle; 50/50 correct |
| Malformed training data | An invalid label in a separately assembled fixture caused training rejection and no valid model; runner raised guest failure despite emulator exit 0 |
| Rendering | Seven fresh framebuffer captures matched release frames; actual inspector, chart, plot, home, cleared/blank grid and predicted grid visually reviewed |

For the alternate fixture the audit staged build/auditnovel, ran python tests/audit_novel.py, then tests/run.ps1 build/auditnovel. The script trains each binary classifier separately with bias as an always-active feature. This is equivalent to interleaving independent neurons; after reaching zero mistakes further passes cannot change that neuron. For each active coordinate it adds +1 for a false negative and -1 for a false positive. The DOS evaluation rows were compared in order with evidence/audit/novel-expected.txt. Only the staged digit include changed. The negative control changed the first gate label from 0 to 2 only in its stage. Both controls retain their source, guest logs and binaries.

The model-file regression uses separate directories for each case. Its round-trip and malformed-input coverage and the remaining fault-injection limits are detailed in SECURITY_AUDIT.md. No test expectations were relaxed.
