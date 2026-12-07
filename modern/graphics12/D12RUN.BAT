@echo off
T:\TASM /la D12TEST.ASM,D12TEST.OBJ,D12TEST.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m D12TEST.OBJ,D12TEST.EXE,D12TEST.MAP > LINK.LOG
if errorlevel 1 goto fail
D12TEST
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done
