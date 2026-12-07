# Acceptance gates
A01 clean TASM/TLINK build and DOS execution; A02 all four separable gates converge within 100 epochs and predict all four rows correctly; A03 XOR reaches cap without false convergence; A04 epoch trace equals independent reference; A05 invalid inputs rejected; A06 save/load round-trip and corrupt load preserves current model; A07 inspect and exit correctly; A08 arithmetic overflow and bounds tests pass. MVP requires A01–08. A09 2D fixture predictions match reference; A10 digit split is disjoint and balanced, ten models train, held-out metrics and confusion matrix reported; A11 digit predictions/scores match reference, blank and ties handled; A12 VGA navigation, plots, grid, clipping and exit verified; A13 inspector shows actual intermediate values; A14 full regression and clean build from documented instructions. Release requires A01–14. Digit accuracy target 80% on synthetic held-out data is aspirational, not a pass guarantee; report shortfall and do not claim robust OCR. Manual visual evidence pending means release not verified.

## Graphical upgrade

A15 default VGA dashboard and original mode restoration; A16 graphical gate training, status, accuracy, prediction, weights, bias and epoch plot; A17 graphical decision boundary, digit drawing and colour-coded confusion matrix; A18 graphical model operations, confirmation and errors; A19 complete graphics-only workflow with reviewed VGA captures and passing A01-A14.

## Final visual release

Follow VISUAL_PRD.md, VISUAL_ACCEPTANCE.md and VISUAL_PROGRESS.md for the expanded requirements and task dependencies. Historical gates remain binding.
