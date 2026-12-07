@echo off
call build.bat
if not exist PASS.TAG goto done
cd round
..\neuro86 < ..\ROUND.in > result.log
cd ..
cd missing
..\neuro86 < ..\BAD.in > result.log
cd ..
cd short
..\neuro86 < ..\BAD.in > result.log
cd ..
cd long
..\neuro86 < ..\BAD.in > result.log
cd ..
cd magic
..\neuro86 < ..\BAD.in > result.log
cd ..
cd version
..\neuro86 < ..\BAD.in > result.log
cd ..
cd kind
..\neuro86 < ..\BAD.in > result.log
cd ..
cd gate
..\neuro86 < ..\BAD.in > result.log
cd ..
cd status
..\neuro86 < ..\BAD.in > result.log
cd ..
cd shape
..\neuro86 < ..\BAD.in > result.log
cd ..
cd epoch
..\neuro86 < ..\BAD.in > result.log
cd ..
cd sum
..\neuro86 < ..\BAD.in > result.log
cd ..
cd tmp
..\neuro86 < ..\SAVE.in > result.log
cd ..
cd bak
..\neuro86 < ..\SAVE.in > result.log
cd ..
cd dat
..\neuro86 < ..\SAVE.in > result.log
cd ..
:done
