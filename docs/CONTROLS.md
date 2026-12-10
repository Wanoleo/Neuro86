# Candidate 04: control inventory and test coverage

**Common behaviour of every control.** Every module waits for input in one shared loop, `ui_wait` (src/D12INPUT.INC). Behaviour common to all of them:

* **Pointer.** Visible whenever the program waits, hidden only while drawing.
* **Mouse button.** Acts once per press. It is latched with INT 33h AX=5, so a short click during a repaint is not lost. The action runs after release, so a held button acts once.
* **Held key.** Acts once. BIOS auto-repeat is discarded while port 60h still reports the key down. Arrows, Backspace and +/- auto-repeat on purpose, for moving the cursor and editing.
* **Input during training.** Training polls the keyboard after every epoch. Esc stops training; every other key is discarded. Pending keys and clicks are flushed when training ends (`ui_settle`).
* **Repainting.**
  * Interactions repaint only the screen's panels, or only the affected cells or field, without clearing the screen.
  * Changing screens and closing modals repaint the whole screen.

**Test key.**
* NAV12, J12TEST, EDIT12, STORE12, DRAW12, MOUSE12, DASH12, P12TEST, DG12TEST, A/H/I/F/Q12TEST and GFXB12 are the guest regressions from candidate 03, updated for the new input layer.
* INTER12 is new: it delivers keys only at idle points, captures frames, and includes keys typed during training.
* **Physical** means only a person on real hardware can establish it (MANUAL_ACCEPTANCE_CHECKLIST.md).

## Dashboard and shell

| Control | Keyboard | Mouse | Repeat / held / invalid / cancel | Automated coverage |
|---|---|---|---|---|
| Card focus | Arrows (reading order) | n/a | Arrows repeat; focus wraps | NAV12, DASH12 (focus frames) |
| Open card | Enter, or the letters G P D T H I F ? | Click card | Unknown keys ignored | NAV12, MOUSE12, J12TEST |
| Sidebar 01–08 | n/a | Click | Only one module opens per click | MOUSE12 |
| Help | ? | Click "? Help / shortcuts" | Esc back | MOUSE12, Q12TEST |
| Exit | Esc → dialog; Enter = yes, Esc or N = no | Click "Esc Exit"; dialog buttons | No keeps the program running | NAV12, MOUSE12, every journey's exit |
| Back (module header) | Esc | Click "Back" | Returns to dashboard, focus kept | MOUSE12, INTER12 (navigation away and back) |

## Gate Lab

| Control | Keyboard | Mouse | Repeat / held / invalid / cancel | Automated coverage |
|---|---|---|---|---|
| Gate tabs AND/OR/NAND/NOR/XOR | Left/Right | Click tab | Arrows repeat | MOUSE12, INTER12 J4 |
| Train | Enter | Click Train | Runs once per activation. Esc stops after the current epoch and keeps a valid paused model. Keys typed meanwhile are discarded. Terminates at convergence or the cap | INTER12 J4 (XOR Esc after epoch 10, then Step continues to 11), J5 (cap 100 terminates and returns), J12TEST |
| Step epoch | S | Click Step | Held S = one epoch | INTER12 J1 (Step from typed weights) |
| Reset | R | Click Reset | Clears the editor and the typed-model flag | NAV12, EDIT12 |
| Truth table | V | Click | Modal; Esc or Back closes it with a full repaint | NAV12, MOUSE12 |
| Inputs X1/X2 | 1 / 2 | Click node | Prediction updates | MOUSE12 |
| Epoch cap | +/- (= also +); E then Tab to Cap; or click the cap | Click the cap value | Typed 1..100. Out of range: message, editor stays open. Empty refused | INTER12 J1 (200 rejected, 20 applied), frames K10–K16 |
| W1, W2, Bias | E (or click a value), digits, '-' sign, Backspace, Tab/Shift+Tab/Up/Down, Enter applies, Esc cancels | Click a field | Typed −999..999. Esc leaves the model unchanged. Empty is refused. Zero accepted | INTER12 J1 (values reach `w1`/`w2`/`bias`, Step gives the hand-traced −4), J7 (Esc and empty), frames K02–K17 |

## 2D classifier

| Control | Keyboard | Mouse | Repeat / held / invalid / cancel | Automated coverage |
|---|---|---|---|---|
| Train | Enter | Click Train | Esc stops after the current epoch (model evaluated as is); keys discarded | P12TEST, INTER12 partial/full D |
| Test point move | Arrows | Click on the plot | Clamped to −8..8 | P12TEST |
| X/Y editor | E (or click the X or Y row), digits, '-', Backspace, Tab, Enter, Esc | Click the field | Typed −8..8. 9 is refused with a message, empty is refused, zero accepted. Draft visible while typing | P12TEST (frame 'E', draft '-8', Tab, 34 rejected, Esc, empty), INTER12 J6 (−7, 5 committed; Esc; 9 rejected), partial/full D, E |
| Held-out table | V | Click | Modal | P12TEST |
| Reset | R | Click | | P12TEST |

## Digit Studio

| Control | Keyboard | Mouse | Repeat / held / invalid / cancel | Automated coverage |
|---|---|---|---|---|
| Canvas cell | Arrows move, Space toggles | Click a cell | Only the cell is repainted. A repeated click toggles back; a held button acts once | DRAW12, MOUSE12 (repeat clicks) |
| Train | T | Click Train | Shows "Trained, epochs: N" and converged or limit. Esc gives "Stopped (Esc), epochs: N" and a partial model. Keys typed meanwhile (C, Enter) are discarded. Repeated T retrains and returns each time | INTER12 J2 (Esc after epoch 2: `dEpoch`=2, message 4), J3 (C/Enter during training discarded, T T), partial/full G |
| Predict | Enter | Click Recognize | Without a model: error line | DG12TEST, partial/full H |
| Clear | C | Click Clear | | DRAW12, partial/full J |
| Weights view, neuron 0–9 | W, then 0–9 | Header Back | Esc closes | DG12TEST, INTER12 J8 (`dg12Neuron`=7) |

## Analytics, heatmap, inspector, help

Esc or the Back click returns to the dashboard. These screens have no other input. Covered by A12TEST, H12TEST, I12TEST, Q12TEST and MOUSE12.

## Model manager

| Control | Keyboard | Mouse | Behaviour | Automated coverage |
|---|---|---|---|---|
| Save | S, then Enter confirms (Esc or N declines) | Click Save, confirm | Declining leaves the files unchanged. A typed model with epoch 0 shows "Typed parameters: Step one epoch, then save." | STORE12, F12TEST |
| Load | L, then Enter confirms (Esc or N declines) | Click Load, confirm | A malformed file is refused and the active model kept | STORE12 B, F12TEST |

## What the automated tests cannot establish

* **Physical keys.** Held keys and auto-repeat on the real keyboard. The harness cannot hold a key: port 60h shows the real keyboard.
* **Physical mouse.**
  * Real press and release timing, and pointer motion.
  * Synthetic 0 ms clicks injected into DOSBox on the host are dropped by DOSBox/SDL. 40 ms clicks register.
* **Visual perception.** Whether repaint looks smooth on the target display.
* **Start-up.** Starting `NEURO86 Y` on the target PC.

These are steps of the candidate 04 manual checklist.
