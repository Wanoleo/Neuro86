@echo off
T:\TASM /la MAIN.ASM,MAIN.OBJ,MAIN.LST > ASM.LOG
if errorlevel 1 goto fail
T:\TLINK /m MAIN.OBJ,NEURO86.EXE,MAIN.MAP > LINK.LOG
if errorlevel 1 goto fail
NEURO86 T > RUN.LOG
if errorlevel 1 goto fail
echo PASS>PASS.TAG
goto done
:fail
echo FAIL>FAIL.TAG
:done

