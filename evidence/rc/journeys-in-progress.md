# End-to-end journey evidence — in progress

This document records partial coverage only. BIOS-queued tests are not physical keyboard or mouse verification. Current product candidate is build/gatemetrics01; earlier captures verify the same subsystems before its final one-line metrics addition.

| Journey | Evidence | Remaining |
|---|---|---|
| 1 startup | build/gatemetrics01/DEFAULT.TAG; isolated launcher test evidence/rc/candidate-launcher.txt | Double-click and complete unmodified canonical package test. |
| 2 gates | build/gatemetrics01/UI05–UI14, STEP.LOG; build/allsteps01/STEPALL.LOG matches 120 reference epochs | Full graphical selection/training/prediction for each gate and physical interactions. |
| 3 2D | build/gatemetrics01/UI16–UI17, extra/UI03–UI12; build/coords01, evidence/rc/boundary-reference.txt | Full physical entry and control traversal. |
| 4 digits | build/gatemetrics01/UI25–UI33; DIGIT.LOG; independent oracle; evidence/rc/novel-verification.txt | Repeat complete graphical drawing with live keyboard and physical mouse. |
| 5 analytics | build/gatemetrics01/UI12, UI14, UI35; evidence/gatemetrics01 | Inspect current results under live navigation; confirm all visual requirements. |
| 6 persistence | build/guipause01 graphical scripted save/relaunch/load/step; build/pauseinvalid03; v1 regression | Repeat against current binary via complete live workflow, include more fault injection. |
| 7 navigation | build/gatemetrics01/UI00–UI39 and extra/UI00–UI26 | Live shortcut, Enter, mouse, repeated navigation and repeat handling. |
| 8 recovery | v1 model-case directories, build/pauseinvalid03, build/coords01, launcher tests | Complete live GUI recovery and missing-asset cases on packaged release. |
| 9 exit | build/gatemetrics01/DEFAULT.TAG, gui captures and DOS mode checks | Live graphical exit and physical verification. |
| 10 portability | build/Launcher Candidate QA relocated test, output evidence/rc/candidate-launcher.txt | Canonical unmodified distribution and ZIP do not yet exist; test those after all mandatory gates pass. |
