# Architecture
Proposed files: src/main.asm (entry/menu), ui.asm (text/input), math.asm (signed arithmetic), perceptron.asm (training/inference), datasets.asm (gate and generated fixtures), modelio.asm (persistence), digits.asm, graphics.asm, selftest.asm. Agent may consolidate modules if TASM linking requires it; record decision. Small model, initialize DS and stack; explicit procedure ABI: document inputs/outputs, clobbered registers and flags, preserve DS/ES and stack balance unless specified. Use 32-bit signed accumulators represented by word pairs (ADD/ADC), IMUL produces DX:AX; signed comparison high word then unsigned low word. Bounds-check indices before address calculation. Data flow UI -> validation -> dataset/model -> train/predict -> metrics -> UI; file I/O isolated. No OS beyond DOS/BIOS services. Keep segment sizes below 64 KiB and verify map/listing.

## Graphical upgrade

Graphical session owns mode restoration and input dispatch. Reuse pixel, vtext, vnum, grid_key and the existing learner and staged file routines. Suppress DOS reporting while the graphics session is active.

## Final visual release

Follow VISUAL_PRD.md, VISUAL_ACCEPTANCE.md and VISUAL_PROGRESS.md for the expanded requirements and task dependencies. Historical gates remain binding.
