@echo off
T:\TASM /la N12TEST.ASM,N12TEST.OBJ,N12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m N12TEST.OBJ,N12TEST.EXE,N12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
N12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
