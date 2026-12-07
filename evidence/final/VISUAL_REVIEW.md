# Screenshot review against the reference designs — 2026-12-08

Captures: actual VGA framebuffers from build/releasecheck06 (executable 0796EB3E…ADF64), decoded with the stage palette. Copies are in evidence/final/screens/ (16 images: dashboard and focus change, gate lab, truth table, inspector empty and populated, 2D plot and test table, digit studio, weights and training progress, analytics, confusion matrix, model manager normal and after a malformed load, help). References: design/references/overview-modern.png, gate-modern.png, digit-modern.png, dashboard.png.

This is the author's review of the captures. It is not the human A24 review and does not replace looking at the live display. No redesign was started and the executable is unchanged.

## Defects found (cosmetic; none affects correctness or the automated checks)

| Id | Screens | Defect | Severity |
|---|---|---|---|
| V1 | all | The custom font has no descender row. Lowercase **p** is drawn like a small capital P ("ExPlore", "OPen module", "CPU uPdate") and **g** like a 9 ("learnin9", "Di9it"). Words stay recognisable, but this is the most visible deviation from the references | cosmetic / legibility |
| V2 | confusion_matrix.png | Row labels 0–9 sit about 6 px above their cell rows (each label is visibly higher than the numbers in its row); column labels are aligned | cosmetic |
| V3 | gate lab, truth table, 2D plot/table, digit studio/weights vs analytics, heatmap, inspector, model manager, help | The header back hint is spelled "ESC Back" on some screens and "Esc Back" on others | cosmetic |
| V4 | truth_table.png | A wrong prediction (paused OR model, row 0 0: target 0, prediction 1) uses the same colour as correct rows, so the error is not highlighted | minor usability |
| V5 | inspector_empty.png | With no update trace, two of the three panels are completely blank and only the first says "No update trace available." | minor |
| V6 | inspector.png | In "Parameter update", the W1/W2/Bias labels sit inline to the left of the values instead of above their columns | minor layout |

Checked and **not** defects: the apparent mark after "Intel 8086" in a contact-sheet thumbnail is a downscaling artefact (the two dashboard frames are pixel-identical in that region). In digit_studio.png the hand-drawn 4 (a different shape from the fixture glyph) is predicted as 5 with scores matching the independent reference. That is the expected behaviour of the synthetic-data perceptron (README: no handwriting claim), not a rendering fault. It is a poor choice of screenshot for demonstrating recognition.

## Documented deviations from the references (intentional, as recorded in VISUAL_COMPARISON_REPORT.md)

640×480 16-colour mode with a compact bitmap font instead of anti-aliased proportional type. No bold display weight and no breadcrumb ("/ Gate laboratory"). The selected sidebar item is a filled bar without the reference's left accent stripe. A persistent sidebar and a footer of key hints appear on every module screen. Gate nodes are rectangles labelled SUM rather than circles with Σ. Result tiles use one numeral size. Shortened labels ("Gate lab", "2D classifier", "Learning curves").

## Recommendation

Do not change the executable for V1–V6 before submission. Each is cosmetic, and fixing any of them would invalidate exact-frame verifiers and require a full re-verification. List them as known visual deviations (KNOWN_LIMITATIONS.md) and give them to the human A24 reviewer, who decides whether any must be fixed.
