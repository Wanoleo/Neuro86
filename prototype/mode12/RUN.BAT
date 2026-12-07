@echo off
T:\TASM /la MODE12.ASM,MODE12.OBJ,MODE12.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m MODE12.OBJ,MODE12.EXE,MODE12.MAP > LINK.LOG
if errorlevel 1 goto fail
MODE12
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
