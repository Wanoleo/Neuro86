@echo off
call build.bat
if not exist PASS.TAG goto done
cd round
..\neuro86 D < ..\ROUND.in > result.log
cd ..
cd missing
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd short
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd long
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd magic
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd version
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd kind
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd gate
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd status
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd shape
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd epoch
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd sum
..\neuro86 D < ..\BAD.in > result.log
cd ..
cd tmp
..\neuro86 D < ..\SAVE.in > result.log
cd ..
cd bak
..\neuro86 D < ..\SAVE.in > result.log
cd ..
cd dat
..\neuro86 D < ..\SAVE.in > result.log
cd ..
:done
