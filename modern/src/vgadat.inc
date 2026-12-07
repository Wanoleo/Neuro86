vTest db 0
vFail db 0
vScreen db 0
vHome db 'NEURO86  /  VISUAL LAB',0
vOpenPlot db 'P   Signed 2D plot',0
vEscape db 'Esc   Back',0
vPlotTitle db '2D held-out points',0
vLegend db '0 square   1 cross   (x,y: -8..8)',0
vX db 'X',0
vY db 'Y',0
vHomeFile db 'HOME.RAW',0
vPlotFile db 'PLOT.RAW',0
vPassMsg db 'VGA mode, corners, clipping, plot, exit PASS',13,10,'$'
vFailMsg db 'VGA check failed',13,10,'$'
histMiss db 100 dup (0)
histAcc db 100 dup (0)
histCount dw 0
lastUpdateValid db 0
lastRow dw 0
lastScore dd 0
lastBefore dw 3 dup (0)
lastAfter dw 3 dup (0)
lastDelta dw 0
lastPred dw 0
lastTarget dw 0
vChartLabel db 'T   Gate training chart',0
vGridLabel db 'D   Draw a digit',0
vInspectLabel db 'I   Inspect last gate update',0
vChartTitle db 'Gate training: mistakes / accuracy',0
vChartLegend db 'Box errors 0..4  + accuracy 0..100%',0
vChartAxis db 'Epoch 1 to ',0
vNeedGate db 'Train a gate to see its history.',0
vInspectTitle db 'Last online gate update',0
vInspectA db 'Row  target  prediction  error',0
vInspectB db 'Score = bias + w1*x1 + w2*x2',0
vInspectC db 'Before: w1   w2   bias',0
vInspectD db 'After:  w1   w2   bias',0
vGridTitle db 'Digit lab   5 x 7',0
vGridKeys db 'Arrows move  Space toggles  C clears',0
vGridEnter db 'Enter predicts   Esc returns',0
vNeedDigit db 'R trains the digit model.',0
vBlankMsg db 'Blank drawing',0
vGuessMsg db 'Prediction',0
vTieMsg db 'Tied: lowest wins',0
vUniqueMsg db 'Unique maximum',0
vScoreMsg db 'Digit / raw score',0
vConverged db 'Model converged',0
vCapped db 'Model capped',0
vGrid db 35 dup (0)
gridX dw 0
gridY dw 0
gridMsg db 0
chartIndex dw 0
numBuf db 12 dup (0)
chartFile db 'CHART.RAW',0
inspFile db 'INSPECT.RAW',0
gridFile db 'GRID.RAW',0
blankFile db 'BLANK.RAW',0
clearFile db 'CLEAR.RAW',0
vDetailPass db 'Chart, inspector, grid, scores, blank, clear and bounds PASS',13,10,'$'
updateScore dd 0
vCaptured db 0

vParts db 'Bias   +w1*x1   +w2*x2   Sum',0
scorePart dw 0
lastPart dw 0
