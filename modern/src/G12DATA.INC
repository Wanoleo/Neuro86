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
g12CapLabel db 'Epoch cap',0
g12WLabel1 db 'w1',0
g12WLabel2 db 'w2',0
g12BLabel db 'b',0
g12Dash db '-',0
g12Step db 'step',0
g12NoModelHint db 'Press Enter to train',0
g12TabOff db 28,28,24,28,24
g12Footer db 'Arrows gate  Enter train  S step  E edit  1/2 X  Esc back',0
g12Arch db 'Perceptron architecture',0
g12Results db 'Training results',0
g12X1 db 'X1',0
g12X2 db 'X2',0
g12Sum db 'z',0
g12YLabel db 'Y',0
g12EqLabel db 'z = w1*x1 + w2*x2 + b',0
g12W1 db 'W1:',0
g12W2 db 'W2:',0
g12Bias db 'Bias:',0
g12Epoch db 'Epoch',0
g12AccuracyLabel db 'Accuracy %',0
g12Mistakes db 'Mistakes',0
g12Status db 'Status',0
g12Inputs db 'Inputs (1/2)',0
g12Predict db 'Prediction',0
g12ScoreLabel db 'z',0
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
g12TableLbl db 'Table',0
g12EnterBdg db 'ENTER',0
g12StepBdg db 'S',0
g12ResetBdg db 'R',0
g12TableBdg db 'V',0
g12BtnLabels dw g12TrainLbl,g12StepLbl,g12ResetLbl,g12TableLbl
g12BtnBadges dw g12EnterBdg,g12StepBdg,g12ResetBdg,g12TableBdg
g12TruthTitle db 'Truth table: actual active model',0
g12TruthCols db 'X1        X2        Target        Prediction',0
g12XorNote db 'XOR: not linearly separable',0
g12TruthBack db 'Esc returns to Gate Lab',0
g12Wrong db 'wrong',0
g12ButtonKeys db 13,'s','r','v'
; Parameter editor: W1, W2, Bias (-999..999) and the epoch cap (1..100).
g12Edit db 0
g12EdField dw 0
g12Draft dw 4 dup(0)
g12FieldX dw 184,296,428,484
g12FieldY dw 389,389,389,292
g12FieldW dw 64,64,64,56
g12FieldH dw 24,24,24,24
g12FieldMin dw -999,-999,-999,1
g12FieldMax dw 999,999,999,100
g12HitX0 dw 152,264,380,396
g12HitX1 dw 252,364,496,544
g12HitY0 dw 386,386,386,290
g12HitY1 dw 414,414,414,318
g12EditHint db 'Type value  Enter apply  Tab next  Esc cancel',0
g12Manual db 'Manual',0
