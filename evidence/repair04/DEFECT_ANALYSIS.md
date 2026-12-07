# Candidate 04 repair: defect analysis

Reported on the physical PC against candidate 03 (executable SHA-256 `0796EB3E…ADF64`):

1. The screen glitches when a mouse button or key is pressed.
2. Digit Studio training appears to loop endlessly or block; Enter is needed to get out.
3. Weight, bias, digit and X/Y values cannot be entered.

Every observation below was reproduced on candidate 03 rebuilt from source (byte-identical executable). It ran in DOSBox Staging 0.83.0 with the release configuration, driven by synthetic keyboard and mouse events through desktop automation, plus guest test harnesses. **None of it is physical evidence.** The physical result is still required (MANUAL_ACCEPTANCE_CHECKLIST.md).

## 1. "Screen glitches on every key or click": full, slow, progressive repaint

| Cause | Detail |
|---|---|
| Every interaction redrew the whole screen | Each key or click on a module screen called the module's draw procedure. That procedure began with `d12_shell`, which painted the whole 640×480 screen black and then rebuilt header, rail, footer and every panel. The screen went black or partly drawn on every key press |
| Text was drawn one pixel at a time via INT 10h | `c12_text_pixel` called the BIOS write-pixel service for every glyph pixel. A full repaint took **0.25–0.36 s** of emulated time: dashboard 126, gate 137, 2D 121, digit 182 centiseconds per 5 repaints (tests/PERF12.ASM, 20000 cycles). The repaint was visibly progressive; a frame captured mid-repaint showed a half-drawn screen |
| Panels flooded twice | `c12_panel` filled the whole panel with the border colour, then filled the interior again |
| Pointer hidden permanently | INT 33h keeps a hide counter. Modules called hide twice and show once per redraw cycle, so the counter never returned to 0 and the pointer disappeared after the first interaction. Clicks then landed "blind" |
| Clicks lost during the repaint | Buttons were polled with INT 33h AX=3 (current state). A press and release during a 0.3 s repaint was never seen |

**Fix.**
* Planar renderer: `c12_text_pixel` writes VRAM directly, glyph rows are written as spans (`c12_text_span`), and rectangle edges are written as byte spans. Panels paint border and interior once. Measured: dashboard 33, gate 33, 2D 32, digit 44 cs per 5 repaints, 3.8–4.2× faster (evidence/repair04/PERF12.txt).
* Before the panel rewrite, all 177 regression framebuffers were byte-identical to candidate 03, so the renderer change alone altered no pixel.
* Interactions on the same screen no longer clear it (`d12Repaint=1`): the shell is skipped and only panels are repainted, or only the affected cells or field. INTER12 proves the partial repaint is pixel-identical to a full repaint in 8 states.
* Every module now waits in one shared loop, `ui_wait`. It shows the pointer exactly once (idempotent show/hide), hides it only while drawing, and latches presses with INT 33h AX=5 (press count) so short clicks are not lost. It waits for release before acting, so a held button acts once.

## 2. "Training loops / blocks; Enter is needed": no completion feedback, no cancel, type-ahead replay

This was **not** non-termination. Digit training to convergence takes 4 epochs, about 0.2 s. Gate and 2D training are bounded by the epoch cap (1–100), and the hand-checked loop bounds are unchanged.

| Cause | Detail |
|---|---|
| No completion message | After training, the Digit Studio prediction panel stayed blank with no "trained" status. The screen looked identical to a screen waiting for training to finish. Pressing Enter ran *Predict*, which finally drew something, so it looked as if Enter released a block |
| Keys typed during training replayed | Keys pressed during training stayed in the BIOS buffer and ran as commands afterwards, e.g. C cleared the canvas or Enter predicted. Holding T queued repeats, so training restarted several times |
| No cancel | There was no way to stop a long (XOR to cap 100) training run |

**Fix.**
* **Status messages.**
  * Digit Studio shows "Trained, epochs: N" plus "Model converged" or "Epoch limit reached".
  * After Esc it shows "Stopped (Esc), epochs: N" and "Partial model; T retrains".
  * The progress panel shows "Esc stops".
* **Esc cancels; other keys are discarded.** Training polls the keyboard after every epoch (`ui_poll_cancel`): Esc cancels and every other key is discarded. Afterwards `ui_settle` flushes keys and mouse presses.
* **What a cancel leaves behind.**
  * Gate and 2D keep the completed epochs as a valid, paused model. Step continues from it.
  * Digit Studio keeps the model of the completed epochs. With 0 completed epochs it reports no model rather than a half-initialised one.
* **Held keys act once.** A held key is acted on once: `ui_wait` remembers the scan code and discards BIOS auto-repeat while port 60h still reports the key down. Arrows, Backspace and +/- deliberately keep auto-repeat.

The learning algorithm is unchanged.

## 3. "Values cannot be entered": missing or invisible editors

| Field | Candidate 03 |
|---|---|
| Gate W1, W2, Bias | No editor existed. The values could only come from training or a loaded model |
| Gate epoch cap | Only +/- (needs Shift for + on US layouts); no typing, no mouse |
| 2D X/Y | Editor existed (E), but the panel displayed the committed point, not the draft. Typed digits were invisible until Enter, so it looked as if typing did nothing. No mouse activation; the hint overflowed its panel |
| Digit neuron 0–9 | Worked (weights view, 0–9), retested |

**Fix.** One shared numeric editor (`ed_load`, `ed_key`, `ed_parse`, `ed_draw_*`) behaves the same in every field:
* **Activation.** E activates the editor, or a click on the field.
* **Moving between fields.** Tab or Down moves to the next field; Shift+Tab or Up to the previous one. A click selects a field.
* **Visible editing.** The active field has a cyan box, and the draft is drawn with a caret as it is typed.
* **Typing.** The first key replaces the old value. Backspace deletes. '-' toggles the sign where negatives are allowed. Zero is accepted.
* **Confirm and cancel.**
  * Enter validates every field. An empty field shows "Type a number first". An out-of-range value shows "Out of range, allowed min..max" and the editor stays open.
  * Esc cancels and leaves the model untouched.
* **Ranges.**

  | Field | Range |
  |---|---|
  | W1, W2, Bias | −999..999 |
  | Gate cap | 1..100 |
  | X/Y | −8..8 |
* **Reaching the engine.** Applied gate values become the active model: `w1`, `w2`, `bias`, gate, limit, epoch 0, and the mistakes of the typed model. A `manualStart` flag makes Train and Step continue from the typed parameters instead of re-initialising them. Hand trace and INTER12: typed AND (−5, 3, −2), one Step gives (−4, 3, −2) with 2 mistakes.
* **Saving.** A typed model with epoch 0 cannot be saved (the file format requires epoch 1..100). The model manager now says "Typed parameters: Step one epoch, then save." instead of failing silently.

## Other defects found during the audit

* **Text drawn without clearing behind it.** The gate cap value and the digit error line were drawn over old content. This was harmless while every interaction cleared the screen, but would garble under partial repaint. Both are now cleared first.
* **`ed_load` push loop.** Its first version pushed a data-dependent number of digits. The static stack proof rejected it, so it was rewritten with a fixed divisor table.
* **Obsolete patch script.** `tests/patchp12edit.py` was a development patch that would reinstall the defective X/Y editor. It was removed.
