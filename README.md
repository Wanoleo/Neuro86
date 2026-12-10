# Neuro86 — a machine learning laboratory in Intel 8086 assembly

**Neuro86 trains, runs and visualises perceptron models in pure 8086 assembly, on a 640×480 VGA graphical workstation under DOS.**

No libraries, no floating point and no operating system beyond DOS and the BIOS. Every multiply, accumulate, weight update and pixel happens in hand-written 16-bit x86 code.

![Neuro86 dashboard](evidence/visual05/native/K00_dashboard_initial.png)

> **Status:** release candidate 05.
> * Automated verification passes, with the full regression run on two byte-identical clean builds.
> * Physical acceptance on real hardware (keyboard, mouse and display) is **pending**.
> * No stable v1.0.0 has been released.

---

## Why this project exists

Machine learning libraries hide what the processor actually does. Neuro86 was built as a **Computer Organization and Assembly Language (COAL)** project to make that visible. The perceptron rule, z = b + Σ wᵢ·xᵢ, is implemented with:
* `IMUL` for the products;
* `ADD`/`ADC` 32-bit accumulators held in `DX:AX`;
* sign tests for the activation;
* overflow-checked integer updates.

The user can watch every one of these steps on screen: train a model from zero, step it epoch by epoch, inspect the exact update the CPU performed, and see why XOR cannot be learned by a single neuron.

## Screenshots

These are real framebuffer captures of the running program, read from VGA memory by the guest itself, not mockups. Window-scale captures of the DOSBox window are in [evidence/visual05/window](evidence/visual05/window).

| Gate laboratory | 2D linear classifier |
|---|---|
| ![Gate lab](evidence/visual05/native/K08_gate_and_trained.png) | ![2D classifier](evidence/visual05/native/K42_2d_point_committed.png) |
| **Digit recognition studio** | **Learning analytics** |
| ![Digit studio](evidence/visual05/native/K60_digit_predicted.png) | ![Analytics](evidence/visual05/native/K66_analytics_trained.png) |
| **Confusion matrix** | **CPU update inspector** |
| ![Heatmap](evidence/visual05/native/K68_heatmap.png) | ![Inspector](evidence/visual05/native/K70_inspector_populated.png) |
| **XOR: not linearly separable** | **Parameter editor with validation** |
| ![XOR truth table](evidence/visual05/native/K32_xor_truth_table.png) | ![Range error](evidence/visual05/native/K20_cap_range_error.png) |

## Features

| Module | What it does |
|---|---|
| **Gate laboratory** | Trains a perceptron on AND, OR, NAND, NOR and XOR. A live diagram shows x1, x2, w1, w2, b, z and the step output y. Train to convergence, step one epoch, or type W1, W2, Bias and the epoch cap. The truth table marks wrong predictions. |
| **2D linear classifier** | Trains on signed coordinates (−8..8), plots the learned decision boundary, and classifies a point you type. Includes a held-out test table. |
| **Digit recognition studio** | Ten one-vs-rest perceptrons over a 5×7 binary canvas. Draw with keyboard or mouse; the result shows signed score bars, ties and the weights of each neuron. |
| **Learning analytics** | Accuracy and mistakes per epoch from the real training history, on separate scales. |
| **Confusion matrix** | Held-out digit evaluation, 10×10, with a colour legend. |
| **CPU update inspector** | The last online update: inputs, weighted parts, sum, prediction, error, and the before/after/change of every parameter. |
| **Model manager** | Saves and loads the gate model with a checksum, a backup copy and an exclusive temporary file. |

## Machine learning algorithms

All arithmetic is integer. Weights and bias are signed 16-bit values; scores are signed 32-bit.

* **Perceptron learning rule** (online, learning rate 1, fixed sample order, all weights start at zero):
  - score `z = b + Σ wᵢ·xᵢ`, accumulated in 32 bits with `IMUL` and `ADD/ADC` (`mac`);
  - prediction `ŷ = 1 if z ≥ 0 else 0`, decided from the sign bit (`activate`);
  - update `wᵢ += (y − ŷ)·xᵢ` and `b += (y − ŷ)`, with overflow detection: an overflow aborts training (`checked_add`, `jo`).
* **Convergence:** training stops at an epoch with zero mistakes, or at the epoch cap. XOR never claims convergence.
* **Multi-class digits:** ten one-vs-rest perceptrons with 35 binary features each. The class is the arg-max of the raw signed scores; equal top scores are reported as a tie, and blank input is rejected.
* **Evaluation:** post-epoch accuracy, held-out accuracy and a confusion matrix, computed without updating the model.

## Architecture

```mermaid
flowchart TB
    subgraph HW["DOS + BIOS (DOSBox or real PC)"]
        INT10["INT 10h video BIOS<br/>mode 12h, ROM fonts"]
        INT16["INT 16h keyboard"]
        INT33["INT 33h mouse"]
        INT21["INT 21h files"]
        VGA["VGA planar memory A000h<br/>ports 3C4h / 3CEh"]
    end
    subgraph APP["NEURO86.EXE — 8086 assembly, small model"]
        MAIN["main — command line, mode selection"]
        SHELL["Shell and input<br/>d12_run, ui_wait, editors"]
        MODS["Screens<br/>gate, 2D, digits, analytics,<br/>heatmap, inspector, manager, help"]
        R["Renderer C12<br/>text, rectangles, panels,<br/>buttons, numbers, palette"]
        ML["Learning engine<br/>score, train, activate, mac,<br/>digit_train, digit_predict, points"]
        IO["Model I/O<br/>save_model, load_model"]
    end
    MAIN --> SHELL --> MODS
    MODS --> R
    MODS --> ML
    MODS --> IO
    R --> VGA
    R --> INT10
    SHELL --> INT16
    SHELL --> INT33
    IO --> INT21
```

**Training workflow** (Gate laboratory):

```mermaid
flowchart LR
    A[Enter: train] --> B[Validate gate,<br/>cap, truth table]
    B --> C[Epoch: for each of 4 rows]
    C --> D["score: z = b + w1·x1 + w2·x2<br/>(32-bit DX:AX)"]
    D --> E["activate: ŷ = z ≥ 0"]
    E --> F{ŷ = target?}
    F -- no --> G["update w1, w2, b<br/>overflow-checked;<br/>record for inspector"]
    F -- yes --> H[next row]
    G --> H
    H --> I["epoch end: accuracy,<br/>history, progress, Esc check"]
    I --> J{0 mistakes<br/>or cap?}
    J -- no --> C
    J -- yes --> K[Model valid:<br/>redraw panels only]
```

**Rendering.** The program runs in VGA Mode 12h (640×480, 16 colours, 4 planes).
* **Fonts:** text uses the BIOS 8×14 and 8×16 ROM fonts. They are read once at start-up through INT 10h AX=1130h and drawn with planar writes, in five styles including bold headings and 2× metrics.
* **Redraws:** screens repaint only what changed.
* **VGA state:** VGA registers are saved and restored around every draw, so the DOS mouse pointer stays correct.

## Technology

| Role | Technology |
|---|---|
| **Application runtime** | **Intel 8086 assembly** (`.8086`, small memory model), 172 procedures |
| Assembler / linker | Borland Turbo Assembler 4.1, Turbo Link 7.1 |
| Platform | MS-DOS API (INT 21h), VGA BIOS (INT 10h), keyboard BIOS (INT 16h), mouse driver (INT 33h) |
| Emulator used for testing | DOSBox Staging 0.83.0 |
| Development and verification tools *(not runtime)* | Python (fixture generation, frame and stack checkers), PowerShell (build, staging, packaging), C# (a small test input proxy for package QA) |

**The application itself is 100 % 8086 assembly.**
* NEURO86.EXE is about 55 KB: 32 KB code, 22 KB data and a 1 KB stack.
* It has no runtime dependency on Python, PowerShell, C#, a C library or any other language.
* Those tools only build the program, generate test fixtures and check its output. Under `tests/`, `fixtures/` and `packaging/` they are marked as non-runtime for GitHub's language statistics.

## Build and run it yourself (DOSBox + TASM)

1. Install DOSBox Staging, and put TASM 4.1 and TLINK in a folder, for example `C:\TASM\BIN`.
2. Start DOSBox and type the commands below. Use a path without spaces.

```
mount c D:\path\to\Neuro86-repo\modern\src
mount t C:\TASM\BIN
c:
t:\tasm /la main.asm
t:\tlink /m main.obj,neuro86.exe,main.map
NEURO86 Y
```

* **`NEURO86 Y`** opens the 640×480 interface. The `Y` must be upper case.
* **Controls:** arrows and Enter (or the mouse) open a module, Esc goes back, and Esc then Enter on the dashboard exits.
* **Expected result:** the build gives exactly the verified executable, SHA-256 `5A857D5E…F1E77654CB9`.

For the one-click packaged launcher, all command-line modes, and the automated test suite, see **[docs/BUILD_AND_VERIFY.md](docs/BUILD_AND_VERIFY.md)**.

## Verified results (candidate 05)

| Check | Result |
|---|---|
| Full guest regression + host verification | **PASS** on two clean builds; executables byte-identical |
| Framebuffer checks | Text verified pixel by pixel against the ROM glyphs; incremental redraw proven identical to a full repaint in 8 interaction states |
| Learning engine | Gate, 2D and digit results match independent references (500 digit scores, 50 predictions, confusion matrix, decision boundary) |
| Static stack proof | Worst case 94 bytes; no unbalanced paths, recursion or indirect jumps |
| Runtime stack watermark | 48 processes, at most 110 of 1024 bytes |
| Security rules S1–S9 | **PASS**: 8086-only instructions, interrupt allowlist, carry-flag checks, fixed filenames, bounded reads, VGA-only port writes, no self-modifying code |
| File handling | 11 invalid loads and 3 failed saves leave the files and the active model unchanged; backup round trip |
| Package QA | Verified after extraction into a path with spaces; manifest of 109 files |

Evidence: [evidence/visual05](evidence/visual05) (screenshots, before/after comparisons, logs) and [evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md](evidence/mode12/ACCEPTANCE_AUDIT_CURRENT.md).

## Limitations

* **Not physically accepted yet.** Automated tests run in DOSBox. Behaviour with a physical keyboard, mouse and display has not been confirmed for candidate 04 or 05, and no stable v1.0.0 has been published. Candidate 03 failed physical acceptance, which led to the candidate 04 repairs.
* **Single-layer perceptrons only.** No hidden layers or backpropagation, so XOR is correctly reported as not learnable.
* **Synthetic data.** The digit model uses synthetic 5×7 patterns, not handwriting, and its accuracy applies to that fixture only. Scores are not probabilities.
* **Hardware font.** On real VGA hardware the font comes from the card's ROM, so glyph shapes may differ slightly; sizes and layout do not.
* **Display settings.** The sharp display configuration needs OpenGL in DOSBox Staging.

Full list: [KNOWN_LIMITATIONS.md](KNOWN_LIMITATIONS.md).

## Repository structure

```
modern/src/        Application source: main.asm + 58 include files (8086 assembly)
modern/            Launcher, DOSBox configuration, package README
src/               Earlier Mode 13h release source (kept for traceability)
tests/             Guest test programs (ASM) and host checkers (Python/PowerShell)
fixtures/          Digit dataset and its generator
packaging/         Launcher files of the earlier Mode 13h release
docs/              Requirements, ML and UI specifications, architecture, progress log
evidence/          Logs, framebuffer captures and audits for every release candidate
design/, prototype/  Design references and the Mode 12h prototype
```

## Academic project

* **Course:** Computer Organization and Assembly Language (COAL).
* **Aim:** demonstrate machine learning at the level of registers, flags, interrupts and video memory.
* **Specifications** are in `docs/`: [PRD](docs/PRD.md), [SRS](docs/SRS.md), [ML specification](docs/ML_SPEC.md), [architecture](docs/ARCHITECTURE.md) and [test plan](docs/TEST_PLAN.md).
* **Physical test:** the checklist is [MANUAL_ACCEPTANCE_CHECKLIST.md](MANUAL_ACCEPTANCE_CHECKLIST.md).
