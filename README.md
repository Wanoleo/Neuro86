# Neuro86

Neuro86 is an offline graphical machine learning laboratory written in Intel 8086 assembly. Its official interface is the 640×480 (VGA mode 12h) workstation, with keyboard and mouse control. DOS and BIOS services provide the display and input; the learners and model files run entirely inside DOSBox.

## Launch (official entry point)

The supported way to run Neuro86 is the packaged launcher. Extract the academic package to a writable folder, install DOSBox Staging 0.83.0 (the tested version), and double-click `RUN_NEURO86.bat`. The launcher mounts `dist` as D: and runs `RUNAPP.BAT`, which starts `NEURO86 Y`: the Mode 12h dashboard. Set `DOSBOX_EXE` if DOSBox is not in its default location. Source of the packaged launcher: `modern/RUN_NEURO86.bat`, `modern/RUNAPP.BAT`, `modern/NEURO86.CONF`; packaging script `tests/makepackage.ps1`.

Using the Mode 12h interface: arrows and Enter, or a mouse click, open a card; Esc goes back. In Gate Lab, press E or click a value to type W1, W2, Bias (−999..999) or the epoch cap (1..100). Tab moves between fields, Enter applies and Esc cancels; Train and Step then continue from the typed values. In the 2D classifier, E or a click on X/Y edits the test point (−8..8). While training runs, Esc stops it after the current epoch, and other keys are ignored. Full control list: evidence/repair04/CONTROL_INVENTORY.md.

From a DOS prompt in the folder that holds NEURO86.EXE, `NEURO86 Y` opens the same Mode 12h interface. The argument letter must be upper case: `NEURO86 y` is not recognised and opens the legacy dashboard.

### Direct executable (legacy behaviour)

Running `NEURO86` **without an argument** opens the historical 320×200 (VGA mode 13h) dashboard described in the table below. This is retained unchanged so that the verified executable and earlier releases stay valid. It has the same learners and model file. With the official launcher the Mode 12h interface never hands over to this legacy interface: unknown keys are ignored and every mouse target is handled inside Mode 12h. `NEURO86 D` opens the original text-mode terminal interface. The other single-letter arguments (T, V, G, S, Q, Z, X) are self-test and scripted-regression entries for the verification suite, not user modes. V, G and Q write diagnostic `*.RAW` framebuffer captures to the current folder (create-new, never overwriting).

The root `RUN_NEURO86.bat` with `packaging/` is the launcher of the earlier Mode 13h release. It runs the bare executable from a `dist` folder beside it and is kept for that release only.

Legacy Mode 13h dashboard keys (bare executable):

| Dashboard key | Workflow |
|---|---|
| G | Select a gate with Left/Right, adjust the epoch cap with −/+, and press Enter to train. Toggle inputs with 1 and 2 to see the prediction. The panel shows the active model, epoch, accuracy, weights and bias. |
| T | Inspect the last gate training run's online mistakes and post-epoch accuracy. |
| I | Examine the last gate update, including its score components and parameter changes. |
| P | Train the signed 2D fixture and plot its learned decision boundary. Press V for held-out coordinates, labels, scores and predictions. |
| D | Press R to train the ten digit neurons. Draw with arrows and Space, predict with Enter and clear with C. W shows the 35 weights and bias of a neuron; digits 0–9 select the neuron. |
| H | View held-out accuracy and the confusion matrix. Rows are actual classes, columns are predicted classes, and each cell includes its count. |
| F | Press S to save or L to load the active gate model. Enter confirms the operation. |

Esc returns to the dashboard. From the dashboard, Esc then Enter exits and restores the entry video mode. A DOS mouse driver enables clicking dashboard cards and drawing cells. All operations have keyboard controls. The terminal interface is available with `NEURO86 D` at the DOS prompt.

Gate persistence uses MODEL.DAT with a recoverable MODEL.BAK and exclusive temporary file creation. Loading restores parameters and convergence status. The learning curves and update inspector use live training history. The digit dataset uses synthetic variations of ten 5×7 glyphs; its held-out accuracy applies to this fixture.

## Build and verify

Use PowerShell from the project root with a new, empty staging directory. The local tools are TASM 4.1 and TLINK 7.1.30.1 in C:\TASM\BIN and DOSBox Staging in C:\Program Files\DOSBox Staging. Python is used for host fixture and verification scripts.

```powershell
.\tests\stage.ps1 build\my-graphics-test
.\tests\run.ps1 build\my-graphics-test
.\tests\verify.ps1 build\my-graphics-test
```

The 640×480 (Mode 12h) candidate uses the same pattern with its own scripts; each command needs a new, empty stage directory:

```powershell
.\tests\stagemodern.ps1 build\my-modern-test
.\tests\runmodern.ps1 build\my-modern-test
.\tests\verifymodern.ps1 build\my-modern-test
python tests\stackcheck.py modern\src\main.asm modern\src
.\tests\stagestack.ps1 build\my-stack-test
.\tests\runmodern.ps1 build\my-stack-test
python tests\checkstack.py build\my-stack-test
```

`stackcheck.py` is the static worst-case stack proof; the stack stage repeats the whole regression with a test-only stack watermark build (`/dSTACKPROBE`). A package candidate is assembled from a verified stage with `tests\makepackage.ps1` and checked after extraction with `tests\packageqa.ps1` (pass `-KeysCom <stage>\EXITKEYS.COM` to compile the test proxy from `tests\qaproxy.cs`).

The stage contains the executable, listing, map, DOS logs and actual VGA framebuffer captures. The regression uses explicit diagnostic entry points for the original acceptance suite, runs a graphical keyboard sequence through the application dispatcher, and separately starts the no-argument executable. See docs/PROGRESS.md for the versioned evidence.
