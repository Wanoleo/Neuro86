param([Parameter(Mandatory)][string]$Zip,[Parameter(Mandatory)][string]$QaDirectory,[Parameter(Mandatory)][string]$ExpectedExeHash,[string]$KeysCom='')
# Extract an unmodified candidate ZIP into a fresh path containing spaces,
# verify every MANIFEST.SHA256 entry, then run the unmodified launcher:
#  1 success: DOSBOX_EXE is a test proxy that starts the installed DOSBox
#    Staging with a separately mounted EXITKEYS.COM queuing Esc,Enter (BIOS
#    injection, not physical input), launched from an unrelated working dir;
#  2 missing tool; 3 guest failure (labelled modified copy); 4 missing dist.
$ErrorActionPreference='Stop'
$root=(Get-Location).Path
$qa=Join-Path $root $QaDirectory
if (Test-Path -LiteralPath $qa) {throw 'Use a fresh QA directory'}
# Test tools: proxy compiled from tests/qaproxy.cs with the in-box .NET Framework
# compiler; EXITKEYS.COM from a verified stage (-KeysCom, built from tests/exitkeys.asm
# by the regression). Without -KeysCom the historical tool folder is used.
$tools='build/Unmodified launcher audit with spaces'
New-Item -ItemType Directory $qa | Out-Null
New-Item -ItemType Directory "$qa/keys" | Out-Null
if ($KeysCom) {
    $csc=Join-Path $env:WINDIR 'Microsoft.NET/Framework64/v4.0.30319/csc.exe'
    & $csc /nologo "/out:$qa\proxy.exe" tests\qaproxy.cs
    if ($LASTEXITCODE) {throw 'qaproxy compilation failed'}
    Copy-Item -LiteralPath $KeysCom "$qa/keys/EXITKEYS.COM"
} else {
    Copy-Item -LiteralPath "$tools/proxy.exe" $qa
    Copy-Item -LiteralPath "$tools/keys/EXITKEYS.COM" "$qa/keys"
}
$ext=Join-Path $qa 'extracted package'
Expand-Archive -LiteralPath $Zip -DestinationPath $ext
$results=@()
$bad=0
foreach ($line in Get-Content -LiteralPath "$ext/MANIFEST.SHA256") {
    $hash,$rel=$line -split '  ',2
    if ((Get-FileHash -LiteralPath (Join-Path $ext $rel) -Algorithm SHA256).Hash -ne $hash) {$bad++; $results+="MANIFEST MISMATCH $rel"}
}
$count=(Get-Content -LiteralPath "$ext/MANIFEST.SHA256").Count
$actual=(Get-ChildItem -LiteralPath $ext -Recurse -File | Where-Object Name -ne 'MANIFEST.SHA256').Count
if ($bad -or $count -ne $actual) {throw "Manifest verification failed: $bad mismatches, $count entries, $actual files"}
$results+="PASS manifest: $count files match SHA-256 after extraction"
$exe=(Get-FileHash -LiteralPath "$ext/dist/NEURO86.EXE" -Algorithm SHA256).Hash
if ($exe -ne $ExpectedExeHash) {throw "Executable hash $exe differs"}
$results+="PASS executable SHA-256 $exe"
function Invoke-Launcher($folder,$name) {
    $p=Start-Process -FilePath $env:ComSpec -ArgumentList ('/d /c ""'+$folder+'\RUN_NEURO86.bat""') -WorkingDirectory "$root/tests" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$qa/$name-stdout.txt" -RedirectStandardError "$qa/$name-stderr.txt"
    $null=$p.Handle
    if (!$p.WaitForExit(120000)) {$p.Kill(); throw "Launcher timeout: $name"}
    $p.WaitForExit()
    return $p.ExitCode
}
$saved=@{DOSBOX_EXE=$env:DOSBOX_EXE;NEURO86_UNATTENDED=$env:NEURO86_UNATTENDED;E=$env:NEURO86_TEST_EMULATOR;K=$env:NEURO86_TEST_KEYS}
try {
    $env:NEURO86_UNATTENDED='1'
    $env:NEURO86_TEST_EMULATOR='C:\Program Files\DOSBox Staging\dosbox.exe'
    $env:NEURO86_TEST_KEYS=(Resolve-Path "$qa/keys").Path
    $env:DOSBOX_EXE=(Resolve-Path "$qa/proxy.exe").Path
    $code=Invoke-Launcher $ext 'success'
    if ($code -ne 0 -or !(Test-Path "$ext/dist/EXIT.OK") -or (Test-Path "$ext/dist/EXIT.ERR")) {throw "success case returned $code"}
    $results+="PASS unmodified extracted launcher: exit 0, fresh dist/EXIT.OK, run from tests/ working directory"
    $env:DOSBOX_EXE=Join-Path $qa 'nonexistent dosbox.exe'
    Remove-Item "$ext/dist/EXIT.OK"
    $code=Invoke-Launcher $ext 'missingtool'
    if ($code -ne 1 -or (Test-Path "$ext/dist/EXIT.OK")) {throw "missing-tool returned $code"}
    $results+="PASS missing DOSBox: exit 1, no success marker; message: $((Get-Content "$qa/missingtool-stdout.txt") -join ' ')"
    $copy=Join-Path $qa 'guest failure copy'
    Copy-Item -LiteralPath $ext $copy -Recurse
    [IO.File]::WriteAllBytes("$copy/dist/NEURO86.EXE",[byte[]](0xb8,0x01,0x4c,0xcd,0x21))
    $env:DOSBOX_EXE='C:\Program Files\DOSBox Staging\dosbox.exe'
    $code=Invoke-Launcher $copy 'guestfail'
    if ($code -ne 1 -or !(Test-Path "$copy/dist/EXIT.ERR") -or (Test-Path "$copy/dist/EXIT.OK")) {throw "guest-failure returned $code"}
    $results+="PASS guest failure (test copy with a 5-byte MOV AX,4C01h/INT 21h executable): exit 1, EXIT.ERR"
    $nodist=Join-Path $qa 'missing dist copy'
    New-Item -ItemType Directory $nodist | Out-Null
    Copy-Item -LiteralPath "$ext/RUN_NEURO86.bat" $nodist
    $code=Invoke-Launcher $nodist 'missingdist'
    if ($code -ne 1) {throw "missing-dist returned $code"}
    $results+="PASS missing dist: exit 1; message: $((Get-Content "$qa/missingdist-stdout.txt") -join ' ')"
} finally {
    $env:DOSBOX_EXE=$saved.DOSBOX_EXE; $env:NEURO86_UNATTENDED=$saved.NEURO86_UNATTENDED
    $env:NEURO86_TEST_EMULATOR=$saved.E; $env:NEURO86_TEST_KEYS=$saved.K
}
$results | Set-Content -Encoding ascii "$qa/PACKAGE_QA.txt"
$results
'PASS: package QA (automated; physical keyboard, mouse and display are not exercised)'
