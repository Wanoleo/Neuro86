# Why candidate 03 passed every automated gate and still failed physically

Candidate 03 passed 28 automated acceptance gates and 177 exact framebuffer checks. The physical tester still found the program unusable. The tests were not wrong about what they checked; they checked a different program from the one a person uses.

## The gaps

| # | How the old harnesses worked | What a person does | Defect it hid |
|---|---|---|---|
| G1 | All keys of a journey were stuffed into the BIOS buffer (INT 16h AH=5) before the program started | Types one key, looks at the screen, types the next | **Type-ahead replay**: buffered keys were consumed by whatever read the buffer first, even the trainer's poll. **Missing feedback**: the test never looked at the screen between keys, so an invisible draft or a missing "trained" message could not fail |
| G2 | Frames were captured only at chosen end states, always after a full repaint | Sees every intermediate screen, including mid-repaint | **Progressive 0.3 s repaint** and the black flash on every key press |
| G3 | The INT 33h stub ignored show/hide and answered only AX=3 with scripted button state | Needs a visible pointer and clicks briefly | **Pointer permanently hidden** (hide-counter imbalance). **Short clicks lost** during repaint |
| G4 | Journeys asserted final engine state only | Needs each typed value shown, validated and applied | **X/Y draft invisible until Enter**. **No weight/bias/cap editor at all** (nothing asserted that one existed) |
| G5 | No timing | Perceives delay | **Repaint cost**, not measured until PERF12 |
| G6 | Keys never arrived *during* training | Presses keys while waiting | **No cancel**, discarded keys replayed |
| G7 | Requirements listed "keyboard and mouse work", tested by reaching each screen | Uses each control repeatedly, with holds and errors | Repeated, held and invalid input untested per control |

## What was added

* **tests/KEYFEED.INC** (all keyboard harnesses: DRAW12, EDIT12, J12TEST, NAV12, STORE12, INTER12). An INT 16h stand-in that releases one scripted key only when the program is idle in `ui_wait`. Idle is detected by the return address of its poll.
  * Keys can be marked as typed *during* training: they become visible to non-idle polls at a chosen epoch.
  * At every idle point it can save the frame the user is looking at.
  * A script that is not consumed exactly at idle points fails (`kfOverrun`), and so does any unexpected INT 16h function.
* **tests/MOUSE12.ASM** stub now models what the candidate 03 stub ignored:
  * the INT 33h hide counter (functions 1 and 2), and fails if the pointer is hidden at any idle poll;
  * function 5 press counts, answered only at the idle site;
  * fast clicks (press and release between two polls) and held buttons.
* **tests/INTER12.ASM** with **tests/checkinter12.py** (new):

  | Journey | Checks |
  |---|---|
  | J1 | Gate W1/W2/Bias/cap typed, cap 200 rejected, Backspace, applied, Step continues from the typed model (W1 −4, 2 mistakes, hand trace). 20 idle-point frames: draft and caret visible after every key, active field cyan, range message, no stale message, applied values, step result |
  | J2 | Esc during digit training at epoch 3 → `dEpoch` 2, partial model, "Stopped" message, control returns without Enter |
  | J3 | C and Enter typed during digit training are discarded (canvas kept, no prediction); T, T retrain and return |
  | J4 | XOR, Esc after epoch 10 → valid paused model with 10 history points; Step continues to 11 |
  | J5 | Training to cap 100 terminates and returns by itself |
  | J6 | 2D X/Y: −7,5 committed; Esc cancels; 9 rejected |
  | J7 | Gate editor: Esc leaves the model unchanged; empty field refused |
  | J8 | Digit weights: key 7 selects neuron 7 |
  | Partial vs full | In 8 states (gate trained, cap error, XOR, 2D error and commit, digit trained message, error line, cleared), the no-clear interaction redraw is byte-identical to a full repaint, so nothing stale survives |
* **tests/PERF12.ASM** (diagnostic): repaint and training time per screen.
* **tests/P12TEST.ASM** editor section rewritten for the visible-draft editor (draft '-8' shown, Tab, Enter, 9 and 34 rejected, Esc, empty, zero).

## Do the new tests detect the original defects?

Each defect was reintroduced into a copy of the repaired source and INTER12 re-run (harness: scratch `intmut.py`, results below copied from its output):

| Mutation | Original defect it recreates | Result |
|---|---|---|
| M1 | Cap value drawn without clearing | **Detected** by the host: K16 cap box still cyan after the editor closed |
| M2 | Esc ignored during training (no cancel) | **Detected** by the guest, exit code 7 (J2) |
| M3 | Draft not drawn while typing (the X/Y defect) | **Detected** by the host: K02–K15 draft and caret missing |
| M4 | Keys typed during training replayed (no discard, no flush) | **Detected** by the guest, exit code 9 (J3: canvas cleared by the replayed C) |
| M5 | Step re-initialises typed parameters | **Detected** by the guest, exit code 5, and by the host: K17 W1 not −4 |

## Limits that remain

* **Injected keys are not physical usability.** KEYFEED and the MOUSE12 stub replace the BIOS and the mouse driver. They show that the program behaves correctly *given* those events. They cannot show:
  * that a physical keyboard and mouse produce them;
  * how held keys and auto-repeat behave on the real keyboard (port 60h reflects the real keyboard, so hold detection is not exercised by the harness);
  * that the screen looks stable to a person.
* **Desktop automation is not physical either.** Live checks of the repaired build used synthetic host keyboard and mouse events into DOSBox (DEFECT_ANALYSIS.md). They are closer to physical use, but still synthetic: 0 ms synthetic clicks are dropped by DOSBox/SDL, while 40 ms clicks work.
* The physical checklist (MANUAL_ACCEPTANCE_CHECKLIST.md) remains the release gate.
