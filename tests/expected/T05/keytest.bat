@echo off
T:\TASM keys.asm > keys.log
if errorlevel 1 goto end
T:\TLINK /t keys.obj >> keys.log
if errorlevel 1 goto end
keys
if errorlevel 1 goto end
neuro86 > console.log
if errorlevel 1 goto end
echo PASS>KEY.TAG
:end

