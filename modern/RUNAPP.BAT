@echo off
NEURO86 Y
if errorlevel 1 goto failed
echo OK>EXIT.OK
goto done
:failed
echo Neuro86 guest returned failure>EXIT.ERR
:done
