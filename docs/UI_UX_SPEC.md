# UI/UX
MVP 80x25 text screen: title, numbered menu, prompts, training table, prediction, errors, save/load status. Keyboard only, Esc back, clear instructions, no color-only meaning. Release VGA mode 13h 320x200: home, training chart, 2D plot, digit grid, inspector. Use BIOS INT 10h and A000h video memory; clip coordinates 0..319/0..199. Arrow keys move grid cursor, Space toggles pixel, Enter predicts, C clears, Esc returns. Display predicted digit, raw score, tie warning and model status. Show actual metrics only. Restore mode 03h on exit/error. Text fallback remains usable. Graphs use measured values and labeled axes. Mouse optional.

## Graphical upgrade

320x200 dashboard links to gate controls, chart, update inspector, decision plot, digit studio, heatmap and model storage. Esc returns home. Confirm disk actions and exit; keyboard controls are always available.
