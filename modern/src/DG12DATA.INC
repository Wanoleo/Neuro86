dg12Mouse db 0
dg12Held db 0
dg12Error db 0
dg12Msg db 0
dg12Cursor dw 0
dg12Focus dw 0
dg12Index dw 0
dg12Row dw 0
dg12Col dw 0
dg12X dw 0
dg12Y dw 0
dg12BarW dw 0
dg12Score dw 0
dg12ScoreHi dw 0
dg12Neuron dw 0
dg12Title db 'Digit recognition studio',0
dg12Subtitle db 'Draw on the 5x7 canvas and inspect signed class scores.',0
dg12Footer db 'Space draw  Enter recognize  T train  C clear  Esc back',0
dg12CanvasHead db 'Input canvas 5x7',0
dg12CanvasHint db 'Space or click: draw',0
dg12DrawHint db 'Draw, then Enter',0
dg12Dash db '-',0
dg12NegLbl db 'neg',0
dg12PosLbl db 'pos',0
dg12Stopped db 0
dg12PredHead db 'Training status',0
dg12ScoreHead db 'Prediction',0
dg12NoModel db 'Not trained - press T',0
dg12BlankMsg db 'Canvas is blank',0
dg12TieMsg db 'Tie: no winner',0
dg12UniqueMsg db '(top score)',0
dg12ConvMsg db 'Model converged',0
dg12CapMsg db 'Epoch limit reached',0
dg12TrainErr db 'Training failed',0
dg12RecLbl db 'Predict',0
dg12ClrLbl db 'Clear',0
dg12TrnLbl db 'Train',0
dg12WgtLbl db 'Weights',0
dg12EnterBdg db 'Ent',0
dg12ClrBdg db 'C',0
dg12TrnBdg db 'T',0
dg12WgtBdg db 'W',0
dg12BtnLabels dw dg12RecLbl,dg12ClrLbl,dg12TrnLbl,dg12WgtLbl
dg12BtnBadges dw dg12EnterBdg,dg12ClrBdg,dg12TrnBdg,dg12WgtBdg
dg12WgtTitle db 'Digit perceptron weights (5x7)',0
dg12WgtSub db 'Press 0..9 to select digit neuron, Esc to return.',0
dg12WgtNeuronLbl db 'Neuron:',0
dg12WgtBiasLbl db 'Bias:',0
dg12WgtKey db 'green >0  red <0  white 0',0

dg12Training db 'Training epoch:',0
dg12PrevMist db 'Previous mistakes:',0
dg12DoneMsg db 'Trained, epochs:',0
dg12StopMsg db 'Stopped, epochs:',0
dg12PartMsg db 'Partial model; T retrains',0
dg12EscStops db 'Esc stops',0
