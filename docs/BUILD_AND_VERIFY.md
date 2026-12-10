# Build, run and verify — technical reference

This document holds the detailed operating and verification instructions that were formerly in the README. The README is now the project overview.

## 1. Packaged launcher (official entry point)

The supported way to run Neuro86 is the packaged launcher:
1. Extract the academic package to a writable folder.
2. Install DOSBox Staging 0.83.0, the tested version.
3. Double-click `RUN_NEURO86.bat`.

What the launcher does:
* It mounts `dist` as D: and runs `RUNAPP.BAT`, which starts `NEURO86 Y`, the Mode 12h dashboard.
* If DOSBox is not in its default location, set `DOSBOX_EXE`.
* It needs `dist` beside it. The copies in the repository root and in `modern/` are templates and report "distribution is missing".

Its sources are:
* `modern/RUN_NEURO86.bat`, `modern/RUNAPP.BAT` and `modern/NEURO86.CONF`;
* packaging script `tests/makepackage.ps1`.

**Mode 12h controls**

| Where | Action | Controls |
|---|---|---|
| Everywhere | Open a card | Arrows and Enter, or a mouse click |
| Everywhere | Go back | Esc |
| Gate Lab | Edit W1, W2, Bias (−999..999) or the epoch cap (1..100) | E, or click a value |
| Editors | Next field / apply / cancel | Tab / Enter / Esc |
| 2D classifier | Edit the test point (−8..8) | E, or click X or Y |
| During training | Stop after the current epoch | Esc; other keys are ignored |

In Gate Lab, Train and Step continue from the typed values.

Full control list: evidence/repair04/CONTROL_INVENTORY.md.

**From a DOS prompt** in the folder that holds NEURO86.EXE, `NEURO86 Y` opens the same Mode 12h interface. The argument letter must be upper case: `NEURO86 y` is not recognised and opens the legacy dashboard.

## 2. Manual build with TASM (no scripts)

Inside DOSBox, with `C:\TASM\BIN` holding TASM 4.1 and TLINK 7.1:

```
mount c D:\path\to\Neuro86-repo\modern\src
mount t C:\TASM\BIN
c:
t:\tasm /la main.asm
t:\tlink /m main.obj,neuro86.exe,main.map
NEURO86 Y
```

* The DOS path must not contain spaces.
* Building inside `modern\src` writes `MAIN.OBJ`, `MAIN.LST` and `MAIN.MAP` there. These are git-ignored, but you can copy the folder elsewhere first.
* A clean build gives NEURO86.EXE SHA-256 `5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9` (candidate 05).

`tests/consolidate.py modern/src NEURO86.ASM` writes the single-file edition used for the academic submission, and assembles to the same executable.

## 3. Direct executable (legacy behaviour)

| Command | What it opens |
|---|---|
| `NEURO86` (no argument) | The historical 320×200 (VGA mode 13h) dashboard, table below |
| `NEURO86 D` | The original text-mode terminal interface |
| `NEURO86 T`, `V`, `G`, `S`, `Q`, `Z`, `X` | Self-test and scripted-regression entries for the verification suite, not user modes |

* **The Mode 13h dashboard** is kept unchanged so that the verified executable and earlier releases stay valid. It has the same learners and model file. With the official launcher, the Mode 12h interface never hands over to it: unknown keys are ignored, and every mouse target is handled inside Mode 12h.
* **V, G and Q** write diagnostic `*.RAW` framebuffer captures to the current folder. They create new files and never overwrite.
* **The root `RUN_NEURO86.bat`** with `packaging/` is the launcher of the earlier Mode 13h release. It runs the bare executable from a `dist` folder beside it and is kept for that release only.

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

* **Leaving screens:** Esc returns to the dashboard. From the dashboard, Esc then Enter exits and restores the entry video mode.
* **Input:** a DOS mouse driver enables clicking dashboard cards and drawing cells. Every operation also has keyboard controls.

**Model storage:**
* Gate models are saved in MODEL.DAT, with MODEL.BAK as a recoverable backup. The temporary file is created exclusively.
* Loading restores the parameters and the convergence status.

**Data behind the screens:**
* The learning curves and update inspector use live training history.
* The digit dataset uses synthetic variations of ten 5×7 glyphs; its held-out accuracy applies to this fixture.

## 4. Automated build and verification

Use PowerShell from the project root, with a new, empty staging directory for each command. The tools are:
* TASM 4.1 and TLINK 7.1.30.1 in `C:\TASM\BIN`;
* DOSBox Staging in `C:\Program Files\DOSBox Staging`;
* Python, for host fixture and verification scripts.

Legacy Mode 13h suite:

```powershell
.\tests\stage.ps1 build\my-graphics-test
.\tests\run.ps1 build\my-graphics-test
.\tests\verify.ps1 build\my-graphics-test
```

Mode 12h (current) suite, with stack proofs:

```powershell
.\tests\stagemodern.ps1 build\my-modern-test
.\tests\runmodern.ps1 build\my-modern-test
.\tests\verifymodern.ps1 build\my-modern-test
python tests\stackcheck.py modern\src\main.asm modern\src
.\tests\stagestack.ps1 build\my-stack-test
.\tests\runmodern.ps1 build\my-stack-test
python tests\checkstack.py build\my-stack-test
```

* **Stack.** `stackcheck.py` is the static worst-case stack proof. The stack stage repeats the whole regression with a test-only stack watermark build (`/dSTACKPROBE`).
* **Packaging.** A package candidate is assembled from a verified stage with `tests\makepackage.ps1`. It is then checked after extraction with `tests\packageqa.ps1`; pass `-KeysCom <stage>\EXITKEYS.COM` to compile the test proxy from `tests\qaproxy.cs`.
* **Release consistency.** `tests\checkrelease.py` checks that the two clean stages, the package, the ZIP and the reports agree.

**What a stage contains:**
* the executable, listing, map and DOS logs;
* actual VGA framebuffer captures.

**What the regression runs:**
* explicit diagnostic entry points for the original acceptance suite;
* a graphical keyboard sequence through the application dispatcher;
* a separate start of the no-argument executable.

## 5. Evidence and acceptance

| Topic | Where |
|---|---|
| Progress log | docs/PROGRESS.md, docs/GRAPHICS_PROGRESS.md |
| Current acceptance audit | evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md |
| Candidate 05 visual review, screenshots, stack, security and performance | evidence/visual05/ |
| Candidate 04 defect analysis and repairs | evidence/repair04/ |
| Manual (physical) acceptance checklist | MANUAL_ACCEPTANCE_CHECKLIST.md |
| Known limitations | KNOWN_LIMITATIONS.md |
