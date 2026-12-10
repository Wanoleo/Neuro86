# Neuro86 — manual acceptance checklist, candidate 05

Candidate under test: the project folder `D:\Neuro86` (built from `src/`, or the prebuilt `bin/NEURO86.EXE`)
Executable SHA-256 `5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9`

Candidate 05 keeps every candidate 04 repair. It replaces the typography, layout, palette and DOSBox display settings (docs/verification/VISUAL_REVIEW.md).

Two approvals are needed before v1.0.0 can be promoted:
* **visual quality** (section 4);
* **physical functionality** (sections 1–3).

Candidate 04 was not physically tested, so sections 2–3 still decide whether its repairs work on the physical PC. Earlier checklists (candidates 03 and 04) are in the Git history.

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
| Project folder | |

- [ ] 0.1 Start DOSBox Staging with exactly `"C:\Program Files\DOSBox Staging\dosbox.exe" -noprimaryconf -nolocalconf -conf D:\Neuro86\dosbox\NEURO86.CONF` (the title bar shows "20000 cycles/ms" and "seamless mouse"), then type `mount c D:\Neuro86`, `mount t C:\TASM\BIN`, `c:`, `cd \src`, `t:\tasm main.asm`, `t:\tlink main.obj,neuro86.exe`. TASM reports no errors and no warnings.
- [ ] 0.2 In PowerShell, `Get-FileHash D:\Neuro86\src\NEURO86.EXE` prints the executable hash above.

## 1. Launch

- [ ] 1.1 At the `C:\SRC>` prompt type `NEURO86 Y` with an **upper-case Y** (`NEURO86` alone or `NEURO86 y` opens the old 320×200 dashboard, which is not under test). The DOSBox window shows the 640×480 dashboard: NEURO86 header, READY, the sidebar (Overview … Model manager) and six cards. The text is sharp, not blurred, and the window is 4:3.
- [ ] 1.2 **Without clicking**, move the mouse over the DOSBox window. The DOS arrow pointer is visible and follows the Windows pointer directly, with no capture click needed.
- [ ] 1.3 Esc, then Enter: the program exits cleanly to the `C:\SRC>` prompt in text mode, with no garbage on screen.

## 2. Original defects, reproduced step by step

Run `NEURO86 Y` again for this section.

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
  - Then the Training status panel shows **"Trained, epochs: N"** and "Model converged" or "Epoch limit reached".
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
- [ ] 2C.2 Tab, type `3`; Tab, type `-2`; Tab: the Epoch cap box (in the Training results panel) is active.
- [ ] 2C.3 Type `200` and press Enter.
  - *Expected:* red "Out of range 1..100".
  - The editor stays open.
- [ ] 2C.4 Backspace (shows `20`), then Enter. *Expected:*
  - the editor closes;
  - W1 −5, W2 3, Bias −2 and cap 20 are shown;
  - Status Paused, Accuracy 50.
- [ ] 2C.5 With AND selected, press S. *Expected:* Epoch 1, Mistakes 2, W1 −4, W2 3, Bias −2. The step continues from the typed values; it does not reset them.
- [ ] 2C.6 Click directly on the Epoch cap box and on the W2 box. Each click opens the editor on that field.
  - Type `0` in W2 and press Enter: zero is accepted.
  - Press E, change a value, then press Esc: the previous values are unchanged.
- [ ] 2C.7 Press E, delete all digits of a field with Backspace, and press Enter. *Expected:* "Type a number"; the editor stays open. Esc leaves it.
- [ ] 2C.8 2D classifier (P): press E. Type `-7` (visible while typing), Tab, `5`, Enter.
  - *Expected:* the test point moves to (−7, 5).
  - Then E, `9`, Enter: an out-of-range message; Esc cancels.
  - Clicking the X or Y row also opens the editor.
- [ ] 2C.9 Digit Studio: W opens the weights view. Keys 0–9 select the neuron shown. Esc returns.

## 3. General keyboard and mouse journey

- [ ] 3.1 Every dashboard card and sidebar item opens its module by click. Header "Back" and Esc return. The exit dialog's No keeps the program running and Yes exits.
- [ ] 3.2 Gate Lab: the gate tabs, Train, Step epoch, Reset and Table respond to the mouse. Clicking next to (not on) a button does nothing.
- [ ] 3.3 Model manager (F): after training a gate, S then Enter saves and L then Enter loads. Esc at a confirmation changes nothing. A typed, unstepped model shows "Typed values: Step one epoch, then save"
- [ ] 3.4 Leave each module and come back. Then exit, run `NEURO86 Y` again and repeat 2B.1. No stale screen content, no garbage.
- [ ] 3.5 Rapid mixed input for 30 seconds (keys and clicks in any module): no stuck screen, no garbage, no crash, and Esc always returns.

## 4. Visual acceptance (candidate 05)

Compare with the before/after pairs at https://github.com/Wanoleo/Neuro86/tree/be0c98e/evidence/visual05/before_after (Git history): candidate 04 is on the left, candidate 05 on the right. Judge the DOSBox window at its normal size, and once maximised.

- [ ] 4.1 **Font.**
  - Labels are readable at normal window size.
  - g, p, q, y and j have descenders.
  - 0/O, 1/I/l, 5/S, 8/B and 9/g can be told apart.
  - Negative numbers and zero are always shown, never blank.
- [ ] 4.2 **Display.**
  - The image is sharp (no bilinear blur), keeps 4:3, and pixels are even.
  - Colours match the dark lab palette: background #0B1522, panels #132638, cyan accent #22D3EE.
- [ ] 4.3 **No text outside its panel, overlapping or clipped** on any screen. If you find any, record the screen and the text.
- [ ] 4.4 Per screen (Accept / Must fix, with a comment):

| Screen | What to look at | Accept / Must fix | Comment |
|---|---|---|---|
| Dashboard | title, sidebar, cards, icons, key badges | | |
| Gate lab | diagram shows x1, x2, w1, w2, b, z, step, y; tiles; editable fields; Table with wrong rows red on XOR | | |
| 2D classifier | axes, ticks every 4, legend; train/test/user point distinguishable; X/Y fields | | |
| Digit studio | empty, filled and cursor cells; Training status separate from Prediction; negative scores red, tie shown | | |
| Weights view | values readable, colour key | | |
| Learning analytics | separate accuracy (0..100) and mistakes (0..4) scales, ticks, legend | | |
| Heatmap | labels centred, colour legend, sample counts | | |
| Inspector | empty state; before/after/change table aligned | | |
| Model manager | model, storage details, buttons, saved/error notices | | |
| Dialogs and editors | exit and save dialogs, cyan active field, caret, range errors | | |
| Help | every line inside its card | | |

- [ ] 4.5 Any other visual defect (screen, location, what is wrong): ______

## 5. Independent security review (A26)

Inputs: docs/SECURITY_AUDIT.md, docs/verification/securitycheck.txt and src/modelio.inc. New in candidate 04: a read-only keyboard-port read (`IN AL,60h`) for held-key detection, with no OUT, and direct VGA memory writes in the text renderer. New in candidate 05: the ROM font copy through INT 10h AX=1130h (docs/verification/SECURITY_ADDENDUM_05.md).

- [ ] 5.1 Reviewer name, date and verdict (accept / changes required): ______

## 6. Release decision

- [ ] 6.1 Sections 1–5 have no FAIL, or each FAIL has a recorded decision.
- [ ] 6.2 Approver and date: ______ — visual quality approved: yes / no; physical functionality approved: yes / no; candidate 05 approved for promotion: yes / no

Return the filled checklist or per-step results. The audit is updated with exactly those results. Only after an explicit "yes" in 6.2 are Neuro86_Final_Submission.zip, its SHA-256 and the release notes produced.
