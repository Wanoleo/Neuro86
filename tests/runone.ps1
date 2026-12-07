param([Parameter(Mandatory)][string]$Directory,[Parameter(Mandatory)][string]$Test,[string]$Case='onecase',[string]$Fixture='',[switch]$Probe)
# Targeted single-harness DOSBox run in a fresh stage (diagnostic use; the
# integrated regression remains stagemodern/runmodern/verifymodern).
$ErrorActionPreference='Stop'
if (Test-Path -LiteralPath $Directory) {throw 'Use a new stage directory'}
New-Item -ItemType Directory $Directory | Out-Null
Copy-Item modern/src/*,tests/STKPROBE.INC,"tests/$Test.ASM" -Destination $Directory
if ($Fixture) {python $Fixture $Directory; if ($LASTEXITCODE) {throw 'fixture failed'}}
$define= if ($Probe) {'/dSTACKPROBE '} else {''}
@('@echo off',"T:\TASM $define/la $Test.ASM,$Test.OBJ,$Test.LST > ONEASM.LOG",'if errorlevel 1 goto fail',
  "T:\TLINK /m $Test.OBJ,$Test.EXE,$Test.MAP > ONELINK.LOG",'if errorlevel 1 goto fail',
  "if not exist $Case\nul mkdir $Case","cd $Case","..\$Test",'if errorlevel 1 goto subfail','cd ..',
  'echo PASS>ONE.TAG','goto done',':subfail','cd ..',':fail','echo FAIL>FAIL.TAG',':done') |
  Set-Content -Encoding ascii "$Directory/ONE.BAT"
$stage=(Resolve-Path -LiteralPath $Directory).Path
$conf=(Resolve-Path -LiteralPath 'packaging/NEURO86.CONF').Path
$arguments='-conf "'+$conf+'" -c "mount c \"'+$stage+'\"" -c "mount t C:\TASM\BIN -ro" -c "c:" -c "call one.bat" -c "exit"'
$emulator=Start-Process -FilePath 'C:\Program Files\DOSBox Staging\dosbox.exe' -ArgumentList $arguments -WindowStyle Hidden -PassThru
if (!$emulator.WaitForExit(120000)) {$emulator.Kill();throw 'DOSBox timed out'}
if (Test-Path "$stage/ONE.TAG") {"PASS: $Test guest run in $stage"} else {"FAIL: $Test guest run in $stage"; exit 1}
