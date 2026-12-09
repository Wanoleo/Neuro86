param([Parameter(Mandatory)][string]$Directory)
$ErrorActionPreference='Stop'
python tests/securitycheck.py --selftest
if ($LASTEXITCODE) {throw 'Security checker self-test failed'}
python tests/securitycheck.py "$Directory/MAIN.ASM" $Directory
if ($LASTEXITCODE) {throw 'Static security check of the staged source failed'}
& ./tests/verify.ps1 $Directory
if(!(Test-Path "$Directory/M12.TAG") -or ((Get-Content "$Directory/M12.TAG" -Raw).Trim() -ne 'PASS')) {throw 'Mode 12 diagnostic did not pass'}
if((Get-Item "$Directory/M12.LOG").Length -ne 0) {throw 'Mode 12 diagnostic produced unexpected terminal output'}
'PASS: integrated Mode 12h fill and mode-restoration diagnostic'

if(!(Test-Path "$Directory/D12.TAG")) {throw 'Mode 12 dashboard handoff did not pass'}
if((Get-Item "$Directory/D12.LOG").Length -ne 0) {throw 'Dashboard handoff produced terminal output'}
'PASS: integrated dashboard selection and real gate-screen handoff'
if (!(Test-Path "$Directory/MORE12.TAG")) {throw 'Mode 12 2D/digit test failed'}
foreach ($required in 'NAVASM.LOG','J12ASM.LOG','EDITASM.LOG','STOREASM.LOG','DRAWASM.LOG','storcase/MODEL.DAT','badcase/MODEL.DAT','GFXASM.LOG','gfxbcase/D0.RAW','gfxbcase/L.RAW','MOUSEASM.LOG','DASHASM.LOG','dashcase/ATTR.BIN','INTERASM.LOG','intcase/K000.RAW') {
    if (!(Test-Path "$Directory/$required")) {throw "Missing journey evidence: $required"}
}
'PASS: Mode 12 guest batches include keyboard navigation, multi-module, step/reset, signed-edit, two-process storage and malformed-model recovery journeys'
python tests/checkp12.py "$Directory/p12case" "$Directory/p12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 2D framebuffer failed'}
python tests/checkdg12.py "$Directory/dg12case" "$Directory/dg12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 digit framebuffer failed'}
python tests/checka12.py "$Directory/a12case" "$Directory/a12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 analytics framebuffer failed'}
python tests/checkh12.py "$Directory/h12case" "$Directory/h12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 heatmap framebuffer failed'}
python tests/checki12.py "$Directory/i12case" "$Directory/i12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 inspector framebuffer failed'}
python tests/checkf12.py "$Directory/f12case" "$Directory/f12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 model manager framebuffer failed'}
python tests/checkfont12.py "$Directory/fontcase" "$Directory/FONT12.ASM" "$Directory/fontcase/previews/specimen.png"
if ($LASTEXITCODE) {throw 'Type specimen failed'}
python tests/checkq12.py "$Directory/q12case" "$Directory/q12case/previews"
if ($LASTEXITCODE) {throw 'Mode 12 help framebuffer failed'}
if (!(Test-Path "$Directory/g12rcase/MODEL.DAT")) {throw 'Paused-gate resume model missing'}
python tests/checkgfxb12.py "$Directory/gfxbcase" "$Directory/fontcase/FONT.BIN" "$Directory/gfxbcase/previews"
if ($LASTEXITCODE) {throw 'Mode 12 graphics boundary frames failed'}
python tests/checkinter12.py "$Directory/intcase" "$Directory/fontcase/FONT.BIN" "$Directory/intcase/previews"
if ($LASTEXITCODE) {throw 'Mode 12 interaction frames (editors, idle-point screens, incremental redraw) failed'}
'PASS: INTER12 journeys (typed parameters reach the engine, Esc stops training, type-ahead discarded, X/Y and cap validation, neuron select) and idle-point frames'
python tests/checkdash12.py "$Directory/dashcase" "$Directory/dashcase/previews"
if ($LASTEXITCODE) {throw 'Mode 12 dashboard geometry/palette/focus failed'}
'PASS: scripted INT 33h mouse journey (cards, buttons, nodes, canvas, sidebar, back, exit dialog, repeat clicks) and 32-bit graphics boundary frames'
'PASS: Mode 12 2D input, plot mapping, independent digit scores and bias display'

