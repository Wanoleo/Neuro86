@echo off
setlocal DisableDelayedExpansion
set "NEURO86_ROOT=%~dp0"
if not exist "%NEURO86_ROOT%dist\NEURO86.EXE" goto missingapp
if not exist "%NEURO86_ROOT%dist\NEURO86.CONF" goto missingapp
if not exist "%NEURO86_ROOT%dist\RUNAPP.BAT" goto missingapp
set "NEURO86_DOSBOX=%DOSBOX_EXE%"
if defined NEURO86_DOSBOX goto checktool
if exist "%ProgramFiles%\DOSBox Staging\dosbox.exe" set "NEURO86_DOSBOX=%ProgramFiles%\DOSBox Staging\dosbox.exe"
if defined NEURO86_DOSBOX goto checktool
if exist "%ProgramFiles(x86)%\DOSBox-0.74-3\DOSBox.exe" set "NEURO86_DOSBOX=%ProgramFiles(x86)%\DOSBox-0.74-3\DOSBox.exe"
if defined NEURO86_DOSBOX goto checktool
for %%I in (dosbox.exe) do set "NEURO86_DOSBOX=%%~$PATH:I"
:checktool
if not defined NEURO86_DOSBOX goto missingtool
if not exist "%NEURO86_DOSBOX%" goto missingtool
rem Restrict marker cleanup to this distribution's exact owned filenames.
if exist "%NEURO86_ROOT%dist\EXIT.OK" del "%NEURO86_ROOT%dist\EXIT.OK"
if exist "%NEURO86_ROOT%dist\EXIT.ERR" del "%NEURO86_ROOT%dist\EXIT.ERR"
if exist "%NEURO86_ROOT%dist\EXIT.OK" goto failure
pushd "%NEURO86_ROOT%dist"
if errorlevel 1 goto failure
"%NEURO86_DOSBOX%" -noprimaryconf -nolocalconf -conf "NEURO86.CONF" -c "mount d ." -c "d:" -c "call runapp.bat" -c "exit"
set "NEURO86_HOST_STATUS=%ERRORLEVEL%"
popd
if not "%NEURO86_HOST_STATUS%"=="0" goto failure
if exist "%NEURO86_ROOT%dist\EXIT.ERR" goto failure
if not exist "%NEURO86_ROOT%dist\EXIT.OK" goto failure
exit /b 0
:missingapp
echo Neuro86 distribution is missing. Expected dist beside this launcher.
goto failedpause
:missingtool
echo DOSBox was not found. Set DOSBOX_EXE to the full path of dosbox.exe.
goto failedpause
:failure
echo Neuro86 did not complete successfully. Check dist\EXIT.ERR and DOSBox output.
:failedpause
if not defined NEURO86_UNATTENDED pause
exit /b 1
