# Build, run and verify — technical reference

The README is the project overview. This document has the detailed build, run and verification instructions.

## 1. Project layout

| Path | Contents |
|---|---|
| `src/main.asm` | Entry point (`.8086`, `.model small`, `.stack 400h`) |
| `src/*.INC`, `src/*.inc` | The 58 include files TASM pulls in; all must stay in the same folder as `main.asm` |
| `bin/NEURO86.EXE` | Verified build of `src/` |
| `dosbox/NEURO86.CONF` | DOSBox Staging display settings (sharp 640×480, exact palette) |
| `tests/` | Automated verification only; not needed to build or run the program |

The program needs no data files: the gate truth tables, the 2D points and the digit dataset are assembled into the executable. At run time it creates `MODEL.DAT` / `MODEL.BAK` (saved gate model) in the current folder.

## 2. Manual build and run in DOSBox (no scripts)

With the project at `D:\Neuro86` and TASM 4.1 / TLINK 7.1 in `C:\TASM\BIN`:

**Step 1: start DOSBox with the candidate 05 settings** (PowerShell, Command Prompt or Win+R):

```
"C:\Program Files\DOSBox Staging\dosbox.exe" -noprimaryconf -nolocalconf -conf D:\Neuro86\dosbox\NEURO86.CONF
```

* `-conf` loads `dosbox/NEURO86.CONF`: OpenGL with the sharp shader, exact palette (no CRT emulation), `machine = svga_paradise`, `cpu_cycles = 20000`, `mouse_capture = seamless`.
* `-noprimaryconf -nolocalconf` ignore your personal `dosbox-staging.conf` and any `dosbox.conf` in the current folder. This is exactly how the former launcher started DOSBox.
* Without this command, DOSBox Staging's defaults apply (on a default install: 3000 cycles, CRT shader and colour profile, `svga_s3`, mouse captured only after a click). The program then runs about 6.7 times slower, looks blurred with shifted colours, and ignores the first mouse click.

**Step 2: build and run** — in the DOSBox window, type:

```
mount c D:\Neuro86
mount t C:\TASM\BIN
c:
cd \src
t:\tasm main.asm
t:\tlink main.obj,neuro86.exe
NEURO86 Y
```

* `t:\tasm main.asm` writes `MAIN.OBJ`; TASM should report `Error messages: None`, `Warning messages: None`.
* `t:\tlink main.obj,neuro86.exe` writes `NEURO86.EXE` and `MAIN.MAP`. These build outputs are git-ignored.
* The result is byte-identical to `bin\NEURO86.EXE`, SHA-256 `5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9`.
* **The argument letter must be an upper-case `Y`.** `NEURO86` with no argument, or `NEURO86 y`, is not the candidate 05 interface: it opens the historical 320×200 (Mode 13h) dashboard ("NEURAL COMPUTING LAB" with six lettered cards). The program compares the command line byte for byte (`main.asm`, `cmp word ptr ds:[81h],5920h` = " Y").
* `NEURO86 Z` runs the built-in Mode 12h self-test and returns to the prompt (errorlevel 0 = pass).
* To run the prebuilt copy instead: `cd \bin`, then `NEURO86 Y`.
* All verification used DOSBox Staging 0.83.0 with `dosbox/NEURO86.CONF`. Other DOSBox versions or settings have not been tested.
* The DOS path must not contain spaces. If the project is elsewhere, change only the first `mount` line.

## 3. Controls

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

Full control list: [CONTROLS.md](CONTROLS.md).

## 4. Other command-line modes

| Command | What it opens |
|---|---|
| `NEURO86 Y` | The 640×480 (VGA mode 12h) interface — the application |
| `NEURO86` (no argument) | The historical 320×200 (VGA mode 13h) dashboard, table below |
| `NEURO86 D` | The original text-mode terminal interface |
| `NEURO86 T`, `V`, `G`, `S`, `Q`, `Z`, `X` | Self-test and scripted-regression entries for the verification suite, not user modes |

* The Mode 13h dashboard is part of the same executable and is kept unchanged so that the verified executable stays valid. From `NEURO86 Y` the interface never hands over to it.
* V, G and Q write diagnostic `*.RAW` framebuffer captures to the current folder. They create new files and never overwrite.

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

## 5. Automated verification

Run PowerShell from the project root, with a new, empty staging directory under `build\` for each run. Requirements: TASM/TLINK in `C:\TASM\BIN`, DOSBox Staging in `C:\Program Files\DOSBox Staging`, and Python.

```powershell
.\tests\stagemodern.ps1 build\reg01
.\tests\runmodern.ps1 build\reg01
.\tests\verifymodern.ps1 build\reg01
python tests\stackcheck.py src\main.asm src
.\tests\stagestack.ps1 build\stk01
.\tests\runmodern.ps1 build\stk01
python tests\checkstack.py build\stk01
```

* **Regression.** The stage copies `src/`, `tests/build.bat` and the guest harnesses, DOSBox assembles and runs everything inside the guest, and `verifymodern.ps1` checks the logs, framebuffer captures and model files against `tests/expected/` and independent Python references.
* **Stack.** `stackcheck.py` is the static worst-case stack proof. The stack stage repeats the regression with a test-only watermark build (`/dSTACKPROBE`); the release build never defines it.
* `tests\runone.ps1` runs a single guest harness for diagnosis.

## 6. Reports

| Topic | Where |
|---|---|
| Progress log | docs/PROGRESS.md, docs/GRAPHICS_PROGRESS.md |
| Current acceptance audit | docs/verification/ACCEPTANCE_AUDIT_CURRENT.md |
| Candidate 05 visual review, security, stack and performance | docs/verification/ |
| Screenshots (framebuffer and DOSBox window) | docs/screenshots/ |
| Manual (physical) acceptance checklist | MANUAL_ACCEPTANCE_CHECKLIST.md |
| Known limitations | KNOWN_LIMITATIONS.md |

Per-candidate evidence of earlier releases (logs, captures, packages, audits) is preserved in the Git history and is no longer in the working tree.
