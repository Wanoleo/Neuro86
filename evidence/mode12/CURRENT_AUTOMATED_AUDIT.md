# Current candidate automated audit — 2026-12-06

Candidate executable SHA-256: 1920F841824F2464CBB2D2912E5DD7E560415EE6B202CF216C343107008F635B. Candidate ZIP SHA-256: 30379C0ECA047690F859700AC5FAEA68B4B078CBC3CBFC186CED365946073A74. This is an interim audit, not release acceptance.

Two clean stages releasecheck01/02 assembled and linked in DOSBox and passed the modern verifier; evidence/mode12/releasecheck01.txt, releasecheck02.txt and releasecheck-hashes.txt. The original A01–A14 regression, independent gate/point/digit references, malformed model checks, Mode 12 frame assertions and BIOS-injected journeys are included in those runs. This does not independently establish every original acceptance gate in the final package or physical interaction. Historical traceability/security documents concern earlier binaries and must not be treated as current release approval.

| Journey | Current automated evidence | Open |
|---|---|---|
| Startup | NAV12 and J12 guest journeys; extracted package test below | physical startup/display |
| Gates | G12RES and EDIT12 steps/reset, legacy all-gate reference | all gate controls in live Mode 12 |
| 2D | P12TEST, EDIT12, independent point scores | physical entry and mouse |
| Digits | DRAW12 and pre-clear capture drawcapture02; all features, model words, scores/tie independently matched | physical drawing |
| Analytics | A12TEST independent curve samples and frame | visual/manual acceptance |
| Persistence | STORE12 two guest processes, malformed GUI load | physical save/load |
| Navigation | NAV12, J12 and synthetic hit tests | physical repeat clicks, complete screen transitions |
| Recovery | invalid coordinate/model fixtures; launcher missing dependency | full fault/physical review |
| Exit | BIOS-queued confirmation and saved-mode checks | physical exit and display |
| Portability | unmodified extracted BAT with a test proxy and staged BIOS keys; missing-tool test | unassisted unmodified package launch and manual acceptance |

Unmodified extracted package launch: build/Unmodified launcher audit with spaces contains an extraction of the retained ZIP. Its unchanged RUN_NEURO86.bat used DOSBOX_EXE pointing to a separately compiled test proxy. The proxy starts the installed DOSBox Staging 0.83.0, adds a separate mounted EXITKEYS.COM to queue Esc/Enter, and forwards the launcher's arguments. The BAT returned 0 and dist/EXIT.OK appeared; the extracted executable hash matched the candidate. The first proxy compile failed due to a spaced path; the corrected compile passed. This is not a physical keyboard/mouse test and does not establish an unassisted launch. The candidate's original ZIP was not modified.

Security/compatibility observations: build/releasecheck01/MAIN.MAP and ASM.LOG document the current TASM .8086 build; map sizes and existing bounds/model tests support but do not prove exhaustive stack, graphics-memory or instruction compatibility. A checksum is not authentication. The held-out dataset consists of synthetic variants; the documented unseen hand-drawn 4 is classified as 5 by both guest and reference. Final full independent code/security audit, all-screen visual review, physical input and display acceptance remain open.
