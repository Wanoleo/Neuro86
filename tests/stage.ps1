param([Parameter(Mandatory)][string]$Directory)
$ErrorActionPreference='Stop'
if (!(Test-Path -LiteralPath $Directory)) {New-Item -ItemType Directory $Directory | Out-Null}
if (Get-ChildItem -Force -LiteralPath $Directory) {throw 'Use an empty staging directory'}
Copy-Item src/*,tests/build.bat,tests/keys.asm,tests/exitkeys.asm,tests/inputs/*,tests/keytest.bat,tests/iotest.bat,tests/regress.bat -Destination $Directory
python tests/modelcases.py $Directory
if ($LASTEXITCODE) {throw 'Model fixtures failed'}
@('6','0') | Set-Content -Encoding ascii "$Directory/POINT.IN"
@('8','0') | Set-Content -Encoding ascii "$Directory/DIGIT.IN"
@('neuro86 D < point.in > point.log','neuro86 D < digit.in > digit.log','neuro86 V > video.log','neuro86 G > desktop.log') | Add-Content -Encoding ascii "$Directory/regress.bat"


@('T:\TASM exitkeys.asm > exitkeys.log','T:\TLINK /t exitkeys.obj >> exitkeys.log','exitkeys','if errorlevel 1 goto guifail','neuro86 > default.log','if errorlevel 1 goto guifail','echo PASS>DEFAULT.TAG','goto guiend',':guifail','echo FAIL>FAIL.TAG',':guiend') | Add-Content -Encoding ascii "$Directory/regress.bat"
@('neuro86 S > step.log','if errorlevel 1 goto extendedfail','mkdir extra','cd extra','..\neuro86 Q > extra.log','if errorlevel 1 goto extranegative','cd ..','goto extendedend',':extranegative','cd ..',':extendedfail','echo FAIL>FAIL.TAG',':extendedend') | Add-Content -Encoding ascii "$Directory/regress.bat"
