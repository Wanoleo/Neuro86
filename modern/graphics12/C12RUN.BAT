@echo off
T:\TASM /la C12TEST.ASM,C12TEST.OBJ,C12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m C12TEST.OBJ,C12TEST.EXE,C12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
C12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
