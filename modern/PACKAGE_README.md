# Neuro86 academic candidate — pending manual acceptance

Requires Windows and an externally installed DOSBox Staging 0.83.0 (the version tested). Install DOSBox Staging separately using your institution's approved source; no emulator is included. Double-click RUN_NEURO86.bat. It locates the standard Program Files installation or dosbox.exe on PATH. To use another location, set DOSBOX_EXE to the full path of its dosbox.exe before running the launcher. The executable, configuration and guest batch are in dist; source and specifications are included. The launcher mounts the distribution as virtual D:, independent of the host drive.

The launcher selects the experimental 640x480 interface using NEURO86 Y. Physical keyboard, mouse, visible scaling, final visual acceptance and unmodified package interaction are not yet verified. This candidate must not be represented as an accepted final release. Existing models are written to the dist directory; use a writable extracted folder.

Dashboard: arrows select, Enter opens, G gate, P 2D, D digit, T analytics, H heatmap, I inspector, F storage, ? help. Esc backs out; Esc then Enter confirms exit. Digit studio: T trains, arrows and Space draw, Enter predicts, C clears, W shows weights. Gate: Enter trains, S steps, R resets, V shows truth table, +/- changes cap. 2D: Enter trains, E edits signed coordinates, Tab changes field, Enter commits, Esc cancels. Storage S/L require confirmation.

This is an educational single-layer perceptron: XOR is not linearly separable and the synthetic digit dataset does not establish handwriting accuracy. See docs and evidence for qualifications.

Candidate 02 changes: 1 KiB stack (statically proven application use is 96 bytes; see evidence/STACK_ANALYSIS.md), and gate, inspector and digit scores display the full signed 32-bit value (see evidence/GRAPHICS_CALLER_AUDIT.md). MANIFEST.SHA256 lists every packaged file. Automated evidence uses BIOS-queued keys and a scripted test mouse driver; it is not physical input or display verification.
