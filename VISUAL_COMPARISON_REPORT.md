> **Current modernization status (2026-12-04):** The material below records earlier candidates and must not be read as acceptance of the Mode 12h candidate. The current candidate and outstanding physical-input, visual, journey, launcher and release gates are tracked in [docs/GRAPHICS_PROGRESS.md](docs/GRAPHICS_PROGRESS.md). No modernized release has been promoted.

# Visual comparison checkpoint

Reference: design/references/dashboard.png. Actual: evidence/visual/UI00.png from build/visual02's real VGA framebuffer.

Verified visually: navy background/surfaces, muted text, cyan selected border, six two-column cards in reference order, key tiles, title/status, and footer. Font is an 8x8 bitmap enlarged with nearest-neighbor presentation scaling. Several labels are shortened to fit Mode 13h.

Unacceptable pending deviations: header lacks sufficient top padding; card text spacing is inconsistent with the reference; the focus interactions have not received a dedicated test. Remaining screens require their own theme review. A24/A27 remain pending.

## Mode 12h comparison in progress — 2026-12-04

References are design/references/overview-modern.png, gate-modern.png and digit-modern.png. The candidate's actual VGA frames include evidence/mode12/g12visual02.png, evidence/mode12/truthvisual01.png, build/modernall09/DG12CASE/previews/digit_studio.png, and evidence/mode12/analyticsaxis01/T.png. The dashboard, gate and digit screens use a shared dark shell, sidebar, compact custom bitmap font, panels and cyan focus colours. The 640x480 implementation uses simplified bitmap glyphs and compact diagrams; it is not a pixel-exact reproduction of the higher-resolution reference. The shown paused truth table deliberately displays the active model's prediction, including its error.

Review so far repaired the gate/digit/2D Back labels, digit progress spacing, digit Predict button crowding and missing analytics epoch axis. Actual invalid input and exit dialog captures are evidence/mode12/inputerror01.png and exitdialogshot01.png. Complete reference-versus-implementation review across every state, pressed and disabled states, live presentation scaling, keyboard focus, physical mouse and final acceptance remain open. The staged dialog capture included a test-only framebuffer save call; the images are not proof of physical interaction.
