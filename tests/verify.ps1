param([Parameter(Mandatory)][string]$Directory)
$ErrorActionPreference='Stop'
if (Test-Path "$Directory/FAIL.TAG") {throw 'Guest failure marker present'}
# Golden T05 logs are compared when present. They are absent from checkouts made
# through .gitignore (*.log), so the independent oracles below always run as well.
foreach ($file in 'RUN.LOG','PASS.TAG','KEY.TAG') {
    if (!(Test-Path "$Directory/$file")) {throw "Missing $file"}
    # line-content comparison: checkouts may convert the goldens' CRLF to LF
    if ((Test-Path "tests/expected/T05/$file") -and ((Get-Content "$Directory/$file") -join '|') -cne ((Get-Content "tests/expected/T05/$file") -join '|')) { throw $file }
}
function Normalize-Menu($file) {
    (Get-Content -Raw $file) -replace '(?m)^Neuro86   1 Train gate[^\r\n]*','MENU'
}
foreach ($file in 'UI.LOG','EOF.LOG','CONSOLE.LOG') {
    if ((Test-Path "tests/expected/T05/$file") -and (Normalize-Menu "$Directory/$file") -cne (Normalize-Menu "tests/expected/T05/$file")) {throw $file}
}
python tests/checkuilog.py $Directory
if ($LASTEXITCODE) {throw 'Terminal journey transcript differs from independent oracle'}
python tests/checkiocases.py $Directory
if ($LASTEXITCODE) {throw 'Model-file cases differ from independent oracle'}
foreach ($case in (Get-ChildItem tests/expected/T05 -Directory).Name) {
    foreach ($file in (Get-ChildItem "tests/expected/T05/$case" -File).Name) {
        if ($file -eq 'RESULT.LOG') {
            if ((Normalize-Menu "$Directory/$case/$file") -cne (Normalize-Menu "tests/expected/T05/$case/$file")) {throw $case}
        } elseif ((Get-FileHash "$Directory/$case/$file").Hash -ne (Get-FileHash "tests/expected/T05/$case/$file").Hash) {throw "$case/$file"}
    }
}
$lines=Get-Content "$Directory/POINT.LOG" | Where-Object {$_ -match '^-?\d+ '} | ForEach-Object {$_.TrimEnd()}
if (($lines -join '|') -cne ((Get-Content tests/expected/T06/expected.txt) -join '|')) {throw '2D predictions'}
'PASS: MVP regression and signed 2D fixture.'
$digit=Get-Content "$Directory/DIGIT.LOG"
$records=$digit | Where-Object {$_ -match '^\d|^Epoch mistakes|^Held-out accuracy'} | ForEach-Object {$_.TrimEnd()}
if (($records -join '|') -cne ((Get-Content tests/expected/T08/expected.txt) -join '|')) {throw 'Digit reference mismatch'}
if ($digit -notcontains 'Tie and blank checks passed') {throw 'Digit inference boundary cases'}
'PASS: 500 digit scores, 50 predictions and tie flags, confusion matrix, epochs, held-out accuracy, blank/tie checks.'
$video=Get-Content "$Directory/VIDEO.LOG"
foreach ($line in 'Chart, inspector, grid, scores, blank, clear and bounds PASS','VGA mode, corners, clipping, plot, exit PASS') {
    if ($video -notcontains $line) {throw $line}
}
python tests/checkframes.py $Directory
if ($LASTEXITCODE) {throw 'Framebuffer mismatch'}
$gate=@(& ./tests/reference.ps1)+'NEURO86 READY'
if (($gate -join '|') -cne ((Get-Content "$Directory/RUN.LOG") -join '|')) {throw 'Fresh gate reference mismatch'}
$freshDigit=python tests/digitref.py
if ($LASTEXITCODE -or (($freshDigit -join '|') -cne ($records -join '|'))) {throw 'Fresh digit reference mismatch'}
'PASS: freshly generated independent reference outputs'
python tests/checkdesktop.py $Directory
if ($LASTEXITCODE) {throw 'Graphical workflow mismatch'}

$stepped=@(Get-Content "$Directory/STEP.LOG")
$reference=@(& ./tests/reference.ps1 | Select-Object -First 6)
if (($stepped -join '|') -cne ($reference -join '|')) {throw 'One-epoch stepping differs from reference'}
if ((Get-ChildItem "$Directory/extra/UI*.RAW").Count -ne 27) {throw 'Extended workflow incomplete'}
'PASS: six reference epochs through step entry and 27 extended graphical states'
python tests/checkvisualdata.py $Directory
if ($LASTEXITCODE) {throw 'Graphical data presentation mismatch'}
python tests/checkboundary.py $Directory
if ($LASTEXITCODE) {throw 'Decision boundary differs from independent reference'}
