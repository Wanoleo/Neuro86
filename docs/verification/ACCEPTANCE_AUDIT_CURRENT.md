# Current candidate acceptance audit — candidate 05 — 2026-12-10

Supersedes the candidate 04 audit, kept as ACCEPTANCE_AUDIT_CANDIDATE04_SNAPSHOT.md (candidate 03: ACCEPTANCE_AUDIT_CANDIDATE03_SNAPSHOT.md).

**Status: visual and physical acceptance pending. No release promoted. v1.0.0 must not be promoted until the user approves both visual quality and physical functionality.**

| Item | Value |
|---|---|
| Branch | `visual/candidate-05`, from `repair/candidate-04` 586a275 (formerly a6b5592) |
| Executable SHA-256 | 5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9, byte-identical from two fresh clean stages (build/stage05g, build/stage05h; TASM 4.1 `.8086`) |
| Package | build/academic-package-candidate-05.zip, SHA-256 5BAEDF71E019C3A7F9FBA77313D8DA72D1BB00C28F9744794200A37A23F3DBF6 |
| Preserved | candidate 04 (EXE 9A11D718…2FEE8, ZIP 1C6AD87F…E3420) and candidate 03 (EXE 0796EB3E…ADF64, ZIP 198CA0A2…7ED67), unchanged |

## What candidate 05 changes

Typography, layout, palette and DOSBox display settings only; learning algorithms, model file format and input handling are unchanged. Details and causes: evidence/visual05/VISUAL_REVIEW.md. Security: evidence/visual05/SECURITY_ADDENDUM_05.md.

## Automated evidence (all PASS)

| Gate | Evidence |
|---|---|
| Full guest regression + host verification, two clean builds | evidence/visual05/regression-stage05g.txt, regression-stage05h.txt |
| Font specimen and glyph legibility (checkfont12) | evidence/visual05/font_specimen.png, inside the regression |
| Static stack proof (94 B worst case) | evidence/visual05/stack-static-main.txt |
| Runtime stack watermark (48 processes, max 110 of 1024 B) | evidence/visual05/stackprobe10-watermarks.txt |
| Security S1–S9 | evidence/visual05/securitycheck.txt |
| Performance vs candidate 04 | evidence/visual05/PERF12.txt |
| Package QA after extraction (path with spaces) | evidence/visual05/PACKAGE_QA_05.txt |
| Screenshots: 79 native frames, 24 before/after pairs | evidence/visual05/native, before_after |

## Human acceptance

Not performed. MANUAL_ACCEPTANCE_CHECKLIST.md (candidate 05) sections 1–3 (physical functionality, including every candidate 04 repair, which was never physically tested) and section 4 (visual quality) must be completed by the user. The independent security review (A26) remains open.
