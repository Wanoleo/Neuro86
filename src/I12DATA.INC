i12Title db 'CPU update inspector',0
i12Sub db 'Actual last online perceptron update',0
i12Footer db 'Esc back to dashboard',0
i12Back db 'Esc Back',0
i12Empty db 'No update recorded yet',0
i12EmptyHint db 'Train or step a gate',0
i12EmptySum db 'Bias, W*X and sum',0
i12EmptyUpd db 'Before, after and change of W1, W2, Bias appear here',0
i12InputHead db 'Inputs and activation',0
i12SumHead db 'Weighted accumulation',0
i12UpdateHead db 'Parameter update',0
i12Target db 'Target',0
i12Pred db 'Prediction',0
i12Error db 'Error',0
i12X1 db 'X1',0
i12X2 db 'X2',0
i12Bias db 'Bias',0
i12Product1 db 'W1*X1',0
i12Product2 db 'W2*X2',0
i12Sum db 'Sum',0
i12BeforeLbl db 'Before',0
i12AfterLbl db 'After',0
i12DeltaLbl db 'Change',0
i12X1W db 'W1',0
i12X2W db 'W2',0
i12Labels dw i12X1,i12X2,i12Target,i12Pred,i12Error
i12Values dw 5 dup (0)
i12Parts dw 4 dup (0)
i12Index dw 0
