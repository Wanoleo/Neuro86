# Component library

Shared assembly components must provide surface clearing without mode resets, borders, cards, key tiles, focused and disabled states, text, buttons, numeric fields, plots, status and dialogs. Palette is owned by the graphical session. Diagnostic rendering retains its original palette. Pixel clipping stays at 0..319, 0..199. Foreground text rendering preserves backgrounds. Rendering and hit testing must use the same card coordinates.
