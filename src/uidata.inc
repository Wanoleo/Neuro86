menuMsg db 13,10,'Neuro86   1 Train gate   2 Predict   3 Inspect   4 Save   5 Load   6 2D   8 Digits   9 VGA   0 Exit',13,10,'Choice: $'
gateMsg db 'Gate 0 AND  1 OR  2 NAND  3 NOR  4 XOR: $'
limitMsg db 'Epoch limit 1-100 (Enter = 100): $'
xMsg db 'First bit (0/1): $'
yMsg db 'Second bit (0/1): $'
invalidMsg db 'Invalid input.',13,10,'$'
noneMsg db 'No valid model.',13,10,'$'
capMsg db 'Capped',13,10,'$'
convMsg db 'Converged',13,10,'$'
headerMsg db 'Gate epoch mistakes w1 w2 bias predictions accuracy(%)',13,10,'$'
inspectMsg db 'Gate epoch mistakes w1 w2 bias predictions accuracy(%): $'
predictionMsg db 'Prediction: $'
newline db 13,10,'$'
keybyte db 0
skipLF db 0
inputlen dw 0
inputval dw 0
badline db 0
cancel db 0
eof db 0
candidate dw 0
firstbit dw 0
testing db 0
consoleIn db 0
datName db 'MODEL.DAT',0
tmpName db 'MODEL.TMP',0
bakName db 'MODEL.BAK',0
savedMsg db 'Model saved.',13,10,'$'
loadedMsg db 'Model loaded.',13,10,'$'
ioBadMsg db 'Model file operation failed. Check files and disk space.',13,10,'$'
loadedInfo db 'Gate epoch w1 w2 bias: $'
filebuf db 23 dup (0)
fileLength dw 0
filehandle dw 0
haveDat db 0
loaded db 0





