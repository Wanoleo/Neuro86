param([Parameter(Mandatory)][string]$Directory)
$ErrorActionPreference='Stop'
if (Test-Path -LiteralPath $Directory) {throw 'Use a fresh test directory'}
New-Item -ItemType Directory $Directory | Out-Null
Copy-Item src/*,tests/build.bat,tests/LOADTEST.INC "$Directory"
$p=Join-Path $Directory 'main.asm'
$s=Get-Content $p -Raw
$s=$s.Replace('main proc',"include loadtest.inc`r`nmain proc")
$s=$s.Replace('call step_test','call load_test')
Set-Content -Encoding ascii $p $s
$d=[byte[]](Get-Content tests/expected/T04/AND.BIN -AsByteStream)
$d[6]=1
$sum=0
$d[0..17] | ForEach-Object {$sum+=$_}
$d[18]=$sum -band 255
$d[19]=($sum -shr 8) -band 255
[IO.File]::WriteAllBytes((Join-Path (Resolve-Path $Directory).Path 'MODEL.DAT'),$d)
@('@echo off','call build.bat','neuro86 S > LOAD.LOG','if errorlevel 1 goto fail','echo PASS>LOAD.TAG','goto done',':fail','echo FAIL>FAIL.TAG',':done') | Set-Content -Encoding ascii "$Directory/LOAD.BAT"
$stage=(Resolve-Path $Directory).Path
$arg='-noprimaryconf -nolocalconf -c "mount c \"'+$stage+'\"" -c "mount t C:\TASM\BIN -ro" -c "c:" -c "call load.bat" -c "exit"'
$p=Start-Process 'C:\Program Files\DOSBox Staging\dosbox.exe' -ArgumentList $arg -WindowStyle Hidden -PassThru
if(!$p.WaitForExit(30000)){ $p.Kill(); throw 'Load test timed out' }
if(!(Test-Path "$Directory/LOAD.TAG") -or (Test-Path "$Directory/FAIL.TAG")){throw 'Loaded selector test failed'}
'PASS: valid v1 OR load synchronizes gate selector'
