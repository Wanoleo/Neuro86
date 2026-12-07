d12Focus dw 0
d12OldFocus dw 0
d12Card dw 0
d12X dw 0
d12Y dw 0
d12SavedMode db 0
d12Mouse db 0
d12Held db 0
d12KeyText db 'G',0
d12Keys db 'g','p','d','t','i','f'
d12NavKeys db 0,'g','p','d','t','h','i','f'
d12Heads dw d12H0,d12H1,d12H2,d12H3,d12H4,d12H5
d12Subs dw d12S0,d12S1,d12S2,d12S3,d12S4,d12S5
d12Side dw d12Nav0,d12Nav1,d12Nav2,d12Nav3,d12Nav4,d12Nav5,d12Nav6,d12Nav7
d12Brand db 'NEURO86',0
d12Ready db 'READY',0
d12Title db 'Laboratory overview',0
d12Subtitle db 'Explore machine learning at the processor level.',0
d12Footer db 'Arrows move  Enter open  H heatmap  ? help  Esc exit',0
d12Nav0 db '01 Overview',0
d12Nav1 db '02 Gate lab',0
d12Nav2 db '03 2D classifier',0
d12Nav3 db '04 Digit studio',0
d12Nav4 db '05 Learning',0
d12Nav5 db '06 Heatmap',0
d12Nav6 db '07 Inspector',0
d12Nav7 db '08 Model manager',0
d12H0 db 'Gate laboratory',0
d12H1 db '2D classifier',0
d12H2 db 'Digit studio',0
d12H3 db 'Learning curves',0
d12H4 db 'CPU inspector',0
d12H5 db 'Model manager',0
d12S0 db 'Train perceptrons',0
d12S1 db 'Decision boundaries',0
d12S2 db 'Draw and predict',0
d12S3 db 'Training analytics',0
d12S4 db 'Trace calculations',0
d12S5 db 'Save and restore',0
d12Meta0 db 'Architecture',0
d12Meta1 db 'ML engine',0
d12Meta2 db 'Arithmetic',0
d12Value0 db 'Intel 8086',0
d12Value1 db 'Perceptron',0
d12Value2 db '16-bit signed',0
d12MetaHeads dw d12Meta0,d12Meta1,d12Meta2
d12MetaValues dw d12Value0,d12Value1,d12Value2
d12Confirm db 'Exit Neuro86?',0
d12ExitYes db 'Exit',0
d12ExitNo db 'Cancel',0
d12ExitEnter db 'ENTER',0
d12ExitCancel db 'N / ESC',0
d12Open db 'Open module',0
d12HelpNav db '? Help / shortcuts',0
d12ExitNav db 'Esc Exit',0

d12IconRow dw 0
d12IconCol dw 0
d12ShellTitle dw 0
d12ShellSubtitle dw 0
d12ShellFooter dw 0
d12ShellNav dw 0
d12AutoExit db 0

d12HeaderBack db 'ESC Back',0
; Shared Mode 12h input layer state (ui_* in D12INPUT.INC).
uiCursor db 0
uiType db 0
uiHoldScan db 0
uiPending dw 0
uiClickX dw 0
uiClickY dw 0
uiCancel db 0
d12Repaint db 0
; Shared numeric field editor (ed_* in D12INPUT.INC).
edDivs dw 10000,1000,100,10,1
edBuf db 8 dup(0)
edLen dw 0
edFresh db 0
edErr db 0
edMin dw 0
edMax dw 0
edCaret db '_',0
edErrEmpty db 'Type a number first',0
edErrRange db 'Out of range, allowed',0
edDots db '..',0
