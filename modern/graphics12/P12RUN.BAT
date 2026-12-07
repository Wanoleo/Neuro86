@echo off
T:\TASM /la P12TEST.ASM,P12TEST.OBJ,P12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m P12TEST.OBJ,P12TEST.EXE,P12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
P12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
