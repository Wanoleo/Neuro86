# Source-level security audit — 2026-12-08

Scope: the release source `modern/src` (assembled into NEURO86.EXE SHA-256 0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64), the package launcher `modern/RUN_NEURO86.bat` / `RUNAPP.BAT`, and the host test scripts. Requirements: docs/SECURITY.md and docs/THREAT_MODEL.md (T01–T08).

**What this is not.** The author of the test tooling carried out this audit. It is not the independent security review that A26 requires; that remains a human gate (see the "Independent reviewer" list at the end).

## Automated static checks (tests/securitycheck.py)

`tests/securitycheck.py` reuses the stack analyser's TASM parser (release configuration, no `/dSTACKPROBE`) and enforces the rules below on every instruction (9195 instructions, 153 INT sites). It runs in `tests/verifymodern.ps1` against the staged source of every regression. Output: evidence/final/securitycheck.txt.

| Rule | Property | Result |
|---|---|---|
| S1 | `.8086`; no 186+/386 mnemonics, 32-bit registers, FS/GS, immediate shift counts, PUSH immediate, multi-operand IMUL | PASS |
| S2 | INT 10h/16h/21h/33h only. Every INT 21h function resolves to an allowed service: 02h/08h/09h console, 3D00h open **read-only**, 3Fh read, 40h write, 3Eh close, 41h delete, 56h rename, 5Bh **create-new** (fails if the file exists), 4Ch exit, 3533h get the INT 33h vector, 4400h IOCTL get device info. No 3Ch create/truncate, EXEC, TSR, set-vector, directory, drive or attribute services | PASS |
| S3 | CF checked after every DOS file operation: directly, via PUSHF/POPF, or returned to callers that all check it | PASS. Two reviewed exceptions, enforced by position: the result of deleting MODEL.TMP immediately before `save_bad` (modelio.inc:259), and of closing the handle on a failed capture before `capture_bad` (vga.inc:97). Both are cleanup on paths that already report failure |
| S4 | Paths for open/delete/create/rename are only `datName`/`tmpName`/`bakName`; these contain MODEL.DAT/TMP/BAK and are never written. Diagnostic captures use only constant `NAME.RAW` files | PASS |
| S5 | Reads never exceed the destination: 23 bytes into `filebuf` (23 declared; v1 = 20 bytes, v2 = 22, so 23 detects an oversized file); 1 byte into `keybyte`. Writes are `fileLength` (20 or 22) bytes from `filebuf`, and 64000 bytes from A000h:0000 (Mode 13h capture) | PASS |
| S6 | DS/ES loaded only from `@data`, A000h or the BIOS font pointer (INT 10h/1130h) | PASS |
| S7 | ES: writes and string stores only in procedures that set ES=A000h; no CS:/SS: writes | PASS |
| S8 | OUT only to VGA ports 3C0h/3C4h/3C5h/3C7h–3C9h/3CEh/3CFh | PASS |
| S9 | No writes to labels in the code segment (no self-modifying code) | PASS |

Soundness evidence:
* Synthetic self-test: 12/12 (clean program accepted; create-truncate, open read/write, user-supplied path, unchecked CF, read overflow, EXEC, PUSHA, filename write, keyboard-controller port, unchecked ES write, INT 13h all rejected).
* Mutations of copies of the real release source, each detected by the intended rule: open 3D02h (S2), create 3Ch (S2), load path from `filebuf` (S4), 24-byte read (S5), removed CF check after open (S3), datName changed to C:\AUTOEXEC.BAT (S4), pixel ES=B800h (S6), CRTC port 3D4h (S8), INT 13h (S2).
* Limits: register values are resolved by a bounded backward scan within one procedure. Unresolvable cases are reported as findings, never accepted. The checker trusts the TASM parser model shared with tests/stackcheck.py.

## Related automated evidence (unchanged, re-run in releasecheck06/07)

| Requirement | Evidence |
|---|---|
| Stack balance and bound (SECURITY: "Validate stack balance") | tests/stackcheck.py proof, 96 B app maximum (102 B at INT) of 1024 B; watermarks 102–106 B |
| T01 malformed input; bounded input buffer, overlong lines drained | tests/checkuilog.py (invalid menu, gate, cap 101, 6-digit overlong line, non-binary bit, Esc); EDIT12 signed editor |
| T02 truncated/corrupt model; staged load; active model kept | tests/checkiocases.py (11 rejected loads incl. short/long/magic/version/kind/gate/status/shape/epoch/checksum/missing), STORE12 malformed GUI load |
| T05 no overwrite of unrelated files; exclusive temp; recoverable backup | checkiocases.py: unrelated MODEL.TMP/BAK/DAT keep exact bytes after the 3 failed saves; round trip keeps the previous model in MODEL.BAK |
| T03 arithmetic overflow | math/bounds self-tests (`NEURO86 T`); GFXB12 extreme checksum-valid models, 32-bit scores |
| T04 runaway training | epoch cap 1–100 validated on input and in files (D08/D09); XOR cap regression |
| T08 video memory overwrite | primitive bounds (r12fuzz01), GRAPHICS_CALLER_AUDIT.md, S6/S7 above |
| Restore entry video mode | M12/D12/default-launch diagnostics |

## Desk review (author, with line references)

* Handles are closed on every opened path. `read_model` (modelio.inc:22–36) closes unconditionally after the read and treats a failed close as an invalid file. `save_model` closes after the write before checking its result (modelio.inc:215–230). `capture` closes on both its success and failure paths (vga.inc:90 and 96).
* Loading is staged: parameters are published from `filebuf` only after the length, header, shape, epoch and checksum checks pass (`load_model` runs only on CF=0).
* Launcher (modern/RUN_NEURO86.bat) has DisableDelayedExpansion, quotes every path, deletes only `dist\EXIT.OK`/`EXIT.ERR`, and fails closed on a missing dist, a missing tool, a non-zero emulator exit or a missing EXIT.OK. It runs `dosbox.exe` from `DOSBOX_EXE`, the default install location or PATH, so whoever controls those controls which program runs. That is the user's own environment, not an application boundary.
* Host scripts (tests/*.ps1, *.py) only read the repository, write under `build/` and evidence, and refuse to reuse non-empty stage, candidate or QA folders. The package QA proxy (tests/qaproxy.cs) is test-only and never packaged.

## Residual risks and observations

1. **Diagnostic entry points ship in the release executable.** Command-line letters T, V, G, S, Q, Z, X select self-tests and scripted journeys (D is the terminal interface, Y the official Mode 12h interface; matching is case-sensitive) (main.asm:75–135). In the scripted G and Q entries and the V self-test the program writes constant-name framebuffer captures (`UI00.RAW`…, `PROGRESS.RAW`, `CHART.RAW`, `PLOT.RAW`, …) to the current directory. They are created with 5Bh, which fails if the file exists, so no existing file is ever overwritten. The worst case is new files of up to 64000 bytes in a writable folder. The official launcher uses Y only. Not changed, because changing it would alter the verified executable without a defect.
2. The 16-bit additive checksum detects accidental corruption only. It does not authenticate models (docs/SECURITY.md). A crafted checksum-valid file can set any 16-bit parameters, and GFXB12 shows that such files are handled safely.
3. DOS has no process isolation. The mounted folder is the trust boundary. The launcher mounts only `dist` (writable, because models are saved there).
4. Stack use by BIOS/DOS/driver interrupt handlers on real hardware is not bounded (evidence/stack/STACK_ANALYSIS.md). The margin at the proven worst point is 922 bytes.

No defect requiring a change to the application was found. The executable is unchanged.

## Independent reviewer (A26, human)

* Confirm the rules and exceptions above against the source, especially S3's two reviewed exceptions and residual risk 1.
* Review modelio.inc end to end, including power-loss behaviour between the renames (MODEL.DAT -> MODEL.BAK, MODEL.TMP -> MODEL.DAT). This is not simulated by the tests.
* Review the launcher on the target Windows configuration (DOSBOX_EXE and PATH resolution).
