@echo off
T:\TASM /la T12TEST.ASM,T12TEST.OBJ,T12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m T12TEST.OBJ,T12TEST.EXE,T12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
T12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
