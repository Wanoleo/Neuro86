Root FAIL.TAG investigation — 2026-12-08

Removed file: FAIL.TAG (repository root), 5 bytes, SHA-256 4f8e9e45f8a9e1843b81eaf3bdf52a6b778d415d23bf985774a9d34a43f69bd5, content 'FAIL' + LF, mtime 2026-12-07 21:46:59 (extraction time of this checkout).

Reproduction: build.bat alone in an otherwise source-free folder mounted as C: under DOSBox Staging with C:\TASM\BIN as T:, 'call build.bat'. Result: FAIL.TAG = 'FAIL'+CRLF (6 bytes; the checked-in copy is LF-normalised), ASM.LOG:
    Turbo Assembler  Version 4.1  Copyright (c) 1988, 1996 Borland International
    
    Assembling file:   MAIN.ASM
    **Fatal** Command line: Can't locate file: MAIN.ASM
    Error messages:    1
    Warning messages:  None
    Passes:            1
    Remaining memory:  463k
    

Conclusion: the root build.bat is a stage template (tests/stage.ps1 copies it next to src/main.asm). Run in the repository root, where MAIN.ASM does not exist, it fails and writes FAIL.TAG; its ASM.LOG was dropped by .gitignore (*.log). No script, launcher or verifier reads a root FAIL.TAG: run.ps1/runmodern.ps1/verify.ps1/gateload.ps1 test FAIL.TAG inside the stage directory only, RUN_NEURO86.bat uses dist\EXIT.OK/EXIT.ERR, makepackage.ps1 does not package root files. No document refers to it (unlike prototype/mode12/FAIL.TAG, which docs/GRAPHICS_PROGRESS.md retains deliberately and is kept). It is a stale artifact and was removed; /FAIL.TAG, /PASS.TAG and root build logs are now ignored.
