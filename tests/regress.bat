@echo off
call iotest.bat
neuro86 D < ui.in > ui.log
neuro86 D < eof.in > eof.log
call keytest.bat
