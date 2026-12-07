# Security and safety
Offline single-user threat surface: keyboard, local files, malformed data, memory corruption, runaway loops. Validate all lengths, indices, labels, feature ranges and epoch limits; bounded input buffer, reject overlong input and drain remainder. Check signed overflow before storing updates; use widened arithmetic. Check DOS carry flag and byte counts for every open/read/write/close; close handles on all paths. Load into temporary buffer, validate completely before replacing active model. Fixed filenames only, no user paths or shell execution. Save via temporary file and recoverable backup; never overwrite unrelated files. No secrets or personal data. No privilege changes. Validate stack balance, segment bounds and VGA offsets. Fail closed with actionable error and restore UI. DOS has no process isolation; do not run untrusted binaries or mount sensitive host directories.

## Graphical upgrade

Bound cursor positions, screen keys, gate IDs and epoch settings. Require explicit save/load confirmation and preserve the active model on failed load. Restore entry video mode.

## Final visual release

Follow VISUAL_PRD.md, VISUAL_ACCEPTANCE.md and VISUAL_PROGRESS.md for the expanded requirements and task dependencies. Historical gates remain binding.

Paused gate files use the D09 version 2 format documented in DECISIONS.md. Read at most 23 bytes, require the exact version-specific length, validate the epoch limit and checksum before publishing the staged state, and retain version 1 compatibility. A checksum is not authentication.
