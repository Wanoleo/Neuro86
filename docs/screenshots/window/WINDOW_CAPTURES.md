# Candidate 05 — window-scale captures (real DOSBox window)

Captured 2026-12-10 from a fresh extraction of build/academic-package-candidate-05.zip
("build/Window Captures 05", a path with spaces), started with the unmodified
RUN_NEURO86.bat. DOSBox Staging 0.83.0 at its default window size, OpenGL
output with the `sharp` shader (log: "Using shader 'interpolation/sharp'", no
colour profile). The window was not resized or maximised.

Each image is a screen capture of the DOSBox window region, including the title
bar and the DOS mouse pointer, taken by the desktop screen-capture tool, which
stores JPEG. JPEG compression adds slight artefacts that are not on screen; use
../native/ for pixel-exact frames.

The app was driven by real keyboard events to the window (keys only; the
capture tool's text-typing action uses Unicode injection that DOSBox does not
receive, so digits and minus were sent as individual key presses).

| File | State |
|---|---|
| 00_dashboard | start-up dashboard |
| 01_gate_and_trained | AND trained, converged, live diagram values |
| 02_gate_xor_capped | XOR trained to cap 100, 50 %, Capped |
| 03_gate_xor_truth_table | wrong predictions red and marked |
| 04_gate_editor_typing | W1 editor showing "-5_" while typing |
| 05_gate_range_error | cap 200 refused: "Out of range 1..100" |
| 06_2d_editor_typing | X editor showing "-7_" |
| 07_2d_point_committed | test point (-7,5), score -37, class 0 |
| 08_2d_test_table | held-out test table |
| 09_digit_drawn | trained digit model, vertical stroke drawn |
| 10_digit_predicted | prediction 1, signed score bars |
| 11_digit_weights | neuron 1 weights with colour key |
| 12_analytics | AND history on separate accuracy/mistake scales |
| 13_heatmap | confusion matrix with legend |
| 14_inspector | last update: before/after/change |
| 15_model_manager | storage panel |
| 16_save_dialog | save confirmation |
| 17_help | help cards |
| 18_exit_dialog | exit dialog; Enter then closed the app and wrote dist/EXIT.OK |

No text was clipped, overlapped or outside its panel in any of these states.
These captures are automation evidence only; they are not the user's visual
acceptance (MANUAL_ACCEPTANCE_CHECKLIST.md section 4).
