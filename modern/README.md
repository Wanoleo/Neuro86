# Mode 12h modernization candidate

This directory is an isolated copy of the existing source plus the Mode 12h feasibility prototype. `src/` is currently byte-identical to the preserved Mode 13h candidate; no application screen has been migrated. `graphics12/` is an illustrative test program, not an integrated application, and its sample bars are not ML results. Do not distribute or promote this directory as a release. Track work and verification in docs/GRAPHICS_PROGRESS.md.

The copied src/ now includes C12DATA.INC, C12CODE.INC and C12DIAG.INC, plus a diagnostic Z route in main.asm. All original include modules still match the preserved source. Normal user-facing mode remains 13h; this is an integration checkpoint, not a release.

The copied src/ also compiles C12TDAT.INC and C12TEXT.INC; Z checks the text renderer. From candidate 05 the renderer uses the VGA BIOS 8x14 and 8x16 ROM fonts, copied at run time (no font file is shipped). build/modernint02 passes the original regression. The user-facing interface has not yet been migrated.

C12RDAT.INC and C12RECT.INC are also compiled into the copied source. Z checks clipped geometry; build/modernint03 passed the original regression. No redesigned screen is complete.

Opt-in `NEURO86 Y` now opens an intermediate 640×480 dashboard and hands module selections to the existing Mode 13h dispatcher. `NEURO86 X` is a BIOS-queued test entry only. build/modernint07 passes the original regression and handoff, but this is not a complete or releasable Mode 12h workflow. Mode 12h Gate Lab and remaining screens are not yet migrated.
