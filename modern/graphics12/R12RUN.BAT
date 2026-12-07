@echo off
T:\TASM /la R12TEST.ASM,R12TEST.OBJ,R12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m R12TEST.OBJ,R12TEST.EXE,R12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
R12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
