@echo off
T:\TASM d12keys.asm > d12keys.log
if errorlevel 1 goto fail
T:\TLINK /t d12keys.obj >> d12keys.log
if errorlevel 1 goto fail
d12keys
if errorlevel 1 goto fail
neuro86 X > d12.log
if errorlevel 1 goto fail
echo PASS>D12.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
