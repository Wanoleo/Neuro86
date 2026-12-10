# Candidate 05 — typography and graphics quality repair

Branch `visual/candidate-05`, based on candidate 04 (`repair/candidate-04`, 586a275 (formerly a6b5592)).
The learning algorithms, file format and input handling are unchanged. Candidate 03 and candidate 04 are preserved.

The request referred to seven attached screenshots. They did not reach this session. The "before" evidence below is therefore candidate 04's own framebuffer, captured with the same scripted journey as candidate 05.

## 1. Where the distortion came from

The native 640×480 framebuffer (VGA plane captures) was compared with what DOSBox showed in its window.

| Layer | Finding | Effect |
|---|---|---|
| Glyphs | Custom 5×7, 6×8 and 8×8 fonts (C12FONT.INC) had no descender rows. Lowercase g, p, q, y and j sat on the baseline, which read as "Di9it", "uPdate" and "Learnin9". Some styles were stretched. | Unreadable or odd text in the native frame itself |
| Renderer | Pixel placement was exact: frame checkers matched every pixel. Clear rectangles and layouts were sized for 7–8-row glyphs. | Not a cause; layouts had to grow with the new type |
| Emulator | `output = texture` is SDL's bilinear backend. The window was 960×720, a non-integer 1.5× scale. DOSBox Staging also auto-applied a "P22 CRT" colour profile and 7800K colour temperature. | Blur, uneven pixels and shifted colours in the window only |

## 2. Changes

### Typeface
- The renderer now uses the VGA BIOS ROM fonts, 8×14 and 8×16. At first use it copies the printable range (32–126) once into the data segment, through INT 10h AX=1130h.
- No font data is stored in the source or the package. C12FONT.INC has been removed.
- These fonts have true ascenders and descenders, a fixed 8 px advance, and distinct shapes for 0/O, 1/I/l, 5/S, 8/B and 9/g.

| Style | Use | Font | Advance |
|---|---|---|---|
| 0, 1 | Body labels | 8×14 | 8 |
| 2 | Values | 8×16 | 8 |
| 3 | Metrics | 8×16 at a uniform 2× scale | 16 |
| 4 | Titles and panel headings | 8×16 bold (each row ORed with itself shifted one pixel) | 9 |

- The `y` coordinate is still the top of the capitals. Every style has a consistent baseline and line height.

**Font licensing.** The glyphs are read at run time from the machine's own VGA BIOS: DOSBox's built-in BIOS, or the card's ROM on real hardware. Nothing is redistributed. On a different VGA BIOS the glyph shapes may differ slightly. The metrics (8×14 and 8×16) are fixed by the VGA standard, so layouts do not change.

**Specimen.** `font_specimen.png` (tests/FONT12.ASM) shows every printable character in all five styles, plus:
- confusable pairs;
- signed values from −32768 to 32767, and 2147483647;
- operators;
- success, warning and error text.

The host check `tests/checkfont12.py` verifies two things:
- The glyphs: every glyph is non-empty and distinct; g, j, p, q and y descend while other lowercase letters do not; the confusable pairs differ.
- The specimen: every pixel matches a frame laid out independently from the harness's own call list.

### Display (modern/NEURO86.CONF)
- `output = opengl` with `shader = sharp`. The shader scales the native frame with square pixels and minimal blur, which keeps 4:3.
- `integer_scaling = off`, so the default window can be any size without uneven pixels.
- `image_adjustments = off`, `crt_color_profile = none` and `color_temperature = 6500`: the window shows the exact palette RGB.
- The DOSBox log confirms "Using shader 'interpolation/sharp'" and that no colour profile was applied.

### Palette (C12PDAT.INC, 6-bit VGA DAC = round(8-bit × 63 / 255))

| Role | Index | Target | DAC |
|---|---|---|---|
| Background | 0 | #0B1522 | 3,5,8 |
| Panel | 1 | #132638 | 5,9,14 |
| Border | 8 | #294052 | 10,16,20 |
| Accent | 11 | #22D3EE | 8,52,59 |
| Primary text | 15 | #F1F5F9 | 60,61,62 |
| Secondary text | 7 | #94A3B8 | 37,40,45 |
| Success | 10 | #4ADE80 | 18,55,32 |
| Warning | 14 | #FBBF24 | 62,47,9 |
| Error | 12 | #F87171 | 61,28,28 |

### Screens

**Shell**
- Bold brand and titles.
- Sidebar labels without numbers.
- One "Esc Back" control.
- Footers shortened so none is truncated (at most 61 characters).
- Buttons centre the 8×14 label and size the shortcut badge from the real 8 px advance.

**Gate lab**
- The perceptron diagram shows the actual x1, x2, w1, w2, b, z (weighted sum), step activation and y. A dash means no model; it never shows a blank.
- Four results tiles.
- The epoch cap is an editable field in the results panel.
- W1, W2 and Bias are editable boxes.
- Live inputs, z and prediction are shown.
- The XOR notice fits its panel.
- The truth table marks wrong rows in red with "wrong" (V4).

**2D classifier**
- Ticks every 4 units on both axes, and X/Y axis names.
- The legend is spaced on the 8 px grid.
- Labelled X (−8..8) and Y (−8..8) boxes.
- Edit hints and the range error fit the panel.
- Test-table headings are aligned with their columns.

**Digit studio**
- Empty cells are dark wells, filled cells are cyan, and the cursor is amber.
- Training status (model, epochs, converged, limit or stopped) has its own panel.
- A separate Prediction panel shows the digit or "Tie: no winner".
- Signed score bars sit about a zero axis: negative red, positive cyan, winner green, no winner colour on a tie.
- Values up to −2147483648 fit inside the panel.
- The weights view has a colour key.

**Analytics**
- Two charts share the epoch axis but have separate scales: accuracy 0..100 % with ticks at 0, 50 and 100, and mistakes 0..4 with a tick at every value.
- Points have markers.
- First and last epoch from the real history.
- Summary of epochs, final accuracy and status (amber unless converged).

**Heatmap**
- Row and column labels centred on the cells (V2).
- Counts centred.
- Monotone colour ramp with a "samples per cell" legend.

**Inspector**
- Before, After and Change rows under W1, W2 and Bias columns. A zero is shown as "0" (V6).
- The empty state explains every panel (V5).

**Model manager**
- Gate name with weights and bias.
- Status in amber unless converged.
- A Storage panel lists the model file, backup and formats.
- Notices are coloured green (saved or loaded), red (file error) or amber (guidance).

**Help**
- Every line fits its card (27 characters at most).

**Status of V1–V6** (candidate 04 review):

| Id | Item | Status |
|---|---|---|
| V1 | Descenders | Fixed |
| V2 | Matrix labels | Fixed |
| V3 | ESC/Esc | Fixed |
| V4 | Wrong truth rows | Fixed |
| V5 | Empty inspector | Fixed |
| V6 | Inline inspector labels | Fixed |

## 3. Evidence in this folder

**Screenshots**
- `native/`: the 79 idle-point frames of one scripted keyboard journey (tests/SHOTS12.ASM) through every screen and state, saved by the guest from VGA memory at 640×480 and decoded with the application palette. `native/INDEX.txt` names each state. The states include:
  - empty, trained, predicted, editing, range error and empty-input error;
  - zero and negative values;
  - focus and selection;
  - the gate XOR cap and its truth table;
  - the 2D test table;
  - digit weights;
  - analytics, heatmap and inspector;
  - the model manager save dialog, help and the exit dialog.
- `before_after/`: 24 pairs, candidate 04 (left) against candidate 05 (right), for the same journey state. Each half is a native capture.
- These are framebuffer captures, not mockups. Window-scale captures of the packaged launcher are recorded separately (see WINDOW_CAPTURES.md, added after packaging).

**Test results**
- `regression-stage05g.txt` and `regression-stage05h.txt`: full guest regression and host verification of two clean builds. Both produce NEURO86.EXE SHA-256 `5A857D5ECA851C8EAFB71FF3AF6D2923CFB2367F4B0F3D3F098A6F1E77654CB9`, byte-identical.
- `stackprobe10-watermarks.txt`: dynamic stack, 48 processes, at most 110 of 1024 bytes.
- `stack-static-main.txt`: static stack proof, 94 bytes worst case, no unbalanced paths. It found two unbalanced error paths in new candidate 05 code, both now fixed.
- `securitycheck.txt`: S1–S9 PASS.
- `PERF12.txt`: benchmark against candidate 04.

## 4. How the checks were kept strong

Checkers that encoded candidate 04 coordinates were updated with equally exact or stronger assertions. Text is compared pixel by pixel against the glyphs in FONT.BIN, the ROM fonts the guest renderer actually copied, laid out by `tests/font12.py`.

| Checker | What it asserts |
|---|---|
| checkinter12 | Every editor frame at the new field boxes; that the diagram shows the applied w1, w2 and b; incremental == full for 8 cases |
| checkgfxb12 | Extreme scores, a 32-bit tie, and that no score text crosses the panel border |
| checkdg12 | Prediction equals the single green label and bar; zero bias glyph |
| checka12 | All 12 points on the separate scales, ticks and summary |
| checkh12 | Every cell's ramp colour and centred count, labels and legend |
| checkdash12 | The new DAC values read back from the VGA |

The Mode 12h self-test now asserts the new advance (56 and 48 px).

Mutation check: changing one glyph row in FONT.BIN makes checkinter12, checkgfxb12 and checkfont12 fail.

These checks caught three real defects:
- a 4-pixel leftover under the digit error line (the clear height was sized for 8-row text);
- two unbalanced error paths (stack checker).

All are fixed.

## 5. Not verified

- The physical display, physical keyboard and mouse, and real VGA hardware ROM fonts.
- Visual quality and physical functionality need the user's approval. v1.0.0 is not promoted.
