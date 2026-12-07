param([Parameter(Mandatory)][string]$Directory)
$ErrorActionPreference='Stop'
$stage=(Resolve-Path -LiteralPath $Directory).Path
$conf=(Resolve-Path -LiteralPath 'packaging/NEURO86.CONF').Path
if (Test-Path (Join-Path $stage ASM.LOG)) {throw 'Use fresh staging to avoid stale DOS logs or markers'}
if (!(Test-Path "$stage/regress.bat")) {throw 'Missing regression batch'}
$arguments='-conf "'+$conf+'" -c "mount c \"'+$stage+'\"" -c "mount t C:\TASM\BIN -ro" -c "c:" -c "call regress.bat" -c "exit"'
$emulator=Start-Process -FilePath 'C:\Program Files\DOSBox Staging\dosbox.exe' -ArgumentList $arguments -WindowStyle Hidden -PassThru
if (!$emulator.WaitForExit(300000)) {$emulator.Kill();throw 'DOSBox timed out'}
if ($emulator.ExitCode -ne 0) {throw "Emulator failed with $($emulator.ExitCode)"}
if ((Test-Path (Join-Path $stage FAIL.TAG)) -or !(Test-Path (Join-Path $stage PASS.TAG))) {throw "Guest build or self-test failed in $stage"}
"Emulator exit $($emulator.ExitCode)"
