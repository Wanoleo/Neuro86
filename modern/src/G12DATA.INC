c12Active db 0
g12SavedMode db 0
g12Mouse db 0
g12Held db 0
g12Truth db 0
g12Error db 0
g12Fault db 0
g12Index dw 0
g12X dw 0
g12Focus dw 0
g12Prediction dw 0
g12Accuracy dw 0
g12Score dw 0
g12ScoreHi dw 0
g12Title db 'Logic gate trainer',0
g12Subtitle db 'Train, step and inspect the actual perceptron.',0
g12LimitLabel db 'Cap +/-:',0
g12Footer db 'Left/Right gate  Enter train  S step  R reset  V table  1/2 X  Esc',0
g12Arch db 'Perceptron architecture',0
g12Results db 'Training results',0
g12X1 db 'X1',0
g12X2 db 'X2',0
g12Sum db 'SUM',0
g12YLabel db 'Y',0
g12EqLabel db 'z = w1*x1 + w2*x2 + b',0
g12W1 db 'W1:',0
g12W2 db 'W2:',0
g12Bias db 'Bias:',0
g12Epoch db 'Epoch',0
g12AccuracyLabel db 'Accuracy %',0
g12Mistakes db 'Mistakes',0
g12Status db 'Status',0
g12Inputs db 'Inputs [1/2]:',0
g12Predict db 'Pred:',0
g12ScoreLabel db 'Score:',0
g12NoModel db 'No model',0
g12Unknown db 'N/A',0
g12Converged db 'Converged',0
g12Paused db 'Paused',0
g12Capped db 'Capped',0
g12Training db 'Training',0
g12Failure db 'Training error',0
g12TrainLbl db 'Train',0
g12StepLbl db 'Step epoch',0
g12ResetLbl db 'Reset',0
g12TableLbl db 'Truth table',0
g12EnterBdg db 'ENTER',0
g12StepBdg db 'S',0
g12ResetBdg db 'R',0
g12TableBdg db 'V',0
g12BtnLabels dw g12TrainLbl,g12StepLbl,g12ResetLbl,g12TableLbl
g12BtnBadges dw g12EnterBdg,g12StepBdg,g12ResetBdg,g12TableBdg
g12TruthTitle db 'Truth table: actual active model',0
g12TruthCols db 'X1       X2       Target       Prediction',0
g12XorNote db 'XOR is not linearly separable.',0
g12TruthBack db 'Esc returns to Gate Lab',0
g12ButtonKeys db 13,'s','r','v'
; Parameter editor: W1, W2, Bias (-999..999) and the epoch cap (1..100).
g12Edit db 0
g12EdField dw 0
g12Draft dw 4 dup(0)
g12FieldX dw 187,281,391,549
g12FieldY dw 389,389,389,68
g12FieldW dw 58,58,58,44
g12FieldH dw 20,20,20,16
g12FieldStyle dw 2,2,2,1
g12FieldMin dw -999,-999,-999,1
g12FieldMax dw 999,999,999,100
g12HitX0 dw 152,248,342,470
g12HitX1 dw 246,340,450,600
g12HitY0 dw 386,386,386,64
g12HitY1 dw 412,412,412,88
g12EditHint db 'Type value  Enter apply  Tab next  Esc cancel',0
g12EditHint2 db 'W1 W2 Bias -999..999, Cap 1..100. Step continues.',0
g12Manual db 'Manual',0
