@echo off
call iotest.bat
neuro86 < ui.in > ui.log
neuro86 < eof.in > eof.log
call keytest.bat
neuro86 < point.in > point.log
neuro86 < digit.in > digit.log
neuro86 V > video.log
