@echo off
call iotest.bat
neuro86 < ui.in > ui.log
neuro86 < eof.in > eof.log
call keytest.bat
