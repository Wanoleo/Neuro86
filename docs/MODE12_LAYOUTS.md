# 640×480 workstation layout — draft for implementation

The three supplied screenshots are design references, preserved at design/references/*-modern.png. Use 640×480, 16 VGA colours and flat fills; proposed coordinates below are pixel coordinates, inclusive left/top and exclusive right/bottom. No gradient or anti-aliasing is implied. Controls must remain connected to the actual engine; values in reference screenshots are examples only.

Shared shell: full-screen background (0,0)-(640,480); header (0,0)-(640,38); sidebar (0,38)-(128,456); status (0,456)-(640,480). Header contains brand at (12,10), breadcrumb at (150,10), status at right. Sidebar has eight 24-pixel navigation rows starting y=64, each with a selection border and shortcut. Main content uses x=144..624; minimum 8-pixel gutters. Keyboard focus and hit rectangles must use the same coordinates.

Dashboard: title (144,48), subtitle (144,72); three metric cards at x=144,306,468 y=96, each 150×48. Six module cards at x=144/388 and y=160/248/336, each 228×76; each contains a 32×32 icon at +12,+12, title at +52,+12, description below, open label at bottom left and shortcut badge at bottom right. Current/hovered/disabled states require separate specified colours and a non-colour focus indicator.

Gate Lab: title y=48; five 68×28 gate tabs x=144+76*n, y=78. Architecture panel (144,116)-(376,326), results panel (384,116)-(624,326); show actual X1/X2, weights, bias, score and activation in architecture, and epoch, accuracy, online mistakes and status in metric tiles. Buttons Train, Step, Reset and Truth table occupy x=144+120*n y=342 size 112×32. Input toggles and detailed truth table must remain accessible. Never substitute example metrics.

2D: plot panel (144,88)-(440,370), x/y axes and numeric ticks; data and decision boundary derived from trained weights. Parameter and signed-input panels (448,88)-(624,370), with score and prediction. Axis labels, training/test distinctions and error states must be visible.

Digit: canvas panel (144,88)-(352,376), 5×7 grid of 32×32 cells with 4-pixel gaps starting (158,106); result panel (360,88)-(624,154); ten-score signed horizontal chart (360,162)-(624,376) with zero axis. Four action buttons span (144,388)-(624,424). Raw scores remain signed values, not probabilities.

Analytics: chart panel (144,90)-(624,360), axis/ticks and legends; summary metrics below. Confusion matrix: 10×10 cells with actual/predicted headers and values, sample count, accuracy and synthetic notice. Inspector: aligned panels for inputs, products, sum, activation, error, and before/after parameters. Storage: active model/status and save/load controls, with confirmation and error dialogs. Help: grouped controls, module descriptions and limitations. Detailed coordinates and acceptance tests for these remaining screens must be completed before their implementation.

Typography evaluation: prototype currently contains a hand-coded 5×7 subset rendered at 2× scale. Compare native 5×7, 6×8, 8×8 and heading variants for complete required character sets and readability; no complete custom font is yet approved. Colours must be set and measured in the VGA DAC rather than inferred from the host preview's standard EGA palette.

## Detailed remaining screen coordinates and checks

All coordinates below use the shared shell and must leave the status bar at y=456..479 unobstructed. Body copy should target a compact custom font with a maximum 8-pixel character advance; final font selection is gated on native-resolution samples. Text bounds must be checked against each rectangle after the final font is selected.

Analytics: title (144,48); plot (152,92)-(492,342), with left axis x=178, baseline y=320, top y=112 and right x=476. Labels and ticks occupy x=144..176 and y=322..338. Legend (500,100)-(624,162), metrics (500,172)-(624,300), epoch range and status below y=352. Empty state occupies plot panel and must not present invented data.

Heatmap: title (144,48), axis labels at (144,80) and (208,80). Matrix cells 24×24, first at (208,104), ten columns and rows ending (448,344), each displaying its real count. Row labels x=184, column labels y=88. Legend (464,104)-(616,160), held-out accuracy and count (464,176)-(616,256), synthetic-data warning (464,272)-(616,320). Empty state replaces the matrix when no evaluation exists.

Inspector: title (144,48); input/features panel (144,88)-(296,196); weights and products (304,88)-(464,196); accumulated score and activation (472,88)-(624,196); target, prediction and error (144,204)-(376,300); before/after updates (384,204)-(624,332); explanation panel (144,340)-(624,424). Values must be last actual update data and unavailable states must remain explicit.

Model manager: title (144,48); current model/status panel (144,88)-(624,180); persistence paths and format/version panel (144,188)-(624,288); Save and Load buttons (144,304)-(304,340), (320,304)-(480,340); status/error panel (144,356)-(624,424). Dialog bounds (184,144)-(584,304), with message region (200,160)-(568,240) and confirm/cancel buttons below. Save/load must preserve v1/v2 behavior and keep staged validation.

Help: title (144,48); navigation shortcuts (144,88)-(376,232), mouse/help (384,88)-(624,232), module descriptions (144,240)-(376,424), limitations (384,240)-(624,424). All navigation must work without mouse. Long labels must wrap within their own panels, not clip.

Per-screen acceptance before coding: a table of all visible controls must identify its keyboard shortcut, exact half-open hit rectangle, state-dependent disabled/focus behavior and engine action. Tests must cover boundary positions, Esc/back, empty and failure states, and screenshots from actual VGA memory. Visual signoff also requires a complete custom typeface and consistent header/sidebar/status components. These are requirements, not evidence that the screens exist.
