# Neuro86 — manual acceptance checklist, candidate 04

Candidate under test: `academic-package-candidate-04.zip`
ZIP SHA-256 `1C6AD87FBA4A9771E13B281FF38C9D4F8F5CF92EEA9D1E39695A7F0B24EE3420`
Executable `dist/NEURO86.EXE` SHA-256 `9A11D71854C17F3B37A4F521E449C305FA39940230B14AA4F15A3B9A73D2FEE8`

Candidate 03 failed physical acceptance:
* The screen glitched on key and button presses.
* Digit Studio training appeared to loop or block until Enter.
* Weights, bias, digits and X/Y could not be entered.

Candidate 04 repairs the causes found (evidence/repair04/DEFECT_ANALYSIS.md). Section 2 reproduces each original defect step by step on the physical PC, and is the part that decides whether the repair worked. Automation cannot establish it. The candidate 03 checklist is preserved on the `main` branch.

Record what actually happened. Mark a step FAIL or NOT DONE rather than leaving it ambiguous. Note anything unexpected even if the step passed. For a FAIL, a phone photo or video of the screen is the most useful evidence.

## 0. Test environment

| Item | Value |
|---|---|
| Tester / date and time | |
| PC model, Windows version | |
| Display (size, resolution, scaling %) | |
| Keyboard (layout, built-in/external) | |
| Mouse / touchpad | |
| DOSBox Staging version | |
| Extraction folder (use one with a space in its path) | |

- [ ] 0.1 In PowerShell, `Get-FileHash .\academic-package-candidate-04.zip` prints the ZIP hash above.
- [ ] 0.2 After extracting, `Get-FileHash .\dist\NEURO86.EXE` prints the executable hash above.

## 1. Launch

- [ ] 1.1 Double-click `RUN_NEURO86.bat`. A DOSBox window opens with the 640×480 dashboard: NEURO86 header, READY, sidebar 01–08 and six cards.
- [ ] 1.2 **Without clicking**, move the mouse over the DOSBox window. The DOS arrow pointer is visible and follows the Windows pointer directly, with no capture click needed.
- [ ] 1.3 Esc, then Enter: the window closes, the console does not say "did not complete successfully", and `dist\EXIT.OK` exists.

## 2. Original defects, reproduced step by step

Start the launcher again for this section.

### 2A. Screen glitch on key and button presses

- [ ] 2A.1 Dashboard: press Right 10 times at about 2 per second, then hold Right for 2 seconds.
  - *Expected:* only the cyan focus border moves.
  - The screen never goes black, never redraws from top to bottom, and the header and sidebar never flicker.
- [ ] 2A.2 Press G. Gate Lab opens with one quick repaint.
- [ ] 2A.3 Press and **hold** the left mouse button on "Step epoch" for 2 seconds, then release.
  - *Expected:* exactly one epoch (Epoch shows 1).
  - The pointer stays visible throughout.
  - The screen does not go black. Header, sidebar and footer do not flicker; the panels update in one quick refresh.
- [ ] 2A.4 Click "Step epoch" 5 times at about 3 clicks per second.
  - *Expected:* Epoch goes up by one per click (5 clicks → 5 epochs, unless the model converges first).
  - No click is lost and no garbage appears.
- [ ] 2A.5 Hold S for 3 seconds. *Expected:* one epoch, not a stream of epochs.
- [ ] 2A.6 Press keys 1 and 2 repeatedly. *Expected:* the X1/X2 input values and the prediction change. The screen never goes black; header, sidebar and footer do not flicker.
- [ ] 2A.7 Press Esc, then D for Digit Studio. Click 10 different canvas cells, then click one of them again.
  - *Expected:* each click toggles exactly that cell, immediately.
  - The rest of the screen does not repaint.
  - The pointer is visible the whole time.
- [ ] 2A.8 In every module visited (G, P, D, T, H, I, F, ?), the mouse pointer is visible while the screen waits for input.

### 2B. Training "loops or blocks"

- [ ] 2B.1 Digit Studio (D): press T once.
  - *Expected:* a progress panel appears briefly (it says "Esc stops").
  - Then the right panel shows **"Trained, epochs: N"** and "Model converged" or "Epoch limit reached".
  - Control returns **without pressing Enter**: arrows move the canvas cursor immediately.
- [ ] 2B.2 Hold T for 3 seconds. *Expected:* training runs once (or once more after release at most), then returns. It never keeps restarting.
- [ ] 2B.3 Press T and immediately press C and Enter during training.
  - *Expected:* these keys are ignored.
  - The canvas is not cleared and no prediction appears afterwards.
  - The message still says "Trained".
  - *Note:* training takes well under a second, so the keys may arrive after it has finished. They then act normally; record which happened.
- [ ] 2B.4 Gate Lab: choose XOR (Right until XOR is selected), set the cap to 100 (see 2C.6), then press Enter to train.
  - Press Esc while it runs.
  - *Expected:* training stops and the status shows the stopped, non-converged model.
  - Pressing S continues with the next epoch.
  - *Note:* if it finishes before you press Esc, record that.
- [ ] 2B.5 XOR, Enter, and wait without touching anything.
  - *Expected:* training stops at the cap by itself.
  - The status is non-converged, accuracy is below 100, and control returns.
- [ ] 2B.6 2D classifier (P): Enter trains and returns by itself; the boundary line appears.

### 2C. Values cannot be entered

- [ ] 2C.1 Gate Lab: select **AND** (Left until AND is highlighted), press R to reset, then press E.
  - The W1 box turns cyan, showing the current value and a `_` caret.
  - Type `-5`: **"-5_" is visible as you type.**
- [ ] 2C.2 Tab, type `3`; Tab, type `-2`; Tab: the cap box (top right) is active.
- [ ] 2C.3 Type `200` and press Enter.
  - *Expected:* red "Out of range, allowed 1..100".
  - The editor stays open.
- [ ] 2C.4 Backspace (shows `20`), then Enter. *Expected:*
  - the editor closes;
  - W1 −5, W2 3, Bias −2 and cap 20 are shown;
  - Status Paused, Accuracy 50.
- [ ] 2C.5 With AND selected, press S. *Expected:* Epoch 1, Mistakes 2, W1 −4, W2 3, Bias −2. The step continues from the typed values; it does not reset them.
- [ ] 2C.6 Click directly on the cap value (top right) and on the W2 value. Each click opens the editor on that field.
  - Type `0` in W2 and press Enter: zero is accepted.
  - Press E, change a value, then press Esc: the previous values are unchanged.
- [ ] 2C.7 Press E, delete all digits of a field with Backspace, and press Enter. *Expected:* "Type a number first"; the editor stays open. Esc leaves it.
- [ ] 2C.8 2D classifier (P): press E. Type `-7` (visible while typing), Tab, `5`, Enter.
  - *Expected:* the test point moves to (−7, 5).
  - Then E, `9`, Enter: an out-of-range message; Esc cancels.
  - Clicking the X or Y row also opens the editor.
- [ ] 2C.9 Digit Studio: W opens the weights view. Keys 0–9 select the neuron shown. Esc returns.

## 3. General keyboard and mouse journey

- [ ] 3.1 Every dashboard card and sidebar item opens its module by click. Header "Back" and Esc return. The exit dialog's No keeps the program running and Yes exits.
- [ ] 3.2 Gate Lab: the gate tabs, Train, Step, Reset and Truth table respond to the mouse. Clicking next to (not on) a button does nothing.
- [ ] 3.3 Model manager (F): after training a gate, S then Enter saves and L then Enter loads. Esc at a confirmation changes nothing. A typed, unstepped model shows "Typed parameters: Step one epoch, then save."
- [ ] 3.4 Leave each module and come back. Then exit, restart the launcher and repeat 2B.1. No stale screen content, no garbage.
- [ ] 3.5 Rapid mixed input for 30 seconds (keys and clicks in any module): no stuck screen, no garbage, no crash, and Esc always returns.

## 4. Visual acceptance

- [ ] 4.1 Every screen is readable and no text runs outside its panel. The known cosmetic deviations V1–V6 (evidence/final/VISUAL_REVIEW.md) still apply. Accept or require a fix:

| Id | Accept / Must fix | Comment |
|---|---|---|
| V1 font without descenders | | |
| V2 matrix row labels high | | |
| V3 ESC/Esc Back | | |
| V4 wrong truth-table rows not highlighted | | |
| V5 blank empty-inspector panels | | |
| V6 inline inspector labels | | |

- [ ] 4.2 Any other visual defect (screen, location, what is wrong): ______

## 5. Independent security review (A26)

Inputs: evidence/final/SOURCE_SECURITY_AUDIT.md, evidence/repair04/securitycheck.txt, modern/src/modelio.inc and modern/RUN_NEURO86.bat. New in candidate 04: a read-only keyboard-port read (`IN AL,60h`) for held-key detection, with no OUT, and direct VGA memory writes in the text renderer.

- [ ] 5.1 Reviewer name, date and verdict (accept / changes required): ______

## 6. Release decision

- [ ] 6.1 Sections 1–5 have no FAIL, or each FAIL has a recorded decision.
- [ ] 6.2 Approver and date: ______ — physical interaction defects resolved and candidate 04 approved for promotion: yes / no

Return the filled checklist or per-step results. The audit is updated with exactly those results. Only after an explicit "yes" in 6.2 are Neuro86_Final_Submission.zip, its SHA-256 and the release notes produced.
