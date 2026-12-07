# Live check of the extracted candidate 04 package (synthetic input — NOT physical acceptance)

**Setup**

| Item | Value |
|---|---|
| Date | 2026-12-08 |
| Package | build/Package QA 04 with spaces/extracted package (unmodified extraction of academic-package-candidate-04.zip, executable 9A11D718…2FEE8) |
| Start | `RUN_NEURO86.bat` started by the Windows shell, as with a double-click |
| DOSBox | Staging 0.83.0 |
| Input | Synthetic Windows mouse and keyboard events, sent by desktop automation to the DOSBox window |

**Observed**

1. The launcher opened the 640×480 dashboard. The DOSBox title reports "seamless mouse".
2. **Pointer.** Moving the Windows mouse without clicking moved the DOS pointer, which was visible on the Digit studio card. No capture click was needed.
3. **First click.** The first click (50 ms press) on the Digit studio card opened Digit Studio.
4. **Training.** Key T: the prediction panel showed "Trained, epochs: 4 / Model converged" about 1.5 s later, with no Enter pressed.
5. **Cell click.** A click on canvas cell (1,1) toggled that cell (cyan). No other repaint was visible in the captured frame.
6. **Exit.** Esc, Esc, Enter: DOSBox closed, and `dist\EXIT.OK` exists.

Earlier live checks of the repaired source (before packaging) are summarised in DEFECT_ANALYSIS.md:
* Gate editor journey: −5/3/−2/cap 20, range message, Step to W1 −4.
* Holding S for 2 s gives exactly one epoch.
* Clicks of 40 ms register; 0 ms synthetic clicks are dropped by DOSBox/SDL.

**Limitation.** This is synthetic input inside the author's environment. It does not replace the physical checklist (MANUAL_ACCEPTANCE_CHECKLIST.md), whose result decides acceptance.
