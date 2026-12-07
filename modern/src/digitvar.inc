digitCounts db 10 dup (0)
digitValidMsg db 'Digit fixtures valid',13,10,'$'
digitBadMsg db 'Invalid digit fixtures',13,10,'$'
dWeights dw 360 dup (0)
dMatrix dw 100 dup (0)
dScores dd 10 dup (0)
dBlank db 35 dup (0)
dModel db 0
dEpoch dw 0
dMist dw 0
dRec dw 0
dNeuron dw 0
dBase dw 0
dBest dw 0
dTie dw 0
dCorrect dw 0
dTitle db 'Epoch mistakes $'
dAcc db 'Held-out accuracy (%) $'
dStatus db 'Held-out rows: label prediction tie and ten raw signed scores',13,10,'$'
dConf db 'Confusion matrix: actual rows, predicted columns',13,10,'$'
dTieMsg db 'Tie and blank checks passed',13,10,'$'
dOverflow db 'Digit training failed; model invalid.',13,10,'$'
