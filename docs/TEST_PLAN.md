# Test plan
Create independent host reference perceptron and deterministic fixtures; compare per-epoch weights, mistakes, predictions against DOS self-test output. Test arithmetic signed extrema, overflow, activation at zero, invalid indices, input limits, model round-trip and malformed files. Gate truth tables exhaustive; XOR cap. 2D held-out predictions compared to reference. Digit split validation, all ten classes, raw score ties, blank input, confusion matrix totals. Test save failures, missing files, truncated/extra bytes, invalid checksum and unchanged active model. Test VGA clipping, navigation, mode restoration and actual screenshots. Regression suite runs after each task. Store logs under evidence/task-id; include command, tool version, exit status and expected vs actual. No fake screenshots. GUI checks manual if automation unavailable; mark pending rather than pass.

## Graphical upgrade

Use fresh DOSBox stages. Run A01-A14 through diagnostic and VGA test entries; exercise graphical routing, gate training, prediction, save/load/failure, plot, digit training, drawing, heatmap, cancellation and exit. Capture real VGA frames.

## Final visual release

Follow VISUAL_PRD.md, VISUAL_ACCEPTANCE.md and VISUAL_PROGRESS.md for the expanded requirements and task dependencies. Historical gates remain binding.

D09 adds a paused-model v2 round-trip/resume and malformed-v2 validation test while keeping every v1 regression. See VISUAL_PROGRESS.md for test-only DOS instrumentation, evidence and remaining graphical checks.
