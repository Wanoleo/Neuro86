# Neuro86 — final manual acceptance checklist

Candidate under test: `academic-package-candidate-03.zip`
ZIP SHA-256 `198CA0A22A8C9BB6F6615CF19B8BBE3FA0B6E76D7C155DD468359CEEE097ED67`
Executable `dist/NEURO86.EXE` SHA-256 `0796EB3EA0D5E1E22D51100FFB8836ADA1B1A4839D3A1B2835D400ED9D8ADF64`

Automation has passed every automatable gate (evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md). This list covers only what a person must establish: physical keyboard, mouse and display, the launcher on the target PC, visual acceptance, the independent security review and the release decision. Record what actually happened. Mark a step FAIL or NOT DONE rather than leaving it ambiguous, and note anything unexpected, even if the step passed.

## 0. Record the test environment

| Item | Value |
|---|---|
| Tester name / role | |
| Date and time | |
| PC model, Windows version | |
| Display (size, resolution, scaling %) | |
| Keyboard (layout, built-in/external) | |
| Mouse / touchpad | |
| DOSBox Staging version (Help ▸ About or `dosbox --version`) | |
| Extraction folder (use one with a space in its path) | |

- [ ] 0.1 PowerShell: `Get-FileHash .\academic-package-candidate-03.zip` prints the ZIP hash above.
- [ ] 0.2 After extracting, `Get-FileHash .\dist\NEURO86.EXE` prints the executable hash above.

## 1. Launch (A25, A15)

- [ ] 1.1 Double-click `RUN_NEURO86.bat` with `DOSBOX_EXE` **not** set. A DOSBox window opens showing the 640×480 "Laboratory overview" dashboard with a NEURO86 header, READY status, sidebar 01–08 and six cards. *Expected: no error dialog, no DOS prompt left visible.*
- [ ] 1.2 The whole 640×480 frame is visible and in the correct proportions (4:3, no clipped edges), and the text is legible at normal viewing distance.
- [ ] 1.3 Esc, then Enter on the exit dialog: the window closes, the launcher console closes or ends without "did not complete successfully", and `dist\EXIT.OK` exists.
- [ ] 1.4 Rename the DOSBox folder or set `DOSBOX_EXE` to a nonexistent path and run the launcher: it shows "DOSBox was not found…" and waits for a key. Restore afterwards.
- [ ] 1.5 (Information only, not a defect) From a DOSBox prompt in `dist`, `NEURO86` with no argument opens the older 320×200 dashboard; `NEURO86 Y` opens the official interface. Esc, Enter exits both.

## 2. Keyboard-only journey (A05, A07, A12, A20–A22)

Unplug or do not touch the mouse.

- [ ] 2.1 Dashboard: arrow keys move the cyan focus border across all six cards in reading order. Enter opens the focused card. Esc returns.
- [ ] 2.2 Letters open modules directly: G gate, P 2D, D digit, T analytics, H heatmap, I inspector, F model manager, ? help.
- [ ] 2.3 Gate lab: Left/Right select AND/OR/NAND/NOR/XOR. Enter trains AND: Accuracy 100, Status Converged. S steps one epoch, R resets, V shows the truth table (Esc back), +/- changes the cap, 1/2 toggle the inputs and the prediction updates.
- [ ] 2.4 XOR with Enter: training stops at the cap and shows a non-converged status (never 100% accuracy).
- [ ] 2.5 2D classifier: Enter trains and the boundary line appears. E edits X/Y; typing 9 or -9 is rejected with a message, -8..8 is accepted. Tab switches field, Enter applies, Esc cancels. V shows the held-out table.
- [ ] 2.6 Digit studio: T trains (progress shown). Arrows and Space draw cells, Enter predicts (a digit and ten scores appear), C clears, W shows weights, 0–9 select a neuron.
- [ ] 2.7 Analytics (T) shows the learning curves; heatmap (H) shows the 10×10 matrix; inspector (I) shows the last update after training.
- [ ] 2.8 Model manager: S then confirm saves; L then confirm loads; declining a confirmation leaves the model unchanged.
- [ ] 2.9 Holding a key down or pressing keys quickly causes no stuck screen, no garbage and no crash.
- [ ] 2.10 Exit (Esc, Enter) restores the DOSBox text screen / closes cleanly.

## 3. Mouse journey (A23, A17, A18)

- [ ] 3.1 The pointer is visible and moves smoothly across the full screen.
- [ ] 3.2 Clicking each dashboard card opens its module; clicking each sidebar item 01–08 opens that module; "? Help / shortcuts" opens help; "Esc Exit" opens the exit dialog.
- [ ] 3.3 Gate lab: clicking the gate tabs and the Train/Step/Reset/Truth table buttons works; clicking near (not on) a button does nothing.
- [ ] 3.4 Digit studio: clicking canvas cells toggles exactly the clicked cell; repeated clicks toggle back.
- [ ] 3.5 Header "Back" returns to the dashboard; exit-dialog No keeps the program running, Yes exits.

## 4. Visual acceptance (A24, A27, A16, A17)

Compare each screen on the real display with `design/references/*.png` and `evidence/final/screens/*.png`.

- [ ] 4.1 Dashboard: navy palette, six ordered cards, visible cyan focus border, no overlapping text.
- [ ] 4.2 Every module screen is readable, and no text runs outside its panel.
- [ ] 4.3 Known deviations (evidence/final/VISUAL_REVIEW.md): V1 no font descenders (p looks like P, g like 9), V2 matrix row labels about 6 px high, V3 "ESC Back"/"Esc Back", V4 wrong truth-table rows not highlighted, V5 blank inspector panels when empty, V6 inline inspector labels. For each, decide **accept as-is** or **must fix before submission**:

| Id | Accept / Must fix | Comment |
|---|---|---|
| V1 | | |
| V2 | | |
| V3 | | |
| V4 | | |
| V5 | | |
| V6 | | |

- [ ] 4.4 Any other visual defect seen on the real display (describe screen, location, what is wrong): ______

## 5. Independent security review (A26)

To be done by someone other than the author. Inputs: evidence/final/SOURCE_SECURITY_AUDIT.md, tests/securitycheck.py output (evidence/final/securitycheck.txt), modern/src/modelio.inc, modern/RUN_NEURO86.bat.

- [ ] 5.1 Reviewer agrees with the S1–S9 rules and the two reviewed CF exceptions.
- [ ] 5.2 Reviewer accepts residual risk 1 (diagnostic argument letters ship in the executable).
- [ ] 5.3 Reviewer has read modelio.inc save/rename sequence (power-loss behaviour not tested).
- [ ] 5.4 Reviewer name, date and verdict (accept / changes required): ______

## 6. Release decision (A28)

- [ ] 6.1 Sections 1–5 have no FAIL, or each FAIL has a recorded decision.
- [ ] 6.2 Approver name and date: ______ — approve promotion of candidate 03 as the final submission: yes / no

When this is filled in, return it (or the results per step). The audit will be updated with exactly these results, and only then will Neuro86_Final_Submission.zip, its SHA-256 and the release notes be produced.
