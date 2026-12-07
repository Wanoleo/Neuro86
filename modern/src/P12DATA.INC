p12Mouse db 0
p12Held db 0
p12Error db 0
p12Ready db 0
p12EditMode db 0
p12EditField db 0
p12EditSign db 0
p12EditMag db 0
p12Draft db 0,0
p12DraftMag db 0,0
p12DraftSign db 0,0
p12DraftCount db 0,0
p12Focus dw 0
p12Index dw 0
p12X dw 0
p12Y dw 0
p12PrevX dw 0
p12PrevY dw 0
p12HasPrev db 0
p12Score dw 0
p12Guess dw 0
p12Title db '2D linear classifier',0
p12Subtitle db 'Train decision boundary and classify signed coordinates.',0
p12Footer db 'Enter train  E edit (X,Y)  Arrows step  V table  R reset  Esc back',0
p12PlotHead db 'Scatter plot (-8..+8)',0
p12ParamHead db 'Model parameters',0
p12InputHead db 'Signed input (X,Y)',0
p12EpochLbl db 'Epoch:',0
p12W1Lbl db 'W1:',0
p12W2Lbl db 'W2:',0
p12BiasLbl db 'Bias:',0
p12XLbl db 'X [-8..8]:',0
p12YLbl db 'Y [-8..8]:',0
p12ScoreLbl db 'Score:',0
p12PredLbl db 'Class:',0
p12NotTrained db 'Not trained',0
p12EditHint db '- 0..8 Tab Enter  Backspace clears',0
p12BadInput db 'Range -8..8 only',0
p12Leg0 db '0',0
p12Leg1 db '1',0
p12LegC0 db 'Train 0',0
p12LegC1 db 'Train 1',0
p12LegBnd db 'Boundary',0
p12LegTest db 'Test',0
p12TickM8 db '-8',0
p12TickP8 db '+8',0
p12Tick0 db '0',0
p12TrainLbl db 'Train',0
p12EditLbl db 'Edit X,Y',0
p12TableLbl db 'Test table',0
p12ResetLbl db 'Reset',0
p12EnterBdg db 'ENTER',0
p12EditBdg db 'E',0
p12TableBdg db 'V',0
p12ResetBdg db 'R',0
p12BtnLabels dw p12TrainLbl,p12EditLbl,p12TableLbl,p12ResetLbl
p12BtnBadges dw p12EnterBdg,p12EditBdg,p12TableBdg,p12ResetBdg
p12TblTitle db '2D held-out test table',0
p12TblCols db 'X       Y       Label     Score     Pred',0
p12TblBack db 'Esc returns to 2D classifier',0
